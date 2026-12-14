/** core/Enrich.cpp: turns reflection pointer stubs into ABI fields.
 * LeviLamina serializes unhandled reference fields as a C++ type and process
 * pointer, neither of which can cross the ABI. The matcher accepts Actor-family
 * stubs regardless of their static type and dereferences only addresses in the
 * live player table; other stubs remain untouched.
 */
#include "pier/api/bridge.h"
#include "pier/support/snbt.h"

#include <cmath>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

#include "ll/api/event/player/PlayerEvent.h"
#include "ll/api/event/player/PlayerInteractBlockEvent.h"
#include "ll/api/event/player/PlayerUseItemEvent.h"
#include "ll/api/event/world/SpawnMobEvent.h"
#include "mc/common/Globals.h"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/nbt/CompoundTag.h"
#include "mc/deps/nbt/ListTag.h"
#include "mc/deps/nbt/StringTag.h"
#include "mc/legacy/ActorUniqueID.h"
#include "mc/platform/UUID.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorDamageSource.h"
#include "mc/world/actor/ActorDefinitionIdentifier.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/item/SaveContextFactory.h"
#include "mc/world/level/BlockPos.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockType.h"
#include "mc/world/level/dimension/Dimension.h"

namespace pier::bridge {
namespace {
/** Address table of online players. Only a pointer listed here is
 *  dereferenced. */
std::unordered_set<uintptr_t> livePlayerAddrs() {
  std::unordered_set<uintptr_t> addrs;
  auto *level = levelReady();
  if (!level)
    return addrs;
  level->forEachPlayer([&](Player &p) {
    addrs.insert(reinterpret_cast<uintptr_t>(&p));
    return true;
  });
  return addrs;
}

struct Stub {
  std::string key;
  std::string type;
  uintptr_t addr;
};

/** The block coordinates an event is about, whatever shape they arrived in.
 *
 *  A hook written here emits `x`, `y` and `z` at the top level. A LeviLamina
 *  registry event is serialized by reflection, and its `mPos` becomes a nested
 *  object. Reading only the flat shape is what makes an injection that looks
 *  right do nothing at all on exactly the events that need it -- break, place
 * and interact are all registry events.
 *
 *  `_player` is skipped: its `pos` is where the player stands, not what they
 *  touched, and using it would name the block under their feet.
 *
 *  Only an unambiguous answer is returned. Two nested triples mean the event
 * has a from and a to, and picking either is a guess this cannot make. */
std::optional<BlockPos> eventBlockPos(CompoundTag const &data) {
  auto triple = [](CompoundTag const &o) -> std::optional<BlockPos> {
    if (!o.contains("x") || !o.contains("y") || !o.contains("z"))
      return std::nullopt;
    auto num = [&](char const *k) -> std::optional<int> {
      auto const &v = o.at(k);
      if (v.is_number_integer())
        return static_cast<int>(static_cast<int64_t>(v));
      if (v.is_number_float())
        return static_cast<int>(std::floor(static_cast<double>(v)));
      return std::nullopt;
    };
    auto x = num("x"), y = num("y"), z = num("z");
    if (!x || !y || !z)
      return std::nullopt;
    return BlockPos{*x, *y, *z};
  };

  if (auto flat = triple(data))
    return flat;

  // LeviLamina writes a BlockPos member of its own events as a list of three
  // numbers (`pos: [x, y, z]`), not as an object, so both shapes are read.
  auto list = [](CompoundTagVariant const &v) -> std::optional<BlockPos> {
    if (!v.is_array() || v.size() != 3)
      return std::nullopt;
    int xyz[3]{};
    for (size_t i = 0; i < 3; ++i) {
      auto const &e = v[i];
      if (e.is_number_integer())
        xyz[i] = static_cast<int>(static_cast<int64_t>(e));
      else if (e.is_number_float())
        xyz[i] = static_cast<int>(std::floor(static_cast<double>(e)));
      else
        return std::nullopt;
    }
    return BlockPos{xyz[0], xyz[1], xyz[2]};
  };

  std::optional<BlockPos> found;
  for (auto const &entry : data.mTags) {
    if (entry.first == "_player")
      continue;
    std::optional<BlockPos> nested;
    if (entry.second.is_object())
      nested = triple(entry.second.get<CompoundTag>());
    else if (entry.second.is_array())
      nested = list(entry.second);
    if (!nested)
      continue;
    if (found)
      return std::nullopt; // Ambiguous: a from and a to.
    found = nested;
  }
  return found;
}

std::vector<Stub> findStubs(CompoundTag const &data) {
  std::vector<Stub> out;
  for (auto const &entry : data.mTags) {
    auto const &value = entry.second;
    if (!value.is_object())
      continue;
    auto const &obj = value.get<CompoundTag>();
    if (!obj.contains("_type_") || !obj.contains("_pointer_"))
      continue;

    auto const &typeVar = obj.at("_type_");
    auto const &ptrVar = obj.at("_pointer_");
    if (!typeVar.is_string() || !ptrVar.is_number())
      continue;

    auto addr = static_cast<uintptr_t>(static_cast<int64_t>(ptrVar));
    // Drop anything that is plainly not a valid object address, meaning
    // near the null page or not 8-byte aligned.
    if (addr < 0x10000 || (addr & 0x7) != 0)
      continue;
    out.push_back({entry.first, std::string(std::string_view(typeVar)), addr});
  }
  return out;
}

bool isActorLike(std::string_view type) {
  return type == "Player" || type == "ServerPlayer" || type == "Mob" ||
         type == "Actor";
}

/** The engine's actor type number of an entity identifier, whose bits say
 * whether it is a mob, a monster, an animal or a water animal. A vanilla
 * identifier may resolve only without its namespace, so both spellings are
 * tried; 0 is what an unknown name gives. The same lookup lists the entity
 * registry, in world/Registry.cpp. */
std::int64_t actorTypeOf(std::string const &id) {
  auto const type = static_cast<std::int64_t>(EntityTypeFromString(id));
  if (type != 0)
    return type;
  auto const colon = id.find(':');
  if (colon == std::string::npos)
    return 0;
  return static_cast<std::int64_t>(EntityTypeFromString(id.substr(colon + 1)));
}

/** The `_identifier` object. `canonical` is the name without the initialization
 * event that `full` can carry after it, and `type` is the engine's own
 * classification of that name, so a consumer need not keep a list of hostile
 * names of its own. */
CompoundTagVariant describeIdentifier(std::string const &full,
                                      std::string const &ns,
                                      std::string const &name,
                                      std::string const &canonical) {
  return CompoundTagVariant::object(
      {{"full", CompoundTagVariant(full)},
       {"namespace", CompoundTagVariant(ns)},
       {"name", CompoundTagVariant(name)},
       {"canonical", CompoundTagVariant(canonical)},
       {"type", CompoundTagVariant(actorTypeOf(canonical))}});
}

/** `uid` is the ActorUniqueID every actor slot takes, so a consumer can act on
 * the actor named here. A player also carries `xuid` and `realName`, because
 * `name` is the name tag and a plugin may have changed it. */
CompoundTagVariant describeActor(Actor &a) {
  auto const uid =
      CompoundTagVariant(static_cast<int64_t>(a.getOrCreateUniqueID().rawID));
  auto const dim = CompoundTagVariant(static_cast<int>(a.getDimensionId()));
  if (a.isPlayer()) {
    auto &p = static_cast<Player &>(a);
    return CompoundTagVariant::object(
        {{"uid", uid},
         {"type", CompoundTagVariant(p.getTypeName())},
         {"name", CompoundTagVariant(p.getNameTag())},
         {"isPlayer", CompoundTagVariant(true)},
         {"dim", dim},
         {"xuid", CompoundTagVariant(p.getXuid())},
         {"realName", CompoundTagVariant(p.getRealName())}});
  }
  return CompoundTagVariant::object(
      {{"uid", uid},
       {"type", CompoundTagVariant(a.getTypeName())},
       {"name", CompoundTagVariant(a.getNameTag())},
       {"isPlayer", CompoundTagVariant(false)},
       {"dim", dim}});
}

/**
 * `{cause, attacker?, attackerUid?, projectile?, projectileUid?}` for a damage
 * source.
 *
 * The attacker is the actor responsible: for a projectile, the one that fired
 * it. A projectile source is a child entity source, whose getEntityUniqueID()
 * is the shooter and getDamagingEntityUniqueID() the projectile; any other
 * entity source names the attacker through getDamagingEntityUniqueID().
 * LegacyScriptEngine and iListenAttentively resolve it the same way. The uid is
 * written even when the actor is already gone, so a kill by a despawned arrow
 * still names its shooter's id and an absent `attacker` is never read as "no
 * attacker".
 */
CompoundTag describeSource(ActorDamageSource const &src) {
  CompoundTag out;
  out["cause"] = CompoundTagVariant(static_cast<int>(src.mCause));
  if (!src.isEntitySource())
    return out;

  auto *level = levelReady();
  bool const child = src.isChildEntitySource();
  ActorUniqueID const attackerId =
      child ? src.getEntityUniqueID() : src.getDamagingEntityUniqueID();
  out["attackerUid"] =
      CompoundTagVariant(static_cast<int64_t>(attackerId.rawID));
  if (auto *attacker =
          level ? level->fetchEntity(attackerId, false) : nullptr) {
    out["attacker"] = describeActor(*attacker);
  }
  if (child) {
    ActorUniqueID const projectileId = src.getDamagingEntityUniqueID();
    out["projectileUid"] =
        CompoundTagVariant(static_cast<int64_t>(projectileId.rawID));
    if (auto *projectile =
            level ? level->fetchEntity(projectileId, false) : nullptr) {
      out["projectile"] = describeActor(*projectile);
    }
  }
  return out;
}
} // namespace

std::string enrichEventData(CompoundTag const &data,
                            ll::event::Event const &event) {
  auto stubs = findStubs(data);

  CompoundTag copy = data;
  bool changed = false;
  bool haveDim = copy.contains("dim");
  // Use the actual event type rather than the serialized (possibly de-inlined)
  // id.
  auto const *hit =
      dynamic_cast<ll::event::PlayerInteractBlockEvent const *>(&event);
  auto const *use = dynamic_cast<ll::event::PlayerUseItemEvent const *>(&event);
  auto const *spawn = dynamic_cast<ll::event::SpawnedMobEvent const *>(&event);
  auto const *playerEvent =
      dynamic_cast<ll::event::PlayerEvent const *>(&event);
  if (stubs.empty() && !playerEvent && !spawn)
    return wireSnbt(data);
  bool const interact = hit != nullptr;
  bool const useItem = use != nullptr;

  // The live player table is built only when an Actor stub is actually present.
  // Most events have no player field at all and building it every time is pure
  // waste.
  std::unordered_set<uintptr_t> live;
  bool liveReady = false;
  auto isLivePlayer = [&](uintptr_t addr) -> bool {
    if (!liveReady) {
      live = livePlayerAddrs();
      liveReady = true;
    }
    return live.find(addr) != live.end();
  };

  // An unresolved stub must leave a trace. Contract §5.1 requires that "cannot
  // be determined" and "the answer is no" be different values. A consumer runs
  // unwrap_or(0) on a missing dim and reads it as the overworld, which is the
  // exact shape of the incident where land protection in a custom dimension was
  // bypassed.
  std::vector<std::string> unresolved;

  // A non-player Actor, as in ActorHurt or MobDie where the subject is a mob,
  // is dereferenced only when the runtime entity table lists it. Events are
  // dispatched synchronously inside the engine call stack, so at that moment it
  // is certainly alive. A pointer absent from the table is never touched.
  // Linear scan, no allocation, and only when a non-player stub appears. The
  // player whose event this is, once one is resolved. It is what `block` and
  // `item` below are read through, and both are worth having only for a player:
  // a permission node names a person.
  Player *subject = nullptr;
  // Connect/join can precede insertion in the live-player table. The typed
  // event owns a synchronous reference for this callback; never trust an
  // arbitrary NBT address.
  std::vector<Actor *> actors;
  bool actorsReady = false;
  auto liveActor = [&](uintptr_t addr) -> Actor * {
    if (!actorsReady) {
      if (auto *level = bridge::levelReady())
        actors = level->getRuntimeActorList();
      actorsReady = true;
    }
    for (auto *a : actors) {
      if (reinterpret_cast<uintptr_t>(a) == addr)
        return a;
    }
    return nullptr;
  };

  for (auto const &stub : stubs) {
    if (isActorLike(stub.type)) {
      // Only a pointer to a currently online player is dereferenced. Another
      // Actor pointer is touched only on a hit in the runtime entity table,
      // since a mob may be destroyed within this tick.
      Player *typedSelf =
          (stub.key == "self" && playerEvent) ? &playerEvent->self() : nullptr;
      if (!typedSelf && !isLivePlayer(stub.addr)) {
        if (auto *actor = liveActor(stub.addr)) {
          copy["_" + stub.key] = describeActor(*actor);
          if (stub.key == "self" && !haveDim) {
            copy["dim"] =
                CompoundTagVariant(static_cast<int>(actor->getDimensionId()));
            haveDim = true;
          }
          changed = true;
        } else {
          unresolved.push_back(stub.key);
        }
        continue;
      }
      auto *player =
          typedSelf ? typedSelf : reinterpret_cast<Player *>(stub.addr);
      if (!player)
        continue;

      if (stub.key == "self") {
        subject = player;
        Vec3 const &ppos = player->getPosition();
        copy["_player"] = CompoundTagVariant::object(
            {{"name", CompoundTagVariant(player->getRealName())},
             {"xuid", CompoundTagVariant(player->getXuid())},
             {"uuid", CompoundTagVariant(player->getUuid().asString())},
             {"pos", CompoundTagVariant::object(
                         {{"x", CompoundTagVariant(
                                    static_cast<int>(std::floor(ppos.x)))},
                          {"y", CompoundTagVariant(
                                    static_cast<int>(std::floor(ppos.y)))},
                          {"z", CompoundTagVariant(
                                    static_cast<int>(std::floor(ppos.z)))}})}});
        if (!haveDim) {
          copy["dim"] =
              CompoundTagVariant(static_cast<int>(player->getDimensionId()));
          haveDim = true;
        }
      } else {
        copy["_" + stub.key] = describeActor(*player);
      }
      changed = true;
      continue;
    }

    if (stub.type == "ActorDefinitionIdentifier") {
      if (auto *id = reinterpret_cast<ActorDefinitionIdentifier *>(stub.addr)) {
        copy["_identifier"] = describeIdentifier(
            id->mFullName.get(), id->mNamespace.get(), id->mIdentifier.get(),
            id->mCanonicalName->getString());
        changed = true;
      }
      continue;
    }

    if (stub.type == "ActorDamageSource") {
      // mCause is read because ActorDamageSource declares no getCause().
      // ActorDamageCause is an enum, so by the collapse rules in
      // tools/typed-storage.py the member is that enum itself and writing
      // .get() is compile error C2228.
      if (auto *src = reinterpret_cast<ActorDamageSource const *>(stub.addr)) {
        copy["_" + stub.key] = describeSource(*src);
        changed = true;
      }
      continue;
    }

    if (stub.type == "BlockSource") {
      // The WorldEvent family, such as SpawningMobEvent, FireSpreadEvent and
      // BlockChangedEvent, has no player field, so dim can only come from
      // here.
      if (!haveDim) {
        if (auto *bs = reinterpret_cast<BlockSource *>(stub.addr)) {
          // mDimension holds a Dimension&, and TypedStorage has a
          // collapse specialization for references, so writing .get() is
          // compile error C2039. A named reference is taken first rather
          // than chaining member access, because operator-> is not
          // guaranteed when a reference is stored. The id comes from
          // getDimensionId().mValue rather than mId directly, whose
          // TypedStorage shape is unverified and not worth one saved
          // virtual call.
          Dimension &dim = bs->mDimension;
          copy["dim"] = CompoundTagVariant(dim.getDimensionId().mValue);
          haveDim = true;
          changed = true;
        }
      }
      continue;
    }

    if (stub.type == "Block") {
      if (interact && stub.key == "block")
        continue;
      if (auto *b = reinterpret_cast<Block const *>(stub.addr)) {
        CompoundTag info;
        info["name"] = b->getTypeName();
        copy["_" + stub.key] = std::move(info);
        changed = true;
      }
      continue;
    }

    if (stub.type == "ItemStack" || stub.type == "ItemStackBase") {
      if ((interact || useItem) && stub.key == "item")
        continue;
      if (auto *it = reinterpret_cast<ItemStackBase const *>(stub.addr)) {
        CompoundTag info;
        info["name"] = it->getTypeName();
        copy["_" + stub.key] = std::move(info);
        changed = true;
      }
      continue;
    }
  }

  // On connect/load the player need not have a reflected self pointer or be in
  // the live table.
  if (playerEvent && !subject) {
    subject = &playerEvent->self();
    CompoundTag self;
    self["name"] = subject->getRealName();
    self["xuid"] = subject->getXuid();
    self["uuid"] = subject->getUuid().asString();
    copy["_player"] = std::move(self);
    copy["dim"] = static_cast<int>(subject->getDimensionId());
    changed = true;
  }
  ItemStack const *used = nullptr;
  if (hit) {
    used = &hit->item();
    CompoundTag target;
    if (auto block = hit->block()) {
      target["name"] = block->getTypeName();
      target["display_name"] = block->buildDescriptionName();
      target["variant"] = block->getBlockType().getVariant(*block);
    }
    copy["_block"] = std::move(target);
    changed = true;
  } else if (use) {
    used = &use->item();
  } else if (spawn) {
    if (auto mob = spawn->mob())
      copy["_spawned"] = describeActor(*mob);
    else
      copy["_spawned"] = CompoundTag{};
    changed = true;
  }

  if (used) {
    CompoundTag item;
    item["name"] = used->getTypeName();
    if (auto stack = used->save(*SaveContextFactory::createCloneSaveContext()))
      item["stack"] = std::move(*stack);
    copy["_item"] = std::move(item);
    changed = true;
  }

  // A spawn names its entity as a reference stub in some LeviLamina builds and
  // as plain text in others. Plain text gets the same `_identifier`, so a
  // consumer reads one shape. Only the spawn events carry `naturalSpawn`, which
  // keeps another event's own `identifier` field from being taken for an entity
  // name.
  if (!copy.contains("_identifier") && copy.contains("naturalSpawn") &&
      copy.contains("identifier") && copy.at("identifier").is_string()) {
    std::string const full{std::string_view(copy.at("identifier"))};
    std::string const canonical = full.substr(0, full.find('<'));
    auto const colon = canonical.find(':');
    copy["_identifier"] = describeIdentifier(
        full,
        colon == std::string::npos ? std::string{} : canonical.substr(0, colon),
        colon == std::string::npos ? canonical : canonical.substr(colon + 1),
        canonical);
    changed = true;
  }

  // `block` and `item` name what an event touched, which the payload otherwise
  // never says. They are read here because the events needing them are
  // LeviLamina's own and have no hook in this repository to extend. Absent
  // rather than empty on failure: an invented name is indistinguishable from a
  // real one, and a rule keyed on it fires on the wrong block.
  if (subject != nullptr) {
    if (!copy.contains("block")) {
      if (auto at = eventBlockPos(copy)) {
        auto &region = subject->getDimensionBlockSource();
        copy["block"] =
            CompoundTagVariant(std::string{region.getBlock(*at).getTypeName()});
        // The flat coordinates the catalog lists for these events, when the
        // event carried its position only as a list or an object.
        if (!copy.contains("x") && !copy.contains("y") && !copy.contains("z")) {
          copy["x"] = CompoundTagVariant(at->x);
          copy["y"] = CompoundTagVariant(at->y);
          copy["z"] = CompoundTagVariant(at->z);
        }
        changed = true;
      }
    }
    if (!copy.contains("item")) {
      // The item in hand at the moment the event fires. For a use or a place
      // that is what was used; for a break it is the tool, which is why a
      // consumer subdividing a break keys on `block` instead. An empty hand is
      // air, which is a fact about the hand and not an invented name.
      auto const &held = subject->getSelectedItem();
      copy["item"] =
          CompoundTagVariant(held.isNull() ? std::string{"minecraft:air"}
                                           : std::string{held.getTypeName()});
      changed = true;
    }
  }

  if (!unresolved.empty()) {
    // An explicit marker, so a consumer fails closed instead of reading the
    // absence as the overworld.
    ListTag list;
    for (auto const &k : unresolved)
      list.add(std::make_unique<StringTag>(k));
    copy["_unresolved"] = std::move(list);
    changed = true;
  }
  return wireSnbt(changed ? copy : data);
}
} // namespace pier::bridge
