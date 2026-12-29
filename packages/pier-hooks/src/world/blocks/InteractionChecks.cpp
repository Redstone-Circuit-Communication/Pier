/** Placement and container decisions during the enclosing engine call. */
#include "ll/api/base/ScopedValue.h"
#include "ll/api/memory/Hook.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/gamemode/GameMode.h"
#include "mc/world/gamemode/InteractionResult.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/actor/ChestBlockActor.h"
#include "pier/hooks/hook_events.h"
#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
extern HookEventDef placement, chest;
std::string location(BlockSource &region, BlockPos pos) {
  return "\"dim\":" + snbtNum(static_cast<int>(region.getDimensionId())) +
         ",\"x\":" + snbtNum(pos.x) + ",\"y\":" + snbtNum(pos.y) +
         ",\"z\":" + snbtNum(pos.z);
}
LL_TYPE_INSTANCE_HOOK(PlacementHook, ll::memory::HookPriority::Normal,
                      BlockSource, &BlockSource::$mayPlace, bool,
                      Block const &block, BlockPos const &pos, uchar face,
                      Actor const *actor, bool ignore, Vec3 click) {
  if (placement.live()) {
    auto action = dispatchHookAction(
        placement,
        "{" + location(*this, pos) + ",\"face\":" + snbtNum(face) +
            ",\"block\":\"" + snbtEscape(block.getTypeName()) +
            "\",\"actor\":" +
            snbtNum(actor ? actor->getOrCreateUniqueID().rawID : 0) +
            (actor && actor->isPlayer()
                 ? "," + playerRefSnbt(static_cast<Player const &>(*actor))
                 : "") +
            "}",
        "deny");
    if (action == "allow" || action == "deny")
      return action == "allow";
    if (action == "ignore_entities")
      ignore = true;
    if (action == "test_as_stone") {
      auto stone = Block::tryGetFromRegistry("minecraft:stone");
      if (stone)
        return origin(*stone, pos, face, actor, ignore, click);
    }
  }
  return origin(block, pos, face, actor, ignore, click);
}
thread_local Player *interacting = nullptr;
LL_TYPE_INSTANCE_HOOK(UseOnContext, ll::memory::HookPriority::Normal, GameMode,
                      &GameMode::$useItemOn, InteractionResult, ItemStack &item,
                      BlockPos const &pos, uchar face, Vec3 const &hit,
                      HandSlot hand, Block const *target, bool first) {
  if (!chest.live())
    return origin(item, pos, face, hit, hand, target, first);
  ll::ScopedValue scope(interacting, &mPlayer);
  return origin(item, pos, face, hit, hand, target, first);
}
LL_TYPE_INSTANCE_HOOK(ChestOpenHook, ll::memory::HookPriority::Normal,
                      ChestBlockActor, &ChestBlockActor::$_canOpenThis, bool,
                      BlockSource &region) {
  auto allowed = origin(region);
  if (!chest.live())
    return allowed;
  auto payload = "{" + location(region, getPosition()) +
                 ",\"allowed\":" + (allowed ? "1b" : "0b");
  if (interacting)
    payload += "," + playerRefSnbt(*interacting);
  auto action = dispatchHookAction(chest, payload + "}", "deny");
  return action == "allow" || (allowed && action != "deny");
}
HookEventDef placement{"PlacementCheckEvent",
                       [] { return PlacementHook::hook() == 0; }};
HookEventDef chest{"ChestOpenCheckEvent", [] {
                     if (UseOnContext::hook() != 0)
                       return false;
                     if (ChestOpenHook::hook() == 0)
                       return true;
                     UseOnContext::unhook();
                     return false;
                   }};
[[maybe_unused]] HookEventRegistrar regPlacement{placement}, regChest{chest};
} // namespace
} // namespace pier::hooks
