/** Piston collisions and falling-block teleports with per-operation decisions.
 */
#include "ll/api/memory/Hook.h"
#include "mc/legacy/ActorUniqueID.h"
#include "mc/world/actor/item/FallingBlockActor.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/actor/MovingBlockActor.h"
#include "pier/hooks/hook_events.h"
#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
extern HookEventDef collision, fallingTeleport;
LL_TYPE_INSTANCE_HOOK(MovingCollisionHook, ll::memory::HookPriority::Normal,
                      MovingBlockActor, &MovingBlockActor::moveCollidedEntities,
                      void, PistonBlockActor &piston, BlockSource &region) {
  if (!collision.live() || !mWrappedBlock)
    return origin(piston, region);
  BlockPos const pos = getPosition();
  auto const fields = cellFields(static_cast<int>(region.getDimensionId()),
                                 pos.x, pos.y, pos.z);
  bool slime = mWrappedBlock->hasProperty(BlockProperty::Slime);
  auto action = dispatchHookAction(
      collision, "{" + fields + ",block:\"" +
                     snbtEscape(mWrappedBlock->getTypeName()) +
                     "\",slime:" + (slime ? "1b}" : "0b}"));
  if (action != "preserve_axes")
    return origin(piston, region);
  auto [box, other] = _getWrappedBlockCollisionShapes(region);
  box.merge(other);
  std::vector<std::pair<ActorUniqueID, Vec3>> velocities;
  for (Actor *actor : region.fetchEntities(nullptr, box, false, false))
    velocities.emplace_back(actor->getOrCreateUniqueID(), actor->getPosDelta());
  origin(piston, region);
  for (auto const &[id, previous] : velocities) {
    auto *actor = region.getLevel().fetchEntity(id, false);
    if (!actor)
      continue;
    auto &velocity =
        actor->mBuiltInComponents->mStateVectorComponent->mPosDelta.get();
    if (velocity.x == 0)
      velocity.x = previous.x;
    if (velocity.y == 0)
      velocity.y = previous.y;
    if (velocity.z == 0)
      velocity.z = previous.z;
  }
}
LL_TYPE_INSTANCE_HOOK(FallingTeleportHook, ll::memory::HookPriority::Normal,
                      FallingBlockActor, &FallingBlockActor::$teleportTo, void,
                      Vec3 const &pos, bool stopRiding, int cause,
                      int sourceType, bool keepVelocity) {
  if (fallingTeleport.live() &&
      dispatchHookAction(
          fallingTeleport,
          "{actor:" + snbtNum(getOrCreateUniqueID().rawID) +
              "L,dim:" + snbtNum(static_cast<int>(getDimensionId())) +
              ",x:" + snbtDouble(pos.x) + ",y:" + snbtDouble(pos.y) +
              ",z:" + snbtDouble(pos.z) + ",cause:" + snbtNum(cause) + "}") ==
          "keep_falling")
    mState = State::Falling;
  origin(pos, stopRiding, cause, sourceType, keepVelocity);
}
HookEventDef collision{"PistonCollisionEvent",
                       installHookSet<MovingCollisionHook>};
HookEventDef fallingTeleport{"FallingBlockTeleportEvent",
                             installHookSet<FallingTeleportHook>};
[[maybe_unused]] HookEventRegistrar
    regCollision{collision}, regTeleport{fallingTeleport};
} // namespace
} // namespace pier::hooks
