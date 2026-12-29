/** Spawning.cpp: natural spawn conditions and the density counters used by the
 * spawner. */
#include <algorithm>
#include <cmath>

#include "WorldSnapshot.h"
#include "mc/util/Random.h"
#include "mc/world/actor/ActorSpawnRuleGroup.h"
#include "mc/world/actor/Mob.h"
#include "mc/world/actor/spawn_category/Type.h"
#include "mc/world/level/BedrockSpawner.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/biome/Biome.h"
#include "mc/world/level/biome/MobSpawnHerdInfo.h"
#include "mc/world/level/biome/MobSpawnerData.h"
#include "mc/world/level/biome/MobSpawnerPermutation.h"
#include "mc/world/level/biome/SpawnConditions.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/material/Material.h"
#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
using namespace snapshot;

bool api_spawn_density(int32_t dim, int32_t cx, int32_t cz, void *ctx,
                       PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!region || !loadedChunk(*region, {cx, cz}))
    return false;
  auto &engine = static_cast<BedrockSpawner &>(region->getLevel().getSpawner());
  auto &dimension = region->getDimension();
  engine._updateBaseTypeCount(*region, {cx, cz});
  auto pool = [&](int side, auto const &caps) {
    Json types = Json::object();
    for (auto const &[id, count] : engine.mEntityTypeCount[side].get())
      types[id.getString()] = count;
    return Json{{"counts", engine.mBaseTypeCount[side]},
                {"caps", caps},
                {"by_type", std::move(types)}};
  };
  return emit({{"active", engine.mSpawnableMobTickCount},
               {"surface", pool(1, dimension.mMobsPerChunkSurface)},
               {"underground", pool(0, dimension.mMobsPerChunkUnderground)}},
              ctx, sink);
  PIER_API_GUARD_END
}

std::optional<SpawnConditions> conditionsAt(BlockSource &region, BlockPos pos) {
  auto const &dimension = region.getDimension();
  auto const &height = dimension.mHeightRange.get();
  if (pos.y < height.mMin || pos.y >= height.mMax)
    return {};
  BlockPos scan{pos.x, height.mMax, pos.z};
  bool surface = true;
  while (Spawner::findNextSpawnBlockUnder(region, scan, std::nullopt,
                                          SpawnBlockRequirements::None)) {
    if (scan.y < pos.y)
      break;
    if (scan.y == pos.y) {
      auto a = region.getMaterial({pos.x, pos.y + 1, pos.z}).mType;
      auto b = region.getMaterial({pos.x, pos.y + 2, pos.z}).mType;
      using Material = SharedTypes::v1_26_20::MaterialType;
      auto in = [&](Material type) {
        return a == type && (surface || b == type);
      };
      // Natural herds sample raw light at the feet, not the rendering
      // brightness ramp.
      int light = region
                      ._getRawBrightness({pos.x, pos.y + 1, pos.z},
                                         dimension.mSkyDarken, true)
                      .mValue;
      return SpawnConditions{surface,
                             in(Material::Water),
                             in(Material::Bubble),
                             in(Material::Lava),
                             !surface,
                             0,
                             light,
                             pos};
    }
    surface = false;
  }
  return {};
}

// Cluster selection uses the feet for land and the supplied floor for water or
// lava.
SpawnConditions choiceConditions(SpawnConditions conditions,
                                 BlockPos const &floor) {
  if (!conditions.isInWater && !conditions.isInLava)
    conditions.pos = floor + BlockPos{0, 1, 0};
  return conditions;
}

bool api_spawn_conditions(int32_t dim, int32_t x, int32_t y, int32_t z,
                          void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  BlockPos pos{x, y, z};
  if (!region || !loadedChunk(*region, ChunkPos(pos)))
    return false;
  auto conditions = conditionsAt(*region, pos);
  if (!conditions)
    return emit(nullptr, ctx, sink);
  Json candidates = Json::array();
  auto const selection = choiceConditions(*conditions, pos);
  auto const &biome = region->getBiome(selection.pos);
  for (auto const &entry : biome.mMobs.get()) {
    if (!entry || entry->mRandomWeight <= 0 ||
        !entry->mSpawnRules->canSpawnInConditions(selection, *region) ||
        (selection.pos.get() != pos &&
         !entry->mSpawnRules->canSpawnInConditions(*conditions, *region)))
      continue;
    auto const &rules = entry->mSpawnRules.get();
    candidates.push_back(
        {{"name", entry->mIdentifier->mCanonicalName->getString()},
         {"weight", entry->mRandomWeight},
         {"position_ok",
          Spawner::isSpawnPositionOk(rules, *region, {x, y + 1, z}, false)},
         {"surface_cap", rules.mSurfaceCap},
         {"underground_cap", rules.mUndergroundCap}});
  }
  return emit({{"surface", conditions->isOnSurface},
               {"water", conditions->isInWater},
               {"bubble", conditions->isInBubble},
               {"lava", conditions->isInLava},
               {"brightness", conditions->rawBrightness},
               {"biome", biome.mHash->getString()},
               {"candidates", std::move(candidates)}},
              ctx, sink);
  PIER_API_GUARD_END
}

bool api_spawn_cluster(int32_t dim, int32_t x, int32_t y, int32_t z,
                       uint32_t globalCap, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  BlockPos floor{x, y, z};
  if (!sink || !region || !loadedChunk(*region, ChunkPos(floor)))
    return false;
  auto const &height = region->getDimension().mHeightRange.get();
  if (y < height.mMin || y >= height.mMax)
    return false;
  if (region->getBlock(floor).isAir() &&
      !Spawner::findNextSpawnBlockUnder(*region, floor, std::nullopt,
                                        SpawnBlockRequirements::None))
    return false;
  auto conditions = conditionsAt(*region, floor);
  if (!conditions)
    return false;
  auto &spawner =
      static_cast<BedrockSpawner &>(region->getLevel().getSpawner());
  spawner._updateBaseTypeCount(*region, ChunkPos(floor));
  BlockPos above = floor + BlockPos{0, 1, 0};
  auto groundTest = choiceConditions(*conditions, floor);
  auto *choice =
      region->getBlock(floor).getBlockType().getMobToSpawn(groundTest, *region);
  Json spawned = Json::array();
  if (!choice ||
      !choice->mSpawnRules->canSpawnInConditions(*conditions, *region))
    return emit(spawned, ctx, sink);
  auto &random = region->getLevel().getRandom();
  auto const &rules = choice->mSpawnRules.get();
  auto const &herd = rules.selectRandomHerd(random);
  float roll = random.nextFloat();
  int64_t slots =
      herd.mMinCount +
      std::llround(roll * roll *
                   static_cast<float>(herd.mMaxCount - herd.mMinCount));
  if (!Spawner::isSpawnPositionOk(rules, *region, above, false))
    return emit(spawned, ctx, sink);
  slots = std::min<int64_t>(slots, static_cast<int64_t>(globalCap) -
                                       spawner.mSpawnableMobTickCount);
  bool surface = conditions->isOnSurface;
  int side = surface ? 1 : 0;
  int cap = surface ? rules.mSurfaceCap : rules.mUndergroundCap;
  if (cap >= 0) {
    auto &types = spawner.mEntityTypeCount[side].get();
    auto found = types.find(choice->mIdentifier->mCanonicalName.get());
    slots = std::min<int64_t>(slots,
                              cap - (found == types.end() ? 0 : found->second));
  }
  std::vector<Mob *> herdMembers;
  auto spawn = [&](ActorDefinitionIdentifier const &id) {
    int group = spawner.mActorSpawnRules->getActorSpawnPool(id);
    if (group >= 0) {
      auto &dimension = region->getDimension();
      auto &caps = surface ? dimension.mMobsPerChunkSurface
                           : dimension.mMobsPerChunkUnderground;
      if (group >= 7 ||
          spawner.mBaseTypeCount[side][group] >= static_cast<int>(caps[group]))
        return;
    }
    spawner._spawnMobInCluster(*region, id, floor, *conditions, herdMembers);
  };
  for (auto const &rule : rules.mGuaranteedList.get())
    for (int n = 0; slots > 0 && n < rule.mRandomWeight; ++n, --slots)
      spawn(rule.mId.get());
  auto const &weighted = rules.mPermutationList.get();
  int64_t total = 0;
  for (auto const &rule : weighted)
    total += rule.mRandomWeight;
  if (total > INT_MAX)
    return false;
  while (slots-- > 0) {
    auto const *id = &choice->mIdentifier.get();
    if (total > 0) {
      int ticket = random.nextInt(static_cast<int>(total));
      for (auto const &rule : weighted) {
        ticket -= rule.mRandomWeight;
        if (ticket < 0) {
          id = &rule.mId.get();
          break;
        }
      }
    }
    spawn(*id);
  }
  if (!herdMembers.empty())
    BedrockSpawner::_sendHerdEvents(herd, herdMembers);
  for (auto *actor : herdMembers)
    spawned.push_back(actor->getTypeName());
  return emit(spawned, ctx, sink);
  PIER_API_GUARD_END
}

bool api_spawn_natural_mob(int32_t dim, PierStr type, int32_t x, int32_t y,
                           int32_t z, PierActorId *out) {
  PIER_API_GUARD_BEGIN
  auto *region = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  BlockPos floor{x, y, z};
  if (!out || !type.ptr || !type.len || !region ||
      !loadedChunk(*region, ChunkPos(floor)))
    return false;
  ActorDefinitionIdentifier id{toString(type)};
  auto &spawner = region->getLevel().getSpawner();
  auto const *rules = spawner.getSpawnRules();
  auto pool = rules ? rules->getActorSpawnPool(id) : -1;
  using Category = SpawnCategory::Type;
  bool aquatic = pool >= static_cast<int>(Category::UndergroundWaterCreature) &&
                 pool <= static_cast<int>(Category::WaterAmbient);
  float offset = aquatic ? 0.0f : 0.49f;
  Vec3 point{static_cast<float>(x) + offset, static_cast<float>(y) + 1.0f,
             static_cast<float>(z) + offset};
  auto *mob = spawner.spawnMob(*region, id, nullptr, point, true, false, false);
  if (!mob)
    return false;
  *out = mob->getOrCreateUniqueID().rawID;
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.spawn_cluster = &api_spawn_cluster;
  api.spawn_natural_mob = &api_spawn_natural_mob;
  api.spawn_density = &api_spawn_density;
  api.spawn_conditions = &api_spawn_conditions;
}
[[maybe_unused]] spi::SlotPackReg reg{{"spawning", &fill}};
} // namespace
} // namespace pier::api_impl
