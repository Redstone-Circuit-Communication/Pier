# Actors

??? note "Section notes in abi.h"

    **§C actors (players resolve here too, via player\_resolve)**

    **Actor: relationships, equipment, effects, geometry (dedicated fns)**

    **Host information. Thread-safe.**

    World snapshots. Server thread. A successful call sinks one UTF-8 JSON value. False indicates an unavailable world or chunk, or invalid arguments. Chunk queries never load a chunk. The snapshot is independent of later world changes.

    **Added since ABI v3 was released.**

    A host whose table ends before one of these refuses a mod that was built against it.

## Slots {#slots}

### `list_actors` {#list_actors}

```c
void (*list_actors)(int32_t dim, void* ctx, PierActorSink sink);
```

Enumerate live actors; dim = -1 for all dimensions.

- Call: `api->list_actors(dim, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - ctx : `void*`
    - sink : `PierActorSink`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 69, counting from 0
- Callers in each binding:
    - Go: [`ListActors`](../go/entity.md#ListActors)
    - Zig: [`server.listActors`](../zig/server.md#server.listActors)

### `actor_snapshot` {#actor_snapshot}

```c
bool (*actor_snapshot)(PierActorId id, void* ctx, PierStrSink snbt_sink);
```

Full `Actor::save` NBT as SNBT.

- Call: `api->actor_snapshot(id, ctx, snbt_sink)`
- Parameters:
    - id : `PierActorId`
    - ctx : `void*`
    - snbt_sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 70, counting from 0
- Callers in each binding:
    - Go: [`Entity.Snapshot`](../go/entity.md#Entity.Snapshot), [`Raw.ActorSnapshot`](../go/raw.md#Raw.ActorSnapshot)
    - Zig: [`Entity.snapshot`](../zig/entity.md#Entity.snapshot)

### `actor_get_num` {#actor_get_num}

```c
bool (*actor_get_num)(PierActorId id, int32_t prop, double* out);
```

- Call: `api->actor_get_num(id, prop, out)`
- Parameters:
    - id : `PierActorId`
    - prop : `int32_t`
    - out : `double*`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 71, counting from 0
- Callers in each binding:
    - Go: [`Entity.PosX`](../go/entity.md#Entity.PosX), [`Entity.PosY`](../go/entity.md#Entity.PosY), [`Entity.PosZ`](../go/entity.md#Entity.PosZ), [`Entity.RotPitch`](../go/entity.md#Entity.RotPitch), [`Entity.RotYaw`](../go/entity.md#Entity.RotYaw), [`Entity.Dimension`](../go/entity.md#Entity.Dimension) and more, 60 in all
    - Zig: [`Entity.posX`](../zig/entity.md#Entity.posX), [`Entity.posY`](../zig/entity.md#Entity.posY), [`Entity.posZ`](../zig/entity.md#Entity.posZ), [`Entity.rotPitch`](../zig/entity.md#Entity.rotPitch), [`Entity.rotYaw`](../zig/entity.md#Entity.rotYaw), [`Entity.dimension`](../zig/entity.md#Entity.dimension) and more, 59 in all

### `actor_get_str` {#actor_get_str}

```c
bool (*actor_get_str)(PierActorId id, int32_t prop, void* ctx, PierStrSink sink);
```

- Call: `api->actor_get_str(id, prop, ctx, sink)`
- Parameters:
    - id : `PierActorId`
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 72, counting from 0
- Callers in each binding:
    - Go: [`Entity.TypeName`](../go/entity.md#Entity.TypeName), [`Entity.NameTag`](../go/entity.md#Entity.NameTag), [`Entity.ScoreTag`](../go/entity.md#Entity.ScoreTag), [`Entity.FilteredName`](../go/entity.md#Entity.FilteredName), [`Entity.Tags`](../go/entity.md#Entity.Tags), [`Entity.OwnerId`](../go/entity.md#Entity.OwnerId) and more, 7 in all
    - Zig: [`Entity.typeName`](../zig/entity.md#Entity.typeName), [`Entity.nameTag`](../zig/entity.md#Entity.nameTag), [`Entity.scoreTag`](../zig/entity.md#Entity.scoreTag), [`Entity.filteredName`](../zig/entity.md#Entity.filteredName), [`Entity.tags`](../zig/entity.md#Entity.tags), [`Entity.ownerId`](../zig/entity.md#Entity.ownerId)

### `actor_kill` {#actor_kill}

```c
bool (*actor_kill)(PierActorId id);
```

Kills the actor. `Actor::kill`.

- Call: `api->actor_kill(id)`
- Parameters:
    - id : `PierActorId`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 73, counting from 0
- Callers in each binding:
    - Go: [`Entity.Kill`](../go/entity.md#Entity.Kill), [`Raw.ActorKill`](../go/raw.md#Raw.ActorKill)
    - Zig: [`Entity.kill`](../zig/entity.md#Entity.kill)

### `actor_despawn` {#actor_despawn}

```c
bool (*actor_despawn)(PierActorId id);
```

Removes the actor without killing it, so it drops nothing. `Actor::despawn`.

- Call: `api->actor_despawn(id)`
- Parameters:
    - id : `PierActorId`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 74, counting from 0
- Callers in each binding:
    - Go: [`Entity.Despawn`](../go/entity.md#Entity.Despawn), [`Raw.ActorDespawn`](../go/raw.md#Raw.ActorDespawn)
    - Zig: [`Entity.despawn`](../zig/entity.md#Entity.despawn)

### `actor_heal` {#actor_heal}

```c
bool (*actor_heal)(PierActorId id, int32_t amount);
```

Heals the actor by `amount`. `Actor::heal`.

- Call: `api->actor_heal(id, amount)`
- Parameters:
    - id : `PierActorId`
    - amount : `int32_t`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 75, counting from 0
- Callers in each binding:
    - Go: [`Entity.Heal`](../go/entity.md#Entity.Heal), [`Raw.ActorHeal`](../go/raw.md#Raw.ActorHeal)
    - Zig: [`Entity.heal`](../zig/entity.md#Entity.heal)

### `actor_set_on_fire` {#actor_set_on_fire}

```c
bool (*actor_set_on_fire)(PierActorId id, int32_t seconds);
```

Sets the actor on fire for `seconds` seconds. `Actor::setOnFire`.

- Call: `api->actor_set_on_fire(id, seconds)`
- Parameters:
    - id : `PierActorId`
    - seconds : `int32_t`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 76, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetOnFire`](../go/entity.md#Entity.SetOnFire), [`Raw.ActorSetOnFire`](../go/raw.md#Raw.ActorSetOnFire)
    - Zig: [`Entity.setOnFire`](../zig/entity.md#Entity.setOnFire)

### `actor_teleport` {#actor_teleport}

```c
bool (*actor_teleport)(PierActorId id, int32_t dim, double x, double y, double z);
```

Moves the actor to x, y, z in dimension `dim`, any registered dimension. `Actor::teleport`.

- Call: `api->actor_teleport(id, dim, x, y, z)`
- Parameters:
    - id : `PierActorId`
    - dim : `int32_t`
    - x : `double`
    - y : `double`
    - z : `double`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 77, counting from 0
- Callers in each binding:
    - Go: [`Entity.Teleport`](../go/entity.md#Entity.Teleport), [`Raw.ActorTeleport`](../go/raw.md#Raw.ActorTeleport)
    - Zig: [`Entity.teleport`](../zig/entity.md#Entity.teleport)

### `actor_set_name_tag` {#actor_set_name_tag}

```c
bool (*actor_set_name_tag)(PierActorId id, PierStr name);
```

Sets the actor's name tag to `name`. `Actor::setNameTag`.

- Call: `api->actor_set_name_tag(id, name)`
- Parameters:
    - id : `PierActorId`
    - name : `PierStr`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 78, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetNameTag`](../go/entity.md#Entity.SetNameTag), [`Raw.ActorSetNameTag`](../go/raw.md#Raw.ActorSetNameTag)
    - Zig: [`Entity.setNameTag`](../zig/entity.md#Entity.setNameTag)

### `actor_add_tag` {#actor_add_tag}

```c
bool (*actor_add_tag)(PierActorId id, PierStr tag, void* ctx, PierStrSink out);
```

Adds tag `tag`; writes "1" when the set of tags changed, else "0". `Actor::addTag`.

- Call: `api->actor_add_tag(id, tag, ctx, out)`
- Parameters:
    - id : `PierActorId`
    - tag : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 79, counting from 0
- Callers in each binding:
    - Go: [`Entity.AddTag`](../go/entity.md#Entity.AddTag), [`Raw.ActorAddTag`](../go/raw.md#Raw.ActorAddTag)
    - Zig: [`Entity.addTag`](../zig/entity.md#Entity.addTag)

### `actor_remove_tag` {#actor_remove_tag}

```c
bool (*actor_remove_tag)(PierActorId id, PierStr tag, void* ctx, PierStrSink out);
```

Removes tag `tag`; writes "1" when the set of tags changed, else "0". `Actor::removeTag`.

- Call: `api->actor_remove_tag(id, tag, ctx, out)`
- Parameters:
    - id : `PierActorId`
    - tag : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 80, counting from 0
- Callers in each binding:
    - Go: [`Entity.RemoveTag`](../go/entity.md#Entity.RemoveTag), [`Raw.ActorRemoveTag`](../go/raw.md#Raw.ActorRemoveTag)
    - Zig: [`Entity.removeTag`](../zig/entity.md#Entity.removeTag)

### `actor_has_tag` {#actor_has_tag}

```c
bool (*actor_has_tag)(PierActorId id, PierStr tag, void* ctx, PierStrSink out);
```

Writes "1" when the actor has tag `tag`, else "0". `Actor::hasTag`.

- Call: `api->actor_has_tag(id, tag, ctx, out)`
- Parameters:
    - id : `PierActorId`
    - tag : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 81, counting from 0
- Callers in each binding:
    - Go: [`Entity.HasTag`](../go/entity.md#Entity.HasTag), [`Raw.ActorHasTag`](../go/raw.md#Raw.ActorHasTag)
    - Zig: [`Entity.hasTag`](../zig/entity.md#Entity.hasTag)

### `actor_add_effect` {#actor_add_effect}

```c
bool (*actor_add_effect)(PierActorId id, PierStr effect, int32_t ticks, int32_t amplifier, bool visible);
```

Gives the actor the effect named `effect` for `ticks` ticks at `amplifier`, with particles when `visible`. `MobEffect::getByName`, then `Actor::addEffect`.

- Call: `api->actor_add_effect(id, effect, ticks, amplifier, visible)`
- Parameters:
    - id : `PierActorId`
    - effect : `PierStr`
    - ticks : `int32_t`
    - amplifier : `int32_t`
    - visible : `bool`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 82, counting from 0
- Callers in each binding:
    - Go: [`Entity.AddEffect`](../go/entity.md#Entity.AddEffect), [`Raw.ActorAddEffect`](../go/raw.md#Raw.ActorAddEffect)
    - Zig: [`Entity.addEffect`](../zig/entity.md#Entity.addEffect)

### `actor_remove_effect` {#actor_remove_effect}

```c
bool (*actor_remove_effect)(PierActorId id, PierStr effect);
```

Removes the effect named `effect`. `Actor::removeEffect`.

- Call: `api->actor_remove_effect(id, effect)`
- Parameters:
    - id : `PierActorId`
    - effect : `PierStr`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 83, counting from 0
- Callers in each binding:
    - Go: [`Entity.RemoveEffect`](../go/entity.md#Entity.RemoveEffect), [`Raw.ActorRemoveEffect`](../go/raw.md#Raw.ActorRemoveEffect)
    - Zig: [`Entity.removeEffect`](../zig/entity.md#Entity.removeEffect)

### `actor_clear_effects` {#actor_clear_effects}

```c
bool (*actor_clear_effects)(PierActorId id);
```

Removes every effect. `Actor::removeAllEffects`.

- Call: `api->actor_clear_effects(id)`
- Parameters:
    - id : `PierActorId`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 84, counting from 0
- Callers in each binding:
    - Go: [`Entity.ClearEffects`](../go/entity.md#Entity.ClearEffects), [`Raw.ActorClearEffects`](../go/raw.md#Raw.ActorClearEffects)
    - Zig: [`Entity.clearEffects`](../zig/entity.md#Entity.clearEffects)

### `actor_hurt` {#actor_hurt}

```c
bool (*actor_hurt)(PierActorId id, float damage);
```

Deals `damage` to the actor from a generic damage source. `Actor::hurt`.

- Call: `api->actor_hurt(id, damage)`
- Parameters:
    - id : `PierActorId`
    - damage : `float`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 85, counting from 0
- Callers in each binding:
    - Go: [`Entity.Hurt`](../go/entity.md#Entity.Hurt), [`Raw.ActorHurt`](../go/raw.md#Raw.ActorHurt)
    - Zig: [`Entity.hurt`](../zig/entity.md#Entity.hurt)

### `actor_attribute_get` {#actor_attribute_get}

```c
bool (*actor_attribute_get)(PierActorId id, PierStr name, void* ctx, PierStrSink out);
```

Writes the current value of the attribute named `name`, such as "minecraft:health".

- Call: `api->actor_attribute_get(id, name, ctx, out)`
- Parameters:
    - id : `PierActorId`
    - name : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 86, counting from 0
- Callers in each binding:
    - Go: [`Entity.AttributeGet`](../go/entity.md#Entity.AttributeGet), [`Raw.ActorAttributeGet`](../go/raw.md#Raw.ActorAttributeGet)
    - Zig: [`Entity.attributeGet`](../zig/entity.md#Entity.attributeGet)

### `actor_attribute_info` {#actor_attribute_info}

```c
bool (*actor_attribute_info)(PierActorId id, PierStr name, void* ctx, PierStrSink out);
```

Writes the attribute named `name` as JSON `{current, min, max, default}`.

- Call: `api->actor_attribute_info(id, name, ctx, out)`
- Parameters:
    - id : `PierActorId`
    - name : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 87, counting from 0
- Callers in each binding:
    - Go: [`Entity.AttributeInfo`](../go/entity.md#Entity.AttributeInfo), [`Raw.ActorAttributeInfo`](../go/raw.md#Raw.ActorAttributeInfo)
    - Zig: [`Entity.attributeInfo`](../zig/entity.md#Entity.attributeInfo)

### `actor_set_variant` {#actor_set_variant}

```c
bool (*actor_set_variant)(PierActorId id, double variant);
```

Sets the actor's variant. `Actor::setVariant`.

- Call: `api->actor_set_variant(id, variant)`
- Parameters:
    - id : `PierActorId`
    - variant : `double`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 88, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetVariant`](../go/entity.md#Entity.SetVariant), [`Raw.ActorSetVariant`](../go/raw.md#Raw.ActorSetVariant)
    - Zig: [`Entity.setVariant`](../zig/entity.md#Entity.setVariant)

### `actor_set_mark_variant` {#actor_set_mark_variant}

```c
bool (*actor_set_mark_variant)(PierActorId id, double variant);
```

Sets the actor's mark variant. `Actor::setMarkVariant`.

- Call: `api->actor_set_mark_variant(id, variant)`
- Parameters:
    - id : `PierActorId`
    - variant : `double`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 89, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetMarkVariant`](../go/entity.md#Entity.SetMarkVariant), [`Raw.ActorSetMarkVariant`](../go/raw.md#Raw.ActorSetMarkVariant)
    - Zig: [`Entity.setMarkVariant`](../zig/entity.md#Entity.setMarkVariant)

### `actor_set_persistent` {#actor_set_persistent}

```c
bool (*actor_set_persistent)(PierActorId id);
```

Keeps the actor from despawning. `Actor::setPersistent`.

- Call: `api->actor_set_persistent(id)`
- Parameters:
    - id : `PierActorId`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 90, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetPersistent`](../go/entity.md#Entity.SetPersistent), [`Raw.ActorSetPersistent`](../go/raw.md#Raw.ActorSetPersistent)
    - Zig: [`Entity.setPersistent`](../zig/entity.md#Entity.setPersistent)

### `actor_set_leash_holder` {#actor_set_leash_holder}

```c
bool (*actor_set_leash_holder)(PierActorId id, PierActorId holder);
```

Leashes the actor to actor `holder`. `Actor::setLeashHolder`.

- Call: `api->actor_set_leash_holder(id, holder)`
- Parameters:
    - id : `PierActorId`
    - holder : `PierActorId`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 91, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetLeashHolder`](../go/entity.md#Entity.SetLeashHolder), [`Raw.ActorSetLeashHolder`](../go/raw.md#Raw.ActorSetLeashHolder)
    - Zig: [`Entity.setLeashHolder`](../zig/entity.md#Entity.setLeashHolder)

### `actor_set_invisible` {#actor_set_invisible}

```c
bool (*actor_set_invisible)(PierActorId id, bool value);
```

Makes the actor invisible, or visible again. `Actor::setInvisible`.

- Call: `api->actor_set_invisible(id, value)`
- Parameters:
    - id : `PierActorId`
    - value : `bool`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 92, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetInvisible`](../go/entity.md#Entity.SetInvisible), [`Raw.ActorSetInvisible`](../go/raw.md#Raw.ActorSetInvisible)
    - Zig: [`Entity.setInvisible`](../zig/entity.md#Entity.setInvisible)

### `actor_set_sneaking` {#actor_set_sneaking}

```c
bool (*actor_set_sneaking)(PierActorId id, bool value);
```

Makes the actor sneak, or stand. `Actor::setSneaking`.

- Call: `api->actor_set_sneaking(id, value)`
- Parameters:
    - id : `PierActorId`
    - value : `bool`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 93, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetSneaking`](../go/entity.md#Entity.SetSneaking), [`Raw.ActorSetSneaking`](../go/raw.md#Raw.ActorSetSneaking)
    - Zig: [`Entity.setSneaking`](../zig/entity.md#Entity.setSneaking)

### `actor_set_name_tag_visible` {#actor_set_name_tag_visible}

```c
bool (*actor_set_name_tag_visible)(PierActorId id, bool value);
```

Shows the actor's name tag, or hides it. `Actor::setNameTagVisible`.

- Call: `api->actor_set_name_tag_visible(id, value)`
- Parameters:
    - id : `PierActorId`
    - value : `bool`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 94, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetNameTagVisible`](../go/entity.md#Entity.SetNameTagVisible), [`Raw.ActorSetNameTagVisible`](../go/raw.md#Raw.ActorSetNameTagVisible)
    - Zig: [`Entity.setNameTagVisible`](../zig/entity.md#Entity.setNameTagVisible)

### `actor_set_target` {#actor_set_target}

```c
bool (*actor_set_target)(PierActorId id, PierActorId target);
```

Sets the actor's target to actor `target`. `Actor::setTarget`.

- Call: `api->actor_set_target(id, target)`
- Parameters:
    - id : `PierActorId`
    - target : `PierActorId`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 95, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetTarget`](../go/entity.md#Entity.SetTarget), [`Raw.ActorSetTarget`](../go/raw.md#Raw.ActorSetTarget)
    - Zig: [`Entity.setTarget`](../zig/entity.md#Entity.setTarget)

### `actor_set_owner` {#actor_set_owner}

```c
bool (*actor_set_owner)(PierActorId id, PierActorId owner);
```

Sets the actor's owner to actor `owner`. `Actor::setOwner`.

- Call: `api->actor_set_owner(id, owner)`
- Parameters:
    - id : `PierActorId`
    - owner : `PierActorId`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 96, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetOwner`](../go/entity.md#Entity.SetOwner), [`Raw.ActorSetOwner`](../go/raw.md#Raw.ActorSetOwner)
    - Zig: [`Entity.setOwner`](../zig/entity.md#Entity.setOwner)

### `actor_burn` {#actor_burn}

```c
bool (*actor_burn)(PierActorId id, int32_t damage);
```

Deals `damage` fire damage. `Actor::burn`.

- Call: `api->actor_burn(id, damage)`
- Parameters:
    - id : `PierActorId`
    - damage : `int32_t`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 97, counting from 0
- Callers in each binding:
    - Go: [`Entity.Burn`](../go/entity.md#Entity.Burn), [`Raw.ActorBurn`](../go/raw.md#Raw.ActorBurn)
    - Zig: [`Entity.burn`](../zig/entity.md#Entity.burn)

### `actor_stop_fire` {#actor_stop_fire}

```c
bool (*actor_stop_fire)(PierActorId id);
```

Puts out the fire on the actor. `Actor::extinguishFire`.

- Call: `api->actor_stop_fire(id)`
- Parameters:
    - id : `PierActorId`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 98, counting from 0
- Callers in each binding:
    - Go: [`Entity.StopFire`](../go/entity.md#Entity.StopFire), [`Raw.ActorStopFire`](../go/raw.md#Raw.ActorStopFire)
    - Zig: [`Entity.stopFire`](../zig/entity.md#Entity.stopFire)

### `actor_set_velocity` {#actor_set_velocity}

```c
bool (*actor_set_velocity)(PierActorId id, float x, float y, float z);
```

Sets the velocity to x, y, z in blocks per tick. `Actor::setVelocity`.

- Call: `api->actor_set_velocity(id, x, y, z)`
- Parameters:
    - id : `PierActorId`
    - x : `float`
    - y : `float`
    - z : `float`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 99, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetVelocity`](../go/entity.md#Entity.SetVelocity), [`Raw.ActorSetVelocity`](../go/raw.md#Raw.ActorSetVelocity)
    - Zig: [`Entity.setVelocity`](../zig/entity.md#Entity.setVelocity)

### `actor_apply_impulse` {#actor_apply_impulse}

```c
bool (*actor_apply_impulse)(PierActorId id, float x, float y, float z);
```

Adds the impulse x, y, z to the velocity. `Actor::applyImpulse`.

- Call: `api->actor_apply_impulse(id, x, y, z)`
- Parameters:
    - id : `PierActorId`
    - x : `float`
    - y : `float`
    - z : `float`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 100, counting from 0
- Callers in each binding:
    - Go: [`Entity.ApplyImpulse`](../go/entity.md#Entity.ApplyImpulse), [`Raw.ActorApplyImpulse`](../go/raw.md#Raw.ActorApplyImpulse)
    - Zig: [`Entity.applyImpulse`](../zig/entity.md#Entity.applyImpulse)

### `actor_set_score_tag` {#actor_set_score_tag}

```c
bool (*actor_set_score_tag)(PierActorId id, PierStr text);
```

Sets the text shown under the actor's name; false when the actor has no score tag.

- Call: `api->actor_set_score_tag(id, text)`
- Parameters:
    - id : `PierActorId`
    - text : `PierStr`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 101, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetScoreTag`](../go/entity.md#Entity.SetScoreTag), [`Raw.ActorSetScoreTag`](../go/raw.md#Raw.ActorSetScoreTag)
    - Zig: [`Entity.setScoreTag`](../zig/entity.md#Entity.setScoreTag)

### `actor_set_skin_id` {#actor_set_skin_id}

```c
bool (*actor_set_skin_id)(PierActorId id, int32_t skin);
```

Sets the actor's skin id. `Actor::setSkinID`.

- Call: `api->actor_set_skin_id(id, skin)`
- Parameters:
    - id : `PierActorId`
    - skin : `int32_t`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 102, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetSkinId`](../go/entity.md#Entity.SetSkinId), [`Raw.ActorSetSkinId`](../go/raw.md#Raw.ActorSetSkinId)
    - Zig: [`Entity.setSkinId`](../zig/entity.md#Entity.setSkinId)

### `actor_set_strength` {#actor_set_strength}

```c
bool (*actor_set_strength)(PierActorId id, int32_t strength);
```

Sets the actor's strength. `Actor::setStrength`.

- Call: `api->actor_set_strength(id, strength)`
- Parameters:
    - id : `PierActorId`
    - strength : `int32_t`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 103, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetStrength`](../go/entity.md#Entity.SetStrength), [`Raw.ActorSetStrength`](../go/raw.md#Raw.ActorSetStrength)
    - Zig: [`Entity.setStrength`](../zig/entity.md#Entity.setStrength)

### `actor_remove_all_passengers` {#actor_remove_all_passengers}

```c
bool (*actor_remove_all_passengers)(PierActorId id);
```

Dismounts everything riding the actor. `Actor::removeAllPassengers`.

- Call: `api->actor_remove_all_passengers(id)`
- Parameters:
    - id : `PierActorId`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 104, counting from 0
- Callers in each binding:
    - Go: [`Entity.RemoveAllPassengers`](../go/entity.md#Entity.RemoveAllPassengers), [`Raw.ActorRemoveAllPassengers`](../go/raw.md#Raw.ActorRemoveAllPassengers)
    - Zig: [`Entity.removeAllPassengers`](../zig/entity.md#Entity.removeAllPassengers)

### `actor_execute_event` {#actor_execute_event}

```c
bool (*actor_execute_event)(PierActorId id, PierStr event);
```

Fires the entity event named `event` on the actor. `Actor::executeEvent`.

- Call: `api->actor_execute_event(id, event)`
- Parameters:
    - id : `PierActorId`
    - event : `PierStr`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 105, counting from 0
- Callers in each binding:
    - Go: [`Entity.ExecuteEvent`](../go/entity.md#Entity.ExecuteEvent), [`Raw.ActorExecuteEvent`](../go/raw.md#Raw.ActorExecuteEvent)
    - Zig: [`Entity.executeEvent`](../zig/entity.md#Entity.executeEvent)

### `actor_set_sitting` {#actor_set_sitting}

```c
bool (*actor_set_sitting)(PierActorId id, bool value);
```

Makes the actor sit, or stand. `Actor::setSitting`.

- Call: `api->actor_set_sitting(id, value)`
- Parameters:
    - id : `PierActorId`
    - value : `bool`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 106, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetSitting`](../go/entity.md#Entity.SetSitting), [`Raw.ActorSetSitting`](../go/raw.md#Raw.ActorSetSitting)
    - Zig: [`Entity.setSitting`](../zig/entity.md#Entity.setSitting)

### `actor_start_riding` {#actor_start_riding}

```c
bool (*actor_start_riding)(PierActorId id, PierActorId vehicle_id, bool force);
```

Mounts the actor on actor `vehicle_id`; with `force` it mounts even where the vehicle has no free seat. `Actor::startRiding`.

- Call: `api->actor_start_riding(id, vehicle_id, force)`
- Parameters:
    - id : `PierActorId`
    - vehicle_id : `PierActorId`
    - force : `bool`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 107, counting from 0
- Callers in each binding:
    - Go: [`Entity.StartRiding`](../go/entity.md#Entity.StartRiding), [`Raw.ActorStartRiding`](../go/raw.md#Raw.ActorStartRiding)
    - Zig: [`Entity.startRiding`](../zig/entity.md#Entity.startRiding)

### `actor_attribute_set` {#actor_attribute_set}

```c
bool (*actor_attribute_set)(PierActorId id, PierStr name, float amount);
```

Sets the current value of the attribute named `name`. `BaseAttributeMap::setCurrentValue`.

- Call: `api->actor_attribute_set(id, name, amount)`
- Parameters:
    - id : `PierActorId`
    - name : `PierStr`
    - amount : `float`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 108, counting from 0
- Callers in each binding:
    - Go: [`Entity.AttributeSet`](../go/entity.md#Entity.AttributeSet), [`Raw.ActorAttributeSet`](../go/raw.md#Raw.ActorAttributeSet)
    - Zig: [`Entity.attributeSet`](../zig/entity.md#Entity.attributeSet)

### `actor_attribute_set_max` {#actor_attribute_set_max}

```c
bool (*actor_attribute_set_max)(PierActorId id, PierStr name, float amount);
```

Sets the maximum of the attribute named `name`. `BaseAttributeMap::setMaxValue`.

- Call: `api->actor_attribute_set_max(id, name, amount)`
- Parameters:
    - id : `PierActorId`
    - name : `PierStr`
    - amount : `float`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 109, counting from 0
- Callers in each binding:
    - Go: [`Entity.AttributeSetMax`](../go/entity.md#Entity.AttributeSetMax), [`Raw.ActorAttributeSetMax`](../go/raw.md#Raw.ActorAttributeSetMax)
    - Zig: [`Entity.attributeSetMax`](../zig/entity.md#Entity.attributeSetMax)

### `actor_attribute_set_default` {#actor_attribute_set_default}

```c
bool (*actor_attribute_set_default)(PierActorId id, PierStr name, float amount);
```

Sets the default value of the attribute named `name`. `BaseAttributeMap::setDefaultValue`.

- Call: `api->actor_attribute_set_default(id, name, amount)`
- Parameters:
    - id : `PierActorId`
    - name : `PierStr`
    - amount : `float`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 110, counting from 0
- Callers in each binding:
    - Go: [`Entity.AttributeSetDefault`](../go/entity.md#Entity.AttributeSetDefault), [`Raw.ActorAttributeSetDefault`](../go/raw.md#Raw.ActorAttributeSetDefault)
    - Zig: [`Entity.attributeSetDefault`](../zig/entity.md#Entity.attributeSetDefault)

### `actor_attribute_list` {#actor_attribute_list}

```c
bool (*actor_attribute_list)(PierActorId id, void* ctx, PierStrSink out);
```

Writes a JSON array of the names of the attributes this actor has, among the ones the attribute slots know.

- Call: `api->actor_attribute_list(id, ctx, out)`
- Parameters:
    - id : `PierActorId`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 111, counting from 0
- Callers in each binding:
    - Go: [`Entity.AttributeList`](../go/entity.md#Entity.AttributeList), [`Raw.ActorAttributeList`](../go/raw.md#Raw.ActorAttributeList)
    - Zig: [`Entity.attributeList`](../zig/entity.md#Entity.attributeList)

### `actor_set_rotation` {#actor_set_rotation}

```c
bool (*actor_set_rotation)(PierActorId id, double pitch, double yaw);
```

Sets the actor's rotation to `pitch` and `yaw` in degrees. `Actor::setRotationWrapped`.

- Call: `api->actor_set_rotation(id, pitch, yaw)`
- Parameters:
    - id : `PierActorId`
    - pitch : `double`
    - yaw : `double`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 112, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetRotation`](../go/entity.md#Entity.SetRotation), [`Raw.ActorSetRotation`](../go/raw.md#Raw.ActorSetRotation)
    - Zig: [`Entity.setRotation`](../zig/entity.md#Entity.setRotation)

### `spawn_mob` {#spawn_mob}

```c
bool (*spawn_mob)(int32_t dim, PierStr type_name, double x, double y, double z, PierActorId* out);
```

Spawn a mob (`Spawner::spawnMob`); on success \*out = its ActorUniqueID.

- Call: `api->spawn_mob(dim, type_name, x, y, z, out)`
- Parameters:
    - dim : `int32_t`
    - type_name : `PierStr`
    - x : `double`
    - y : `double`
    - z : `double`
    - out : `PierActorId*`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 113, counting from 0
- Callers in each binding:
    - Go: [`SpawnMob`](../go/entity.md#SpawnMob), [`Raw.SpawnMob`](../go/raw.md#Raw.SpawnMob)
    - Zig: [`world.spawnMob`](../zig/world.md#world.spawnMob)

### `actor_get_vehicle` {#actor_get_vehicle}

```c
bool (*actor_get_vehicle)(PierActorId id, PierActorId* out);
```

- Call: `api->actor_get_vehicle(id, out)`
- Parameters:
    - id : `PierActorId`
    - out : `PierActorId*`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 208, counting from 0
- Callers in each binding:
    - Go: [`Entity.Vehicle`](../go/entity.md#Entity.Vehicle), [`Raw.ActorGetVehicle`](../go/raw.md#Raw.ActorGetVehicle)

### `actor_get_first_passenger` {#actor_get_first_passenger}

```c
bool (*actor_get_first_passenger)(PierActorId id, PierActorId* out);
```

- Call: `api->actor_get_first_passenger(id, out)`
- Parameters:
    - id : `PierActorId`
    - out : `PierActorId*`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 209, counting from 0
- Callers in each binding:
    - Go: [`Entity.FirstPassenger`](../go/entity.md#Entity.FirstPassenger), [`Raw.ActorGetFirstPassenger`](../go/raw.md#Raw.ActorGetFirstPassenger)

### `actor_get_owner` {#actor_get_owner}

```c
bool (*actor_get_owner)(PierActorId id, PierActorId* out);
```

- Call: `api->actor_get_owner(id, out)`
- Parameters:
    - id : `PierActorId`
    - out : `PierActorId*`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 210, counting from 0
- Callers in each binding:
    - Go: [`Entity.Owner`](../go/entity.md#Entity.Owner), [`Raw.ActorGetOwner`](../go/raw.md#Raw.ActorGetOwner)

### `actor_get_target` {#actor_get_target}

```c
bool (*actor_get_target)(PierActorId id, PierActorId* out);
```

- Call: `api->actor_get_target(id, out)`
- Parameters:
    - id : `PierActorId`
    - out : `PierActorId*`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 211, counting from 0
- Callers in each binding:
    - Go: [`Entity.Target`](../go/entity.md#Entity.Target), [`Raw.ActorGetTarget`](../go/raw.md#Raw.ActorGetTarget)

### `actor_get_equipped_item` {#actor_get_equipped_item}

```c
bool (*actor_get_equipped_item)(PierActorId id, int32_t slot, void* ctx, PierStrSink sink);
```

slot: 0=mainhand 1=offhand 2=helmet 3=chestplate 4=leggings 5=boots

- Call: `api->actor_get_equipped_item(id, slot, ctx, sink)`
- Parameters:
    - id : `PierActorId`
    - slot : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 212, counting from 0
- Callers in each binding:
    - Go: [`Entity.EquippedItem`](../go/entity.md#Entity.EquippedItem), [`Raw.ActorGetEquippedItem`](../go/raw.md#Raw.ActorGetEquippedItem)
    - Zig: [`Entity.equippedItem`](../zig/entity.md#Entity.equippedItem)

### `actor_set_equipped_item` {#actor_set_equipped_item}

```c
bool (*actor_set_equipped_item)(PierActorId id, int32_t slot, PierStr item_snbt);
```

- Call: `api->actor_set_equipped_item(id, slot, item_snbt)`
- Parameters:
    - id : `PierActorId`
    - slot : `int32_t`
    - item_snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 213, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetEquippedItem`](../go/entity.md#Entity.SetEquippedItem), [`Raw.ActorSetEquippedItem`](../go/raw.md#Raw.ActorSetEquippedItem)
    - Zig: [`Entity.setEquippedItem`](../zig/entity.md#Entity.setEquippedItem)

### `actor_get_effects` {#actor_get_effects}

```c
bool (*actor_get_effects)(PierActorId id, void* ctx, PierStrSink sink);
```

SNBT \[{id, ticks, amplifier, visible},…\]

- Call: `api->actor_get_effects(id, ctx, sink)`
- Parameters:
    - id : `PierActorId`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 214, counting from 0
- Callers in each binding:
    - Go: [`Entity.Effects`](../go/entity.md#Entity.Effects), [`Raw.ActorGetEffects`](../go/raw.md#Raw.ActorGetEffects)
    - Zig: [`Entity.effects`](../zig/entity.md#Entity.effects)

### `actor_get_status_flag` {#actor_get_status_flag}

```c
bool (*actor_get_status_flag)(PierActorId id, int32_t flag_index);
```

`flag_index`: ActorFlags enum value (0-based).

- Call: `api->actor_get_status_flag(id, flag_index)`
- Parameters:
    - id : `PierActorId`
    - flag_index : `int32_t`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 215, counting from 0
- Callers in each binding:
    - Go: [`Entity.StatusFlag`](../go/entity.md#Entity.StatusFlag), [`Raw.ActorGetStatusFlag`](../go/raw.md#Raw.ActorGetStatusFlag)
    - Zig: [`Entity.statusFlag`](../zig/entity.md#Entity.statusFlag)

### `actor_set_status_flag` {#actor_set_status_flag}

```c
bool (*actor_set_status_flag)(PierActorId id, int32_t flag_index, bool value);
```

- Call: `api->actor_set_status_flag(id, flag_index, value)`
- Parameters:
    - id : `PierActorId`
    - flag_index : `int32_t`
    - value : `bool`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 216, counting from 0
- Callers in each binding:
    - Go: [`Entity.SetStatusFlag`](../go/entity.md#Entity.SetStatusFlag), [`Raw.ActorSetStatusFlag`](../go/raw.md#Raw.ActorSetStatusFlag)
    - Zig: [`Entity.setStatusFlag`](../zig/entity.md#Entity.setStatusFlag)

### `actor_trace_ray` {#actor_trace_ray}

```c
bool (*actor_trace_ray)(PierActorId id, float max_dist, bool include_actors, bool include_blocks, void* ctx,
                        PierStrSink sink);
```

SNBT {type:"entity"|"block"|"none", pos:\[x,y,z\], `entity_id`?, `block_name`?}

- Call: `api->actor_trace_ray(id, max_dist, include_actors, include_blocks, ctx, sink)`
- Parameters:
    - id : `PierActorId`
    - max_dist : `float`
    - include_actors : `bool`
    - include_blocks : `bool`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 217, counting from 0
- Callers in each binding:
    - Go: [`Entity.TraceRay`](../go/entity.md#Entity.TraceRay), [`Raw.ActorTraceRay`](../go/raw.md#Raw.ActorTraceRay)
    - Zig: [`Entity.traceRay`](../zig/entity.md#Entity.traceRay)

### `actor_distance_to` {#actor_distance_to}

```c
bool (*actor_distance_to)(PierActorId id, PierActorId other, double* out);
```

- Call: `api->actor_distance_to(id, other, out)`
- Parameters:
    - id : `PierActorId`
    - other : `PierActorId`
    - out : `double*`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 218, counting from 0
- Callers in each binding:
    - Go: [`Entity.DistanceTo`](../go/entity.md#Entity.DistanceTo), [`Raw.ActorDistanceTo`](../go/raw.md#Raw.ActorDistanceTo)
    - Zig: [`Entity.distanceTo`](../zig/entity.md#Entity.distanceTo)

### `actor_get_aabb` {#actor_get_aabb}

```c
bool (*actor_get_aabb)(PierActorId id, void* ctx, PierStrSink sink);
```

SNBT {min:\[x,y,z\], max:\[x,y,z\]}

- Call: `api->actor_get_aabb(id, ctx, sink)`
- Parameters:
    - id : `PierActorId`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 219, counting from 0
- Callers in each binding:
    - Go: [`Entity.AABB`](../go/entity.md#Entity.AABB), [`Raw.ActorGetAabb`](../go/raw.md#Raw.ActorGetAabb)
    - Zig: [`Entity.aabb`](../zig/entity.md#Entity.aabb)

### `actor_clone` {#actor_clone}

```c
bool (*actor_clone)(PierActorId id, int32_t dim, double x, double y, double z, PierActorId* out);
```

- Call: `api->actor_clone(id, dim, x, y, z, out)`
- Parameters:
    - id : `PierActorId`
    - dim : `int32_t`
    - x : `double`
    - y : `double`
    - z : `double`
    - out : `PierActorId*`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 220, counting from 0
- Callers in each binding:
    - Go: [`Entity.Clone`](../go/entity.md#Entity.Clone), [`Raw.ActorClone`](../go/raw.md#Raw.ActorClone)
    - Zig: [`Entity.cloneAt`](../zig/entity.md#Entity.cloneAt)

### `actor_trace_without_liquids` {#actor_trace_without_liquids}

```c
bool (*actor_trace_without_liquids)(PierActorId actor, float max_dist, bool include_actors, void* ctx, PierStrSink sink);
```

Traces the actor's line of sight against blocks whose material is not liquid. When `include_actors` is true, actors can be hit before the first matching block. Returns the same hit record as `edit_trace_ray`. A miss is a successful query. Server thread; returns false for a missing actor or sink, or an invalid distance.

- Call: `api->actor_trace_without_liquids(actor, max_dist, include_actors, ctx, sink)`
- Parameters:
    - actor : `PierActorId`
    - max_dist : `float`
    - include_actors : `bool`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 376, counting from 0
- Callers in each binding:
    - Go: [`Raw.ActorTraceWithoutLiquids`](../go/raw.md#Raw.ActorTraceWithoutLiquids)

### `actor_keep_contacts` {#actor_keep_contacts}

```c
bool (*actor_keep_contacts)(PierModHandle mod, bool enabled);
```

Keeps projectiles that rest in a block, such as arrows and tridents, where they were saved when their chunk loads. The engine's first collision pass pushes an embedded one out of its block, and it falls. Only one whose block is still there is put back. Off by default, and on while any mod asks for it. A mod's request ends with it or with `enabled` false. False if a hook could not be installed. Thread-safe.

- Call: `api->actor_keep_contacts(mod, enabled)`
- Parameters:
    - mod : `PierModHandle`
    - enabled : `bool`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 411, counting from 0
- Callers in each binding:
    - Go: [`Raw.ActorKeepContacts`](../go/raw.md#Raw.ActorKeepContacts)

### `actor_rest_in_block` {#actor_rest_in_block}

```c
bool (*actor_rest_in_block)(PierActorId id, double x, double y, double z,
                            double hit_x, double hit_y, double hit_z);
```

Puts a projectile to rest in the block its StuckToBlockPos names, as an arrow or a trident rests that has hit it. One that `edit_spawn_entity_nbt` makes from a saved one is pushed out of its block by the engine's collision pass and falls; this call, in the same tick, puts it back. x, y, z is where it rests and hit\_\* the point it struck, both world coordinates within that block. Nothing of the hit happens again. False for an actor that is not a projectile or is moving, for points outside the block, and for a block that is air or not loaded. Server thread only.

- Call: `api->actor_rest_in_block(id, x, y, z, hit_x, hit_y, hit_z)`
- Parameters:
    - id : `PierActorId`
    - x : `double`
    - y : `double`
    - z : `double`
    - hit_x : `double`
    - hit_y : `double`
    - hit_z : `double`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 412, counting from 0
- Callers in each binding:
    - Go: [`Raw.ActorRestInBlock`](../go/raw.md#Raw.ActorRestInBlock)

## `PierActorNumProp` {#PierActorNumProp}

`actor_get_num` / `actor_set_num` keys. (S)=settable via `actor_set_num`.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_APROP_POS_X"></span>`PIER_APROP_POS_X` | `0` | (G) `Actor::getPosition()`.x (feet: getFeetPos for players; POS\_\* uses getPosition) |
| <span id="PIER_APROP_POS_Y"></span>`PIER_APROP_POS_Y` | `1` | (G) |
| <span id="PIER_APROP_POS_Z"></span>`PIER_APROP_POS_Z` | `2` | (G) |
| <span id="PIER_APROP_ROT_PITCH"></span>`PIER_APROP_ROT_PITCH` | `3` | (G) `Actor::getRotation()`.x |
| <span id="PIER_APROP_ROT_YAW"></span>`PIER_APROP_ROT_YAW` | `4` | (G) `Actor::getRotation()`.y |
| <span id="PIER_APROP_DIMENSION"></span>`PIER_APROP_DIMENSION` | `5` | (G) `Actor::getDimensionId` |
| <span id="PIER_APROP_HEALTH"></span>`PIER_APROP_HEALTH` | `6` | (G) `Actor::getHealth`; heal/hurt via actions |
| <span id="PIER_APROP_MAX_HEALTH"></span>`PIER_APROP_MAX_HEALTH` | `7` | (G) `Actor::getMaxHealth` |
| <span id="PIER_APROP_IS_ALIVE"></span>`PIER_APROP_IS_ALIVE` | `8` | (G) `Actor::isAlive` |
| <span id="PIER_APROP_IS_ON_GROUND"></span>`PIER_APROP_IS_ON_GROUND` | `9` | (G) `Actor::isOnGround` |
| <span id="PIER_APROP_IS_IN_WATER"></span>`PIER_APROP_IS_IN_WATER` | `10` | (G) `Actor::isInWater` |
| <span id="PIER_APROP_IS_IN_LAVA"></span>`PIER_APROP_IS_IN_LAVA` | `11` | (G) `Actor::isInLava` |
| <span id="PIER_APROP_IS_ON_FIRE"></span>`PIER_APROP_IS_ON_FIRE` | `12` | (G) `Actor::isOnFire` |
| <span id="PIER_APROP_IS_INVISIBLE"></span>`PIER_APROP_IS_INVISIBLE` | `13` | (G) `Actor::isInvisible` |
| <span id="PIER_APROP_IS_SNEAKING"></span>`PIER_APROP_IS_SNEAKING` | `14` | (G) `Actor::isSneaking` |
| <span id="PIER_APROP_IS_BABY"></span>`PIER_APROP_IS_BABY` | `15` | (G) `Actor::isBaby` |
| <span id="PIER_APROP_IS_RIDING"></span>`PIER_APROP_IS_RIDING` | `16` | (G) `Actor::isRiding` |
| <span id="PIER_APROP_IS_TAME"></span>`PIER_APROP_IS_TAME` | `17` | (G) `Actor::isTame` |
| <span id="PIER_APROP_SPEED"></span>`PIER_APROP_SPEED` | `18` | (G) `Actor::getSpeedInMetersPerSecond` |
| <span id="PIER_APROP_VIEW_X"></span>`PIER_APROP_VIEW_X` | `19` | (G) `Actor::getViewVector()`.x |
| <span id="PIER_APROP_VIEW_Y"></span>`PIER_APROP_VIEW_Y` | `20` | (G) `Actor::getViewVector()`.y |
| <span id="PIER_APROP_VIEW_Z"></span>`PIER_APROP_VIEW_Z` | `21` | (G) `Actor::getViewVector()`.z |
| <span id="PIER_APROP_VEL_X"></span>`PIER_APROP_VEL_X` | `22` | (G) `Actor::getVelocity()`.x |
| <span id="PIER_APROP_VEL_Y"></span>`PIER_APROP_VEL_Y` | `23` | (G) `Actor::getVelocity()`.y |
| <span id="PIER_APROP_VEL_Z"></span>`PIER_APROP_VEL_Z` | `24` | (G) `Actor::getVelocity()`.z |
| <span id="PIER_APROP_HEAD_X"></span>`PIER_APROP_HEAD_X` | `25` | (G) `Actor::getHeadPos()`.x |
| <span id="PIER_APROP_HEAD_Y"></span>`PIER_APROP_HEAD_Y` | `26` | (G) `Actor::getHeadPos()`.y |
| <span id="PIER_APROP_HEAD_Z"></span>`PIER_APROP_HEAD_Z` | `27` | (G) `Actor::getHeadPos()`.z |
| <span id="PIER_APROP_FEET_X"></span>`PIER_APROP_FEET_X` | `28` | (G) `Actor::getFeetPos()`.x |
| <span id="PIER_APROP_FEET_Y"></span>`PIER_APROP_FEET_Y` | `29` | (G) `Actor::getFeetPos()`.y |
| <span id="PIER_APROP_FEET_Z"></span>`PIER_APROP_FEET_Z` | `30` | (G) `Actor::getFeetPos()`.z |
| <span id="PIER_APROP_FALL_DISTANCE"></span>`PIER_APROP_FALL_DISTANCE` | `31` | (G) `Actor::getFallDistance` |
| <span id="PIER_APROP_IS_PERSISTENT"></span>`PIER_APROP_IS_PERSISTENT` | `32` | (G) `Actor::isPersistent` |
| <span id="PIER_APROP_IS_LEASHED"></span>`PIER_APROP_IS_LEASHED` | `33` | (G) `Actor::isLeashed` |
| <span id="PIER_APROP_IS_INVULNERABLE"></span>`PIER_APROP_IS_INVULNERABLE` | `34` | (G) `Actor::isInvulnerable` |
| <span id="PIER_APROP_VARIANT"></span>`PIER_APROP_VARIANT` | `35` | (G) `Actor::getVariant` |
| <span id="PIER_APROP_MARK_VARIANT"></span>`PIER_APROP_MARK_VARIANT` | `36` | (G) `Actor::getMarkVariant` |
| <span id="PIER_APROP_SCALE"></span>`PIER_APROP_SCALE` | `37` | (G) `Actor::getScaleFactor` |
| <span id="PIER_APROP_BRIGHTNESS"></span>`PIER_APROP_BRIGHTNESS` | `38` | (G) `Actor::getBrightness` |
| <span id="PIER_APROP_RADIUS"></span>`PIER_APROP_RADIUS` | `39` | (G) `Actor::getRadius` |
| <span id="PIER_APROP_HAS_TOTEM"></span>`PIER_APROP_HAS_TOTEM` | `40` | (G) `Actor::hasTotemEquipped` |
| <span id="PIER_APROP_IS_IN_RAIN"></span>`PIER_APROP_IS_IN_RAIN` | `41` | (G) `Actor::isInRain` |
| <span id="PIER_APROP_IS_IN_SNOW"></span>`PIER_APROP_IS_IN_SNOW` | `42` | (G) `Actor::isInSnow` |
| <span id="PIER_APROP_IS_IN_THUNDERSTORM"></span>`PIER_APROP_IS_IN_THUNDERSTORM` | `43` | (G) `Actor::isInThunderstorm` |
| <span id="PIER_APROP_IS_FROZEN"></span>`PIER_APROP_IS_FROZEN` | `44` | (G) `Actor::isFrozen` |
| <span id="PIER_APROP_IS_IN_LOVE"></span>`PIER_APROP_IS_IN_LOVE` | `45` | (G) `Actor::isInLove` |
| <span id="PIER_APROP_DEATH_TIME"></span>`PIER_APROP_DEATH_TIME` | `46` | (G) `Actor::getDeathTime` |
| <span id="PIER_APROP_HAS_PASSENGER"></span>`PIER_APROP_HAS_PASSENGER` | `47` | (G) `Actor::hasPassenger` |
| <span id="PIER_APROP_IS_SPRINTING"></span>`PIER_APROP_IS_SPRINTING` | `48` | `Actor::isSprinting` |
| <span id="PIER_APROP_IS_SWIMMING"></span>`PIER_APROP_IS_SWIMMING` | `49` | `Actor::isSwimming` |
| <span id="PIER_APROP_IS_SLEEPING"></span>`PIER_APROP_IS_SLEEPING` | `50` | `Actor::isSleeping` |
| <span id="PIER_APROP_IS_SITTING"></span>`PIER_APROP_IS_SITTING` | `51` | `Actor::isSitting` |
| <span id="PIER_APROP_IS_ANGRY"></span>`PIER_APROP_IS_ANGRY` | `52` | `Actor::isAngry` |
| <span id="PIER_APROP_STRENGTH"></span>`PIER_APROP_STRENGTH` | `53` | `Actor::getStrength` |
| <span id="PIER_APROP_IS_PLAYER"></span>`PIER_APROP_IS_PLAYER` | `54` | `Actor::isPlayer` |
| <span id="PIER_APROP_IS_SIMULATED_PLAYER"></span>`PIER_APROP_IS_SIMULATED_PLAYER` | `55` | `Actor::isSimulatedPlayer` |
| <span id="PIER_APROP_ENTITY_TYPE"></span>`PIER_APROP_ENTITY_TYPE` | `56` | `Actor::getEntityTypeId`, the bits of an entity entry of `registry_list` |
| <span id="PIER_APROP_CAN_FLY"></span>`PIER_APROP_CAN_FLY` | `57` | `Actor::canFly` |
| <span id="PIER_APROP_IS_SURFACE_MOB"></span>`PIER_APROP_IS_SURFACE_MOB` | `58` | Surface classification recorded by the spawner. |

## `PierActorStrProp` {#PierActorStrProp}

`actor_get_str` keys.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_ASTR_TYPE_NAME"></span>`PIER_ASTR_TYPE_NAME` | `0` | `Actor::getTypeName` |
| <span id="PIER_ASTR_NAME_TAG"></span>`PIER_ASTR_NAME_TAG` | `1` | `Actor::getNameTag` |
| <span id="PIER_ASTR_SCORE_TAG"></span>`PIER_ASTR_SCORE_TAG` | `2` | Only actors with synchronized Score data. |
| <span id="PIER_ASTR_FILTERED_NAME"></span>`PIER_ASTR_FILTERED_NAME` | `3` | `Actor::getFilteredNameTag` |
| <span id="PIER_ASTR_TAGS"></span>`PIER_ASTR_TAGS` | `4` | `Actor::getTags` as a JSON array of strings |
| <span id="PIER_ASTR_OWNER_ID"></span>`PIER_ASTR_OWNER_ID` | `5` | `Actor::getOwnerId` as a decimal actor id, -1 when it has none |
