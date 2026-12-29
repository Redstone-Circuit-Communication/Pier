/** Hopper inventory changes and item consumption during an active transfer. */
#include "pier/hooks/hook_events.h"

#include <string>

#include "ll/api/base/ScopedValue.h"
#include "ll/api/memory/Hook.h"

#include "mc/deps/shared_types/legacy/ContainerType.h"
#include "mc/world/Container.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/block/actor/HopperBlockActor.h"
#include "mc/world/level/dimension/DimensionType.h"

#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
HookEventDef &hopperDef(); // Forward declaration, used by the hook body

extern HookEventDef write;
struct Transfer {
  Hopper *hopper;
  BlockSource *region;
  int face;
};
thread_local Transfer *transfer = nullptr;
LL_TYPE_INSTANCE_HOOK(HopperMoveHook, ll::memory::HookPriority::Normal, Hopper,
                      &Hopper::_tryMoveItems, bool, BlockSource &region,
                      Container &container, Vec3 const &pos, int face,
                      bool push) {
  if (!write.live())
    return origin(region, container, pos, face, push);
  Transfer here{this, &region, face};
  ll::ScopedValue scope(transfer, &here);
  return origin(region, container, pos, face, push);
}

LL_TYPE_INSTANCE_HOOK(HopperSetItemHook, ll::memory::HookPriority::Normal,
                      HopperBlockActor, &HopperBlockActor::$setItem, void,
                      int slot, ::ItemStack const &item) {
  auto &def = hopperDef();
  if (!def.live() && (!write.live() || !transfer)) {
    origin(slot, item); // Installed but idle
    return;
  }

  // The virtual entry receives the Container base subobject.
  auto *hopper = thisFor<Container>();
  if (hopper->mContainerType != SharedTypes::Legacy::ContainerType::Hopper ||
      slot < 0 || slot >= 5) {
    return origin(slot, item);
  }

  auto const &pos = hopper->getPosition();
  bool consume = false;
  if (write.live() && transfer &&
      transfer->hopper == static_cast<Hopper *>(hopper) && !item.isNull()) {
    auto payload =
        "{\"dim\":" +
        snbtNum(static_cast<int>(transfer->region->getDimensionId())) +
        ",\"x\":" + snbtNum(pos.x) + ",\"y\":" + snbtNum(pos.y) +
        ",\"z\":" + snbtNum(pos.z) + ",\"face\":" + snbtNum(transfer->face) +
        ",\"slot\":" + snbtNum(slot) + ",\"count\":" + snbtNum(item.mCount) +
        ",\"item\":\"" + snbtEscape(item.getTypeName()) +
        "\",\"custom_name\":\"" + snbtEscape(item.getCustomName()) +
        "\",\"display_name\":\"" + snbtEscape(item.getName()) + "\"}";
    consume = dispatchHookAction(write, payload) == "consume";
  }
  auto const &replacement = consume ? ItemStack::EMPTY_ITEM() : item;
  if (!def.live())
    return origin(slot, replacement);
  int oldCount = 0;
  std::string oldName;
  {
    ItemStack const &prev = hopper->mItems[slot];
    oldCount = prev.mCount;
    if (oldCount > 0)
      oldName = prev.getTypeName();
  }
  origin(slot, replacement);

  ItemStack const &now = hopper->mItems[slot];
  int newCount = now.mCount;
  std::string newName = newCount > 0 ? now.getTypeName() : std::string{};

  std::string snbt =
      "{\"eventId\":\"HopperTransferEvent\""
      ",\"x\":" +
      snbtNum(pos.x) + ",\"y\":" + snbtNum(pos.y) + ",\"z\":" + snbtNum(pos.z) +
      ",\"slot\":" + snbtNum(slot) + ",\"item\":\"" + snbtEscape(newName) +
      "\",\"count\":" + snbtNum(newCount) + ",\"old_item\":\"" +
      snbtEscape(oldName) + "\",\"old_count\":" + snbtNum(oldCount) + "}";
  dispatchHookEvent(def, snbt);
}

bool installSlotWrite() {
  static bool installed = false;
  if (!installed)
    installed = HopperSetItemHook::hook() == 0;
  return installed;
}
HookEventDef gDef{"HopperTransferEvent", installSlotWrite};
HookEventDef write{"HopperSlotWriteEvent", [] {
                     return installSlotWrite() && HopperMoveHook::hook() == 0;
                   }};
[[maybe_unused]] HookEventRegistrar regWrite{write};
HookEventDef &hopperDef() { return gDef; }

[[maybe_unused]] HookEventRegistrar gReg{gDef};
} // namespace
} // namespace pier::hooks
