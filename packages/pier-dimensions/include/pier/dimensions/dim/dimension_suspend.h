/** dim/dimension_suspend.h: suspending a custom dimension; see
 * DimensionSuspend.cpp. */
#pragma once

#include <cstdint>

#include "sdk/abi.h"

namespace pier::dimensions {

/** Suspends or resumes `dim` in the name of `mod`; see
 * md_set_dimension_suspended in abi.h. */
bool setDimensionSuspended(PierModHandle mod, std::int32_t dim, bool suspended);

/** 1 suspended, 0 running, -1 not a custom dimension. */
std::int32_t dimensionSuspended(std::int32_t dim);

} // namespace pier::dimensions
