/** actors/PlayerItems.cpp: what a player holds and wears, item cooldowns, and
 * the network status.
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

#include "equipment.h"
#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
/*  Player: equipment, cooldowns, network  */

bool api_player_get_carried_item(PierPlayerSel sel, void *ctx,
                                 PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p)
    return false;
  sink(ctx, ps(bridge::itemToSnbt(p->getCarriedItem())));
  return true;
  PIER_API_GUARD_END
}

bool api_player_get_item(PierPlayerSel sel, int32_t slot, void *ctx,
                         PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p || slot < 0)
    return false;
  auto &inv = p->getInventory();
  if (slot >= inv.getContainerSize())
    return false;
  sink(ctx, ps(bridge::itemToSnbt(inv.getItem(slot))));
  return true;
  PIER_API_GUARD_END
}

bool api_player_set_item(PierPlayerSel sel, int32_t slot, PierStr item_snbt) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p || slot < 0)
    return false;
  auto opt = bridge::itemFromSnbt(sv(item_snbt));
  if (!opt)
    return false;
  auto &inv = p->getInventory();
  if (slot >= inv.getContainerSize())
    return false;
  inv.setItem(slot, *opt);
  return true;
  PIER_API_GUARD_END
}

bool api_player_get_equipment(PierPlayerSel sel, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p)
    return false;
  // slot is 0 main hand, 1 offhand, 2 head, 3 chest, 4 legs, 5 feet, all
  // read through equippedSlot above, which returns an ItemStack const&: an
  // empty item for an empty slot, which itemToSnbt renders as "{}".
  std::string out = "[";
  for (int i = 0; i <= 5; ++i) {
    if (i)
      out += ",";
    out += "{\"slot\":" + snbtNum(i) +
           ",\"item\":" + bridge::itemToSnbt(equippedSlot(*p, i)) + "}";
  }
  out += "]";
  sink(ctx, ps(out));
  return true;
  PIER_API_GUARD_END
}

int32_t api_player_get_cooldown(PierPlayerSel sel, PierStr item_name) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p)
    return -1;
  // getItemCooldownLeft takes a HashedString category and returns the
  // remaining ticks, where 0 means not on cooldown.
  return p->getItemCooldownLeft(HashedString{toString(item_name)});
  // -1 is the agreed failure value of this family. 0 would be read
  // as a real answer.
  PIER_API_GUARD_END_VAL(-1)
}

bool api_player_start_cooldown(PierPlayerSel sel, PierStr item_name,
                               int32_t ticks) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p)
    return false;
  // startItemCooldown(HashedString const&, int tickDuration, bool updateClient)
  p->startItemCooldown(HashedString{toString(item_name)}, ticks, true);
  return true;
  PIER_API_GUARD_END
}

bool api_player_get_network_status(PierPlayerSel sel, void *ctx,
                                   PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p)
    return false;
  // getNetworkStatus() returns optional<NetworkPeer::NetworkStatus>, and
  // an empty value means the peer is gone and disconnecting.
  // mCurrentPing and mAveragePing wrap chrono::milliseconds, so ->count()
  // is used.
  auto opt = p->getNetworkStatus();
  if (!opt)
    return false;
  auto const &ns = *opt;
  std::string snbt = "{ping:" + snbtNum(ns.mCurrentPing->count());
  snbt += ",avg_ping:" + snbtNum(ns.mAveragePing->count());
  snbt += ",packet_loss:" + snbtNum(ns.mCurrentPacketLoss);
  snbt += ",avg_packet_loss:" + snbtNum(ns.mAveragePacketLoss);
  snbt += ",max_bps:" + snbtNum(ns.mApproximateMaxBps) + "}";
  sink(ctx, ps(snbt));
  return true;
  PIER_API_GUARD_END
}

/**
 * The connection id of a player.
 *
 * It must be the same number `connId = id.getHash()` produces in PacketHooks.
 * That one is what a packet interception callback sees and this one is what a
 * lookup by name returns. If they disagree, rewriting the packets of one
 * player quietly rewrites nothing.
 */
uint64_t api_player_conn_id(PierPlayerSel who) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(who, bridge::serverLevelReady());
  if (!p)
    return 0;
  return static_cast<uint64_t>(p->getNetworkIdentifier().getHash());
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.player_conn_id = &api_player_conn_id;
  api.player_get_carried_item = &api_player_get_carried_item;
  api.player_get_item = &api_player_get_item;
  api.player_set_item = &api_player_set_item;
  api.player_get_equipment = &api_player_get_equipment;
  api.player_get_cooldown = &api_player_get_cooldown;
  api.player_start_cooldown = &api_player_start_cooldown;
  api.player_get_network_status = &api_player_get_network_status;
}

[[maybe_unused]] spi::SlotPackReg reg{{"player-items", &fill}};
} // namespace
} // namespace pier::api_impl
