/** Dispatch for optional interception of synchronous engine operations. */
#pragma once
#include "ll/api/memory/Hook.h"
#include "pier/host/hosted_mod.h"
#include "sdk/abi.h"
#include <memory>

namespace pier::hooks::engine {
struct Binding {
  std::shared_ptr<HostedMod> owner;
  PierEngineCb callback;
  void *user;
  uint64_t id;
};
using Subscription = std::shared_ptr<Binding const>;
Subscription listener(int32_t point);
bool notify(Subscription const &binding, void const *input,
            void *decision = nullptr);
bool installSimulation(int32_t point);
bool installChunks(int32_t point);
bool installPlayers(int32_t point);
bool installLocator(int32_t point);
void releasePublisher(uint64_t id);
void releaseLocator(uint64_t id);
} // namespace pier::hooks::engine
