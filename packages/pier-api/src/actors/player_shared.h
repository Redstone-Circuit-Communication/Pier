/** player_shared.h: the helpers Players.cpp shares with PlayerVerbs.cpp. */
#pragma once

#include "sdk/abi.h"

class Player;

namespace pier::api_impl {

bool clientInitialized(Player &p);

} // namespace pier::api_impl
