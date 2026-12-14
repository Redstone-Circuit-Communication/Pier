/** Synthetic events backed by native hook sources and the ordinary subscribe
 * ABI. Each translation unit registers its own event; names are mirrored in
 * names.rs. Sources install lazily and remain active while idle. Callbacks run
 * on the server thread. Client hosts can register them from the client thread.
 * The provider does not cover the engine registry; exact names or unique
 * separated suffixes resolve, while substring matches do not.
 */
#pragma once

#include <array>
#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "sdk/abi.h"

class Actor;
class CompoundTag;
class ItemStack;
class Player;

namespace pier {
class HostedMod;
}

namespace pier::hooks {
/**
 * Assembles the player identity into the _player subobject consumers expect, of
 * the form "_player":{"name":...,"xuid":...,"uuid":...}, without a leading
 * comma.
 *
 * The single source, which forces the same shape on every synthetic event. A
 * copy per TU would drift: once one of them renames a field or drops an escape,
 * only that one event fails to resolve a player and the symptom shows nothing
 * about the cause.
 */
[[nodiscard]] std::string playerRefSnbt(::Player const &p);

struct HookSub {
  std::shared_ptr<HostedMod> mod;
  PierEventCb cb;
  void *user;
  /** Shares the single id source spi::nextListenerId() with the host's dynamic
   *  event path. A subscription cannot use an address as its identity, because
   * an entry is freed and reallocated and a recycled address turns a stale
   * ticket into a key that unsubscribes someone else. One shared source means
   * the two paths never issue the same handle. */
  std::uint64_t id;
  /** The lower value dispatches first, in the same order as the LL priority
   *  mapping on the host side. */
  int32_t priority;
};

struct HookEventDef {
  std::string_view name;
  /** Installs the event source once when its first subscriber appears. A failed
   * install refuses the subscription instead of returning a handle that never
   * fires. Definitions sharing a source must share one installer. */
  bool (*install)();
  bool installed = false;
  std::vector<std::shared_ptr<HookSub>> subs;
  std::atomic<bool> hasSubscribers{false};
  /** `name` as an owned string, filled by the registrar, so a dispatch hands
   * the id over without allocating one per event. */
  std::string idText;

  /** The fast-routing test inside an event source callback. */
  bool live() const;
};

/**
 * Self-registration. Each hook TU keeps its HookEventDef as a static and
 * records it through a file-level registrar object. It is consumed only at
 * runtime, when a subscription happens, so static initialization order across
 * TUs does not matter.
 */
struct HookEventRegistrar {
  explicit HookEventRegistrar(HookEventDef &def);
};

/** Installs a set of detours once and undoes partial installation before a
 * retry. */
template <typename... Hooks> bool installHookSet() {
  static bool installed = false;
  if (installed)
    return true;
  struct Detour {
    int (*attach)(bool);
    bool (*detach)(bool);
  };
  constexpr Detour detours[] = {{Hooks::hook, Hooks::unhook}...};
  size_t count = 0;
  while (count < sizeof...(Hooks) && detours[count].attach(true) == 0)
    ++count;
  if (count == sizeof...(Hooks))
    return installed = true;
  while (count)
    detours[--count].detach(true);
  return false;
}

/** The type name and count of a stack seen inside a detour; an empty stack
 * reads as no name and 0. A stack that throws while being read sets
 * `readFailed` and reads as empty. */
void readStack(::ItemStack const &stack, std::string &name, int &count,
               bool &readFailed);

/** The opening of a payload about an actor or player,
 * `{"eventId":"<id>","x":..,"y":..,"z":.., "dim":..` with the block coordinates
 * of where it stands; the caller adds the rest and `}`. */
std::string eventHead(char const *eventId, ::Actor const &p);

/** Dimension and integer cell coordinates as named SNBT fields without
 * enclosing braces. */
std::string cellFields(int dim, int x, int y, int z);

/**
 * Delivers one SNBT payload to every subscriber of def.
 *
 * Snapshot safe: a callback may subscribe or unsubscribe mid-dispatch, a
 * callback removed before its turn is skipped, and one
 * that joins mid-dispatch starts from the next. A synthetic event only
 * observes, so the write-back sink is a no-op. An exception from a callback is
 * caught and printed on the spot and never unwinds back into the hooked engine
 * function, and a silent catch would make the bug invisible forever.
 */
void dispatchHookEvent(HookEventDef &def, std::string const &snbt);

/** Delivers each nonempty, parsed reply in listener priority order. */
void dispatchHookReplies(
    HookEventDef &def, std::string const &snbt,
    std::function<void(CompoundTag const &)> const &receive);

/** Returns the first nonempty action in priority order, unless a veto action
 * was specified and received. */
std::string dispatchHookAction(HookEventDef &def, std::string const &snbt,
                               std::string_view veto = {});

/**
 * As dispatchHookEvent, with a live write-back sink: it returns true as soon as
 * any subscriber answers with SNBT carrying a true cancelled field.
 *
 * Only for hook points where origin really can be skipped. It must not be used
 * where skipping would leave the engine half updated. Remaining subscribers are
 * still called after a cancel, so the behavior does not depend on registration
 * order.
 */
bool dispatchHookEventCancellable(HookEventDef &def, std::string const &snbt);

/**
 * A redirect a subscriber asked for. Both halves are optional, so rerouting to
 * another dimension without naming a position keeps the target the engine
 * picked.
 */
struct Redirect {
  bool hasDimension = false;
  int dimension = 0;
  bool hasPosition = false;
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;

  [[nodiscard]] bool any() const { return hasDimension || hasPosition; }
};

/** What the subscribers of one dispatch decided together. */
struct Decision {
  bool cancelled = false;
  Redirect redirect;
};

/**
 * As dispatchHookEventCancellable, and additionally reads a redirect out of the
 * reply: the optional fields to, to_x, to_y and to_z.
 *
 * A cancel from any subscriber wins over every redirect, because refusing is
 * the safe direction and the two combined have no meaning. Among redirects the
 * first one wins and a second, differing one is logged naming the event:
 * letting the last writer win would make the outcome depend on subscription
 * order, which is the property dispatchHookEventCancellable already refuses to
 * have.
 *
 * Only for hook points where origin can really be skipped and where the
 * redirected arguments are still writable when the dispatch returns.
 */
Decision dispatchHookEventDecided(HookEventDef &def, std::string const &snbt);

/** What the subscribers of one dispatch decided about a set of block cells. */
struct Keep {
  bool cancelled = false;
  /** Every cell a subscriber asked to keep, each as {x, y, z}: the union of all
   * the replies, so one subscriber protecting a cell is enough and the outcome
   * does not depend on registration order. */
  std::vector<std::array<int, 3>> cells;
};

/**
 * As dispatchHookEventCancellable, and additionally reads the optional `keep`
 * field out of each reply, a list of [x, y, z] cells of integers that the
 * engine must leave out of what it is about to destroy.
 *
 * An element that is not a list of three integers is skipped and reported by
 * name, since a cell that cannot be read protects nothing. A cancel from any
 * subscriber stays a cancel and the cells are then of no use.
 *
 * Only for hook points where the engine hands over a set it will read back
 * after the dispatch returns.
 */
Keep dispatchHookEventKeeping(HookEventDef &def, std::string const &snbt);
} // namespace pier::hooks
