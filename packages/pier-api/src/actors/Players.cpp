/** actors/Players.cpp: player management, properties and actions.
 *
 * A player handle is a selector, by name, xuid or uuid, re-resolved against the
 * online table on every call. A pointer is never cached. Version-sensitive
 * writes go through a native call or a native packet.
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

void api_list_players(void *ctx, PierStrSink snbtSink) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level || !snbtSink)
    return;
  level->forEachPlayer([&](Player &p) {
    snbtSink(ctx, ps(bridge::playerSummarySnbt(p)));
    return true;
  });
  PIER_API_GUARD_END_VOID
}

bool api_player_resolve(PierPlayerSel sel, PierActorId *out) {
  PIER_API_GUARD_BEGIN
  if (!out)
    return false;
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  *out = p->getOrCreateUniqueID().rawID;
  return true;
  PIER_API_GUARD_END
}

bool api_player_send_message(PierPlayerSel sel, PierStr msg) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  p->sendMessage(sv(msg));
  return true;
  PIER_API_GUARD_END
}

bool api_player_send_message_typed(PierPlayerSel sel, PierStr msg,
                                   int32_t type) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;

  // Maps the ABI integer onto TextPacketType. An out-of-range value falls
  // back to Raw, one plain line of text on the client, rather than being
  // refused, and the fallback is logged once.
  auto ptype = TextPacketType::Raw;
  if (type >= 0 && type <= 11) {
    ptype = static_cast<TextPacketType>(static_cast<uchar>(type));
  } else {
    static std::atomic<bool> warned{false};
    if (!warned.exchange(true)) {
      hostLogger().warn("[player] send_message_typed got type {}, outside "
                        "0..11; it is sent as Raw",
                        type);
    }
  }

  // The body shape has to match the type on the wire: Chat and Whisper
  // carry an author, Translate carries parameters, and everything else is
  // a bare message. A MessageOnly body under a Chat type makes the client
  // read the message as the author and the next field as the text.
  TextPacket pkt{};
  switch (ptype) {
  case TextPacketType::Chat:
  case TextPacketType::Whisper: {
    // No author was given, so the server speaks; the client shows
    // "<Server> text" for Chat and the whisper form for Whisper.
    TextPacketPayload::AuthorAndMessage body{ptype, std::string{"Server"},
                                             toString(msg)};
    pkt.mBody = body;
    break;
  }
  case TextPacketType::Translate: {
    TextPacketPayload::MessageAndParams body{ptype, toString(msg),
                                             std::vector<std::string>{}};
    pkt.mBody = body;
    break;
  }
  default: {
    TextPacketPayload::MessageOnly body;
    body.mType = ptype;
    body.mMessage->assign(sv(msg));
    pkt.mBody = body;
    break;
  }
  }

  p->sendNetworkPacket(pkt);
  return true;
  PIER_API_GUARD_END
}

bool api_player_disconnect(PierPlayerSel sel, PierStr reason) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  p->disconnect(sv(reason));
  return true;
  PIER_API_GUARD_END
}

void api_broadcast_message(PierStr msg) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::levelReady();
  if (!level)
    return;
  std::string_view text = sv(msg);
  level->forEachPlayer([&](Player &p) {
    p.sendMessage(text);
    return true;
  });
  PIER_API_GUARD_END_VOID
}

bool api_player_set_gamemode(PierPlayerSel sel, int32_t mode) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  // mode carries the engine GameType discriminant directly, where 0 is
  // survival, 1 creative, 2 adventure and 6 spectator. Only a whitelist
  // check happens here and it is not translated into a command name.
  //
  // That also removes the hazard of the command path, where a player name
  // concatenated into a quoted command lets a quote or a backslash in the
  // name tear the command apart.
  switch (mode) {
  case 0:
  case 1:
  case 2:
  case 6:
    break;
  default:
    return false;
  }
  p->setPlayerGameType(static_cast<::GameType>(mode));
  return true;
  PIER_API_GUARD_END
}

/**
 * Teleports a player, across dimensions when needed.
 *
 * Through Actor::teleport, the LeviLamina cross-dimension helper that
 * api_actor_action already uses, and not through /execute in <name> run tp.
 * execute in consumes a command enum built from the vanilla set, where a custom
 * dimension name is not necessarily a valid token, so the command may fail to
 * parse or parse into the wrong dimension. The native path is all that is
 * needed: the client already knows the custom dimension from
 * DimensionDataPacket and no packet rewriting layer stands in the way.
 *
 * The dimension id has no 0..2 cap, because custom dimension ids start at 3.
 */
bool api_player_teleport(PierPlayerSel sel, int32_t dim, double x, double y,
                         double z) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;

  auto const name = bridge::dimensionSelector(dim);
  if (name.empty())
    return false;

  // blockSourceOf is both the force-build and the gate. The dimension
  // bridge in the dimensions package must check that the engine instance
  // it built carries the requested dim as its id (spi.h §6). If they
  // differ, sending a player into dim makes the engine throw an uncaught
  // exception on a chunk worker thread and fastfail with 0xC0000409,
  // which no teleport failure return can contain. The ledger knowledge
  // that check needs exists only there, so the gate lives in the bridge
  // and a non-null result is the only condition here.
  if (!bridge::blockSourceOf(dim))
    return false;

  p->teleport(Vec3{(float)x, (float)y, (float)z}, DimensionType{dim},
              p->getRotation());
  return true;
  PIER_API_GUARD_END
}

//  Attribute helpers

/** Reads the current value of one attribute. Never yields NaN; a missing
 *  attribute sets ok to false. */
bool readAttribute(Player &p, Attribute const &attr, double *out) {
  auto cref = p.getAttribute(attr);
  // mPtr is a scalar TypedStorage, a bare pointer with no .get() wrapper.
  auto *inst = cref.mPtr;
  if (!inst)
    return false;
  // getCurrentValue is inlined away; mCurrentValue is the field it read.
  *out = static_cast<double>(inst->mCurrentValue);
  return true;
}

/**
 * Writes through BaseAttributeMap::setCurrentValue, reached from the actor's
 * AttributesComponent. The forwarder and MutableAttributeWithContext lost their
 * write path to inlining, while the map's own setter remains and runs the
 * listeners that sync the value to the client. LegacyScriptEngine writes
 * attributes the same way on this engine version. False when there is no
 * attribute component or the map refuses the value.
 */
bool writeAttribute(Player &p, Attribute const &attr, float value) {
  auto component = p.getEntityContext().tryGetComponent<AttributesComponent>();
  if (!component)
    return false;
  return component->mAttributes->setCurrentValue(attr, value);
}

//  Properties

bool api_player_get_num(PierPlayerSel sel, int32_t prop, double *out) {
  PIER_API_GUARD_BEGIN
  if (!out)
    return false;
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  switch (prop) {
  case PIER_PPROP_GAME_TYPE:
    *out = static_cast<double>(static_cast<int>(p->getPlayerGameType()));
    return true;
  case PIER_PPROP_LEVEL:
    return readAttribute(*p, Player::LEVEL(), out);
  case PIER_PPROP_EXPERIENCE:
    return readAttribute(*p, Player::EXPERIENCE(), out);
  case PIER_PPROP_HUNGER:
    return readAttribute(*p, Player::HUNGER(), out);
  case PIER_PPROP_SATURATION:
    return readAttribute(*p, Player::SATURATION(), out);
  case PIER_PPROP_EXHAUSTION:
    return readAttribute(*p, Player::EXHAUSTION(), out);
  case PIER_PPROP_XP_NEEDED_NEXT_LEVEL:
    *out = static_cast<double>(p->getXpNeededForNextLevel());
    return true;
  case PIER_PPROP_LUCK:
    return readAttribute(*p, SharedAttributes::LUCK(), out);
  case PIER_PPROP_SELECTED_SLOT:
    *out = static_cast<double>(p->getSelectedItemSlot());
    return true;
  case PIER_PPROP_IS_OPERATOR:
    *out = p->isOperator() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_CAN_USE_OPERATOR_BLOCKS:
    *out = p->canUseOperatorBlocks() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_IS_FLYING:
    *out = p->isFlying() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_CAN_JUMP:
    *out = p->canJump() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_IS_EMOTING:
    *out = p->getStatusFlag(ActorFlags::Emoting);
    return true;
  case PIER_PPROP_IS_IN_RAID: {
    auto const &manager = p->getDimension().mVillageManager.get();
    auto const feet = p->getFeetPos();
    *out =
        manager &&
        std::ranges::any_of(manager->mVillages.get(), [&](auto const &entry) {
          auto const &village = entry.second;
          if (!village || !village->mRaid ||
              !village->mStaticRaidBounds->contains(feet))
            return false;
          auto const &raid = *village->mRaid;
          return raid.mRaidStatus == Raid::RaidStatus::Ongoing &&
                 raid.mCurrentRaidState <= Raid::RaidState::GroupInPlay;
        });
    return true;
  }
  case PIER_PPROP_IS_HURT:
    *out = p->isHurt() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_IS_SCOPING: {
    auto const &stack = *p->mItemInUse->mItem;
    *out = stack.mItem &&
           stack.mItem->mUseAnim == SharedTypes::Legacy::UseAnimation::Spyglass;
    return true;
  }
  case PIER_PPROP_CAN_SLEEP:
    *out = p->canSleep() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_HAS_RESPAWN_POSITION:
    *out = *p->mPlayerRespawnPoint->mPlayerPosition != BlockPos::MIN();
    return true;
  case PIER_PPROP_CLIENT_SUB_ID:
    *out = static_cast<double>(static_cast<int>(p->getClientSubId()));
    return true;
  /*  Appended: player gap fills  */
  case PIER_PPROP_DIRECTION: {
    double const yaw = p->getRotation().y;
    if (!std::isfinite(yaw))
      return false;
    auto const quarter = std::floor(std::remainder(yaw, 360.0) / 90.0 + 0.5);
    *out = (static_cast<int>(quarter) + 4) % 4;
    return true;
  }
  case PIER_PPROP_CHUNK_RADIUS:
    *out = static_cast<double>(p->mChunkRadius);
    return true;
  case PIER_PPROP_NETWORK_RTT: {
    // getNetworkStatus() returns optional<NetworkPeer::NetworkStatus>
    // and mCurrentPing wraps chrono::milliseconds, so ->count() is used.
    auto opt = p->getNetworkStatus();
    if (!opt)
      return false;
    *out = static_cast<double>(opt->mCurrentPing->count());
    return true;
  }
  case PIER_PPROP_PLATFORM:
    *out = static_cast<double>(static_cast<int>(p->mBuildPlatform));
    return true;
  case PIER_PPROP_ENCHANTMENT_SEED:
    *out = static_cast<double>(p->mEnchantmentSeed);
    return true;
  case PIER_PPROP_IS_USING_ITEM:
    *out = !p->mItemInUse->mItem->isNull();
    return true;
  case PIER_PPROP_IS_BLOCKING:
    *out = p->isBlocking() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_IS_GLIDING:
    *out = p->isGliding() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_IS_SWIMMING:
    *out = p->isSwimming() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_PERMISSION_LEVEL:
    *out = static_cast<double>(static_cast<int>(p->getPlayerPermissionLevel()));
    return true;
  case PIER_PPROP_SCORE:
    // Player has no getScore(). The value lives in the public member
    // mScore, a TypedStorage<int> that collapses to a bare int on use.
    *out = static_cast<double>(p->mScore);
    return true;
  case PIER_PPROP_FALL_DISTANCE:
    *out = static_cast<double>(p->getFallDistance());
    return true;
  case PIER_PPROP_IS_DEAD:
    *out = p->isDead() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_HAS_DIED_BEFORE:
    *out = p->hasDiedBefore() ? 1.0 : 0.0;
    return true;
  // The dimension the player is currently in. A custom dimension has an
  // id of 3 or above, so a caller must not assume only 0, 1 and 2. The
  // form matches the one already in Actors.cpp, since Player derives from
  // Actor.
  case PIER_PPROP_DIMENSION:
    *out = static_cast<double>(static_cast<int>(p->getDimensionId()));
    return true;
  case PIER_PPROP_IS_SLEEPING:
    *out = p->isSleeping() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_IS_SIMULATED:
    *out = p->isSimulatedPlayer() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_ITEM_USE_DURATION:
    *out = static_cast<double>(p->getItemUseDuration());
    return true;
  case PIER_PPROP_XP_EARNED_AT_LEVEL:
    *out = static_cast<double>(p->getXpEarnedAtCurrentLevel());
    return true;
  case PIER_PPROP_CAN_FLY:
    *out = p->canFly() ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_IS_INITIALIZED:
    *out = clientInitialized(*p) ? 1.0 : 0.0;
    return true;
  case PIER_PPROP_INPUT_LOCKS:
    *out = static_cast<double>(inputLocks(*p));
    return true;
  default:
    return false;
  }
  PIER_API_GUARD_END
}

bool api_player_get_str(PierPlayerSel sel, int32_t prop, void *ctx,
                        PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  switch (prop) {
  case PIER_PSTR_REAL_NAME:
    sink(ctx, ps(p->getRealName()));
    return true;
  case PIER_PSTR_UUID:
    sink(ctx, ps(p->getUuid().asString()));
    return true;
  case PIER_PSTR_XUID:
    sink(ctx, ps(p->getXuid()));
    return true;
  case PIER_PSTR_IP_AND_PORT:
    sink(ctx, ps(p->getIPAndPort()));
    return true;
  case PIER_PSTR_LOCALE_CODE:
    sink(ctx, ps(p->getLocaleCode()));
    return true;
  case PIER_PSTR_NAME_TAG:
    sink(ctx, ps(p->getNameTag()));
    return true;
  /*  Appended  */
  case PIER_PSTR_LAST_DEATH_POS: {
    auto pos = p->getLastDeathPos();
    if (!pos.has_value()) {
      sink(ctx, ps(std::string_view{}));
      return true;
    }
    std::string snbt = "{x:" + snbtNum(pos->x) + ",y:" + snbtNum(pos->y) +
                       ",z:" + snbtNum(pos->z) + "}";
    sink(ctx, ps(snbt));
    return true;
  }
  case PIER_PSTR_SELECTED_ITEM:
    sink(ctx, ps(bridge::itemToSnbt(p->getSelectedItem())));
    return true;
  case PIER_PSTR_DEVICE_MODEL: {
    // A simulated player never sent a connection request, and the read
    // fails for it rather than answering with an empty model.
    auto const request = p->getConnectionRequest();
    if (!request)
      return false;
    sink(ctx, ps(request->getDeviceModel()));
    return true;
  }
  case PIER_PSTR_RESPAWN_POS: {
    // The expected position falls back to the world spawn for a bedless player.
    auto const &pos = p->getExpectedSpawnPosition();
    std::string snbt =
        "{x:" + snbtNum(pos.x) + ",y:" + snbtNum(pos.y) +
        ",z:" + snbtNum(pos.z) +
        ",dim:" + snbtNum(static_cast<int>(p->getExpectedSpawnDimensionId())) +
        "}";
    sink(ctx, ps(snbt));
    return true;
  }
  case PIER_PSTR_PERSONAL_SPAWN: {
    auto const &r = p->mPlayerRespawnPoint.get();
    auto const &pos = r.mPlayerPosition.get();
    auto const &block = r.mSpawnBlockPos.get();
    if (pos == BlockPos::MIN()) {
      sink(ctx, ps(std::string_view{}));
      return true;
    }
    std::string snbt = "{dim:" + snbtNum(static_cast<int>(r.mDimension.get())) +
                       ",x:" + snbtNum(pos.x) + ",y:" + snbtNum(pos.y) +
                       ",z:" + snbtNum(pos.z) + ",bx:" + snbtNum(block.x) +
                       ",by:" + snbtNum(block.y) + ",bz:" + snbtNum(block.z) +
                       "}";
    sink(ctx, ps(snbt));
    return true;
  }
  case PIER_PSTR_LAST_DEATH_DIMENSION: {
    auto dim = p->getLastDeathDimension();
    if (!dim.has_value()) {
      sink(ctx, ps(std::string_view{}));
      return true;
    }
    sink(ctx, ps(snbtNum(static_cast<int>(*dim))));
    return true;
  }
  case PIER_PSTR_NETWORK_STATUS: {
    // NetworkStatus fields: mCurrentPing and mAveragePing wrap
    // chrono::milliseconds and need ->count(), while the packet loss
    // fields are bare floats used directly. The return is an optional
    // and must be tested.
    auto opt = p->getNetworkStatus();
    if (!opt)
      return false;
    auto const &ns = *opt;
    std::string snbt = "{ping:" + snbtNum(ns.mCurrentPing->count());
    snbt += ",avg_ping:" + snbtNum(ns.mAveragePing->count());
    snbt += ",packet_loss:" + snbtDouble(ns.mCurrentPacketLoss);
    snbt += ",avg_packet_loss:" + snbtDouble(ns.mAveragePacketLoss);
    snbt += ",max_bps:" + snbtDouble(ns.mApproximateMaxBps) + "}";
    sink(ctx, ps(snbt));
    return true;
  }
  case PIER_PSTR_PLATFORM_ONLINE_ID:
    sink(ctx, ps(p->mPlatformOnlineId.get()));
    return true;
  default:
    return false;
  }
  PIER_API_GUARD_END
}

bool api_player_set_num(PierPlayerSel sel, int32_t prop, double v) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel);
  if (!p)
    return false;
  switch (prop) {
  case PIER_PPROP_LEVEL: {
    // Through addLevels and not a bare attribute write, which would skip
    // the engine's level-change handling. LegacyScriptEngine sets a level
    // the same way.
    double current = 0.0;
    if (v < 0.0 || !readAttribute(*p, Player::LEVEL(), &current))
      return false;
    p->addLevels(static_cast<int>(v) - static_cast<int>(current));
    return true;
  }
  case PIER_PPROP_EXPERIENCE:
    return writeAttribute(*p, Player::EXPERIENCE(), static_cast<float>(v));
  case PIER_PPROP_HUNGER:
    return writeAttribute(*p, Player::HUNGER(), static_cast<float>(v));
  case PIER_PPROP_SATURATION:
    return writeAttribute(*p, Player::SATURATION(), static_cast<float>(v));
  case PIER_PPROP_EXHAUSTION:
    return writeAttribute(*p, Player::EXHAUSTION(), static_cast<float>(v));
  default:
    return false; // Read-only or unknown
  }
  PIER_API_GUARD_END
}

bool api_player_send_time_scale(PierPlayerSel player, float scale) {
  PIER_API_GUARD_BEGIN
  auto *p = bridge::resolvePlayer(player);
  if (!p || !std::isfinite(scale) || scale < 0)
    return false;
  LevelEventPacket packet{};
  packet.mEventId =
      static_cast<int>(SharedTypes::Legacy::LevelEvent::SimTimeScale);
  packet.mPos = Vec3{scale, 0, 0};
  packet.sendTo(*p);
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.player_send_time_scale = &api_player_send_time_scale;
  api.list_players = &api_list_players;
  api.player_resolve = &api_player_resolve;
  api.player_send_message = &api_player_send_message;
  api.player_send_message_typed = &api_player_send_message_typed;
  api.player_disconnect = &api_player_disconnect;
  api.broadcast_message = &api_broadcast_message;
  api.player_set_gamemode = &api_player_set_gamemode;
  api.player_teleport = &api_player_teleport;
  api.player_get_num = &api_player_get_num;
  api.player_get_str = &api_player_get_str;
  api.player_set_num = &api_player_set_num;
}

[[maybe_unused]] spi::SlotPackReg reg{{"players", &fill}};
} // namespace
/**
 * Whether the client of this player has finished joining. A simulated player
 * has no client to wait for. PIER_PPROP_IS_INITIALIZED answers from this, and
 * so does the write guard of the abilities on the client build, so a caller
 * there that asks first is never refused for a reason the property did not
 * give.
 */
bool clientInitialized(Player &p) {
  return p.isSimulatedPlayer() || p.isPlayerInitialized();
}
} // namespace pier::api_impl
