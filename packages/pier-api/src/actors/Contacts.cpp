/** actors/Contacts.cpp: projectiles that rest in a block. The engine's collision
 * pass pushes one that is spawned or loaded there out of its block, and it
 * falls; these slots put it back. */

#include <atomic>
#include <chrono>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <unordered_set>

#include "ll/api/memory/Hook.h"
#include "mc/dataloadhelper/DataLoadHelper.h"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/ecs/gamerefs_entity/EntityContext.h"
#include "mc/deps/nbt/CompoundTag.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/deps/nbt/ListTag.h"
#include "mc/deps/vanilla_components/OnGroundFlagComponent.h"
#include "mc/entity/components_json_legacy/ProjectileComponent.h"
#include "mc/legacy/ActorUniqueID.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorFactory.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/dimension/DimensionHeightRange.h"
#include "pier/host/hosted_mod.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"

namespace pier::api_impl {
namespace {
// Where a projectile rests in a block. Keep only the contact, not a borrowed
// NBT tag or a live actor reference.
struct Contact {
  Vec3 pos;
  BlockPos anchor;
  Vec3 hit;

  // A hit on the upper face belongs to the block too. NaN does not, nor do
  // coordinates that still point to a distant source block.
  bool inBlock() const {
    auto in = [](double at, int cell) { return at >= cell && at <= cell + 1.; };
    return in(pos.x, anchor.x) && in(pos.y, anchor.y) && in(pos.z, anchor.z) &&
           in(hit.x, anchor.x) && in(hit.y, anchor.y) && in(hit.z, anchor.z);
  }
};
std::optional<Contact> readContact(CompoundTag const &tag) {
  if (!tag.contains("StuckToBlockPos", Tag::List) ||
      !tag.contains("OnGround", Tag::Byte) ||
      tag.at("OnGround").get<ByteTag>().data != 1 ||
      !tag.contains("CollisionPos", Tag::List) ||
      !tag.contains("Pos", Tag::List))
    return {};
  auto const &block = tag.at("StuckToBlockPos").get<ListTag>();
  auto const &hit = tag.at("CollisionPos").get<ListTag>();
  auto const &pos = tag.at("Pos").get<ListTag>();
  if (block.size() != 3 || hit.size() != 3 || pos.size() != 3)
    return {};
  for (size_t i = 0; i < 3; ++i)
    if (block[i].getId() != Tag::Int || hit[i].getId() != Tag::Float ||
        pos[i].getId() != Tag::Float)
      return {};
  Contact const out{{static_cast<float>(pos[0]), static_cast<float>(pos[1]),
                     static_cast<float>(pos[2])},
                    {static_cast<int>(block[0]), static_cast<int>(block[1]),
                     static_cast<int>(block[2])},
                    {static_cast<float>(hit[0]), static_cast<float>(hit[1]),
                     static_cast<float>(hit[2])}};
  if (!out.inBlock())
    return {};
  return out;
}

// Bedrock's spawn collision pass can push an embedded projectile out of the
// block and clear OnGround. Restore the resting contact, never replay onHit.
bool restoreContact(Actor &actor, BlockSource &region, Contact const &contact) {
  auto const &velocity = actor.getPosDelta();
  if (velocity.x != 0 || velocity.y != 0 || velocity.z != 0)
    return false;
  auto &ctx = actor.getEntityContext();
  auto projectile = ctx.tryGetComponent<ProjectileComponent>();
  auto const &anchor = contact.anchor;
  if (!projectile || projectile->mStuckToBlockPos.get() != anchor ||
      !region.getChunkAt(anchor) || region.getBlock(anchor).isAir())
    return false;
  actor.moveTo(contact.pos, actor.getRotation()); // updates the AABB too
  projectile->mCollisionPos = contact.hit;
  projectile->mWasOnGround = true;
  if (!ctx.hasComponent<OnGroundFlagComponent>())
    ctx.getRegistry().emplace<OnGroundFlagComponent>(ctx.mEntity);
  return true;
}

bool api_actor_rest_in_block(PierActorId id, double x, double y, double z,
                             double hitX, double hitY, double hitZ) {
  PIER_API_GUARD_BEGIN
  auto *actor = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!actor)
    return false;
  auto projectile =
      actor->getEntityContext().tryGetComponent<ProjectileComponent>();
  if (!projectile)
    return false;
  Contact const contact{{static_cast<float>(x), static_cast<float>(y),
                         static_cast<float>(z)},
                        projectile->mStuckToBlockPos.get(),
                        {static_cast<float>(hitX), static_cast<float>(hitY),
                         static_cast<float>(hitZ)}};
  return contact.inBlock() &&
         restoreContact(*actor, actor->getDimensionBlockSource(), contact);
  PIER_API_GUARD_END
}

// actor_keep_contacts. World loads do not pass through Level::addEntity. At
// loadActor return the contact is intact; by Actor::tick the collision pass has
// run, but physics has not. Only carry data between these two points for real
// chunk loads.
namespace reload {
using ll::memory::HookPriority;
using Clock = std::chrono::steady_clock;
struct Pending {
  Level const *level;
  EntityId entity;
  int64_t id;
  Contact contact;
  Clock::time_point saved;
};
std::mutex mutex;
std::unordered_set<HostedMod *> owners;
std::unordered_map<Actor const *, Pending> pending;
std::atomic<uint64_t> epoch{}; // odd while at least one owner opts in
std::atomic<bool> waiting{};

LL_TYPE_INSTANCE_HOOK(LoadContact, HookPriority::Normal, ActorFactory,
                      &ActorFactory::loadActor, OwnerPtr<EntityContext>,
                      CompoundTag *tag, DataLoadHelper &helper,
                      DimensionHeightRange const &height,
                      LevelChunk const *chunk) {
  auto const generation = epoch.load(std::memory_order_acquire);
  std::optional<Contact> contact;
  if ((generation & 1) && chunk && tag &&
      helper.getType() == DataLoadHelperType::Default)
    contact = readContact(*tag);
  auto entity = origin(tag, helper, height, chunk);
  if (!contact)
    return entity;
  auto actor = entity.tryUnwrap();
  if (!actor || actor->isClientSide() || !actor->hasUniqueID() ||
      !actor->getEntityContext().hasComponent<ProjectileComponent>())
    return entity;
  Pending entry{&actor->getLevel(), actor->getEntityContext().mEntity,
                actor->getOrCreateUniqueID().rawID, *contact, Clock::now()};
  std::lock_guard lock{mutex};
  if (epoch.load(std::memory_order_relaxed) == generation) {
    // Failed spawns or unloaded chunks may never reach the first tick.
    if (pending.size() >= 4096)
      std::erase_if(pending, [&](auto const &it) {
        return entry.saved - it.second.saved > std::chrono::minutes(1);
      });
    if (pending.size() < 4096) {
      pending.insert_or_assign(&*actor, entry);
      waiting.store(true, std::memory_order_release);
    }
  }
  return entity;
}
LL_TYPE_INSTANCE_HOOK(FirstTick, HookPriority::High, Actor, &Actor::tick, bool,
                      BlockSource &region) {
  if (waiting.load(std::memory_order_acquire) && mLoadedFromNBTThisFrame &&
      !isClientSide()) {
    std::optional<Pending> saved;
    {
      std::lock_guard lock{mutex};
      auto it = pending.find(this);
      if (it != pending.end()) {
        saved = it->second;
        pending.erase(it);
        waiting.store(!pending.empty(), std::memory_order_release);
      }
    }
    if (saved && saved->level == &region.getLevel() &&
        saved->entity.mRawId == getEntityContext().mEntity.mRawId &&
        hasUniqueID() && saved->id == getOrCreateUniqueID().rawID)
      restoreContact(*this, region, saved->contact);
  }
  return origin(region);
}
bool install() {
  if (LoadContact::hook() != 0)
    return false;
  if (FirstTick::hook() == 0)
    return true;
  LoadContact::unhook();
  return false;
}
void release(HostedMod *owner) {
  std::lock_guard lock{mutex};
  if (owners.erase(owner) && owners.empty()) {
    epoch.fetch_add(1, std::memory_order_release);
    pending.clear();
    waiting.store(false, std::memory_order_release);
  }
}
bool configure(PierModHandle mod, bool enabled) {
  PIER_API_GUARD_BEGIN
  auto *owner = asMod(mod);
  if (!owner)
    return false;
  if (!enabled) {
    release(owner);
    return true;
  }
  static bool const ready = install();
  if (!ready)
    return false;
  std::lock_guard lock{mutex};
  if (owner->unloading.load())
    return false;
  if (owners.insert(owner).second && owners.size() == 1)
    epoch.fetch_add(1, std::memory_order_release);
  return true;
  PIER_API_GUARD_END
}
[[maybe_unused]] spi::TeardownReg teardown{{38, "actor-contacts", &release}};
} // namespace reload

void fill(PierApi &api) {
  api.actor_keep_contacts = &reload::configure;
  api.actor_rest_in_block = &api_actor_rest_in_block;
}

[[maybe_unused]] spi::SlotPackReg reg{{"contacts", &fill}};
} // namespace
} // namespace pier::api_impl
