/** DimensionRules.cpp applies behavior rules per dimension.
 * Hooks read the dimension id from BlockSource and consult a sparse rule table;
 * a miss calls origin(), preserving vanilla behavior. Fifteen hook points cover
 * twelve rules, with shared hooks for related actions. EntityCrossCell is
 * implemented in CellConfine.cpp.
 */
#include "pier/dimensions/dim/dimension_rules.h"

#if !defined(__clang__)
#error                                                                         \
    "This file hooks EventCoordinatorPimpl::_processEvent and builds with clang-cl only: cl rejects its declaration (C2491). Configure with: xmake f --toolchain=clang-cl"
#endif

#include <atomic>
#include <cstdint>
#include <mutex>
#include <type_traits>
#include <unordered_map>

#include "ll/api/base/ScopedValue.h"
#include "ll/api/memory/Hook.h"

#include "mc/deps/core/math/IRandom.h"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/ecs/gamerefs_entity/GameRefsEntity.h"
#include "mc/gameplayhandlers/ActorGameplayHandler.h"
#include "mc/gameplayhandlers/CoordinatorResult.h"
#include "mc/legacy/ActorUniqueID.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorCategory.h"
#include "mc/world/actor/ActorDefinitionIdentifier.h"
#include "mc/world/actor/Mob.h"
#include "mc/world/actor/ai/goal/PlaceBlockGoal.h"
#include "mc/world/actor/ai/goal/TakeBlockGoal.h"
#include "mc/world/actor/boss/WitherBoss.h"
#include "mc/world/events/ActorEventListener.h"
#include "mc/world/events/ActorGameplayEvent.h"
#include "mc/world/events/ActorGriefingBlockEvent.h"
#include "mc/world/events/EventCoordinatorPimpl.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Explosion.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/Spawner.h"
#include "mc/world/level/block/FarmBlock.h"
#include "mc/world/level/block/FireBlock.h"
#include "mc/world/level/block/LiquidBlock.h"
#include "mc/world/level/block/actor/PistonBlockActor.h"
#include "mc/world/level/block/block_events/BlockPlaceEvent.h"
#include "mc/world/level/block/block_events/BlockQueuedTickEvent.h"

#include "sdk/abi.h"

#include "pier/dimensions/gen/cell_confine.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"

namespace pier::dimensions {
// The numbering must match the ABI value for value. Writing it twice is
// unavoidable, since this side needs names, but keeping the two in step must
// not rest on a person. The symptom of a mismatch is setting mob spawning off
// and turning off fire spread instead, which shows nothing about the numbering,
// so it is pinned at compile time.
static_assert(static_cast<int>(DimRule::SpawnMonster) ==
              PIER_DIMRULE_SPAWN_MONSTER);
static_assert(static_cast<int>(DimRule::SpawnAnimal) ==
              PIER_DIMRULE_SPAWN_ANIMAL);
static_assert(static_cast<int>(DimRule::SpawnSpawner) ==
              PIER_DIMRULE_SPAWN_SPAWNER);
static_assert(static_cast<int>(DimRule::ExplodeBlocks) ==
              PIER_DIMRULE_EXPLODE_BLOCKS);
static_assert(static_cast<int>(DimRule::FireSpread) ==
              PIER_DIMRULE_FIRE_SPREAD);
static_assert(static_cast<int>(DimRule::MobGriefing) ==
              PIER_DIMRULE_MOB_GRIEFING);
static_assert(static_cast<int>(DimRule::Projectile) == PIER_DIMRULE_PROJECTILE);
static_assert(static_cast<int>(DimRule::PistonPush) ==
              PIER_DIMRULE_PISTON_PUSH);
static_assert(static_cast<int>(DimRule::LiquidFlow) ==
              PIER_DIMRULE_LIQUID_FLOW);
static_assert(static_cast<int>(DimRule::FarmlandDecay) ==
              PIER_DIMRULE_FARMLAND_DECAY);
static_assert(static_cast<int>(DimRule::Ride) == PIER_DIMRULE_RIDE);
static_assert(static_cast<int>(DimRule::PistonCrossCell) ==
              PIER_DIMRULE_PISTON_CROSS_CELL);
static_assert(static_cast<int>(DimRule::EntityCrossCell) ==
              PIER_DIMRULE_ENTITY_CROSS_CELL);
static_assert(kDimRuleCount == PIER_DIMRULE_ENTITY_CROSS_CELL + 1,
              "a rule was appended without updating the count");

namespace {
using ::pier::hostLogger;

/**
 * (dimension id, rule) to allowed. Only entries that were set explicitly.
 * A mutex rather than a lock-free structure. Writes happen when a world is
 * created or loaded, a few dozen times per server, and reads happen on the
 * spawn path, a few hundred times per second. Reads dominate, but their
 * absolute count is small: one spawn already runs a great deal of engine logic
 * and one mutex lock disappears into that noise. Optimizing this starts with a
 * measurement.
 */
std::mutex &rulesMutex() {
  static std::mutex m;
  return m;
}

std::unordered_map<uint64_t, bool> &rules() {
  static std::unordered_map<uint64_t, bool> m;
  return m;
}

constexpr uint64_t key(int dimension, int rule) {
  return (static_cast<uint64_t>(static_cast<uint32_t>(dimension)) << 32) |
         static_cast<uint32_t>(rule);
}

/** Whether the dimension has any rule at all. Without one the hook takes its
 *  fast path. */
std::unordered_map<int, int> &dimCounts() {
  static std::unordered_map<int, int> m;
  return m;
}

/*  Lock-free fast path for the hook bodies
 * Once installed the detours below are global and sit on
 * LiquidBlock::_trySpreadTo, FireBlock::checkBurn, Spawner::spawnMob and
 * Actor::canAddPassenger, which fire thousands of times per tick, so a
 * dimension with no rule at all must answer without taking rulesMutex.
 * Dimensions 0..63 are mirrored into atomics: one bit per dimension with any
 * rule, one byte per (dimension, rule) holding unset, deny or allow. Writers
 * update them under rulesMutex, readers load relaxed and never take the lock.
 * An id of 64 or above keeps the locked path. */
constexpr int kMirroredDims = 64;
std::atomic<uint64_t> gRuleDimBits{0};
std::atomic<bool> gRulesAbove64{false};
// 0 unset, 1 deny, 2 allow
std::atomic<uint8_t> gRuleMirror[kMirroredDims][kDimRuleCount]{};

void mirrorRuleLocked(int dimension, int rule, uint8_t state) {
  if (dimension < 0)
    return;
  if (dimension >= kMirroredDims) {
    gRulesAbove64.store(true, std::memory_order_relaxed);
    return;
  }
  gRuleMirror[dimension][rule].store(state, std::memory_order_relaxed);
  auto it = dimCounts().find(dimension);
  bool const any = it != dimCounts().end() && it->second > 0;
  uint64_t const bit = uint64_t{1} << dimension;
  if (any)
    gRuleDimBits.fetch_or(bit, std::memory_order_relaxed);
  else
    gRuleDimBits.fetch_and(~bit, std::memory_order_relaxed);
}

} // namespace

bool anyRuleFor(int dimension) {
  if (dimension < 0)
    return false;
  if (dimension < kMirroredDims) {
    return (gRuleDimBits.load(std::memory_order_relaxed) >> dimension) & 1u;
  }
  if (!gRulesAbove64.load(std::memory_order_relaxed))
    return false;
  std::lock_guard lock{rulesMutex()};
  auto it = dimCounts().find(dimension);
  return it != dimCounts().end() && it->second > 0;
}

void setDimensionRule(int dimension, int rule, bool allow) {
  if (rule < 0 || rule >= kDimRuleCount) {
    // An out-of-range rule number can only come from a caller bug or from an
    // SDK newer than the host. Ignoring it silently turns "I did set it" into a
    // report with no findable cause.
    hostLogger().error("[dim] {}", pier::trf("dim.dimension_rules.1", dimension,
                                             rule, kDimRuleCount));
    return;
  }
  // Before the table lock: installing suspends the other threads, and one of
  // them may be waiting on that lock inside a hook body.
  registerDimensionRuleHooks();
  std::lock_guard lock{rulesMutex()};
  auto const k = key(dimension, rule);
  auto [it, inserted] = rules().insert_or_assign(k, allow);
  if (inserted)
    dimCounts()[dimension] += 1;
  mirrorRuleLocked(dimension, rule, allow ? 2 : 1);
}

bool getDimensionRule(int dimension, int rule, bool *outAllow) {
  if (rule < 0 || rule >= kDimRuleCount)
    return false;
  if (dimension >= 0 && dimension < kMirroredDims) {
    uint8_t const state =
        gRuleMirror[dimension][rule].load(std::memory_order_relaxed);
    if (state == 0)
      return false;
    if (outAllow)
      *outAllow = (state == 2);
    return true;
  }
  std::lock_guard lock{rulesMutex()};
  auto it = rules().find(key(dimension, rule));
  if (it == rules().end())
    return false;
  if (outAllow)
    *outAllow = it->second;
  return true;
}

void clearDimensionRules(int dimension) {
  std::lock_guard lock{rulesMutex()};
  for (int r = 0; r < kDimRuleCount; ++r)
    rules().erase(key(dimension, r));
  dimCounts().erase(dimension);
  for (int r = 0; r < kDimRuleCount; ++r)
    mirrorRuleLocked(dimension, r, 0);
}
} // namespace pier::dimensions
