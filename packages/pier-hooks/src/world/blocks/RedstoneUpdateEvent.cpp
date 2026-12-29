/** Cancellable redstone updates from Bedrock and the optional ILA emitter. */
#ifndef PIER_BUILD_CLIENT

#include "pier/hooks/hook_events.h"

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "ll/api/event/EventBus.h"
#include "ll/api/event/world/WorldEvent.h"
#include "ll/api/memory/Hook.h"
#include "ll/api/mod/ModManagerRegistry.h"

#include "mc/deps/nbt/CompoundTag.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/ObserverBlock.h"
#include "mc/world/level/block/block_events/BlockEventExecutor.h"
#include "mc/world/level/block/block_events/BlockEventManager.h"
#include "mc/world/level/block/block_events/BlockRedstoneUpdateEvent.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "mc/world/redstone/circuit/ChunkCircuitComponentList.h"
#include "mc/world/redstone/circuit/CircuitSystem.h"
#include "mc/world/redstone/circuit/components/BaseCircuitComponent.h"

#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
constexpr std::string_view kIla = "iListenAttentively";
constexpr ll::event::EventIdView kIlaBefore{
    "ila::mc::RedstoneUpdateBeforeEvent"};
ll::event::ListenerPtr ilaListener;
bool installRedstone();
HookEventDef gDef{"RedstoneUpdateEvent", &installRedstone};
[[maybe_unused]] HookEventRegistrar gReg{gDef};

bool cancelled(BlockSource &region, BlockPos const &pos, int strength,
               bool first) {
  auto payload =
      "{\"eventId\":\"RedstoneUpdateEvent\",\"x\":" + snbtNum(pos.x) +
      ",\"y\":" + snbtNum(pos.y) + ",\"z\":" + snbtNum(pos.z) +
      ",\"dim\":" + snbtNum(static_cast<int>(region.getDimensionId())) +
      ",\"strength\":" + snbtNum(strength) +
      ",\"isFirstTime\":" + (first ? "1}" : "0}");
  return dispatchHookEventCancellable(gDef, payload);
}

/** ILA serializes its three event fields. WorldEvent supplies the live
 * dimension. */
class IlaRedstoneListener final : public ll::event::ListenerBase {
public:
  IlaRedstoneListener() : ListenerBase(ll::event::EventPriority::Normal) {}

  void call(ll::event::Event &event) override {
    if (!ilaListener || !gDef.live())
      return;
    auto &world = static_cast<ll::event::WorldEvent &>(event);
    CompoundTag data;
    event.serialize(data);
    auto const &coords = data.at("pos").get<ListTag>();
    BlockPos const pos{static_cast<int>(coords.at(0)),
                       static_cast<int>(coords.at(1)),
                       static_cast<int>(coords.at(2))};
    if (cancelled(world.blockSource(), pos, data.at("strength"),
                  data.at("isFirstTime"))) {
      data["cancelled"] = true;
      event.deserialize(data);
    }
  }
};

void attachIla() {
  if (ilaListener)
    return;
  auto &bus = ll::event::EventBus::getInstance();
  auto listener = std::make_shared<IlaRedstoneListener>();
  if (bus.addListener(listener, kIlaBefore))
    ilaListener = std::move(listener);
}

LL_TYPE_INSTANCE_HOOK(ObserverPulseHook, ll::memory::HookPriority::Normal,
                      ObserverBlock, &ObserverBlock::_updateState, void,
                      BlockSource &region, BlockPos const &pos,
                      PulseCapacitor &component, bool turnOn) {
  if (turnOn && !ilaListener && gDef.live() &&
      cancelled(region, pos, 15, false))
    return;
  origin(region, pos, component, turnOn);
}

/** Bedrock inlines this step in both passes of updateBlocks on the server. */
void updateComponent(BlockSource &region, BlockPos pos,
                     BaseCircuitComponent &component) {
  auto const strength = static_cast<short>(component.getStrength());
  bool const first = component.mIsFirstTime;
  bool const deliver =
      strength != -1 && !(first && component.mIgnoreFirstUpdate);
  if (deliver && gDef.live() &&
      (cancelled(region, pos, strength, first) || component.mRemoved))
    return;
  auto const previous = component.mOldStrength;
  component.setOldStrength(strength);
  if (strength == -1)
    return;
  if (deliver) {
    using namespace BlockEvents;
    auto &block = region.getBlock(pos);
    auto *executor = block.getBlockType().mEventManager->_tryGetExecutor(
        EventType::RedstoneUpdate);
    if (executor) {
      BlockRedstoneUpdateEvent update(pos, region, strength, previous, first);
      static_cast<BlockEventExecutor<BlockRedstoneUpdateEvent> *>(executor)
          ->dispatch(update);
    }
  }
  component.mIsFirstTime = false;
}

LL_TYPE_INSTANCE_HOOK(CircuitUpdateHook, ll::memory::HookPriority::Normal,
                      CircuitSystem, &CircuitSystem::updateBlocks, void,
                      BlockSource &region, BlockPos const &chunkPos) {
  if (ilaListener || !gDef.live())
    return origin(region, chunkPos);
  if (!mHasBeenEvaluated)
    return;
  auto &chunks = mSceneGraph->mActiveComponentsPerChunk;
  auto chunk = chunks.find(chunkPos);
  if (chunk == chunks.end())
    return;

  std::vector<ChunkCircuitComponentList::Item> secondary;
  auto &components = *chunk->second.mComponents;
  // A subscriber can place blocks and grow the component list during dispatch.
  for (std::size_t i = 0; i < components.size(); ++i) {
    auto const item = components[i];
    if (!item.mComponent || item.mComponent->mRemoved ||
        !item.mComponent->needsUpdate())
      continue;
    auto &component = *item.mComponent;
    component.mNeedsUpdate = false;
    if (component.isSecondaryPowered())
      secondary.push_back(item);
    else
      updateComponent(region, item.mPos, component);
  }
  for (auto const &item : secondary) {
    if (!item.mComponent->mRemoved)
      updateComponent(region, item.mPos, *item.mComponent);
  }
}

bool installRedstone() {
  if (CircuitUpdateHook::hook() != 0)
    return false;
  if (ObserverPulseHook::hook() != 0) {
    CircuitUpdateHook::unhook();
    return false;
  }
  auto &mods = ll::mod::ModManagerRegistry::getInstance();
  auto const owner = ll::mod::NativeMod::current()->getName();
  mods.executeOnModEnable([owner](std::string_view name) {
    if (name == kIla) {
      attachIla();
    } else if (name == owner) {
      auto ila = ll::mod::ModManagerRegistry::getInstance().getMod(kIla);
      if (ila && ila->isEnabled())
        attachIla();
    }
  });
  mods.executeOnModDisable([owner](std::string_view name) {
    if ((name == kIla || name == owner) && ilaListener) {
      ll::event::EventBus::getInstance().removeListener(ilaListener,
                                                        kIlaBefore);
      ilaListener.reset();
    }
  });
  if (auto ila = mods.getMod(kIla); ila && ila->isEnabled())
    attachIla();
  return true;
}
} // namespace
} // namespace pier::hooks

#endif // !PIER_BUILD_CLIENT
