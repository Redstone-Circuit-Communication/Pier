/** Owns reversible chunk cache and async scheduler overrides on a dedicated
 * server. */
#include "EngineImage.h"
#include "ll/api/memory/Memory.h"
#include "mc/deps/core/minecraft/threading/MinecraftWorkerPool.h"
#include "mc/deps/core/threading/WorkerPool.h"
#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include <cmath>
#include <cstring>
#include <mutex>

namespace pier::hooks::engine {
namespace {
using namespace ll::literals;
struct Limits {
  uint32_t blending, existence;
  bool operator==(Limits const &) const = default;
};
struct CacheSites {
  std::byte *blend, *exists;
};
CacheSites const &sites() {
  static CacheSites const result = [] {
    auto *b = uniqueInstruction("48 81 7E ?? 10 27 00 00 0F 82"_sig);
    auto *e = uniqueInstruction("49 81 BD ?? ?? ?? ?? 30 75 00 00 0F 82"_sig);
    return CacheSites{b ? b + 4 : nullptr, e ? e + 7 : nullptr};
  }();
  return result;
}
Limits readLimits(CacheSites const &s) {
  Limits value{};
  std::memcpy(&value.blending, s.blend, sizeof(uint32_t));
  std::memcpy(&value.existence, s.exists, sizeof(uint32_t));
  return value;
}
void writeLimit(std::byte *target, uint32_t value) {
  ll::memory::modify(target, sizeof(value), [&] {
    std::memcpy(target, &value, sizeof(value));
    FlushInstructionCache(GetCurrentProcess(), target, sizeof(value));
  });
}
std::recursive_mutex settingsMutex;
HostedMod *cacheOwner{}, *workerOwner{};
Limits original{}, applied{};
Bedrock::NonOwnerPointer<WorkerPool> ownedPool;
float originalWait{}, appliedWait{};
bool api_chunk_cache_limits(uint32_t *blending, uint32_t *existence) {
  PIER_API_GUARD_BEGIN
  std::lock_guard lock(settingsMutex);
  auto const &s = sites();
  if (!blending || !existence || !s.blend || !s.exists)
    return false;
  auto current = readLimits(s);
  *blending = current.blending;
  *existence = current.existence;
  return true;
  PIER_API_GUARD_END
}
bool api_chunk_cache_override(PierModHandle mod, uint32_t blending,
                              uint32_t existence, bool restore) {
  PIER_API_GUARD_BEGIN
  std::lock_guard lock(settingsMutex);
  if (!mod || (restore ? cacheOwner != mod : cacheOwner != nullptr))
    return false;
  auto const &s = sites();
  if (!s.blend || !s.exists)
    return false;
  auto before = readLimits(s);
  if (cacheOwner && before != applied)
    return false;
  Limits next = restore ? original : Limits{blending, existence};
  if (!next.blending || !next.existence || next.blending > INT32_MAX ||
      next.existence > INT32_MAX)
    return false;
  writeLimit(s.blend, next.blending);
  try {
    writeLimit(s.exists, next.existence);
  } catch (...) {
    writeLimit(s.blend, before.blending);
    throw;
  }
  if (!cacheOwner)
    original = before;
  cacheOwner = restore ? nullptr : asMod(mod);
  applied = next;
  return true;
  PIER_API_GUARD_END
}
bool api_worker_backlog(float *seconds) {
  PIER_API_GUARD_BEGIN
  std::lock_guard lock(settingsMutex);
  auto *pool = MinecraftWorkerPool::ASYNC().get();
  if (!pool || !seconds)
    return false;
  *seconds = pool->mMinBacklogDurationSeconds;
  return true;
  PIER_API_GUARD_END
}
bool api_worker_backlog_override(PierModHandle mod, float seconds,
                                 bool restore) {
  PIER_API_GUARD_BEGIN
  std::lock_guard lock(settingsMutex);
  auto &pool = MinecraftWorkerPool::ASYNC();
  if (!mod || !pool || (restore ? workerOwner != mod : workerOwner != nullptr))
    return false;
  if (!restore && (!std::isfinite(seconds) || seconds < 0))
    return false;
  float before = pool->mMinBacklogDurationSeconds;
  if (workerOwner && (ownedPool.get() != pool.get() || before != appliedWait))
    return false;
  float next = restore ? originalWait : seconds;
  ll::memory::modify(pool->mMinBacklogDurationSeconds,
                     [&](float &value) { value = next; });
  if (!workerOwner) {
    originalWait = before;
    ownedPool = pool;
  }
  workerOwner = restore ? nullptr : asMod(mod);
  appliedWait = next;
  return true;
  PIER_API_GUARD_END
}
void teardown(HostedMod *mod) {
  std::lock_guard lock(settingsMutex);
  if (mod == cacheOwner && !api_chunk_cache_override(mod, 0, 0, true)) {
    hostLogger().error("[engine] cache limits changed outside their owner; "
                       "inspect them before setting another override");
    cacheOwner = nullptr;
  }
  if (mod == workerOwner && !api_worker_backlog_override(mod, 0, true)) {
    hostLogger().error("[engine] the pool or backlog changed outside its "
                       "owner; inspect it before setting another override");
    workerOwner = nullptr;
  }
}
void fill(PierApi &api) {
  api.chunk_cache_limits = &api_chunk_cache_limits;
  api.chunk_cache_override = &api_chunk_cache_override;
  api.worker_backlog = &api_worker_backlog;
  api.worker_backlog_override = &api_worker_backlog_override;
}
[[maybe_unused]] spi::SlotPackReg slots{{"engine-settings", &fill}};
[[maybe_unused]] spi::TeardownReg cleanup{{35, "engine-settings", &teardown}};
} // namespace
} // namespace pier::hooks::engine
