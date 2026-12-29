/** world/ChunkHolds.cpp: chunks a mod keeps loaded for as long as it needs
 * them.
 *
 * Through the engine's transient ticking areas, which the script API's
 * tickingAreaManager makes as well. /tickingarea makes persistent ones: they
 * are saved with the world, so one whose server stops before it is removed
 * stays for good.
 *
 * The client runtime does not export the scoped area methods. On that target
 * the host supplies the unsupported stubs for both slots.
 */
#ifndef PIER_BUILD_CLIENT
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "mc/platform/UUID.h"
#include "mc/util/Bounds.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "mc/world/level/ticking/TickingAreasManager.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"

namespace pier::api_impl {
namespace {
/** Sets the areas of Pier apart from those of the script contexts, each of
 * which has a key of its own. */
constexpr uint64_t kScope = 0x5069657200000000ull;
/** The longest side of one area the script API takes, in chunks. */
constexpr int32_t kLongestSide = 255;

struct Hold {
  HostedMod *owner;
  mce::UUID area;
};
std::map<uint64_t, Hold> holds;
uint64_t lastId = 0;

/** An area between two chunk columns. The engine's constructor, which works the
 * other members out of the corners, is not exported. */
Bounds chunksBetween(int32_t minX, int32_t minZ, int32_t maxX, int32_t maxZ) {
  Bounds b;
  b.mMin->x = minX;
  b.mMin->y = 0;
  b.mMin->z = minZ;
  b.mMax->x = maxX;
  b.mMax->y = 0;
  b.mMax->z = maxZ;
  b.mDim->x = maxX - minX + 1;
  b.mDim->y = 1;
  b.mDim->z = maxZ - minZ + 1;
  b.mArea = b.mDim->x * b.mDim->z;
  b.mVolume = b.mArea;
  b.mSide = 16;
  return b;
}

uint64_t api_chunk_hold(PierModHandle mod, int32_t dim, int32_t minX,
                        int32_t minZ, int32_t maxX, int32_t maxZ) {
  PIER_API_GUARD_BEGIN
  // To the chunks they are in; the shift rounds down below zero as well.
  minX >>= 4;
  minZ >>= 4;
  maxX >>= 4;
  maxZ >>= 4;
  auto *level = bridge::serverLevelReady();
  if (!mod || !level || minX > maxX || minZ > maxZ ||
      maxX - minX >= kLongestSide || maxZ - minZ >= kLongestSide ||
      !bridge::blockSourceOf(dim, level))
    return 0;
  auto const id = ++lastId;
  auto const area = mce::UUID::random();
  // What it returns says how far the chunks have loaded, which
  // level_chunks_loaded answers as well; letting it go does not end the area.
  (void)level->getTickingAreasMgr().addTransientScopedArea(
      DimensionType{dim}, "pier:" + std::to_string(id), kScope, area,
      chunksBetween(minX, minZ, maxX, maxZ));
  holds.emplace(id, Hold{asMod(mod), area});
  return id;
  PIER_API_GUARD_END
}

void release(std::vector<mce::UUID> const &areas) {
  auto *level = bridge::serverLevelReady();
  if (level && !areas.empty())
    level->getTickingAreasMgr().removeScopedAreas(areas);
}

bool api_chunk_release(PierModHandle mod, uint64_t id) {
  PIER_API_GUARD_BEGIN
  auto const it = holds.find(id);
  if (it == holds.end() || it->second.owner != asMod(mod))
    return false;
  std::vector<mce::UUID> const area{it->second.area};
  holds.erase(it);
  release(area);
  return true;
  PIER_API_GUARD_END
}

void teardown(HostedMod *owner) {
  std::vector<mce::UUID> areas;
  std::erase_if(holds, [&](auto const &entry) {
    if (entry.second.owner != owner)
      return false;
    areas.push_back(entry.second.area);
    return true;
  });
  release(areas);
}

void fill(PierApi &api) {
  api.chunk_hold = &api_chunk_hold;
  api.chunk_release = &api_chunk_release;
}
[[maybe_unused]] spi::SlotPackReg reg{{"chunk-holds", &fill}};
[[maybe_unused]] spi::TeardownReg cleanup{{35, "chunk-holds", &teardown}};
} // namespace
} // namespace pier::api_impl
#endif // !PIER_BUILD_CLIENT
