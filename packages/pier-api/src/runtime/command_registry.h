/** command_registry.h: whether the command registry of a target can take a
 * registration yet. */
#pragma once

#include <string_view>

#include "sdk/abi.h"

namespace pier::api_impl {

bool commandRegistryReady(bool client, char const *what, std::string_view name);

} // namespace pier::api_impl
