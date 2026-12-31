/** player/TotemEvent.cpp: a totem of undying is about to save a player.
 * Player::consumeTotem is where the engine takes the totem, and hooking it is
 * what LegacyScriptEngine's onConsumeTotem does. Cancelling answers that nothing
 * was taken, so no totem is spent and the death proceeds. */
#ifndef PIER_BUILD_CLIENT

#include "pier/hooks/hook_events.h"

#include "ll/api/memory/Hook.h"

#include "mc/world/actor/player/Player.h"

namespace pier::hooks {
namespace {
extern HookEventDef consume;

LL_TYPE_INSTANCE_HOOK(PlayerConsumeTotemHook, ll::memory::HookPriority::Normal,
                      Player, &Player::$consumeTotem, bool) {
  if (consume.live() &&
      dispatchHookEventCancellable(consume,
                                   eventHead(consume.idText.c_str(), *this) +
                                       "," + playerRefSnbt(*this) + "}"))
    return false;
  return origin();
}

HookEventDef consume{"PlayerConsumeTotemEvent",
                     [] { return PlayerConsumeTotemHook::hook() == 0; }};
[[maybe_unused]] HookEventRegistrar rConsume{consume};
} // namespace
} // namespace pier::hooks

#endif // !PIER_BUILD_CLIENT
