/** Intercepts engine push, exposure, circuit, network batch and frame
 * operations. */
#include "EngineAccess.h"
#include "ll/api/base/ScopedValue.h"
#include "ll/api/service/Bedrock.h"
#include "mc/util/PushableByEntityUtility.h"
#include "mc/world/Minecraft.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/PlayerTickManager.h"
#include "mc/world/level/dimension/ChunkBuildOrderPolicy.h"
#include "mc/world/phys/AABB.h"
#include "mc/world/redstone/circuit/CircuitSceneGraph.h"
#include "mc/world/redstone/circuit/components/CircuitComponentList.h"
#include "pier/hooks/hook_events.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <vector>

namespace pier::hooks::engine {
namespace {
using ll::memory::HookPriority;
PierEngineVec3 vec(Vec3 const &v) { return {v.x, v.y, v.z}; }
PierEngineCell cell(BlockPos const &p) { return {p.x, p.y, p.z}; }
LL_STATIC_HOOK(VectorPush, HookPriority::Normal, &PushableByEntityUtility::push,
               void, Actor &actor, Vec3 const &delta) {
  if (auto binding = listener(PIER_ENGINE_PUSH)) {
    PierEnginePush push{actor.getOrCreateUniqueID().rawID, 0, vec(delta), true,
                        actor.isPlayer()};
    bool allow = true;
    if (notify(binding, &push, &allow) && !allow)
      return;
  }
  origin(actor, delta);
}
LL_STATIC_HOOK(ActorPush, HookPriority::Normal, &PushableByEntityUtility::push,
               void, Actor &actor, Actor &other, bool selfOnly) {
  if (auto binding = listener(PIER_ENGINE_PUSH)) {
    PierEnginePush push{actor.getOrCreateUniqueID().rawID,
                        other.getOrCreateUniqueID().rawID,
                        {},
                        false,
                        actor.isPlayer(),
                        other.isPlayer(),
                        selfOnly};
    bool allow = true;
    if (notify(binding, &push, &allow) && !allow)
      return;
  }
  origin(actor, other, selfOnly);
}
LL_TYPE_INSTANCE_HOOK(Visibility, HookPriority::Normal, BlockSource,
                      &BlockSource::getSeenPercent, float, Vec3 const &center,
                      AABB const &bounds) {
  auto binding = listener(PIER_ENGINE_VISIBILITY);
  if (!binding)
    return origin(center, bounds);
  PierVisibilityQuery query{getDimensionId(), vec(center), vec(bounds.min),
                            vec(bounds.max), -1};
  float answer = -1;
  if (notify(binding, &query, &answer) && answer >= 0 && answer <= 1)
    return answer;
  query.result = origin(center, bounds);
  notify(binding, &query, &answer);
  return query.result;
}
LL_TYPE_INSTANCE_HOOK(CircuitUpdate, HookPriority::Normal, CircuitSceneGraph,
                      &CircuitSceneGraph::update, void, BlockSource *region) {
  if (auto binding = listener(PIER_ENGINE_CIRCUIT)) {
    for (auto const &[key, pending] : mPendingUpdates) {
      auto links = mPowerAssociationMap.find(*pending.mPos);
      if (links == mPowerAssociationMap.end())
        continue;
      std::erase_if(links->second.mComponents,
                    [&](CircuitComponentList::Item const &item) {
                      PierCircuitLink link{cell(*pending.mPos), cell(item.mPos),
                                           mAllComponents.contains(item.mPos),
                                           mPendingAdds.contains(item.mPos)};
                      bool keep = true;
                      return notify(binding, &link, &keep) && !keep;
                    });
    }
  }
  origin(region);
}
struct NetworkBatch {
  Subscription binding;
  std::vector<ChunkBuildOrderPolicy *> pending;
};
thread_local NetworkBatch *currentBatch{};
LL_TYPE_INSTANCE_HOOK(Networking, HookPriority::Normal, PlayerTickManager,
                      &PlayerTickManager::processPlayerNetworking, void,
                      Tick const &tick) {
  auto binding = listener(PIER_ENGINE_NETWORKING);
  if (!binding || currentBatch)
    return origin(tick);
  NetworkBatch batch{binding};
  {
    ll::ScopedValue scope(currentBatch, &batch);
    origin(tick);
  }
  for (auto *policy : batch.pending)
    policy->updateInfluences();
}
LL_TYPE_INSTANCE_HOOK(Influences, HookPriority::Normal, ChunkBuildOrderPolicy,
                      &ChunkBuildOrderPolicy::$updateInfluences, void) {
  if (currentBatch) {
    uint64_t identity = reinterpret_cast<uintptr_t>(this);
    bool defer = false;
    if (notify(currentBatch->binding, &identity, &defer) && defer) {
      auto &items = currentBatch->pending;
      if (std::find(items.begin(), items.end(), this) == items.end())
        items.push_back(this);
      return;
    }
  }
  origin();
}
struct Frame {
  Subscription binding;
  uint64_t id;
};
thread_local Frame *currentFrame{};
std::atomic<uint64_t> frameId{};
void boundary(Frame const &frame, uint32_t phase) {
  auto now = std::chrono::steady_clock::now().time_since_epoch();
  PierFrameBoundary event{
      frame.id,
      static_cast<uint64_t>(
          std::chrono::duration_cast<std::chrono::nanoseconds>(now).count()),
      phase};
  notify(frame.binding, &event);
}
LL_TYPE_INSTANCE_HOOK(FrameUpdate, HookPriority::Highest, Minecraft,
                      &Minecraft::update, bool) {
  auto binding = listener(PIER_ENGINE_FRAME);
  if (!binding || ll::service::getMinecraft().as_ptr() != this)
    return origin();
  Frame frame{binding, ++frameId};
  ll::ScopedValue scope(currentFrame, &frame);
  boundary(frame, 0);
  auto result = origin();
  boundary(frame, 3);
  return result;
}
LL_TYPE_INSTANCE_HOOK(FrameTick, HookPriority::Low, Level, &Level::$tick,
                      void) {
  if (!currentFrame || ll::service::getLevel().as_ptr() != this)
    return origin();
  boundary(*currentFrame, 1);
  origin();
  boundary(*currentFrame, 2);
}
} // namespace
bool installSimulation(int32_t point) {
  switch (point) {
  case PIER_ENGINE_PUSH:
    return installHookSet<VectorPush, ActorPush>();
  case PIER_ENGINE_VISIBILITY:
    return installHookSet<Visibility>();
  case PIER_ENGINE_CIRCUIT:
    return installHookSet<CircuitUpdate>();
  case PIER_ENGINE_NETWORKING:
    return installHookSet<Networking, Influences>();
  case PIER_ENGINE_FRAME:
    return installHookSet<FrameUpdate, FrameTick>();
  default:
    return false;
  }
}
} // namespace pier::hooks::engine
