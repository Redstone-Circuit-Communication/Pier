/** actors/PlayerSaves.cpp: saving a player at a checkpoint, and the saved spawn
 * point.
 */
#include <algorithm>
#include <atomic>
#include <cmath>
#include <functional>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

#include "mc/deps/core/math/Vec2.h"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/deps/ecs/gamerefs_entity/EntityContext.h"
#include "mc/deps/nbt/CompoundTag.h"
#ifndef PIER_BUILD_CLIENT
#include "mc/deps/nbt/ListTag.h"
#include "mc/deps/nbt/StringTag.h"
#include "mc/entity/components/PlayerChangeDimensionRequestComponent.h"
#include "mc/entity/components/PlayerDimensionTransferSaveSuspensionComponent.h"
#include "mc/entity/components/UserEntityIdentifierComponent.h"
#include "mc/world/PlayerUIContainer.h"
#include "mc/world/level/storage/LevelStorage.h"
#endif
#include "mc/deps/shared_types/legacy/LevelEvent.h"
#include "mc/entity/components/AttributesComponent.h"
#include "mc/network/MinecraftPacketIds.h"
#include "mc/network/MinecraftPackets.h"
#include "mc/network/NetworkPeer.h"
#include "mc/network/packet/ChangeEntityScore.h"
#include "mc/network/packet/ChangeFakePlayerScore.h"
#include "mc/network/packet/ChangePlayerScore.h"
#include "mc/network/packet/LevelEventPacket.h"
#include "mc/network/packet/RemoveObjectivePacket.h"
#include "mc/network/packet/RemoveScore.h"
#include "mc/network/packet/SetDisplayObjectivePacket.h"
#include "mc/network/packet/SetScorePacket.h"
#include "mc/network/packet/SetTitlePacket.h"
#include "mc/network/packet/SetTitlePacketPayload.h"
#include "mc/network/packet/TextPacket.h"
#include "mc/network/packet/TextPacketPayload.h"
#include "mc/network/packet/TextPacketType.h"
#include "mc/network/packet/UpdateAbilitiesPacket.h"
#include "mc/platform/UUID.h"
#include "mc/server/NetworkChunkPublisher.h"
#include "mc/server/commands/PlayerPermissionLevel.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorFlags.h"
#include "mc/world/actor/ActorHurtResult.h"
#include "mc/world/actor/player/Abilities.h"
#include "mc/world/actor/player/AbilitiesIndex.h"
#include "mc/world/actor/player/Inventory.h"
#include "mc/world/actor/player/LayeredAbilities.h"
#include "mc/world/actor/player/Player.h"
#ifdef PIER_BUILD_CLIENT
#include "ll/api/service/TargetedBedrock.h"
#include "mc/client/game/ClientInstance.h"
#include "mc/client/player/LocalPlayer.h"
#include "mc/network/packet/InventoryTransactionPacket.h"
#include "mc/world/inventory/transaction/InventoryAction.h"
#include "mc/world/inventory/transaction/InventoryTransactionItemGroup.h"
#endif
#include "mc/world/attribute/Attribute.h"
#include "mc/world/attribute/AttributeInstance.h"
#include "mc/world/attribute/AttributeInstanceConstRef.h"
#include "mc/world/attribute/AttributeInstanceForwarder.h"
#include "mc/world/item/HandSlot.h"
#include "mc/world/item/Item.h"
// Complete types for BaseAttributeMap: its inline destructor destroys a vector
// of handles, and AttributesComponent.h only forward-declares
// AttributeInstanceHandle.
#include "mc/network/ConnectionRequest.h"
#include "mc/world/actor/ai/village/Village.h"
#include "mc/world/actor/ai/village/VillageManager.h"
#include "mc/world/attribute/AttributeInstanceHandle.h" // IWYU pragma: keep
#include "mc/world/attribute/BaseAttributeMap.h"
#include "mc/world/attribute/MutableAttributeWithContext.h"
#include "mc/world/attribute/SharedAttributes.h"
#include "mc/world/gamemode/InteractionResult.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "mc/world/scores/ObjectiveSortOrder.h"
#include "mc/world/scores/ScoreboardId.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/player_save_read.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"
#include "player_shared.h"

namespace pier::api_impl {
namespace {
#ifndef PIER_BUILD_CLIENT
bool canCheckpoint(Player &p) {
  auto const &id = p.getUserEntityIdentifier();
  return id.mAuthenticationType == PlayerAuthenticationType::Full &&
         !p.getXuid().empty() && p.getLevel().hasLevelStorage() &&
         p.getLevel().getLevelStorage().loadedSuccessfully() &&
         !p.getLevel().getLevelStorage().isShuttingDown();
}

bool playerSaveStable(Player &p) {
  auto const &entity = p.getEntityContext();
  return !p.mIsRegionSuspended &&
         !entity.hasComponent<PlayerChangeDimensionRequestComponent>() &&
         !entity.hasComponent<PlayerDimensionTransferSaveSuspensionComponent>();
}
#endif

bool api_player_clear_spawn_point(PierPlayerSel sel) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    // The fields alone. `setRespawnPosition` takes the place for a real one and
    // has the engine load the chunks around it, at the far corner of the world.
    auto &spawn = p->mPlayerRespawnPoint.get();
    spawn.mSpawnBlockPos.get() = BlockPos::MIN();
    spawn.mPlayerPosition.get() = BlockPos::MIN();
    return true;
  }
  PIER_API_GUARD_END
}

bool api_player_set_personal_spawn(PierPlayerSel sel, PierStr spawn_snbt) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    auto tag = CompoundTag::fromSnbt(sv(spawn_snbt));
    if (!tag)
      return false;
    for (auto key : {"dim", "x", "y", "z", "bx", "by", "bz"})
      if (!tag->contains(key, Tag::Type::Int))
        return false;
    auto read = [&](char const *key) { return static_cast<int>(tag->at(key)); };
    BlockPos const pos{read("x"), read("y"), read("z")};
    BlockPos const block{read("bx"), read("by"), read("bz")};
    DimensionType const dim{read("dim")};
    if (pos == BlockPos::MIN())
      return false;
    p->setRespawnPosition(pos, dim);
    p->mPlayerRespawnPoint->mSpawnBlockPos.get() = block;
    return true;
  }
  PIER_API_GUARD_END
}

bool api_player_inventory_quiescent(PierPlayerSel sel) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
#ifndef PIER_BUILD_CLIENT
    if (p->mContainerManager.get())
      return false;
    auto &ui = p->mPlayerUIContainer.get();
    for (int i = 0; i < ui.getContainerSize(); ++i)
      if (!ui.getItem(i).isNull())
        return false;
    return true;
#else
    return false;
#endif
  }
  PIER_API_GUARD_END
}

bool api_player_checkpoint_stable(PierPlayerSel sel) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
#ifndef PIER_BUILD_CLIENT
  return playerSaveStable(*p);
#else
  return false;
#endif
  PIER_API_GUARD_END
}

bool api_player_checkpoint_ready(PierPlayerSel sel) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
#ifndef PIER_BUILD_CLIENT
  return canCheckpoint(*p);
#else
  return false;
#endif
  PIER_API_GUARD_END
}

bool api_player_checkpoint(PierPlayerSel sel, PierStr tag) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
#ifndef PIER_BUILD_CLIENT
    auto const marker = toString(tag);
    auto &level = p->getLevel();
    if (marker.empty() || !p->hasTag(marker) || !canCheckpoint(*p) ||
        !playerSaveStable(*p))
      return false;
    auto &storage = level.getLevelStorage();
    storage.save(*p);
    storage.flushToPermanentStorage();
    // Let the native reader select today's authenticated key after the flush.
    // A missing marker is a failure, not permission to commit a slot change.
    PlayerSaveRead checkpointRead{*p};
    auto saved = storage.loadServerPlayerData(*p, true);
    if (!saved)
      return false;
    auto const *tags = saved->get("Tags");
    if (!tags || tags->getId() != Tag::Type::List)
      return false;
    auto const &list = static_cast<ListTag const &>(*tags);
    for (auto const &entry : list) {
      if (entry && entry->getId() == Tag::Type::String &&
          static_cast<std::string const &>(
              static_cast<StringTag const &>(*entry)) == marker)
        return true;
    }
#endif
    return false;
  }
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.player_clear_spawn_point = &api_player_clear_spawn_point;
  api.player_set_personal_spawn = &api_player_set_personal_spawn;
  api.player_inventory_quiescent = &api_player_inventory_quiescent;
  api.player_checkpoint_stable = &api_player_checkpoint_stable;
  api.player_checkpoint_ready = &api_player_checkpoint_ready;
  api.player_checkpoint = &api_player_checkpoint;
}

[[maybe_unused]] spi::SlotPackReg reg{{"player-saves", &fill}};
} // namespace
} // namespace pier::api_impl
