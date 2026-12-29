/** Tracks server simulation ticks and wall frames across freeze and warp.
 * The outer detour measures frame time. The inner detour counts completed ticks
 * and notifies subscribers after the engine and its per-tick profiler return.
 */
#include <array>
#include <chrono>
#include <cstdint>

#include "ll/api/memory/Hook.h"
#include "mc/profile/ProfilerLite.h"

#include "mc/world/level/Level.h"
#include "mc/world/level/Tick.h"

#include "sdk/abi.h"

#include "pier/hooks/hook_events.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/snbt.h"

namespace pier::hooks {
namespace {
using Clock = std::chrono::steady_clock;

/** One frame: how many ticks really ran, how long they took, and the wall time
 *  since the frame before. */
struct Frame {
  uint32_t ticks = 0;
  uint64_t busyNs = 0;
  uint64_t wallNs = 0;
};

/** A minute of frames at 20 Hz. The window a caller asks for is clipped to it.
 */
constexpr size_t kCapacity = 1200;
constexpr int32_t kMaxWindowSeconds = 60;

struct TickStatsState {
  bool primed = false; // The first frame has no predecessor to measure against
  Clock::time_point lastFrameStart{};
  uint32_t innerTicks = 0; // Counted by the innermost detour during one frame
  std::array<Frame, kCapacity> ring{};
  size_t head = 0;  // Next write position
  size_t count = 0; // Frames recorded, up to kCapacity
};

TickStatsState gStats;

void pushFrame(Frame f) {
  auto &st = gStats;
  st.ring[st.head] = f;
  st.head = (st.head + 1) % kCapacity;
  if (st.count < kCapacity)
    ++st.count;
}

/** Sums the newest frames that fit into `windowSeconds` of wall time. Returns
 *  the number of frames included, which is 0 when nothing was sampled yet. */
size_t sumWindow(int32_t windowSeconds, uint64_t &ticks, uint64_t &busyNs,
                 uint64_t &wallNs) {
  ticks = busyNs = wallNs = 0;
  auto &st = gStats;
  if (windowSeconds < 1)
    windowSeconds = 1;
  if (windowSeconds > kMaxWindowSeconds)
    windowSeconds = kMaxWindowSeconds;
  uint64_t const limitNs =
      static_cast<uint64_t>(windowSeconds) * 1'000'000'000ull;
  size_t used = 0;
  for (size_t i = 0; i < st.count; ++i) {
    // Newest first. head points past the newest entry.
    size_t const idx = (st.head + kCapacity - 1 - i) % kCapacity;
    Frame const &f = st.ring[idx];
    if (used > 0 && wallNs + f.wallNs > limitNs)
      break;
    ticks += f.ticks;
    busyNs += f.busyNs;
    wallNs += f.wallNs;
    ++used;
  }
  return used;
}

extern HookEventDef serverLevelTickEnd;

// Tick control wraps this detour. The per-tick profiler runs inside it.
LL_TYPE_INSTANCE_HOOK(TickStatsInnerHook, ll::memory::HookPriority::Low,
                      Level, &Level::$tick, void) {
  if (isClientSide())
    return origin();
  origin();
  ++gStats.innerTicks;
  if (serverLevelTickEnd.live())
    dispatchHookEvent(serverLevelTickEnd, "{tick:" + snbtNum(getCurrentTick().tickID) + "L}");
}

/** Outermost: one entry per frame, wrapping the profiler and the tick control.
 */
LL_TYPE_INSTANCE_HOOK(TickStatsOuterHook, ll::memory::HookPriority::Highest,
                      Level, &Level::$tick, void) {
  if (isClientSide())
    return origin();
  auto &st = gStats;
  auto const t0 = Clock::now();
  uint64_t wall = 0;
  if (st.primed) {
    wall = static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(t0 -
                                                             st.lastFrameStart)
            .count());
  }
  st.lastFrameStart = t0;
  st.innerTicks = 0;
  origin();
  auto const t1 = Clock::now();
  uint64_t const busy = static_cast<uint64_t>(
      std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count());
  if (st.primed)
    pushFrame(Frame{st.innerTicks, busy, wall});
  st.primed = true;
}

HookEventDef serverLevelTickEnd{
    "ServerLevelTickEndEvent", installHookSet<TickStatsOuterHook, TickStatsInnerHook>};
[[maybe_unused]] HookEventRegistrar tickEndRegistration{serverLevelTickEnd};

void startTickStats() {
  if (!serverLevelTickEnd.install())
    hostLogger().error("[tick-stats] could not attach the Level::$tick detours");
}

double api_get_tps(int32_t windowSeconds) {
  PIER_API_GUARD_BEGIN
  uint64_t ticks = 0, busy = 0, wall = 0;
  if (sumWindow(windowSeconds, ticks, busy, wall) == 0 || wall == 0)
    return -1.0;
  (void)busy;
  return static_cast<double>(ticks) * 1e9 / static_cast<double>(wall);
  PIER_API_GUARD_END_VAL(-1.0)
}

double api_get_mspt(int32_t windowSeconds) {
  PIER_API_GUARD_BEGIN
  uint64_t ticks = 0, busy = 0, wall = 0;
  if (sumWindow(windowSeconds, ticks, busy, wall) == 0 || ticks == 0)
    return -1.0;
  (void)wall;
  return static_cast<double>(busy) / 1e6 / static_cast<double>(ticks);
  PIER_API_GUARD_END_VAL(-1.0)
}

uint64_t api_last_server_tick_ns() {
  PIER_API_GUARD_BEGIN
  return ProfilerLite::gProfilerLiteInstance().mDebugServerTickTime->count();
  PIER_API_GUARD_END_VAL(0)
}

void fill(PierApi &api) {
  api.last_server_tick_ns=&api_last_server_tick_ns;
  api.get_tps = &api_get_tps;
  api.get_mspt = &api_get_mspt;
}

[[maybe_unused]] spi::SlotPackReg reg{{"tick-stats", &fill}};
// Stage 40: after the dimensions package has read its config and before the
// money trampoline at 100. The hook only needs the Level symbol, which is
// resolved at hook() time, so any stage works; a low one means history starts
// early.
[[maybe_unused]] spi::BootstrapReg boot{{40, "tick-stats", &startTickStats}};
} // namespace
} // namespace pier::hooks
