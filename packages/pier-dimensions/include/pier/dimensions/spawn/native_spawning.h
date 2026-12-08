#pragma once

#include <cstdint>
#include <string_view>

#include "sdk/abi.h"

namespace pier::dimensions {

/** Installs or replaces a data-only native candidate profile for one dimension. */
bool setNativeSpawnProfile(PierModHandle mod, std::int32_t dimension,
                           std::string_view profileSnbt);

/** Removes the candidate-selection hook during capability teardown. */
void unregisterNativeSpawnHooks();

} // namespace pier::dimensions
