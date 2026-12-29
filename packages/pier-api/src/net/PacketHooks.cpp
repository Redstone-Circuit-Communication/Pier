/** net/PacketHooks.cpp: the subscriptions to packets and connections, and the
 * ABI slots that add and remove them. The detours that read them are in
 * PacketDispatch.cpp, which also states how a packet travels to a subscriber.
 */
#ifndef PIER_BUILD_CLIENT

#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "ll/api/memory/Hook.h"
#include "ll/api/service/Bedrock.h"
#include "ll/api/utils/ErrorUtils.h"

#include "mc/deps/certificates/WebKey.h"
#include "mc/deps/ecs/gamerefs_entity/EntityContext.h"
#include "mc/deps/ecs/gamerefs_entity/GameRefsEntity.h"
#include "mc/deps/game_refs/WeakRef.h"
#include "mc/entity/components/UserEntityIdentifierComponent.h"
#include "mc/gameplayhandlers/CoordinatorResult.h"
#include "mc/gameplayhandlers/GameplayHandlerResult.h"
#include "mc/gameplayhandlers/HandlerResult.h"
#include "mc/network/NetworkIdentifier.h"
#include "mc/network/NetworkPeer.h"
#include "mc/network/NetworkSystem.h"
#include "mc/network/Packet.h"
#include "mc/scripting/event_handlers/ScriptServerNetworkEventHandler.h"
#include "mc/world/events/IncomingPacketEvent.h"

#include "sdk/abi.h"

#include "pier/host/hosted_mod.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/str.h"

#include "packet_subs.h"

namespace pier::api_impl::packets {

using PacketSubs = std::vector<std::shared_ptr<PacketSub>>;
using ConnSubs = std::vector<std::shared_ptr<ConnSub>>;

std::shared_mutex &registryLock() {
  static std::shared_mutex m;
  return m;
}

PacketSubs &packetSubs() {
  static PacketSubs v;
  return v;
}

ConnSubs &connSubs() {
  static ConnSubs v;
  return v;
}

/**
 * The gate on the hot path. Read without a lock: a stale `false` misses one
 * packet on the tick a subscriber appears, and a stale `true` costs one empty
 * snapshot. Neither is worth a lock on every packet.
 */
std::atomic<bool> gInboundLive{false};
std::atomic<bool> gOutboundLive{false};
std::atomic<bool> gConnLive{false};

/**
 * The union of every subscriber's id set, per direction, read lock-free on the
 * hot path. A packet whose id no subscriber wants is passed through before any
 * lock, snapshot or address lookup. The same staleness argument as the gates
 * applies: one packet may be missed or one empty snapshot taken on the tick a
 * subscription changes.
 */
std::array<std::atomic<uint64_t>, 16> gInboundIds{};
std::array<std::atomic<uint64_t>, 16> gOutboundIds{};

bool anyoneWants(int32_t direction, int32_t packetId) noexcept {
  if (packetId < 0 || packetId >= 1024)
    return false;
  auto const &words =
      direction == PIER_PKT_INBOUND ? gInboundIds : gOutboundIds;
  uint64_t const w =
      words[static_cast<size_t>(packetId) >> 6].load(std::memory_order_relaxed);
  return (w >> (packetId & 63)) & 1u;
}

void refreshGatesLocked() {
  bool in = false;
  bool out = false;
  IdSet inIds, outIds;
  for (auto const &s : packetSubs()) {
    if (s->dirMask & PIER_PKT_MASK_INBOUND) {
      in = true;
      for (size_t i = 0; i < inIds.words.size(); ++i)
        inIds.words[i] |= s->ids.words[i];
    }
    if (s->dirMask & PIER_PKT_MASK_OUTBOUND) {
      out = true;
      for (size_t i = 0; i < outIds.words.size(); ++i)
        outIds.words[i] |= s->ids.words[i];
    }
  }
  for (size_t i = 0; i < 16; ++i) {
    gInboundIds[i].store(inIds.words[i], std::memory_order_relaxed);
    gOutboundIds[i].store(outIds.words[i], std::memory_order_relaxed);
  }
  gInboundLive.store(in, std::memory_order_relaxed);
  gOutboundLive.store(out, std::memory_order_relaxed);
  gConnLive.store(!connSubs().empty(), std::memory_order_relaxed);
}

bool inboundLive() noexcept {
  return gInboundLive.load(std::memory_order_relaxed);
}
bool outboundLive() noexcept {
  return gOutboundLive.load(std::memory_order_relaxed);
}
bool connLive() noexcept { return gConnLive.load(std::memory_order_relaxed); }

} // namespace pier::api_impl::packets

namespace pier::api_impl {
namespace {
using namespace packets;

/*  ABI entry points  */

/** The owner of a new subscription: the mod, and a weak reference that outlives
 *  its unload. False for a mod not yet owned by a shared_ptr, refused as in
 * Bus. */
bool ownerOf(PierModHandle mod, HostedMod *&raw,
             std::weak_ptr<HostedMod> &owner) {
  raw = asMod(mod);
  if (!raw)
    return true;
  owner = raw->weak_from_this();
  return !owner.expired();
}

/** Adds a packet or connection subscription and installs the detours on first
 * use. */
template <class Sub>
PierPacketHookHandle addSub(std::vector<std::shared_ptr<Sub>> &subs,
                            std::shared_ptr<Sub> sub) {
  Sub *raw = sub.get();
  {
    std::unique_lock<std::shared_mutex> g{registryLock()};
    subs.push_back(std::move(sub));
    refreshGatesLocked();
  }
  ensureInstalled();
  return static_cast<PierPacketHookHandle>(raw);
}

/** Removes a subscription of `mod`; a mod may only remove its own. */
template <class Sub>
bool removeSub(std::vector<std::shared_ptr<Sub>> &subs, PierModHandle mod,
               PierPacketHookHandle handle) {
  auto *target = static_cast<Sub *>(handle);
  std::unique_lock<std::shared_mutex> g{registryLock()};
  for (auto it = subs.begin(); it != subs.end(); ++it) {
    if (it->get() != target)
      continue;
    if ((*it)->mod != asMod(mod))
      return false;
    subs.erase(it);
    refreshGatesLocked();
    return true;
  }
  return false;
}

PierPacketHookHandle registerPacketSub(PierModHandle mod, int32_t dirMask,
                                       IdSet ids, PierPacketCb cb, void *user) {
  // A zero mask registers something that can never fire. It is refused
  // rather than answered with a handle that does nothing.
  if ((dirMask & (PIER_PKT_MASK_INBOUND | PIER_PKT_MASK_OUTBOUND)) == 0)
    return nullptr;
  HostedMod *raw = nullptr;
  std::weak_ptr<HostedMod> owner;
  if (!ownerOf(mod, raw, owner))
    return nullptr;
  return addSub(packetSubs(),
                std::make_shared<PacketSub>(
                    PacketSub{raw, std::move(owner), dirMask, ids, cb, user}));
}

PierPacketHookHandle api_packet_hook_register(PierModHandle mod,
                                              int32_t dirMask, PierPacketCb cb,
                                              void *user) {
  PIER_API_GUARD_BEGIN
  // The legacy shape: every id, which is one callback per packet in that
  // direction. A caller that knows its ids uses packet_hook_register_ids.
  IdSet all;
  all.fill();
  return registerPacketSub(mod, dirMask, all, cb, user);
  PIER_API_GUARD_END
}

PierPacketHookHandle api_packet_hook_register_ids(PierModHandle mod,
                                                  int32_t dirMask,
                                                  int32_t const *ids,
                                                  size_t count, PierPacketCb cb,
                                                  void *user) {
  PIER_API_GUARD_BEGIN
  // An empty list is refused for the reason a zero mask is: a subscription
  // that can never fire is a bug at the call site, not a request.
  if (!ids || count == 0)
    return nullptr;
  IdSet set;
  bool any = false;
  for (size_t i = 0; i < count; ++i) {
    if (ids[i] < 0 || ids[i] >= 1024) {
      hostLogger().warn("[packet] {}", pier::trf("api.packet_hooks.3", ids[i]));
      continue;
    }
    set.set(ids[i]);
    any = true;
  }
  if (!any)
    return nullptr;
  return registerPacketSub(mod, dirMask, set, cb, user);
  PIER_API_GUARD_END
}

bool api_packet_hook_unregister(PierModHandle mod,
                                PierPacketHookHandle handle) {
  PIER_API_GUARD_BEGIN
  return removeSub(packetSubs(), mod, handle);
  PIER_API_GUARD_END
}

PierPacketHookHandle api_packet_conn_hook_register(PierModHandle mod,
                                                   PierConnCb cb, void *user) {
  PIER_API_GUARD_BEGIN
  HostedMod *raw = nullptr;
  std::weak_ptr<HostedMod> owner;
  if (!ownerOf(mod, raw, owner))
    return nullptr;
  return addSub(connSubs(), std::make_shared<ConnSub>(
                                ConnSub{raw, std::move(owner), cb, user}));
  PIER_API_GUARD_END
}

bool api_packet_conn_hook_unregister(PierModHandle mod,
                                     PierPacketHookHandle handle) {
  PIER_API_GUARD_BEGIN
  return removeSub(connSubs(), mod, handle);
  PIER_API_GUARD_END
}

/** Teardown at stage 90. Clears every packet and connection subscription held
 *  under this mod. The detours stay, as the file header states, and the gate
 *  short-circuits an empty registry on the next dispatch. */
void teardown(HostedMod *mod) {
  std::unique_lock<std::shared_mutex> g{registryLock()};
  auto &psubs = packetSubs();
  for (auto it = psubs.begin(); it != psubs.end();) {
    it = ((*it)->mod == mod) ? psubs.erase(it) : it + 1;
  }
  auto &csubs = connSubs();
  for (auto it = csubs.begin(); it != csubs.end();) {
    it = ((*it)->mod == mod) ? csubs.erase(it) : it + 1;
  }
  refreshGatesLocked();
}

void fill(PierApi &api) {
  api.packet_hook_register = &api_packet_hook_register;
  api.packet_hook_register_ids = &api_packet_hook_register_ids;
  api.packet_hook_unregister = &api_packet_hook_unregister;
  api.packet_conn_hook_register = &api_packet_conn_hook_register;
  api.packet_conn_hook_unregister = &api_packet_conn_hook_unregister;
}

[[maybe_unused]] spi::SlotPackReg regSlots{{"packet-hooks", &fill}};
[[maybe_unused]] spi::TeardownReg regDown{{90, "packet-hooks", &teardown}};
} // namespace
} // namespace pier::api_impl

#endif // !PIER_BUILD_CLIENT
