/** actors/ActorVerbs.cpp: one slot per actor verb, each with typed parameters
 *  (contract section 2).
 */
#include <charconv>
#include <cmath>
#include <limits>
#include <span>
#include <string>
#include <utility>

#include "mc/deps/core/math/Vec2.h"
#include "mc/deps/core/math/Vec3.h"
#include "mc/deps/core/string/HashedString.h"
#include "mc/deps/nbt/CompoundTag.h"
#include "mc/deps/vanilla_components/StateVectorComponent.h"
#include "mc/entity/components/ActorRotationComponent.h"
#include "mc/entity/components/FreezingComponent.h"
#include "mc/entity/components/PersistentComponent.h"
#include "mc/entity/components/SynchedActorDataComponent.h"
#include "mc/entity/utilities/ActorMobilityUtils.h"
#include "mc/legacy/ActorUniqueID.h"
#include "mc/util/VariantParameterList.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorDataIDs.h"
#include "mc/world/actor/ActorDefinitionIdentifier.h"
#include "mc/world/actor/ActorFlags.h"
#include "mc/world/actor/Mob.h"
#include "mc/world/actor/SynchedActorDataEntityWrapper.h"
#include "mc/world/actor/player/Player.h"
#include "mc/world/actor/provider/SynchedActorDataAccess.h"
#include "mc/world/attribute/Attribute.h"
#include "mc/world/attribute/AttributeInstance.h"
#include "mc/world/attribute/AttributeInstanceConstRef.h"
#include "mc/world/attribute/BaseAttributeMap.h"
#include "mc/world/attribute/SharedAttributes.h"
#include "mc/world/effect/MobEffect.h"
#include "mc/world/effect/MobEffectInstance.h"
#include "mc/world/item/ItemStack.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Level.h"
#include "mc/world/level/Spawner.h"

#ifndef PIER_BUILD_CLIENT
#include "mc/server/commands/CurrentCmdVersion.h"
#include "mc/server/commands/standard/TeleportCommand.h"
#include "mc/server/commands/standard/TeleportTarget.h"
#include "mc/util/rotation_command_utils/RotationData.h"
#include "mc/world/level/ChangeDimensionRequest.h"
#endif

#include "sdk/abi.h"

#include "actor_shared.h"
#include "pier/api/bridge.h"
#include "pier/host/spi.h"
#include "pier/support/guard.h"
#include "pier/support/snbt.h"
#include "pier/support/str.h"

namespace pier::api_impl {
namespace {
bool setMetadataInt(Actor &actor, ActorDataIDs field, double value) {
  if (!(value >= std::numeric_limits<int>::min() &&
        value <= std::numeric_limits<int>::max()) ||
      std::trunc(value) != value)
    return false;
  auto *item = metadataItem(actor, field);
  if (!item)
    return false;
  auto data = item->getData<int>();
  if (!data)
    return false;
  auto next = static_cast<int>(value);
  if (*data != next) {
    *data = next;
    actor.mEntityData->mData.get()->mData->mDirtyFlags->set(
        static_cast<ushort>(field));
  }
  return true;
}

using AttributeGetter = Attribute const &(*)();

/** The attributes the engine declares as statics, which are the ones the
 * attribute verbs can name. Every other attribute is built at runtime from an
 * entity definition and has no static to reach it by. */
std::span<AttributeGetter const> knownAttributes() {
  static AttributeGetter const kAll[] = {
      &SharedAttributes::ABSORPTION,
      &SharedAttributes::ATTACK_DAMAGE,
      &SharedAttributes::FOLLOW_RANGE,
      &SharedAttributes::HEALTH,
      &SharedAttributes::JUMP_STRENGTH,
      &SharedAttributes::KNOCKBACK_RESISTANCE,
      &SharedAttributes::LAVA_MOVEMENT_SPEED,
      &SharedAttributes::LUCK,
      &SharedAttributes::MOVEMENT_SPEED,
      &SharedAttributes::UNDERWATER_MOVEMENT_SPEED,
      &Player::EXHAUSTION,
      &Player::EXPERIENCE,
      &Player::HUNGER,
      &Player::LEVEL,
      &Player::SATURATION};
  return kAll;
}

/** Matched exactly against the attribute's own name, such as
 * "minecraft:health". */
Attribute const *attributeNamed(std::string_view name) {
  for (auto get : knownAttributes()) {
    auto const &attribute = get();
    if (std::string_view{attribute.mName->mStr} == name)
      return &attribute;
  }
  return nullptr;
}

/** The instance an actor holds for `attribute`, or nullptr when it has none. */
AttributeInstance const *instanceOf(Actor &actor, Attribute const &attribute) {
  auto const ref = actor.getAttribute(attribute);
  return static_cast<AttributeInstance const *>(ref.mPtr);
}

std::string jsonNumber(float v) {
  return std::to_string(static_cast<double>(v));
}

bool api_actor_kill(PierActorId id) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->kill();
  return true;
  PIER_API_GUARD_END
}

bool api_actor_despawn(PierActorId id) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->despawn();
  return true;
  PIER_API_GUARD_END
}

bool api_actor_heal(PierActorId id, int32_t amount) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->heal(static_cast<int>(amount));
  return true;
  PIER_API_GUARD_END
}

bool api_actor_set_on_fire(PierActorId id, int32_t seconds) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->setOnFire(static_cast<int>(seconds));
  return true;
  PIER_API_GUARD_END
}

bool api_actor_teleport(PierActorId id, int32_t dim, double x, double y,
                        double z) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    // The same gate player_teleport uses. The dimension bridge must be
    // able to build the instance and the id the engine reports must
    // match the request, otherwise a chunk thread throws an uncaught
    // exception and the process fastfails.
    if (!bridge::blockSourceOf(dim))
      return false;
    auto const to = DimensionType{dim};
    Vec3 const pos{(float)x, (float)y, (float)z};
#ifndef PIER_BUILD_CLIENT
    if (actor->getDimensionId() != to && !actor->isPlayer()) {
      // LeviLamina's Actor::teleport uses command version 1. Use Bedrock's
      // current cross-dimension teleport semantics for non-player actors.
      constexpr int version = static_cast<int>(CurrentCmdVersion::Latest);
      TeleportCommand::applyTarget(
          *actor,
          TeleportCommand::computeTarget(*actor, pos, nullptr, to, std::nullopt,
                                         version),
          version, false);
      return true; // Arrival is confirmed by observing the actor on a later
                   // tick.
    }
#endif
    // Keep the previous player, same-dimension and client paths unchanged.
    actor->teleport(pos, to, actor->getRotation());
    return true;
  }
  PIER_API_GUARD_END
}

bool api_actor_set_name_tag(PierActorId id, PierStr name) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->setNameTag(toString(name));
  return true;
  PIER_API_GUARD_END
}

bool api_actor_add_tag(PierActorId id, PierStr tag, void *ctx,
                       PierStrSink out) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    bool ok = actor->addTag(toString(tag));
    out(ctx, ps(std::string_view{ok ? "1" : "0"}));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_actor_remove_tag(PierActorId id, PierStr tag, void *ctx,
                          PierStrSink out) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    bool ok = actor->removeTag(toString(tag));
    out(ctx, ps(std::string_view{ok ? "1" : "0"}));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_actor_has_tag(PierActorId id, PierStr tag, void *ctx,
                       PierStrSink out) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    bool has = actor->hasTag(toString(tag));
    out(ctx, ps(std::string_view{has ? "1" : "0"}));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_actor_add_effect(PierActorId id, PierStr effect, int32_t ticks,
                          int32_t amplifier, bool visible) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    auto *found = MobEffect::getByName(toString(effect));
    if (!found)
      return false;
    // 26.51 exports the two-argument constructor again and declares the
    // default one without defining it, so an empty instance no longer
    // links. Build it through the engine's constructor and assign the
    // two fields it does not take.
    MobEffectInstance inst{found->mId,
                           ::EffectDuration{static_cast<int>(ticks)}};
    inst.mAmplifier = static_cast<int>(amplifier);
    inst.mEffectVisible = visible;
    actor->addEffect(inst);
    return true;
  }
  PIER_API_GUARD_END
}

bool api_actor_remove_effect(PierActorId id, PierStr effect) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    auto *found = MobEffect::getByName(toString(effect));
    if (!found)
      return false;
    actor->removeEffect(static_cast<int>(found->mId));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_actor_clear_effects(PierActorId id) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->removeAllEffects();
  return true;
  PIER_API_GUARD_END
}

bool api_actor_hurt(PierActorId id, float damage) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    // Through Actor::hurtByCause, which takes an ActorDamageCause and
    // keeps the engine's damage accounting intact. Damage is applied by
    // Actor* and not by name, so it works for any actor and no player
    // name has to be concatenated into a quoted command, where a quote
    // in the name would tear the command apart. Override is generic
    // damage attributed to no particular source, which is exactly the
    // meaning of this slot: the caller supplied only an amount.
    return actor->hurtByCause(
        static_cast<float>(damage),
        ::SharedTypes::Legacy::ActorDamageCause::Override);
  }
  PIER_API_GUARD_END
}

bool api_actor_attribute_get(PierActorId id, PierStr name, void *ctx,
                             PierStrSink out) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    auto const *attribute = attributeNamed(sv(name));
    auto const *instance = attribute ? instanceOf(*actor, *attribute) : nullptr;
    if (!instance)
      return false;
    out(ctx, ps(jsonNumber(instance->mCurrentValue)));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_actor_attribute_info(PierActorId id, PierStr name, void *ctx,
                              PierStrSink out) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    auto const *attribute = attributeNamed(sv(name));
    auto const *instance = attribute ? instanceOf(*actor, *attribute) : nullptr;
    if (!instance)
      return false;
    std::string json = "{\"current\":" + jsonNumber(instance->mCurrentValue) +
                       ",\"min\":" + jsonNumber(instance->mCurrentMinValue) +
                       ",\"max\":" + jsonNumber(instance->mCurrentMaxValue) +
                       ",\"default\":" + jsonNumber(instance->mDefaultValue) +
                       "}";
    out(ctx, ps(json));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_actor_set_variant(PierActorId id, double variant) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  return setMetadataInt(*actor, ActorDataIDs::Variant, variant);
  PIER_API_GUARD_END
}

bool api_actor_set_mark_variant(PierActorId id, double variant) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  return setMetadataInt(*actor, ActorDataIDs::MarkVariant, variant);
  PIER_API_GUARD_END
}

bool api_actor_set_persistent(PierActorId id) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->setPersistent();
  return true;
  PIER_API_GUARD_END
}

bool api_actor_set_leash_holder(PierActorId id, PierActorId holder) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->setLeashHolder(ActorUniqueID{static_cast<int64_t>(holder)});
  return true;
  PIER_API_GUARD_END
}

bool api_actor_set_invisible(PierActorId id, bool value) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->setInvisible(value);
  return true;
  PIER_API_GUARD_END
}

bool api_actor_set_sneaking(PierActorId id, bool value) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->setSneaking(value);
  return true;
  PIER_API_GUARD_END
}

bool api_actor_set_name_tag_visible(PierActorId id, bool value) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  // setNameTagVisible() wrote this one flag. setActorFlag is the same
  // write and is the route Actor::getStatusFlag now reads back through.
  SynchedActorDataAccess::setActorFlag(actor->getEntityContext(),
                                       ::ActorFlags::CanShowName, value);
  return true;
  PIER_API_GUARD_END
}

bool api_actor_set_target(PierActorId id, PierActorId target) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    auto *targetActor = bridge::resolveActor(target);
    if (!targetActor)
      return false;
    actor->setTarget(targetActor);
    return true;
  }
  PIER_API_GUARD_END
}

bool api_actor_set_owner(PierActorId id, PierActorId owner) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->setOwner(ActorUniqueID{static_cast<int64_t>(owner)});
  return true;
  PIER_API_GUARD_END
}

bool api_actor_burn(PierActorId id, int32_t damage) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  // burn(int damage, bool inFire), where inFire=true means the source
  // is a fire block rather than a fire enchantment or a lava tick.
  actor->burn(static_cast<int>(damage), true);
  return true;
  PIER_API_GUARD_END
}

bool api_actor_stop_fire(PierActorId id) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  // Actor has no extinguishFire(). stopFire() is what LL exposes.
  actor->stopFire();
  return true;
  PIER_API_GUARD_END
}

bool api_actor_set_velocity(PierActorId id, float x, float y, float z) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  // setVelocity and applyImpulse are inlined away. mPosDelta is the
  // per-tick movement both wrote, reachable through the component the
  // surviving getPosDelta reads, so a set replaces the first and an add
  // the second.
  actor->mBuiltInComponents->mStateVectorComponent->mPosDelta =
      Vec3{static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)};
  return true;
  PIER_API_GUARD_END
}

bool api_actor_apply_impulse(PierActorId id, float x, float y, float z) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    auto &delta =
        actor->mBuiltInComponents->mStateVectorComponent->mPosDelta.get();
    delta.x += static_cast<float>(x);
    delta.y += static_cast<float>(y);
    delta.z += static_cast<float>(z);
    return true;
  }
  PIER_API_GUARD_END
}

bool api_actor_set_score_tag(PierActorId id, PierStr text) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  if (!scoreTag(*actor))
    return false;
  actor->setScoreTag(toString(text));
  return true;
  PIER_API_GUARD_END
}

bool api_actor_set_skin_id(PierActorId id, int32_t skin) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  return setMetadataInt(*actor, ActorDataIDs::SkinId, skin);
  PIER_API_GUARD_END
}

bool api_actor_set_strength(PierActorId id, int32_t strength) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->setStrength(static_cast<int>(strength));
  return true;
  PIER_API_GUARD_END
}

bool api_actor_remove_all_passengers(PierActorId id) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  // removeAllPassengers(bool actorIsBeingDestroyed, bool exitFromPassenger)
  actor->removeAllPassengers(false, true);
  return true;
  PIER_API_GUARD_END
}

bool api_actor_execute_event(PierActorId id, PierStr event) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
#ifdef PIER_BUILD_CLIENT
  // Behavior-pack entity events are server-side; Actor has no
  // executeEvent member in the client headers.
  return false;
#else
  // Fires the behavior-pack entity event equivalent to the server-side
  // /event entity <target> <event> command. It is the only route a mod
  // has to anything that exists solely as a component group, such as
  // size, collision box or an AI switch. Those have no setter, and in
  // this game version scale has no synched data id at all.
  if (event.len == 0)
    return false;
  return actor->executeEvent(toString(event), VariantParameterList{});
#endif
  PIER_API_GUARD_END
}

bool api_actor_set_sitting(PierActorId id, bool value) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  actor->setSitting(value);
  return true;
  PIER_API_GUARD_END
}

bool api_actor_start_riding(PierActorId id, PierActorId vehicle_id,
                            bool force) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  auto *vehicle = bridge::resolveActor(vehicle_id);
  if (!vehicle || vehicle == actor)
    return false;
  return actor->startRiding(*vehicle, force);
  PIER_API_GUARD_END
}

bool api_actor_attribute_set(PierActorId id, PierStr name, float amount) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    auto const *attribute = attributeNamed(sv(name));
    auto const *instance = attribute ? instanceOf(*actor, *attribute) : nullptr;
    if (!instance)
      return false;
    // The server headers declare only the const overload of
    // Actor::getAttributes; the mutable one sits behind LL_PLAT_C. The map
    // belongs to the actor and is no const object, so the cast undoes only
    // the overload choice for the LeviLamina setters below.
    auto *map = const_cast<BaseAttributeMap *>(actor->getAttributes().get());
    auto const value = static_cast<float>(amount);
    return map->setCurrentValue(*attribute, value);
  }
  PIER_API_GUARD_END
}

bool api_actor_attribute_set_max(PierActorId id, PierStr name, float amount) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    auto const *attribute = attributeNamed(sv(name));
    auto const *instance = attribute ? instanceOf(*actor, *attribute) : nullptr;
    if (!instance)
      return false;
    // The server headers declare only the const overload of
    // Actor::getAttributes; the mutable one sits behind LL_PLAT_C. The map
    // belongs to the actor and is no const object, so the cast undoes only
    // the overload choice for the LeviLamina setters below.
    auto *map = const_cast<BaseAttributeMap *>(actor->getAttributes().get());
    auto const value = static_cast<float>(amount);
    return map->setMaxValue(*attribute, value);
  }
  PIER_API_GUARD_END
}

bool api_actor_attribute_set_default(PierActorId id, PierStr name,
                                     float amount) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    auto const *attribute = attributeNamed(sv(name));
    auto const *instance = attribute ? instanceOf(*actor, *attribute) : nullptr;
    if (!instance)
      return false;
    // The server headers declare only the const overload of
    // Actor::getAttributes; the mutable one sits behind LL_PLAT_C. The map
    // belongs to the actor and is no const object, so the cast undoes only
    // the overload choice for the LeviLamina setters below.
    auto *map = const_cast<BaseAttributeMap *>(actor->getAttributes().get());
    auto const value = static_cast<float>(amount);
    return instance->mDefaultValue == value ||
           map->setDefaultValue(*attribute, value);
  }
  PIER_API_GUARD_END
}

bool api_actor_attribute_list(PierActorId id, void *ctx, PierStrSink out) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  {
    std::string json = "[";
    for (auto get : knownAttributes()) {
      auto const &attribute = get();
      if (!instanceOf(*actor, attribute))
        continue;
      if (json.size() > 1)
        json += ',';
      json += '"';
      json += attribute.mName->mStr;
      json += '"';
    }
    json += ']';
    out(ctx, ps(json));
    return true;
  }
  PIER_API_GUARD_END
}

bool api_actor_set_rotation(PierActorId id, double pitch, double yaw) {
  PIER_API_GUARD_BEGIN
  Actor *actor = bridge::resolveActor(id);
  if (!actor)
    return false;
  // Vec2 is (x = pitch, y = yaw), matching the order the ROT_*
  // properties read. setRotationWrapped is inlined away; mRot is the
  // field it wrote, reachable through the component the surviving
  // getRotation reads. Its normalization to -180..180 is done here too,
  // because a yaw of 400 renders as an over-twisted head.
  {
    auto wrap = [](double v) {
      double r = std::fmod(v + 180.0, 360.0);
      if (r < 0.0)
        r += 360.0;
      return static_cast<float>(r - 180.0);
    };
    actor->mBuiltInComponents->mActorRotationComponent->mRot =
        Vec2{wrap(pitch), wrap(yaw)};
  }
  return true;
  PIER_API_GUARD_END
}

void fill(PierApi &api) {
  api.actor_kill = &api_actor_kill;
  api.actor_despawn = &api_actor_despawn;
  api.actor_heal = &api_actor_heal;
  api.actor_set_on_fire = &api_actor_set_on_fire;
  api.actor_teleport = &api_actor_teleport;
  api.actor_set_name_tag = &api_actor_set_name_tag;
  api.actor_add_tag = &api_actor_add_tag;
  api.actor_remove_tag = &api_actor_remove_tag;
  api.actor_has_tag = &api_actor_has_tag;
  api.actor_add_effect = &api_actor_add_effect;
  api.actor_remove_effect = &api_actor_remove_effect;
  api.actor_clear_effects = &api_actor_clear_effects;
  api.actor_hurt = &api_actor_hurt;
  api.actor_attribute_get = &api_actor_attribute_get;
  api.actor_attribute_info = &api_actor_attribute_info;
  api.actor_set_variant = &api_actor_set_variant;
  api.actor_set_mark_variant = &api_actor_set_mark_variant;
  api.actor_set_persistent = &api_actor_set_persistent;
  api.actor_set_leash_holder = &api_actor_set_leash_holder;
  api.actor_set_invisible = &api_actor_set_invisible;
  api.actor_set_sneaking = &api_actor_set_sneaking;
  api.actor_set_name_tag_visible = &api_actor_set_name_tag_visible;
  api.actor_set_target = &api_actor_set_target;
  api.actor_set_owner = &api_actor_set_owner;
  api.actor_burn = &api_actor_burn;
  api.actor_stop_fire = &api_actor_stop_fire;
  api.actor_set_velocity = &api_actor_set_velocity;
  api.actor_apply_impulse = &api_actor_apply_impulse;
  api.actor_set_score_tag = &api_actor_set_score_tag;
  api.actor_set_skin_id = &api_actor_set_skin_id;
  api.actor_set_strength = &api_actor_set_strength;
  api.actor_remove_all_passengers = &api_actor_remove_all_passengers;
  api.actor_execute_event = &api_actor_execute_event;
  api.actor_set_sitting = &api_actor_set_sitting;
  api.actor_start_riding = &api_actor_start_riding;
  api.actor_attribute_set = &api_actor_attribute_set;
  api.actor_attribute_set_max = &api_actor_attribute_set_max;
  api.actor_attribute_set_default = &api_actor_attribute_set_default;
  api.actor_attribute_list = &api_actor_attribute_list;
  api.actor_set_rotation = &api_actor_set_rotation;
}

[[maybe_unused]] spi::SlotPackReg reg{{"actor-verbs", &fill}};
} // namespace
} // namespace pier::api_impl
