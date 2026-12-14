/** dimension_hooks.h: the engine hooks that make custom dimensions resolvable,
 * saveable and reachable, installed and removed as one set. */
#pragma once

namespace pier::dimensions {

/** Installs every hook of the set; each is installed at most once. */
void installDimensionHooks();

/** Removes every hook of the set. */
void uninstallDimensionHooks();

} // namespace pier::dimensions
