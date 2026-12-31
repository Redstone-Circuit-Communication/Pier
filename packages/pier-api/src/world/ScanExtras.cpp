/** world/ScanExtras.cpp: the blocks that share a cell with another, such as the
 * water of a waterlogged one, scanned by palette. */

#include <algorithm>
#include <string>
#include <unordered_map>

#include "mc/deps/nbt/CompoundTag.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/block/Block.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
bool api_scan_extras_indexed(int32_t dimension, int32_t x1, int32_t y1,
                             int32_t z1, int32_t x2, int32_t y2, int32_t z2,
                             void *ctx, PierPaletteSink paletteSink,
                             PierCellSink cellSink) {
  PIER_API_GUARD_BEGIN
  if (!paletteSink || !cellSink)
    return false;
  auto *bs = bridge::blockSourceOf(dimension);
  if (!bs)
    return false;
  int const minX = std::min(x1, x2), maxX = std::max(x1, x2);
  int const minY = std::min(y1, y2), maxY = std::max(y1, y2);
  int const minZ = std::min(z1, z2), maxZ = std::max(z1, z2);
  // Divide rather than multiply: three full ranges overflow 64 bits.
  constexpr int64_t kMaxVolume = int64_t{1} << 24;
  int64_t const dx = int64_t{maxX} - minX + 1;
  int64_t const dy = int64_t{maxY} - minY + 1;
  int64_t const dz = int64_t{maxZ} - minZ + 1;
  if (dx > kMaxVolume / dy / dz) {
    hostLogger().error("[api] {}", pier::trf("api.scan_extras.1", kMaxVolume));
    return false;
  }
  std::unordered_map<Block const *, uint32_t> indexOf;
  // 64-bit counters, so a bound at INT32_MAX cannot loop forever.
  for (int64_t x = minX; x <= maxX; ++x) {
    for (int64_t z = minZ; z <= maxZ; ++z) {
      for (int64_t y = minY; y <= maxY; ++y) {
        BlockPos const pos{static_cast<int>(x), static_cast<int>(y),
                           static_cast<int>(z)};
        Block const &block = bs->getExtraBlock(pos);
        if (block.getTypeName() == "minecraft:air")
          continue;
        auto it = indexOf.find(&block);
        if (it == indexOf.end()) {
          auto const index = static_cast<uint32_t>(indexOf.size());
          it = indexOf.emplace(&block, index).first;
          std::string const snbt = wireSnbt(block.mSerializationId.get());
          paletteSink(ctx, index, ps(block.getTypeName()), ps(snbt));
        }
        cellSink(ctx, pos.x, pos.y, pos.z, it->second);
      }
    }
  }
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) { api.scan_extras_indexed = &api_scan_extras_indexed; }

[[maybe_unused]] spi::SlotPackReg reg{{"scan-extras", &fill}};
} // namespace
} // namespace pier::api_impl
