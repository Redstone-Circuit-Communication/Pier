/** Reports village registration and ticking on the server thread. */
#include "ll/api/base/ScopedValue.h"
#include "ll/api/memory/Hook.h"
#include "ll/api/thread/ServerThreadExecutor.h"
#include "mc/world/actor/ai/village/Village.h"
#include "mc/world/actor/ai/village/VillageManager.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/ILevel.h"
#include "mc/world/level/Tick.h"
#include "mc/world/level/dimension/Dimension.h"
#include "pier/hooks/hook_events.h"
#include "pier/support/snbt.h"
#include <memory>
#include <mutex>
#include <optional>
#include <vector>

namespace pier::hooks {
namespace {
extern HookEventDef villageTick, villageAdded;

void reportRegistered(int dim, mce::UUID const &id, bool restored) {
  dispatchHookEvent(villageAdded,
                    "{uuid:\"" + id.asString() + "\",dim:" + snbtNum(dim) +
                        ",restored:" + (restored ? "1b}" : "0b}"));
}

struct RestoredVillages {
  std::weak_ptr<Dimension> dimension;
  std::vector<mce::UUID> ids;
};
std::mutex restoredMutex;
std::vector<RestoredVillages> restored;

void publishRestored() {
  std::vector<RestoredVillages> batches;
  {
    std::lock_guard lock(restoredMutex);
    batches.swap(restored);
  }
  if (!villageAdded.live())
    return;
  for (auto const &batch : batches) {
    if (auto dim = batch.dimension.lock())
      for (auto const &id : batch.ids)
        reportRegistered(static_cast<int>(dim->getDimensionId()), id, true);
  }
}

LL_TYPE_INSTANCE_HOOK(VillageDimensionInit, ll::memory::HookPriority::Normal,
                      Dimension, &Dimension::$init, void,
                      br::worldgen::StructureSetRegistry const &registry) {
  origin(registry);
  if (mLevel.isClientSide() || !mVillageManager.get() ||
      mVillageManager.get()->mVillages->empty())
    return;
  // World loading can initialize a dimension before its server thread starts
  // ticking.
  RestoredVillages batch{weak_from_this(), {}};
  for (auto const &[id, village] : mVillageManager.get()->mVillages.get())
    batch.ids.push_back(id);
  {
    std::lock_guard lock(restoredMutex);
    restored.push_back(std::move(batch));
  }
  if (villageAdded.live())
    publishRestored();
  else
    ll::thread::ServerThreadExecutor::getDefault().execute(publishRestored);
}

thread_local std::optional<mce::UUID> *created = nullptr;
LL_TYPE_INSTANCE_HOOK(VillageConstruct, ll::memory::HookPriority::Normal,
                      Village, &Village::$ctor, void *, Dimension &dim,
                      mce::UUID id, BlockPos const &pos) {
  auto *result = origin(dim, id, pos);
  if (created && result)
    *created = id;
  return result;
}
LL_TYPE_INSTANCE_HOOK(VillageAssignPoi, ll::memory::HookPriority::Normal,
                      VillageManager,
                      &VillageManager::_tryAssignPOIOrCreateVillage, void,
                      std::shared_ptr<POIInstance> &&poi) {
  if (!villageAdded.live())
    return origin(std::move(poi));
  std::optional<mce::UUID> id;
  {
    ll::ScopedValue scope(created, &id);
    origin(std::move(poi));
  }
  if (id && !getVillageByID(*id).expired()) {
    publishRestored();
    reportRegistered(static_cast<int>(mDimension.getDimensionId()), *id, false);
  }
}
LL_TYPE_INSTANCE_HOOK(VillageTickHook, ll::memory::HookPriority::Normal,
                      Village, &Village::tick, void, Tick tick,
                      BlockSource &region) {
  if (villageTick.live())
    dispatchHookEvent(villageTick,
                      "{uuid:\"" + mUniqueID->asString() + "\",dim:" +
                          snbtNum(static_cast<int>(region.getDimensionId())) +
                          ",tick:" + snbtNum(tick.tickID) + "L}");
  origin(tick, region);
}
HookEventDef villageTick{"VillageTickEvent", installHookSet<VillageTickHook>};
HookEventDef villageAdded{
    "VillageAddedEvent",
    installHookSet<VillageDimensionInit, VillageConstruct, VillageAssignPoi>};
[[maybe_unused]] HookEventRegistrar
    registration{villageTick}, addedRegistration{villageAdded};
} // namespace
} // namespace pier::hooks
