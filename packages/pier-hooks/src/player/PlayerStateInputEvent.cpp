/** The packet admission gate sees the actual sender (including sub-clients).
 * Keep transport/loading traffic and close/respawn acknowledgements moving. */
#include "ll/api/memory/Hook.h"
#include "mc/deps/ecs/gamerefs_entity/EntityContext.h"
#include "mc/network/MinecraftPacketIds.h"
#include "mc/network/ServerNetworkHandler.h"
#include "mc/network/packet/PlayerActionPacket.h"
#include "mc/scripting/event_handlers/ScriptServerNetworkEventHandler.h"
#include "mc/server/ServerPlayer.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/events/IncomingPacketEvent.h"
#include "pier/hooks/hook_events.h"
#include "pier/support/snbt.h"
#include <mc/deps/ecs/gamerefs_entity/GameRefsEntity.h>

namespace pier::hooks {
namespace {
HookEventDef &inputDef();

bool blocked(HookEventDef &def, Player &p, MinecraftPacketIds id) {
  auto payload = "{\"dim\":" + snbtNum(static_cast<int>(p.getDimensionId())) +
                 ",\"packet\":" + snbtNum(static_cast<int>(id)) + "," +
                 playerRefSnbt(p) + "}";
  return dispatchHookEventCancellable(def, payload);
}

bool isGameplay(MinecraftPacketIds id) {
  using P = MinecraftPacketIds;
  switch (id) {
  case P::MovePlayer:
  case P::PlayerAuthInputPacket:
  case P::InventoryTransaction:
  case P::PlayerEquipment:
  case P::MobArmorEquipment:
  case P::Interact:
  case P::BlockPickRequest:
  case P::ActorPickRequest:
  case P::PlayerHotbar:
  case P::ItemStackRequest:
  case P::CompletedUsingItem:
  case P::ServerboundCursorItemDrag:
  case P::PlayerToggleCrafterSlotRequestPacket:
  case P::BlockActorData:
  case P::CommandRequest:
  case P::SettingsCommandPacket:
  case P::NPCRequest:
  case P::ModalFormResponse:
  case P::BookEdit:
    return true;
  default:
    return false;
  }
}

LL_TYPE_INSTANCE_HOOK(PlayerStateInputHook, ll::memory::HookPriority::Normal,
                      ScriptServerNetworkEventHandler,
                      &ScriptServerNetworkEventHandler::$handleEvent,
                      GameplayHandlerResult<CoordinatorResult>,
                      IncomingPacketEvent &ev) {
  auto &def = inputDef();
  auto const id = ev.mPacketId;
  if (def.live() && isGameplay(id)) {
    if (auto entity = ev.mSender.get().lock()) {
      if (auto *p = Player::tryGetFromEntity(*entity, false)) {
        if (blocked(def, *p, id))
          return {HandlerResult::BypassListeners, CoordinatorResult::Cancel};
      }
    }
  }
  return origin(ev);
}

// PlayerAction mixes loading acknowledgements with actual gameplay. Select
// the action from the decoded packet rather than dropping dimension acks.
LL_TYPE_INSTANCE_HOOK(PlayerStateActionHook, ll::memory::HookPriority::Normal,
                      ServerNetworkHandler, &ServerNetworkHandler::$handle,
                      void, NetworkIdentifier const &peer,
                      PlayerActionPacket const &packet) {
  switch (packet.mAction) {
  case PlayerActionType::ChangeDimensionAck:
  case PlayerActionType::HandledTeleport:
  case PlayerActionType::Respawn:
    break;
  default:
    if (auto &def = inputDef(); def.live()) {
      if (auto *p = thisFor<NetEventCallback>()->_getServerPlayer(
              peer, packet.mSenderSubId);
          p && blocked(def, *p, MinecraftPacketIds::PlayerAction))
        return;
    }
    break;
  }
  origin(peer, packet);
}

HookEventDef gDef{"PlayerStateInputEvent",
                  installHookSet<PlayerStateInputHook, PlayerStateActionHook>};
HookEventDef &inputDef() { return gDef; }
[[maybe_unused]] HookEventRegistrar reg{gDef};
} // namespace
} // namespace pier::hooks
