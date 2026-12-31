/** Binary NBT of live blocks, block entities, actors and held items, without a
 * round trip through text. */
#include <string>

#include "mc/deps/nbt/CompoundTag.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/item/SaveContextFactory.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/actor/BlockActor.h"
#include "mc/world/level/dimension/Dimension.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"

namespace pier::api_impl {
namespace {
bool api_nbt_snapshot_le(int32_t source, PierActorId id, int32_t dim, int32_t x,
                         int32_t y, int32_t z, void *ctx, PierBytesSink sink) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!sink || !level)
    return false;
  CompoundTag saved;
  auto emit = [&](CompoundTag const &tag) {
    auto bytes = tag.toBinaryNbt(/*isLittleEndian*/ true);
    sink(ctx, reinterpret_cast<uint8_t const *>(bytes.data()), bytes.size());
    return true;
  };
  if (source == 2 || source == 3) {
    auto *actor = bridge::resolveActor(id, level);
    if (!actor)
      return false;
    if (source == 2)
      return actor->save(saved) && emit(saved);
    if (!actor->isPlayer())
      return false;
    auto item = static_cast<Player *>(actor)->getSelectedItem().save(
        *SaveContextFactory::createCloneSaveContext());
    return item && emit(*item);
  }
  auto dimension = bridge::loadedDimension(dim, level);
  if (!dimension)
    return false;
  auto &region = dimension->getBlockSourceFromMainChunkSource();
  BlockPos pos{x, y, z};
  if (!region.getChunkAt(pos))
    return false;
  if (source == 0 || source == 4) {
    auto const &block =
        source == 0 ? region.getBlock(pos) : region.getExtraBlock(pos);
    return emit(block.mSerializationId.get());
  }
  if (source != 1)
    return false;
  auto *entity = region.getBlockEntity(pos);
  return entity &&
         entity->save(saved, *SaveContextFactory::createCloneSaveContext()) &&
         emit(saved);
  PIER_API_GUARD_END
}

void fill(PierApi &api) { api.nbt_snapshot_le = &api_nbt_snapshot_le; }

[[maybe_unused]] spi::SlotPackReg reg{{"nbt-snapshot", &fill}};
} // namespace
} // namespace pier::api_impl
