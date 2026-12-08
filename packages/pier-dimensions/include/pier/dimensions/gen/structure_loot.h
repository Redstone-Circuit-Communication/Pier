#pragma once

#include "mc/world/level/BlockPos.h"

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

class BlockSource;
class CompoundTag;
class Level;

namespace pier::dimensions {
struct StructureChest {
  BlockPos offset;
  std::string table;
  uint64_t salt;
  bool bind(BlockSource &region, BlockPos tileOrigin) const;
};

class StructureLootReader {
  Level &level;
  uint64_t dimensionSalt;
  std::unordered_set<std::string> resolved;

public:
  StructureLootReader(Level &level, int64_t seed, std::string_view dimension);
  /** Moves pending loot out of the shared template before Bedrock compiles it.
   */
  std::vector<StructureChest> extract(CompoundTag &model, BlockPos size);
};
} // namespace pier::dimensions
