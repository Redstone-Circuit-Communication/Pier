/** Let Bedrock retain the player's inventory and XP instead of copying a
 * death snapshot after the vanilla drops have already been spawned. The native
 * rule read is scoped to this synchronous death/respawn, never written or sent
 * to other players. Nested deaths start a separate scope. */
#include "pier/hooks/hook_events.h"

#include "ll/api/memory/Hook.h"
#include "mc/platform/UUID.h"
#include "mc/server/ServerPlayer.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/dimension/DimensionType.h"
#include "mc/world/level/storage/GameRuleId.h"
#include "mc/world/level/storage/GameRules.h"
#include "pier/support/snbt.h"
#include <unordered_map>

namespace pier::hooks {
namespace {
HookEventDef &keepDef();
thread_local GameRules const *gDeathRules = nullptr;
struct DeathRules {
  GameRules const *previous;
  explicit DeathRules(GameRules const *rules) : previous(gDeathRules) {
    gDeathRules = rules;
  }
  ~DeathRules() { gDeathRules = previous; }
};
// A death kept by policy must remain kept even if the world's policy changes
// while the respawn screen is open. The same actor owns its vanilla inventory.
thread_local std::unordered_map<std::string, ServerPlayer const *> gKept;

LL_TYPE_INSTANCE_HOOK(KeepInventoryRuleRead, ll::memory::HookPriority::Normal,
                      GameRules, &GameRules::getBool, bool, ::GameRuleId id,
                      bool fallback) {
  if (gDeathRules == this &&
      id.mValue == static_cast<int>(GameRules::GameRulesIndex::KeepInventory))
    return true;
  return origin(id, fallback);
}

LL_TYPE_INSTANCE_HOOK(KeepInventoryDeath, ll::memory::HookPriority::Normal,
                      ServerPlayer, &ServerPlayer::$die, void,
                      ActorDamageSource const &source) {
  DeathRules scoped{nullptr};
  auto const uuid = getUuid().asString();
  gKept.erase(uuid);
  auto &def = keepDef();
  if (def.live()) {
    auto const payload =
        "{\"dim\":" + snbtNum(static_cast<int>(getDimensionId())) + "," +
        playerRefSnbt(*this) + "}";
    if (dispatchHookAction(def, payload) == "keep") {
      gDeathRules = &getLevel().getGameRules();
      gKept.emplace(uuid, this);
    }
  }
  origin(source);
}

LL_TYPE_INSTANCE_HOOK(ClearKeepOnDisconnect, ll::memory::HookPriority::Normal,
                      ServerPlayer, &ServerPlayer::disconnect, void) {
  gKept.erase(getUuid().asString());
  origin();
}

LL_TYPE_INSTANCE_HOOK(KeepInventoryRespawn, ll::memory::HookPriority::Normal,
                      ServerPlayer, &ServerPlayer::$respawn, void) {
  auto const it = gKept.find(getUuid().asString());
  // Discard the decision before origin: a duplicate notification cannot apply
  // it to a different death. Vanilla owns both the inventory and persistence.
  bool const keep = it != gKept.end() && it->second == this;
  if (it != gKept.end())
    gKept.erase(it);
  DeathRules scoped{keep ? &getLevel().getGameRules() : nullptr};
  origin();
}

HookEventDef gKeep{
    "PlayerKeepInventoryEvent", [] {
      return installHookSet<KeepInventoryRuleRead, KeepInventoryDeath,
                            KeepInventoryRespawn, ClearKeepOnDisconnect>();
    }};
HookEventDef &keepDef() { return gKeep; }
[[maybe_unused]] HookEventRegistrar gReg{gKeep};
} // namespace
} // namespace pier::hooks
