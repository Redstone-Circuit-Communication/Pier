/** Synthetic cancellable PlayerChangeGameModeEvent.
 * ServerPlayer::$setPlayerGameType covers commands, command blocks and
 * scoreboard changes. Re-entry passes through; cancellation skips origin and
 * the client realigns within a tick. Payload mode values are the engine's
 * ::GameType integers (-1, 0, 1, 2, 5 and 6), not a separate numbering.
 */
#include "pier/hooks/hook_events.h"

#include <string>

#include "ll/api/memory/Hook.h"

#include "mc/deps/core/math/Vec3.h"
#include "mc/server/ServerPlayer.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/level/GameType.h"

#include "pier/support/log.h"
#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
extern HookEventDef changed;
HookEventDef &gameModeDef(); // Forward declaration

/** The no-self-trigger rule from the file header. Re-entering during a dispatch
 *  always passes through. */
bool gDispatching = false;

std::string buildSnbt(Player &p, int from, int to) {
  auto const &pos = p.getPosition();
  return "{\"eventId\":\"PlayerChangeGameModeEvent\""
         ",\"x\":" +
         snbtNum(static_cast<int>(pos.x)) +
         ",\"y\":" + snbtNum(static_cast<int>(pos.y)) +
         ",\"z\":" + snbtNum(static_cast<int>(pos.z)) +
         ",\"dim\":" + snbtNum(static_cast<int>(p.getDimensionId())) +
         ",\"from\":" + snbtNum(from) + ",\"to\":" + snbtNum(to) + "," +
         playerRefSnbt(p) + "}";
}

LL_TYPE_INSTANCE_HOOK(PlayerChangeGameModeHook,
                      ll::memory::HookPriority::Normal, ServerPlayer,
                      &ServerPlayer::$setPlayerGameType, void,
                      ::GameType gameType) {
  auto &def = gameModeDef();
  if ((!def.live() && !changed.live()) || gDispatching) {
    return origin(gameType);
  }

  int const from = static_cast<int>(this->getPlayerGameType());
  int const to = static_cast<int>(gameType);

  // Nothing changed, so nothing is asked. The engine sets the current mode
  // again on every respawn and every dimension change.


  std::string snbt = buildSnbt(*this, from, to);

  bool cancelled = false;
  if (def.live() && from != to) {
    gDispatching = true;
    struct Reset {
      ~Reset() { gDispatching = false; }
    } reset;
    cancelled = dispatchHookEventCancellable(def, snbt);
  }
  if (cancelled) {
    // The return is void, so cancelling means not calling origin: the mode
    // does not move and the server sends no change packet.
    return;
  }
  origin(gameType);
  if (changed.live()) dispatchHookEvent(changed, "{" + playerRefSnbt(*this) + ",dim:" +
      snbtNum(static_cast<int>(getDimensionId())) + ",mode:" + snbtNum(static_cast<int>(getPlayerGameType())) + "}");
}

HookEventDef gDef{"PlayerChangeGameModeEvent", installHookSet<PlayerChangeGameModeHook>};
HookEventDef changed{"PlayerModeChangedEvent", installHookSet<PlayerChangeGameModeHook>};
HookEventRegistrar regChanged{changed};
HookEventDef &gameModeDef() { return gDef; }

HookEventRegistrar gReg{gDef};
} // namespace
} // namespace pier::hooks
