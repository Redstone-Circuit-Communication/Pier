/** A dimension uses native terrain or a plugin-owned generator. */
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "mc/deps/nbt/CompoundTag.h"
#include "mc/world/level/GeneratorType.h"
#include "mc/world/level/dimension/DimensionHeightRange.h"

#include "pier/dimensions/dim/dimension_height.h"

namespace pier::dimensions::spec {
/** A vanilla generator. biome is read for Void only, where the engine's void
 *  generator needs a fixed biome source. */
struct Native {
  GeneratorType generator = GeneratorType::Overworld;
  std::string biome = "minecraft:plains";
  /** Whether the engine's own terrain generator is used for overworld, nether
   * and end, rather than a void with the same sky.
   *
   *  On unless the stored spec says `engine_terrain: 0b`. The switch exists
   * because these three are engine code this host cannot repair, and an
   * operator who meets a fault in one still needs a dimension that opens: the
   * sky is a separate setting, so a void keeps the look the generator was
   * chosen for and only the blocks are lost. Void does not use this flag. */
  bool engineTerrain = true;
  bool structures = true;
  bool postProcess = false;
};

/** The plugin supplies all terrain through the generation callback. */
struct Supplied {};

struct Sky {
  GeneratorType client = GeneratorType::Overworld;
  bool skylight = true;
  bool weather = true;
  std::optional<int> time;
  [[nodiscard]] bool timeless() const {
    return client == GeneratorType::Nether || client == GeneratorType::TheEnd;
  }
};

struct DimensionSpec {
  uint seed = 0;
  /** Biome used in the engine's dimension definition and as a safe fallback. */
  std::string defaultBiome = "minecraft:plains";
  int minY = kWorldMinY;
  int maxY = kWorldMaxY;
  Sky sky;
  std::variant<Native, Supplied> terrain;

  [[nodiscard]] bool isNative() const {
    return std::holds_alternative<Native>(terrain);
  }
  [[nodiscard]] bool isSupplied() const {
    return std::holds_alternative<Supplied>(terrain);
  }
  /** Rounds the height onto subchunk boundaries and into the world range;
   * returns one line per change so the caller can log them. */
  std::vector<std::string> clamp();

  /** Reads the stored payload or a caller's SNBT. The first of the pair is
   * empty on refusal, and the second holds every problem found, refusals and
   * warnings alike. A refusal never yields a default spec. */
  static std::pair<std::optional<DimensionSpec>, std::vector<std::string>>
  fromNbt(CompoundTag const &t);
};

/** The height the dimension is built with: the engine generator's own when the
 * terrain is one of them, the spec's otherwise. `nameForLog` names the
 * dimension in the line reporting an override; passing nothing keeps it quiet,
 * for the callers that ask on every construction. */
[[nodiscard]] DimensionHeightRange
dimensionHeightOf(CompoundTag const &stored, char const *nameForLog = nullptr);

[[nodiscard]] GeneratorType clientGeneratorOf(CompoundTag const &stored);
/** Biome name carried by the engine's dimension definition. */
[[nodiscard]] std::string defaultBiomeOf(CompoundTag const &stored);
} // namespace pier::dimensions::spec
