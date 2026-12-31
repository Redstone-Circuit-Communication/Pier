/** CircuitMemory.h: what redstone remembers and no block state shows: delay
 * lines, burnout counters, pulses and pending ticks. Server thread only. */
#pragma once

#include "RegionHold.h"

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

class BlockSource;
class CompoundTag;

namespace pier::circuits {
/** One component of a box. What flags, a, b and c mean follows from the kind,
 * see `fields` in CircuitMemory.cpp. */
struct Row {
  std::int32_t cell, kind, strength, oldStrength, flags, a, b, c;
};
/** One pending block tick and how long it still waits. */
struct Wait {
  std::int32_t cell, delay, priority, layer;
};
struct Memory {
  /** The dimension's countdown to its next circuit pass, or -1 if unknown. */
  std::int32_t phase = -1;
  std::vector<Row> rows;
  std::vector<Wait> waits; // In the order they run
  /** Burnout counters by cell, for a save that has nothing but those. */
  std::unordered_map<std::int32_t, std::int32_t> torches;
};

/** Cells count as in a Bedrock structure: z runs fastest, then y, then x. */
std::int64_t volume(updates::Box const &box);
std::int32_t cellOf(updates::Box const &box, std::int32_t x, std::int32_t y,
                    std::int32_t z);

[[nodiscard]] Memory read(BlockSource &region, updates::Box const &box);

/** Little-endian NBT, a root compound. */
[[nodiscard]] std::string encode(Memory const &memory);
/** nullopt for bytes `encode` has not written, or cells outside `cells`. */
[[nodiscard]] std::optional<Memory> decode(std::string_view bytes,
                                           std::int64_t cells);

struct Applied {
  std::size_t restored = 0; // Components given back what was saved
  std::size_t derived = 0;  // Components set from their block states
  std::size_t missing = 0;  // Rows whose component is not there or not alike
  /** Derived components that the engine would change at once, by block name:
   * running when they were saved, or powered from outside the box. */
  std::map<std::string, std::size_t> restless;
};
/** Puts the box's components into the saved state, or, with no rows saved, into
 * the resting state their blocks show. The graph has to know them already.
 * `entity` returns the saved block entity of a cell or null. */
using EntityOf = CompoundTag const *(*)(void const *ctx, std::int32_t cell);
Applied apply(BlockSource &region, updates::Box const &box,
              Memory const &memory, void const *ctx, EntityOf entity);

/** Replaces the pending ticks of the box with the saved ones. None are made up:
 * a lectern or a lightning rod that is on with no tick to end it stays on, and
 * builders count on that. */
void applyWaits(BlockSource &region, updates::Box const &box,
                Memory const &memory);
} // namespace pier::circuits
