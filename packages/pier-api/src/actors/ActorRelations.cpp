/** actors/ActorRelations.cpp: the actors an actor is tied to, what it wears,
 * its effects and shape.
 */
#include <cmath>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "magic_enum.hpp"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/deps/nbt/CompoundTagVariant.h"
#include "mc/deps/shared_types/legacy/EquipmentSlot.h"
#include "mc/deps/shared_types/legacy/actor/ArmorSlot.h"
#include "mc/entity/components_json_legacy/NavigationComponent.h"
#include "mc/network/NetworkIdentifier.h"
#include "mc/network/NetworkPeer.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorFlags.h"
#include "mc/world/actor/player/Inventory.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/actor/provider/SynchedActorDataAccess.h"
#include "mc/world/effect/MobEffectIds.h"
#include "mc/world/effect/MobEffectInstance.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/item/enchanting/EnchantmentInstance.h"
#include "mc/world/item/enchanting/ItemEnchants.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/ChunkPos.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/PlayerSleepStatus.h"
#include "mc/world/level/biome/Biome.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockChangeContext.h"
#include "mc/world/level/block/states/BlockState.h"
#include "mc/world/level/chunk/LevelChunkTag.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/pathfinder/Path.h"
#include "mc/world/level/storage/LevelStorage.h"
#include "mc/world/level/storage/db_helpers/Category.h"
#include "mc/world/phys/AABB.h"

#include "sdk/abi.h"

#include "equipment.h"
#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
/*  Actors: relations, equipment, effects, geometry  */

/** The id of the actor `get` finds from the actor `id`: its vehicle, its first
 *  rider, its owner. False when either is missing. */
template <class Get> bool relatedId(PierActorId id, PierActorId *out, Get get) {
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a)
    return false;
  Actor *other = get(*a);
  if (!other)
    return false;
  *out = other->getOrCreateUniqueID().rawID;
  return true;
}

bool api_actor_get_vehicle(PierActorId id, PierActorId *out) {
  PIER_API_GUARD_BEGIN
  return relatedId(id, out, [](Actor &a) { return a.getVehicle(); });
  PIER_API_GUARD_END
}

bool api_actor_get_first_passenger(PierActorId id, PierActorId *out) {
  PIER_API_GUARD_BEGIN
  // Actor has no getPassengers(). getFirstPassenger() yields the first
  // rider directly, or nullptr when nobody is riding.
  return relatedId(id, out, [](Actor &a) { return a.getFirstPassenger(); });
  PIER_API_GUARD_END
}

bool api_actor_get_owner(PierActorId id, PierActorId *out) {
  PIER_API_GUARD_BEGIN
  return relatedId(id, out, [](Actor &a) { return a.getOwner(); });
  PIER_API_GUARD_END
}

bool api_actor_get_target(PierActorId id, PierActorId *out) {
  PIER_API_GUARD_BEGIN
  if (!out)
    return false;
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a)
    return false;
  // getTarget is inlined away; mTargetId is the id it resolved from, and
  // an unset target is the invalid id rather than a null actor.
  auto const tid = a->mTargetId->rawID;
  if (tid == -1)
    return false;
  *out = tid;
  return true;
  PIER_API_GUARD_END
}

bool api_actor_get_equipped_item(PierActorId id, int32_t slot, void *ctx,
                                 PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a || slot < 0 || slot > 5)
    return false;
  // slot is 0 main hand, 1 offhand, 2 head, 3 chest, 4 legs, 5 feet.
  sink(ctx, ps(bridge::itemToSnbt(equippedSlot(*a, slot))));
  return true;
  PIER_API_GUARD_END
}

bool api_actor_set_equipped_item(PierActorId id, int32_t slot,
                                 PierStr item_snbt) {
  PIER_API_GUARD_BEGIN
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a || slot < 0 || slot > 5)
    return false;
  auto opt = bridge::itemFromSnbt(sv(item_snbt));
  if (!opt)
    return false;
  namespace Equip = ::SharedTypes::Legacy;
  auto es = static_cast<Equip::EquipmentSlot>(slot);
  a->setEquippedSlot(es, *opt);
  return true;
  PIER_API_GUARD_END
}

bool api_actor_get_effects(PierActorId id, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a)
    return false;
  std::string out = "[";
  for (auto const &e : a->getAllEffects()) {
    // The effect vector is indexed by id. Unused slots carry the Empty id.
    if (e.mId == static_cast<unsigned>(MobEffectIds::Empty))
      continue;
    if (out.size() > 1)
      out += ',';
    out += "{id:" + snbtNum(e.mId);
    out += ",ticks:" + snbtNum(e.mDuration->mValue);
    out += ",amplifier:" + snbtNum(e.mAmplifier);
    out += e.mEffectVisible ? ",visible:1b}" : ",visible:0b}";
  }
  out += "]";
  sink(ctx, ps(out));
  return true;
  PIER_API_GUARD_END
}

bool api_actor_get_status_flag(PierActorId id, int32_t flag_index) {
  PIER_API_GUARD_BEGIN
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a)
    return false;
  // An out-of-range index makes the engine's bitset read or write land
  // on a different data item.
  if (flag_index < 0 || flag_index >= static_cast<int32_t>(ActorFlags::Count))
    return false;
  return a->getStatusFlag(static_cast<ActorFlags>(flag_index));
  PIER_API_GUARD_END
}

bool api_actor_set_status_flag(PierActorId id, int32_t flag_index, bool value) {
  PIER_API_GUARD_BEGIN
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a)
    return false;
  if (flag_index < 0 || flag_index >= static_cast<int32_t>(ActorFlags::Count))
    return false;
  // setStatusFlag is inlined away; setActorFlag is the one it forwarded
  // to and is what Actor::getStatusFlag reads back through.
  SynchedActorDataAccess::setActorFlag(
      a->getEntityContext(), static_cast<ActorFlags>(flag_index), value);
  return true;
  PIER_API_GUARD_END
}

bool api_actor_distance_to(PierActorId id, PierActorId other, double *out) {
  PIER_API_GUARD_BEGIN
  if (!out)
    return false;
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  Actor *b = bridge::resolveActor(other, bridge::serverLevelReady());
  if (!a || !b)
    return false;
  auto pa = a->getPosition();
  auto pb = b->getPosition();
  float dx = pa.x - pb.x, dy = pa.y - pb.y, dz = pa.z - pb.z;
  *out = std::sqrt(static_cast<double>(dx * dx + dy * dy + dz * dz));
  return true;
  PIER_API_GUARD_END
}

bool api_actor_get_aabb(PierActorId id, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a)
    return false;
  auto aabb = a->getAABB();
  std::string snbt =
      "{min:[" + snbtDouble(aabb.min.x) + "," + snbtDouble(aabb.min.y) + "," +
      snbtDouble(aabb.min.z) + "],max:[" + snbtDouble(aabb.max.x) + "," +
      snbtDouble(aabb.max.y) + "," + snbtDouble(aabb.max.z) + "]}";
  sink(ctx, ps(snbt));
  return true;
  PIER_API_GUARD_END
}

bool api_actor_clone(PierActorId id, int32_t dim, double x, double y, double z,
                     PierActorId *out) {
  PIER_API_GUARD_BEGIN
  if (!out)
    return false;
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a)
    return false;
  // The same gate player_teleport uses. The target dimension must be
  // buildable through the dimension bridge with a matching id, otherwise
  // the engine throws an uncaught exception on a chunk thread and
  // fastfails.
  if (!bridge::blockSourceOf(dim, bridge::serverLevelReady()))
    return false;
  // Actor::clone(Vec3 const& pos, optional<DimensionType>) returns
  // optional_ref<Actor>. The clone inherits NBT state such as health,
  // equipment and name, and the caller chooses where it lands.
  auto opt = a->clone(Vec3{(float)x, (float)y, (float)z}, DimensionType{dim});
  if (!opt)
    return false;
  *out = opt->getOrCreateUniqueID().rawID;
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.actor_get_vehicle = &api_actor_get_vehicle;
  api.actor_get_first_passenger = &api_actor_get_first_passenger;
  api.actor_get_owner = &api_actor_get_owner;
  api.actor_get_target = &api_actor_get_target;
  api.actor_get_equipped_item = &api_actor_get_equipped_item;
  api.actor_set_equipped_item = &api_actor_set_equipped_item;
  api.actor_get_effects = &api_actor_get_effects;
  api.actor_get_status_flag = &api_actor_get_status_flag;
  api.actor_set_status_flag = &api_actor_set_status_flag;
  api.actor_distance_to = &api_actor_distance_to;
  api.actor_get_aabb = &api_actor_get_aabb;
  api.actor_clone = &api_actor_clone;
}

[[maybe_unused]] spi::SlotPackReg reg{{"actor-relations", &fill}};
} // namespace
} // namespace pier::api_impl
