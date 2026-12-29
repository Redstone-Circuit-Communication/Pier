/** Block destruction decisions share the engine's piston, drops and explosion
 * contexts. */
#include "ll/api/base/ScopedValue.h"
#include "ll/api/memory/Hook.h"
#include "mc/util/Random.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/level/BlockDestroySound.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Explosion.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockChangeContext.h"
#include "mc/world/level/block/ResourceDrops.h"
#include "mc/world/level/block/ResourceDropsContext.h"
#include "mc/world/level/block/actor/MovingBlockActor.h"
#include "mc/world/level/block/actor/PistonBlockActor.h"
#include "pier/hooks/hook_events.h"
#include "pier/support/snbt.h"
#include <algorithm>
#include <optional>

namespace pier::hooks {
namespace {
extern HookEventDef destroyEvent, loot, movingDrops, pistonPart;
std::string blockFields(BlockSource &region, BlockPos const &pos,
                        Block const &block) {
  return cellFields(static_cast<int>(region.getDimensionId()), pos.x, pos.y,
                    pos.z) +
         ",block:\"" + snbtEscape(block.getTypeName()) + "\"";
}
thread_local PistonBlockActor *piston = nullptr;
struct PartDrop {
  BlockPos pos;
  struct Context {
    ResourceDropsCause cause;
    float radius;
    ItemStack tool;
  };
  std::optional<Context> primary;
};
thread_local PartDrop *pending = nullptr;
LL_TYPE_INSTANCE_HOOK(PistonMoveHook, ll::memory::HookPriority::Normal,
                      PistonBlockActor, &PistonBlockActor::_spawnMovingBlocks,
                      void, BlockSource &region) {
  ll::ScopedValue scope(piston, this);
  origin(region);
}
LL_TYPE_INSTANCE_HOOK(LevelDestroyBlockHook, ll::memory::HookPriority::Normal,
                      Level, &Level::$destroyBlock, bool, BlockSource &region,
                      BlockPos const &pos, bool drops,
                      BlockChangeContext const &change,
                      BlockDestroySound sound) {
  auto normal = [&] { return origin(region, pos, drops, change, sound); };
  if (!destroyEvent.live() && !(piston && pistonPart.live()))
    return normal();
  auto const &block = region.getBlock(pos);
  auto fields = blockFields(region, pos, block);
  if (destroyEvent.live() &&
      dispatchHookEventCancellable(
          destroyEvent, "{eventId:\"BlockDestroyEvent\"," + fields +
                            ",dropResources:" + (drops ? "1}" : "0}")))
    return false;
  BlockPos other;
  if (!piston || !pistonPart.live() ||
      !block.getBlockType().getSecondPart(region, pos, other))
    return normal();
  auto second = ",second:[" + snbtNum(other.x) + "," + snbtNum(other.y) + "," +
                snbtNum(other.z) + "]}";
  if (dispatchHookAction(pistonPart, "{" + fields + second) != "drop_secondary")
    return normal();
  PartDrop operation{pos};
  bool removed;
  {
    ll::ScopedValue scope(pending, &operation);
    removed = normal();
  }
  auto const &part = region.getBlock(other);
  if (!removed || !operation.primary ||
      &part.getBlockType() == &block.getBlockType())
    return removed;
  auto const &[cause, radius, tool] = *operation.primary;
  ResourceDropsContext context{
      cause, radius, tool, pos, region.getDimensionId(), region};
  auto &random = region.getLevel().getRandom();
  auto spawn = [&](Block const &b) {
    b.getBlockType().spawnResources(region, other, b, random, context, nullptr);
  };
  spawn(part);
  spawn(region.getLiquidBlock(other));
  region.removeBlock(other, change);
  std::erase(piston->mBreakBlocks.get(), other);
  return removed;
}
LL_TYPE_INSTANCE_HOOK(LootHook, ll::memory::HookPriority::Normal, BlockType,
                      &BlockType::getResourceDrops, ResourceDrops,
                      Block const &block, IRandom &random,
                      ResourceDropsContext const &context) {
  if (loot.live()) {
    auto const &pos = context.mBlockPos.get();
    auto fields = cellFields(static_cast<int>(context.mDimensionType.get()),
                             pos.x, pos.y, pos.z);
    auto action = dispatchHookAction(
        loot, "{" + fields + ",block:\"" + snbtEscape(block.getTypeName()) +
                  "\",cause:" + snbtNum(static_cast<int>(context.mCause)) +
                  "}");
    if (action == "self_item" || action == "none") {
      ResourceDrops result{};
      if (action == "self_item")
        result.mItems->emplace_back().reinit(block, 1);
      return result;
    }
  }
  return origin(block, random, context);
}
Block const *unwrap(BlockSource &region, BlockPos const &pos,
                    Block const &block) {
  if (!movingDrops.live() || block.getTypeName() != "minecraft:moving_block")
    return nullptr;
  if (dispatchHookAction(movingDrops, "{" + blockFields(region, pos, block) +
                                          "}") != "unwrap")
    return nullptr;
  auto *actor = region.getBlockEntity(pos);
  if (!actor || actor->getType() != BlockActorType::MovingBlock)
    return nullptr;
  auto &moving = static_cast<MovingBlockActor &>(*actor);
  auto *wrapped = moving.mWrappedBlock;
  if (!wrapped || wrapped->getTypeName() == block.getTypeName())
    return nullptr;
  if (!region.setBlock(pos, *wrapped, 3, moving.mWrappedBlockActor, nullptr,
                       BlockChangeContext{}))
    return nullptr;
  return &region.getBlock(pos);
}
LL_TYPE_INSTANCE_HOOK(SpawnResourcesHook, ll::memory::HookPriority::Normal,
                      BlockType, &BlockType::spawnResources, void,
                      BlockSource &region, BlockPos const &pos,
                      Block const &block, IRandom &random,
                      ResourceDropsContext const &context, Actor const *actor) {
  if (pending && !pending->primary && pending->pos == pos)
    pending->primary.emplace(context.mCause, context.mExplosionRadius,
                             context.mUsedItem);
  if (auto *wrapped = unwrap(region, pos, block))
    return wrapped->getBlockType().spawnResources(region, pos, *wrapped, random,
                                                  context, actor);
  origin(region, pos, block, random, context, actor);
}
LL_TYPE_STATIC_HOOK(ExplosionDropsHook, ll::memory::HookPriority::Normal,
                    Explosion,
                    &Explosion::_spawnExtraResourcesAndMergeItemDropsForBlock,
                    void, BlockSource &region, BlockPos const &pos,
                    Block const &block, IRandom &random,
                    ResourceDropsContext const &context,
                    std::vector<std::pair<ItemStack, BlockPos>> &items) {
  auto *wrapped = unwrap(region, pos, block);
  origin(region, pos, wrapped ? *wrapped : block, random, context, items);
}
HookEventDef destroyEvent{"BlockDestroyEvent",
                          installHookSet<LevelDestroyBlockHook>};
HookEventDef loot{"BlockLootEvent", installHookSet<LootHook>};
HookEventDef movingDrops{"MovingBlockDropsEvent", [] {
                           return installHookSet<SpawnResourcesHook>() &&
                                  installHookSet<ExplosionDropsHook>();
                         }};
HookEventDef pistonPart{"PistonPartBreakEvent", [] {
                          return installHookSet<LevelDestroyBlockHook>() &&
                                 installHookSet<SpawnResourcesHook>() &&
                                 installHookSet<PistonMoveHook>();
                        }};
[[maybe_unused]] HookEventRegistrar regDestroy{destroyEvent}, regLoot{loot},
    regMoving{movingDrops}, regPart{pistonPart};
} // namespace
} // namespace pier::hooks
