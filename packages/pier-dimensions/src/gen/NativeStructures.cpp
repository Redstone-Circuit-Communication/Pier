/** Structures are compiled while the level registries are live. Bedrock owns
 * their starts/cache; chunk workers never parse templates or call the mod. */
#include "pier/dimensions/gen/native_structures.h"
#include "pier/dimensions/gen/structure_loot.h"

#include "ll/api/service/Bedrock.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/server/commands/CommandParameterData.h"
#include "mc/server/commands/standard/LocateCommand.h"
#include "mc/util/Random.h"
#include "mc/world/item/registry/ItemRegistryManager.h"
#include "mc/world/level/BlockPalette.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/chunk/ChunkViewSource.h"
#include "mc/world/level/chunk/LevelChunk.h"
#include "mc/world/level/chunk/PostprocessingManager.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/levelgen/WorldGenerator.h"
#include "mc/world/level/levelgen/structure/StructureFeature.h"
#include "mc/world/level/levelgen/structure/StructureFeatureRegistry.h"
#include "mc/world/level/levelgen/structure/StructurePiece.h"
#include "mc/world/level/levelgen/structure/StructureSettings.h"
#include "mc/world/level/levelgen/structure/StructureStart.h"
#include "mc/world/level/levelgen/structure/StructureTemplate.h"
#include "mc/world/level/levelgen/structure/StructureTemplateData.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <shared_mutex>
#include <stdexcept>

namespace pier::dimensions {
struct NativeStructure {
  struct Tile {
    BlockPos offset;
    std::shared_ptr<StructureTemplate const> model;
    BlockPos size;
    std::vector<StructureChest> chests;
  };
  std::string id;
  int spacing, y, radius = 0;
  std::vector<Tile> tiles;
};
namespace {
using Feature = std::shared_ptr<NativeStructure const>;

int number(CompoundTag const &tag, char const *key) {
  if (!tag.contains(key, Tag::Int))
    throw std::invalid_argument(std::string{key} + " must be an int");
  return static_cast<int>(tag.at(key));
}

template <class T> auto &list(T &tag, char const *key, Tag::Type type) {
  if (!tag.contains(key, Tag::List))
    throw std::invalid_argument(std::string{key} + " must be a list");
  auto &out = tag.at(key).template get<ListTag>();
  if (out.empty() || out.mType != type)
    throw std::invalid_argument(std::string{key} +
                                " is empty or has the wrong element type");
  return out;
}

BlockPos tileSize(CompoundTag const &data) {
  auto const &size = list(data, "size", Tag::Int);
  if (size.size() != 3)
    throw std::invalid_argument("template.size must contain X, Y and Z");
  return {static_cast<int>(size[0]), static_cast<int>(size[1]),
          static_cast<int>(size[2])};
}

void validateBlocks(CompoundTag const &data, BlockPos size) {
  auto const &body = data.at("structure").get<CompoundTag>();
  auto const &palette =
      body.at("palette").get<CompoundTag>().at("default").get<CompoundTag>();
  auto count = list(palette, "block_palette", Tag::Compound).size();
  auto const &layers = list(body, "block_indices", Tag::List);
  auto volume = static_cast<size_t>(size.x) * static_cast<size_t>(size.y) *
                static_cast<size_t>(size.z);
  if (layers.size() != 2)
    throw std::invalid_argument("templates need both Bedrock block layers");
  for (auto const &layer : layers) {
    auto const &indices = layer.get<ListTag>();
    if (indices.mType != Tag::Int || indices.size() != volume)
      throw std::invalid_argument(
          "block index count does not match template.size");
    for (auto const &entry : indices) {
      int i = static_cast<int>(entry);
      if (i < -1 || (i >= 0 && static_cast<size_t>(i) >= count))
        throw std::invalid_argument(
            "block index is outside the template palette");
    }
  }
  if (body.contains("entities") && !body.at("entities").get<ListTag>().empty())
    throw std::invalid_argument(
        "worldgen tiles support blocks and block entities, not actors");
}

bool validId(std::string const &id) {
  auto sep = id.find(':');
  return sep != id.npos && sep != 0 && sep + 1 < id.size() &&
         id.find(':', sep + 1) == id.npos && !id.starts_with("minecraft:") &&
         id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_.-:") ==
             id.npos;
}

class TemplateStart final : public StructureStart {
  Feature definition;
  BlockPos origin;

public:
  TemplateStart(Feature def, ChunkPos const &cp)
      : definition(std::move(def)),
        origin(cp.x * 16, definition->y, cp.z * 16) {
    chunkX = cp.x;
    chunkZ = cp.z;
    maxYSpawnOffset = 0;
    for (auto const &tile : definition->tiles) {
      auto pos = origin + tile.offset;
      BoundingBox bounds{pos, pos + (tile.size - 1)};
      if (&tile == &definition->tiles.front())
        *boundingBox = bounds;
      else
        boundingBox->merge(bounds);
    }
  }
  bool isValid() const override { return true; }
  std::string_view getStructureName() const override { return definition->id; }
  bool postProcess(BlockSource &region, Random &,
                   BoundingBox const &chunk) override {
    // Bedrock's template placer does not clip. A tile was validated to fit one
    // chunk, so only that chunk places it; its neighbours are never requested.
    for (auto const &tile : definition->tiles) {
      auto pos = origin + tile.offset;
      if (!chunk.contains(pos))
        continue;
      StructureSettings settings{};
      settings.setPaletteName(StructureTemplateData::DEFAULT_PALETTE_NAME());
      settings.mIgnoreEntities = true;
      settings.mAllowNonTickingPlayerAndTickingAreaChunks = true;
      settings.mIntegrityValue = 100.f;
      *settings.mStructureSize = tile.size;
      *settings.mStructureOffset = BlockPos{0, 0, 0};
      tile.model->placeInWorld(region, region.getLevel().getBlockPalette(), pos,
                               settings, nullptr, true);
      for (auto const &chest : tile.chests)
        if (!chest.bind(region, pos))
          return false;
    }
    return true;
  }
};

class TemplateFeature final : public StructureFeature {
  Feature definition;

public:
  TemplateFeature(unsigned seed, Feature def)
      : StructureFeature(seed, HashedString{def->id}),
        definition(std::move(def)) {
    mRadius = static_cast<unsigned>(definition->radius);
  }
  bool isFeatureChunk(BiomeSource const &, Random &, ChunkPos const &cp, uint,
                      IPreliminarySurfaceProvider const &,
                      Dimension const &) override {
    auto fits = [r = definition->radius](int c) {
      return c >= INT32_MIN / 16 + r && c <= INT32_MAX / 16 - r;
    };
    return fits(cp.x) && fits(cp.z) && cp.x % definition->spacing == 0 &&
           cp.z % definition->spacing == 0;
  }
  std::unique_ptr<StructureStart>
  createStructureStart(Dimension &, BiomeSource const &, Random &,
                       ChunkPos const &cp,
                       IPreliminarySurfaceProvider const &) override {
    return std::make_unique<TemplateStart>(definition, cp);
  }
  bool getNearestGeneratedFeature(
      Dimension &dim, BiomeSource const &biomes, BlockPos const &origin,
      BlockPos &pos, IPreliminarySurfaceProvider const &heights, bool onlyNew,
      std::optional<HashedString> const &biomeTag) override {
    // spacing - separation == 1: Bedrock's random spread can only select
    // offset zero, exactly the same lattice as isFeatureChunk, on either side
    // of zero.
    if (!findNearestFeaturePositionBySpacing(
            dim, heights, *this, biomeTag, biomes, origin, pos,
            definition->spacing, definition->spacing - 1, 0, false, 100,
            onlyNew))
      return false;
    pos.y = definition->y;
    return true;
  }
};
} // namespace

NativeStructures readNativeStructures(CompoundTag &terrain, int minY, int maxY,
                                      Level &level,
                                      std::string_view dimension) {
  NativeStructures result;
  std::optional<StructureLootReader> loot;
  if (terrain.contains("chest_loot_seed", Tag::Int64))
    loot.emplace(level, terrain.at("chest_loot_seed").get<Int64Tag>().data,
                 dimension);
  for (auto &entry : list(terrain, "structures", Tag::Compound)) {
    auto &tag = entry.get<CompoundTag>();
    auto def = std::make_shared<NativeStructure>();
    def->id = std::string{static_cast<std::string_view>(tag.at("id"))};
    if (!validId(def->id) || std::ranges::any_of(result, [&](auto const &f) {
          return f->id == def->id;
        }))
      throw std::invalid_argument("invalid or duplicate native structure id: " +
                                  def->id);
    def->spacing = number(tag, "spacing");
    def->y = number(tag, "y");
    if (def->spacing < 1 || def->spacing > 1024 || def->y < minY ||
        def->y >= maxY)
      throw std::invalid_argument(def->id + ": invalid spacing or starting Y");
    for (auto &part : list(tag, "tiles", Tag::Compound)) {
      auto &tile = part.get<CompoundTag>();
      BlockPos offset{number(tile, "x"), number(tile, "y"), number(tile, "z")};
      auto &nbt = tile.at("template").get<CompoundTag>();
      auto size = tileSize(nbt);
      // createBlueprints searches a square around every chunk. Cap its radius,
      // not the size of the user's asset pack or the dimension itself.
      auto validAxis = [](int v, int n) {
        return v >= -32 * 16 && v < 33 * 16 && n > 0 && n <= 16 &&
               (v % 16 + 16) % 16 + n <= 16;
      };
      auto bottom = int64_t(def->y) + offset.y;
      if (!validAxis(offset.x, size.x) || !validAxis(offset.z, size.z) ||
          size.y <= 0 || bottom < minY || bottom + size.y > maxY)
        throw std::invalid_argument(
            def->id +
            ": tile crosses its chunk, dimension height or blueprint radius");
      validateBlocks(nbt, size);
      auto chests =
          loot ? loot->extract(nbt, size) : std::vector<StructureChest>{};
      auto model = StructureTemplate::create(def->id, nbt);
      if (!model || model->rawSize() != size)
        throw std::invalid_argument(def->id +
                                    ": Bedrock refused the structure template");
      auto cell = [](int n) { return n >= 0 ? n / 16 : (n - 15) / 16; };
      def->radius = std::max(
          {def->radius, std::abs(cell(offset.x)), std::abs(cell(offset.z))});
      def->tiles.push_back({offset, std::move(model), size, std::move(chests)});
    }
    result.push_back(std::move(def));
  }
  return result;
}

void installNativeStructures(StructureFeatureRegistry &registry, unsigned seed,
                             NativeStructures const &structures) {
  for (auto const &def : structures)
    registry.mStructureFeatures->push_back(
        std::make_unique<TemplateFeature>(seed, def));
}

void prepareNativeStructures(WorldGenerator &gen, LevelChunk &chunk) {
  for (auto const &feature : *gen.mStructureFeatureRegistry->mStructureFeatures)
    feature->createBlueprints(chunk.mDimension, *chunk.mPosition,
                              gen.getBiomeSource(), gen);
}

bool placeNativeStructures(WorldGenerator &gen, ChunkViewSource &view) {
  if (!view.mLevel || !view.mDimension)
    return false;
  auto &box = view.mArea->mChunkDataBox;
  ChunkPos cp;
  {
    std::shared_lock lock{box.mMutex};
    auto const &b = box.mContent.mBounds;
    cp = {std::midpoint(b.mMin->x, b.mMax->x),
          std::midpoint(b.mMin->z, b.mMax->z)};
  }
  if (cp.x < INT32_MIN / 16 || cp.x > INT32_MAX / 16 || cp.z < INT32_MIN / 16 ||
      cp.z > INT32_MAX / 16)
    return false;
  auto &dim = *view.mDimension;
  auto locked = dim.mPostProcessingManager->tryLock(cp, view);
  if (!locked || !view.getExistingChunk(cp))
    return false;
  auto items = view.mLevel->getItemRegistry().mWeakRegistry.lock();
  if (!items)
    return false;
  ItemRegistryManager::ScopedItemRegistry itemScope{items};
  BlockSource region{*view.mLevel, dim, view, false, true, true, false};
  auto range = dim.mHeightRange.get();
  BoundingBox bounds{{cp.x * 16, range.mMin, cp.z * 16},
                     {cp.x * 16 + 15, range.mMax - 1, cp.z * 16 + 15}};
  // These starts do not consume random values. Reuse the engine thread RNG.
  auto &random = Random::getThreadLocal();
  bool placed = true;
  for (auto const &feature : *gen.mStructureFeatureRegistry->mStructureFeatures)
    feature->foreachIntersectingStructureStart(
        bounds, [&](StructureStart &start) {
          if (placed)
            placed = start.postProcess(region, random, bounds);
        });
  return placed;
}

bool publishStructureNames(NativeStructures const &structures) {
  auto reg = ll::service::getCommandRegistry(false);
  if (!reg)
    return false;
  auto signature = reg->mSignatures.find("locate");
  if (signature == reg->mSignatures.end())
    return false;
  // LocateCommand stores the structure identifier in mFeature. Unlike the
  // enum's internal name, its SDK offset identifies the correct parameter
  // even when the command also offers biome and subcommand completions.
  // The MS ABI (also used by LL's Overload<T>) defines offsetof for command
  // subclasses with a vtable; the result comes from this server's SDK.
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#endif
  constexpr auto featureOffset = offsetof(LocateCommand, mFeature);
#ifdef __clang__
#pragma clang diagnostic pop
#endif
  for (auto const &overload : signature->second.overloads) {
    for (auto const &p : overload.params) {
      if (p.mOffset != featureOffset)
        continue;
      auto appendMissing = [&](auto contains) {
        std::vector<std::string> ids;
        for (auto const &def : structures)
          if (!contains(def->id))
            ids.emplace_back(def->id);
        return ids;
      };
      auto indexOf = [&](auto const &lookup, int bit) -> std::optional<size_t> {
        if (p.mEnumNameOrPostfix) {
          auto it = lookup.find(p.mEnumNameOrPostfix);
          if (it != lookup.end())
            return it->second;
        }
        auto const &symbol = p.mEnumOrPostfixSymbol;
        if (symbol.mValue >= 0 && (symbol.mValue & bit))
          return symbol.toIndex();
        return std::nullopt;
      };
      if (p.mParamType == CommandParameterDataType::Enum) {
        auto i = indexOf(reg->mEnumLookup, CommandRegistry::Symbol::EnumBit);
        if (!i || *i >= reg->mEnums.size())
          continue;
        auto const &e = reg->mEnums[*i];
        auto ids = appendMissing([&](std::string const &id) {
          return std::ranges::any_of(e.values, [&](auto const &v) {
            return v.first < reg->mEnumValues.size() &&
                   reg->mEnumValues[v.first] == id;
          });
        });
        if (!ids.empty())
          reg->addEnumValues(e.name, ids);
        return true;
      }
      if (p.mParamType == CommandParameterDataType::SoftEnum) {
        auto i =
            indexOf(reg->mSoftEnumLookup, CommandRegistry::Symbol::SoftEnumBit);
        if (!i || *i >= reg->mSoftEnums.size())
          continue;
        auto const &e = reg->mSoftEnums[*i];
        auto ids = appendMissing([&](std::string const &id) {
          return std::find(e.mValues.begin(), e.mValues.end(), id) !=
                 e.mValues.end();
        });
        if (!ids.empty())
          reg->addSoftEnumValues(e.mName, std::move(ids));
        return true;
      }
    }
  }
  return false; // A basic string can still be typed but has no completion list.
}
} // namespace pier::dimensions
