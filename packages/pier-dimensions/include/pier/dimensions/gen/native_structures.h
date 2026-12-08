#pragma once

#include <memory>
#include <string_view>
#include <vector>

class CompoundTag;
class StructureFeatureRegistry;
class ChunkViewSource;
class Level;
class LevelChunk;
class WorldGenerator;

namespace pier::dimensions {
struct NativeStructure;
using NativeStructures = std::vector<std::shared_ptr<NativeStructure const>>;

/** Compiles mod-owned template data on the server thread. Workers retain only
 * immutable host/engine objects, never a pointer into the mod DLL. */
NativeStructures readNativeStructures(CompoundTag &terrain, int minY, int maxY,
                                      Level &level, std::string_view dimension);
void installNativeStructures(StructureFeatureRegistry &registry, unsigned seed,
                             NativeStructures const &structures);
/** Adds names only to the structure argument of the vanilla locate command. */
bool publishStructureNames(NativeStructures const &structures);
void prepareNativeStructures(WorldGenerator &gen, LevelChunk &chunk);
bool placeNativeStructures(WorldGenerator &gen, ChunkViewSource &view);
} // namespace pier::dimensions
