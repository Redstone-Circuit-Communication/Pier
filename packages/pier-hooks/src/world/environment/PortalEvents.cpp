/** Synthetic cancellable PortalCreateEvent after engine frame validation.
 * The hook uses PortalBlock::trySpawnPortal, avoiding a duplicate geometry
 * scan. Returning false skips block placement and lets the fire burn out.
 * Payload has dimension and position but no player: dispensers, lightning and
 * spreading fire can also create portals. Frame dimensions are not included.
 */
#include "pier/hooks/hook_events.h"

#include <string>

#include "ll/api/memory/Hook.h"

#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/block/PortalBlock.h"
#include "mc/world/level/dimension/DimensionType.h"

#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
HookEventDef &portalCreateDef(); // Forward declaration

std::string buildSnbt(::BlockSource &region, ::BlockPos const &pos) {
  return "{\"eventId\":\"PortalCreateEvent\""
         ",\"dim\":" +
         snbtNum(static_cast<int>(region.getDimensionId())) +
         ",\"x\":" + snbtNum(pos.x) + ",\"y\":" + snbtNum(pos.y) +
         ",\"z\":" + snbtNum(pos.z) + "}";
}

LL_TYPE_STATIC_HOOK(PortalCreateHook, ll::memory::HookPriority::Normal,
                    PortalBlock, PortalBlock::trySpawnPortal, bool,
                    ::BlockSource &region, ::BlockPos const &pos) {
  auto &def = portalCreateDef();
  if (!def.live())
    return origin(region, pos);

  if (dispatchHookEventCancellable(def, buildSnbt(region, pos))) {
    // False is what the engine itself returns for a frame that does not
    // form a portal, so every caller upstream already handles it.
    return false;
  }
  return origin(region, pos);
}

HookEventDef gDef{"PortalCreateEvent",
                  [] { return PortalCreateHook::hook() == 0; }};
HookEventDef &portalCreateDef() { return gDef; }

[[maybe_unused]] HookEventRegistrar gReg{gDef};
} // namespace
} // namespace pier::hooks
