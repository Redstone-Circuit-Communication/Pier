/** Synthetic PlayerChangeDimensionEvent at the single transfer funnel.
 * It dispatches before origin while the player is still in the old dimension.
 * Cancellation drops the untouched request; redirecting changes its target id
 * and location for the engine to apply. Subscribers must not teleport from the
 * callback, which would re-enter the hook. Scalar TypedStorage fields are plain
 * values; wrapped fields such as mToLocation require get().
 */
#include "pier/hooks/hook_events.h"

#include <string>
#include <utility>

#include "ll/api/memory/Hook.h"

#include "mc/deps/core/math/Vec3.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/level/ChangeDimensionRequest.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/dimension/DimensionType.h"

#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
HookEventDef &changeDimDef(); // Forward declaration

/** A subscriber may still teleport in response, and that funnels back through
 *  requestPlayerChangeDimension. Re-entry passes straight through. */
bool gDispatching = false;

std::string buildSnbt(::Player &player, ::ChangeDimensionRequest const &req) {
  ::Vec3 const &to = req.mToLocation.get();
  return "{\"eventId\":\"PlayerChangeDimensionEvent\""
         ",\"from\":" +
         snbtNum(req.mFromDimensionId->mValue) +
         ",\"to\":" + snbtNum(req.mToDimensionId->mValue) +
         ",\"to_x\":" + snbtDouble(to.x) + ",\"to_y\":" + snbtDouble(to.y) +
         ",\"to_z\":" + snbtDouble(to.z) +
         ",\"use_portal\":" + snbtNum(req.mUsePortal ? 1 : 0) +
         ",\"respawn\":" + snbtNum(req.mRespawn ? 1 : 0) + "," +
         playerRefSnbt(player) + "}";
}

LL_TYPE_INSTANCE_HOOK(PlayerChangeDimensionHook,
                      ll::memory::HookPriority::Normal, Level,
                      &Level::$requestPlayerChangeDimension, void,
                      ::Player &player,
                      ::ChangeDimensionRequest &&changeRequest) {
  auto &def = changeDimDef();
  if (!def.live() || gDispatching) {
    return origin(player, std::move(changeRequest));
  }

  // The request is read before forwarding: origin() takes it by rvalue
  // reference and is free to empty it.
  std::string const snbt = buildSnbt(player, changeRequest);

  Decision decision;
  {
    gDispatching = true;
    decision = dispatchHookEventDecided(def, snbt);
    gDispatching = false;
  }

  if (decision.cancelled)
    return;

  if (decision.redirect.hasDimension) {
    changeRequest.mToDimensionId.get() =
        ::DimensionType{decision.redirect.dimension};
  }
  if (decision.redirect.hasPosition) {
    changeRequest.mToLocation.get() =
        ::Vec3{decision.redirect.x, decision.redirect.y, decision.redirect.z};
  }
  return origin(player, std::move(changeRequest));
}

HookEventDef gDef{"PlayerChangeDimensionEvent",
                  [] { return PlayerChangeDimensionHook::hook() == 0; }};
HookEventDef &changeDimDef() { return gDef; }

HookEventRegistrar gReg{gDef};
} // namespace
} // namespace pier::hooks
