#pragma once

#include <string>

/** chunk_trace.h: opt-in chunk lifecycle tracing.
 * `PIER_TRACE_CHUNK=1` installs hooks. `PIER_TRACE_CHUNK_DIM` filters by
 * dimension (-1 means all; by default custom dimensions are traced), and
 * `PIER_TRACE_CHUNK_FAIL=1` adds tryChangeState failures.
 * The environment is read here once. No generator currently emits generation
 * stage traces; diagnostic variables use the `PIER_` prefix.
 */
namespace pier::dimensions {
/** The master tracing switch, reading the env once and caching it. */
bool chunkTraceEnabled();

/** Dimension filter: -1 is all, -2 is custom dimensions only, meaning id 3 or
 *  above, and any other value narrows to that id. */
int chunkTraceDimFilter();

/** Whether this dimension should be printed. */
bool chunkTraceWanted(int dimId);

/** The dimension label used in the log, "name(id)", or just the id when the
 * name cannot be resolved. */
std::string chunkTraceDimLabel(int dimId);

void registerChunkTraceHooks();
void unregisterChunkTraceHooks();
} // namespace pier::dimensions
