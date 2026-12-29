/** protect/ProjectileCreatedEvent.cpp: the observation-only
 * "ProjectileCreatedEvent". The spawner returns the created actor, so the event
 * runs after creation and carries that actor's stable type name and unique id.
 * This detour also backs up the player-launch event; both definitions use the
 * same cached installer and cannot register the detour twice.
 */
#include "pier/hooks/hook_events.h"

#include "ProjectileEvent.h"

#include <cstdint>
#include <string>

#include "ll/api/memory/Hook.h"

#include "mc/common/Globals.h"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorDefinitionIdentifier.h"
#include "mc/world/actor/ActorType.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Spawner.h"

#include "pier/support/log.h"
#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
HookEventDef &projectileCreatedDef();

/** Adds a stable type name and unique id for one actor when it is available. */
std::string actorFields(char const *key, ::Actor *actor, bool &readFailed) {
  if (actor == nullptr)
    return {};

  std::string type;
  int64_t id = 0;
  try {
    type = actor->getTypeName();
  } catch (...) {
    readFailed = true;
  }
  try {
    id = actor->getOrCreateUniqueID().rawID;
  } catch (...) {
    readFailed = true;
  }
  return ",\"" + std::string{key} + "\":\"" + snbtEscape(type) + "\",\"" + key +
         "Id\":" + snbtNum(id) + "L";
}

/** Reports a successfully created projectile without unwinding into Bedrock. */
void reportProjectileCreated(::BlockSource &region, ::Actor *spawner,
                             ::Actor &projectile) {
  auto &def = projectileCreatedDef();
  if (!def.live())
    return;

  try {
    bool readFailed = false;
    std::string snbt{"{\"eventId\":\"ProjectileCreatedEvent\""};
    auto const &at = projectile.getPosition();
    snbt += ",\"x\":" + snbtDouble(at.x) + ",\"y\":" + snbtDouble(at.y) +
            ",\"z\":" + snbtDouble(at.z) +
            ",\"dim\":" + snbtNum(static_cast<int>(region.getDimensionId()));

    snbt += actorFields("spawner", spawner, readFailed);
    snbt += actorFields("projectile", &projectile, readFailed);
    if (spawner != nullptr && spawner->isPlayer()) {
      snbt += "," + playerRefSnbt(static_cast<::Player const &>(*spawner));
    }
    if (readFailed)
      snbt += ",\"partial\":1";
    snbt += "}";
    dispatchHookEvent(def, snbt);
  } catch (...) {
    hostLogger().error(
        "[hooks/ProjectileCreatedEvent] failed to build or dispatch the event; "
        "the projectile itself remains created");
  }
}

/** Returns an empty name when Bedrock cannot read the projectile identifier. */
template <class Fn> std::string safeName(Fn &&fn) {
  try {
    return std::string{fn()};
  } catch (...) {
    return {};
  }
}

LL_TYPE_INSTANCE_HOOK(SpawnProjectileHook, ll::memory::HookPriority::Normal,
                      Spawner, &Spawner::$spawnProjectile, ::Actor *,
                      ::BlockSource &region,
                      ::ActorDefinitionIdentifier const &id, ::Actor *spawner,
                      ::Vec3 const &position, ::Vec3 const &direction) {
  if (spawner != nullptr && spawner->isPlayer()) {
    // Tridents have their own earlier player-launch hook.
    static auto &tridentName = EntityCanonicalName(::ActorType::Trident);
    if (*id.mCanonicalName != tridentName) {
      std::string const projectileName =
          safeName([&] { return id.mCanonicalName->getString(); });
      if (refusePlayerSpawnProjectile(
              *static_cast<::Player *>(spawner), projectileName, position,
              static_cast<int>(region.getDimensionId()))) {
        return nullptr;
      }
    }
  }

  ::Actor *projectile = origin(region, id, spawner, position, direction);
  if (projectile != nullptr)
    reportProjectileCreated(region, spawner, *projectile);
  return projectile;
}

int installSpawnerProjectileHookImpl() {
  static int const result = [] {
    int const status = SpawnProjectileHook::hook();
    if (status != 0) {
      hostLogger().error(
          "[hooks/ProjectileCreatedEvent] Spawner::spawnProjectile failed to "
          "install with code={}, so the event cannot be delivered and the "
          "player-launch backstop is unavailable",
          status);
    }
    return status;
  }();
  return result;
}

HookEventDef gDef{"ProjectileCreatedEvent",
                  [] { return installSpawnerProjectileHookImpl() == 0; }};
HookEventDef &projectileCreatedDef() { return gDef; }
[[maybe_unused]] HookEventRegistrar gReg{gDef};
} // namespace

int installSpawnerProjectileHook() {
  return installSpawnerProjectileHookImpl();
}
} // namespace pier::hooks
