/** Permission to place the actual permutation, not the item in hand or the
 * block at the cell. */
#include "ll/api/memory/Hook.h"
#include "mc/scripting/event_handlers/ScriptBlockGameplayHandler.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/events/BlockTryPlaceByPlayerEvent.h"
#include "mc/world/level/block/Block.h"
#include "pier/hooks/hook_events.h"
#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
extern HookEventDef tryPlace;
LL_TYPE_INSTANCE_HOOK(TryPlaceHook, ll::memory::HookPriority::High,
                      ScriptBlockGameplayHandler,
                      &ScriptBlockGameplayHandler::$handleEvent,
                      GameplayHandlerResult<CoordinatorResult>,
                      BlockTryPlaceByPlayerEvent const &ev) {
  if (tryPlace.live()) {
    BlockPos const &pos = ev.mPos;
    auto payload = std::string{"{eventId:PlayerTryPlaceBlockEvent,x:"} +
                   snbtNum(pos.x) + ",y:" + snbtNum(pos.y) +
                   ",z:" + snbtNum(pos.z) + ",face:" + snbtNum(ev.mFace);
    // This is a player-only request. Missing identity/target must reach
    // subscribers as missing, not silently admit the request or substitute the
    // block already at pos.
    try {
      if (auto context = ev.mPlayer->lock()) {
        if (auto *player = Player::tryGetFromEntity(*context, false))
          payload += "," + playerRefSnbt(*player) + ",dim:" +
                     snbtNum(static_cast<int>(player->getDimensionId()));
      }
      Block const &block = ev.mPermutationToPlace;
      payload += ",block:\"" + snbtEscape(block.getTypeName()) + "\"";
    } catch (...) {
      payload += ",partial:1b";
    }
    if (dispatchHookEventCancellable(tryPlace, payload + "}"))
      return {HandlerResult::BypassListeners, CoordinatorResult::Cancel};
  }
  return origin(ev);
}
HookEventDef tryPlace{"PlayerTryPlaceBlockEvent",
                      [] { return TryPlaceHook::hook() == 0; }};
[[maybe_unused]] HookEventRegistrar regTryPlace{tryPlace};
} // namespace
} // namespace pier::hooks
