/** world/LevelData.cpp: level-wide data: biomes, the default spawn, saving,
 * chunk keys, weather and sleep.
 */
#include <cmath>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "magic_enum.hpp"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/deps/shared_types/legacy/EquipmentSlot.h"
#include "mc/deps/shared_types/legacy/actor/ArmorSlot.h"
#include "mc/entity/components_json_legacy/NavigationComponent.h"
#include "mc/network/NetworkIdentifier.h"
#include "mc/network/NetworkPeer.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorFlags.h"
#include "mc/world/actor/player/Inventory.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/actor/provider/SynchedActorDataAccess.h"
#include "mc/world/effect/MobEffectIds.h"
#include "mc/world/effect/MobEffectInstance.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/item/enchanting/EnchantmentInstance.h"
#include "mc/world/item/enchanting/ItemEnchants.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/ChunkPos.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/PlayerSleepStatus.h"
#include "mc/world/level/biome/Biome.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockChangeContext.h"
#include "mc/world/level/block/states/BlockState.h"
#include "mc/world/level/chunk/LevelChunkTag.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/pathfinder/Path.h"
#include "mc/world/level/storage/LevelStorage.h"
#include "mc/world/level/storage/db_helpers/Category.h"
#include "mc/world/phys/AABB.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
/*  Level: biomes, spawn point, save data, weather, pathfinding, sleep  */

bool api_level_get_biome(int32_t dim, int32_t x, int32_t y, int32_t z,
                         void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return false;
  // tryGetBiome is inlined away, so the nullable read is gone and only the
  // reference-returning getBiome is left. An unloaded chunk used to report
  // failure here and now answers with whatever that call yields.
  auto const *biome = &bs->getBiome(BlockPos{x, y, z});
  // Biome has no getName(). The id string lives in the public member
  // mHash, a TypedStorage<HashedString>. It is bound to a
  // HashedString const& first and then getString() is called, because
  // going from TypedStorage to HashedString to string to string_view
  // needs an explicit hop: two implicit user-defined conversions are not
  // allowed.
  ::HashedString const &hash = biome->mHash;
  sink(ctx, ps(hash.getString()));
  return true;
  PIER_API_GUARD_END
}

bool api_level_find_path(PierActorId id, int32_t x, int32_t y, int32_t z,
                         void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *actor = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!actor)
    return false;
  auto navigation =
      actor->getEntityContext().tryGetComponent<NavigationComponent>();
  if (!navigation)
    return false;
  auto path = actor->getLevel().findPath(*actor, x, y, z, *navigation);
  std::string result = "{nodes:[";
  bool reached = false;
  if (path) {
    auto const &nodes = path->mNodes.get();
    // The engine also calls a path to a projected walkable cell Full.
    reached = path->mCompletionType == PathCompletionType::Full &&
              !nodes.empty() && nodes.back().pos.get() == BlockPos{x, y, z};
    bool first = true;
    for (auto const &node : nodes) {
      auto const &p = node.pos.get();
      if (!first)
        result += ',';
      first = false;
      result += "{x:" + snbtNum(p.x) + ",y:" + snbtNum(p.y) +
                ",z:" + snbtNum(p.z) + "}";
    }
  }
  result += reached ? "],reached:1b}" : "],reached:0b}";
  sink(ctx, ps(result));
  return true;
  PIER_API_GUARD_END
}

bool api_level_get_default_spawn(int32_t *x, int32_t *y, int32_t *z) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level || !x || !y || !z)
    return false;
  auto pos = level->getDefaultSpawn();
  *x = pos.x;
  *y = pos.y;
  *z = pos.z;
  return true;
  PIER_API_GUARD_END
}

bool api_level_set_default_spawn(int32_t x, int32_t y, int32_t z) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level)
    return false;
  level->setDefaultSpawn(BlockPos{x, y, z});
  return true;
  PIER_API_GUARD_END
}

bool api_level_save() {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level)
    return false;
  level->save();
  return true;
  PIER_API_GUARD_END
}

/**
 * Builds the key prefix of one chunk.
 *
 * `<chunkX:i32 LE><chunkZ:i32 LE>`, followed by `<dimension:i32 LE>` outside
 * the overworld. The overworld, dim 0, has no third field. Adding it there
 * makes the prefix match no key at all and the caller concludes the chunk was
 * empty to begin with.
 */
std::string chunkKeyPrefix(int32_t dim, int32_t chunk_x, int32_t chunk_z) {
  std::string out;
  auto put_le = [&out](int32_t v) {
    uint32_t u = static_cast<uint32_t>(v);
    out.push_back(static_cast<char>(u & 0xFF));
    out.push_back(static_cast<char>((u >> 8) & 0xFF));
    out.push_back(static_cast<char>((u >> 16) & 0xFF));
    out.push_back(static_cast<char>((u >> 24) & 0xFF));
  };
  put_le(chunk_x);
  put_le(chunk_z);
  if (dim != 0)
    put_le(dim);
  return out;
}

bool isChunkSuffix(std::string_view suffix) {
  if (suffix.empty())
    return false;
  auto tag = static_cast<LevelChunkTag>(suffix.front());
  return magic_enum::enum_contains(tag) &&
         suffix.size() == (tag == LevelChunkTag::SubChunkPrefix ? 2 : 1);
}

struct ChunkKeySuffix {
  char tag;
  std::optional<char> subchunk;
};

template <class Visitor>
int32_t visitChunkKeys(LevelStorage &storage, std::string const &prefix,
                       Visitor visit) {
  std::vector<ChunkKeySuffix> suffixes;
  // Bedrock strips the prefix in its callback. Longer suffixes in an overworld
  // scan belong to other dimensions at the same chunk coordinates.
  storage.forEachKeyWithPrefix(prefix, DBHelpers::Category::Chunk,
                               [&](std::string_view suffix, std::string_view) {
                                 if (isChunkSuffix(suffix)) {
                                   auto y = suffix.size() == 2
                                                ? std::optional{suffix[1]}
                                                : std::nullopt;
                                   suffixes.push_back({suffix[0], y});
                                 }
                               });
  // End the storage iteration before a visitor can modify the database.
  std::string key = prefix;
  for (auto const &suffix : suffixes) {
    key.resize(prefix.size());
    key.push_back(suffix.tag);
    if (suffix.subchunk)
      key.push_back(*suffix.subchunk);
    visit(key);
  }
  return static_cast<int32_t>(suffixes.size());
}

int32_t api_level_delete_chunk_keys(int32_t dim, int32_t chunk_x,
                                    int32_t chunk_z) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level || !level->hasLevelStorage())
    return -1;
  if (auto live = bridge::loadedDimension(dim, level);
      live && live->getBlockSourceFromMainChunkSource().hasChunk(
                  ChunkPos{chunk_x, chunk_z}, true))
    return -1;
  auto &storage = level->getLevelStorage();
  return visitChunkKeys(storage, chunkKeyPrefix(dim, chunk_x, chunk_z),
                        [&](std::string const &key) {
                          storage.deleteData(key, DBHelpers::Category::Chunk);
                        });
  PIER_API_GUARD_END_VAL(-1)
}

bool looksLikeChunkKey(std::string_view key) {
  if (key.size() == 9 || key.size() == 10)
    return isChunkSuffix(key.substr(8));
  if (key.size() == 13 || key.size() == 14)
    return isChunkSuffix(key.substr(12));
  return false;
}

int32_t api_level_chunk_keys(int32_t dim, int32_t chunk_x, int32_t chunk_z,
                             void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level || !level->hasLevelStorage())
    return -1;
  return visitChunkKeys(level->getLevelStorage(),
                        chunkKeyPrefix(dim, chunk_x, chunk_z),
                        [&](std::string const &key) { sink(ctx, ps(key)); });
  PIER_API_GUARD_END_VAL(-1)
}

/**
 * Deletes one key of the chunk category as given.
 *
 * The content of the key is not interpreted. That is what makes erasing a whole
 * chunk safe: it requires no understanding of the subchunk palette or the bit
 * packing format.
 */
bool api_level_delete_key(PierStr key) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level || !level->hasLevelStorage() || key.len == 0)
    return false;
  // Only keys matching the chunk key layout are accepted. Accepting any
  // key would let a single mistaken call erase anything in the save,
  // including player_*, scoreboard, portals and
  // LevelChunkMetaDataDictionary.
  if (!looksLikeChunkKey(sv(key))) {
    hostLogger().error("[api] {}", pier::trf("api.gap_fill.1", key.len));
    return false;
  }
  // `deleteData` takes a `std::string const&`. The temporary lives to the
  // end of this statement and the deletion is committed synchronously
  // into the write batch.
  level->getLevelStorage().deleteData(toString(key),
                                      ::DBHelpers::Category::Chunk);
  return true;
  PIER_API_GUARD_END
}

/**
 * Whether the chunks covering this area are loaded.
 *
 * The signature is a center plus a radius and not two corners, because this
 * version of BlockSource::hasChunksAt has only the
 * (BlockPos const&, int, bool) overload, so the caller's box is converted.
 *
 * The radius is shrunk by one. A chunk loads as a whole, so any point inside
 * answers for the whole chunk. At the full radius a 16-wide box exactly touches
 * the first cell of the neighboring chunk, so a loaded neighbor reads as a
 * loaded chunk here and the erase never finds its moment.
 *
 * The third argument, ignoreClientChunk, is true: the question is whether the
 * server holds data here, and a client cache says nothing about it. */
int32_t api_level_chunks_loaded(int32_t dim, int32_t min_x, int32_t min_z,
                                int32_t max_x, int32_t max_z) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return -1;
  int32_t cx = (min_x + max_x) / 2;
  int32_t cz = (min_z + max_z) / 2;
  int32_t half_x = (max_x - min_x) / 2;
  int32_t half_z = (max_z - min_z) / 2;
  int32_t r = half_x < half_z ? half_x : half_z;
  if (r > 0)
    --r; // Shrink by one so the neighbor is not touched
  if (r < 0)
    r = 0;
  // y is taken at ground level. A chunk loads as a full column so the
  // value of y does not change the answer, but an out-of-range y makes
  // some versions return false outright.
  BlockPos at{cx, 0, cz};
  return bs->hasChunksAt(at, r, true) ? 1 : 0;
  // -1 is the agreed failure value of this family. 0 would be read
  // as a real answer.
  PIER_API_GUARD_END_VAL(-1)
}

bool api_level_get_sleep_status(void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level)
    return false;
  // PlayerSleepStatus carries the current sleeping count, the required count,
  // and the engine's result for whether the sleep condition is met. The ABI
  // exposes that result plus the total and sleeping player counts.
  auto const ss = level->getSleepStatus();
  int const totalPlayers = level->getActivePlayerCount();
  int const activeSleeping = ss.mSleepingPlayerCount;
  // An empty world has a zero-player quorum, so mAbleToSleep alone can be true
  // even though nobody is sleeping. Do not report that as a sleeping world.
  bool const sleeping = totalPlayers > 0 && ss.mAbleToSleep;
  std::string snbt = "{sleeping:" + std::string(sleeping ? "1b" : "0b");
  snbt += ",total_players:" + snbtNum(totalPlayers);
  snbt += ",active_sleeping:" + snbtNum(activeSleeping) + "}";
  sink(ctx, ps(snbt));
  return true;
  PIER_API_GUARD_END
}

bool api_level_update_weather(float rain_level, int32_t rain_time,
                              float lightning_level, int32_t lightning_time) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level)
    return false;
  level->updateWeather(rain_level, rain_time, lightning_level, lightning_time);
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.level_get_biome = &api_level_get_biome;
  api.level_find_path = &api_level_find_path;
  api.level_get_default_spawn = &api_level_get_default_spawn;
  api.level_set_default_spawn = &api_level_set_default_spawn;
  api.level_save = &api_level_save;
  api.level_delete_chunk_keys = &api_level_delete_chunk_keys;
  api.level_chunk_keys = &api_level_chunk_keys;
  api.level_delete_key = &api_level_delete_key;
  api.level_chunks_loaded = &api_level_chunks_loaded;
  api.level_get_sleep_status = &api_level_get_sleep_status;
  api.level_update_weather = &api_level_update_weather;
}

[[maybe_unused]] spi::SlotPackReg reg{{"level-data", &fill}};
} // namespace
} // namespace pier::api_impl
