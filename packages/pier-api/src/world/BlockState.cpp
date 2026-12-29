/** world/BlockState.cpp: block state writes and the collision shape.
 */
#include <cmath>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "magic_enum.hpp"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/deps/shared_types/legacy/EquipmentSlot.h"
#include "mc/deps/shared_types/legacy/actor/ArmorSlot.h"
#include "mc/entity/components_json_legacy/NavigationComponent.h"
#include "mc/network/NetworkIdentifier.h"
#include "mc/network/NetworkPeer.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorFlags.h"
#include "mc/world/actor/player/Inventory.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/actor/provider/SynchedActorDataAccess.h"
#include "mc/world/effect/MobEffectIds.h"
#include "mc/world/effect/MobEffectInstance.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/item/enchanting/EnchantmentInstance.h"
#include "mc/world/item/enchanting/ItemEnchants.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/ChunkPos.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/PlayerSleepStatus.h"
#include "mc/world/level/biome/Biome.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockChangeContext.h"
#include "mc/world/level/block/states/BlockState.h"
#include "mc/world/level/chunk/LevelChunkTag.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/pathfinder/Path.h"
#include "mc/world/level/storage/LevelStorage.h"
#include "mc/world/level/storage/db_helpers/Category.h"
#include "mc/world/phys/AABB.h"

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
/*  Blocks: state reads and writes, collision shape  */

bool api_block_set_state(int32_t dim, int32_t x, int32_t y, int32_t z,
                         PierStr state_name, PierStr value) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return false;
  auto const &block = bs->getBlock(BlockPos{x, y, z});
  // The stored integer is an internal permutation index, not the value a
  // caller names in SNBT. Parse the supplied scalar as SNBT and let the
  // BlockState codec validate and translate it (for example, "x" to 1).
  auto const *state =
      block.getBlockType().getBlockState(HashedString{toString(state_name)});
  if (!state)
    return false;
  // LL needs a delimiter after a bare scalar. PierStr is not NUL-terminated.
  auto raw = toString(value);
  raw.push_back(' ');
  size_t consumed = 0;
  auto tag = CompoundTagVariant::parse(raw, consumed);
  if (!tag || consumed != raw.size())
    return false;
  auto v = state->_fromNBT(tag->get());
  if (!v)
    return false;
  // setState returns optional_ref<Block const>, the new permutation, and
  // is empty when the state or value is invalid. The caller must write it
  // back to the world through BlockSource::setBlock.
  auto opt = block.setState(*state, *v);
  if (!opt)
    return false;
  // The new permutation has to be written back here.
  // setBlock(pos, block, updateFlags, syncMsg, changeContext) is a public
  // virtual on BlockSource. Computing the permutation and returning true
  // without writing it does not lose a feature, it reports success while
  // the world is unchanged: the caller sees Ok, the block does not move
  // and nothing is logged.
  // commandsChange is inlined away; the class is a variant now and the
  // alternative that factory produced is the stateless Commands tag.
  BlockChangeContext how{};
  how.mContextSource = ::StatelessBlockChangeContext::Commands;
  return bs->setBlock(BlockPos{x, y, z}, *opt, 3, nullptr, how);
  PIER_API_GUARD_END
}

bool api_block_get_collision_shape(int32_t dim, int32_t x, int32_t y, int32_t z,
                                   void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return false;
  BlockPos pos{x, y, z};
  auto const &block = bs->getBlock(pos);
  // The forward on Block is inlined away; BlockType's override returns the
  // box rather than filling one, so an empty box is what "no collision" is.
  // Block::getCollisionShape used to fill an AABB out parameter and return true
  // when the block has a collision box. A multi-box shape needs
  // BlockSource::fetchCollisionShapes. This gap-fill slot reports the
  // primary shape only, which answers most questions about whether
  // something can pass.
  AABB const aabb =
      block.getBlockType().getCollisionShape(block, *bs, pos, nullptr);
  bool const has = aabb.min.x != aabb.max.x || aabb.min.y != aabb.max.y ||
                   aabb.min.z != aabb.max.z;
  if (!has) {
    sink(ctx, ps(std::string_view{"[]"}));
    return true;
  }
  std::string out =
      "[{min:[" + snbtDouble(aabb.min.x) + "," + snbtDouble(aabb.min.y) + "," +
      snbtDouble(aabb.min.z) + "],max:[" + snbtDouble(aabb.max.x) + "," +
      snbtDouble(aabb.max.y) + "," + snbtDouble(aabb.max.z) + "]}]";
  sink(ctx, ps(out));
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.block_set_state = &api_block_set_state;
  api.block_get_collision_shape = &api_block_get_collision_shape;
}

[[maybe_unused]] spi::SlotPackReg reg{{"block-state", &fill}};
} // namespace
} // namespace pier::api_impl
