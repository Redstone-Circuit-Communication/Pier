/** Profiler.cpp: inclusive server-thread timings across a fixed number of real
 * level ticks. */
#include "ll/api/base/ScopedValue.h"
#include "mc/profile/ProfilerLite.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/level/BedrockSpawner.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/redstone/circuit/CircuitSceneGraph.h"
#include "nlohmann/json.hpp"
#include "pier/hooks/hook_events.h"
#include "pier/host/hosted_mod.h"
#include <atomic>
#include <chrono>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "ll/api/memory/Hook.h"

#include "mc/world/level/BlockTickingQueue.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/Tick.h"
#include "mc/world/level/chunk/LevelChunk.h"
#include "mc/world/level/dimension/Dimension.h"

#include "sdk/abi.h"

#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/str.h"

namespace pier::hooks {
namespace {
using Clock = std::chrono::steady_clock;

struct Bucket {
  uint64_t ns = 0;
  uint64_t calls = 0;

  void add(Clock::duration d) {
    ns += static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(d).count());
    ++calls;
  }

  void reset() { ns = 0, calls = 0; }
};

/** Server thread only, as with every hook state. */
struct ChunkSample {
  Bucket tick, scheduled, random;
  size_t peakScheduled = 0, peakRandom = 0;
};
struct Detail {
  HostedMod *spawnOmissionOwner = nullptr;
  std::vector<uint64_t> tickNs;
  std::map<std::tuple<int, int, int>, size_t> queuePeaks;
  std::map<std::tuple<int, int, int>, ChunkSample> chunks;
  std::map<std::tuple<int, std::string, std::string>, Bucket> actors;
  Bucket spawning, entitySystems, circuitUpdate, blockWork;
};
struct ProfState {
  std::optional<Detail> detail;
  bool hooked = false;
  bool sampling = false;
  bool reportReady = false;
  uint32_t remaining = 0;
  uint32_t window = 0;
  Bucket levelTick, dimTick, redstone, chunkBlocks, blockEntities;
  std::string report;
};

ProfState gProf;
HostedMod *limitOwner = nullptr;
std::atomic<int> tickLimit{-1};
struct ChunkBlockWork {
  bool sawSpawner = false;
  std::optional<Clock::time_point> start;
};
thread_local ChunkBlockWork *chunkBlockWork = nullptr;
bool queueHooked = false;
thread_local bool insideLevel = false;

nlohmann::json timed(Bucket const &b) {
  return {{"ns", b.ns}, {"calls", b.calls}};
}
nlohmann::json detailedReport(Detail const &d) {
  using Json = nlohmann::json;
  Json chunks = Json::array(), actors = Json::array();
  for (auto const &[key, c] : d.chunks) {
    auto [dim, x, z] = key;
    chunks.push_back({{"dim", dim},
                      {"x", x},
                      {"z", z},
                      {"tick", timed(c.tick)},
                      {"scheduled", timed(c.scheduled)},
                      {"random", timed(c.random)},
                      {"peak_scheduled", c.peakScheduled},
                      {"peak_random", c.peakRandom}});
  }
  for (auto const &[key, b] : d.actors) {
    auto const &[dim, type, name] = key;
    actors.push_back({{"dim", dim},
                      {"type_name", type},
                      {"name", name},
                      {"tick", timed(b)}});
  }
  Json peaks = Json::array();
  for (auto const &[key, size] : d.queuePeaks) {
    auto [dim, x, z] = key;
    peaks.push_back({{"dim", dim}, {"x", x}, {"z", z}, {"entries", size}});
  }
  return {{"tick_ns", d.tickNs},
          {"queue_peaks", std::move(peaks)},
          {"chunks", std::move(chunks)},
          {"actors", std::move(actors)},
          {"dimensions", timed(gProf.dimTick)},
          {"redstone", timed(gProf.redstone)},
          {"block_entities", timed(gProf.blockEntities)},
          {"block_work", timed(d.blockWork)},
          {"spawning", timed(d.spawning)},
          {"entity_systems", timed(d.entitySystems)},
          {"circuit_update", timed(d.circuitUpdate)}};
}

std::string bucketSnbt(char const *name, Bucket const &b) {
  return std::string{"\""} + name +
         "\":{\"us\":" + std::to_string(b.ns / 1000) +
         ",\"calls\":" + std::to_string(b.calls) + "}";
}

void finishWindow() {
  auto &st = gProf;
  st.sampling = false;
  st.report = "{\"ticks\":" + std::to_string(st.window) + ",\"buckets\":{" +
              bucketSnbt("level_tick", st.levelTick) + "," +
              bucketSnbt("dimension_tick", st.dimTick) + "," +
              bucketSnbt("redstone", st.redstone) + "," +
              bucketSnbt("chunk_blocks", st.chunkBlocks) + "," +
              bucketSnbt("block_entities", st.blockEntities) + "}}";
  if (st.detail) {
    auto report = nlohmann::json::parse(st.report);
    report["detail"] = detailedReport(*st.detail);
    st.report = report.dump();
    st.detail.reset();
  }
  st.reportReady = true;
}

LL_TYPE_INSTANCE_HOOK(ProfLevelTickHook,
                      // Innermost, inside the Normal-priority TickControl
                      // detour, so one call is one real tick even under warp.
                      ll::memory::HookPriority::Lowest, Level, &Level::$tick,
                      void) {
  if (isClientSide())
    return origin();
  auto &st = gProf;
  if (!st.sampling) {
    origin();
    return;
  }
  ll::ScopedValue scope(insideLevel, true);
  auto t0 = Clock::now();
  origin();
  auto elapsed = Clock::now() - t0;
  st.levelTick.add(elapsed);
  if (st.detail)
    st.detail->tickNs.push_back(
        ProfilerLite::gProfilerLiteInstance().mDebugServerTickTime->count());
  if (st.remaining > 0 && --st.remaining == 0)
    finishWindow();
}

LL_TYPE_INSTANCE_HOOK(ProfDimensionTickHook, ll::memory::HookPriority::Normal,
                      Dimension, &Dimension::$tick, void) {
  auto &st = gProf;
  if (!insideLevel || !st.sampling) {
    origin();
    return;
  }
  auto t0 = Clock::now();
  origin();
  st.dimTick.add(Clock::now() - t0);
}

LL_TYPE_INSTANCE_HOOK(ProfRedstoneTickHook, ll::memory::HookPriority::Normal,
                      Dimension, &Dimension::$tickRedstone, void) {
  auto &st = gProf;
  if (!insideLevel || !st.sampling) {
    origin();
    return;
  }
  auto t0 = Clock::now();
  origin();
  st.redstone.add(Clock::now() - t0);
}

/*
 * LevelChunk::tickBlocks is inlined away in 26.32 and has no symbol to detour.
 * The queue drain it drove is still a real function, and a chunk owns two of
 * them, mTickQueue and mRandomTickQueue, so the bucket sums both across every
 * chunk. That is a narrower measurement than the one this bucket carried
 * before: work the chunk did around the drain is outside it now. The abi.h
 * text for chunk_blocks says so, because a bucket that quietly starts
 * measuring something else is worse than one that reports a smaller number.
 */
LL_TYPE_INSTANCE_HOOK(ProfChunkBlocksHook, ll::memory::HookPriority::Normal,
                      BlockTickingQueue, &BlockTickingQueue::tickPendingTicks,
                      bool, ::BlockSource &region, ::Tick const &until, int max,
                      bool instaTick) {
  auto &st = gProf;
  int const limit = tickLimit.load(std::memory_order_relaxed);
  if (limit >= 0 && !region.getLevel().isClientSide() &&
      (insideLevel ||
       std::this_thread::get_id() == region.getDimension()
                                         .getBlockSourceFromMainChunkSource()
                                         .mOwnerThreadID.get()))
    max = limit;
  if (!insideLevel || !st.sampling) {
    return origin(region, until, max, instaTick);
  }
  if (chunkBlockWork && chunkBlockWork->start) {
    st.detail->blockWork.add(Clock::now() - *chunkBlockWork->start);
    chunkBlockWork->start.reset();
  }
  auto const *owner = mOwningChunk;
  ChunkSample *sample = nullptr;
  bool random = mQueueType == TickingQueueType::Random;
  auto const &queue = mNextTickQueue->mC;
  if (st.detail && !queue.empty()) {
    ChunkPos first{queue.front().mData.pos};
    auto &peak = st.detail->queuePeaks[{
        static_cast<int>(region.getDimensionId()), first.x, first.z}];
    peak = std::max(peak, queue.size());
  }
  if (st.detail && owner) {
    auto pos = owner->mPosition.get();
    sample = &st.detail->chunks[{static_cast<int>(region.getDimensionId()),
                                 pos.x, pos.z}];
    auto &peak = random ? sample->peakRandom : sample->peakScheduled;
    peak = std::max(peak, queue.size());
  }
  auto t0 = Clock::now();
  bool r = origin(region, until, max, instaTick);
  auto elapsed = Clock::now() - t0;
  st.chunkBlocks.add(elapsed);
  if (sample)
    (random ? sample->random : sample->scheduled).add(elapsed);
  return r;
}

LL_TYPE_INSTANCE_HOOK(ProfBlockEntitiesHook, ll::memory::HookPriority::Normal,
                      LevelChunk, &LevelChunk::tickBlockEntities, void,
                      ::BlockSource &region) {
  auto &st = gProf;
  if (!insideLevel || !st.sampling) {
    origin(region);
    return;
  }
  auto t0 = Clock::now();
  origin(region);
  st.blockEntities.add(Clock::now() - t0);
}

/** All five detours or none. A partial set would report buckets that read zero
 *  because nothing timed them, so the ones that did attach are removed again
 * and the next profile_begin retries from scratch. */
bool ensureQueueHook() {
  if (!queueHooked)
    queueHooked = ProfChunkBlocksHook::hook() == 0;
  return queueHooked;
}

bool ensureProfilerHooked() {
  if (gProf.hooked)
    return true;
  int const codes[] = {ProfLevelTickHook::hook(), ProfDimensionTickHook::hook(),
                       ProfRedstoneTickHook::hook(), ensureQueueHook() ? 0 : -1,
                       ProfBlockEntitiesHook::hook()};
  bool ok = true;
  for (int c : codes)
    ok = ok && c == 0;
  if (!ok) {
    hostLogger().error(
        "[profiler] detours failed to install (level {}, dimension {}, "
        "redstone {}, "
        "chunk blocks {}, block entities {}); profile_begin refuses",
        codes[0], codes[1], codes[2], codes[3], codes[4]);
    ProfLevelTickHook::unhook();
    ProfDimensionTickHook::unhook();
    ProfRedstoneTickHook::unhook();
    // The budget control can own the queue hook independently of this sampling
    // window.
    ProfBlockEntitiesHook::unhook();
    return false;
  }
  gProf.hooked = true;
  return true;
}

LL_TYPE_INSTANCE_HOOK(ProfChunkHook, ll::memory::HookPriority::Normal,
                      LevelChunk, &LevelChunk::tickImpl, void,
                      BlockSource &region, Tick const &tick,
                      std::function<void()> spawn) {
  if (!insideLevel || !gProf.detail)
    return origin(region, tick, std::move(spawn));
  auto pos = mPosition.get();
  auto dim = static_cast<int>(region.getDimensionId());
  ChunkBlockWork work;
  ll::ScopedValue scope(chunkBlockWork, &work);
  auto start = Clock::now();
  origin(region, tick, std::move(spawn));
  gProf.detail->chunks[{dim, pos.x, pos.z}].tick.add(Clock::now() - start);
}
LL_TYPE_INSTANCE_HOOK(ProfActorHook, ll::memory::HookPriority::Normal, Actor,
                      &Actor::tick, bool, BlockSource &region) {
  if (!insideLevel || !gProf.detail)
    return origin(region);
  auto start = Clock::now();
  auto result = origin(region);
  auto elapsed = Clock::now() - start;
  gProf.detail
      ->actors[{static_cast<int>(getDimensionId()), getTypeName(),
                getNameTag()}]
      .add(elapsed);
  return result;
}
LL_TYPE_INSTANCE_HOOK(ProfSpawnHook, ll::memory::HookPriority::Normal,
                      BedrockSpawner, &BedrockSpawner::$tick, void,
                      BlockSource &region, LevelChunkVolumeData const &volume,
                      ChunkPos const pos) {
  if (!insideLevel || !gProf.detail)
    return origin(region, volume, pos);
  bool first =
      chunkBlockWork && !std::exchange(chunkBlockWork->sawSpawner, true);
  auto start = Clock::now();
  if (first && gProf.detail->spawnOmissionOwner) {
    chunkBlockWork->start = start;
    return;
  }
  origin(region, volume, pos);
  auto end = Clock::now();
  gProf.detail->spawning.add(end - start);
  if (first)
    chunkBlockWork->start = end;
}
LL_TYPE_INSTANCE_HOOK(ProfSystemsHook, ll::memory::HookPriority::Normal, Level,
                      &Level::$tickEntitySystems, void) {
  if (!insideLevel || !gProf.detail)
    return origin();
  auto start = Clock::now();
  origin();
  gProf.detail->entitySystems.add(Clock::now() - start);
}
LL_TYPE_INSTANCE_HOOK(ProfCircuitHook, ll::memory::HookPriority::Normal,
                      CircuitSceneGraph, &CircuitSceneGraph::update, void,
                      BlockSource *region) {
  if (!insideLevel || !gProf.detail)
    return origin(region);
  auto start = Clock::now();
  origin(region);
  gProf.detail->circuitUpdate.add(Clock::now() - start);
}

bool ensureDetailHooks() {
  return installHookSet<ProfChunkHook, ProfActorHook, ProfSpawnHook,
                        ProfSystemsHook, ProfCircuitHook>();
}

bool api_profile_begin(uint32_t ticks) {
  PIER_API_GUARD_BEGIN
  auto &st = gProf;
  if (ticks == 0 || ticks > 12000)
    return false; // Cap: ten minutes at 20 TPS
  if (st.sampling)
    return false; // One window at a time
  if (!ensureProfilerHooked())
    return false;
  st.levelTick.reset();
  st.dimTick.reset();
  st.redstone.reset();
  st.chunkBlocks.reset();
  st.blockEntities.reset();
  st.reportReady = false;
  st.report.clear();
  st.window = ticks;
  st.remaining = ticks;
  st.sampling = true;
  return true;
  PIER_API_GUARD_END
}

bool startDetailed(uint32_t ticks, HostedMod *spawnOmissionOwner) {
  if (ticks == 0 || ticks > 12000 || gProf.sampling || !ensureDetailHooks())
    return false;
  if (!api_profile_begin(ticks))
    return false;
  gProf.detail.emplace().spawnOmissionOwner = spawnOmissionOwner;
  return true;
}

bool api_profile_begin_detailed(uint32_t ticks) {
  PIER_API_GUARD_BEGIN
  return startDetailed(ticks, nullptr);
  PIER_API_GUARD_END
}

bool api_profile_begin_detailed_with(PierModHandle mod, uint32_t ticks,
                                     bool omitFirstChunkSpawn) {
  PIER_API_GUARD_BEGIN
  auto *owner = asMod(mod);
  return owner && startDetailed(ticks, omitFirstChunkSpawn ? owner : nullptr);
  PIER_API_GUARD_END
}

bool api_set_block_tick_limit(PierModHandle mod, int32_t limit) {
  PIER_API_GUARD_BEGIN
  auto *owner = asMod(mod);
  if (!owner || limit < -1 || (limitOwner && limitOwner != owner))
    return false;
  if (limit >= 0 && !ensureQueueHook())
    return false;
  limitOwner = limit < 0 ? nullptr : owner;
  tickLimit = limit;
  return true;
  PIER_API_GUARD_END
}
void teardown(HostedMod *owner) {
  if (gProf.detail && gProf.detail->spawnOmissionOwner == owner)
    gProf.detail->spawnOmissionOwner = nullptr;
  if (limitOwner == owner) {
    limitOwner = nullptr;
    tickLimit = -1;
  }
}
[[maybe_unused]] spi::TeardownReg cleanup{{35, "block-tick-limit", &teardown}};

bool api_profile_take(void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto &st = gProf;
  if (!st.reportReady)
    return false;
  auto report = std::move(st.report);
  st.reportReady = false;
  sink(ctx, ps(report));
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.profile_begin = &api_profile_begin;
  api.profile_begin_detailed = &api_profile_begin_detailed;
  api.profile_begin_detailed_with = &api_profile_begin_detailed_with;
  api.set_block_tick_limit = &api_set_block_tick_limit;
  api.profile_take = &api_profile_take;
}

[[maybe_unused]] spi::SlotPackReg reg{{"profiler", &fill}};
} // namespace
} // namespace pier::hooks
