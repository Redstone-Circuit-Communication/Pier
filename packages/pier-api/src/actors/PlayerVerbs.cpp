/** actors/PlayerVerbs.cpp: one slot per player verb, each with typed parameters
 *  (contract section 2).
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
#include "mc/world/actor/player/AbilitiesLayer.h"
#include "mc/world/actor/player/Ability.h"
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

//  Actions

/**
 * Sets one ability bit, dispatching bool and float correctly.
 * AbilitiesIndex runs 0..19 and the float slots are 13 FlySpeed, 14 WalkSpeed
 * and 19 VerticalFlySpeed, so dispatch cannot be by index threshold. The float
 * path must use LayeredAbilities::setAbility(idx, float), because
 * Player::setAbility has only a bool overload a float silently converts to. An
 * UpdateAbilitiesPacket follows the write.
 * Writing any ability bit silently drops PlayerPermissionLevel to Custom and
 * ships it in the SerializedAbilitiesData of UpdateAbilitiesPacket, so the
 * client behaves as a visitor, with no block outline, no attacking and no local
 * placement prediction, while the server behaves normally and addSaveData
 * writes the level into the save. It is snapshotted, written and restored if
 * overridden; a caller that wants Custom asks through
 * player_set_permission_level. */
bool setPlayerPermissionLevel(Player &p, PlayerPermissionLevel level) {
  p.getAbilities().setPlayerPermissions(level);
  UpdateAbilitiesPacket pkt{p.getOrCreateUniqueID(), p.getAbilities()};
  p.sendNetworkPacket(pkt);
  return true;
}

/**
 * Whether a player's abilities may be written now.
 *
 * A write while the client loads used to carry the engine's server-only
 * LoadingScreen layer to the client, which kept it and could not mine or
 * attack. On a dedicated server AbilityLayers.cpp leaves that layer out of
 * every serialized copy, so every write goes through. The client build has no
 * such detour for the server it hosts, and refuses a write until the client has
 * finished joining. A simulated player is never held back.
 */
bool abilitiesWritable(Player &p, char const *what) {
#ifdef PIER_BUILD_CLIENT
  if (clientInitialized(p)) {
    return true;
  }
  hostLogger().warn("[api] {}",
                    pier::trf("api.players.1", what, p.getRealName()));
  return false;
#else
  (void)p;
  (void)what;
  return true;
#endif
}

/**
 * Whether the server-only LoadingScreen layer sets this ability now. While it
 * does, Player::canUseAbility answers from that layer, and a value written to
 * the base layer applies once the engine removes it a tick or two after the
 * client leaves the loading screen.
 */
bool heldByLoadingScreen(Player &p, AbilitiesIndex index) {
  auto const &ability =
      p.getAbilities().getAbility(AbilitiesLayer::LoadingScreen, index);
  return ability.mType != Ability::Type::Unset;
}

bool setPlayerAbility(Player &p, int idx, double value) {
  if (idx < 0 || idx >= static_cast<int>(AbilitiesIndex::AbilityCount)) {
    return false;
  }
  auto index = static_cast<AbilitiesIndex>(idx);
  auto const before = p.getPlayerPermissionLevel();

  switch (index) {
  case AbilitiesIndex::FlySpeed:
  case AbilitiesIndex::WalkSpeed:
  case AbilitiesIndex::VerticalFlySpeed: {
    if (!p.getAbilities().setAbility(index, static_cast<float>(value))) {
      return false;
    }
    // Pushes the whole layered set to the client. Speeds apply on the
    // client and do not change without the push.
    UpdateAbilitiesPacket pkt{p.getOrCreateUniqueID(), p.getAbilities()};
    p.sendNetworkPacket(pkt);
    break;
  }
  default: {
    bool const want = value != 0.0;
    p.setAbility(index, want);

    if (p.canUseAbility(index) != want && !heldByLoadingScreen(p, index)) {
      UpdateAbilitiesPacket resync{p.getOrCreateUniqueID(), p.getAbilities()};
      p.sendNetworkPacket(resync);

      hostLogger().error("[api] {}", pier::trf("api.players.2", idx, want));

      if (idx <= static_cast<int>(AbilitiesIndex::AttackMobs)) {
        return false;
      }
    }
    break;
  }
  }

  if (p.getPlayerPermissionLevel() != before) {
    hostLogger().warn(
        "[api] {}", pier::trf("api.players.3", idx, static_cast<int>(before),
                              static_cast<int>(p.getPlayerPermissionLevel())));
    setPlayerPermissionLevel(p, before);
  }
  return true;
}

bool swapInventorySlots(Player &player, double a, double b, bool request) {
  auto &inv = player.getInventory();
  int size = inv.getContainerSize();
  auto valid = [size](double i) {
    return i >= 0 && i < size && i == std::trunc(i);
  };
  if (!valid(a) || !valid(b))
    return false;
  int from = static_cast<int>(a), to = static_cast<int>(b);
  if (!request) {
    if (player.getLevel().isClientSide())
      return false;
    if (from != to)
      inv.swapSlots(from, to);
    return true;
  }
#ifdef PIER_BUILD_CLIENT
  auto ci = ll::service::getClientInstance();
  auto *local = ci ? ci->getLocalPlayer() : nullptr;
  if (!local || local->getUuid() != player.getUuid())
    return false;
  auto const &left = inv.getItem(from), &right = inv.getItem(to);
  if (from == to || left == right)
    return true;
  InventorySource source{InventorySourceType::ContainerInventory,
                         ContainerID::Inventory,
                         InventorySource::InventorySourceFlags::NoFlag};
  InventoryTransaction tx;
  tx.addAction(
      InventoryAction{source, static_cast<uint32_t>(from), left, right});
  tx.addAction(InventoryAction{source, static_cast<uint32_t>(to), right, left});
  auto normal = ComplexInventoryTransaction::fromType(
      ComplexInventoryTransaction::Type::NormalTransaction, tx);
  if (!normal)
    return false;
  InventoryTransactionPacket{
      InventoryTransactionPacketPayload{std::move(normal), true}}
      .sendToServer();
  return true;
#else
  return false;
#endif
}

bool api_player_set_ability(PierPlayerSel sel, int32_t ability, double value) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    if (!abilitiesWritable(*p, "setting an ability"))
      return false;
    int idx = static_cast<int>(ability);
    return setPlayerAbility(*p, idx, value);
  }
  PIER_API_GUARD_END
}

bool api_player_can_use_ability(PierPlayerSel sel, int32_t ability, void *ctx,
                                PierStrSink out) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    int idx = static_cast<int>(ability);
    if (idx < 0 || idx >= static_cast<int>(AbilitiesIndex::AbilityCount))
      return false;
    bool can = p->canUseAbility(static_cast<AbilitiesIndex>(idx));
    out(ctx, ps(std::string_view{can ? "1" : "0"}));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_player_set_selected_slot(PierPlayerSel sel, int32_t slot) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    if (slot < 0 || slot > 8)
      return false;
    p->setSelectedSlot(slot);
    return true;
  }
  PIER_API_GUARD_END
}

bool api_player_swap_inventory_slots(PierPlayerSel sel, int32_t from,
                                     int32_t to) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  return swapInventorySlots(*p, from, to, false);
  PIER_API_GUARD_END
}

bool api_player_request_inventory_swap(PierPlayerSel sel, int32_t from,
                                       int32_t to) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  return swapInventorySlots(*p, from, to, true);
  PIER_API_GUARD_END
}

bool api_player_give_item(PierPlayerSel sel, PierStr item_snbt) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    auto opt = bridge::itemFromSnbt(sv(item_snbt));
    if (!opt)
      return false;
    ItemStack item = std::move(*opt);
    if (item.isNull())
      return false;
    return p->addAndRefresh(item);
  }
  PIER_API_GUARD_END
}

bool api_player_set_spawn_point(PierPlayerSel sel, int32_t dim, int32_t x,
                                int32_t y, int32_t z) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  // Not clamped to 0..2: clamping would move a respawn point in a custom
  // dimension silently into the end. Native, so no player name is concatenated
  // into a command string.
  p->setRespawnPosition(BlockPos{x, y, z}, static_cast<::DimensionType>(dim));
  return true;
  PIER_API_GUARD_END
}

bool api_player_clear_title(PierPlayerSel sel) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    // A native packet. The command path would concatenate the player
    // name into a quoted string, which a quote in the name tears apart,
    // and /title also runs command parsing and a permission check, all
    // of which is wasted on sending one packet to one player.
    // The one-argument constructor is inlined away; the three-argument
    // one survives and an empty text is what Clear carried anyway.
    SetTitlePacketPayload payload{SetTitlePacketPayload::TitleType::Clear,
                                  std::string{}, std::nullopt};
    SetTitlePacket{std::move(payload)}.sendTo(*p);
    return true;
  }
  PIER_API_GUARD_END
}

bool api_player_set_title(PierPlayerSel sel, PierStr text, int32_t slot) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    auto kind = static_cast<int>(slot);
    auto type = kind == 1   ? SetTitlePacketPayload::TitleType::Subtitle
                : kind == 2 ? SetTitlePacketPayload::TitleType::Actionbar
                            : SetTitlePacketPayload::TitleType::Title;
    // filteredTitleText is nullopt. That is the fallback text for chat
    // filtering, and the text on this path comes from a mod rather than
    // player input, so there is nothing to filter.
    SetTitlePacketPayload payload{type, toString(text), std::nullopt};
    SetTitlePacket{std::move(payload)}.sendTo(*p);
    return true;
  }
  PIER_API_GUARD_END
}

bool api_player_add_experience(PierPlayerSel sel, int32_t xp) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  p->addExperience(static_cast<int>(xp));
  return true;
  PIER_API_GUARD_END
}

bool api_player_add_levels(PierPlayerSel sel, int32_t levels) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  p->addLevels(static_cast<int>(levels));
  return true;
  PIER_API_GUARD_END
}

bool api_player_start_riding(PierPlayerSel sel, PierActorId vehicle) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    auto *vehicleActor = bridge::resolveActor(vehicle);
    if (!vehicleActor)
      return false;
    // startRiding(Actor&, bool forceRiding), where force=true makes the
    // request succeed even when the vehicle is full.
    return p->startRiding(*vehicleActor, true);
  }
  PIER_API_GUARD_END
}

bool api_player_stop_riding(PierPlayerSel sel) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  // stopRiding(bool exitFromPassenger, bool actorIsBeingDestroyed,
  //            bool switchingVehicles, bool isBeingTeleported)
  p->stopRiding(true, false, false, false);
  return true;
  PIER_API_GUARD_END
}

bool api_player_attack(PierPlayerSel sel, PierActorId target) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    auto *targetActor = bridge::resolveActor(target);
    if (!targetActor)
      return false;
    // attack(Actor&, ActorDamageCause const&). The caller named no
    // source, so Override, the generic cause, is used.
    p->attack(*targetActor, ::SharedTypes::Legacy::ActorDamageCause::Override);
    return true;
  }
  PIER_API_GUARD_END
}

bool api_player_drop(PierPlayerSel sel, PierStr item_snbt, bool randomly) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    auto opt = bridge::itemFromSnbt(sv(item_snbt));
    if (!opt)
      return false;
    return p->drop(std::move(*opt), randomly);
  }
  PIER_API_GUARD_END
}

bool api_player_interact(PierPlayerSel sel, PierActorId target) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    auto *targetActor = bridge::resolveActor(target);
    if (!targetActor)
      return false;
    // interact(Actor&, Vec3 const& location, HandSlot) returns an
    // InteractionResult, whose mSuccess bit is returned as the bool.
    auto result = p->interact(*targetActor, targetActor->getPosition(),
                              ::HandSlot::Mainhand);
    return result.mSuccess;
  }
  PIER_API_GUARD_END
}

bool api_player_start_using_item(PierPlayerSel sel, PierStr item_snbt,
                                 int32_t duration) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    auto opt = bridge::itemFromSnbt(sv(item_snbt));
    if (!opt)
      return false;
    p->startUsingItem(std::move(*opt), static_cast<int>(duration),
                      ::HandSlot::Mainhand);
    return true;
  }
  PIER_API_GUARD_END
}

bool api_player_stop_using_item(PierPlayerSel sel) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  p->stopUsingItem();
  return true;
  PIER_API_GUARD_END
}

bool api_player_set_chunk_radius(PierPlayerSel sel, int32_t radius) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  p->setChunkRadius(static_cast<int>(radius));
  return true;
  PIER_API_GUARD_END
}

bool api_player_set_enchantment_seed(PierPlayerSel sel, int32_t seed) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  // setEnchantmentSeed is inlined away; mEnchantmentSeed is the field
  // it wrote.
  p->mEnchantmentSeed = static_cast<int>(seed);
  return true;
  PIER_API_GUARD_END
}

bool api_player_register_tracked_boss(PierPlayerSel sel, PierActorId boss) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    auto *bossActor = bridge::resolveActor(boss);
    if (!bossActor)
      return false;
    // registerTrackedBoss is compiled only on the client platform in
    // 26.32 and this TU is built for the server, so the boss bar cannot be
    // registered from here.
    (void)bossActor;
    return false;
  }
  PIER_API_GUARD_END
}

bool api_player_unregister_tracked_boss(PierPlayerSel sel, PierActorId boss) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    auto *bossActor = bridge::resolveActor(boss);
    if (!bossActor)
      return false;
    // Client-platform only, the same as the register above.
    (void)bossActor;
    return false;
  }
  PIER_API_GUARD_END
}

bool api_player_play_emote(PierPlayerSel sel, PierStr piece_id) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  // playEmote(string const& pieceId, bool playChatMessage)
  p->playEmote(toString(piece_id), false);
  return true;
  PIER_API_GUARD_END
}

bool api_player_resend_all_chunks(PierPlayerSel sel) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  if (!p->mChunkPublisherView.get())
    return false;
  p->mChunkPublisherView->clearRegion();
  return true;
  PIER_API_GUARD_END
}

bool api_player_open_inventory(PierPlayerSel sel) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  p->openInventory();
  return true;
  /*  Appended: sidebar  */
  PIER_API_GUARD_END
}

bool api_player_stop_sleeping(PierPlayerSel sel, bool forceful) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  if (!p->isSleeping())
    return false;
  p->stopSleepInBed(forceful, true);
  return true;
  PIER_API_GUARD_END
}

bool api_player_cause_exhaustion(PierPlayerSel sel, double amount) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  if (!(amount > 0.0))
    return false;
  p->causeFoodExhaustion(static_cast<float>(amount));
  return true;
  PIER_API_GUARD_END
}

bool api_player_sync_abilities(PierPlayerSel sel) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  UpdateAbilitiesPacket(p->getOrCreateUniqueID(), p->getAbilities()).sendTo(*p);
  return true;
  PIER_API_GUARD_END
}

bool api_player_eat(PierPlayerSel sel, PierStr item_snbt) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    auto const food = bridge::itemFromSnbt(sv(item_snbt));
    if (!food || food->isNull())
      return false;
    p->eat(*food);
    return true;
  }
  PIER_API_GUARD_END
}

bool api_player_set_permission_level(PierPlayerSel sel, int32_t level) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  {
    // The level travels in the same UpdateAbilitiesPacket as the ability
    // layers, and desynchronizes the same way when written too early.
    if (!abilitiesWritable(*p, "setting the permission level"))
      return false;
    int lvl = static_cast<int>(level);
    if (lvl < static_cast<int>(PlayerPermissionLevel::Visitor) ||
        lvl > static_cast<int>(PlayerPermissionLevel::Custom)) {
      return false;
    }
    return setPlayerPermissionLevel(*p,
                                    static_cast<PlayerPermissionLevel>(lvl));
  }
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.player_set_ability = &api_player_set_ability;
  api.player_can_use_ability = &api_player_can_use_ability;
  api.player_set_selected_slot = &api_player_set_selected_slot;
  api.player_swap_inventory_slots = &api_player_swap_inventory_slots;
  api.player_request_inventory_swap = &api_player_request_inventory_swap;
  api.player_give_item = &api_player_give_item;
  api.player_set_spawn_point = &api_player_set_spawn_point;
  api.player_clear_title = &api_player_clear_title;
  api.player_set_title = &api_player_set_title;
  api.player_add_experience = &api_player_add_experience;
  api.player_add_levels = &api_player_add_levels;
  api.player_start_riding = &api_player_start_riding;
  api.player_stop_riding = &api_player_stop_riding;
  api.player_attack = &api_player_attack;
  api.player_drop = &api_player_drop;
  api.player_interact = &api_player_interact;
  api.player_start_using_item = &api_player_start_using_item;
  api.player_stop_using_item = &api_player_stop_using_item;
  api.player_set_chunk_radius = &api_player_set_chunk_radius;
  api.player_set_enchantment_seed = &api_player_set_enchantment_seed;
  api.player_register_tracked_boss = &api_player_register_tracked_boss;
  api.player_unregister_tracked_boss = &api_player_unregister_tracked_boss;
  api.player_play_emote = &api_player_play_emote;
  api.player_resend_all_chunks = &api_player_resend_all_chunks;
  api.player_open_inventory = &api_player_open_inventory;
  api.player_stop_sleeping = &api_player_stop_sleeping;
  api.player_cause_exhaustion = &api_player_cause_exhaustion;
  api.player_sync_abilities = &api_player_sync_abilities;
  api.player_eat = &api_player_eat;
  api.player_set_permission_level = &api_player_set_permission_level;
}

spi::SlotPackReg reg{{"player-verbs", &fill}};
} // namespace
} // namespace pier::api_impl
