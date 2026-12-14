/** net/PacketDispatch.cpp: the detours that intercept plaintext incoming and
 * outgoing packets, and the dispatch to the subscriptions of PacketHooks.cpp.
 * The bridge decodes the leading varint into packet and subclient ids, passes
 * the body to subscribers, then re-encodes edits. Outbound ids are checked
 * against packet.getId(); mismatches are logged and passed through.
 * enableAsyncFlush allows concurrent sends, so dispatch snapshots entries
 * under a shared mutex before callbacks run. Detours install lazily, stay
 * patched, and route to origin while idle.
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

namespace pier::api_impl {
namespace {
using namespace packets;

/**
 * Address cache. getIPAndPort() builds a std::string on every call and the
 * packet path is the hottest loop on the server, so it is resolved once per
 * connection and a view onto the cached copy is handed out afterwards.
 * Held as a shared_ptr rather than by value, because dispatch needs a view that
 * stays valid across the whole callback chain while another thread may evict
 * the entry mid-chain when the connection closes. Filled on connection open and
 * dropped on close. When the hooks installed mid-session and missed the open,
 * it is filled on first sight.
 */
using AddressPtr = std::shared_ptr<std::string const>;

std::unordered_map<uint64_t, AddressPtr> &addressCache() {
  static std::unordered_map<uint64_t, AddressPtr> m;
  return m;
}

std::mutex &addressLock() {
  static std::mutex m;
  return m;
}

/** The cached "host:port" for an identifier, inserted on first sight. */
AddressPtr addressOf(::NetworkIdentifier const &id) {
  uint64_t const hash = id.getHash();
  {
    std::lock_guard<std::mutex> g{addressLock()};
    auto it = addressCache().find(hash);
    if (it != addressCache().end())
      return it->second;
  }
  std::string addr;
  try {
    addr = id.getIPAndPort();
  } catch (...) {
    addr.clear();
  }
  auto ptr = std::make_shared<std::string const>(std::move(addr));
  std::lock_guard<std::mutex> g{addressLock()};
  // A concurrent insert is harmless, since the key is the same and the
  // values are equivalent. The first one to land is kept and both threads
  // report the same pointer.
  return addressCache().emplace(hash, std::move(ptr)).first->second;
}

void forgetAddress(uint64_t hash) {
  std::lock_guard<std::mutex> g{addressLock()};
  addressCache().erase(hash);
}

/*  Header encode and decode  */

constexpr uint32_t kPacketIdMask = 0x3FF; // bits 0..9
constexpr uint32_t kSubIdMask = 0x3;

/** LEB128 decode. Returns false on a truncated or overlong varint. */
bool readUVarInt(uint8_t const *data, size_t len, size_t &pos, uint32_t &out) {
  uint32_t result = 0;
  uint32_t shift = 0;
  while (pos < len) {
    uint8_t const b = data[pos++];
    result |= static_cast<uint32_t>(b & 0x7F) << shift;
    if ((b & 0x80) == 0) {
      out = result;
      return true;
    }
    shift += 7;
    if (shift >= 35)
      return false; // Longer than any uint32 can be
  }
  return false;
}

void writeUVarInt(std::string &out, uint32_t value) {
  while (value >= 0x80) {
    out.push_back(static_cast<char>((value & 0x7F) | 0x80));
    value >>= 7;
  }
  out.push_back(static_cast<char>(value));
}

struct Header {
  uint32_t raw;
  int32_t packetId;
  uint8_t senderSubId;
  uint8_t targetSubId;
  size_t size; // Bytes consumed
};

bool decodeHeader(std::string const &packet, Header &out) {
  auto const *data = reinterpret_cast<uint8_t const *>(packet.data());
  size_t pos = 0;
  uint32_t raw = 0;
  if (!readUVarInt(data, packet.size(), pos, raw))
    return false;
  out.raw = raw;
  out.packetId = static_cast<int32_t>(raw & kPacketIdMask);
  out.senderSubId = static_cast<uint8_t>((raw >> 10) & kSubIdMask);
  out.targetSubId = static_cast<uint8_t>((raw >> 12) & kSubIdMask);
  out.size = pos;
  return true;
}

void encodeHeader(std::string &out, PierPacketEdit const &edit) {
  uint32_t const raw =
      (static_cast<uint32_t>(edit.packet_id) & kPacketIdMask) |
      ((static_cast<uint32_t>(edit.sender_sub_id) & kSubIdMask) << 10) |
      ((static_cast<uint32_t>(edit.target_sub_id) & kSubIdMask) << 12);
  writeUVarInt(out, raw);
}

/*  Dispatch  */

/** Where a PIER_PKT_REPLACE lands. */
struct ReplaceBuf {
  std::string bytes;
  bool written = false;
};

void replaceSink(void *ctx, uint8_t const *data, size_t len) {
  auto *buf = static_cast<ReplaceBuf *>(ctx);
  if (!buf)
    return;
  buf->written = true;
  buf->bytes.assign(reinterpret_cast<char const *>(data), len);
}

enum class Verdict { Pass, Replaced, Drop };

/**
 * Re-entry gate. A subscriber may send a packet from inside a callback, which
 * is half the reason the hooks exist. Without this gate the resulting
 * `_sendInternal` recurses straight back into dispatch and, at worst, into
 * itself forever. A packet sent from a callback goes out unchanged.
 */
thread_local int tlDispatchDepth = 0;

struct DepthGuard {
  DepthGuard() { ++tlDispatchDepth; }
  ~DepthGuard() { --tlDispatchDepth; }
};

PacketSubs snapshotFor(int32_t direction, int32_t packetId) {
  int32_t const mask = 1 << direction;
  PacketSubs out;
  std::shared_lock<std::shared_mutex> g{registryLock()};
  out.reserve(packetSubs().size());
  for (auto const &s : packetSubs()) {
    if ((s->dirMask & mask) && s->ids.has(packetId))
      out.push_back(s);
  }
  return out;
}

/**
 * Runs in, meaning header plus body, past every interested subscriber in
 * registration order, each seeing the output of the previous one. On
 * Verdict::Replaced the rebuilt packet lands in out and in is untouched; on
 * Pass and Drop out is meaningless. Separating input from output is what makes
 * the unmodified path allocation-free: a copy happens only when a subscriber
 * really rewrites the body, and a chunk packet is tens of kilobytes while the
 * overwhelming majority of packets are forwarded unchanged.
 * Malformed input always leaves the packet as it was. Precondition: out must
 * not alias in, since the rebuild reads views that may still point into in.
 */
Verdict dispatch(int32_t direction, ::NetworkIdentifier const &id,
                 std::string const &in, std::string &out, int32_t expectedId) {
  if (tlDispatchDepth > 0)
    return Verdict::Pass;

  Header header{};
  if (!decodeHeader(in, header))
    return Verdict::Pass;

  // The layout check on the outbound side, which is the side holding a
  // packet object to compare against. A mismatch means the header encoding
  // assumed above no longer holds, so it is reported once and no packet is
  // touched afterwards, rather than mangling them silently.
  if (expectedId >= 0 && header.packetId != expectedId) {
    static std::atomic<bool> warned{false};
    if (!warned.exchange(true)) {
      hostLogger().error("[packet] {}", pier::trf("api.packet_hooks.1",
                                                  header.packetId, expectedId));
    }
    return Verdict::Pass;
  }

  // The lock-free id gate. Most packets on a busy server are movement,
  // chunk and entity data that no subscriber asked for, and they leave here
  // without touching the registry lock or the address cache.
  if (!anyoneWants(direction, header.packetId))
    return Verdict::Pass;

  auto subs = snapshotFor(direction, header.packetId);
  if (subs.empty())
    return Verdict::Pass;

  AddressPtr const address = addressOf(id);
  uint64_t const connId = id.getHash();

  // `curPtr` and `curLen` are what the next subscriber sees. They start as a
  // view into `in` and move into `owned` only once someone rewrites the
  // body.
  auto const *curPtr =
      reinterpret_cast<uint8_t const *>(in.data()) + header.size;
  size_t curLen = in.size() - header.size;
  std::string owned;

  PierPacketEdit edit{};
  edit.struct_size = static_cast<uint32_t>(sizeof(PierPacketEdit));
  edit.packet_id = header.packetId;
  edit.sender_sub_id = header.senderSubId;
  edit.target_sub_id = header.targetSubId;

  bool changed = false;
  {
    DepthGuard depth;
    for (auto const &sub : subs) {
      bool skip = false;
      auto owner = liveOwner(*sub, skip);
      if (skip)
        continue;
      CallbackScope scope{owner.get(), "packet"};
      if (scope.revoked())
        continue; // Network thread: recheck once counted

      PierPacketEvent ev{};
      ev.struct_size = static_cast<uint32_t>(sizeof(PierPacketEvent));
      ev.direction = direction;
      ev.conn_id = connId;
      ev.address = ps(*address);
      ev.packet_id = edit.packet_id;
      ev.sender_sub_id = edit.sender_sub_id;
      ev.target_sub_id = edit.target_sub_id;
      ev.body = curLen == 0 ? nullptr : curPtr;
      ev.body_len = curLen;

      ReplaceBuf buf;
      PierPacketEdit pending = edit;
      int32_t verdict = PIER_PKT_PASS;
      try {
        verdict = sub->cb(sub->user, &ev, &pending, &buf, &replaceSink);
      } catch (...) {
        // An exception from a callback is a bug on the mod side, and it
        // must take neither the connection nor the silence with it. The
        // exception is printed every time; the warning that the verdict
        // was forced to PASS is printed once per process.
        verdict = PIER_PKT_PASS;
        ll::error_utils::printCurrentException(hostLogger());
        static std::atomic<bool> warned{false};
        if (!warned.exchange(true)) {
          hostLogger().warn("[packet] {}", pier::trf("api.packet_hooks.2"));
        }
      }

      if (verdict == PIER_PKT_DROP)
        return Verdict::Drop;
      if (verdict != PIER_PKT_REPLACE)
        continue;

      owned = buf.written ? std::move(buf.bytes) : std::string{};
      curPtr = reinterpret_cast<uint8_t const *>(owned.data());
      curLen = owned.size();
      pending.struct_size = static_cast<uint32_t>(sizeof(PierPacketEdit));
      edit = pending;
      changed = true;
    }
  }

  if (!changed)
    return Verdict::Pass;

  out.clear();
  out.reserve(curLen + 5); // 5 is the maximum varint32 header size
  encodeHeader(out, edit);
  out.append(reinterpret_cast<char const *>(curPtr), curLen);
  return Verdict::Replaced;
}

void dispatchConn(::NetworkIdentifier const &id, bool opened) {
  if (!connLive())
    return;

  ConnSubs subs;
  {
    std::shared_lock<std::shared_mutex> g{registryLock()};
    subs = connSubs();
  }
  if (subs.empty())
    return;

  uint64_t const connId = id.getHash();
  AddressPtr const address = addressOf(id);

  for (auto const &sub : subs) {
    bool skip = false;
    auto owner = liveOwner(*sub, skip);
    if (skip)
      continue;
    CallbackScope scope{owner.get(), "connection"};
    if (scope.revoked())
      continue; // Network thread: recheck once counted
    try {
      sub->cb(sub->user, connId, ps(*address), opened);
    } catch (...) {
      // The same rule as the packet path: a mod exception never escapes
      // into the network stack. It is logged, because a silent catch(...)
      // makes the bug invisible forever.
      ll::error_utils::printCurrentException(hostLogger());
    }
  }
}

/*  detour  */

/**
 * Outbound. `data` is the fully serialized packet, header plus body, before
 * batching and compression. Rewriting means calling origin with a different
 * string; dropping means not calling it at all.
 */
LL_TYPE_INSTANCE_HOOK(PierPacketSendHook, ll::memory::HookPriority::Normal,
                      NetworkSystem, &NetworkSystem::_sendInternal, void,
                      ::NetworkIdentifier const &id, ::Packet const &packet,
                      ::std::string const &data) {
  if (!outboundLive())
    return origin(id, packet, data);

  int32_t expectedId = -1;
  try {
    expectedId = static_cast<int32_t>(packet.getId());
  } catch (...) {
    expectedId = -1;
  }
  // The packet object already knows its id, so the id gate runs before the
  // header is even decoded. When the id cannot be read the decode path below
  // applies the same gate.
  if (expectedId >= 0 && !anyoneWants(PIER_PKT_OUTBOUND, expectedId)) {
    return origin(id, packet, data);
  }

  std::string rewritten;
  switch (dispatch(PIER_PKT_OUTBOUND, id, data, rewritten, expectedId)) {
  case Verdict::Drop:
    return;
  case Verdict::Replaced:
    return origin(id, packet, rewritten);
  case Verdict::Pass:
  default:
    return origin(id, packet, data);
  }
}

/**
 * Inbound. LeviLamina 26.60 moved the receive path behind the server network
 * event handler; NetworkConnection no longer exposes receivePacket. The raw
 * receive buffer is still available while IncomingPacketEvent is dispatched.
 */
LL_TYPE_INSTANCE_HOOK(PierPacketReceiveHook, ll::memory::HookPriority::Normal,
                      ScriptServerNetworkEventHandler,
                      &ScriptServerNetworkEventHandler::$handleEvent,
                      ::GameplayHandlerResult<::CoordinatorResult>,
                      ::IncomingPacketEvent &packetEvent) {
  auto networkSystem = ll::service::getNetworkSystem();
  if (!networkSystem || !inboundLive())
    return origin(packetEvent);

  ::NetworkIdentifier const *id = nullptr;
  if (auto sender = packetEvent.mSender.get().lock()) {
    if (auto identifier =
            sender->tryGetComponent<UserEntityIdentifierComponent>()) {
      id = &identifier->mNetworkId.get();
    }
  }
  if (!id)
    return origin(packetEvent);

  std::string rewritten;
  auto const verdict =
      dispatch(PIER_PKT_INBOUND, *id, networkSystem->mReceiveBuffer.get(),
               rewritten, static_cast<int32_t>(packetEvent.mPacketId));

  switch (verdict) {
  case Verdict::Drop:
    return {HandlerResult::BypassListeners, CoordinatorResult::Cancel};
  case Verdict::Replaced:
    networkSystem->mReceiveBuffer.get() = std::move(rewritten);
    return origin(packetEvent);
  case Verdict::Pass:
  default:
    return origin(packetEvent);
  }
}

/** Connection accepted, the earliest moment conn_id exists. */
LL_TYPE_INSTANCE_HOOK(
    PierConnOpenHook, ll::memory::HookPriority::Normal, NetworkSystem,
    ::ll::memory::unchecked(&NetworkSystem::$onNewIncomingConnection), bool,
    ::NetworkIdentifier const &id, ::std::shared_ptr<::NetworkPeer> &&peer,
    ::std::optional<::WebKey> &identityPublicKey) {
  // The engine ABI passes this non-trivial optional indirectly. Keep it as a
  // reference in the detour so this TU does not instantiate WebKey's deleted
  // SDK-side copy/destructor declarations (MCNAPI). The address is the exact
  // `$onNewIncomingConnection` thunk; only the C++ ownership spelling differs.
  bool const accepted = origin(id, std::move(peer), identityPublicKey);
  if (accepted)
    dispatchConn(id, /*opened=*/true);
  return accepted;
}

/**
 * Connection closed. Subscribers are notified before the address entry is
 * evicted, because a close handler still wants a resolvable address.
 */
LL_TYPE_INSTANCE_HOOK(PierConnCloseHook, ll::memory::HookPriority::Normal,
                      NetworkSystem, &NetworkSystem::$onConnectionClosed, void,
                      ::NetworkIdentifier const &id,
                      ::Connection::DisconnectFailReason const discoReason,
                      ::std::string const &messageFromServer,
                      ::std::string const &messageBodyOverride,
                      bool skipDisconnectMessage,
                      ::Json::Value const &sessionSummary) {
  dispatchConn(id, /*opened=*/false);
  forgetAddress(id.getHash());
  origin(id, discoReason, messageFromServer, messageBodyOverride,
         skipDisconnectMessage, sessionSummary);
}

/**
 * Installs every detour once, when the first subscription of any kind appears.
 * They are never unhooked, because an unsubscribe can arrive from inside a
 * hooked function.
 * A function-local static is used instead of the bare `bool` flag the other
 * lazy hooks in this bridge use, since those all run on the server thread while
 * registration here need not.
 */
void installDetours() {
  static bool const installed = [] {
    PierPacketSendHook::hook();
    PierPacketReceiveHook::hook();
    PierConnOpenHook::hook();
    PierConnCloseHook::hook();
    hostLogger().debug("[packet] send and receive detours installed");
    return true;
  }();
  (void)installed;
}
} // namespace

namespace packets {
void ensureInstalled() { installDetours(); }
} // namespace packets
} // namespace pier::api_impl

#endif // !PIER_BUILD_CLIENT
