/** Owns engine callbacks until release or mod teardown. */
#include "EngineAccess.h"
#include "ll/api/service/Bedrock.h"
#include "ll/api/service/TargetedBedrock.h"
#include "ll/api/thread/ServerThreadExecutor.h"
#include "mc/server/ServerInstance.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include <array>
#include <atomic>
#include <limits>
#include <mutex>

namespace pier::hooks::engine {
namespace {
constexpr int32_t kLastPoint = PIER_ENGINE_LOCATOR_BAR;
std::array<std::atomic<Subscription>, kLastPoint + 1> bindings;
std::atomic<uint32_t> active{};
std::mutex changes;
uint64_t lastId{};

bool install(int32_t point) {
  switch (point) {
  case PIER_ENGINE_PUSH:
  case PIER_ENGINE_VISIBILITY:
  case PIER_ENGINE_CIRCUIT:
  case PIER_ENGINE_NETWORKING:
  case PIER_ENGINE_FRAME:
    return installSimulation(point);
  case PIER_ENGINE_CHUNK_CHOICE:
  case PIER_ENGINE_RANDOM_TICKS:
  case PIER_ENGINE_PUBLISHER:
    return installChunks(point);
  case PIER_ENGINE_PLAYERS:
  case PIER_ENGINE_RECIPIENTS:
    return installPlayers(point);
  default:
    return installLocator(point);
  }
}
uint64_t api_engine_listen(PierModHandle mod, int32_t point, PierEngineCb cb,
                           void *user) {
  PIER_API_GUARD_BEGIN
  if (!mod || !cb || point < 1 || point > kLastPoint)
    return 0;
  std::lock_guard lock(changes);
  if (bindings[point].load() ||
      lastId == std::numeric_limits<uint64_t>::max() || !install(point))
    return 0;
  auto binding = std::make_shared<Binding>(asMod(mod)->shared_from_this(), cb,
                                           user, ++lastId);
  bindings[point].store(binding);
  active.fetch_or(1u << point, std::memory_order_release);
  return binding->id;
  PIER_API_GUARD_END
}
void release(int point, uint64_t id) {
  active.fetch_and(~(1u << point), std::memory_order_release);
  bindings[point].store(nullptr);
  if (point == PIER_ENGINE_PUBLISHER || point == PIER_ENGINE_LOCATOR) {
    auto cleanup = [point, id] {
      if (point == PIER_ENGINE_PUBLISHER)
        releasePublisher(id);
      else
        releaseLocator(id);
    };
    auto server = ll::service::getServerInstance();
    if (server &&
        server->mServerInstanceThread->get_id() == std::this_thread::get_id())
      cleanup();
    else if (server)
      ll::thread::ServerThreadExecutor::getDefault().execute(cleanup);
  }
}
bool api_engine_unlisten(PierModHandle mod, uint64_t id) {
  PIER_API_GUARD_BEGIN
  std::lock_guard lock(changes);
  for (int i = 1; i <= kLastPoint; ++i) {
    auto binding = bindings[i].load();
    if (binding && binding->owner.get() == mod && binding->id == id) {
      release(i, id);
      return true;
    }
  }
  return false;
  PIER_API_GUARD_END
}
void teardown(HostedMod *owner) {
  std::lock_guard lock(changes);
  for (int i = 1; i <= kLastPoint; ++i) {
    auto binding = bindings[i].load();
    if (binding && binding->owner.get() == owner)
      release(i, binding->id);
  }
}
void fill(PierApi &api) {
  api.engine_listen = &api_engine_listen;
  api.engine_unlisten = &api_engine_unlisten;
}
[[maybe_unused]] spi::SlotPackReg slots{{"engine-interception", &fill}};
[[maybe_unused]] spi::TeardownReg
    cleanup{{35, "engine-interception", &teardown}};
} // namespace
Subscription listener(int32_t point) {
  if (!(active.load(std::memory_order_acquire) & (1u << point)))
    return {};
  return bindings[point].load();
}
bool notify(Subscription const &binding, void const *input, void *decision) {
  if (!binding)
    return false;
  CallbackScope scope{binding->owner.get(), "engine callback"};
  if (scope.revoked() || !binding->owner->acceptsCallbacks())
    return false;
  try {
    binding->callback(binding->user, input, decision);
    return true;
  } catch (...) {
    ll::error_utils::printCurrentException(binding->owner->getLogger());
    return false;
  }
}
} // namespace pier::hooks::engine
