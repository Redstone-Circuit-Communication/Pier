/** Machine inventory debits are scoped to the dispenser or dropper being
 * activated. */
#include "ll/api/base/ScopedValue.h"
#include "ll/api/memory/Hook.h"
#include "mc/world/Container.h"
#include "mc/world/item/FertilizerItem.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/block/DispenserBlock.h"
#include "mc/world/level/block/DropperBlock.h"
#include "mc/world/level/block/actor/DispenserBlockActor.h"
#include "mc/world/level/block/actor/DropperBlockActor.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "pier/hooks/hook_events.h"
#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
extern HookEventDef itemCost;
struct Activation {
  BlockSource &region;
  BlockPos pos;
  Container *source = nullptr;
  bool transferred = false;
  int fertilizerSlot = -1;
  int deferredSlot = -1;
  int deferredCount = 0;
};
thread_local Activation *active = nullptr;
template <class F> void activate(BlockSource &region, BlockPos pos, F run) {
  if (!itemCost.live())
    return run();
  auto source = region.tryGetContainer(pos);
  Activation activation{region, pos, source ? &*source : nullptr};
  ll::ScopedValue scope(active, &activation);
  run();
}
bool keepCost(Container &source, int slot, int count) {
  if (!active || &source != active->source || active->transferred ||
      !itemCost.live() || slot < 0 || slot >= source.getContainerSize())
    return false;
  auto const &stack = source.getItem(slot);
  if (stack.isNull())
    return false;
  auto const &pos = active->pos;
  auto payload = "{" +
                 cellFields(static_cast<int>(active->region.getDimensionId()),
                            pos.x, pos.y, pos.z) +
                 ",slot:" + snbtNum(slot) + ",count:" + snbtNum(count) +
                 ",item:\"" + snbtEscape(stack.getTypeName()) + "\"}";
  ll::ScopedValue scope(active, nullptr);
  return dispatchHookAction(itemCost, payload) == "keep";
}
LL_TYPE_INSTANCE_HOOK(DispenserActivation, ll::memory::HookPriority::Normal,
                      DispenserBlock, &DispenserBlock::$dispenseFrom, void,
                      BlockSource &region, BlockPos const &pos) {
  activate(region, pos, [&] { origin(region, pos); });
}
LL_TYPE_INSTANCE_HOOK(DropperActivation, ll::memory::HookPriority::Normal,
                      DropperBlock, &DropperBlock::$dispenseFrom, void,
                      BlockSource &region, BlockPos const &pos) {
  activate(region, pos, [&] { origin(region, pos); });
}
LL_TYPE_INSTANCE_HOOK(RemoveCost, ll::memory::HookPriority::Normal, Container,
                      &Container::$removeItem, void, int slot, int count) {
  if (keepCost(*this, slot, count)) {
    active->deferredSlot = slot;
    active->deferredCount = count;
    return;
  }
  origin(slot, count);
}
LL_TYPE_STATIC_HOOK(TransferToContainer, ll::memory::HookPriority::Normal,
                    DropperBlockActor,
                    &DropperBlockActor::_tryMoveInItemsAndDepleteStack, bool,
                    Container &target, ItemStack &item, int limit, int slot,
                    int face) {
  auto result = origin(target, item, limit, slot, face);
  if (result && active && &target != active->source)
    active->transferred = true;
  return result;
}
LL_TYPE_INSTANCE_HOOK(ReturnContainerItem, ll::memory::HookPriority::Normal,
                      Container, &Container::$addItemToFirstEmptySlot, bool,
                      ItemStack const &stack) {
  if (active && this == active->source && active->deferredSlot >= 0) {
    int slot = std::exchange(active->deferredSlot, -1);
    int count = active->deferredCount;
    ll::ScopedValue scope(active, nullptr);
    removeItem(slot, count);
  }
  return origin(stack);
}
LL_TYPE_INSTANCE_HOOK(Fertilize, ll::memory::HookPriority::Normal,
                      FertilizerItem, &FertilizerItem::$dispense, bool,
                      BlockSource &region, Container &container, int slot,
                      Vec3 const &pos, uchar face) {
  if (!active || &container != active->source)
    return origin(region, container, slot, pos, face);
  ll::ScopedValue scope(active->fertilizerSlot, slot);
  return origin(region, container, slot, pos, face);
}
LL_TYPE_INSTANCE_HOOK(FertilizerWrite, ll::memory::HookPriority::Normal,
                      DispenserBlockActor, &DispenserBlockActor::$setItem, void,
                      int slot, ItemStack const &stack) {
  if (active && active->fertilizerSlot == slot &&
      keepCost(*static_cast<Container *>(thisFor<Container>()), slot, 1))
    return;
  origin(slot, stack);
}
HookEventDef itemCost{
    "MachineItemCostEvent",
    installHookSet<DispenserActivation, DropperActivation, RemoveCost,
                   TransferToContainer, ReturnContainerItem, Fertilize,
                   FertilizerWrite>};
[[maybe_unused]] HookEventRegistrar registration{itemCost};
} // namespace
} // namespace pier::hooks
