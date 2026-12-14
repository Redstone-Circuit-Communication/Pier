/** Synthetic PlayerChangeDimensionEvent at the single transfer funnel.
 * It dispatches before origin while the player is still in the old dimension.
 * Cancellation drops the untouched request; redirecting changes its target id
 * and location for the engine to apply. Subscribers must not teleport from the
 * callback, which would re-enter the hook. Scalar TypedStorage fields are plain
 * values; wrapped fields such as mToLocation require get().
 */
#include "pier/hooks/hook_events.h"

#include <cmath>
#include <string>
#include <utility>

#include "ll/api/memory/Hook.h"

#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/ecs/gamerefs_entity/EntityContext.h"
#include "mc/entity/components/PlayerChangeDimensionRequestComponent.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/level/ChangeDimensionRequest.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/PlayerDimensionTransferManager.h"
#include "mc/world/level/PlayerDimensionTransferer.h"
#include "mc/world/level/dimension/DimensionType.h"

#include "pier/host/spi.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
HookEventDef &changeDimDef();
HookEventDef &changedDimDef();
HookEventDef &transferDef();
HookEventDef &acceptedDef();

thread_local bool gDispatching = false;
struct DispatchScope {
  DispatchScope() { gDispatching = true; }
  ~DispatchScope() { gDispatching = false; }
};

std::string buildSnbt(::Player const &player,
                      ::ChangeDimensionRequest const &req, char const *id,
                      bool defaultLanding = false) {
  ::Vec3 const &to = req.mToLocation.get();
  auto const from = player.getFeetPos();
  return std::string{"{\"eventId\":\""} + id +
         "\""
         ",\"from_x\":" +
         snbtDouble(from.x) + ",\"from_y\":" + snbtDouble(from.y) +
         ",\"from_z\":" + snbtDouble(from.z) +
         ",\"from\":" + snbtNum(req.mFromDimensionId->mValue) +
         ",\"to\":" + snbtNum(req.mToDimensionId->mValue) +
         ",\"to_x\":" + snbtDouble(to.x) + ",\"to_y\":" + snbtDouble(to.y) +
         ",\"to_z\":" + snbtDouble(to.z) +
         ",\"use_portal\":" + snbtNum(req.mUsePortal ? 1 : 0) +
         ",\"default_landing\":" + snbtNum(defaultLanding ? 1 : 0) +
         ",\"respawn\":" + snbtNum(req.mRespawn ? 1 : 0) + "," +
         playerRefSnbt(player) + "}";
}

LL_TYPE_INSTANCE_HOOK(PlayerChangeDimensionHook,
                      ll::memory::HookPriority::Normal, Level,
                      &Level::$requestPlayerChangeDimension, void,
                      ::Player &player,
                      ::ChangeDimensionRequest &&changeRequest) {
  auto &def = changeDimDef();
  auto &gate = transferDef();
  // A recursive cross-world move cannot bypass the final gate. Without a
  // final gate preserve the legacy observation semantics for other consumers.
  if (gDispatching) {
    if (!gate.live())
      origin(player, std::move(changeRequest));
    return;
  }
  {
    DispatchScope scope;
    bool exact = false;
    if (def.live()) {
      auto decision = dispatchHookEventDecided(
          def, buildSnbt(player, changeRequest, "PlayerChangeDimensionEvent"));
      if (decision.cancelled)
        return;
      if (decision.redirect.hasDimension)
        changeRequest.mToDimensionId.get() =
            ::DimensionType{decision.redirect.dimension};
      if (decision.redirect.hasPosition) {
        changeRequest.mToLocation.get() = ::Vec3{
            decision.redirect.x, decision.redirect.y, decision.redirect.z};
        exact = true;
      }
    }
    if (gate.live()) {
      bool const defaultLanding =
          !exact && changeRequest.mUsePortal && !changeRequest.mRespawn;
      auto const result = dispatchHookEventDecided(
          gate, buildSnbt(player, changeRequest, "PlayerDimensionTransferEvent",
                          defaultLanding));
      if (result.cancelled)
        return;
      auto const &point = result.redirect;
      // Admission already checked the final dimension. Only a default portal
      // landing can be replaced here; explicit teleports and respawn stay
      // native.
      if (defaultLanding && point.hasPosition && std::isfinite(point.x) &&
          std::isfinite(point.y) && std::isfinite(point.z)) {
        changeRequest.mToLocation.get() = ::Vec3{point.x, point.y, point.z};
        changeRequest.mUsePortal = false;
      }
    }
  }
  origin(player, std::move(changeRequest));
}

// Capture the source before the engine consumes the request. A void return
// alone is not acceptance: in particular the manager may decline to queue it.
LL_TYPE_INSTANCE_HOOK(
    PlayerTransferAcceptedHook, ll::memory::HookPriority::Normal,
    PlayerDimensionTransferManager,
    &PlayerDimensionTransferManager::requestPlayerChangeDimension, void,
    ::Player const &player, ::ChangeDimensionRequest &&req) {
  auto &def = acceptedDef();
  if (!def.live())
    return origin(player, std::move(req));
  auto const from = player.getDimensionId();
  auto const to = req.mToDimensionId.get();
  auto const payload =
      buildSnbt(player, req, "PlayerDimensionTransferAcceptedEvent");
  origin(player, std::move(req));
  auto queued = player.getEntityContext()
                    .tryGetComponent<PlayerChangeDimensionRequestComponent>();
  if ((queued && queued->mRequest->mToDimensionId.get() == to) ||
      (from != to && player.getDimensionId() == to))
    dispatchHookEvent(def, payload);
}

HookEventDef gDef{"PlayerChangeDimensionEvent",
                  installHookSet<PlayerChangeDimensionHook>};
HookEventDef gTransfer{"PlayerDimensionTransferEvent",
                       installHookSet<PlayerChangeDimensionHook>};
HookEventDef &changeDimDef() { return gDef; }
HookEventDef &transferDef() { return gTransfer; }

HookEventDef gAccepted{"PlayerDimensionTransferAcceptedEvent",
                       installHookSet<PlayerTransferAcceptedHook>};
HookEventDef &acceptedDef() { return gAccepted; }
HookEventRegistrar gReg{gDef}, gTransferReg{gTransfer}, gAcceptedReg{gAccepted};

LL_TYPE_INSTANCE_HOOK(PlayerDimensionChangedHook,
                      ll::memory::HookPriority::Normal, Player,
                      &Player::fireDimensionChangedEvent, void,
                      ::DimensionType from, ::DimensionType to) {
  // DIAGNOSTIC, not for release: is this called, and where is the player when
  // it is.
  hostLogger().info(
      "[dim-diag] fireDimensionChangedEvent player={} from={} to={} now={}",
      getRealName(), static_cast<int>(from), static_cast<int>(to),
      static_cast<int>(getDimensionId()));
  origin(from, to);
  auto &def = changedDimDef();
  if (def.live() &&
      static_cast<int>(getDimensionId()) == static_cast<int>(to)) {
    auto const payload = "{\"from\":" + snbtNum(static_cast<int>(from)) +
                         ",\"to\":" + snbtNum(static_cast<int>(to)) + "," +
                         playerRefSnbt(*this) + "}";
    dispatchHookEvent(def, payload);
  }
}
HookEventDef gAfter{"PlayerChangedDimensionEvent",
                    [] { return PlayerDimensionChangedHook::hook() == 0; }};
HookEventDef &changedDimDef() { return gAfter; }
HookEventRegistrar gAfterReg{gAfter};

// DIAGNOSTIC, not for release: logs the end of every transfer, always
// installed.
LL_TYPE_INSTANCE_HOOK(FinalizeDimensionDiag, ll::memory::HookPriority::Normal,
                      PlayerDimensionTransferer,
                      &PlayerDimensionTransferer::_finalizeDimensionChange,
                      void, ::Player &player,
                      ::ChangeDimensionRequest const &req) {
  hostLogger().info("[dim-diag] _finalizeDimensionChange before player={} "
                    "from={} to={} now={}",
                    player.getRealName(),
                    static_cast<int>(req.mFromDimensionId->mValue),
                    static_cast<int>(req.mToDimensionId->mValue),
                    static_cast<int>(player.getDimensionId()));
  origin(player, req);
  hostLogger().info(
      "[dim-diag] _finalizeDimensionChange after player={} now={}",
      player.getRealName(), static_cast<int>(player.getDimensionId()));
}

void installDimensionDiag() {
  if (FinalizeDimensionDiag::hook() != 0)
    hostLogger().error("[dim-diag] could not attach _finalizeDimensionChange");
  else
    hostLogger().info("[dim-diag] _finalizeDimensionChange attached");
}
spi::BootstrapReg gDimensionDiag{{46, "dim-diag", &installDimensionDiag}};
} // namespace
} // namespace pier::hooks
