/** PlayerActions.cpp: synchronous player input, inventory decisions and
 * lifecycle notifications. */
#include "ll/api/memory/Hook.h"
#include "ll/api/utils/ErrorUtils.h"
#include "mc/deps/nbt/CompoundTag.h"
#include "mc/deps/shared_types/legacy/LevelEvent.h"
#include "mc/network/ServerNetworkHandler.h"
#include "mc/network/packet/LevelEventPacket.h"
#include "mc/network/packet/PlayerAuthInputPacket.h"
#include "mc/server/ServerPlayer.h"
#include "mc/world/actor/ActorHurtResult.h"
#include "mc/world/actor/player/AbilitiesIndex.h"
#include "mc/world/actor/player/Inventory.h"
#include "mc/world/actor/player/LayeredAbilities.h"
#include "mc/world/actor/player/PlayerInventory.h"
#include "mc/world/gamemode/SurvivalMode.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/item/SaveContextFactory.h"
#include "mc/world/level/BlockPos.h"
#include "pier/hooks/hook_events.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include <cmath>
#include <optional>

namespace pier::hooks {
namespace {
extern HookEventDef input, portal, mine, pick, useStart, useFinish, totem,
    loaded, hurtEvent, droppedStack;
std::string playerData(Player const &p) {
  return "{" + playerRefSnbt(p) +
         ",\"dim\":" + snbtNum(static_cast<int>(p.getDimensionId()));
}
std::string coords(BlockPos pos) {
  return ",\"x\":" + snbtNum(pos.x) + ",\"y\":" + snbtNum(pos.y) +
         ",\"z\":" + snbtNum(pos.z);
}
LL_TYPE_INSTANCE_HOOK(InputHook, ll::memory::HookPriority::Normal,
                      ServerNetworkHandler, &ServerNetworkHandler::$handle,
                      void, NetworkIdentifier const &peer,
                      PlayerAuthInputPacket const &packet) {
  if (input.live())
    if (auto *p = thisFor<NetEventCallback>()->_getServerPlayer(
            peer, packet.mSenderSubId);
        p && dispatchHookEventCancellable(input, playerData(*p) + "}"))
      return;
  origin(peer, packet);
}
LL_TYPE_INSTANCE_HOOK(PortalCheck, ll::memory::HookPriority::Normal,
                      ServerPlayer,
                      &ServerPlayer::$canChangeDimensionsUsingPortal, bool) {
  if (portal.live() &&
      dispatchHookEventCancellable(portal, playerData(*this) + "}"))
    return false;
  return origin();
}
LL_TYPE_INSTANCE_HOOK(MineHook, ll::memory::HookPriority::Normal, SurvivalMode,
                      &SurvivalMode::$continueDestroyBlock, bool,
                      BlockPos const &pos, uchar face, Vec3 const &playerPos,
                      bool &destroyed) {
  if (mine.live()) {
    auto act = dispatchHookAction(
        mine, playerData(mPlayer) + coords(pos) + ",\"face\":" + snbtNum(face) +
                  ",\"progress\":" + snbtDouble(mOldDestroyProgress) + "}");
    if (act == "bind_target" && mOldDestroyProgress == 0)
      mDestroyBlockPos = pos;
  }
  return origin(pos, face, playerPos, destroyed);
}
LL_TYPE_INSTANCE_HOOK(PickHook, ll::memory::HookPriority::Normal, ServerPlayer,
                      &ServerPlayer::handleBlockPickRequestOnServer, void,
                      BlockPos const &pos, bool data) {
  if (pick.live() && dispatchHookEventCancellable(
                         pick, playerData(*this) + coords(pos) +
                                   ",\"with_data\":" + (data ? "1b}" : "0b}")))
    return;
  origin(pos, data);
}
LL_TYPE_INSTANCE_HOOK(ItemUseHook, ll::memory::HookPriority::Normal,
                      ServerPlayer, &ServerPlayer::$useItem, void,
                      ItemStackBase &item, ItemUseMethod method, bool consume) {
  if (!useStart.live() && !useFinish.live())
    return origin(item, method, consume);
  int slot = getSelectedItemSlot();
  auto common = playerData(*this) + ",\"slot\":" + snbtNum(slot) +
                ",\"item\":\"" + snbtEscape(item.getTypeName()) +
                "\",\"method\":" + snbtNum(static_cast<int>(method)) +
                ",\"consume\":" + (consume ? "1b" : "0b");
  if (useStart.live()) {
    auto payload = common;
    if (auto stack = item.save(*SaveContextFactory::createCloneSaveContext()))
      payload += ",stack:" + wireSnbt(*stack);
    if (dispatchHookEventCancellable(useStart, payload + "}"))
      return;
  }
  origin(item, method, consume);
  if (!useFinish.live())
    return;
  std::optional<ItemStack> replacement;
  bool fromSlot = false;
  auto payload = common + ",remaining:" + snbtNum(item.mCount) +
                 ",empty:" + (item.isNull() ? "1b}" : "0b}");
  dispatchHookReplies(useFinish, payload, [&](CompoundTag const &reply) {
    if (replacement || fromSlot || !reply.contains("action", Tag::Type::String))
      return;
    std::string_view action = reply.at("action");
    if (action == "refill_from_slot")
      fromSlot = true;
    else if (action == "replace_stack" &&
             reply.contains("replacement", Tag::Type::Compound)) {
      try {
        ItemStack next =
            ItemStack::fromTag(reply.at("replacement").get<CompoundTag>());
        if (!next.isNull())
          replacement.emplace(std::move(next));
      } catch (...) {
        ll::error_utils::printCurrentException(hostLogger());
      }
    }
  });
  if (replacement)
    // The stack in the hand is what changes, and it keeps its own network id.
    item = static_cast<ItemStackBase const &>(*replacement);
  else if (fromSlot && mInventory && mInventory->mInventory) {
    auto const &stack = mInventory->mInventory->getItem(slot);
    if (!stack.isNull() && &item != &stack)
      item = static_cast<ItemStackBase const &>(stack);
  }
}
LL_TYPE_INSTANCE_HOOK(TotemHook, ll::memory::HookPriority::Normal, Player,
                      &Player::$consumeTotem, bool) {
  if (totem.live()) {
    auto action = dispatchHookAction(totem, playerData(*this) + "}", "skip");
    if (action == "consumed" || action == "skip")
      return action == "consumed";
  }
  return origin();
}
LL_TYPE_INSTANCE_HOOK(LoadHook, ll::memory::HookPriority::Normal, ServerPlayer,
                      &ServerPlayer::$load, bool, CompoundTag const &nbt,
                      DataLoadHelper &helper) {
  auto result = origin(nbt, helper);
  if (!result || !loaded.live())
    return result;
  std::optional<bool> flying, noClip;
  std::optional<float> flySpeed, verticalSpeed, timeScale;
  auto payload = playerData(*this) +
                 ",mode:" + snbtNum(static_cast<int>(getPlayerGameType())) +
                 "}";
  dispatchHookReplies(loaded, payload, [&](CompoundTag const &reply) {
    auto flag = [&](char const *key, std::optional<bool> &field) {
      if (!field && reply.contains(key, Tag::Type::Byte)) {
        auto n = static_cast<int>(reply.at(key));
        if (n == 0 || n == 1)
          field = n != 0;
      }
    };
    auto scale = [&](char const *key, std::optional<float> &field) {
      if (!field && reply.contains(key) && reply.at(key).is_number()) {
        auto const &v = reply.at(key);
        auto n = v.is_number_integer()
                     ? static_cast<float>(static_cast<int64_t>(v))
                     : static_cast<float>(v);
        if (std::isfinite(n) && n >= 0)
          field = n;
      }
    };
    flag("loadFlying", flying);
    flag("loadNoClip", noClip);
    scale("loadFlySpeed", flySpeed);
    scale("loadVerticalFlySpeed", verticalSpeed);
    scale("loadTimeScale", timeScale);
  });
  // Initial ability synchronization uses these layers before the client
  // acknowledges joining.
  auto &abilities = getAbilities();
  if (flying)
    abilities.setAbility(AbilitiesIndex::Flying, *flying);
  if (noClip)
    abilities.setAbility(AbilitiesIndex::NoClip, *noClip);
  if (flySpeed)
    abilities.setAbility(AbilitiesIndex::FlySpeed, *flySpeed);
  if (verticalSpeed)
    abilities.setAbility(AbilitiesIndex::VerticalFlySpeed, *verticalSpeed);
  if (timeScale) {
    LevelEventPacket packet{};
    packet.mEventId =
        static_cast<int>(SharedTypes::Legacy::LevelEvent::SimTimeScale);
    packet.mPos = Vec3{*timeScale, 0, 0};
    packet.sendTo(*this);
  }
  return result;
}
LL_TYPE_INSTANCE_HOOK(DroppedStackHook, ll::memory::HookPriority::Normal,
                      Player, &Player::$drop, bool, ItemStack const &item,
                      bool randomly) {
  if (!droppedStack.live())
    return origin(item, randomly);
  auto saved = item.save(*SaveContextFactory::createCloneSaveContext());
  auto dropped = origin(item, randomly);
  if (dropped && saved && droppedStack.live())
    dispatchHookEvent(droppedStack,
                      playerData(*this) + ",stack:" + wireSnbt(*saved) +
                          ",randomly:" + (randomly ? "1b}" : "0b}"));
  return dropped;
}
LL_TYPE_INSTANCE_HOOK(HurtResultHook, ll::memory::HookPriority::Normal, Player,
                      &Player::$_hurt, ActorHurtResult,
                      ActorDamageSource const &source, float damage,
                      HurtParameters const &params) {
  auto result = origin(source, damage, params);
  if (hurtEvent.live())
    dispatchHookEvent(hurtEvent, playerData(*this) +
                                     ",\"damage\":" + snbtDouble(damage) + "}");
  return result;
}
bool installUse() {
  static bool installed = false;
  if (!installed)
    installed = ItemUseHook::hook() == 0;
  return installed;
}
HookEventDef input{"PlayerInputEvent", [] { return InputHook::hook() == 0; }};
HookEventDef portal{"PlayerPortalCheckEvent",
                    [] { return PortalCheck::hook() == 0; }};
HookEventDef mine{"PlayerMineProgressEvent",
                  [] { return MineHook::hook() == 0; }};
HookEventDef pick{"PlayerPickBlockEvent", [] { return PickHook::hook() == 0; }};
HookEventDef useStart{"PlayerItemUseStartEvent", installUse};
HookEventDef useFinish{"PlayerItemUseFinishEvent", installUse};
HookEventDef totem{"PlayerTotemCheckEvent",
                   [] { return TotemHook::hook() == 0; }};
HookEventDef loaded{"PlayerLoadedEvent", [] { return LoadHook::hook() == 0; }};
HookEventDef droppedStack{"PlayerDroppedStackEvent",
                          installHookSet<DroppedStackHook>};
HookEventDef hurtEvent{"PlayerHurtResultEvent",
                       [] { return HurtResultHook::hook() == 0; }};
[[maybe_unused]] HookEventRegistrar
    rInput{input}, rPortal{portal}, rMine{mine}, rPick{pick},
    rBegin{useStart}, rEnd{useFinish}, rTotem{totem}, rLoaded{loaded},
    rDropped{droppedStack}, rHurt{hurtEvent};
} // namespace
} // namespace pier::hooks
