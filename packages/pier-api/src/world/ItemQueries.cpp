/** world/ItemQueries.cpp: reading an item: enchantments, matching, user data.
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
/*  Items: enchantments, matching, NBT  */

bool api_item_get_enchants(PierStr item_snbt, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto opt = bridge::itemFromSnbt(sv(item_snbt));
  if (!opt)
    return false;
  // constructItemEnchantsFromUserData() builds an ItemEnchants from the
  // NBT stored on the item, and getAllEnchants() flattens the three
  // activation-type vectors into one.
  auto enchants = opt->constructItemEnchantsFromUserData();
  auto list = enchants.getAllEnchants();
  std::string out = "[";
  bool first = true;
  for (auto const &e : list) {
    if (!first)
      out += ",";
    first = false;
    // mEnchantType is Enchant::Type, a uchar enum, and mLevel is int.
    out +=
        "{id:" + snbtNum(static_cast<int>(static_cast<uchar>(e.mEnchantType)));
    out += ",level:" + snbtNum(e.mLevel) + "}";
  }
  out += "]";
  sink(ctx, ps(out));
  return true;
  PIER_API_GUARD_END
}

bool api_item_matches(PierStr a, PierStr b) {
  PIER_API_GUARD_BEGIN
  auto oa = bridge::itemFromSnbt(sv(a));
  auto ob = bridge::itemFromSnbt(sv(b));
  if (!oa || !ob)
    return false;
  return oa->matchesItem(*ob);
  PIER_API_GUARD_END
}

bool api_item_get_user_data(PierStr item_snbt, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto opt = bridge::itemFromSnbt(sv(item_snbt));
  if (!opt)
    return false;
  // getUserData is inlined away; mUserData is the pointer it returned.
  auto *ud = opt->mUserData.get();
  if (!ud) {
    sink(ctx, ps(std::string_view{"{}"}));
    return true;
  }
  sink(ctx, ps(wireSnbt(*ud)));
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.item_get_enchants = &api_item_get_enchants;
  api.item_matches = &api_item_matches;
  api.item_get_user_data = &api_item_get_user_data;
}

[[maybe_unused]] spi::SlotPackReg reg{{"item-queries", &fill}};
} // namespace
} // namespace pier::api_impl
