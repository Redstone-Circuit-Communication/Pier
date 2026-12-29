/** core/Scheduler.cpp: scheduled tasks. The ownerless legacy slots, the slots
 *  accounted per mod, and the sweep on unload. */
#include <chrono>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include "ll/api/service/Bedrock.h"
#include "ll/api/thread/ServerThreadExecutor.h"
#include "mc/deps/core/utility/NonOwnerPointer.h"
#include "mc/server/ServerInstance.h"
#include "pier/api/shared.h"
#include "sdk/abi.h"

// The server build schedules onto the server thread and the client build onto
// the client thread. Both executors share the same interface, execute and
// executeAfter, inherited from ll::coro::Executor.
#ifdef PIER_BUILD_CLIENT
#include "ll/api/thread/ClientThreadExecutor.h"
#define PIER_THREAD_EXEC ll::thread::ClientThreadExecutor
#else
#define PIER_THREAD_EXEC ll::thread::ServerThreadExecutor
#endif

#include "pier/host/hosted_mod.h"
#include "pier/host/mod_host.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/module.h"

namespace pier::api_impl {
/* Task table accounted per mod
 * A scheduled task is a raw function pointer into a mod DLL. Unloading it
 * before firing would jump into freed memory, so mod-scoped slots register each
 * task in the host table before scheduling it.
 * The executor holds a weak mod reference and ticket, not the callback. Missing
 * tickets or disabled mods are dropped. The timer callback is not retained:
 * releasing its last reference during invocation would destroy the running
 * function; an expired ticket costs one empty wakeup instead.
 */
namespace {
struct PendingTask {
  HostedMod *mod = nullptr; // Identity comparison only, never dereferenced
  PierTaskCb cb = nullptr;
  void *user = nullptr;
  /** Legacy-slot tasks only. Base address of the module holding the
   *  callback. */
  void const *legacyBase = nullptr;
  /** Called with `user` instead of `cb` when the task will not run, while the
   *  mod is still loaded. NULL for the legacy slots and for callers without
   * one. */
  PierReleaseFn release = nullptr;
};

/** Hands `user` back to its mod: the task will not run. Outside the lock, since
 * the release is mod code and may schedule again. */
void releaseTask(PendingTask const &task) {
  if (task.release)
    task.release(task.user);
}

std::mutex gTaskMutex;
std::unordered_map<uint64_t, PendingTask> gPendingTasks;
uint64_t gNextTaskId = 1;

uint64_t registerTask(HostedMod *mod, PierTaskCb cb, void *user,
                      PierReleaseFn release) {
  std::lock_guard lock(gTaskMutex);
  uint64_t id = gNextTaskId++;
  gPendingTasks[id] = PendingTask{mod, cb, user, nullptr, release};
  return id;
}

/** Takes the ticket and fires exactly once, or drops it silently. Runs on the
 *  server or client thread. The lock is released before calling into mod code,
 *  because a mod may well re-enter schedule_* from inside a task. */
void runTask(std::weak_ptr<HostedMod> const &weakMod, uint64_t id) {
  PendingTask task;
  {
    std::lock_guard lock(gTaskMutex);
    auto it = gPendingTasks.find(id);
    if (it == gPendingTasks.end())
      return; // Cleared on unload, or cancelled
    task = it->second;
    gPendingTasks.erase(it);
  }
  auto mod = weakMod.lock();
  if (!mod || mod.get() != task.mod)
    return; // Mod gone: its teardown already released every task it had
  CallbackScope scope{mod.get(), "task"}; // Veto unload during the call
  if (!mod->acceptsCallbacks()) {
    releaseTask(task); // Muted while disabled: the task will not run
    return;
  }
  if (task.cb)
    task.cb(task.user);
}

/*  Recovering ownership for the ownerless legacy slots
 * `schedule` and `schedule_after` carry no mod handle. Left unaccounted, their
 * timers still fire after the mod is unloaded and jump into an unmapped code
 * section. They therefore also go through gPendingTasks with mod set to
 * nullptr, recording the base address of the module holding the callback.
 * Teardown clears by base address, and firing checks once more that the base
 * still belongs to a live mod. */
void const *moduleBaseOfCb(PierTaskCb cb) {
  return hostedModuleOf(reinterpret_cast<void const *>(cb));
}

void runLegacyTask(uint64_t id) {
  PendingTask task;
  {
    std::lock_guard lock(gTaskMutex);
    auto it = gPendingTasks.find(id);
    if (it == gPendingTasks.end())
      return; // Cleared on unload
    task = it->second;
    gPendingTasks.erase(it);
  }
  if (!task.cb)
    return;
  // The base address was resolved at registration. Before firing it is
  // confirmed to still belong to a live mod. A callback belonging to no mod,
  // meaning the host itself or an unknown source, still runs.
  if (task.legacyBase && moduleBaseOfCb(task.cb) != task.legacyBase)
    return;
  task.cb(task.user);
}

void submitLegacy(PierTaskCb cb, void *user, bool delayed, uint64_t delayMs) {
  void const *base = moduleBaseOfCb(cb);
  uint64_t id;
  {
    std::lock_guard lock(gTaskMutex);
    id = gNextTaskId++;
    gPendingTasks[id] = PendingTask{nullptr, cb, user, base};
  }
  auto fire = [id] { runLegacyTask(id); };
  if (delayed) {
    (void)PIER_THREAD_EXEC::getDefault().executeAfter(
        fire, std::chrono::milliseconds(delayMs));
  } else {
    PIER_THREAD_EXEC::getDefault().execute(fire);
  }
}

/** The server queue belongs to one world session. Default tasks use the
 * platform executor. */
uint64_t submit(PierModHandle modHandle, PierTaskCb cb, void *user,
                PierReleaseFn release, bool delayed, uint64_t delayMs,
                ServerInstance *server = nullptr) {
  if (!cb || !modHandle)
    return 0;
  auto *raw = asMod(modHandle);

  // A mod not yet owned by a shared_ptr has an empty weak reference and is
  // refused.
  std::weak_ptr<HostedMod> weakMod = raw->weak_from_this();
  if (weakMod.expired())
    return 0;

  uint64_t id = registerTask(raw, cb, user, release);
  auto fire = [weakMod, id] { runTask(weakMod, id); };

  if (server) {
    ll::thread::ServerThreadExecutor::getDefault().execute(
        [weakMod, id,
         session = Bedrock::NonOwnerPointer<ServerInstance>(*server)] {
          if (session &&
              session.get() == ll::service::getServerInstance().as_ptr()) {
            runTask(weakMod, id);
            return;
          }
          // Another server session: the task never runs, and its user data goes
          // back.
          PendingTask task;
          {
            std::lock_guard lock(gTaskMutex);
            auto it = gPendingTasks.find(id);
            if (it == gPendingTasks.end())
              return;
            task = it->second;
            gPendingTasks.erase(it);
          }
          if (auto mod = weakMod.lock(); mod && mod.get() == task.mod) {
            CallbackScope scope{mod.get(), "task"};
            releaseTask(task);
          }
        });
  } else if (delayed) {
    // Executor::Duration is steady_clock::duration and milliseconds
    // convert implicitly.
    (void)PIER_THREAD_EXEC::getDefault().executeAfter(
        fire, std::chrono::milliseconds(delayMs));
  } else {
    PIER_THREAD_EXEC::getDefault().execute(fire);
  }
  return id;
}

void api_schedule(PierTaskCb cb, void *user) {
  PIER_API_GUARD_BEGIN
  // The ownerless legacy slots, kept for mods compiled before
  // schedule_for existed. They are inherently unsafe across an unload, so
  // such a mod must not declare reload_safe.
  if (!cb)
    return;
  submitLegacy(cb, user, /*delayed=*/false, 0);
  PIER_API_GUARD_END_VOID
}

void api_schedule_after(PierTaskCb cb, void *user, uint64_t delayMs) {
  PIER_API_GUARD_BEGIN
  if (!cb)
    return;
  submitLegacy(cb, user, /*delayed=*/true, delayMs);
  PIER_API_GUARD_END_VOID
}

uint64_t api_schedule_for(PierModHandle mod, PierTaskCb cb, void *user,
                          PierReleaseFn release) {
  PIER_API_GUARD_BEGIN
  return submit(mod, cb, user, release, false, 0);
  PIER_API_GUARD_END
}

uint64_t api_schedule_after_for(PierModHandle mod, PierTaskCb cb, void *user,
                                uint64_t delayMs, PierReleaseFn release) {
  PIER_API_GUARD_BEGIN
  return submit(mod, cb, user, release, true, delayMs);
  PIER_API_GUARD_END
}

uint64_t api_schedule_on_server_for(PierModHandle mod, PierTaskCb cb,
                                    void *user, PierReleaseFn release) {
  PIER_API_GUARD_BEGIN
  auto server = ll::service::getServerInstance();
  return server ? submit(mod, cb, user, release, false, 0, server.as_ptr()) : 0;
  PIER_API_GUARD_END_VAL(0)
}

bool api_schedule_cancel(PierModHandle mod, uint64_t taskId) {
  PIER_API_GUARD_BEGIN
  if (!mod || taskId == 0)
    return false;
  auto *raw = asMod(mod);
  PendingTask task;
  {
    std::lock_guard lock(gTaskMutex);
    auto it = gPendingTasks.find(taskId);
    // Scoped to the caller. A mod may not cancel another mod's task.
    if (it == gPendingTasks.end() || it->second.mod != raw)
      return false;
    task = it->second;
    gPendingTasks.erase(it);
  }
  // The caller is the mod itself, running, so its release can be called here.
  releaseTask(task);
  return true;
  PIER_API_GUARD_END
}

uint32_t api_schedule_pending_count(PierModHandle mod) {
  PIER_API_GUARD_BEGIN
  if (!mod)
    return 0;
  auto *raw = asMod(mod);
  std::lock_guard lock(gTaskMutex);
  uint32_t n = 0;
  for (auto const &[id, task] : gPendingTasks) {
    if (task.mod == raw)
      ++n;
  }
  return n;
  PIER_API_GUARD_END
}

/** Teardown at stage 10, which runs first. Every task left in the table would
 *  call into a dylib about to be unmapped, so all of them are dropped, and the
 *  ones with a release hand their user data back now, while that dylib is still
 *  mapped. */
void teardown(HostedMod *mod) {
  size_t dropped = 0;
  std::vector<PendingTask> released;
  {
    std::lock_guard lock(gTaskMutex);
    void const *base = mod ? mod->lib.handle() : nullptr;
    for (auto it = gPendingTasks.begin(); it != gPendingTasks.end();) {
      bool const mine =
          it->second.mod == mod ||
          (it->second.mod == nullptr && base &&
           (it->second.legacyBase == base ||
            addressOwnedBy(base,
                           reinterpret_cast<void const *>(it->second.cb))));
      if (mine) {
        released.push_back(it->second);
        it = gPendingTasks.erase(it);
        ++dropped;
      } else {
        ++it;
      }
    }
  }
  for (auto const &task : released)
    releaseTask(task);
  if (dropped > 0) {
    hostLogger().warn("[scheduler] {}",
                      pier::trf("api.scheduler.1",
                                mod ? mod->getName() : std::string{"?"},
                                dropped));
  }
}

void fill(PierApi &api) {
  api.schedule = &api_schedule;
  api.schedule_after = &api_schedule_after;
  api.schedule_for = &api_schedule_for;
  api.schedule_on_server_for = &api_schedule_on_server_for;
  api.schedule_after_for = &api_schedule_after_for;
  api.schedule_cancel = &api_schedule_cancel;
  api.schedule_pending_count = &api_schedule_pending_count;
}

[[maybe_unused]] spi::SlotPackReg regSlots{{"scheduler", &fill}};
[[maybe_unused]] spi::TeardownReg regDown{{10, "scheduler", &teardown}};
} // namespace
} // namespace pier::api_impl
