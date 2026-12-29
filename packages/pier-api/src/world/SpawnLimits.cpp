/** Population budgets and dimension-owned spawning pools. */
#include "ll/api/memory/Hook.h"
#include "mc/world/level/BedrockSpawner.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/dimension/Dimension.h"
#include "pier/api/bridge.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <map>
#include <mutex>
namespace pier::api_impl {
namespace {
bool validCap(float n) {
  return std::isfinite(n) && n >= 0 && static_cast<double>(n) <= INT32_MAX;
}

using Caps = std::array<float, 7>;
struct Override {
  HostedMod *owner;
  uint32_t mask;
  Caps values;
  std::weak_ptr<Dimension> dimension;
  Caps original{};
  uint32_t applied = 0;
};
using PoolKey = std::pair<int32_t, bool>;
std::map<PoolKey, Override> overrides;
std::mutex capMutex;

bool api_spawn_set_density_caps(int32_t dim, bool surface, float const *caps,
                                size_t count) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  std::lock_guard lock(capMutex);
  if (!region || !caps || count != 7 || overrides.contains({dim, surface}) ||
      !std::all_of(caps, caps + count, validCap))
    return false;
  auto &dimension = region->getDimension();
  auto &dest = surface ? dimension.mMobsPerChunkSurface
                       : dimension.mMobsPerChunkUnderground;
  std::copy_n(caps, count, dest);
  return true;
  PIER_API_GUARD_END
}

void applyCaps(Dimension &dimension, bool surface, Override &rule) {
  rule.dimension = dimension.weak_from_this();
  auto &pool = surface ? dimension.mMobsPerChunkSurface
                       : dimension.mMobsPerChunkUnderground;
  for (size_t i = 0; i < 7; ++i) {
    auto bit = 1u << i;
    if (rule.mask & bit) {
      if (!(rule.applied & bit))
        rule.original[i] = pool[i];
      pool[i] = rule.values[i];
    } else if (rule.applied & bit)
      pool[i] = rule.original[i];
  }
  rule.applied = rule.mask;
}
void updateLoaded(PoolKey key, Override &rule) {
  if (auto dim = rule.dimension.lock()) {
    applyCaps(*dim, key.second, rule);
  } else if (auto *level = bridge::serverLevelReady()) {
    if (auto loaded = bridge::loadedDimension(key.first, level))
      applyCaps(*loaded, key.second, rule);
  }
}
LL_TYPE_INSTANCE_HOOK(InitializeSpawnCaps, ll::memory::HookPriority::Normal,
                      Dimension, &Dimension::$init, void,
                      br::worldgen::StructureSetRegistry const &registry) {
  origin(registry);
  if (mLevel.isClientSide())
    return;
  std::lock_guard lock(capMutex);
  for (bool surface : {false, true}) {
    auto it = overrides.find({static_cast<int>(getDimensionId()), surface});
    if (it != overrides.end()) {
      it->second.applied = 0;
      applyCaps(*this, surface, it->second);
    }
  }
}
bool api_spawn_override_caps(PierModHandle mod, int32_t dim, bool surface,
                             uint32_t mask, float const *caps) {
  PIER_API_GUARD_BEGIN
  std::lock_guard lock(capMutex);
  if (!mod || dim < 0 || mask > 127 || (mask && !caps))
    return false;
  auto *owner = asMod(mod);
  PoolKey key{dim, surface};
  auto it = overrides.find(key);
  if (it != overrides.end() && it->second.owner != owner)
    return false;
  if (!mask) {
    if (it != overrides.end()) {
      it->second.mask = 0;
      updateLoaded(key, it->second);
      overrides.erase(it);
    }
    return true;
  }
  Caps values{};
  for (size_t i = 0; i < values.size(); ++i)
    if (mask & (1u << i)) {
      if (!validCap(caps[i]))
        return false;
      values[i] = caps[i];
    }
  static bool installed = false;
  if (!installed)
    installed = InitializeSpawnCaps::hook() == 0;
  if (!installed)
    return false;
  auto &rule = overrides.try_emplace(key, Override{owner, mask, values, {}, {}})
                   .first->second;
  rule.mask = mask;
  rule.values = values;
  updateLoaded(key, rule);
  return true;
  PIER_API_GUARD_END
}

HostedMod *capOwner = nullptr;
std::atomic<int32_t> globalLimit{200};
LL_TYPE_INSTANCE_HOOK(SpawnCountHook, ll::memory::HookPriority::Normal,
                      BedrockSpawner, &BedrockSpawner::$tickMobCount, void) {
  origin();
  int32_t limit = globalLimit.load(std::memory_order_relaxed);
  if (limit != 200 && !mLevel.isClientSide())
    mSpawnableMobTickCountPrevious = static_cast<uint32_t>(std::clamp<int64_t>(
        static_cast<int64_t>(mSpawnableMobTickCountPrevious) + 200 -
            limit,
        0, UINT32_MAX));
}
void releaseCap(HostedMod *owner) {
  std::lock_guard lock(capMutex);
  if (capOwner == owner) {
    capOwner = nullptr;
    globalLimit = 200;
  }
  for (auto it = overrides.begin(); it != overrides.end();) {
    if (it->second.owner != owner) {
      ++it;
      continue;
    }
    it->second.mask = 0;
    updateLoaded(it->first, it->second);
    it = overrides.erase(it);
  }
}
bool api_spawn_set_global_cap(PierModHandle mod, int32_t cap) {
  PIER_API_GUARD_BEGIN
  std::lock_guard lock(capMutex);
  auto *owner = asMod(mod);
  if (!owner || cap < -1 || (capOwner && capOwner != owner))
    return false;
  if (cap == -1) {
    capOwner = nullptr;
    globalLimit = 200;
    return true;
  }
  static bool installed = false;
  if (!installed)
    installed = SpawnCountHook::hook() == 0;
  if (!installed)
    return false;
  capOwner = owner;
  globalLimit = cap;
  return true;
  PIER_API_GUARD_END
}
[[maybe_unused]] spi::TeardownReg cleanup{{35, "spawning", &releaseCap}};
void fill(PierApi &api) {
  api.spawn_set_global_cap = &api_spawn_set_global_cap;
  api.spawn_set_density_caps = &api_spawn_set_density_caps;
  api.spawn_override_caps = &api_spawn_override_caps;
}
[[maybe_unused]] spi::SlotPackReg slots{{"spawn-limits", &fill}};
} // namespace
} // namespace pier::api_impl
