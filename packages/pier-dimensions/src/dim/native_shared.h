/** native_shared.h: the two helpers the registration and the instance halves of
 * the native dimension code share. */
#pragma once

class Dimension;
class DimensionManager;

namespace pier::dimensions::detail {

/** The level's dimension manager, or nullptr before the level opens. */
DimensionManager *managerOrNull();

/** The key a dimension has in the engine's registry; see NativeDimensions.cpp.
 */
int registryIdOf(Dimension &d);

} // namespace pier::dimensions::detail
