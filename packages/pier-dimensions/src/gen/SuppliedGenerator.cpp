/**
 * SuppliedGenerator.cpp: fills a chunk from whatever the owning mod returns.
 *
 * Full generation supplies a block volume and biome columns with optional 3-D
 * overrides. Native overlays snapshot both block layers and the 3-D biomes,
 * then commit only edits after validating the callback output.
 *
 * This runs on chunk worker threads and calls out of the process image into a
 * mod. The contract that makes it safe is on PierGenerateChunkFn in abi.h; what
 * is enforced here is the part a caller cannot get wrong by being careful: the
 * buffer is the host's, the indices are bounds-checked before they become
 * pointers, and a throw does not cross back in.
 */
#include "pier/dimensions/dim/complete_base_types.h"

#include "pier/dimensions/gen/supplied_generator.h"

#include "mc/dataloadhelper/DefaultDataLoadHelper.h"
#include "mc/world/item/SaveContext.h"
#include "mc/world/item/SaveContextFactory.h"
#include "mc/world/item/registry/ItemRegistryManager.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/block/actor/BlockActor.h"
#include "mc/world/level/block/actor/VanillaBlockActorFactory.h"
#include "mc/world/level/chunk/ChunkViewSource.h"
#include "pier/host/spi.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <mutex>
#include <numeric>
#include <shared_mutex>
#include <unordered_map>
#include <unordered_set>
#include <utility>

#include "ll/api/service/Bedrock.h"

#include "mc/deps/core/string/HashedString.h"
#include "mc/world/level/ChunkBlockPos.h"
#include "mc/world/level/ChunkLocalHeight.h"
#include "mc/world/level/ChunkPos.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/biome/Biome.h"
#include "mc/world/level/biome/registry/BiomeRegistry.h"
#include "mc/world/level/biome/source/FixedBiomeSource.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockVolume.h"
#include "mc/world/level/block/registry/BlockTypeRegistry.h"
#include "mc/world/level/chunk/ChunkState.h"
#include "mc/world/level/chunk/LevelChunk.h"
#include "mc/world/level/dimension/Dimension.h"

#include "pier/support/i18n.h"
#include "pier/support/log.h"

namespace pier::dimensions {
namespace {
using ::pier::hostLogger;
constexpr int kW = 16;
constexpr int kColumns = kW * kW;
// How many chunks of a dimension are named in the log. A generator that fails
// fails for every chunk.
constexpr int kRefusalsSaid = 20;

Block const *lookupBlock(std::string const &id) {
  if (id.starts_with('{')) {
    auto tag = CompoundTag::fromSnbt(id);
    if (!tag)
      return nullptr;
    auto block = Block::tryGetFromRegistry(*tag);
    return block ? &*block : nullptr;
  }
  auto block = Block::tryGetFromRegistry(HashedString{id});
  return block ? &*block : nullptr;
}

/** Newline-separated, trimmed, empty lines dropped. The palettes arrive this
 * way because a mod writes them once and the host reads them once; a structured
 *  encoding for two lists of names buys nothing and has to be parsed on both
 *  sides. */
std::vector<std::string> lines(std::string const &text) {
  std::vector<std::string> out;
  std::size_t at = 0;
  while (at <= text.size()) {
    auto end = text.find('\n', at);
    if (end == std::string::npos)
      end = text.size();
    auto line = text.substr(at, end - at);
    while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
      line.pop_back();
    std::size_t lead = 0;
    while (lead < line.size() && line[lead] == ' ')
      ++lead;
    line = line.substr(lead);
    if (!line.empty())
      out.push_back(std::move(line));
    if (end == text.size())
      break;
    at = end + 1;
  }
  return out;
}
} // namespace

namespace {
using Provider = std::shared_ptr<SuppliedTerrain const>;
std::shared_mutex providersMutex;
std::unordered_set<int> overlays;
std::unordered_map<std::string, Provider> providers;

struct EntityWrites {
  int minY, height;
  std::unordered_map<std::size_t, CompoundTag> tags;
  LevelChunk *original = nullptr;
  BlockSource *source = nullptr;
  static bool read(void *context, int32_t kind, uint8_t x, int32_t y, uint8_t z,
                   void *target, PierStrSink sink) noexcept {
    try {
      auto &self = *static_cast<EntityWrites *>(context);
      if (!self.original || x >= 16 || z >= 16 || y < self.minY ||
          y >= self.minY + self.height)
        return false;
      ChunkBlockPos pos{x, ChunkLocalHeight{static_cast<short>(y - self.minY)},
                        z};
      auto &chunk = *self.original;
      if (kind == 2) {
        HashedString const &id = chunk.getBiome(pos).mHash;
        sink(target, ps(id.getString()));
        return true;
      }
      if (kind == 3) {
        auto actor = chunk.getBlockEntity(pos);
        CompoundTag tag;
        if (!actor ||
            !actor->save(tag, *SaveContextFactory::createCloneSaveContext()))
          return false;
        sink(target, ps(wireSnbt(tag)));
        return true;
      }
      if (kind != 0 && kind != 1)
        return false;
      auto cp = chunk.mPosition.get();
      auto const &block =
          kind == 0
              ? chunk.getBlock(pos)
              : self.source->getExtraBlock({cp.x * 16 + x, y, cp.z * 16 + z});
      sink(target, ps(wireSnbt(block.mSerializationId.get())));
      return true;
    } catch (...) {
      return false;
    }
  }
  static bool put(void *context, uint8_t x, int32_t y, uint8_t z,
                  PierStr snbt) noexcept {
    try {
      auto &self = *static_cast<EntityWrites *>(context);
      if (x >= 16 || z >= 16 || y < self.minY || y >= self.minY + self.height ||
          !snbt.ptr)
        return false;
      auto tag = CompoundTag::fromSnbt(sv(snbt));
      if (!tag)
        return false;
      self.tags.insert_or_assign((x * 16 + z) * self.height + y - self.minY,
                                 std::move(*tag));
      return true;
    } catch (...) {
      return false;
    }
  }
};
using Actors = std::vector<std::shared_ptr<BlockActor>>;
// A block with no explicit SNBT still needs its vanilla inventory/ticker.
bool stageDefaultActor(BlockType const &type, BlockPos const &pos,
                       Actors &out) {
  auto actor = VanillaBlockActorFactory::createBlockActor(pos, type);
  if (!actor || actor->getType() != type.mBlockEntityType)
    return false;
  out.push_back(std::move(actor));
  return true;
}
// Once for each kind of block in each dimension: a land may have one in every
// chunk.
void reportNoActor(std::string const &dim, Block const &block,
                   BlockPos const &pos) {
  static std::mutex mutex;
  static std::unordered_set<std::string> said;
  std::string const &name = block.getTypeName();
  {
    std::lock_guard lock{mutex};
    if (!said.insert(dim + ' ' + name).second)
      return;
  }
  hostLogger().error("[dim] {}", pier::trf("dim.generator.no_actor", dim, name,
                                           pos.x, pos.y, pos.z));
}
void placeActors(LevelChunk &chunk, short minY, Actors &actors) {
  for (auto &actor : actors) {
    auto const pos = actor->mPosition.get();
    if (chunk.getBlockEntity({pos, minY}))
      chunk.removeBlockEntity(pos);
    chunk._placeBlockEntity(std::move(actor));
  }
}
/** Turns the staged SNBT into actors. An overlay has the native chunk to fall
 *  back on and gives up all its edits for one bad tag. A generated chunk has
 *  nothing, so with `dropBad` the tag goes and the block keeps its vanilla
 *  data. */
template <class BlockAt>
bool prepareActors(LevelChunk &chunk, EntityWrites &writes, BlockAt blockAt,
                   Actors &out, bool dropBad, std::size_t &dropped) {
  auto cp = chunk.mPosition.get();
  if (cp.x < INT32_MIN / 16 || cp.x > INT32_MAX / 16 || cp.z < INT32_MIN / 16 ||
      cp.z > INT32_MAX / 16)
    return false;
  DefaultDataLoadHelper helper{};
  for (auto it = writes.tags.begin(); it != writes.tags.end();) {
    auto const i = it->first;
    auto &tag = it->second;
    auto column = i / writes.height;
    BlockPos pos{cp.x * 16 + static_cast<int>(column / 16),
                 writes.minY + static_cast<int>(i % writes.height),
                 cp.z * 16 + static_cast<int>(column % 16)};
    auto const &type = blockAt(i).getBlockType();
    bool placed = false;
    if (type.mBlockEntityType != BlockActorType::Undefined) {
      tag.putInt("x", pos.x);
      tag.putInt("y", pos.y);
      tag.putInt("z", pos.z);
      auto actor = BlockActor::loadStatic(type, pos, chunk.mLevel, tag, helper);
      if (actor && actor->getType() == type.mBlockEntityType &&
          actor->mPosition.get() == pos) {
        out.push_back(std::move(actor));
        placed = true;
      }
    }
    if (placed) {
      ++it;
      continue;
    }
    if (!dropBad)
      return false;
    ++dropped;
    it = writes.tags.erase(it);
  }
  return true;
}
Provider invoke(std::string const &name, PierChunkRequest &req,
                SuppliedTerrain const *expected = nullptr) {
  std::shared_lock lock{providersMutex};
  auto it = providers.find(name);
  if (it == providers.end() || (expected && it->second.get() != expected) ||
      it->second->dimension != req.dim_id)
    return {};
  auto owner = it->second->owner.lock();
  if (!owner)
    return {};
  CallbackScope scope{owner.get(), "generate_chunk"};
  if (scope.revoked())
    return {};
  try {
    if (it->second->fn(it->second->user, &req))
      return it->second;
  } catch (...) {
    // Reject the chunk rather than committing buffers from an interrupted
    // callback.
  }
  return {};
}

void release(Provider const &p) {
  if (p && p->release)
    p->release(p->user);
}
void teardownTerrain(HostedMod *owner) {
  std::unique_lock lock{providersMutex};
  std::erase_if(providers, [owner](auto const &entry) {
    if (entry.second->owner.lock().get() != owner)
      return false;
    release(entry.second);
    return true;
  });
}
[[maybe_unused]] spi::TeardownReg
    teardown{{30, "dimension-generators", teardownTerrain}};
} // namespace

bool terrainOwnedByAnother(std::string const &name, HostedMod const *owner) {
  std::shared_lock lock{providersMutex};
  auto it = providers.find(name);
  return it != providers.end() && it->second->owner.lock().get() != owner;
}
void rememberSuppliedTerrain(std::string const &name, Provider p) {
  std::unique_lock lock{providersMutex};
  auto &slot = providers[name];
  release(std::exchange(slot, std::move(p)));
}
void forgetSuppliedTerrain(std::string const &name) {
  std::unique_lock lock{providersMutex};
  if (auto node = providers.extract(name))
    release(node.mapped());
}

bool needsNativeOverlay(int id) {
  std::shared_lock lock{providersMutex};
  return overlays.contains(id);
}
void markNativeOverlay(int id) {
  std::unique_lock lock{providersMutex};
  overlays.insert(id);
}
void clearSuppliedTerrains() {
  std::unique_lock lock{providersMutex};
  for (auto const &[_, p] : providers)
    release(p);
  providers.clear();
  overlays.clear();
}

std::shared_ptr<SuppliedTerrain>
resolveSuppliedTerrain(std::string const &dimName,
                       std::string const &materialPalette,
                       std::string const &biomePalette, PierGenerateChunkFn fn,
                       void *user, HostedMod &owner, PierTaskCb releaseFn,
                       std::vector<std::string> &problems) {
  if (!fn) {
    problems.push_back(
        "no generator callback was given, so nothing would fill the terrain");
    return nullptr;
  }
  auto mats = lines(materialPalette);
  auto bios = lines(biomePalette);
  if (mats.empty() || bios.empty()) {
    problems.push_back(
        "the material and biome palettes must each name at least one entry");
    return nullptr;
  }
  // Index 0 is what an untouched column holds, and the mod is entitled to leave
  // columns untouched. Anything but air there turns "nothing here" into a solid
  // world, which is not a mistake the terrain can recover from.
  if (mats.front() != "minecraft:air") {
    problems.push_back(
        "material palette entry 0 is '" + mats.front() +
        "'; it must be minecraft:air, which is what an untouched column holds");
    return nullptr;
  }
  if (mats.size() > 0xFFFF || bios.size() > 0xFFFF) {
    problems.push_back(
        "a palette has more than 65535 entries and the indices are 16 bit");
    return nullptr;
  }

  auto out = std::make_shared<SuppliedTerrain>();
  out->fn = fn;
  out->user = user;
  out->owner = owner.weak_from_this();
  out->release = releaseFn;

  auto level = ll::service::getLevel();
  if (!level) {
    problems.push_back("Level is not open, so no palette can be resolved");
    return nullptr;
  }
  auto &biomeRegistry = level->getBiomeRegistry();
  for (auto const &name : mats) {
    // Every unknown name, not the first: a palette holds a handful and stopping
    // at one turns fixing them into a restart each.
    auto const *b = lookupBlock(name);
    if (!b) {
      problems.push_back("block '" + name + "' is not in the registry");
      continue;
    }
    // Said now and by name, on the thread that asked. Generation would come
    // upon it on a worker, in whatever chunk somebody walks into.
    if (auto const &type = b->getBlockType();
        type.mBlockEntityType != BlockActorType::Undefined) {
      Actors trial;
      if (!stageDefaultActor(type, BlockPos{0, 0, 0}, trial))
        hostLogger().warn(
            "[dim] {}",
            pier::trf("dim.generator.no_actor_palette", dimName, name));
    }
    out->materialIds.try_emplace(b,
                                 static_cast<uint16_t>(out->materials.size()));
    out->materials.push_back(b);
  }
  for (auto const &name : bios) {
    Biome const *b = biomeRegistry.lookupByName(name);
    if (!b) {
      problems.push_back(
          "biome '" + name +
          "' is not in the registry. Custom biomes come from a "
          "behavior pack loaded before mods; check the pack and the spelling");
      continue;
    }
    out->biomeIds.try_emplace(b, static_cast<uint16_t>(out->biomes.size()));
    out->biomes.push_back(b);
  }
  if (out->materials.size() != mats.size() ||
      out->biomes.size() != bios.size()) {
    problems.push_back(
        "'" + dimName +
        "' was not registered: a palette names something the registries "
        "do not have, and a missing entry becomes a hole in the terrain that "
        "shows up "
        "only once someone walks into it");
    return nullptr;
  }
  return out;
}

SuppliedGenerator::SuppliedGenerator(Dimension &dimension, uint seed,
                                     Json::Value const &options,
                                     std::int32_t minY, std::int32_t height,
                                     std::string const &defaultBiome,
                                     NativeStructures const &structures)
    : FlatWorldGenerator(dimension, seed, options),
      mHasStructures(!structures.empty()), mMinY(minY), mHeight(height),
      mDimId(static_cast<std::int32_t>(dimension.getDimensionId())),
      mDimName(dimension.mName.get()) {
  mBiome = dimension.mLevel.getBiomeRegistry().lookupByName(defaultBiome);
  if (mBiome)
    mBiomeSource = std::make_unique<FixedBiomeSource>(*mBiome);
  mAir = lookupBlock("minecraft:air");
  installNativeStructures(*mStructureFeatureRegistry, seed, structures);
}

bool SuppliedGenerator::structurePostProcessChunk(ChunkViewSource &view) {
  return mHasStructures ? placeNativeStructures(*this, view)
                        : FlatWorldGenerator::structurePostProcessChunk(view);
}

bool SuppliedGenerator::findNearestStructureFeature(
    HashedString type, BlockPos const &origin, BlockPos &pos, bool newOnly,
    std::optional<HashedString> biomeTag, int radius) {
  if (mHasStructures)
    return WorldGenerator::findNearestStructureFeature(
        std::move(type), origin, pos, newOnly, std::move(biomeTag), radius);
  return FlatWorldGenerator::findNearestStructureFeature(
      std::move(type), origin, pos, newOnly, std::move(biomeTag), radius);
}
HashedString
SuppliedGenerator::findStructureFeatureTypeAt(BlockPos const &pos) {
  return mHasStructures ? WorldGenerator::findStructureFeatureTypeAt(pos)
                        : FlatWorldGenerator::findStructureFeatureTypeAt(pos);
}
bool SuppliedGenerator::isStructureFeatureTypeAt(BlockPos const &pos,
                                                 HashedString type) const {
  return mHasStructures
             ? WorldGenerator::isStructureFeatureTypeAt(pos, std::move(type))
             : FlatWorldGenerator::isStructureFeatureTypeAt(pos,
                                                            std::move(type));
}
void SuppliedGenerator::garbageCollectBlueprints(buffer_span<ChunkPos> chunks) {
  if (mHasStructures)
    WorldGenerator::garbageCollectBlueprints(chunks);
  else
    FlatWorldGenerator::garbageCollectBlueprints(chunks);
}

SuppliedGenerator::ThreadBuffer &SuppliedGenerator::acquireBuffer() {
  static thread_local ThreadBuffer buf;
  auto const size =
      static_cast<std::size_t>(kColumns) * static_cast<std::size_t>(mHeight);
  if (buf.blocks.size() != size) {
    buf.blocks.assign(size, nullptr);
    buf.materials.assign(size, 0);
    buf.extra.resize(size);
    buf.biomes3d.resize(size);
    buf.biomes.assign(static_cast<std::size_t>(kColumns), 0);
  }
  buf.volume = mPrototype;
  buf.volume->mDimensionBottom = mMinY;
  buf.volume->mHeight = static_cast<uint>(mHeight);
  buf.volume->mBlocks->mBegin = buf.blocks.data();
  buf.volume->mBlocks->mEnd = buf.blocks.data() + buf.blocks.size();
  return buf;
}

void SuppliedGenerator::loadChunk(LevelChunk &lc, bool) {
  auto &buf = acquireBuffer();
  auto const &chunkPos = lc.mPosition.get();
  // Whatever became of it, the chunk has to leave Generating here. The engine's
  // next stage takes that for granted and ends the process when it finds one
  // that has not.
  if (!fill(lc, buf)) {
    if (mRefused.fetch_add(1) < kRefusalsSaid)
      hostLogger().error(
          "[dim] {}",
          pier::trf("dim.generator.refused", mDimName, chunkPos.x, chunkPos.z));
    fillEmpty(lc, buf);
  }
  lc.recomputeHeightMap(false);
  if (mHasStructures)
    prepareNativeStructures(*this, lc);
  if (!lc.tryChangeState(ChunkState::Generating, ChunkState::Generated)) {
    hostLogger().error("[supplied] {}", pier::trf("dim.supplied_generator.2",
                                                  chunkPos.x, chunkPos.z));
  }
}
void SuppliedGenerator::fillEmpty(LevelChunk &lc, ThreadBuffer &buf) {
  // For this session only. The cause may be gone the next time, the mod that
  // fills this land being on its way out at a shutdown for one, and a hole that
  // was saved would stay. Unsaved, the chunk is made again when it is next
  // loaded.
  lc.mReadOnly = true;
  lc.mSaveIfNeverSaved = false;
  lc.mSaveNonActorDataIfDirty = false;
  if (!mAir)
    return;
  std::fill(buf.blocks.begin(), buf.blocks.end(), mAir);
  lc.setBlockVolume(*buf.volume, 0);
  if (!mBiome)
    return;
  for (unsigned char x = 0; x < kW; ++x)
    for (unsigned char z = 0; z < kW; ++z)
      lc._setBiome(*mBiome, {x, ChunkLocalHeight{0}, z}, true);
}
bool SuppliedGenerator::fill(LevelChunk &lc, ThreadBuffer &buf) {
  // Chunk workers do not inherit Bedrock's thread-local item registry. Loading
  // a container's Items without it terminates the process rather than returning
  // an error.
  auto items = lc.mLevel.getItemRegistry().mWeakRegistry.lock();
  if (!items)
    return false;
  ItemRegistryManager::ScopedItemRegistry itemScope{items};
  auto const &chunkPos = lc.mPosition.get();
  std::fill(buf.materials.begin(), buf.materials.end(),
            static_cast<std::uint16_t>(0));
  std::fill(buf.biomes.begin(), buf.biomes.end(),
            static_cast<std::uint16_t>(0));

  PierChunkRequest req{};
  req.dim_id = mDimId;
  req.chunk_x = chunkPos.x;
  req.chunk_z = chunkPos.z;
  req.min_y = mMinY;
  req.height = mHeight;
  req.out_materials = buf.materials.data();
  req.out_biomes = buf.biomes.data();

  req.out_extra = buf.extra.data();
  req.out_biomes_3d = buf.biomes3d.data();
  std::fill(buf.extra.begin(), buf.extra.end(), 0);
  std::fill(buf.biomes3d.begin(), buf.biomes3d.end(), UINT16_MAX);
  EntityWrites writes{mMinY, mHeight, {}};
  req.context = &writes;
  req.put_block_entity = &EntityWrites::put;
  req.read_original = &EntityWrites::read;
  auto terrain = invoke(mDimName, req);
  Actors actors;
  std::size_t dropped = 0;
  if (!terrain ||
      std::ranges::any_of(
          buf.materials,
          [&](auto i) { return i >= terrain->materials.size(); }) ||
      std::ranges::any_of(
          buf.extra, [&](auto i) { return i >= terrain->materials.size(); }) ||
      std::ranges::any_of(
          buf.biomes, [&](auto i) { return i >= terrain->biomes.size(); }) ||
      std::ranges::any_of(buf.biomes3d,
                          [&](auto i) {
                            return i != UINT16_MAX &&
                                   i >= terrain->biomes.size();
                          }) ||
      !prepareActors(
          lc, writes,
          [&](std::size_t i) -> Block const & {
            return *terrain->materials[buf.materials[i]];
          },
          actors, true, dropped))
    return false;
  if (dropped != 0 && mRefused.fetch_add(1) < kRefusalsSaid)
    hostLogger().error("[dim] {}",
                       pier::trf("dim.generator.dropped", mDimName, chunkPos.x,
                                 chunkPos.z, dropped));
  for (std::size_t i = 0; i < buf.blocks.size(); ++i) {
    auto block = terrain->materials[buf.materials[i]];
    buf.blocks[i] = block;
    auto const &type = block->getBlockType();
    if (type.mBlockEntityType != BlockActorType::Undefined &&
        !writes.tags.contains(i)) {
      auto col = static_cast<int>(i / mHeight);
      BlockPos world{chunkPos.x * 16 + col / 16,
                     mMinY + static_cast<int>(i % mHeight),
                     chunkPos.z * 16 + col % 16};
      // A block that cannot be given its data costs that block and not the
      // chunk.
      if (!stageDefaultActor(type, world, actors)) {
        reportNoActor(mDimName, *block, world);
        buf.blocks[i] = terrain->materials.front();
      }
    }
  }
  lc.setBlockVolume(*buf.volume, 0);
  for (unsigned char x = 0; x < kW; ++x) {
    for (unsigned char z = 0; z < kW; ++z) {
      auto const column = static_cast<std::size_t>(x) * kW + z;
      lc._setBiome(*terrain->biomes[buf.biomes[column]],
                   {x, ChunkLocalHeight{0}, z}, true);
      for (std::int32_t y = 0; y < mHeight; ++y) {
        auto i = column * mHeight + y;
        ChunkBlockPos pos{x, ChunkLocalHeight{static_cast<short>(y)}, z};
        if (auto extra = buf.extra[i])
          lc.setExtraBlock(pos, *terrain->materials[extra], nullptr);
        if (auto biome = buf.biomes3d[i]; biome != UINT16_MAX)
          lc._setBiome(*terrain->biomes[biome], pos, false);
      }
    }
  }
  placeActors(lc, static_cast<short>(mMinY), actors);
  return true;
}
bool applyNativeOverlay(ChunkViewSource &view) {
  if (!view.mLevel || !view.mDimension)
    return false;
  auto &dim = *view.mDimension;
  auto &box = view.mArea->mChunkDataBox;
  ChunkPos cp;
  {
    std::shared_lock lock{box.mMutex};
    auto const &b = box.mContent.mBounds;
    cp = {std::midpoint(b.mMin->x, b.mMax->x),
          std::midpoint(b.mMin->z, b.mMax->z)};
  }
  auto chunk = view.getExistingChunk(cp);
  if (!chunk || cp.x < INT32_MIN / 16 || cp.x > INT32_MAX / 16 ||
      cp.z < INT32_MIN / 16 || cp.z > INT32_MAX / 16)
    return false;
  auto const range = dim.mHeightRange.get();
  int h = range.mMax - range.mMin;
  if (h <= 0)
    return false;
  int id = dim.getDimensionId().mValue;
  Provider p;
  {
    std::shared_lock lock{providersMutex};
    auto it = providers.find(dim.mName.get());
    if (it == providers.end() || it->second->dimension != id)
      return false;
    p = it->second;
  }
  auto items = view.mLevel->getItemRegistry().mWeakRegistry.lock();
  if (!items)
    return false;
  ItemRegistryManager::ScopedItemRegistry itemScope{items};
  BlockSource source{*view.mLevel, dim, view, false, true, false, false};
  struct Cells {
    std::vector<uint16_t> blocks, extra, biomes;
  };
  thread_local Cells before, after;
  auto count = std::size_t{256} * static_cast<std::size_t>(h);
  before.blocks.resize(count);
  before.extra.resize(count);
  before.biomes.resize(count);
  auto local = [h](std::size_t i) {
    return ChunkBlockPos{static_cast<uchar>(i / h / 16),
                         ChunkLocalHeight{static_cast<short>(i % h)},
                         static_cast<uchar>(i / h % 16)};
  };
  auto paletteId = [](auto const &map, auto const &value) -> uint16_t {
    auto it = map.find(&value);
    return it == map.end() ? UINT16_MAX : it->second;
  };
  for (std::size_t i = 0; i < count; ++i) {
    auto pos = local(i);
    BlockPos wp{cp.x * 16 + pos.x, range.mMin + pos.y.mVal, cp.z * 16 + pos.z};
    before.blocks[i] = paletteId(p->materialIds, chunk->getBlock(pos));
    before.extra[i] = paletteId(p->materialIds, source.getExtraBlock(wp));
    before.biomes[i] = paletteId(p->biomeIds, chunk->getBiome(pos));
  }
  after = before;
  std::array<uint16_t, 256> columns{};
  columns.fill(UINT16_MAX);
  EntityWrites writes{range.mMin, h, {}, chunk.get(), &source};
  PierChunkRequest req{id,
                       cp.x,
                       cp.z,
                       range.mMin,
                       h,
                       after.blocks.data(),
                       columns.data(),
                       after.extra.data(),
                       after.biomes.data(),
                       true,
                       &writes,
                       &EntityWrites::put,
                       &EntityWrites::read};
  // A concurrent replacement must never receive indices computed against an
  // older palette.
  auto accepted = invoke(dim.mName.get(), req, p.get());
  if (!accepted)
    return false;
  auto valid = [](auto const &out, auto const &original, std::size_t limit) {
    for (std::size_t i = 0; i < out.size(); ++i)
      if (out[i] != original[i] && out[i] >= limit)
        return false;
    return true;
  };
  if (!valid(after.blocks, before.blocks, p->materials.size()) ||
      !valid(after.extra, before.extra, p->materials.size()) ||
      !valid(after.biomes, before.biomes, p->biomes.size()))
    return false;
  Actors actors;
  std::size_t dropped = 0;
  if (!prepareActors(
          *chunk, writes,
          [&](std::size_t i) -> Block const & {
            return before.blocks[i] == after.blocks[i]
                       ? chunk->getBlock(local(i))
                       : *p->materials[after.blocks[i]];
          },
          actors, false, dropped))
    return false;
  // Create defaults before applying any edits. Rotating a chest must preserve
  // its inventory; only replace a compatible actor when the mod staged SNBT.
  for (std::size_t i = 0; i < count; ++i) {
    if (before.blocks[i] == after.blocks[i] || writes.tags.contains(i))
      continue;
    auto const &type = p->materials[after.blocks[i]]->getBlockType();
    if (type.mBlockEntityType == BlockActorType::Undefined)
      continue;
    auto pos = local(i);
    auto existing = chunk->getBlockEntity(pos);
    if (existing && existing->getType() == type.mBlockEntityType)
      continue;
    if (!stageDefaultActor(
            type,
            {cp.x * 16 + pos.x, range.mMin + pos.y.mVal, cp.z * 16 + pos.z},
            actors))
      return false;
  }
  bool blocksChanged = false;
  for (std::size_t i = 0; i < count; ++i) {
    auto pos = local(i);
    if (before.blocks[i] != after.blocks[i]) {
      BlockPos world{cp.x * 16 + pos.x, range.mMin + pos.y.mVal,
                     cp.z * 16 + pos.z};
      auto block = p->materials[after.blocks[i]];
      if (auto old = chunk->getBlockEntity(pos);
          old && old->getType() != block->getBlockType().mBlockEntityType)
        chunk->removeBlockEntity(world);
      chunk->setBlockSimple(pos, *block);
      blocksChanged = true;
    }
    if (before.extra[i] != after.extra[i])
      chunk->setExtraBlock(pos, *p->materials[after.extra[i]], nullptr);
    if (before.biomes[i] != after.biomes[i])
      chunk->_setBiome(*p->biomes[after.biomes[i]], pos, false);
  }
  placeActors(*chunk, range.mMin, actors);
  if (blocksChanged)
    chunk->recomputeHeightMap(false);
  return true;
}

} // namespace pier::dimensions
