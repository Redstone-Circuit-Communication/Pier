/** Cancellable player totem protection. Cancelling skips recovery before the
 * engine consumes the item or applies the revival effects. */
#ifndef PIER_BUILD_CLIENT

#include "pier/hooks/hook_events.h"

#include <optional>
#include <string>

#include "ll/api/memory/Hook.h"

#include "mc/world/actor/Mob.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/level/dimension/DimensionType.h"

#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
HookEventDef &totemDef(); // Forward declaration

LL_TYPE_INSTANCE_HOOK(PlayerConsumeTotemHook, ll::memory::HookPriority::Normal,
                      Mob, &Mob::checkTotemDeathProtection, std::optional<float>,
                      ActorDamageSource const &source) {
  auto &def = totemDef();
  if (!def.live() || !this->isPlayer() || this->getEquippedTotem().isNull())
    return origin(source);

  auto const &pos = this->getPosition();
  std::string const snbt =
      "{\"eventId\":\"PlayerConsumeTotemEvent\""
      ",\"x\":" +
      snbtNum(static_cast<int>(pos.x)) +
      ",\"y\":" + snbtNum(static_cast<int>(pos.y)) +
      ",\"z\":" + snbtNum(static_cast<int>(pos.z)) +
      ",\"dim\":" + snbtNum(static_cast<int>(this->getDimensionId())) + "," +
      playerRefSnbt(static_cast<Player &>(static_cast<Mob &>(*this))) + "}";

  if (dispatchHookEventCancellable(def, snbt)) {
    return std::nullopt;
  }
  return origin(source);
}

HookEventDef gDef{"PlayerConsumeTotemEvent",
                  [] { return PlayerConsumeTotemHook::hook() == 0; }};
HookEventDef &totemDef() { return gDef; }

[[maybe_unused]] HookEventRegistrar gReg{gDef};
} // namespace
} // namespace pier::hooks

#endif // !PIER_BUILD_CLIENT
