/** packet_subs.h: the subscriptions of the packet hooks, shared by the slots
 * that change them (PacketHooks.cpp) and the detours that read them
 * (PacketDispatch.cpp). */
#pragma once

#ifndef PIER_BUILD_CLIENT
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <shared_mutex>
#include <vector>

#include "pier/host/hosted_mod.h"
#include "sdk/abi.h"

namespace pier::api_impl::packets {

/** 1024 packet ids, one bit each. The header carries the id in ten bits, so
 *  this covers every value the wire can express. */
struct IdSet {
  std::array<uint64_t, 16> words{};

  void set(int32_t id) noexcept {
    if (id < 0 || id >= 1024)
      return;
    words[static_cast<size_t>(id) >> 6] |= uint64_t{1} << (id & 63);
  }
  bool has(int32_t id) const noexcept {
    if (id < 0 || id >= 1024)
      return false;
    return (words[static_cast<size_t>(id) >> 6] >> (id & 63)) & 1u;
  }
  void fill() noexcept { words.fill(~uint64_t{0}); }
};

struct PacketSub {
  HostedMod *mod;
  /** Weak reference taken at registration. A snapshot only keeps the entry
   *  alive, while the code section the callback targets disappears with
   *  FreeLibrary, so it is rechecked through this before dispatch. */
  std::weak_ptr<HostedMod> owner;
  int32_t dirMask;
  /** Which packet ids this subscriber wants. The legacy register slot sets
   *  every bit, so such a subscriber is called for every packet;
   *  packet_hook_register_ids sets only the listed ones. */
  IdSet ids;
  PierPacketCb cb;
  void *user;
};

struct ConnSub {
  HostedMod *mod;
  std::weak_ptr<HostedMod> owner;
  PierConnCb cb;
  void *user;
};

/** Rechecks that the subscriber is still alive and returns its shared_ptr,
 *  held until the callback returns. An entry with a null mod, meaning no
 *  ownership was recorded, is dispatched as before. */
template <class Sub>
std::shared_ptr<HostedMod> liveOwner(Sub const &sub, bool &skip) {
  skip = false;
  if (!sub.mod)
    return {};
  auto mod = sub.owner.lock();
  if (!mod || mod.get() != sub.mod ||
      mod->unloading.load(std::memory_order_acquire)) {
    skip = true; // Unloaded or unloading: the entry is in the snapshot, the
                 // code is not
    return {};
  }
  return mod;
}

using PacketSubs = std::vector<std::shared_ptr<PacketSub>>;
using ConnSubs = std::vector<std::shared_ptr<ConnSub>>;

std::shared_mutex &registryLock();
PacketSubs &packetSubs();
ConnSubs &connSubs();

/** The gates on the hot path, read without a lock (see PacketHooks.cpp). */
bool inboundLive() noexcept;
bool outboundLive() noexcept;
bool connLive() noexcept;

/** Whether any subscriber of `direction` wants `packetId`. */
bool anyoneWants(int32_t direction, int32_t packetId) noexcept;

/** Recomputes the gates and the id unions; the caller holds the registry lock
 * for writing. */
void refreshGatesLocked();

/** Installs every detour once, when the first subscription of any kind appears.
 */
void ensureInstalled();

} // namespace pier::api_impl::packets
#endif // !PIER_BUILD_CLIENT
