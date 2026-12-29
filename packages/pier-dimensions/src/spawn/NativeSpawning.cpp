/** Native Bedrock candidate profiles for natural spawning. */
#include "pier/dimensions/spawn/native_spawning.h"

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "ll/api/memory/Hook.h"
#include "mc/deps/nbt/CompoundTag.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/deps/nbt/ListTag.h"
#include "mc/util/Random.h"
#include "mc/world/actor/ActorDefinitionIdentifier.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/biome/Biome.h"
#include "mc/world/level/biome/MobSpawnerData.h"
#include "mc/world/level/block/BlockType.h"
#include "mc/world/level/biome/SpawnConditions.h"

#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/log.h"

namespace pier::dimensions {
namespace {

struct NativeSpawnGate {
  std::optional<int> minBrightness;
  std::optional<int> maxBrightness;
  std::optional<int> minHeight;
  std::optional<int> maxHeight;
  std::optional<bool> surfaceSpawner;
  std::optional<bool> undergroundSpawner;
  std::optional<bool> waterSpawner;
  std::optional<bool> bubbleSpawner;
  std::optional<bool> lavaSpawner;

  bool matches(SpawnConditions const &conditions) const noexcept {
    if (minBrightness && conditions.rawBrightness < *minBrightness)
      return false;
    if (maxBrightness && conditions.rawBrightness > *maxBrightness)
      return false;
    if (minHeight && conditions.pos->y < *minHeight)
      return false;
    if (maxHeight && conditions.pos->y > *maxHeight)
      return false;
    if (surfaceSpawner && *surfaceSpawner != conditions.isOnSurface)
      return false;
    if (undergroundSpawner && *undergroundSpawner != conditions.isUnderground)
      return false;
    if (waterSpawner && *waterSpawner != conditions.isInWater)
      return false;
    if (bubbleSpawner && *bubbleSpawner != conditions.isInBubble)
      return false;
    if (lavaSpawner && *lavaSpawner != conditions.isInLava)
      return false;
    return true;
  }
};

struct NativeSpawnEntry {
  std::string id;
  int weight = 1;
  std::vector<std::string> biomes;
  NativeSpawnGate gate;
};

struct NativeSpawnProfile {
  HostedMod *owner = nullptr;
  std::vector<NativeSpawnEntry> entries;
};

using ProfileMap =
    std::unordered_map<std::int32_t, std::shared_ptr<const NativeSpawnProfile>>;

std::atomic<std::shared_ptr<const ProfileMap>> profilesSnapshot{
    std::make_shared<ProfileMap>()};
std::mutex profilesUpdateMutex;
bool hooksInstalled = false;

bool readString(CompoundTag const &tag, char const *key, std::string &out,
                std::string &error) {
  if (!tag.contains(key))
    return true;
  auto const &value = tag.at(key);
  if (!value.is_string()) {
    error = std::string{key} + " must be a string";
    return false;
  }
  out = std::string{value.get<StringTag>()};
  return true;
}

bool readInt(CompoundTag const &tag, char const *key, int &out,
             std::string &error) {
  if (!tag.contains(key))
    return true;
  auto const &value = tag.at(key);
  if (value.is_number_integer()) {
    auto n = static_cast<std::int64_t>(value);
    if (std::in_range<int>(n)) {
      out = static_cast<int>(n);
      return true;
    }
  }
  error = std::string{key} + " must be a 32-bit integer";
  return false;
}

bool readOptionalInt(CompoundTag const &tag, char const *key,
                     std::optional<int> &out, std::string &error) {
  int value{};
  if (!readInt(tag, key, value, error))
    return false;
  if (tag.contains(key))
    out = value;
  return true;
}

bool readBool(CompoundTag const &tag, char const *key, bool &out,
              std::string &error) {
  if (!tag.contains(key))
    return true;
  auto const &value = tag.at(key);
  if (!value.is_number_integer()) {
    error = std::string{key} + " must be a byte boolean";
    return false;
  }
  auto const number = static_cast<std::int64_t>(value);
  if (number != 0 && number != 1) {
    error = std::string{key} + " must be 0b or 1b";
    return false;
  }
  out = number != 0;
  return true;
}

bool readOptionalBool(CompoundTag const &tag, char const *key,
                      std::optional<bool> &out, std::string &error) {
  bool value = false;
  if (!readBool(tag, key, value, error))
    return false;
  if (tag.contains(key))
    out = value;
  return true;
}

bool readStringList(CompoundTag const &tag, char const *key,
                    std::vector<std::string> &out, std::string &error) {
  if (!tag.contains(key))
    return true;
  auto const &value = tag.at(key);
  if (!value.is_array()) {
    error = std::string{key} + " must be a list of strings";
    return false;
  }
  auto const &list = value.get<ListTag>();
  if (list.size() > 256) {
    error = std::string{key} + " contains too many values";
    return false;
  }
  out.clear();
  out.reserve(list.size());
  for (auto const &item : list) {
    if (!item || item->getId() != Tag::String) {
      error = std::string{key} + " must contain only strings";
      return false;
    }
    auto const &valueString = item->as<StringTag>();
    if (valueString.empty() || valueString.size() > 256) {
      error = std::string{key} + " contains an invalid string";
      return false;
    }
    out.emplace_back(valueString);
  }
  return true;
}

bool parseGate(CompoundTag const &entry, NativeSpawnGate &gate,
               std::string &error) {
  if (!entry.contains("rules"))
    return true;
  auto const &value = entry.at("rules");
  if (!value.is_object()) {
    error = "rules must be a compound";
    return false;
  }
  auto const &rules = value.get<CompoundTag>();
  if (!readOptionalInt(rules, "min_brightness", gate.minBrightness, error) ||
      !readOptionalInt(rules, "max_brightness", gate.maxBrightness, error) ||
      !readOptionalInt(rules, "min_height", gate.minHeight, error) ||
      !readOptionalInt(rules, "max_height", gate.maxHeight, error) ||
      !readOptionalBool(rules, "surface_spawner", gate.surfaceSpawner, error) ||
      !readOptionalBool(rules, "underground_spawner", gate.undergroundSpawner,
                        error) ||
      !readOptionalBool(rules, "water_spawner", gate.waterSpawner, error) ||
      !readOptionalBool(rules, "bubble_spawner", gate.bubbleSpawner, error) ||
      !readOptionalBool(rules, "lava_spawner", gate.lavaSpawner, error))
    return false;

  if (gate.minBrightness && gate.maxBrightness &&
      *gate.minBrightness > *gate.maxBrightness) {
    error = "rules.min_brightness must not exceed rules.max_brightness";
    return false;
  }
  if (gate.minHeight && gate.maxHeight && *gate.minHeight > *gate.maxHeight) {
    error = "rules.min_height must not exceed rules.max_height";
    return false;
  }
  return true;
}

bool parseProfile(std::string_view raw, HostedMod *owner,
                  std::shared_ptr<NativeSpawnProfile> &out,
                  std::string &error) {
  auto tag = CompoundTag::fromSnbt(raw);
  if (!tag || !tag->contains("entries") || !tag->at("entries").is_array()) {
    error = "profile must be a compound with an entries list";
    return false;
  }

  auto const &entries = tag->at("entries").get<ListTag>();
  if (entries.size() > 256) {
    error = "entries contains too many candidates";
    return false;
  }

  auto profile = std::make_shared<NativeSpawnProfile>();
  profile->owner = owner;
  profile->entries.reserve(entries.size());
  for (auto const &item : entries) {
    if (!item || item->getId() != Tag::Compound) {
      error = "entries must contain only compounds";
      return false;
    }
    auto const &entryTag = item->as<CompoundTag>();
    NativeSpawnEntry entry;
    if (!readString(entryTag, "id", entry.id, error) ||
        !readInt(entryTag, "weight", entry.weight, error) ||
        !readStringList(entryTag, "biomes", entry.biomes, error) ||
        !parseGate(entryTag, entry.gate, error))
      return false;
    if (entry.id.empty() || entry.id.size() > 256 || entry.weight <= 0 ||
        entry.weight > 1'000'000) {
      error = "entry id or weight is invalid";
      return false;
    }
    profile->entries.push_back(std::move(entry));
  }
  out = std::move(profile);
  return true;
}

std::shared_ptr<const NativeSpawnProfile>
profileFor(std::int32_t dimension) {
  auto snapshot = profilesSnapshot.load(std::memory_order_acquire);
  auto it = snapshot->find(dimension);
  return it == snapshot->end() ? nullptr : it->second;
}

bool biomeAllowed(NativeSpawnEntry const &entry, Biome const &biome) {
  if (entry.biomes.empty())
    return true;
  auto const &name = biome.mHash->getString();
  return std::find(entry.biomes.begin(), entry.biomes.end(), name) !=
         entry.biomes.end();
}

// One entity may have distinct pack rules for different floors or herds.
// Select among eligible rules first so adding a rule does not multiply the
// entity's weight against other entries in the dimension profile.
MobSpawnerData const *selectNativeRule(Biome const &biome, std::string_view id,
                                       SpawnConditions const &conditions,
                                       BlockSource &region, Random &random) {
  MobSpawnerData const *selected = nullptr;
  double totalWeight = 0;
  for (auto const &candidate : biome.mMobs.get()) {
    if (!candidate || candidate->mIdentifier->mCanonicalName->getString() != id)
      continue;
    int const weight = candidate->mRandomWeight;
    if (weight <= 0 || !candidate->mSpawnRules->canSpawnInConditions(conditions, region))
      continue;
    totalWeight += weight;
    if (!selected || random.nextDouble() * totalWeight < weight)
      selected = candidate.get();
  }
  return selected;
}

LL_TYPE_INSTANCE_HOOK(
    NativeSpawnChoiceHook, ll::memory::HookPriority::Normal, BlockType,
    &BlockType::$getMobToSpawn, ::MobSpawnerData const *,
    ::SpawnConditions const &conditions, ::BlockSource &region) {
  auto profile = profileFor(static_cast<std::int32_t>(region.getDimensionId()));
  if (!profile)
    return origin(conditions, region);

  auto const &biome = region.getBiome(conditions.pos);
  auto &random = region.getLevel().getRandom();
  MobSpawnerData const *selected = nullptr;
  int totalWeight = 0; // At most 256 profile entries of weight 1,000,000.

  for (auto const &entry : profile->entries) {
    if (!entry.gate.matches(conditions) || !biomeAllowed(entry, biome))
      continue;
    auto const *candidate = selectNativeRule(biome, entry.id, conditions, region, random);
    if (!candidate)
      continue;

    totalWeight += entry.weight;
    if (!selected || random.nextInt(totalWeight) < entry.weight)
      selected = candidate;
  }
  return selected;
}

} // namespace

bool setNativeSpawnProfile(PierModHandle mod, std::int32_t dimension,
                           std::string_view profileSnbt) {
  auto *owner = asMod(mod);
  if (!owner || owner->unloading.load())
    return false;

  std::shared_ptr<NativeSpawnProfile> profile;
  std::string error;
  if (!profileSnbt.empty() &&
      !parseProfile(profileSnbt, owner, profile, error)) {
    hostLogger().error("[spawn] native profile for dimension {} rejected: {}",
                       dimension, error);
    return false;
  }

  std::lock_guard updateLock{profilesUpdateMutex};
  auto snapshot = profilesSnapshot.load(std::memory_order_acquire);
  auto it = snapshot->find(dimension);
  if (it != snapshot->end() && it->second->owner != owner)
    return false;

  auto next = std::make_shared<ProfileMap>(*snapshot);
  if (profileSnbt.empty()) {
    next->erase(dimension);
    profilesSnapshot.store(std::shared_ptr<const ProfileMap>{std::move(next)},
                           std::memory_order_release);
    return true;
  }

  if (!hooksInstalled) {
    auto const code = NativeSpawnChoiceHook::hook();
    if (code != 0) {
      hostLogger().error(
          "[spawn] native profile hook could not be installed (code {})", code);
      return false;
    }
    hooksInstalled = true;
  }
  (*next)[dimension] = std::move(profile);
  profilesSnapshot.store(std::shared_ptr<const ProfileMap>{std::move(next)},
                         std::memory_order_release);
  return true;
}

static void clearNativeSpawnProfiles(HostedMod *owner) {
  if (!owner)
    return;
  std::lock_guard updateLock{profilesUpdateMutex};
  auto snapshot = profilesSnapshot.load(std::memory_order_acquire);
  auto next = std::make_shared<ProfileMap>(*snapshot);
  std::erase_if(*next, [owner](auto const &item) {
    return item.second->owner == owner;
  });
  profilesSnapshot.store(std::shared_ptr<const ProfileMap>{std::move(next)},
                         std::memory_order_release);
}

void unregisterNativeSpawnHooks() {
  std::lock_guard updateLock{profilesUpdateMutex};
  profilesSnapshot.store(std::make_shared<const ProfileMap>(),
                         std::memory_order_release);
  if (hooksInstalled) {
    NativeSpawnChoiceHook::unhook();
    hooksInstalled = false;
  }
}

[[maybe_unused]] spi::TeardownReg
    nativeSpawnTeardown{{35, "native-spawning", &clearNativeSpawnProfiles}};

} // namespace pier::dimensions
