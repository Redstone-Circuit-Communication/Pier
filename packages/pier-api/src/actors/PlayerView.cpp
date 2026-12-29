/** Sends player appearance and mode overrides to one client. */
#include "ll/api/event/EventBus.h"
#include "ll/api/event/player/PlayerDisconnectEvent.h"
#include "mc/legacy/ActorUniqueID.h"
#include "mc/network/MinecraftPackets.h"
#include "mc/network/packet/AddPlayerPacket.h"
#include "mc/network/packet/PlayerSkinPacket.h"
#include "mc/network/packet/RemoveActorPacket.h"
#include "mc/network/packet/UpdateAbilitiesPacket.h"
#include "mc/network/packet/UpdatePlayerGameTypePacket.h"
#include "mc/server/ServerPlayer.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/level/Level.h"
#include "pier/api/bridge.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include <map>

namespace pier::api_impl {
namespace {
struct Replica {
  HostedMod *owner;
  ActorUniqueID viewer;
  ActorUniqueID image;
};
std::map<uint64_t, Replica> replicas;
uint64_t nextId = 0;
bool observeDisconnects() {
  static auto listener =
      ll::event::EventBus::getInstance()
          .emplaceListener<ll::event::PlayerDisconnectEvent>([](auto &event) {
            auto id = event.self().getOrCreateUniqueID();
            std::erase_if(replicas,
                          [&](auto const &r) { return r.second.viewer == id; });
          });
  return static_cast<bool>(listener);
}
void hide(Replica const &r) {
  auto *level = bridge::serverLevelReady();
  auto *viewer = level ? level->getPlayer(r.viewer) : nullptr;
  if (viewer) {
    RemoveActorPacket packet{};
    packet.mEntityId = r.image;
    packet.sendTo(*viewer);
  }
}
bool api_player_view_mode(PierPlayerSel player, int32_t mode) {
  PIER_API_GUARD_BEGIN
  auto *viewer = bridge::resolvePlayer(player, bridge::serverLevelReady());
  if (!viewer ||
      (mode != -1 && mode != 0 && mode != 1 && mode != 2 && mode != 6))
    return false;
  auto packet =
      MinecraftPackets::createPacket(MinecraftPacketIds::UpdatePlayerGameType);
  if (!packet)
    return false;
  auto &update = static_cast<UpdatePlayerGameTypePacket &>(*packet);
  update.mPlayerGameType =
      mode == -1 ? viewer->getPlayerGameType() : static_cast<GameType>(mode);
  update.mTargetPlayer = viewer->getOrCreateUniqueID();
  update.mTick->mValue = viewer->getLevel().getCurrentTick().tickID;
  update.sendTo(*viewer);
  if (mode == -1)
    UpdateAbilitiesPacket(viewer->getOrCreateUniqueID(), viewer->getAbilities())
        .sendTo(*viewer);
  return true;
  PIER_API_GUARD_END
}
uint64_t api_player_create_replica(PierModHandle mod, PierPlayerSel viewerSel,
                                   PierPlayerSel sourceSel) {
  PIER_API_GUARD_BEGIN
  auto *viewer = bridge::resolvePlayer(viewerSel, bridge::serverLevelReady());
  auto *source = bridge::resolvePlayer(sourceSel, bridge::serverLevelReady());
  if (!mod || !viewer || !source ||
      viewer->getDimensionId() != source->getDimensionId() || !source->mSkin ||
      !observeDisconnects())
    return 0;
  auto packet = source->tryCreateAddActorPacket();
  if (!packet || packet->getId() != MinecraftPacketIds::AddPlayer)
    return 0;
  auto &add = static_cast<AddPlayerPacket &>(*packet);
  auto &level = source->getLevel();
  auto image = level.getNewUniqueID();
  add.mRuntimeId = level.getNextRuntimeID();
  add.mUuid = mce::UUID::random();
  add.mAbilitiesData->mTargetPlayer = image;
  PlayerSkinPacket skin{};
  skin.mUUID = add.mUuid.get();
  skin.mSkin = *source->mSkin;
  uint64_t id = ++nextId;
  auto [it, inserted] = replicas.emplace(
      id, Replica{asMod(mod), viewer->getOrCreateUniqueID(), image});
  if (!inserted)
    return 0;
  try {
    add.sendTo(*viewer);
    skin.sendTo(*viewer);
  } catch (...) {
    hide(it->second);
    replicas.erase(it);
    throw;
  }
  return id;
  PIER_API_GUARD_END_VAL(0)
}
bool api_player_remove_replica(PierModHandle mod, uint64_t id) {
  PIER_API_GUARD_BEGIN
  auto it = replicas.find(id);
  if (it == replicas.end() || it->second.owner != asMod(mod))
    return false;
  hide(it->second);
  replicas.erase(it);
  return true;
  PIER_API_GUARD_END
}
void teardown(HostedMod *owner) {
  std::erase_if(replicas, [&](auto const &r) {
    if (r.second.owner != owner)
      return false;
    hide(r.second);
    return true;
  });
}
void fill(PierApi &api) {
  api.player_view_mode = &api_player_view_mode;
  api.player_create_replica = &api_player_create_replica;
  api.player_remove_replica = &api_player_remove_replica;
}
[[maybe_unused]] spi::SlotPackReg slots{{"player-view", &fill}};
[[maybe_unused]] spi::TeardownReg cleanup{{35, "player-view", &teardown}};
} // namespace
} // namespace pier::api_impl
