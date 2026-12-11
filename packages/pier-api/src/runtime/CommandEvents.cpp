/** runtime/CommandEvents.cpp: provider for command execution events.
 * LeviLamina registers these events but dispatches them only to typed
 * listeners, so dynamic listeners receive nothing. This provider builds typed
 * listeners with the canonical registered ids; inline namespaces make
 * getEventId<T> differ from those ids. The provider covers the registry path.
 */
#ifndef PIER_BUILD_CLIENT

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "ll/api/event/EventBus.h"
#include "ll/api/event/Listener.h"
#include "ll/api/event/command/ExecuteCommandEvent.h"
#include "ll/api/service/Bedrock.h"
#include "ll/api/utils/ErrorUtils.h"

#include "mc/deps/nbt/CompoundTag.h"
#include "mc/platform/UUID.h"
#include "mc/server/commands/CommandOrigin.h"
#include "mc/server/commands/CommandOriginType.h"
#include "mc/server/commands/CommandRegistry.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/player/Player.h"

#include "sdk/abi.h"

#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
constexpr std::string_view kExecuting = "ExecutingCommandEvent";
constexpr std::string_view kExecuted = "ExecutedCommandEvent";

ll::event::EventPriority mapPriority(int32_t priority) {
  // The same mapping Events.cpp uses, from ABI 0..4 to LL 0, 100, 200, 300
  // and 400. Ten duplicated lines buy a self-contained provider, and if the
  // two ever diverge the symptom is visibly scrambled priorities, which is a
  // better trade than a shared miscellaneous header for the event domain.
  switch (priority) {
  case 0:
    return ll::event::EventPriority::Highest;
  case 1:
    return ll::event::EventPriority::High;
  case 3:
    return ll::event::EventPriority::Low;
  case 4:
    return ll::event::EventPriority::Lowest;
  case 2:
  default:
    return ll::event::EventPriority::Normal;
  }
}

// Only the LL command family belongs to this typed provider. A different mod
// may register a class with the same short name; casting that object to an LL
// event is invalid.
bool commandId(std::string_view id, std::string_view leaf) {
  if (id == leaf)
    return true; // compatibility with the provider's published short ids
  if (!id.starts_with("ll::event::"))
    return false;
  id.remove_prefix(std::string_view{"ll::event::"}.size());
  if (id.starts_with("command::"))
    id.remove_prefix(std::string_view{"command::"}.size());
  return id == leaf;
}

/** Finds the real id in the registry belonging to the same family as
 *  canonical, meaning the de-inlined full name. */
std::string resolveRegistryName(std::string_view canonical) {
  for (auto &&[modName, id] : ll::event::EventBus::getInstance().events()) {
    std::string_view name = id.name;
    if (commandId(name, canonical)) {
      return std::string(name);
    }
  }
  return {};
}

/** Returns the canonical command name for a line, or empty if unknown.
 * It reads aliases and signatures directly; the MCAPI lookup may fastfail when
 * its address is unavailable. `/execute ... run` still reports `execute`,
 * because the inner command is parsed after this event.
 */
std::string commandVerb(std::string const &line) {
  auto reg = ll::service::getCommandRegistry();
  if (!reg)
    return {};

  // The verb is the first word, minus a leading slash the origin may or may
  // not have kept.
  std::string_view rest{line};
  while (!rest.empty() &&
         (rest.front() == ' ' || rest.front() == '\t' || rest.front() == '/'))
    rest.remove_prefix(1);
  auto const end = rest.find_first_of(" \t");
  std::string word{end == std::string_view::npos ? rest : rest.substr(0, end)};
  for (auto &ch : word)
    if (ch >= 'A' && ch <= 'Z')
      ch += 'a' - 'A';
  if (word.starts_with("minecraft:"))
    word.erase(0, 10);
  if (word.empty())
    return {};

  // An alias resolves to the command it stands for; a name already in
  // mSignatures is its own canonical form. Anything else is not a command this
  // registry knows, and saying so is better than echoing the word back.
  auto const &aliases = reg->mAliases;
  if (auto it = aliases.find(word); it != aliases.end())
    return it->second;
  return reg->mSignatures.contains(word) ? word : std::string{};
}

/** True when a subscriber asked for this command to be refused.
 *
 *  The write-back must be honored here. Dropping it makes
 *  ExecutingCommandEvent silently read-only even though LL declares it
 *  `Cancellable<ExecuteCommandEvent>`: a subscriber calls `ev.cancel()`, sees
 *  no error anywhere, and watches the command run. Any gate built on top of
 *  it, such as a command whitelist, then reports itself in place while
 *  blocking nothing, which is the worst failure shape a security check has. */
bool dispatchCommand(PierEventCb cb, void *user, std::string const &idName,
                     std::string const &playerName, std::string const &xuid,
                     std::string const &uuid, std::string const &command,
                     bool alreadyCancelled = false) {
  std::string snbt =
      "{\"eventId\":\"" + idName + "\",\"name\":\"" + snbtEscape(playerName) +
      "\",\"command\":\"" + snbtEscape(command) + "\",\"verb\":\"" +
      snbtEscape(commandVerb(command)) +
      "\",\"cancelled\":" + (alreadyCancelled ? "1b" : "0b") +
      ",\"_player\":{\"name\":\"" + snbtEscape(playerName) + "\",\"xuid\":\"" +
      snbtEscape(xuid) + "\",\"uuid\":\"" + snbtEscape(uuid) + "\"}}";

  struct WriteCtx {
    bool cancelled = false;
  } wctx{};
  cb(user, ps(idName), ps(snbt), &wctx, [](void *c, PierStr newSnbt) {
    // The other side writes the whole event back with `cancelled`
    // flipped, the same action the dynamic path performs. Only that one
    // field is read here: nothing else on a command event is worth
    // writing, and rebuilding a CommandContext from SNBT does not
    // exist.
    auto *w = static_cast<WriteCtx *>(c);
    auto tag = CompoundTag::fromSnbt(sv(newSnbt));
    if (!tag || !tag->contains("cancelled"))
      return;
    try {
      if (static_cast<uchar>(tag->at("cancelled")) != 0)
        w->cancelled = true;
    } catch (...) {
      // `cancelled` is not a byte tag, or reading it threw. The event
      // continues as not cancelled, and that is reported rather than
      // hidden.
      ll::error_utils::printCurrentException(hostLogger());
    }
  });
  return wctx.cancelled;
}

struct OriginIdentity {
  bool player = false;
  std::string name;
  std::string xuid;
  std::string uuid;
};

template <typename Ctx> OriginIdentity identityOf(Ctx const &ctx) {
  OriginIdentity id;
  // The base ExecuteCommandEvent::commandContext() returns a const reference,
  // and mOrigin is a pointer member, so what is const is the pointer and not
  // the pointee, leaving the non-const getEntity() usable.
  if (!ctx.mOrigin)
    return id;
  // A player origin can outlive its entity. Preserve the admission point in
  // that case: the consumer, not an empty display name, decides what to do
  // with an unavailable identity. Console and command blocks are not players.
  id.player = ctx.mOrigin->getOriginType() == CommandOriginType::Player;
  if (auto *entity = ctx.mOrigin->getEntity(); entity && entity->isPlayer()) {
    id.player = true;
    auto *p = static_cast<Player *>(entity);
    try {
      id.xuid = p->getXuid();
      id.name = p->getRealName();
      id.uuid = p->getUuid().asString();
    } catch (...) {
      ll::error_utils::printCurrentException(hostLogger());
    }
  }
  return id;
}

bool claims(std::string_view wanted) {
  return commandId(wanted, kExecuting) || commandId(wanted, kExecuted);
}

PierListenerHandle subscribe(HostedMod *mod, std::string_view wanted,
                             int32_t priority, PierEventCb cb, void *user) {
  bool const isExecuting = commandId(wanted, kExecuting);
  auto const canonical = isExecuting ? kExecuting : kExecuted;

  std::string idName = resolveRegistryName(canonical);
  if (idName.empty()) {
    mod->getLogger().error(
        "[api] subscribe_event: no emitter entry for command event '{}' in "
        "the registry; it may have been renamed on this BDS or LL version, "
        "check /pier events",
        wanted);
    return nullptr;
  }

  auto prio = mapPriority(priority);
  std::shared_ptr<ll::event::ListenerBase> typedListener;
  if (isExecuting) {
    typedListener =
        ll::event::Listener<ll::event::command::ExecutingCommandEvent>::create(
            [cb, user, idName](ll::event::command::ExecutingCommandEvent &ev) {
              auto who = identityOf(ev.commandContext());
              if (!who.player)
                return;
              if (dispatchCommand(cb, user, idName, who.name, who.xuid,
                                  who.uuid, ev.commandContext().mCommand,
                                  ev.isCancelled())) {
                ev.cancel();
              }
            },
            prio, mod->shared_from_this());
  } else {
    typedListener =
        ll::event::Listener<ll::event::command::ExecutedCommandEvent>::create(
            [cb, user, idName](ll::event::command::ExecutedCommandEvent &ev) {
              auto who = identityOf(ev.commandContext());
              if (!who.player)
                return;
              // ExecutedCommandEvent cannot be cancelled, since the command
              // has already run. The veto bit is discarded rather than
              // logged: a subscriber cancelling here wants something the
              // event cannot express, and one line per command is a flood
              // rather than a diagnostic.
              (void)dispatchCommand(cb, user, idName, who.name, who.xuid,
                                    who.uuid, ev.commandContext().mCommand);
            },
            prio, mod->shared_from_this());
  }

  // Registered under the real id from the registry, not the one
  // getEventId<T> computes.
  if (!typedListener || !ll::event::EventBus::getInstance().addListener(
                            typedListener, ll::event::EventIdView{idName})) {
    mod->getLogger().error("[api] subscribe_event: the typed command listener "
                           "failed to attach to '{}'",
                           idName);
    return nullptr;
  }
  // Recorded in mod->listeners, so the host's unload sweep and the general
  // unsubscribe path both cover it and the provider itself carries no
  // lifetime duty.
  std::uint64_t id = spi::nextListenerId();
  mod->listeners.push_back({id, typedListener});
  return spi::handleOf(id);
}

bool unsubscribe(HostedMod *, PierListenerHandle) {
  // The handle lives in mod->listeners and the general path in Events removes
  // it, so this reports that the handle is not its own and lets that path
  // continue.
  return false;
}

void dropMod(HostedMod *) {
  // As above: on unload the host calls removeListener for each entry in
  // mod->listeners, which takes the command listener with it. No state is
  // held here.
}

void list(void *ctx, PierStrSink sink) {
  sink(ctx, ps(kExecuting));
  sink(ctx, ps(kExecuted));
}

spi::EventProviderReg reg{{
    "command-events",
    /*covers_registry=*/true,
    &claims,
    &subscribe,
    &unsubscribe,
    &dropMod,
    &list,
}};
} // namespace
} // namespace pier::api_impl

#endif // !PIER_BUILD_CLIENT
