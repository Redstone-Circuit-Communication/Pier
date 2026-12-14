/**
 * SpecDimension.cpp: sky, height and generator choice, all read from the stored
 * spec.
 *
 * The manager passes the persisted terrain recipe and this boot's native
 * structure definitions separately. Template assets stay with the mod; the
 * generator holds immutable host-owned copies while its workers are running.
 *
 * The three structure symbols in the native branch are resolved lazily and not
 * at load: resolving them eagerly pulls in the structure registry before the
 * engine has built it.
 */
#include "pier/dimensions/dim/complete_base_types.h"

#include "pier/dimensions/spec/spec_dimension.h"

#include <algorithm>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "magic_enum.hpp"

#include "ll/api/memory/Memory.h"

#include "mc/common/Brightness.h"
#include "mc/deps/core/math/Color.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/DimensionConversionData.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/LevelSeed64.h"
#include "mc/world/level/biome/Biome.h"
#include "mc/world/level/biome/BiomeIdType.h"
#include "mc/world/level/biome/registry/BiomeRegistry.h"
#include "mc/world/level/biome/source/FixedBiomeSource.h"
#include "mc/world/level/dimension/DimensionArguments.h"
#include "mc/world/level/dimension/NetherBrightnessRamp.h"
#include "mc/world/level/dimension/OverworldBrightnessRamp.h"
#include "mc/world/level/dimension/VanillaDimensions.h"
#include "mc/world/level/levelgen/VoidGenerator.h"
#include "mc/world/level/levelgen/flat/FlatWorldGenerator.h"
#include "mc/world/level/levelgen/structure/EndCityFeature.h"
#include "mc/world/level/levelgen/structure/StructureFeatureRegistry.h"
#include "mc/world/level/levelgen/synth/SimplexNoise.h"
#include "mc/world/level/levelgen/v1/Cavifier.h"
#include "mc/world/level/levelgen/v1/ChunkBlender.h"
#include "mc/world/level/levelgen/v1/ChunkBlenderFactory.h"
#include "mc/world/level/levelgen/v1/NetherGenerator.h"
#include "mc/world/level/levelgen/v1/OverworldGeneratorMultinoise.h"
#include "mc/world/level/levelgen/v1/TheEndGenerator.h"
#include "mc/world/level/levelgen/v1/chunk_blender_util/AttenuationData.h"
#include "mc/world/level/levelgen/v2/ChunkGeneratorStructureState.h"
#include "mc/world/level/storage/Experiments.h"
#include "mc/world/level/storage/LevelData.h"

#include "pier/dimensions/base/utils.h"
#include "pier/dimensions/dim/custom_dimension_manager.h"
#include "pier/dimensions/gen/supplied_generator.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"

namespace pier::dimensions {
namespace {
using ::pier::hostLogger;
using namespace ll::memory_literals;

void *overworldAddress() {
  static void *p =
      "`anonymous namespace'::OverworldDimensionAnon::addStructureFeatures"_sym
          .resolve(true);
  return p;
}
void *netherAddress() {
  static void *p =
      "`anonymous namespace'::NetherDimensionAnon::addStructureFeatures"_sym
          .resolve(true);
  return p;
}
void *endcityAddress() {
  static void *p =
      "??$addStructureFeature@VEndCityFeature@@AEAVDimension@@AEAI@StructureFeatureRegistry@@QEAAAEAVEndCityFeature@@AEAVDimension@@AEAI@Z"_sym
          .resolve(true);
  return p;
}

/** Calls a vanilla dimension's structure-feature registration at `addr`, the
 * exact parameter types given explicitly; warns once per call when the symbol
 * was not found. */
template <class... Params>
bool callStructureFeatures(void *addr, char const *symbol, char const *which,
                           Params... args) {
  if (!addr) {
    hostLogger().warn(
        "[dim] {}", pier::trf("dim.structures.symbol_missing", symbol, which));
    return false;
  }
  ll::memory::addressCall<void *, Params...>(addr, args...);
  return true;
}

bool overworldAddStructureFeatures(StructureFeatureRegistry &registry,
                                   uint seed, bool isLegacy,
                                   BaseGameVersion const &v) {
  return callStructureFeatures<StructureFeatureRegistry &, uint, bool,
                               BaseGameVersion const &>(
      overworldAddress(), "OverworldDimensionAnon::addStructureFeatures",
      "overworld", registry, seed, isLegacy, v);
}
bool netherAddStructureFeatures(StructureFeatureRegistry &registry, uint seed,
                                BaseGameVersion const &v,
                                Experiments const &e) {
  return callStructureFeatures<StructureFeatureRegistry &, uint,
                               BaseGameVersion const &, Experiments const &>(
      netherAddress(), "NetherDimensionAnon::addStructureFeatures", "nether",
      registry, seed, v, e);
}
bool createEndCityFeature(StructureFeatureRegistry *self, Dimension &dimension,
                          uint &seed) {
  auto *addr = endcityAddress();
  if (!addr) {
    hostLogger().warn("[dim] {}", pier::trf("dim.spec_dimension.1"));
    return false;
  }
  ll::memory::addressCall<EndCityFeature &, StructureFeatureRegistry *,
                          Dimension &, uint &>(addr, self, dimension, seed);
  return true;
}

/** The structure state a generator is given, and why it depends on whether the
 *  features went in.
 *
 *  createNormal fills mPossibleStructures from the level's structure sets, and
 *  placing one of them means looking the matching feature up in the generator's
 *  own StructureFeatureRegistry. That registry is filled by three engine
 *  functions this host reaches by symbol, and on 26.40 none of the three is in
 *  the binary, so createNormal would leave the generator holding every
 * structure set in the game with an empty registry behind them. With no
 * features, the honest state is no possible structures, which is what
 * createFlat with an empty list says. Terrain is unaffected; what is missing is
 * villages and the rest. */
void setStructureState(Dimension &dim, WorldGenerator &gen, uint seed,
                       br::worldgen::StructureSetRegistry const &sets,
                       bool featuresAdded, bool requested = true) {
  if (featuresAdded) {
    gen.mStructureFeatureRegistry->mGeneratorState =
        br::worldgen::ChunkGeneratorStructureState::createNormal(
            seed, gen.getBiomeSource(), sets);
    return;
  }
  if (requested)
    hostLogger().warn("[dim] {}",
                      pier::trf("dim.structures.none", dim.mName.get()));
  gen.mStructureFeatureRegistry->mGeneratorState =
      br::worldgen::ChunkGeneratorStructureState::createFlat(
          seed, gen.getBiomeSource(), {});
}

/** The engine's void generator with a fixed biome, plains when the named one is
 *  missing so that a void never fails to build. */
std::unique_ptr<WorldGenerator> voidWith(Dimension &dim,
                                         std::string const &biome) {
  auto &registry = dim.mLevel.getBiomeRegistry();
  Biome *b = registry.lookupByName(biome);
  if (!b)
    b = registry.lookupByName("minecraft:plains");
  // 26.51: the default biome is a constructor argument.
  auto v = std::make_unique<VoidGenerator>(dim, b ? *b->mId : ::BiomeIdType{});
  if (b) {
    v->mBiome = b;
    v->mBiomeSource = std::make_unique<FixedBiomeSource>(*b);
  }
  return v;
}

/** The biome an engine generator is handed.
 *
 *  The level's biome override is what vanilla passes, and on a normal level it
 * is empty, so the lookup answers with nothing. OverworldGeneratorMultinoise
 * builds its own biome source and does not care; TheEndGenerator and
 * NetherGenerator are each written for one biome and keep what they are given.
 * A live server generating end terrain read a pointer of all ones inside the
 * column loop, which is what a biome that was never there looks like once
 * something walks it, so the generator's own biome is named here when the level
 * does not name one.
 *
 *  Empty when neither is in the registry, which the caller must treat as a
 * refusal: building the generator anyway is the crash this avoids. */
Biome *generatorBiome(Dimension &dim, GeneratorType gen,
                      std::string const &overrideName) {
  auto &registry = dim.mLevel.getBiomeRegistry();
  if (!overrideName.empty()) {
    if (auto *b = registry.lookupByName(overrideName))
      return b;
  }
  char const *fallback = nullptr;
  switch (gen) {
  case GeneratorType::TheEnd:
    fallback = "minecraft:the_end";
    break;
  case GeneratorType::Nether:
    fallback = "minecraft:hell";
    break;
  default:
    return nullptr; // the overworld generators bring their own biome source
  }
  if (auto *b = registry.lookupByName(fallback))
    return b;
  // Named without a namespace on some builds.
  std::string const qualified{fallback};
  std::string const bare = qualified.substr(qualified.find(':') + 1);
  return registry.lookupByName(bare);
}

spec::DimensionSpec specOf(std::string const &name, CompoundTag const &stored) {
  auto [s, problems] = spec::DimensionSpec::fromNbt(stored);
  for (auto const &p : problems)
    hostLogger().warn("[dim] {}", pier::trf("dim.spec_dimension.2", name, p));
  if (!s) {
    // No usable recipe: do not persist a newly generated void chunk.
    hostLogger().error("[dim] {}", pier::trf("dim.spec_dimension.3", name));
    spec::DimensionSpec v;
    v.terrain = spec::Supplied{};
    return v;
  }
  return *s;
}
} // namespace

SpecDimension::SpecDimension(std::string const &name,
                             DimensionFactoryInfo const &info)
    : Dimension(DimensionArguments(std::move(info.arguments), info.dimId,
                                   spec::dimensionHeightOf(info.data), name,
                                   name)),
      mSpec(specOf(name, info.data)), mStructures(info.structures),
      mHeight(spec::dimensionHeightOf(info.data)) {
  if (auto *n = std::get_if<spec::Native>(&mSpec.terrain); n && n->postProcess)
    markNativeOverlay(info.dimId.mValue);
  mDefaultBrightness->sky = Brightness::MAX();
  mHasWeather = mSpec.sky.weather;
  if (mSpec.sky.client == GeneratorType::Nether) {
    mSeaLevel = 32;
    mDimensionBrightnessRamp = std::make_unique<NetherBrightnessRamp>();
  } else {
    mSeaLevel = 63;
    mDimensionBrightnessRamp = std::make_unique<OverworldBrightnessRamp>();
  }
  mDimensionBrightnessRamp->buildBrightnessRamp();
}

/*
 * The sky angle this dimension shows, from its own clock rather than the
 * level's.
 *
 * sky.time belongs beside skylight and weather: all three describe what the sky
 * does and none of them is a property of the terrain. Holding the tick here
 * rather than in a mod keeps a lock on one dimension from moving anyone else's,
 * which is what set_time would do, and needs no packet hook to undo per player.
 *
 * The base implementation is what an unlocked dimension does, so a spec without
 * the field behaves exactly as before.
 */
float SpecDimension::getTimeOfDay(int time, float a) const {
  return Dimension::getTimeOfDay(mSpec.sky.time ? *mSpec.sky.time : time, a);
}

void SpecDimension::init(
    br::worldgen::StructureSetRegistry const &structureSetRegistry) {
  // Skylight follows the sky, not the generator: layered terrain under an end
  // sky is a legitimate combination and it must be dark the way the end is.
  mHasSkylight = mSpec.sky.skylight;
  Dimension::init(structureSetRegistry);
  // Against the range the Dimension was constructed with, which for an engine
  // generator is the generator's own and not the spec's.
  verifyHeightRange(*this, mHeight.mMin, mHeight.mMax, "SpecDimension");
}

std::unique_ptr<WorldGenerator> SpecDimension::createGenerator(
    br::worldgen::StructureSetRegistry const &structureSetRegistry) {
  auto &level = mLevel;
  auto &levelData = level.getLevelData();
  auto const seed = mSpec.seed;
  std::unique_ptr<WorldGenerator> gen;

  if (auto const *n = std::get_if<spec::Native>(&mSpec.terrain)) {
    auto biome = generatorBiome(*this, n->generator, levelData.mBiomeOverride);
    if (!biome && (n->generator == GeneratorType::TheEnd ||
                   n->generator == GeneratorType::Nether)) {
      hostLogger().error("[dim] {}",
                         pier::trf("dim.spec_dimension.4", mName.get(),
                                   magic_enum::enum_name(n->generator)));
      gen = voidWith(*this, n->biome);
      setStructureState(*this, *gen, seed, structureSetRegistry, false);
      return gen;
    }
    bool const engineTerrain = n->generator == GeneratorType::TheEnd ||
                               n->generator == GeneratorType::Nether ||
                               n->generator == GeneratorType::Overworld;
    if (engineTerrain && !n->engineTerrain) {
      // The sky is a separate setting and is already applied, so what this
      // costs is the blocks and nothing else. See Native::engineTerrain.
      hostLogger().warn("[dim] {}",
                        pier::trf("dim.spec_dimension.5", mName.get(),
                                  magic_enum::enum_name(n->generator)));
      gen = voidWith(*this, n->biome);
      setStructureState(*this, *gen, seed, structureSetRegistry, false);
      return gen;
    }
    switch (n->generator) {
    case GeneratorType::Overworld:
      gen = std::make_unique<OverworldGeneratorMultinoise>(
          *this, LevelSeed64{seed}, biome);
      hostLogger().debug("[dim] '{}': overworld generator", mName.get());
      setStructureState(*this, *gen, seed, structureSetRegistry,
                        n->structures &&
                            overworldAddStructureFeatures(
                                *gen->mStructureFeatureRegistry, seed, false,
                                levelData.getBaseGameVersion()),
                        n->structures);
      break;
    case GeneratorType::Nether:
      gen = std::make_unique<NetherGenerator>(*this, seed, biome);
      hostLogger().debug("[dim] '{}': nether generator", mName.get());
      setStructureState(
          *this, *gen, seed, structureSetRegistry,
          n->structures &&
              netherAddStructureFeatures(
                  *gen->mStructureFeatureRegistry, seed,
                  levelData.getBaseGameVersion(),
                  static_cast<Experiments &>(levelData.mExperiments.get())),
          n->structures);
      break;
    case GeneratorType::TheEnd: {
      uint s = seed;
      gen = std::make_unique<TheEndGenerator>(*this, seed, biome);
      hostLogger().debug("[dim] {}", pier::trf("dim.terrain.end", mName.get()));
      setStructureState(*this, *gen, seed, structureSetRegistry,
                        n->structures &&
                            createEndCityFeature(
                                gen->mStructureFeatureRegistry.get(), *this, s),
                        n->structures);
      break;
    }
    case GeneratorType::Flat:
      gen = std::make_unique<FlatWorldGenerator>(*this, seed,
                                                 levelData.mFlatWorldOptions);
      gen->mStructureFeatureRegistry->mGeneratorState =
          br::worldgen::ChunkGeneratorStructureState::createFlat(
              seed, gen->getBiomeSource(), {});
      break;
    case GeneratorType::Void:
    default: {
      if (n->generator != GeneratorType::Void)
        hostLogger().error("[dim] {}",
                           pier::trf("dim.spec_dimension.6", mName.get(),
                                     magic_enum::enum_name(n->generator)));
      gen = voidWith(*this, n->biome);
      gen->mStructureFeatureRegistry->mGeneratorState =
          br::worldgen::ChunkGeneratorStructureState::createFlat(
              seed, gen->getBiomeSource(), {});
    }
    }
    return gen;
  }

  gen = std::make_unique<SuppliedGenerator>(
      *this, seed, levelData.mFlatWorldOptions, mHeight.mMin,
      mHeight.mMax - mHeight.mMin, mSpec.defaultBiome, mStructures);
  gen->mStructureFeatureRegistry->mGeneratorState =
      br::worldgen::ChunkGeneratorStructureState::createFlat(
          seed, gen->getBiomeSource(), {});
  return gen;
}

/* The four chunk-upgrade overrides are empty because this dimension is
 * created by the running BDS version and has no older-format chunks.
 * Calling OverworldDimension thunks on this object used the wrong layout and
 * fastfailed on a chunk worker after a player entered the dimension.
 */
void SpecDimension::upgradeLevelChunk(ChunkSource &, LevelChunk &,
                                      LevelChunk &) {}

void SpecDimension::fixWallChunk(ChunkSource &, LevelChunk &) {}

bool SpecDimension::levelChunkNeedsUpgrade(LevelChunk const &) const {
  return false;
}

void SpecDimension::_upgradeOldLimboEntity(CompoundTag &,
                                           ::LimboEntitiesVersion) {}

Vec3 SpecDimension::translatePosAcrossDimension(Vec3 const &fromPos,
                                                DimensionType fromId) const {
  Vec3 topos;
  VanillaDimensions::convertPointBetweenDimensions(
      fromPos, topos, fromId, mId, mLevel.getDimensionConversionData());
  constexpr auto clampVal = 32000000.0f - 128.0f;
  topos.x = std::clamp(topos.x, -clampVal, clampVal);
  topos.z = std::clamp(topos.z, -clampVal, clampVal);
  return topos;
}

short SpecDimension::getCloudHeight() const {
  return static_cast<short>(std::min(192, mSpec.maxY - 64));
}

std::unique_ptr<ChunkSource> SpecDimension::_wrapStorageForVersionCompatibility(
    std::unique_ptr<ChunkSource> cs, ::StorageVersion) {
  return cs;
}

mce::Color
SpecDimension::getBrightnessDependentFogColor(mce::Color const &color,
                                              float brightness) const {
  float temp = (brightness * 0.94f) + 0.06f;
  float temp2 = (brightness * 0.91f) + 0.09f;
  auto result = color;
  result.r = color.r * temp;
  result.g = color.g * temp;
  result.b = color.b * temp2;
  return result;
}
} // namespace pier::dimensions
