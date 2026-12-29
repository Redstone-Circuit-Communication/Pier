/** hooks/protect/ProjectileEvent.cpp: the cancellable
 * "PlayerSpawnProjectileEvent". Vanilla projectiles use
 * ProjectileItemComponent::shootProjectile; bows, crossbows and tridents need
 * separate release hooks. Spawner::spawnProjectile is a backstop shared with
 * ProjectileCreatedEvent through one cached installer. Cancelling stops the
 * projectile. The release hook for a bow reports the shooter item, while the
 * component and spawner report the projectile entity identifier. */
#include "pier/hooks/hook_events.h"

#include "ProjectileEvent.h"

#include <string>
#include <utility>

#include "ll/api/memory/Hook.h"

#include "mc/deps/core/math/Vec3.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/item/CrossbowItem.h"
#include "mc/world/item/ItemInstance.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/item/TridentItem.h"
#include "mc/world/item/components/ProjectileItemComponent.h"
#include "mc/world/item/components/ShooterItemComponent.h"
#include "mc/world/level/BlockSource.h"

#include "pier/support/log.h"
#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
HookEventDef &projectileDef();

// A single launch can reach both an item hook and the spawner before returning.
thread_local Player const *launchOwner = nullptr;

struct LaunchScope {
  Player const *previous;
  explicit LaunchScope(Player const &player) : previous(std::exchange(launchOwner, &player)) {}
  ~LaunchScope() { launchOwner = previous; }
};

/** Shared payload assembly, so all five hook points report the same event
 *  shape. */
std::string buildSnbt(Player &p, std::string const &projectile,
                      ::Vec3 const &at, int dim) {
  return "{\"eventId\":\"PlayerSpawnProjectileEvent\""
         ",\"x\":" +
         snbtNum(static_cast<int>(at.x)) +
         ",\"y\":" + snbtNum(static_cast<int>(at.y)) +
         ",\"z\":" + snbtNum(static_cast<int>(at.z)) +
         ",\"dim\":" + snbtNum(dim) + ",\"projectile\":\"" +
         snbtEscape(projectile) + "\"," + playerRefSnbt(p) + "}";
}

/** A name lookup throws while an item or actor is being destroyed, and an
 *  exception crossing a detour takes the whole server down, so it is caught
 * here. The name is then empty, and the event still fires: a rule keyed on the
 *  projectile name does not match it, so such a rule must not be the only
 * guard. */
template <class Fn> std::string safeName(Fn &&fn) {
  try {
    return std::string{fn()};
  } catch (...) {
    return {};
  }
}

/** Asks once. Returns true when this launch must be refused. */
bool refuseLaunch(Player &p, std::string const &projectile, ::Vec3 const &at,
                  int dim) {
  return dispatchHookEventCancellable(projectileDef(),
                                      buildSnbt(p, projectile, at, dim));
}

// 1. Component-driven projectiles: snowballs, eggs, ender pearls, potions,
//    experience bottles, wind charges, fire charges, and the arrows a bow or
//    crossbow shoots. It carries a Player* directly and returning nullptr
//    cancels.

LL_TYPE_INSTANCE_HOOK(ShootProjectileHook, ll::memory::HookPriority::Normal,
                      ProjectileItemComponent,
                      &ProjectileItemComponent::shootProjectile, ::Actor *,
                      ::BlockSource &region, ::Vec3 const &aimPos,
                      ::Vec3 const &aimDir, float power, ::Player *player) {
  auto &def = projectileDef();
  if (!def.live() || player == nullptr || launchOwner == player) {
    return origin(region, aimPos, aimDir, power, player);
  }

  LaunchScope launch(*player);
  auto name = safeName([&] { return mActorIdentifier->mCanonicalName->getString(); });
  if (refuseLaunch(*player, name, aimPos,
                   static_cast<int>(region.getDimensionId()))) {
    return nullptr;
  }
  return origin(region, aimPos, aimDir, power, player);
}

// 2. The bow or crossbow release itself. Redundant with 1, but it fires before
//    the per-arrow loop, so a multishot crossbow costs one decision here.

LL_TYPE_INSTANCE_HOOK(ShooterReleaseHook, ll::memory::HookPriority::Normal,
                      ShooterItemComponent,
                      &ShooterItemComponent::_shootProjectiles, void,
                      ::ItemStack &shooterStack, ::Player *player,
                      int durationLeft) {
  auto &def = projectileDef();
  if (!def.live() || player == nullptr || launchOwner == player) {
    return origin(shooterStack, player, durationLeft);
  }

  std::string shooterName;
  if (!shooterStack.isNull()) {
    shooterName = safeName([&] { return shooterStack.getTypeName(); });
  }

  LaunchScope launch(*player);
  if (refuseLaunch(*player, shooterName, player->getPosition(),
                   static_cast<int>(player->getDimensionId()))) {
    return;
  }
  origin(shooterStack, player, durationLeft);
}

// 3. A thrown trident. It is a bespoke item and neither hook point 1 nor 2
//    reaches it.

LL_TYPE_INSTANCE_HOOK(TridentReleaseHook, ll::memory::HookPriority::Normal,
                      TridentItem, &TridentItem::$releaseUsing, void,
                      ::ItemStack &item, ::Player *player, int durationLeft) {
  auto &def = projectileDef();
  if (!def.live() || player == nullptr || launchOwner == player) {
    return origin(item, player, durationLeft);
  }

  // The renderer id accessor is inlined away in 26.32 and has no symbol
  // left, so the name is spelled out. It is the one word the accessor
  // yielded, which keeps a server's existing rules matching.
  std::string const projName{"trident"};

  LaunchScope launch(*player);
  if (refuseLaunch(*player, projName, player->getPosition(),
                   static_cast<int>(player->getDimensionId()))) {
    return;
  }
  origin(item, player, durationLeft);
}

// 4. A crossbow loaded with a firework rocket, as in 3.
//
//    The private _shootFirework this used to hook is inlined away in 26.32, so
//    there is no longer any code at a fixed address to detour. The virtual
//    release is the nearest surviving point, and it fires for an arrow-loaded
//    crossbow as well, which hook 2 already decides. The charged item is read
//    here so that only the firework path reaches refuseLaunch and the decision
//    stays one per launch.

LL_TYPE_INSTANCE_HOOK(CrossbowFireworkHook, ll::memory::HookPriority::Normal,
                      CrossbowItem, &CrossbowItem::$releaseUsing, void,
                      ::ItemStack &item, ::Player *player, int durationLeft) {
  auto &def = projectileDef();
  if (!def.live() || player == nullptr || launchOwner == player) {
    return origin(item, player, durationLeft);
  }

  ::ItemInstance const *charged = item.mChargedItem.get();
  if (charged == nullptr) {
    return origin(item, player, durationLeft);
  }
  std::string projName = safeName([&] { return charged->getTypeName(); });
  if (projName.find("firework") == std::string::npos) {
    // An arrow-loaded crossbow. Hook 2 owns that path and asking again here
    // would charge one launch two decisions.
    return origin(item, player, durationLeft);
  }

  LaunchScope launch(*player);
  if (refuseLaunch(*player, projName, player->getPosition(),
                   static_cast<int>(player->getDimensionId()))) {
    return;
  }
  origin(item, player, durationLeft);
}

/** Installs the player-launch interception points; the spawner hook is shared.
 */
bool installPlayerSpawnHooks() {
  static bool const result = [] {
    // Each status is reported separately, where 0 is success. The hook points
    // cover different things, so with only 1 failing every snowball and arrow
    // gets through while tridents are still blocked, and the symptom is
    // protection that works sometimes. One combined log line could not tell
    // such a partial failure apart.
    int r1 = ShootProjectileHook::hook();
    int r2 = ShooterReleaseHook::hook();
    int r3 = TridentReleaseHook::hook();
    int r4 = CrossbowFireworkHook::hook();
    int r5 = installSpawnerProjectileHook();
    auto &log = hostLogger();
    log.debug("[hooks/ProjectileEvent] installing detours: shootProjectile={}, "
              "_shootProjectiles={}, "
              "trident.releaseUsing={}, _shootFirework={}, spawnProjectile={} "
              "(codes: {} {} {} {} {})",
              r1 == 0 ? "ok" : "failed", r2 == 0 ? "ok" : "failed",
              r3 == 0 ? "ok" : "failed", r4 == 0 ? "ok" : "failed",
              r5 == 0 ? "ok" : "failed", r1, r2, r3, r4, r5);
    if (r1 != 0) {
      log.error(
          "[hooks/ProjectileEvent] the primary hook point "
          "ProjectileItemComponent::shootProjectile failed to install with "
          "code={}, so component-driven projectiles such as snowballs, eggs, "
          "ender pearls, potions and arrows are entirely unprotected; the "
          "remaining hook points cover only tridents, crossbow fireworks and "
          "the older path. The usual cause is a mismatch between the BDS or "
          "LeviLamina version this host was linked against and the one the "
          "server runs.",
          r1);
    }
    if (r2 != 0 || r3 != 0 || r4 != 0 || r5 != 0) {
      log.warn(
          "[hooks/ProjectileEvent] a secondary hook point failed to install "
          "(codes: {} {} {} {}), so interception is missing on the "
          "corresponding paths: the whole-shot decision for bows and "
          "crossbows, tridents, crossbow fireworks and the older spawner "
          "path",
          r2, r3, r4, r5);
    }
    // This event is served by shootProjectile; failed secondary paths only
    // degrade coverage, as reported above.
    return r1 == 0;
  }();
  return result;
}

HookEventDef gDef{"PlayerSpawnProjectileEvent",
                  [] { return installPlayerSpawnHooks(); }};
HookEventDef &projectileDef() { return gDef; }

[[maybe_unused]] HookEventRegistrar gReg{gDef};
} // namespace

bool refusePlayerSpawnProjectile(::Player &player,
                                 std::string const &projectile,
                                 ::Vec3 const &position, int dimension) {
  if (!projectileDef().live() || launchOwner == &player)
    return false;
  LaunchScope launch(player);
  return refuseLaunch(player, projectile, position, dimension);
}
} // namespace pier::hooks
