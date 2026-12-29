/** Portal spawn decisions are scoped to the portal tick that owns the engine
 * roll. */
#include "ll/api/base/ScopedValue.h"
#include "ll/api/memory/Hook.h"
#include "mc/world/actor/SpawnChecks.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/PortalBlock.h"
#include "mc/world/level/block/VanillaStates.h"
#include "mc/world/level/dimension/Dimension.h"
#include "pier/hooks/hook_events.h"
#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
extern HookEventDef pigZombie, spawnRoll, tickFinished;
struct PortalTick {
  BlockPos pos;
  int dim = 0;
  int axis = 0;
  bool manual = false;
};
thread_local PortalTick *current = nullptr;
std::string payload(PortalTick const &tick, HookEventDef const &def) {
  return "{eventId:\"" + def.idText + "\"," +
         cellFields(tick.dim, tick.pos.x, tick.pos.y, tick.pos.z) +
         ",axis:" + snbtNum(tick.axis) + "}";
}
LL_TYPE_STATIC_HOOK(PortalTickHook, ll::memory::HookPriority::Normal,
                    PortalBlock, &PortalBlock::_tick, void, BlockSource &region,
                    BlockPos const &pos, Random &random) {
  if (!pigZombie.live() && !spawnRoll.live() && !tickFinished.live())
    return origin(region, pos, random);
  auto axis = [&] {
    return region.getBlock(pos)
        .getState<int>(VanillaStates::PortalAxis())
        .value_or(0);
  };
  PortalTick tick{pos, static_cast<int>(region.getDimensionId()), axis()};
  ll::ScopedValue scope(current, &tick);
  origin(region, pos, random);
  if (tick.manual && tickFinished.live()) {
    tick.axis = axis();
    if (tick.axis)
      dispatchHookEvent(tickFinished, payload(tick, tickFinished));
  }
}
LL_TYPE_STATIC_HOOK(PigZombieSpawnHook, ll::memory::HookPriority::Normal,
                    SpawnChecks, &SpawnChecks::canSpawnPigZombieFromPortal,
                    bool, Dimension const &dimension, IRandom &random) {
  if (!current || current->dim != static_cast<int>(dimension.getDimensionId()))
    return origin(dimension, random);
  if (pigZombie.live() &&
      dispatchHookEventCancellable(pigZombie, payload(*current, pigZombie)))
    return false;
  bool allowed = origin(dimension, random);
  if (allowed && spawnRoll.live() &&
      dispatchHookAction(spawnRoll, payload(*current, spawnRoll)) == "manual") {
    current->manual = true;
    return false;
  }
  return allowed;
}
bool install() { return installHookSet<PortalTickHook, PigZombieSpawnHook>(); }
HookEventDef pigZombie{"PortalSpawnPigZombieEvent", install};
HookEventDef spawnRoll{"PortalSpawnRollEvent", install};
HookEventDef tickFinished{"PortalTickFinishedEvent", install};
[[maybe_unused]] HookEventRegistrar
    regPig{pigZombie}, regRoll{spawnRoll}, regTick{tickFinished};
} // namespace
} // namespace pier::hooks
