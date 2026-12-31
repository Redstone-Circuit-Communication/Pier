/** Place.h: puts a box of blocks down as it was saved and looks after it for a
 * while. Server thread only. */
#pragma once

#include "CircuitMemory.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "mc/deps/nbt/CompoundTag.h"
#include "mc/world/level/BlockPos.h"

class Block;
class BlockSource;
class Level;

namespace pier::place {
/** Counts by block name. */
using Names = std::map<std::string, std::size_t>;

struct Request {
  void const *owner = nullptr; // Identity only
  updates::Box box{};
  /** Two per cell, the block and the one sharing its cell. Null means that the
   * layer stays as it is. */
  std::vector<Block const *> want;
  /** Block entities by cell, with the coordinates they get here. */
  std::unordered_map<std::int32_t, CompoundTag> data;
  circuits::Memory memory;
  std::uint32_t holdTicks = 0;
  bool notify = false;
};

struct Report {
  std::size_t written = 0;   // Cells that held something else
  std::size_t corrected = 0; // Cells the placing code had altered
  Names altered;             // The same by the block that belongs there
  std::size_t wrong = 0;     // Blocks that still differ
  std::size_t empty = 0;     // Saved block entities whose cell has none
  circuits::Applied redstone;
  std::uint64_t hold = 0; // 0 when the box was let go at once
};

/** The box has to be loaded. nullopt when the hooks are not there, or from
 * inside a redstone pass or the end of another placement. */
[[nodiscard]] std::optional<Report> put(BlockSource &region, Level &level,
                                        Request request);
/** Whether `put` would refuse for a reason that passes by itself. */
[[nodiscard]] bool busy(BlockSource &region);
/** Drops the placements of an owner without a last look. */
void forget(void const *owner);

[[nodiscard]] BlockPos posOf(updates::Box const &box, std::size_t cell);
[[nodiscard]] bool loaded(BlockSource &region, updates::Box const &box);
/** False for a cell without a block entity. */
bool fillEntity(BlockSource &region, BlockPos const &pos,
                CompoundTag const &tag);
} // namespace pier::place
