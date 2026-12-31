/** player/DeathProtectionEvent.cpp: a lethal hit has come through, and nothing of
 * the game has answered it. checkTotemDeathProtection is on the engine's
 * killing-blow path, after damage reduction, and what it returns is the health
 * the player goes on with. */
#ifndef PIER_BUILD_CLIENT

#include "pier/hooks/hook_events.h"

#include <optional>
#include <string>

#include "ll/api/memory/Hook.h"

#include "mc/world/actor/ActorDamageSource.h"
#include "mc/world/actor/Mob.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/item/ItemStack.h"

#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
extern HookEventDef protection;

LL_TYPE_INSTANCE_HOOK(DeathProtectionHook, ll::memory::HookPriority::Normal,
                      Mob, &Mob::checkTotemDeathProtection,
                      std::optional<float>, ActorDamageSource const &source) {
  // Looked at before origin takes it: a totem in hand leaves the hit to the
  // game, even when a mod has vetoed the totem.
  if (!protection.live() || !this->isPlayer() ||
      !this->getEquippedTotem().isNull())
    return origin(source);

  // PlayerTotemCheckEvent may supply a totem in here.
  auto result = origin(source);
  using Cause = SharedTypes::Legacy::ActorDamageCause;
  if (result || source.mCause == Cause::Void ||
      source.mCause == Cause::SelfDestruct)
    return result;

  auto &player = static_cast<Player &>(static_cast<Mob &>(*this));
  auto payload = eventHead(protection.idText.c_str(), player) + "," +
                 playerRefSnbt(player) +
                 ",cause:" + snbtNum(static_cast<int>(source.mCause)) + "}";
  // The first claim marks the event for later subscribers, before they pay.
  if (dispatchHookAction(protection, payload, "protect") == "protect")
    return 1.0f;
  return result;
}

HookEventDef protection{"PlayerDeathProtectionEvent",
                        [] { return DeathProtectionHook::hook() == 0; }};
[[maybe_unused]] HookEventRegistrar rProtection{protection};
} // namespace
} // namespace pier::hooks

#endif // !PIER_BUILD_CLIENT
