/** supplied_generator.h: terrain a mod fills, one chunk at a time.
 *
 * Derives from FlatWorldGenerator for the prototype BlockVolume and the
 * structure queries. The registered callback supplies the materials.
 *
 * The two palettes are resolved to Block and Biome pointers once, at
 * registration, and the boundary carries nothing but indices after that. A
 * chunk is 98304 entries, and looking names up per chunk is the difference
 * between a generator and a stall.
 *
 * What this host does not know is the shape of the terrain, and that is the
 * point. A layer stack, a grid of plots, a noise field and a binary format read
 * off disk are one thing from here: something that fills a buffer when asked.
 */
#pragma once

#include <atomic>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "mc/world/level/levelgen/flat/FlatWorldGenerator.h"

#include "pier/host/hosted_mod.h"
#include "pier/dimensions/gen/native_structures.h"
#include "sdk/abi.h"

class ChunkViewSource;
enum class GeneratorType : int;
class Biome;
class Block;
class Dimension;
class LevelChunk;
namespace Json {
class Value;
}

namespace pier::dimensions {
/** The resolved palettes and the callback of one generated dimension. Built
 * once, read from every chunk worker, never written again. */
struct SuppliedTerrain {
  std::vector<Block const *> materials;
  std::vector<Biome const *> biomes;
  std::unordered_map<Block const *, std::uint16_t> materialIds;
  std::unordered_map<Biome const *, std::uint16_t> biomeIds;
  PierGenerateChunkFn fn = nullptr;
  void *user = nullptr;
  /** The mod that registered it, for the line said when it is gone. */
  std::weak_ptr<HostedMod> owner;
  PierTaskCb release = nullptr;
  int dimension = -1;
};

/** Resolves both palettes against the live registries, or returns null and says
 *  which name failed. A name that is not there would otherwise become a hole in
 * the terrain that shows up only once someone walks into it. */
std::shared_ptr<SuppliedTerrain> resolveSuppliedTerrain(
    std::string const &dimName, std::string const &materialPalette,
    std::string const &biomePalette, PierGenerateChunkFn fn, void *user,
    HostedMod &owner, PierTaskCb release, std::vector<std::string> &problems);

/** Publishes a provider after native registration. Release never overlaps a
 * fill. */
void rememberSuppliedTerrain(std::string const &name,
                             std::shared_ptr<SuppliedTerrain const> terrain);
bool terrainOwnedByAnother(std::string const &name, HostedMod const *owner);
void forgetSuppliedTerrain(std::string const &name);
void clearSuppliedTerrains();

/** Applies the registered overlay to the center chunk without loading
 * neighbours. */
bool needsNativeOverlay(int dimension);
void markNativeOverlay(int dimension);
bool enableOverlayHook(GeneratorType generator);
void removeOverlayHooks();
bool applyNativeOverlay(ChunkViewSource &view);

class SuppliedGenerator final : public FlatWorldGenerator {
  std::atomic<int> mRefused{0};
  /** What a chunk that could not be filled is made of. */
  Block const *mAir = nullptr;
  bool mHasStructures;
  std::int32_t mMinY = 0;
  std::int32_t mHeight = 0;
  /** Taken at construction: WorldGenerator does not keep the Dimension, and the
   *  chunk path must not reach back into the level from a worker thread anyway.
   */
  std::int32_t mDimId = 0;
  std::string mDimName;

  struct ThreadBuffer {
    std::vector<Block const *> blocks;
    std::vector<std::uint16_t> materials;
    std::vector<std::uint16_t> biomes, extra, biomes3d;
    std::optional<BlockVolume> volume;
  };
  ThreadBuffer &acquireBuffer();
  /** Fills a chunk with what the mod returns. False when there is nothing to
   *  use, and then the chunk is as it was. */
  bool fill(LevelChunk &lc, ThreadBuffer &buf);
  /** Air and the default biome, never written to the save. */
  void fillEmpty(LevelChunk &lc, ThreadBuffer &buf);

public:
  SuppliedGenerator(Dimension &dimension, uint seed, Json::Value const &options,
                    std::int32_t minY, std::int32_t height,
                    std::string const &defaultBiome,
                    NativeStructures const &structures);
  bool structurePostProcessChunk(ChunkViewSource &view) override;
  bool findNearestStructureFeature(HashedString type, BlockPos const &origin,
                                   BlockPos &pos, bool newOnly,
                                   std::optional<HashedString> biomeTag,
                                   int radius) override;
  HashedString findStructureFeatureTypeAt(BlockPos const &pos) override;
  bool isStructureFeatureTypeAt(BlockPos const &pos,
                                HashedString type) const override;
  void garbageCollectBlueprints(buffer_span<ChunkPos> chunks) override;
  void loadChunk(LevelChunk &lc,
                 bool forceImmediateReplacementDataLoad) override;
};
} // namespace pier::dimensions
