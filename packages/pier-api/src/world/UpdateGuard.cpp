/** UpdateGuard.cpp: the hooks that keep the boxes of RegionHold.h still.
 * Installed on demand on the authoritative host, including the integrated
 * server. They never stop a level, a chunk or a system.
 */
#include "UpdateGuard.h"

#include <algorithm>
#include <cstdint>
#include <typeinfo>
#include <unordered_set>
#include <vector>

#include "ll/api/memory/Hook.h"
#include "mc/entity/components_json_legacy/ProjectileComponent.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/Mob.h"
#include "mc/world/actor/item/ItemActor.h"
#include "mc/world/actor/projectile/Arrow.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/BlockTickingQueue.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/ObserverBlock.h"
#include "mc/world/level/block/actor/BlockActor.h"
#include "mc/world/level/block/actor/component/IVanillaTickBlockActorComponent.h"
#include "mc/world/level/chunk/LevelChunk.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/redstone/circuit/ChunkCircuitComponentList.h"
#include "mc/world/redstone/circuit/CircuitSystem.h"
#include "mc/world/redstone/circuit/components/BaseCircuitComponent.h"
#include "pier/support/log.h"

namespace pier::api_impl {
namespace {
using namespace pier::updates;
using ll::memory::HookPriority;
bool held(BlockSource &r, BlockPos const &p) {
  return holds.active() && holds.covers(worldOf(r), p.x, p.y, p.z);
}
bool held(Actor &actor) { return holds.active() && holdOf(actor); }

LL_TYPE_INSTANCE_HOOK(GuardNeighbor, HookPriority::Normal, Block,
                      &Block::neighborChanged, void, BlockSource &r,
                      BlockPos const &pos, BlockPos const &neighbor) {
  if (!held(r, pos))
    origin(r, pos, neighbor);
}
LL_TYPE_INSTANCE_HOOK(GuardRandom, HookPriority::Normal, Block,
                      &Block::randomTick, void, BlockSource &r,
                      BlockPos const &pos, Random &random) {
  if (!held(r, pos))
    origin(r, pos, random);
}
LL_TYPE_INSTANCE_HOOK(GuardScheduled, HookPriority::Normal, Block,
                      &Block::queuedTick, void, BlockSource &r,
                      BlockPos const &pos, Random &random) {
  if (!held(r, pos))
    origin(r, pos, random);
}
// A box can stay held for minutes. Every tick in it moves along, due or not, so
// they come out as far apart as they went in, without using up the chunk's
// budget of ticks.
LL_TYPE_INSTANCE_HOOK(GuardPending, HookPriority::Normal, BlockTickingQueue,
                      &BlockTickingQueue::tickPendingTicks, bool,
                      BlockSource &r, Tick const &until, int max,
                      bool instant) {
  if (holds.active() && !instant && until.tickID != UINT64_MAX) {
    auto const world = worldOf(r);
    // Do not mutate a queue being processed by the engine. The per-block
    // hook above also covers immediate dispatch and the active queue.
    if (mOwningChunk) {
      auto const &cp = mOwningChunk->mPosition.get();
      if (!holds.inChunk(world, {cp.x, cp.z}))
        return origin(r, until, max, instant);
    }
    auto *q = &mNextTickQueue.get();
    bool changed = false;
    for (auto &entry : q->mC) {
      auto &data = entry.mData;
      if (entry.mIsRemoved ||
          !holds.covers(world, data.pos.x, data.pos.y, data.pos.z))
        continue;
      data.tick.tickID = std::max(data.tick.tickID, until.tickID) + 1;
      changed = true;
    }
    if (changed)
      q->resort();
  }
  return origin(r, until, max, instant);
}

// Temporarily remove just the held entries from the tick list, never
// from the live block-actor map. No pointers to temporary objects enter MC.
struct TickFilter {
  using Entry = LevelChunkBlockActorStorage::VanillaTickBlockActorComponent;
  struct Saved {
    size_t after;
    Entry entry;
    BlockActor *actor;
  };
  LevelChunkBlockActorStorage &storage;
  std::vector<Saved> saved;
  void mask(WorldKey world) {
    auto &list = storage.mVanillaTickBlockActorComponents.get();
    size_t kept = 0;
    for (auto const &entry : list) {
      auto *ptr = entry.mComponent;
      auto const *at = ptr ? &ptr->getBlockActorPosition() : nullptr;
      if (at && holds.covers(world, at->x, at->y, at->z)) {
        if (saved.empty())
          saved.reserve(list.size());
        saved.push_back({kept, entry, &ptr->getBlockActor()});
      } else {
        if (!saved.empty())
          list[kept] = entry;
        ++kept;
      }
    }
    list.erase(list.begin() + kept, list.end());
  }
  ~TickFilter() {
    if (saved.empty())
      return;
    auto &list = storage.mVanillaTickBlockActorComponents.get();
    auto &map = storage.mMap.get();
    // origin may add or remove actors. Don't resurrect a removed component,
    // duplicate a reinserted one or overwrite new work. Merge in linear time.
    std::unordered_set<IVanillaTickBlockActorComponent *> present;
    for (auto const &e : list)
      present.insert(e.mComponent);
    std::erase_if(saved, [&](Saved const &s) {
      auto it = map.find(s.entry.mChunkBlockPos.get());
      return it == map.end() || it->second.get() != s.actor ||
             s.actor->_getTickComponent() != s.entry.mComponent ||
             !present.insert(s.entry.mComponent).second;
    });
    auto n = list.size();
    if (saved.empty())
      return;
    list.resize(n + saved.size(), saved.front().entry);
    auto out = list.size();
    for (auto i = saved.rbegin(); i != saved.rend(); ++i) {
      while (n > i->after)
        list[--out] = list[--n];
      list[--out] = i->entry;
    }
  }
};
LL_TYPE_INSTANCE_HOOK(GuardBlockActors, HookPriority::Normal, LevelChunk,
                      &LevelChunk::tickBlockEntities, void, BlockSource &r) {
  if (!holds.active())
    return origin(r);
  auto const &cp = mPosition.get();
  auto world = worldOf(r);
  if (!holds.inChunk(world, {cp.x, cp.z}))
    return origin(r);
  TickFilter filter{mBlockEntities.get()};
  filter.mask(world);
  origin(r);
}

// The evaluation loop dispatches producers and cache passes from the cached
// flags even if mShouldEvaluate is false. Mask both, plus the separate output
// flag during updateBlocks. Never hold references into a vector across origin.
struct CircuitFilter {
  using Flags = RedstoneLogicExecutionFlags;
  struct Saved {
    BlockPos pos;
    BaseCircuitComponent *component;
    bool flag;
    Flags flags;
    size_t index;
  };
  CircuitSceneGraph &graph;
  bool evaluation;
  std::vector<Saved> saved;
  bool &flag(BaseCircuitComponent &c) const {
    return evaluation ? c.mShouldEvaluate : c.mNeedsUpdate;
  }
  void mask(CircuitSystem *system, ChunkCircuitComponentList &chunk) {
    auto &list = chunk.mComponents.get();
    for (size_t i = 0; i < list.size(); ++i) {
      auto &item = list[i];
      auto *c = item.mComponent;
      if (!c ||
          (!flag(*c) &&
           (!evaluation || item.cachedExecutionFlags == Flags::None)) ||
          !holds.circuit(system, item.mPos->x, item.mPos->y, item.mPos->z))
        continue;
      saved.push_back(
          {item.mPos.get(), c, flag(*c), item.cachedExecutionFlags, i});
      if (evaluation)
        item.cachedExecutionFlags = Flags::None;
      flag(*c) = false;
    }
  }
  ~CircuitFilter() {
    for (auto const &s : saved) {
      auto it = graph.mAllComponents.find(s.pos);
      if (it == graph.mAllComponents.end() || it->second.get() != s.component)
        continue;
      flag(*s.component) = s.flag;
      if (!evaluation)
        continue;
      auto chunk = graph.mActiveComponentsPerChunk.find(
          BlockPos{s.pos.x & ~15, 0, s.pos.z & ~15});
      if (chunk == graph.mActiveComponentsPerChunk.end())
        continue;
      auto &list = chunk->second.mComponents.get();
      auto same = [&](auto const &item) {
        return item.mComponent == s.component && item.mPos.get() == s.pos;
      };
      if (s.index < list.size() && same(list[s.index]))
        list[s.index].cachedExecutionFlags = s.flags;
      else if (auto live = std::find_if(list.begin(), list.end(), same);
               live != list.end())
        live->cachedExecutionFlags = s.flags;
    }
  }
};
LL_TYPE_INSTANCE_HOOK(GuardEvaluate, HookPriority::Normal, CircuitSystem,
                      &CircuitSystem::evaluate, void, BlockSource *r) {
  if (!holds.active())
    return origin(r);
  CircuitFilter filter{mSceneGraph.get(), true};
  auto &chunks = mSceneGraph->mActiveComponentsPerChunk;
  for (auto cp : holds.circuitChunks(this))
    if (auto it = chunks.find(BlockPos{cp.x * 16, 0, cp.z * 16});
        it != chunks.end())
      filter.mask(this, it->second);
  origin(r);
}
LL_TYPE_INSTANCE_HOOK(GuardOutput, HookPriority::Normal, CircuitSystem,
                      &CircuitSystem::updateBlocks, void, BlockSource &r,
                      BlockPos const &chunkPos) {
  if (!holds.active() ||
      !holds.inChunk(worldOf(r), {chunkPos.x >> 4, chunkPos.z >> 4}))
    return origin(r, chunkPos);
  CircuitFilter filter{mSceneGraph.get(), false};
  auto &chunks = mSceneGraph->mActiveComponentsPerChunk;
  if (auto it = chunks.find(chunkPos); it != chunks.end())
    filter.mask(this, it->second);
  origin(r, chunkPos);
}
LL_TYPE_INSTANCE_HOOK(GuardStrength, HookPriority::Normal, CircuitSystem,
                      &CircuitSystem::setStrength, void, BlockPos const &pos,
                      int strength) {
  // A lever turned by hand in a freeze takes its strength at once. What it
  // feeds is held and hears of it when the freeze ends.
  if (auto const kind = holds.circuit(this, pos.x, pos.y, pos.z);
      !kind || mayEdit(*kind))
    origin(pos, strength);
}
LL_TYPE_INSTANCE_HOOK(GuardObserver, HookPriority::Normal, ObserverBlock,
                      &ObserverBlock::_updateState, void, BlockSource &r,
                      BlockPos const &pos, PulseCapacitor &component, bool on) {
  if (!held(r, pos))
    origin(r, pos, component, on);
}

LL_TYPE_INSTANCE_HOOK(GuardActor, HookPriority::Normal, Actor, &Actor::tick,
                      bool, BlockSource &r) {
  return !held(*this) && origin(r);
}
LL_TYPE_INSTANCE_HOOK(GuardNormal, HookPriority::Normal, Actor,
                      &Actor::$normalTick, void) {
  if (!held(*this))
    origin();
}
LL_TYPE_INSTANCE_HOOK(GuardMob, HookPriority::Normal, Mob, &Mob::$normalTick,
                      void) {
  if (!held(*this))
    origin();
}
LL_TYPE_INSTANCE_HOOK(GuardAI, HookPriority::Normal, Mob, &Mob::$aiStep, void) {
  if (!held(*this))
    origin();
}
LL_TYPE_INSTANCE_HOOK(GuardMove, HookPriority::Normal, Actor, &Actor::move,
                      void, Vec3 const &delta) {
  if (!held(*this))
    origin(delta);
}
LL_TYPE_INSTANCE_HOOK(GuardItem, HookPriority::Normal, ItemActor,
                      &ItemActor::postNormalTick, void) {
  if (!held(*this))
    origin();
}
LL_TYPE_INSTANCE_HOOK(GuardPickup, HookPriority::Normal, ItemActor,
                      &ItemActor::$playerTouch, void, Player &player) {
  if (!held(*this))
    origin(player);
}
LL_TYPE_INSTANCE_HOOK(GuardArrowPickup, HookPriority::Normal, Arrow,
                      &Arrow::$playerTouch, void, Player &player) {
  if (!held(*this))
    origin(player);
}
LL_TYPE_INSTANCE_HOOK(GuardProjectile, HookPriority::Normal,
                      ProjectileComponent,
                      &ProjectileComponent::handleMovementAndGravity, void,
                      Actor &projectile, bool skip) {
  if (!held(projectile))
    origin(projectile, skip);
}
LL_TYPE_INSTANCE_HOOK(GuardHoming, HookPriority::Normal, ProjectileComponent,
                      &ProjectileComponent::handleMovementHoming, void,
                      Actor &projectile) {
  if (!held(projectile))
    origin(projectile);
}
LL_TYPE_INSTANCE_HOOK(GuardHit, HookPriority::Normal, ProjectileComponent,
                      &ProjectileComponent::onHit, void, Actor &projectile,
                      HitResult const &hit) {
  if (!held(projectile))
    origin(projectile, hit);
}

template <class First, class... Rest> bool attach() {
  if (auto code = First::hook(); code != 0) {
    hostLogger().error("[update-guard] hook {} failed ({})",
                       typeid(First).name(), code);
    return false;
  }
  if constexpr (sizeof...(Rest) != 0) {
    if (!attach<Rest...>()) {
      First::unhook();
      return false;
    }
  }
  return true;
}
bool install() {
  static bool const ready =
      attach<GuardNeighbor, GuardRandom, GuardScheduled, GuardPending,
             GuardBlockActors, GuardEvaluate, GuardOutput, GuardStrength,
             GuardObserver, GuardActor, GuardNormal, GuardMob, GuardAI,
             GuardMove, GuardItem, GuardPickup, GuardArrowPickup,
             GuardProjectile, GuardHoming, GuardHit>();
  return ready;
}
} // namespace
} // namespace pier::api_impl

bool pier::updates::installHooks() {
  return api_impl::install() && installHoldHooks();
}
