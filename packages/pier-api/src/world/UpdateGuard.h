/** UpdateGuard.h: shared by the files that hold blocks still and those that
 * place them. */
#pragma once

#include "RegionHold.h"

class Actor;
class BlockPos;
class BlockSource;

namespace pier::updates {
/** Every box held right now, of every mod. */
inline Holds holds;

[[nodiscard]] WorldKey worldOf(BlockSource &region);

/** Installs the hooks on the first call. False when one could not be, and then
 * no hold may be promised to anyone. */
[[nodiscard]] bool installHooks();

/** While one is alive its thread writes for the host itself, and no hold
 * refuses what it does. */
class OwnEdit {
  static inline thread_local int depth = 0;

public:
  OwnEdit() { ++depth; }
  ~OwnEdit() { --depth; }
  OwnEdit(OwnEdit const &) = delete;
  OwnEdit &operator=(OwnEdit const &) = delete;
  static bool active() { return depth > 0; }
};

/** Whether a hold of this kind lets the calling thread change something now:
 * the host always, a player's own action inside a freeze. */
[[nodiscard]] bool mayEdit(HoldKind kind);

/** The hold an actor stands in. Players, and what they ride, are in none. */
[[nodiscard]] std::optional<HoldKind> holdOf(Actor &actor);

/** Sends what a cell holds to the players near it, the block before its data:
 * a client drops data for a block entity it has not made yet. */
void sendCell(BlockSource &region, BlockPos const &pos);

/** The hooks of RegionHold.cpp; `installHooks` calls it. */
[[nodiscard]] bool installHoldHooks();
} // namespace pier::updates
