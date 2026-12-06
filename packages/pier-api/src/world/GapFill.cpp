/** world/GapFill.cpp: appended gap-fill slots, gated by struct_size.
 *
 * Some thirty specialized functions hang off PierApi as appended fields.
 * Without an implementation those slots are NULL by value initialization and
 * the other side crashes on the first call. The stubs here return false, -1 or
 * 0, which the SDK safety layer turns into Err("unsupported"). Whatever MC and
 * LL express directly is implemented in place; the rest stays a stub until the
 * matching BDS API is confirmed.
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
#include "mc/world/level/Level.h"
#include "mc/world/level/ChunkPos.h"
#include "mc/world/level/chunk/LevelChunkTag.h"
#include "mc/world/level/dimension/Dimension.h"
#include "mc/world/level/PlayerSleepStatus.h"
#include "mc/world/level/biome/Biome.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/states/BlockState.h"
#include "mc/world/level/block/BlockChangeContext.h"
#include "mc/world/level/pathfinder/Path.h"
#include "mc/world/level/storage/LevelStorage.h"
#include "mc/world/level/storage/db_helpers/Category.h"
#include "mc/world/phys/AABB.h"

#include "sdk/abi.h"

#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/i18n.h"
#include "pier/support/log.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
/** The stack in one of the six slots this ABI numbers 0..5.
 *
 *  Actor::getEquippedSlot took the whole EquipmentSlot vocabulary and is
 * inlined away in 26.32. The three accessors that survive cover exactly the six
 * the ABI exposes, so the mapping is written out rather than the vocabulary
 * rebuilt. An index outside 0..5 is the caller's error and yields the empty
 * stack the main hand reports for an empty hand. */
ItemStack const &equippedSlot(Actor &a, int slot) {
  using Armor = ::SharedTypes::Legacy::ArmorSlot;
  switch (slot) {
  case 1:
    return a.getOffhandSlot();
  case 2:
    return a.getArmor(Armor::Head);
  case 3:
    return a.getArmor(Armor::Torso);
  case 4:
    return a.getArmor(Armor::Legs);
  case 5:
    return a.getArmor(Armor::Feet);
  default:
    return a.getCarriedItem();
  }
}

/*  Player: equipment, cooldowns, network  */

bool api_player_get_carried_item(PierPlayerSel sel, void *ctx,
                                 PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p || !sink)
    return false;
  sink(ctx, ps(bridge::itemToSnbt(p->getCarriedItem())));
  return true;
  PIER_API_GUARD_END
}

bool api_player_get_item(PierPlayerSel sel, int32_t slot, void *ctx,
                         PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p || !sink || slot < 0)
    return false;
  auto &inv = p->getInventory();
  if (slot >= inv.getContainerSize())
    return false;
  sink(ctx, ps(bridge::itemToSnbt(inv.getItem(slot))));
  return true;
  PIER_API_GUARD_END
}

bool api_player_set_item(PierPlayerSel sel, int32_t slot, PierStr item_snbt) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p || slot < 0)
    return false;
  auto opt = bridge::itemFromSnbt(sv(item_snbt));
  if (!opt)
    return false;
  auto &inv = p->getInventory();
  if (slot >= inv.getContainerSize())
    return false;
  inv.setItem(slot, std::move(*opt));
  return true;
  PIER_API_GUARD_END
}

bool api_player_get_equipment(PierPlayerSel sel, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p || !sink)
    return false;
  // slot is 0 main hand, 1 offhand, 2 head, 3 chest, 4 legs, 5 feet, all
  // read through equippedSlot above, which returns an ItemStack const&: an
  // empty item for an empty slot, which itemToSnbt renders as "{}".
  std::string out = "[";
  for (int i = 0; i <= 5; ++i) {
    if (i)
      out += ",";
    out += "{\"slot\":" + snbtNum(i) +
           ",\"item\":" + bridge::itemToSnbt(equippedSlot(*p, i)) + "}";
  }
  out += "]";
  sink(ctx, ps(out));
  return true;
  PIER_API_GUARD_END
}

int32_t api_player_get_cooldown(PierPlayerSel sel, PierStr item_name) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p)
    return -1;
  // getItemCooldownLeft takes a HashedString category and returns the
  // remaining ticks, where 0 means not on cooldown.
  return p->getItemCooldownLeft(HashedString{toString(item_name)});
  // -1 is the agreed failure value of this family. 0 would be read
  // as a real answer.
  PIER_API_GUARD_END_VAL(-1)
}

bool api_player_start_cooldown(PierPlayerSel sel, PierStr item_name,
                               int32_t ticks) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p)
    return false;
  // startItemCooldown(HashedString const&, int tickDuration, bool updateClient)
  p->startItemCooldown(HashedString{toString(item_name)}, ticks, true);
  return true;
  PIER_API_GUARD_END
}

bool api_player_get_network_status(PierPlayerSel sel, void *ctx,
                                   PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(sel, bridge::serverLevelReady());
  if (!p || !sink)
    return false;
  // getNetworkStatus() returns optional<NetworkPeer::NetworkStatus>, and
  // an empty value means the peer is gone and disconnecting.
  // mCurrentPing and mAveragePing wrap chrono::milliseconds, so ->count()
  // is used.
  auto opt = p->getNetworkStatus();
  if (!opt)
    return false;
  auto const &ns = *opt;
  std::string snbt = "{ping:" + snbtNum(ns.mCurrentPing->count());
  snbt += ",avg_ping:" + snbtNum(ns.mAveragePing->count());
  snbt += ",packet_loss:" + snbtNum(ns.mCurrentPacketLoss);
  snbt += ",avg_packet_loss:" + snbtNum(ns.mAveragePacketLoss);
  snbt += ",max_bps:" + snbtNum(ns.mApproximateMaxBps) + "}";
  sink(ctx, ps(snbt));
  return true;
  PIER_API_GUARD_END
}

/*  Actors: relations, equipment, effects, geometry  */

bool api_actor_get_vehicle(PierActorId id, PierActorId *out) {
  PIER_API_GUARD_BEGIN
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a || !out)
    return false;
  auto *v = a->getVehicle();
  if (!v)
    return false;
  *out = v->getOrCreateUniqueID().rawID;
  return true;
  PIER_API_GUARD_END
}

bool api_actor_get_first_passenger(PierActorId id, PierActorId *out) {
  PIER_API_GUARD_BEGIN
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a || !out)
    return false;
  // Actor has no getPassengers(). getFirstPassenger() yields the first
  // rider directly, or nullptr when nobody is riding.
  Actor *p = a->getFirstPassenger();
  if (!p)
    return false;
  *out = p->getOrCreateUniqueID().rawID;
  return true;
  PIER_API_GUARD_END
}

bool api_actor_get_owner(PierActorId id, PierActorId *out) {
  PIER_API_GUARD_BEGIN
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a || !out)
    return false;
  auto *owner = a->getOwner();
  if (!owner)
    return false;
  *out = owner->getOrCreateUniqueID().rawID;
  return true;
  PIER_API_GUARD_END
}

bool api_actor_get_target(PierActorId id, PierActorId *out) {
  PIER_API_GUARD_BEGIN
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a || !out)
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
  if (!a || !sink || slot < 0 || slot > 5)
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
  if (!a || !sink)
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
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  Actor *b = bridge::resolveActor(other, bridge::serverLevelReady());
  if (!a || !b || !out)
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
  if (!a || !sink)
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
  Actor *a = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!a || !out)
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

/*  Blocks: state reads and writes, collision shape  */

bool api_block_set_state(int32_t dim, int32_t x, int32_t y, int32_t z,
                         PierStr state_name, PierStr value) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return false;
  auto const &block = bs->getBlock(BlockPos{x, y, z});
  // The stored integer is an internal permutation index, not the value a
  // caller names in SNBT. Parse the supplied scalar as SNBT and let the
  // BlockState codec validate and translate it (for example, "x" to 1).
  auto const *state =
      block.getBlockType().getBlockState(HashedString{toString(state_name)});
  if (!state)
    return false;
  // LL needs a delimiter after a bare scalar. PierStr is not NUL-terminated.
  auto raw = toString(value);
  raw.push_back(' ');
  size_t consumed = 0;
  auto tag = CompoundTagVariant::parse(raw, consumed);
  if (!tag || consumed != raw.size())
    return false;
  auto v = state->_fromNBT(tag->get());
  if (!v)
    return false;
  // setState returns optional_ref<Block const>, the new permutation, and
  // is empty when the state or value is invalid. The caller must write it
  // back to the world through BlockSource::setBlock.
  auto opt = block.setState(*state, *v);
  if (!opt)
    return false;
  // The new permutation has to be written back here.
  // setBlock(pos, block, updateFlags, syncMsg, changeContext) is a public
  // virtual on BlockSource. Computing the permutation and returning true
  // without writing it does not lose a feature, it reports success while
  // the world is unchanged: the caller sees Ok, the block does not move
  // and nothing is logged.
  // commandsChange is inlined away; the class is a variant now and the
  // alternative that factory produced is the stateless Commands tag.
  BlockChangeContext how{};
  how.mContextSource = ::StatelessBlockChangeContext::Commands;
  return bs->setBlock(BlockPos{x, y, z}, *opt, 3, nullptr, how);
  PIER_API_GUARD_END
}

bool api_block_get_collision_shape(int32_t dim, int32_t x, int32_t y, int32_t z,
                                   void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs || !sink)
    return false;
  BlockPos pos{x, y, z};
  auto const &block = bs->getBlock(pos);
  // The forward on Block is inlined away; BlockType's override returns the
  // box rather than filling one, so an empty box is what "no collision" is.
  // Block::getCollisionShape used to fill an AABB out parameter and return true
  // when the block has a collision box. A multi-box shape needs
  // BlockSource::fetchCollisionShapes. This gap-fill slot reports the
  // primary shape only, which answers most questions about whether
  // something can pass.
  AABB const aabb =
      block.getBlockType().getCollisionShape(block, *bs, pos, nullptr);
  bool const has = aabb.min.x != aabb.max.x || aabb.min.y != aabb.max.y ||
                   aabb.min.z != aabb.max.z;
  if (!has) {
    sink(ctx, ps(std::string_view{"[]"}));
    return true;
  }
  std::string out =
      "[{min:[" + snbtDouble(aabb.min.x) + "," + snbtDouble(aabb.min.y) + "," +
      snbtDouble(aabb.min.z) + "],max:[" + snbtDouble(aabb.max.x) + "," +
      snbtDouble(aabb.max.y) + "," + snbtDouble(aabb.max.z) + "]}]";
  sink(ctx, ps(out));
  return true;
  PIER_API_GUARD_END
}

/*  Items: enchantments, matching, NBT  */

bool api_item_get_enchants(PierStr item_snbt, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto opt = bridge::itemFromSnbt(sv(item_snbt));
  if (!opt || !sink)
    return false;
  // constructItemEnchantsFromUserData() builds an ItemEnchants from the
  // NBT stored on the item, and getAllEnchants() flattens the three
  // activation-type vectors into one.
  auto enchants = opt->constructItemEnchantsFromUserData();
  auto list = enchants.getAllEnchants();
  std::string out = "[";
  bool first = true;
  for (auto const &e : list) {
    if (!first)
      out += ",";
    first = false;
    // mEnchantType is Enchant::Type, a uchar enum, and mLevel is int.
    out += "{id:" + snbtNum(static_cast<int>(static_cast<uchar>(e.mEnchantType)));
    out += ",level:" + snbtNum(e.mLevel) + "}";
  }
  out += "]";
  sink(ctx, ps(out));
  return true;
  PIER_API_GUARD_END
}

bool api_item_matches(PierStr a, PierStr b) {
  PIER_API_GUARD_BEGIN
  auto oa = bridge::itemFromSnbt(sv(a));
  auto ob = bridge::itemFromSnbt(sv(b));
  if (!oa || !ob)
    return false;
  return oa->matchesItem(*ob);
  PIER_API_GUARD_END
}

bool api_item_get_user_data(PierStr item_snbt, void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto opt = bridge::itemFromSnbt(sv(item_snbt));
  if (!opt || !sink)
    return false;
  // getUserData is inlined away; mUserData is the pointer it returned.
  auto *ud = opt->mUserData.get();
  if (!ud) {
    sink(ctx, ps(std::string_view{"{}"}));
    return true;
  }
  sink(ctx, ps(wireSnbt(*ud)));
  return true;
  PIER_API_GUARD_END
}

/*  Level: biomes, spawn point, save data, weather, pathfinding, sleep  */

bool api_level_get_biome(int32_t dim, int32_t x, int32_t y, int32_t z,
                         void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs || !sink)
    return false;
  // tryGetBiome is inlined away, so the nullable read is gone and only the
  // reference-returning getBiome is left. An unloaded chunk used to report
  // failure here and now answers with whatever that call yields.
  auto const *biome = &bs->getBiome(BlockPos{x, y, z});
  // Biome has no getName(). The id string lives in the public member
  // mHash, a TypedStorage<HashedString>. It is bound to a
  // HashedString const& first and then getString() is called, because
  // going from TypedStorage to HashedString to string to string_view
  // needs an explicit hop: two implicit user-defined conversions are not
  // allowed.
  ::HashedString const &hash = biome->mHash;
  sink(ctx, ps(hash.getString()));
  return true;
  PIER_API_GUARD_END
}

bool api_level_find_path(PierActorId id, int32_t x, int32_t y, int32_t z,
                         void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *actor = bridge::resolveActor(id, bridge::serverLevelReady());
  if (!actor || !sink)
    return false;
  auto navigation =
      actor->getEntityContext().tryGetComponent<NavigationComponent>();
  if (!navigation)
    return false;
  auto path = actor->getLevel().findPath(*actor, x, y, z, *navigation);
  std::string result = "{nodes:[";
  bool reached = false;
  if (path) {
    auto const &nodes = path->mNodes.get();
    // The engine also calls a path to a projected walkable cell Full.
    reached = path->mCompletionType == PathCompletionType::Full &&
              !nodes.empty() && nodes.back().pos.get() == BlockPos{x, y, z};
    bool first = true;
    for (auto const &node : nodes) {
      auto const &p = node.pos.get();
      if (!first)
        result += ',';
      first = false;
      result += "{x:" + snbtNum(p.x) + ",y:" + snbtNum(p.y) +
                ",z:" + snbtNum(p.z) + "}";
    }
  }
  result += reached ? "],reached:1b}" : "],reached:0b}";
  sink(ctx, ps(result));
  return true;
  PIER_API_GUARD_END
}

bool api_level_get_default_spawn(int32_t *x, int32_t *y, int32_t *z) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level || !x || !y || !z)
    return false;
  auto pos = level->getDefaultSpawn();
  *x = pos.x;
  *y = pos.y;
  *z = pos.z;
  return true;
  PIER_API_GUARD_END
}

bool api_level_set_default_spawn(int32_t x, int32_t y, int32_t z) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level)
    return false;
  level->setDefaultSpawn(BlockPos{x, y, z});
  return true;
  PIER_API_GUARD_END
}

bool api_level_save() {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level)
    return false;
  level->save();
  return true;
  PIER_API_GUARD_END
}

/**
 * Builds the key prefix of one chunk.
 *
 * `<chunkX:i32 LE><chunkZ:i32 LE>`, followed by `<dimension:i32 LE>` outside
 * the overworld. The overworld, dim 0, has no third field. Adding it there
 * makes the prefix match no key at all and the caller concludes the chunk was
 * empty to begin with.
 */
std::string chunkKeyPrefix(int32_t dim, int32_t chunk_x, int32_t chunk_z) {
  std::string out;
  auto put_le = [&out](int32_t v) {
    uint32_t u = static_cast<uint32_t>(v);
    out.push_back(static_cast<char>(u & 0xFF));
    out.push_back(static_cast<char>((u >> 8) & 0xFF));
    out.push_back(static_cast<char>((u >> 16) & 0xFF));
    out.push_back(static_cast<char>((u >> 24) & 0xFF));
  };
  put_le(chunk_x);
  put_le(chunk_z);
  if (dim != 0)
    put_le(dim);
  return out;
}

bool isChunkSuffix(std::string_view suffix) {
  if (suffix.empty())
    return false;
  auto tag = static_cast<LevelChunkTag>(suffix.front());
  return magic_enum::enum_contains(tag) &&
         suffix.size() == (tag == LevelChunkTag::SubChunkPrefix ? 2 : 1);
}

struct ChunkKeySuffix {
  char tag;
  std::optional<char> subchunk;
};

template <class Visitor>
int32_t visitChunkKeys(LevelStorage &storage, std::string const &prefix,
                       Visitor visit) {
  std::vector<ChunkKeySuffix> suffixes;
  // Bedrock strips the prefix in its callback. Longer suffixes in an overworld
  // scan belong to other dimensions at the same chunk coordinates.
  storage.forEachKeyWithPrefix(prefix, DBHelpers::Category::Chunk,
                               [&](std::string_view suffix, std::string_view) {
                                 if (isChunkSuffix(suffix)) {
                                   auto y = suffix.size() == 2
                                                ? std::optional{suffix[1]}
                                                : std::nullopt;
                                   suffixes.push_back({suffix[0], y});
                                 }
                               });
  // End the storage iteration before a visitor can modify the database.
  std::string key = prefix;
  for (auto const &suffix : suffixes) {
    key.resize(prefix.size());
    key.push_back(suffix.tag);
    if (suffix.subchunk)
      key.push_back(*suffix.subchunk);
    visit(key);
  }
  return static_cast<int32_t>(suffixes.size());
}

int32_t api_level_delete_chunk_keys(int32_t dim, int32_t chunk_x,
                                    int32_t chunk_z) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level || !level->hasLevelStorage())
    return -1;
  if (auto live = bridge::loadedDimension(dim, level);
      live && live->getBlockSourceFromMainChunkSource().hasChunk(
                  ChunkPos{chunk_x, chunk_z}, true))
    return -1;
  auto &storage = level->getLevelStorage();
  return visitChunkKeys(storage, chunkKeyPrefix(dim, chunk_x, chunk_z),
                        [&](std::string const &key) {
                          storage.deleteData(key, DBHelpers::Category::Chunk);
                        });
  PIER_API_GUARD_END_VAL(-1)
}

bool looksLikeChunkKey(std::string_view key) {
  if (key.size() == 9 || key.size() == 10)
    return isChunkSuffix(key.substr(8));
  if (key.size() == 13 || key.size() == 14)
    return isChunkSuffix(key.substr(12));
  return false;
}

int32_t api_level_chunk_keys(int32_t dim, int32_t chunk_x, int32_t chunk_z,
                             void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level || !level->hasLevelStorage() || !sink)
    return -1;
  return visitChunkKeys(level->getLevelStorage(),
                        chunkKeyPrefix(dim, chunk_x, chunk_z),
                        [&](std::string const &key) { sink(ctx, ps(key)); });
  PIER_API_GUARD_END_VAL(-1)
}

/**
 * Deletes one key of the chunk category as given.
 *
 * The content of the key is not interpreted. That is what makes erasing a whole
 * chunk safe: it requires no understanding of the subchunk palette or the bit
 * packing format.
 */
bool api_level_delete_key(PierStr key) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level || !level->hasLevelStorage() || key.len == 0)
    return false;
  // Only keys matching the chunk key layout are accepted. Accepting any
  // key would let a single mistaken call erase anything in the save,
  // including player_*, scoreboard, portals and
  // LevelChunkMetaDataDictionary.
  if (!looksLikeChunkKey(sv(key))) {
    hostLogger().error("[api] {}", pier::trf("api.gap_fill.1", key.len));
    return false;
  }
  // `deleteData` takes a `std::string const&`. The temporary lives to the
  // end of this statement and the deletion is committed synchronously
  // into the write batch.
  level->getLevelStorage().deleteData(toString(key),
                                      ::DBHelpers::Category::Chunk);
  return true;
  PIER_API_GUARD_END
}

/**
 * Whether the chunks covering this area are loaded.
 *
 * The signature is a center plus a radius and not two corners, because this
 * version of BlockSource::hasChunksAt has only the
 * (BlockPos const&, int, bool) overload, so the caller's box is converted.
 *
 * The radius is shrunk by one. A chunk loads as a whole, so any point inside
 * answers for the whole chunk. At the full radius a 16-wide box exactly touches
 * the first cell of the neighboring chunk, so a loaded neighbor reads as a
 * loaded chunk here and the erase never finds its moment.
 *
 * The third argument, ignoreClientChunk, is true: the question is whether the
 * server holds data here, and a client cache says nothing about it. */
int32_t api_level_chunks_loaded(int32_t dim, int32_t min_x, int32_t min_z,
                                int32_t max_x, int32_t max_z) {
  PIER_API_GUARD_BEGIN
  auto *bs = bridge::blockSourceOf(dim, bridge::serverLevelReady());
  if (!bs)
    return -1;
  int32_t cx = (min_x + max_x) / 2;
  int32_t cz = (min_z + max_z) / 2;
  int32_t half_x = (max_x - min_x) / 2;
  int32_t half_z = (max_z - min_z) / 2;
  int32_t r = half_x < half_z ? half_x : half_z;
  if (r > 0)
    --r; // Shrink by one so the neighbor is not touched
  if (r < 0)
    r = 0;
  // y is taken at ground level. A chunk loads as a full column so the
  // value of y does not change the answer, but an out-of-range y makes
  // some versions return false outright.
  BlockPos at{cx, 0, cz};
  return bs->hasChunksAt(at, r, true) ? 1 : 0;
  // -1 is the agreed failure value of this family. 0 would be read
  // as a real answer.
  PIER_API_GUARD_END_VAL(-1)
}

/**
 * The connection id of a player.
 *
 * It must be the same number `connId = id.getHash()` produces in PacketHooks.
 * That one is what a packet interception callback sees and this one is what a
 * lookup by name returns. If they disagree, rewriting the packets of one
 * player quietly rewrites nothing.
 */
uint64_t api_player_conn_id(PierPlayerSel who) {
  PIER_API_GUARD_BEGIN
  Player *p = bridge::resolvePlayer(who, bridge::serverLevelReady());
  if (!p)
    return 0;
  return static_cast<uint64_t>(p->getNetworkIdentifier().getHash());
  PIER_API_GUARD_END
}

bool api_level_get_sleep_status(void *ctx, PierStrSink sink) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level || !sink)
    return false;
  // PlayerSleepStatus carries the current sleeping count, the required count,
  // and the engine's result for whether the sleep condition is met. The ABI
  // exposes that result plus the total and sleeping player counts.
  auto const ss = level->getSleepStatus();
  int const totalPlayers = level->getActivePlayerCount();
  int const activeSleeping = ss.mSleepingPlayerCount;
  // An empty world has a zero-player quorum, so mAbleToSleep alone can be true
  // even though nobody is sleeping. Do not report that as a sleeping world.
  bool const sleeping = totalPlayers > 0 && ss.mAbleToSleep;
  std::string snbt = "{sleeping:" + std::string(sleeping ? "1b" : "0b");
  snbt += ",total_players:" + snbtNum(totalPlayers);
  snbt += ",active_sleeping:" + snbtNum(activeSleeping) + "}";
  sink(ctx, ps(snbt));
  return true;
  PIER_API_GUARD_END
}

bool api_level_update_weather(float rain_level, int32_t rain_time,
                              float lightning_level, int32_t lightning_time) {
  PIER_API_GUARD_BEGIN
  auto *level = bridge::serverLevelReady();
  if (!level)
    return false;
  level->updateWeather(rain_level, rain_time, lightning_level, lightning_time);
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.player_get_carried_item = &api_player_get_carried_item;
  api.player_get_item = &api_player_get_item;
  api.player_set_item = &api_player_set_item;
  api.player_get_equipment = &api_player_get_equipment;
  api.player_get_cooldown = &api_player_get_cooldown;
  api.player_start_cooldown = &api_player_start_cooldown;
  api.player_get_network_status = &api_player_get_network_status;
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
  api.block_set_state = &api_block_set_state;
  api.block_get_collision_shape = &api_block_get_collision_shape;
  api.item_get_enchants = &api_item_get_enchants;
  api.item_matches = &api_item_matches;
  api.item_get_user_data = &api_item_get_user_data;
  api.level_get_biome = &api_level_get_biome;
  api.level_find_path = &api_level_find_path;
  api.level_get_default_spawn = &api_level_get_default_spawn;
  api.level_set_default_spawn = &api_level_set_default_spawn;
  api.level_save = &api_level_save;
  api.level_delete_chunk_keys = &api_level_delete_chunk_keys;
  api.level_chunk_keys = &api_level_chunk_keys;
  api.level_delete_key = &api_level_delete_key;
  api.level_chunks_loaded = &api_level_chunks_loaded;
  api.player_conn_id = &api_player_conn_id;
  api.level_get_sleep_status = &api_level_get_sleep_status;
  api.level_update_weather = &api_level_update_weather;
}

spi::SlotPackReg reg{{"gap-fill", &fill}};
} // namespace
} // namespace pier::api_impl
