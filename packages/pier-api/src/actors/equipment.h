/** equipment.h: the equipment slot lookup the player and actor slots share. */
#pragma once

#include <string>

#include "sdk/abi.h"

class Actor;
class ItemStack;

namespace pier::api_impl {

ItemStack const &equippedSlot(Actor &a, int slot);

} // namespace pier::api_impl
