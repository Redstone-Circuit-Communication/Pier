/** dim/DimensionSuspend.cpp: suspending a custom dimension.
 *
 * A suspended dimension is not ticked. The hooks on Dimension::tick and
 * Dimension::tickRedstone return before the engine runs them, so nothing in it
 * moves, grows, spawns or computes a circuit. The first skipped tick hands the
 * chunks nobody holds to the chunk garbage collector. The dimension object, its
 * saved data and its id stay: resuming is clearing the flag.
 *
 * Each suspension belongs to the mod that set it and is lifted when that mod
 * unloads, so a world manager that crashed out cannot leave a world frozen.
 * The hooks are installed on the first suspension and stay: an empty table is
 * one relaxed load per tick per dimension. */
#include "pier/dimensions/dim/dimension_suspend.h"

#include <atomic>
#include <cstdint>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

#include "ll/api/memory/Hook.h"

#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/dimension/DimensionType.h"

#include "pier/dimensions/dim/custom_dimension_config.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/log.h"

namespace pier::dimensions {
namespace {
std::mutex gMutex;
/** Dimension id -> the mod that suspended it. */
std::unordered_map<int, HostedMod *> gHolders;
/** Suspended dimensions whose chunks have not been handed to the collector yet.
 */
std::unordered_set<int> gUnflushed;
/** Whether any dimension is suspended, so a tick with none takes no lock. */
std::atomic<bool> gAny{false};
bool gHooked = false;

/** Whether `dim` is suspended, and whether this is its first skipped tick. */
bool skip(int dim, bool &flush) {
  if (!gAny.load(std::memory_order_acquire))
    return false;
  std::lock_guard lock{gMutex};
  if (!gHolders.contains(dim))
    return false;
  flush = gUnflushed.erase(dim) != 0;
  return true;
}

LL_TYPE_INSTANCE_HOOK(SuspendTickHook, ll::memory::HookPriority::Normal,
                      Dimension, &Dimension::$tick, void) {
  bool flush = false;
  if (!skip(static_cast<int>(this->getDimensionId()), flush))
    return origin();
  if (flush)
    this->$flushLevelChunkGarbageCollector();
}

LL_TYPE_INSTANCE_HOOK(SuspendRedstoneHook, ll::memory::HookPriority::Normal,
                      Dimension, &Dimension::$tickRedstone, void) {
  bool flush = false;
  if (!skip(static_cast<int>(this->getDimensionId()), flush))
    origin();
}

bool customDimension(int dim) {
  for (auto const &[name, info] :
       CustomDimensionConfig::getConfig().dimensionList) {
    (void)name;
    if (info.dimId == dim)
      return true;
  }
  return false;
}

/** Installs both hooks or neither: a dimension whose circuits still run while
 *  everything else stands still is neither suspended nor running. */
bool installHooks() {
  if (gHooked)
    return true;
  int const tick = SuspendTickHook::hook();
  int const redstone = SuspendRedstoneHook::hook();
  if (tick == 0 && redstone == 0) {
    gHooked = true;
    return true;
  }
  if (tick == 0)
    SuspendTickHook::unhook();
  if (redstone == 0)
    SuspendRedstoneHook::unhook();
  hostLogger().error(
      "[dim] suspending dimensions is unavailable: hooking "
      "Dimension::tick answered {} and Dimension::tickRedstone {}",
      tick, redstone);
  return false;
}

void refreshAny() { gAny.store(!gHolders.empty(), std::memory_order_release); }

void releaseHolder(HostedMod *owner) {
  if (!owner)
    return;
  std::lock_guard lock{gMutex};
  std::erase_if(gHolders,
                [owner](auto const &item) { return item.second == owner; });
  refreshAny();
}
} // namespace

bool setDimensionSuspended(PierModHandle mod, std::int32_t dim,
                           bool suspended) {
  auto *owner = asMod(mod);
  if (!owner || owner->unloading.load() || !customDimension(dim))
    return false;
  std::lock_guard lock{gMutex};
  auto const held = gHolders.find(dim);
  if (held != gHolders.end() && held->second != owner)
    return false;
  if (!suspended) {
    if (held != gHolders.end())
      gHolders.erase(held);
    gUnflushed.erase(dim);
    refreshAny();
    return true;
  }
  if (!installHooks())
    return false;
  gHolders[dim] = owner;
  gUnflushed.insert(dim);
  refreshAny();
  return true;
}

std::int32_t dimensionSuspended(std::int32_t dim) {
  if (!customDimension(dim))
    return -1;
  std::lock_guard lock{gMutex};
  return gHolders.contains(dim) ? 1 : 0;
}

[[maybe_unused]] spi::TeardownReg
    suspendTeardown{{36, "dimension-suspend", &releaseHolder}};
} // namespace pier::dimensions
