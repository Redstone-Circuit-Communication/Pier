/** Validates cached users at each visit and selects subclients for an entity
 * broadcast. */
#include "EngineAccess.h"
#include "ll/api/base/ScopedValue.h"
#include "mc/deps/ecs/WeakEntityRef.h"
#include "mc/deps/ecs/gamerefs_entity/EntityRegistry.h"
#include "mc/entity/components/ActorOwnerComponent.h"
#include "mc/entity/components/ActorUniqueIDComponent.h"
#include "mc/entity/components/UserEntityIdentifierComponent.h"
#include "mc/network/NetworkIdentifierWithSubId.h"
#include "mc/network/Packet.h"
#include "mc/network/PacketSender.h"
#include "mc/platform/brstd/function_ref.h"
#include "mc/server/ServerPlayer.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/dimension/Dimension.h"
#include "pier/hooks/hook_events.h"
#include <cstring>
#include <span>

namespace pier::hooks::engine {
namespace {
using ll::memory::HookPriority;
struct Entry {
  WeakEntityRef user;
  std::optional<EntityContext> context;
  Player *player{};
};
struct Snapshot {
  std::vector<std::byte> fingerprint;
  std::vector<Entry> users;
  bool retired{};
};
thread_local std::unordered_map<Level const *, std::shared_ptr<Snapshot>>
    snapshots;
thread_local Level const *retiring{};
std::shared_ptr<Snapshot> snapshot(Level const &level) {
  if (retiring == &level)
    return {};
  auto const &users = level.getActiveUsers();
  auto bytes = std::as_bytes(std::span{users});
  auto &last = snapshots[&level];
  if (last && last->fingerprint.size() == bytes.size() &&
      (bytes.empty() ||
       !std::memcmp(last->fingerprint.data(), bytes.data(), bytes.size())))
    return last;
  if (last && last.use_count() > 1) return {};
  auto next = std::make_shared<Snapshot>();
  next->fingerprint.assign(bytes.begin(), bytes.end());
  next->users.reserve(users.size());
  for (auto const &user : users) {
    auto &entry = next->users.emplace_back(user);
    auto registry = user.mRegistry.lock();
    if (!registry || !registry->mRegistry->valid(user.mEntity))
      continue;
    StackResultStorageEntity resolved(user);
    if (resolved)
      entry.context.emplace(*resolved);
  }
  return last = std::move(next);
}
Player *resolve(Entry &entry, bool includeRemoved) {
  auto reg = entry.user.mRegistry.lock();
  if (!reg || !entry.context || !reg->mRegistry->valid(entry.user.mEntity))
    return nullptr;
  auto owner = entry.context->tryGetComponent<ActorOwnerComponent>();
  if (!owner || !owner->mActor)
    return entry.player = nullptr;
  if (!entry.player || entry.player != owner->mActor.get())
    entry.player = Player::tryGetFromEntity(*entry.context, true);
  return entry.player && (includeRemoved || !entry.player->mRemoved)
             ? entry.player
             : nullptr;
}
std::shared_ptr<Snapshot> requested(Level const &level, int dim, bool count) {
  auto binding = listener(PIER_ENGINE_PLAYERS);
  if (!binding)
    return {};
  PierPlayerIteration input{dim, count};
  bool use = false;
  return notify(binding, &input, &use) && use ? snapshot(level) : nullptr;
}
LL_TYPE_INSTANCE_HOOK(VisitPlayers, HookPriority::Normal, Dimension,
                      &Dimension::$forEachPlayer, void,
                      brstd::function_ref<bool(Player &)> visit) {
  auto dim = getDimensionId();
  auto view = requested(static_cast<Level &>(mLevel), dim, false);
  if (!view)
    return origin(visit);
  for (auto &entry : view->users) {
    if (view->retired)
      break;
    if (auto *p = resolve(entry, false);
        p && p->getDimensionId() == dim && !visit(*p))
      break;
  }
}
LL_TYPE_INSTANCE_HOOK(CountPlayers, HookPriority::Normal, Level,
                      &Level::$getActivePlayerCount, int) {
  auto view = requested(*this, 0, true);
  if (!view || view->users.size() > INT_MAX)
    return origin();
  int count = 0;
  for (auto &entry : view->users)
    if (resolve(entry, true))
      ++count;
  return count;
}
LL_TYPE_INSTANCE_HOOK(RetireLevel, HookPriority::Normal, Level, &Level::$dtor,
                      void) {
  ll::ScopedValue scope(retiring, static_cast<Level const *>(this));
  if (auto it = snapshots.find(this); it != snapshots.end()) {
    it->second->retired = true;
    snapshots.erase(it);
  }
  origin();
}
LL_TYPE_INSTANCE_HOOK(BroadcastEntity, HookPriority::Normal, Dimension,
                      &Dimension::$sendPacketForEntity, void,
                      Actor const &actor, Packet const &packet,
                      Player const *except) {
  auto binding = listener(PIER_ENGINE_RECIPIENTS);
  if (!binding)
    return origin(actor, packet, except);
  auto actorId =
      actor.getEntityContext().tryGetComponent<ActorUniqueIDComponent>();
  auto *sender = mLevel.getPacketSender();
  if (!sender || !actorId ||
      *actorId->mActorUniqueID == ActorUniqueID::INVALID_ID())
    return origin(actor, packet, except);
  auto id = *actorId->mActorUniqueID;
  bool valid = true;
  std::vector<NetworkIdentifierWithSubId> targets;
  forEachPlayer([&](Player &p) {
    if (&p == except)
      return true;
    auto uid = p.getEntityContext().tryGetComponent<ActorUniqueIDComponent>();
    if (!uid || *uid->mActorUniqueID == ActorUniqueID::INVALID_ID())
      return valid = false;
    auto user =
        p.getEntityContext().tryGetComponent<UserEntityIdentifierComponent>();
    if (!user)
      return true;
    auto pid = *uid->mActorUniqueID;
    bool same = pid == id;
    bool tracking =
        !same && static_cast<ServerPlayer &>(p).mNearbyActors->contains(id);
    PierPacketRecipient recipient{id.rawID,
                                  pid.rawID,
                                  getDimensionId(),
                                  static_cast<int>(packet.getId()),
                                  static_cast<uint32_t>(user->mClientSubId),
                                  same,
                                  tracking};
    bool include = same || tracking;
    if (!notify(binding, &recipient, &include))
      return valid = false;
    if (include)
      targets.push_back({*user->mNetworkId, user->mClientSubId});
    return true;
  });
  if (!valid)
    return origin(actor, packet, except);
  sender->sendToClients(targets, packet);
}
} // namespace
bool installPlayers(int32_t point) {
  if (point == PIER_ENGINE_RECIPIENTS)
    return installHookSet<BroadcastEntity>();
  return point == PIER_ENGINE_PLAYERS &&
         installHookSet<VisitPlayers, CountPlayers, RetireLevel>();
}
} // namespace pier::hooks::engine
