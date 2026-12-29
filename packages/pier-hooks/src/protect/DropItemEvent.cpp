/** hooks/protect/DropItemEvent.cpp: the synthetic, cancellable
 * "PlayerDropItemEvent"; LL has no cancellable one. Three routes, one hook
 * each. Hook 3, the stack request that drops (the Q key and the screen in the
 * server-authoritative inventory), is judged before the stack leaves its slot
 * and refused with the engine's error result, which the client rolls back.
 * Hook 1, Player::drop for any other caller, has already lost the stack from
 * its slot: refusing puts it back into the inventory. Hook 2,
 * ComplexInventoryTransaction::handle for a legacy screen drop (a
 * NormalTransaction with one action from a ContainerInventory), refuses with
 * NoError before anything moved. Payload {eventId, x, y, z, dim, item,
 * randomly, viaInventoryUi, _player:{...}}; x, y and z are truncated to
 * integers. */
#include "pier/hooks/hook_events.h"

#include <string>
#include <vector>

#include "ll/api/memory/Hook.h"

#include "mc/deps/core/math/Vec3.h"
#include "mc/world/ContainerID.h"
#include "mc/world/actor/player/Player.h"
// PlayerInventory.h is required. Player.h only forward declares it, and
// ll::TypedStorage collapses unique_ptr<T> to a bare unique_ptr<T>, so
// player.mInventory really is a unique_ptr and .get() needs the pointee
// complete. Without this include MSVC reports C2027 plus a C2039 claiming
// unique_ptr is missing a member, which reads like the wrong number of
// dereferences. The full collapse rules are in the file header of
// tools/typed-storage.py.
#include "mc/world/actor/player/Inventory.h"
#include "mc/world/actor/player/PlayerInventory.h"
#include "mc/world/inventory/network/ItemStackNetResult.h"
#include "mc/world/inventory/network/ItemStackRequestActionHandler.h"
#include "mc/world/inventory/network/ItemStackRequestActionTransferBase.h"
#include "mc/world/inventory/network/ItemStackRequestHandlerSlotInfo.h"
#include "mc/world/inventory/network/ItemStackRequestSlotInfo.h"
#include "mc/world/inventory/transaction/ComplexInventoryTransaction.h"
#include "mc/world/inventory/transaction/InventoryAction.h"
#include "mc/world/inventory/transaction/InventorySource.h"
#include "mc/world/inventory/transaction/InventorySourceType.h"
#include "mc/world/inventory/transaction/InventoryTransaction.h"
#include "mc/world/inventory/transaction/InventoryTransactionError.h"
#include "mc/world/item/ItemStack.h"

#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
HookEventDef &dropItemDef(); // Forward declaration

/** The item type name, or "" when it cannot be read. */
std::string safeTypeName(::ItemStack const &item) {
  try {
    return item.isNull() ? std::string{} : item.getTypeName();
  } catch (...) {
    return {};
  }
}

/** Shared payload assembly, so both hooks report the same event shape. */
std::string buildSnbt(Player &p, std::string const &itemName, bool randomly,
                      bool viaUi) {
  return eventHead("PlayerDropItemEvent", p) +
         ",\"randomly\":" + (randomly ? "1" : "0") +
         ",\"viaInventoryUi\":" + (viaUi ? "1" : "0") + ",\"item\":\"" +
         snbtEscape(itemName) + "\"," + playerRefSnbt(p) + "}";
}

/** Warns once per process when the hooks are installed and no subscriber
 * exists. Both hooks share one flag, since one subscription arms them together.
 */
void warnNoSubscriberOnce(char const *which) {
  static bool warned = false;
  if (warned)
    return;
  warned = true;
  hostLogger().warn("{}", pier::trf("hooks.drop_item_event.1", which));
}

/** The actions a transaction carries for one source, empty when it carries
 * none.
 *
 *  InventoryTransaction::getActions is inlined away in 26.32 and has no symbol
 *  left. mActions is the map it read, so the lookup moves here. A source that
 * is absent from the map and a source present with no action are the same
 * answer to the caller, which is what the accessor also returned. */
std::vector<::InventoryAction> const &
actionsFor(::InventoryTransaction const &tx, ::InventorySource const &source) {
  static std::vector<::InventoryAction> const kNone;
  auto const &map = tx.mActions.get();
  auto it = map.find(source);
  return it == map.end() ? kNone : it->second;
}

/** Set while a stack request's drop that the event let through is carried out,
 * so the Player::drop it calls is not judged a second time. */
thread_local bool tRequestDropJudged = false;

/** Hook 1: Player::drop, for the callers that are not a stack request; those
 *  are judged at hook 3, before anything leaves its slot. */
LL_TYPE_INSTANCE_HOOK(PlayerDropItemHook, ll::memory::HookPriority::Normal,
                      Player, &Player::$drop, bool, ::ItemStack const &item,
                      bool randomly) {
  auto &def = dropItemDef();
  if (!def.live()) {
    warnNoSubscriberOnce("PlayerDropItemHook");
    return origin(item, randomly);
  }
  // A dying player spills the inventory through the same call; that is not a
  // drop the player chose, and putting a stack back into an inventory being
  // emptied would not keep it either. A stack request's drop was judged at
  // hook 3.
  if (!isAlive() || tRequestDropJudged) {
    return origin(item, randomly);
  }

  if (dispatchHookEventCancellable(
          def, buildSnbt(*this, safeTypeName(item), randomly, false))) {
    // The server-authoritative drop (the Q key, and dragging out of the screen)
    // takes the stack out of its slot before it calls drop, so refusing here
    // alone would destroy it. It goes back into the inventory; what does not
    // fit is dropped after all rather than lost, and the client is sent the
    // inventory it would otherwise not know changed back.
    ::ItemStack back = item;
    add(back);
    if (!back.isNull() && back.mCount > 0) {
      origin(back, randomly);
    }
    sendInventory(false);
    return false;
  }
  return origin(item, randomly);
}

/** Hook 2: dragging a stack out of an open inventory screen. */
LL_TYPE_INSTANCE_HOOK(InventoryUiDropHook, ll::memory::HookPriority::Normal,
                      ComplexInventoryTransaction,
                      &ComplexInventoryTransaction::$handle,
                      ::InventoryTransactionError, ::Player &player,
                      bool isSenderAuthority) {
  auto &def = dropItemDef();
  if (!def.live()) {
    warnNoSubscriberOnce("InventoryUiDropHook");
    return origin(player, isSenderAuthority);
  }
  if (mType != ComplexInventoryTransaction::Type::NormalTransaction) {
    return origin(player, isSenderAuthority);
  }

  // One action from the player's own inventory is the shape of throwing a stack
  // on the ground. Crafting, moving between containers and taking items in
  // creative each either come from a different source or carry more than one
  // action.
  ::InventorySource source{::InventorySourceType::ContainerInventory,
                           ::ContainerID::Inventory,
                           ::InventorySource::InventorySourceFlags::NoFlag};

  auto const &actions = actionsFor(*mTransaction, source);
  if (actions.size() != 1) {
    return origin(player, isSenderAuthority);
  }
  // A drop is the pair of one inventory action and one world action with the
  // random flag, which is how the client encodes "thrown out of the UI". One
  // inventory action alone is also what a creative pickup and a crafting
  // remainder send, so the pair is what tells a drop from those.
  ::InventorySource worldSource{
      ::InventorySourceType::WorldInteraction, ::ContainerID::None,
      ::InventorySource::InventorySourceFlags::WorldInteractionRandom};
  if (actionsFor(*mTransaction, worldSource).empty()) {
    return origin(player, isSenderAuthority);
  }

  // PlayerInventory::getItem is inlined away. The call site always asked for
  // ContainerID::Inventory, which is the branch that reads mInventory, so the
  // slot is read straight off that container and the answer does not move.
  std::string itemName =
      safeTypeName(player.mInventory.get()->mInventory.get()->getItem(
          static_cast<int>(actions[0].mSlot)));

  if (dispatchHookEventCancellable(def,
                                   buildSnbt(player, itemName, false, true))) {
    // NoError rather than an error code: the client treats the transaction as
    // handled, neither retries nor desyncs, and the item simply never left the
    // inventory.
    return ::InventoryTransactionError::NoError;
  }
  return origin(player, isSenderAuthority);
}

/** Hook 3: the stack request that drops (the Q key and dragging a stack out of
 *  the screen, in the server-authoritative inventory). Judged before the stack
 *  leaves its slot: a refusal answers the engine's own error result, which
 *  makes the client put its screen back the way the server has it, so nothing
 *  was taken and nothing has to be given back. */
LL_TYPE_INSTANCE_HOOK(RequestDropHook, ll::memory::HookPriority::Normal,
                      ItemStackRequestActionHandler,
                      &ItemStackRequestActionHandler::_handleRemove,
                      ::ItemStackNetResult,
                      ::ItemStackRequestActionTransferBase const &requestAction,
                      ::ItemStack &removedItem,
                      ::ItemStackRequestActionHandler::RemoveType removeType) {
  using Remove = ::ItemStackRequestActionHandler::RemoveType;
  auto &def = dropItemDef();
  ::Player &player = this->mPlayer;
  bool const drop =
      removeType == Remove::Drop || removeType == Remove::DropRandomly;
  if (!drop || !def.live() || !player.isAlive()) {
    return origin(requestAction, removedItem, removeType);
  }
  // The stack in the source slot, read the way the handler itself reads it.
  auto const source =
      this->_validateRequestSlot(requestAction.mSrc.get(), true, false);
  std::string const itemName = safeTypeName(source.mOldItem);
  if (dispatchHookEventCancellable(
          def, buildSnbt(player, itemName, removeType == Remove::DropRandomly,
                         false))) {
    return ::ItemStackNetResult::Error;
  }
  // Cleared on the way out however origin leaves.
  struct Judged {
    Judged() { tRequestDropJudged = true; }
    ~Judged() { tRequestDropJudged = false; }
    Judged(Judged const &) = delete;
    Judged &operator=(Judged const &) = delete;
  } const judged;
  return origin(requestAction, removedItem, removeType);
}

HookEventDef gDef{
    "PlayerDropItemEvent", [] {
      // hook() returns the ll::memory::hookEx status, where 0 is success and
      // anything else means the symbol was not found or the patch was refused.
      // It must be visible, because a failed install looks exactly like working
      // normally and a version mismatch can only be diagnosed here.
      int r1 = PlayerDropItemHook::hook();
      int r2 = InventoryUiDropHook::hook();
      int r3 = RequestDropHook::hook();
      auto &log = hostLogger();
      log.debug("[hooks/DropItemEvent] installing detours: "
                "PlayerDropItemHook={} (code={}), "
                "InventoryUiDropHook={} (code={})",
                r1 == 0 ? "ok" : "failed", r1, r2 == 0 ? "ok" : "failed", r2);
      if (r1 != 0 || r2 != 0 || r3 != 0) {
        log.error(
            "[hooks/DropItemEvent] a native detour failed to install with a "
            "non-zero status. The usual cause is a mismatch between the BDS or "
            "LeviLamina version this host was linked against and the one the "
            "server runs, so the symbol address of Player::$drop or "
            "ComplexInventoryTransaction::$handle resolved wrongly. Drop "
            "protection is now entirely inactive: items drop as usual and no "
            "interception is logged. Rebuild this host against the LeviLamina "
            "and BDS versions the server actually runs.");
      }
      return r1 == 0 && r2 == 0 && r3 == 0;
    }};
HookEventDef &dropItemDef() { return gDef; }

[[maybe_unused]] HookEventRegistrar gReg{gDef};
} // namespace
} // namespace pier::hooks
