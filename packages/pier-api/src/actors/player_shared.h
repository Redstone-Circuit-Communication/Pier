/** player_shared.h: what the player sources of this package take from each
 * other. */
#pragma once

#include <cstdint>

#include "sdk/abi.h"

class Player;

namespace pier::api_impl {

bool clientInitialized(Player &p);

/** The input categories locked for this player, bit n for PIER_INPUT_* n. */
uint32_t inputLocks(Player &player);

} // namespace pier::api_impl
