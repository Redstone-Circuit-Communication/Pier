/** hooks/engine/HookEvents.cpp: registry storage, dispatch, and the wiring that
 * attaches this package to the host dynamic event path as an
 * spi::EventProvider. The module contract is in hook_events.h.
 */
#include "pier/hooks/hook_events.h"

#include <algorithm>
#include <atomic>
#include <mutex>
#include <optional>
#include <string>
#include <type_traits>
// ll/api/utils/StacktraceUtils.h, reached through ErrorUtils.h below, names
// std::thread::id without including <thread> in 26.32. Pulling it in first is
// the smallest fix on this side of the boundary.
#include <thread>
#include <utility>
#include <vector>

#include "ll/api/service/Bedrock.h"
#include "ll/api/utils/ErrorUtils.h"
#include "mc/server/ServerInstance.h"

#include "mc/deps/nbt/ByteTag.h"
#include "mc/deps/nbt/CompoundTag.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/deps/nbt/DoubleTag.h"
#include "mc/deps/nbt/FloatTag.h"
#include "mc/deps/nbt/Int64Tag.h"
#include "mc/deps/nbt/IntTag.h"
#include "mc/deps/nbt/ListTag.h"
#include "mc/deps/nbt/ShortTag.h"
#include "mc/deps/nbt/Tag.h"
#include "mc/platform/UUID.h"
#include "mc/world/actor/player/Player.h"

#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/config.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::hooks {
namespace {
/** A Meyers singleton, so a static registrar in any TU can fill it safely. */
std::vector<HookEventDef *> &table() {
  static std::vector<HookEventDef *> t;
  return t;
}

/** Handle to shared id. The id comes from spi::nextListenerId, a small integer
 *  from 1 upward, which cannot numerically collide with the heap-pointer
 * handles of another provider. An unsubscribe also passes two checks, being in
 * this table and matching the mod, so a misread cannot become a wrong removal.
 */
PierListenerHandle toHandle(std::uint64_t id) {
  return reinterpret_cast<PierListenerHandle>(static_cast<uintptr_t>(id));
}

std::uint64_t fromHandle(PierListenerHandle h) {
  return static_cast<std::uint64_t>(reinterpret_cast<uintptr_t>(h));
}

/** One callback, with an exception caught on the spot. Catching must stay
 *  visible: the exception prints every time and the note that it was contained
 *  prints once per process. A mod exception never unwinds back into the hooked
 *  engine function, which would turn one logic bug into an engine crash in a
 *  half-updated state. */
void callOne(PierEventCb cb, void *user, std::string const &id,
             std::string const &snbt, void *wctx, PierStrSink sink) {
  try {
    cb(user, ps(id), ps(snbt), wctx, sink);
  } catch (...) {
    ll::error_utils::printCurrentException(hostLogger());
    static std::atomic<bool> warned{false};
    if (!warned.exchange(true)) {
      hostLogger().warn("[hooks] {}", pier::trf("hooks.hook_events.1"));
    }
  }
}

/**
 * The numeric value of a tag, for every type is_number() admits.
 *
 * Not static_cast<double>(v), which is silently wrong for four of the six.
 * CompoundTagVariant::operator T() returns T{} when the held tag does not
 * convert to T, and ByteTag, ShortTag, IntTag and Int64Tag all constrain their
 * conversion operator to std::integral, so all four read back as 0.0 while
 * is_number() answers true. Event::cancel writes NbtValue::Byte(1), so every
 * cancel from every synthetic event was read as zero and dropped after the mod
 * had told the player it blocked the action. Integers are read as int64 and
 * floats as double, each through the conversion its own tag offers.
 */
double numberOf(CompoundTagVariant const &v) {
  if (v.is_number_integer())
    return static_cast<double>(static_cast<std::int64_t>(v));
  if (v.is_number_float())
    return static_cast<double>(v);
  return 0.0;
}

// What the two branches above rest on: the integer tags convert to an integer
// and the float tags to a floating point value, which is what each branch casts
// to. A single static_cast<double>(v) still compiles and reads the integer tags
// as 0.0, so these assertions state the conversions in use and do not reject
// that cast.
static_assert(std::is_convertible_v<::ByteTag, std::int64_t>,
              "numberOf reads integer tags as int64");
static_assert(std::is_convertible_v<::Int64Tag, std::int64_t>,
              "numberOf reads integer tags as int64");
static_assert(std::is_convertible_v<::DoubleTag, double>,
              "numberOf reads floating point tags as double");
static_assert(std::is_convertible_v<::FloatTag, double>,
              "numberOf reads floating point tags as double");

/**
 * Extracts the cancel bit from a reply. Parsed, not substring-searched.
 *
 * cancelled:1b, "cancelled":1 and cancelled:1 are all valid SNBT, and the other
 * side produces different shapes depending on whether it round-trips an
 * NbtValue or edits a string. Searching for a substring would mean enumerating
 * every spelling, and missing one makes that form of cancel fail silently while
 * everything else keeps working. CompoundTag::fromSnbt parses it and the tag
 * value decides, read through numberOf. A failed parse counts as not cancelled.
 */
bool replyCancelled(std::string const &reply, std::string_view eventId) {
  if (reply.empty())
    return false;
  auto tag = CompoundTag::fromSnbt(reply);
  if (!tag) {
    // An unparsable reply must not silently count as not cancelled, which is
    // the most dangerous direction: a protection decision reporting a block
    // while it actually lets the action through.
    hostLogger().error("[hooks] {}", pier::trf("hooks.hook_events.2", eventId,
                                               tag.error().message()));
    return false;
  }
  if (!tag->contains("cancelled"))
    return false;
  auto const &v = tag->at("cancelled");
  if (v.is_number())
    return numberOf(v) != 0.0;
  return false;
}

/** Reads the optional redirect fields out of one reply. Silence means no
 *  redirect: a subscriber that only wants to observe answers with nothing, and
 *  every field here being optional is what lets it. */
Redirect replyRedirect(std::string const &reply) {
  Redirect out;
  if (reply.empty())
    return out;
  auto tag = CompoundTag::fromSnbt(reply);
  if (!tag)
    return out; // replyCancelled already reported the parse failure.
  if (tag->contains("to")) {
    auto const &v = tag->at("to");
    if (v.is_number()) {
      out.hasDimension = true;
      out.dimension = static_cast<int>(numberOf(v));
    }
  }
  // The three coordinates move together. A partial position would silently
  // mix a caller axis with an engine axis, and the player lands somewhere
  // neither side asked for.
  if (tag->contains("to_x") && tag->contains("to_y") && tag->contains("to_z")) {
    auto const &x = tag->at("to_x");
    auto const &y = tag->at("to_y");
    auto const &z = tag->at("to_z");
    if (x.is_number() && y.is_number() && z.is_number()) {
      out.hasPosition = true;
      // Through numberOf for the same reason: a caller naming a whole
      // block coordinate writes an int, and read as a double that is 0,
      // which lands the player at the world origin instead of refusing.
      out.x = static_cast<float>(numberOf(x));
      out.y = static_cast<float>(numberOf(y));
      out.z = static_cast<float>(numberOf(z));
    }
  }
  return out;
}

/** The integer an element of a list holds, for the integer tag types a mod can
 * write. False for anything else, which makes the whole cell be skipped. */
template <class P> bool intOf(P const &tag, int &out) {
  if (!tag)
    return false;
  switch (tag->getId()) {
  case Tag::Type::Byte:
    out = static_cast<int>(static_cast<ByteTag const &>(*tag).data);
    return true;
  case Tag::Type::Short:
    out = static_cast<int>(static_cast<ShortTag const &>(*tag).data);
    return true;
  case Tag::Type::Int:
    out = static_cast<int>(static_cast<IntTag const &>(*tag).data);
    return true;
  case Tag::Type::Int64: {
    auto const wide = static_cast<Int64Tag const &>(*tag).data;
    out = static_cast<int>(wide);
    return out == wide;
  }
  default:
    return false;
  }
}

/** Reads the optional `keep` list, [[x,y,z],...], out of one reply into `out`.
 *  Silence means nothing to keep, so a subscriber that only wants to observe
 * answers with nothing. */
void replyKeep(std::string const &reply, std::string_view eventId,
               std::vector<std::array<int, 3>> &out) {
  if (reply.empty())
    return;
  auto tag = CompoundTag::fromSnbt(reply);
  if (!tag)
    return; // replyCancelled already reported the parse failure.
  if (!tag->contains("keep", Tag::Type::List))
    return;
  bool skipped = false;
  for (auto const &element : tag->at("keep").get<ListTag>()) {
    std::array<int, 3> cell{};
    bool ok = element && element->getId() == Tag::Type::List;
    if (ok) {
      auto const &triple = static_cast<ListTag const &>(*element);
      ok = triple.size() == 3 && intOf(triple[0], cell[0]) &&
           intOf(triple[1], cell[1]) && intOf(triple[2], cell[2]);
    }
    if (ok) {
      out.push_back(cell);
    } else {
      skipped = true;
    }
  }
  if (skipped) {
    hostLogger().error("[hooks] {}", pier::trf("hooks.hook_events.5", eventId));
  }
}

bool sameRedirect(Redirect const &a, Redirect const &b) {
  return a.hasDimension == b.hasDimension && a.dimension == b.dimension &&
         a.hasPosition == b.hasPosition && a.x == b.x && a.y == b.y &&
         a.z == b.z;
}

std::mutex subscriptionMutex;

/** A snapshot of the subscriptions taken before dispatch, since a callback may
 *  modify def.subs mid-dispatch and iterating it directly is undefined
 * behavior. subs itself stays ordered by priority (see subscribe), so the
 * snapshot order is the dispatch order. */
std::vector<std::weak_ptr<HookSub>> snapshot(HookEventDef const &def) {
  std::lock_guard lock(subscriptionMutex);
  return {def.subs.begin(), def.subs.end()};
}
// Do not retain the registration while calling user code: nested dispatch may
// unsubscribe it.
std::optional<HookSub> liveSubscription(std::weak_ptr<HookSub> const &entry) {
  if (auto sub = entry.lock())
    return *sub;
  return std::nullopt;
}
} // namespace

std::string cellFields(int dim, int x, int y, int z) {
  return "dim:" + snbtNum(dim) + ",x:" + snbtNum(x) + ",y:" + snbtNum(y) +
         ",z:" + snbtNum(z);
}

std::string playerRefSnbt(::Player const &p) {
  return "\"_player\":{\"name\":\"" + snbtEscape(p.getRealName()) +
         "\",\"xuid\":\"" + snbtEscape(p.getXuid()) + "\",\"uuid\":\"" +
         snbtEscape(p.getUuid().asString()) + "\"}";
}

bool HookEventDef::live() const {
  if (!hasSubscribers.load(std::memory_order_acquire))
    return false;
  auto server = ll::service::getServerInstance();
  return server &&
         std::this_thread::get_id() == server->mServerInstanceThread->get_id();
}

HookEventRegistrar::HookEventRegistrar(HookEventDef &def) {
  def.idText.assign(def.name);
  table().push_back(&def);
}

void dispatchHookEvent(HookEventDef &def, std::string const &snbt) {
  auto snap = snapshot(def);
  struct WCtx {
  } w; // Observation only: the write-back is a no-op
  for (auto const &entry : snap) {
    auto sub = liveSubscription(entry);
    if (!sub)
      continue;
    auto const &[mod, cb, user, id, priority] = *sub;
    CallbackScope scope{mod.get(), "hook"};
    if (scope.revoked())
      continue;
    callOne(cb, user, def.idText, snbt, &w, [](void *, PierStr) {});
  }
}

namespace {
std::string const &afterVeto(std::string const &snbt, bool vetoed,
                             std::string &blocked) {
  if (!vetoed)
    return snbt;
  if (blocked.empty()) {
    blocked = snbt;
    blocked.insert(blocked.find_last_of('}'), ",cancelled:1b");
  }
  return blocked;
}
void visitReplies(HookEventDef &def, std::string const &snbt,
                  std::function<void(CompoundTag const &)> const &receive,
                  bool const &vetoed) {
  std::string blocked;
  for (auto const &entry : snapshot(def)) {
    auto sub = liveSubscription(entry);
    if (!sub)
      continue;
    CallbackScope scope{sub->mod.get(), "hook"};
    if (scope.revoked())
      continue;
    std::string reply;
    callOne(sub->cb, sub->user, def.idText, afterVeto(snbt, vetoed, blocked),
            &reply, [](void *ctx, PierStr value) {
              *static_cast<std::string *>(ctx) = toString(value);
            });
    if (reply.empty())
      continue;
    auto tag = CompoundTag::fromSnbt(reply);
    if (tag)
      receive(*tag);
    else
      hostLogger().error(
          "[hooks] {}",
          pier::trf("hooks.hook_events.2", def.idText, tag.error().message()));
  }
}

} // namespace

void dispatchHookReplies(
    HookEventDef &def, std::string const &snbt,
    std::function<void(CompoundTag const &)> const &receive) {
  visitReplies(def, snbt, receive, false);
}

std::string dispatchHookAction(HookEventDef &def, std::string const &snbt,
                               std::string_view veto) {
  std::string action;
  bool vetoed = false;
  visitReplies(
      def, snbt,
      [&](CompoundTag const &reply) {
        if (reply.contains("action", Tag::Type::String)) {
          auto next = std::string_view(reply.at("action"));
          if (!next.empty() && (action.empty() || next == veto)) {
            action = next;
            vetoed = next == veto;
          }
        }
      },
      vetoed);
  return action;
}

bool dispatchHookEventCancellable(HookEventDef &def, std::string const &snbt) {
  // The same snapshot discipline dispatchHookEvent uses, plus a live write-back
  // sink: a subscriber answering with SNBT carrying the cancel flag vetoes the
  // action.
  auto snap = snapshot(def);
  std::string blocked;
  bool cancelled = false;
  for (auto const &entry : snap) {
    auto sub = liveSubscription(entry);
    if (!sub)
      continue;
    auto const &[mod, cb, user, id, priority] = *sub;
    CallbackScope scope{mod.get(), "hook"};
    if (scope.revoked())
      continue;
    std::string reply;
    callOne(cb, user, def.idText, afterVeto(snbt, cancelled, blocked), &reply,
            [](void *ctx, PierStr v) {
              if (ctx)
                *static_cast<std::string *>(ctx) = toString(v);
            });
    if (replyCancelled(reply, def.idText)) {
      cancelled = true;
      // Keep going: every subscriber must see the event. Stopping early would
      // make whether a listener was called depend on registration order.
    }
  }
  return cancelled;
}

Decision dispatchHookEventDecided(HookEventDef &def, std::string const &snbt) {
  // The same snapshot discipline as dispatchHookEventCancellable, reading one
  // more thing out of each reply.
  auto snap = snapshot(def);
  std::string blocked;
  Decision decision;
  bool haveRedirect = false;
  for (auto const &entry : snap) {
    auto sub = liveSubscription(entry);
    if (!sub)
      continue;
    auto const &[mod, cb, user, id, priority] = *sub;
    CallbackScope scope{mod.get(), "hook"};
    if (scope.revoked())
      continue;
    std::string reply;
    callOne(cb, user, def.idText, afterVeto(snbt, decision.cancelled, blocked),
            &reply, [](void *ctx, PierStr v) {
              if (ctx)
                *static_cast<std::string *>(ctx) = toString(v);
            });
    if (replyCancelled(reply, def.idText)) {
      decision.cancelled = true;
      // Keep going: every subscriber must see the event. Stopping early would
      // make whether a listener was called depend on registration order.
    }
    Redirect const r = replyRedirect(reply);
    if (!r.any())
      continue;
    if (!haveRedirect) {
      decision.redirect = r;
      haveRedirect = true;
      continue;
    }
    if (!sameRedirect(decision.redirect, r)) {
      // Two mods steering the same transfer apart is a configuration problem
      // and not something to resolve silently. The first one keeps winning so
      // the behavior stays deterministic while it is being fixed.
      hostLogger().warn("[hooks] {}",
                        pier::trf("hooks.hook_events.3", def.idText));
    }
  }
  // A cancel means nothing happens at all, so a redirect alongside it is void.
  if (decision.cancelled)
    decision.redirect = Redirect{};
  return decision;
}

Keep dispatchHookEventKeeping(HookEventDef &def, std::string const &snbt) {
  // The same snapshot discipline as dispatchHookEventCancellable, reading one
  // more thing out of each reply.
  auto snap = snapshot(def);
  std::string blocked;
  Keep keep;
  for (auto const &entry : snap) {
    auto sub = liveSubscription(entry);
    if (!sub)
      continue;
    auto const &[mod, cb, user, id, priority] = *sub;
    CallbackScope scope{mod.get(), "hook"};
    if (scope.revoked())
      continue;
    std::string reply;
    callOne(cb, user, def.idText, afterVeto(snbt, keep.cancelled, blocked),
            &reply, [](void *ctx, PierStr v) {
              if (ctx)
                *static_cast<std::string *>(ctx) = toString(v);
            });
    if (replyCancelled(reply, def.idText)) {
      keep.cancelled = true;
      // Keep going: every subscriber must see the event, whatever order they
      // registered in.
    }
    replyKeep(reply, def.idText, keep.cells);
  }
  if (keep.cancelled) {
    keep.cells.clear();
  } else {
    std::sort(keep.cells.begin(), keep.cells.end());
    keep.cells.erase(std::unique(keep.cells.begin(), keep.cells.end()),
                     keep.cells.end());
  }
  return keep;
}

namespace {
/* spi::EventProvider wiring. */

HookEventDef *findDef(std::string_view wanted) {
  for (auto *def : table()) {
    // The provider publishes unqualified IDs. Do not shadow a qualified
    // registry extension simply because its last component equals a built-in
    // hook name.
    if (wanted == def->name)
      return def;
  }
  return nullptr;
}

bool providerClaims(std::string_view wanted) {
  return findDef(wanted) != nullptr;
}

PierListenerHandle providerSubscribe(HostedMod *mod, std::string_view wanted,
                                     int32_t priority, PierEventCb cb,
                                     void *user) {
  auto *def = findDef(wanted);
  if (!def || !mod || !cb)
    return nullptr;
  // Refused, not dropped. An operator turning an event off in hooks.disabled
  // is turning off a protection, and a mod handed a handle that never fires
  // would report itself as active for the rest of the session.
  if (eventDisabled(def->name)) {
    hostLogger().warn("[hooks] {}",
                      trf("hooks.disabled", def->name, mod->getName()));
    return nullptr;
  }
  std::lock_guard lock(subscriptionMutex);
  if (!def->installed) {
    // A detour that fails to install refuses the subscription, failing
    // closed. Logging an error and issuing a handle anyway would let a mod
    // believe its protection is in place while it never fires once.
    if (!def->install()) {
      hostLogger().error("[hooks] {}",
                         pier::trf("hooks.hook_events.4", def->name));
      return nullptr;
    }
    def->installed = true;
  }
  std::uint64_t id = spi::nextListenerId();
  auto sub = std::make_shared<HookSub>(
      HookSub{mod->shared_from_this(), cb, user, id, priority});
  // Inserted in order: the lower value dispatches first, and equal priorities
  // keep arrival order, so the sort is stable.
  auto pos =
      std::find_if(def->subs.begin(), def->subs.end(),
                   [&](auto const &s) { return s->priority > priority; });
  def->subs.insert(pos, std::move(sub));
  def->hasSubscribers.store(true, std::memory_order_release);
  return toHandle(id);
}

bool providerUnsubscribe(HostedMod *mod, PierListenerHandle handle) {
  std::lock_guard lock(subscriptionMutex);
  auto wanted = fromHandle(handle);
  if (wanted == 0)
    return false;
  for (auto *def : table()) {
    for (auto it = def->subs.begin(); it != def->subs.end(); ++it) {
      if ((*it)->id == wanted && (*it)->mod.get() == mod) {
        def->subs.erase(it);
        def->hasSubscribers.store(!def->subs.empty(),
                                  std::memory_order_release);
        return true;
      }
    }
  }
  return false; // Not this provider's handle, let the next one try
}

void providerDropMod(HostedMod *mod) {
  std::lock_guard lock(subscriptionMutex);
  for (auto *def : table()) {
    std::erase_if(def->subs, [&](auto &s) { return s->mod.get() == mod; });
    def->hasSubscribers.store(!def->subs.empty(), std::memory_order_release);
  }
}

void providerList(void *ctx, PierStrSink sink) {
  for (auto *def : table()) {
    sink(ctx, ps(def->name));
  }
}

[[maybe_unused]] spi::EventProviderReg reg{spi::EventProvider{
    /*name*/ "hooks",
    // Purely synthetic; a same-suffix registry id is shadowing and must warn.
    /*covers_registry*/ false,
    &providerClaims,
    &providerSubscribe,
    &providerUnsubscribe,
    &providerDropMod,
    &providerList,
}};
} // namespace
} // namespace pier::hooks
