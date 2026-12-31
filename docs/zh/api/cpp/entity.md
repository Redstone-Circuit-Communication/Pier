# 实体

??? note "abi.h 里的分节说明"

    **§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）**

    **实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）**

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    世界快照。服务器线程。成功的调用向 sink 写入一个 UTF-8 JSON 值。
    返回 false 表示世界或区块不可用，或参数无效。
    区块查询从不加载区块。快照与之后的世界变化无关。

    **ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）**

    宿主的函数表如果在其中某个槽位之前就结束了，会拒绝照着它编译的 mod。

## 槽位 {#slots}

### `list_actors` {#list_actors}

```c
void (*list_actors)(int32_t dim, void* ctx, PierActorSink sink);
```

列出活着的实体；`dim` 为 -1 表示所有维度。

- 调用形式：`api->list_actors(dim, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - ctx : `void*`
    - sink : `PierActorSink`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 69 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ListActors`](../go/entity.md#ListActors)
    - Zig：[`server.listActors`](../zig/server.md#server.listActors)

### `actor_snapshot` {#actor_snapshot}

```c
bool (*actor_snapshot)(PierActorId id, void* ctx, PierStrSink snbt_sink);
```

完整的 `Actor::save` NBT，以 SNBT 给出。

- 调用形式：`api->actor_snapshot(id, ctx, snbt_sink)`
- 参数：
    - id : `PierActorId`
    - ctx : `void*`
    - snbt_sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 70 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Snapshot`](../go/entity.md#Entity.Snapshot)、[`Raw.ActorSnapshot`](../go/raw.md#Raw.ActorSnapshot)
    - Zig：[`Entity.snapshot`](../zig/entity.md#Entity.snapshot)

### `actor_get_num` {#actor_get_num}

```c
bool (*actor_get_num)(PierActorId id, int32_t prop, double* out);
```

- 调用形式：`api->actor_get_num(id, prop, out)`
- 参数：
    - id : `PierActorId`
    - prop : `int32_t`
    - out : `double*`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 71 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.PosX`](../go/entity.md#Entity.PosX)、[`Entity.PosY`](../go/entity.md#Entity.PosY)、[`Entity.PosZ`](../go/entity.md#Entity.PosZ)、[`Entity.RotPitch`](../go/entity.md#Entity.RotPitch)、[`Entity.RotYaw`](../go/entity.md#Entity.RotYaw)、[`Entity.Dimension`](../go/entity.md#Entity.Dimension) 等，共 60 个
    - Zig：[`Entity.posX`](../zig/entity.md#Entity.posX)、[`Entity.posY`](../zig/entity.md#Entity.posY)、[`Entity.posZ`](../zig/entity.md#Entity.posZ)、[`Entity.rotPitch`](../zig/entity.md#Entity.rotPitch)、[`Entity.rotYaw`](../zig/entity.md#Entity.rotYaw)、[`Entity.dimension`](../zig/entity.md#Entity.dimension) 等，共 59 个

### `actor_get_str` {#actor_get_str}

```c
bool (*actor_get_str)(PierActorId id, int32_t prop, void* ctx, PierStrSink sink);
```

- 调用形式：`api->actor_get_str(id, prop, ctx, sink)`
- 参数：
    - id : `PierActorId`
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 72 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.TypeName`](../go/entity.md#Entity.TypeName)、[`Entity.NameTag`](../go/entity.md#Entity.NameTag)、[`Entity.ScoreTag`](../go/entity.md#Entity.ScoreTag)、[`Entity.FilteredName`](../go/entity.md#Entity.FilteredName)、[`Entity.Tags`](../go/entity.md#Entity.Tags)、[`Entity.OwnerId`](../go/entity.md#Entity.OwnerId) 等，共 7 个
    - Zig：[`Entity.typeName`](../zig/entity.md#Entity.typeName)、[`Entity.nameTag`](../zig/entity.md#Entity.nameTag)、[`Entity.scoreTag`](../zig/entity.md#Entity.scoreTag)、[`Entity.filteredName`](../zig/entity.md#Entity.filteredName)、[`Entity.tags`](../zig/entity.md#Entity.tags)、[`Entity.ownerId`](../zig/entity.md#Entity.ownerId)

### `actor_kill` {#actor_kill}

```c
bool (*actor_kill)(PierActorId id);
```

杀死实体。Actor::kill。

- 调用形式：`api->actor_kill(id)`
- 参数：
    - id : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 73 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Kill`](../go/entity.md#Entity.Kill)、[`Raw.ActorKill`](../go/raw.md#Raw.ActorKill)
    - Zig：[`Entity.kill`](../zig/entity.md#Entity.kill)

### `actor_despawn` {#actor_despawn}

```c
bool (*actor_despawn)(PierActorId id);
```

移除实体而不杀死它，所以不会掉落任何东西。Actor::despawn。

- 调用形式：`api->actor_despawn(id)`
- 参数：
    - id : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 74 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Despawn`](../go/entity.md#Entity.Despawn)、[`Raw.ActorDespawn`](../go/raw.md#Raw.ActorDespawn)
    - Zig：[`Entity.despawn`](../zig/entity.md#Entity.despawn)

### `actor_heal` {#actor_heal}

```c
bool (*actor_heal)(PierActorId id, int32_t amount);
```

为实体恢复 `amount` 点生命。Actor::heal。

- 调用形式：`api->actor_heal(id, amount)`
- 参数：
    - id : `PierActorId`
    - amount : `int32_t`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 75 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Heal`](../go/entity.md#Entity.Heal)、[`Raw.ActorHeal`](../go/raw.md#Raw.ActorHeal)
    - Zig：[`Entity.heal`](../zig/entity.md#Entity.heal)

### `actor_set_on_fire` {#actor_set_on_fire}

```c
bool (*actor_set_on_fire)(PierActorId id, int32_t seconds);
```

让实体着火 `seconds` 秒。Actor::setOnFire。

- 调用形式：`api->actor_set_on_fire(id, seconds)`
- 参数：
    - id : `PierActorId`
    - seconds : `int32_t`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 76 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetOnFire`](../go/entity.md#Entity.SetOnFire)、[`Raw.ActorSetOnFire`](../go/raw.md#Raw.ActorSetOnFire)
    - Zig：[`Entity.setOnFire`](../zig/entity.md#Entity.setOnFire)

### `actor_teleport` {#actor_teleport}

```c
bool (*actor_teleport)(PierActorId id, int32_t dim, double x, double y, double z);
```

把实体移到维度 `dim`（任何已注册维度）中的 x, y, z。Actor::teleport。

- 调用形式：`api->actor_teleport(id, dim, x, y, z)`
- 参数：
    - id : `PierActorId`
    - dim : `int32_t`
    - x : `double`
    - y : `double`
    - z : `double`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 77 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Teleport`](../go/entity.md#Entity.Teleport)、[`Raw.ActorTeleport`](../go/raw.md#Raw.ActorTeleport)
    - Zig：[`Entity.teleport`](../zig/entity.md#Entity.teleport)

### `actor_set_name_tag` {#actor_set_name_tag}

```c
bool (*actor_set_name_tag)(PierActorId id, PierStr name);
```

把实体的名牌设为 `name`。Actor::setNameTag。

- 调用形式：`api->actor_set_name_tag(id, name)`
- 参数：
    - id : `PierActorId`
    - name : `PierStr`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 78 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetNameTag`](../go/entity.md#Entity.SetNameTag)、[`Raw.ActorSetNameTag`](../go/raw.md#Raw.ActorSetNameTag)
    - Zig：[`Entity.setNameTag`](../zig/entity.md#Entity.setNameTag)

### `actor_add_tag` {#actor_add_tag}

```c
bool (*actor_add_tag)(PierActorId id, PierStr tag, void* ctx, PierStrSink out);
```

添加标签 `tag`；标签集合有变化时写入 "1"，否则写入 "0"。Actor::addTag。

- 调用形式：`api->actor_add_tag(id, tag, ctx, out)`
- 参数：
    - id : `PierActorId`
    - tag : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 79 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.AddTag`](../go/entity.md#Entity.AddTag)、[`Raw.ActorAddTag`](../go/raw.md#Raw.ActorAddTag)
    - Zig：[`Entity.addTag`](../zig/entity.md#Entity.addTag)

### `actor_remove_tag` {#actor_remove_tag}

```c
bool (*actor_remove_tag)(PierActorId id, PierStr tag, void* ctx, PierStrSink out);
```

移除标签 `tag`；标签集合有变化时写入 "1"，否则写入 "0"。Actor::removeTag。

- 调用形式：`api->actor_remove_tag(id, tag, ctx, out)`
- 参数：
    - id : `PierActorId`
    - tag : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 80 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.RemoveTag`](../go/entity.md#Entity.RemoveTag)、[`Raw.ActorRemoveTag`](../go/raw.md#Raw.ActorRemoveTag)
    - Zig：[`Entity.removeTag`](../zig/entity.md#Entity.removeTag)

### `actor_has_tag` {#actor_has_tag}

```c
bool (*actor_has_tag)(PierActorId id, PierStr tag, void* ctx, PierStrSink out);
```

实体带有标签 `tag` 时写入 "1"，否则写入 "0"。Actor::hasTag。

- 调用形式：`api->actor_has_tag(id, tag, ctx, out)`
- 参数：
    - id : `PierActorId`
    - tag : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 81 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.HasTag`](../go/entity.md#Entity.HasTag)、[`Raw.ActorHasTag`](../go/raw.md#Raw.ActorHasTag)
    - Zig：[`Entity.hasTag`](../zig/entity.md#Entity.hasTag)

### `actor_add_effect` {#actor_add_effect}

```c
bool (*actor_add_effect)(PierActorId id, PierStr effect, int32_t ticks, int32_t amplifier, bool visible);
```

给实体施加名为 `effect` 的效果，持续 `ticks` tick，等级为 `amplifier`，`visible` 时显示粒子。
 先 MobEffect::getByName，再 Actor::addEffect。

- 调用形式：`api->actor_add_effect(id, effect, ticks, amplifier, visible)`
- 参数：
    - id : `PierActorId`
    - effect : `PierStr`
    - ticks : `int32_t`
    - amplifier : `int32_t`
    - visible : `bool`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 82 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.AddEffect`](../go/entity.md#Entity.AddEffect)、[`Raw.ActorAddEffect`](../go/raw.md#Raw.ActorAddEffect)
    - Zig：[`Entity.addEffect`](../zig/entity.md#Entity.addEffect)

### `actor_remove_effect` {#actor_remove_effect}

```c
bool (*actor_remove_effect)(PierActorId id, PierStr effect);
```

移除名为 `effect` 的效果。Actor::removeEffect。

- 调用形式：`api->actor_remove_effect(id, effect)`
- 参数：
    - id : `PierActorId`
    - effect : `PierStr`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 83 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.RemoveEffect`](../go/entity.md#Entity.RemoveEffect)、[`Raw.ActorRemoveEffect`](../go/raw.md#Raw.ActorRemoveEffect)
    - Zig：[`Entity.removeEffect`](../zig/entity.md#Entity.removeEffect)

### `actor_clear_effects` {#actor_clear_effects}

```c
bool (*actor_clear_effects)(PierActorId id);
```

移除所有效果。Actor::removeAllEffects。

- 调用形式：`api->actor_clear_effects(id)`
- 参数：
    - id : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 84 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.ClearEffects`](../go/entity.md#Entity.ClearEffects)、[`Raw.ActorClearEffects`](../go/raw.md#Raw.ActorClearEffects)
    - Zig：[`Entity.clearEffects`](../zig/entity.md#Entity.clearEffects)

### `actor_hurt` {#actor_hurt}

```c
bool (*actor_hurt)(PierActorId id, float damage);
```

以通用伤害来源对实体造成 `damage` 点伤害。Actor::hurt。

- 调用形式：`api->actor_hurt(id, damage)`
- 参数：
    - id : `PierActorId`
    - damage : `float`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 85 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Hurt`](../go/entity.md#Entity.Hurt)、[`Raw.ActorHurt`](../go/raw.md#Raw.ActorHurt)
    - Zig：[`Entity.hurt`](../zig/entity.md#Entity.hurt)

### `actor_attribute_get` {#actor_attribute_get}

```c
bool (*actor_attribute_get)(PierActorId id, PierStr name, void* ctx, PierStrSink out);
```

写入名为 `name` 的属性（例如 "minecraft:health"）的当前值。

- 调用形式：`api->actor_attribute_get(id, name, ctx, out)`
- 参数：
    - id : `PierActorId`
    - name : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 86 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.AttributeGet`](../go/entity.md#Entity.AttributeGet)、[`Raw.ActorAttributeGet`](../go/raw.md#Raw.ActorAttributeGet)
    - Zig：[`Entity.attributeGet`](../zig/entity.md#Entity.attributeGet)

### `actor_attribute_info` {#actor_attribute_info}

```c
bool (*actor_attribute_info)(PierActorId id, PierStr name, void* ctx, PierStrSink out);
```

把名为 `name` 的属性写成 JSON `{current, min, max, default}`。

- 调用形式：`api->actor_attribute_info(id, name, ctx, out)`
- 参数：
    - id : `PierActorId`
    - name : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 87 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.AttributeInfo`](../go/entity.md#Entity.AttributeInfo)、[`Raw.ActorAttributeInfo`](../go/raw.md#Raw.ActorAttributeInfo)
    - Zig：[`Entity.attributeInfo`](../zig/entity.md#Entity.attributeInfo)

### `actor_set_variant` {#actor_set_variant}

```c
bool (*actor_set_variant)(PierActorId id, double variant);
```

设置实体的变种。Actor::setVariant。

- 调用形式：`api->actor_set_variant(id, variant)`
- 参数：
    - id : `PierActorId`
    - variant : `double`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 88 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetVariant`](../go/entity.md#Entity.SetVariant)、[`Raw.ActorSetVariant`](../go/raw.md#Raw.ActorSetVariant)
    - Zig：[`Entity.setVariant`](../zig/entity.md#Entity.setVariant)

### `actor_set_mark_variant` {#actor_set_mark_variant}

```c
bool (*actor_set_mark_variant)(PierActorId id, double variant);
```

设置实体的标记变种。Actor::setMarkVariant。

- 调用形式：`api->actor_set_mark_variant(id, variant)`
- 参数：
    - id : `PierActorId`
    - variant : `double`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 89 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetMarkVariant`](../go/entity.md#Entity.SetMarkVariant)、[`Raw.ActorSetMarkVariant`](../go/raw.md#Raw.ActorSetMarkVariant)
    - Zig：[`Entity.setMarkVariant`](../zig/entity.md#Entity.setMarkVariant)

### `actor_set_persistent` {#actor_set_persistent}

```c
bool (*actor_set_persistent)(PierActorId id);
```

让实体不会自然消失。Actor::setPersistent。

- 调用形式：`api->actor_set_persistent(id)`
- 参数：
    - id : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 90 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetPersistent`](../go/entity.md#Entity.SetPersistent)、[`Raw.ActorSetPersistent`](../go/raw.md#Raw.ActorSetPersistent)
    - Zig：[`Entity.setPersistent`](../zig/entity.md#Entity.setPersistent)

### `actor_set_leash_holder` {#actor_set_leash_holder}

```c
bool (*actor_set_leash_holder)(PierActorId id, PierActorId holder);
```

用拴绳把实体拴到实体 `holder` 上。Actor::setLeashHolder。

- 调用形式：`api->actor_set_leash_holder(id, holder)`
- 参数：
    - id : `PierActorId`
    - holder : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 91 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetLeashHolder`](../go/entity.md#Entity.SetLeashHolder)、[`Raw.ActorSetLeashHolder`](../go/raw.md#Raw.ActorSetLeashHolder)
    - Zig：[`Entity.setLeashHolder`](../zig/entity.md#Entity.setLeashHolder)

### `actor_set_invisible` {#actor_set_invisible}

```c
bool (*actor_set_invisible)(PierActorId id, bool value);
```

让实体隐身，或恢复可见。Actor::setInvisible。

- 调用形式：`api->actor_set_invisible(id, value)`
- 参数：
    - id : `PierActorId`
    - value : `bool`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 92 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetInvisible`](../go/entity.md#Entity.SetInvisible)、[`Raw.ActorSetInvisible`](../go/raw.md#Raw.ActorSetInvisible)
    - Zig：[`Entity.setInvisible`](../zig/entity.md#Entity.setInvisible)

### `actor_set_sneaking` {#actor_set_sneaking}

```c
bool (*actor_set_sneaking)(PierActorId id, bool value);
```

让实体潜行，或站起。Actor::setSneaking。

- 调用形式：`api->actor_set_sneaking(id, value)`
- 参数：
    - id : `PierActorId`
    - value : `bool`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 93 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetSneaking`](../go/entity.md#Entity.SetSneaking)、[`Raw.ActorSetSneaking`](../go/raw.md#Raw.ActorSetSneaking)
    - Zig：[`Entity.setSneaking`](../zig/entity.md#Entity.setSneaking)

### `actor_set_name_tag_visible` {#actor_set_name_tag_visible}

```c
bool (*actor_set_name_tag_visible)(PierActorId id, bool value);
```

显示或隐藏实体的名牌。Actor::setNameTagVisible。

- 调用形式：`api->actor_set_name_tag_visible(id, value)`
- 参数：
    - id : `PierActorId`
    - value : `bool`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 94 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetNameTagVisible`](../go/entity.md#Entity.SetNameTagVisible)、[`Raw.ActorSetNameTagVisible`](../go/raw.md#Raw.ActorSetNameTagVisible)
    - Zig：[`Entity.setNameTagVisible`](../zig/entity.md#Entity.setNameTagVisible)

### `actor_set_target` {#actor_set_target}

```c
bool (*actor_set_target)(PierActorId id, PierActorId target);
```

把实体的目标设为实体 `target`。Actor::setTarget。

- 调用形式：`api->actor_set_target(id, target)`
- 参数：
    - id : `PierActorId`
    - target : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 95 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetTarget`](../go/entity.md#Entity.SetTarget)、[`Raw.ActorSetTarget`](../go/raw.md#Raw.ActorSetTarget)
    - Zig：[`Entity.setTarget`](../zig/entity.md#Entity.setTarget)

### `actor_set_owner` {#actor_set_owner}

```c
bool (*actor_set_owner)(PierActorId id, PierActorId owner);
```

把实体的主人设为实体 `owner`。Actor::setOwner。

- 调用形式：`api->actor_set_owner(id, owner)`
- 参数：
    - id : `PierActorId`
    - owner : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 96 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetOwner`](../go/entity.md#Entity.SetOwner)、[`Raw.ActorSetOwner`](../go/raw.md#Raw.ActorSetOwner)
    - Zig：[`Entity.setOwner`](../zig/entity.md#Entity.setOwner)

### `actor_burn` {#actor_burn}

```c
bool (*actor_burn)(PierActorId id, int32_t damage);
```

造成 `damage` 点火焰伤害。Actor::burn。

- 调用形式：`api->actor_burn(id, damage)`
- 参数：
    - id : `PierActorId`
    - damage : `int32_t`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 97 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Burn`](../go/entity.md#Entity.Burn)、[`Raw.ActorBurn`](../go/raw.md#Raw.ActorBurn)
    - Zig：[`Entity.burn`](../zig/entity.md#Entity.burn)

### `actor_stop_fire` {#actor_stop_fire}

```c
bool (*actor_stop_fire)(PierActorId id);
```

扑灭实体身上的火。Actor::extinguishFire。

- 调用形式：`api->actor_stop_fire(id)`
- 参数：
    - id : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 98 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.StopFire`](../go/entity.md#Entity.StopFire)、[`Raw.ActorStopFire`](../go/raw.md#Raw.ActorStopFire)
    - Zig：[`Entity.stopFire`](../zig/entity.md#Entity.stopFire)

### `actor_set_velocity` {#actor_set_velocity}

```c
bool (*actor_set_velocity)(PierActorId id, float x, float y, float z);
```

把速度设为 x, y, z（每 tick 的方块数）。Actor::setVelocity。

- 调用形式：`api->actor_set_velocity(id, x, y, z)`
- 参数：
    - id : `PierActorId`
    - x : `float`
    - y : `float`
    - z : `float`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 99 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetVelocity`](../go/entity.md#Entity.SetVelocity)、[`Raw.ActorSetVelocity`](../go/raw.md#Raw.ActorSetVelocity)
    - Zig：[`Entity.setVelocity`](../zig/entity.md#Entity.setVelocity)

### `actor_apply_impulse` {#actor_apply_impulse}

```c
bool (*actor_apply_impulse)(PierActorId id, float x, float y, float z);
```

把冲量 x, y, z 加到速度上。Actor::applyImpulse。

- 调用形式：`api->actor_apply_impulse(id, x, y, z)`
- 参数：
    - id : `PierActorId`
    - x : `float`
    - y : `float`
    - z : `float`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 100 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.ApplyImpulse`](../go/entity.md#Entity.ApplyImpulse)、[`Raw.ActorApplyImpulse`](../go/raw.md#Raw.ActorApplyImpulse)
    - Zig：[`Entity.applyImpulse`](../zig/entity.md#Entity.applyImpulse)

### `actor_set_score_tag` {#actor_set_score_tag}

```c
bool (*actor_set_score_tag)(PierActorId id, PierStr text);
```

设置显示在实体名字下方的文本；实体没有分数标签时返回 false。

- 调用形式：`api->actor_set_score_tag(id, text)`
- 参数：
    - id : `PierActorId`
    - text : `PierStr`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 101 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetScoreTag`](../go/entity.md#Entity.SetScoreTag)、[`Raw.ActorSetScoreTag`](../go/raw.md#Raw.ActorSetScoreTag)
    - Zig：[`Entity.setScoreTag`](../zig/entity.md#Entity.setScoreTag)

### `actor_set_skin_id` {#actor_set_skin_id}

```c
bool (*actor_set_skin_id)(PierActorId id, int32_t skin);
```

设置实体的皮肤 id。Actor::setSkinID。

- 调用形式：`api->actor_set_skin_id(id, skin)`
- 参数：
    - id : `PierActorId`
    - skin : `int32_t`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 102 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetSkinId`](../go/entity.md#Entity.SetSkinId)、[`Raw.ActorSetSkinId`](../go/raw.md#Raw.ActorSetSkinId)
    - Zig：[`Entity.setSkinId`](../zig/entity.md#Entity.setSkinId)

### `actor_set_strength` {#actor_set_strength}

```c
bool (*actor_set_strength)(PierActorId id, int32_t strength);
```

设置实体的强度。Actor::setStrength。

- 调用形式：`api->actor_set_strength(id, strength)`
- 参数：
    - id : `PierActorId`
    - strength : `int32_t`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 103 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetStrength`](../go/entity.md#Entity.SetStrength)、[`Raw.ActorSetStrength`](../go/raw.md#Raw.ActorSetStrength)
    - Zig：[`Entity.setStrength`](../zig/entity.md#Entity.setStrength)

### `actor_remove_all_passengers` {#actor_remove_all_passengers}

```c
bool (*actor_remove_all_passengers)(PierActorId id);
```

让骑在实体上的所有东西下来。Actor::removeAllPassengers。

- 调用形式：`api->actor_remove_all_passengers(id)`
- 参数：
    - id : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 104 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.RemoveAllPassengers`](../go/entity.md#Entity.RemoveAllPassengers)、[`Raw.ActorRemoveAllPassengers`](../go/raw.md#Raw.ActorRemoveAllPassengers)
    - Zig：[`Entity.removeAllPassengers`](../zig/entity.md#Entity.removeAllPassengers)

### `actor_execute_event` {#actor_execute_event}

```c
bool (*actor_execute_event)(PierActorId id, PierStr event);
```

在实体上触发名为 `event` 的实体事件。Actor::executeEvent。

- 调用形式：`api->actor_execute_event(id, event)`
- 参数：
    - id : `PierActorId`
    - event : `PierStr`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 105 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.ExecuteEvent`](../go/entity.md#Entity.ExecuteEvent)、[`Raw.ActorExecuteEvent`](../go/raw.md#Raw.ActorExecuteEvent)
    - Zig：[`Entity.executeEvent`](../zig/entity.md#Entity.executeEvent)

### `actor_set_sitting` {#actor_set_sitting}

```c
bool (*actor_set_sitting)(PierActorId id, bool value);
```

让实体坐下，或站起。Actor::setSitting。

- 调用形式：`api->actor_set_sitting(id, value)`
- 参数：
    - id : `PierActorId`
    - value : `bool`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 106 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetSitting`](../go/entity.md#Entity.SetSitting)、[`Raw.ActorSetSitting`](../go/raw.md#Raw.ActorSetSitting)
    - Zig：[`Entity.setSitting`](../zig/entity.md#Entity.setSitting)

### `actor_start_riding` {#actor_start_riding}

```c
bool (*actor_start_riding)(PierActorId id, PierActorId vehicle_id, bool force);
```

让实体骑上实体 `vehicle_id`；有 `force` 时即使坐骑没有空位也会骑上。Actor::startRiding。

- 调用形式：`api->actor_start_riding(id, vehicle_id, force)`
- 参数：
    - id : `PierActorId`
    - vehicle_id : `PierActorId`
    - force : `bool`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 107 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.StartRiding`](../go/entity.md#Entity.StartRiding)、[`Raw.ActorStartRiding`](../go/raw.md#Raw.ActorStartRiding)
    - Zig：[`Entity.startRiding`](../zig/entity.md#Entity.startRiding)

### `actor_attribute_set` {#actor_attribute_set}

```c
bool (*actor_attribute_set)(PierActorId id, PierStr name, float amount);
```

设置名为 `name` 的属性的当前值。BaseAttributeMap::setCurrentValue。

- 调用形式：`api->actor_attribute_set(id, name, amount)`
- 参数：
    - id : `PierActorId`
    - name : `PierStr`
    - amount : `float`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 108 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.AttributeSet`](../go/entity.md#Entity.AttributeSet)、[`Raw.ActorAttributeSet`](../go/raw.md#Raw.ActorAttributeSet)
    - Zig：[`Entity.attributeSet`](../zig/entity.md#Entity.attributeSet)

### `actor_attribute_set_max` {#actor_attribute_set_max}

```c
bool (*actor_attribute_set_max)(PierActorId id, PierStr name, float amount);
```

设置名为 `name` 的属性的最大值。BaseAttributeMap::setMaxValue。

- 调用形式：`api->actor_attribute_set_max(id, name, amount)`
- 参数：
    - id : `PierActorId`
    - name : `PierStr`
    - amount : `float`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 109 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.AttributeSetMax`](../go/entity.md#Entity.AttributeSetMax)、[`Raw.ActorAttributeSetMax`](../go/raw.md#Raw.ActorAttributeSetMax)
    - Zig：[`Entity.attributeSetMax`](../zig/entity.md#Entity.attributeSetMax)

### `actor_attribute_set_default` {#actor_attribute_set_default}

```c
bool (*actor_attribute_set_default)(PierActorId id, PierStr name, float amount);
```

设置名为 `name` 的属性的默认值。BaseAttributeMap::setDefaultValue。

- 调用形式：`api->actor_attribute_set_default(id, name, amount)`
- 参数：
    - id : `PierActorId`
    - name : `PierStr`
    - amount : `float`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 110 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.AttributeSetDefault`](../go/entity.md#Entity.AttributeSetDefault)、[`Raw.ActorAttributeSetDefault`](../go/raw.md#Raw.ActorAttributeSetDefault)
    - Zig：[`Entity.attributeSetDefault`](../zig/entity.md#Entity.attributeSetDefault)

### `actor_attribute_list` {#actor_attribute_list}

```c
bool (*actor_attribute_list)(PierActorId id, void* ctx, PierStrSink out);
```

写入一个 JSON 数组，列出这个实体拥有的、属性槽位认识的那些属性的名字。

- 调用形式：`api->actor_attribute_list(id, ctx, out)`
- 参数：
    - id : `PierActorId`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 111 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.AttributeList`](../go/entity.md#Entity.AttributeList)、[`Raw.ActorAttributeList`](../go/raw.md#Raw.ActorAttributeList)
    - Zig：[`Entity.attributeList`](../zig/entity.md#Entity.attributeList)

### `actor_set_rotation` {#actor_set_rotation}

```c
bool (*actor_set_rotation)(PierActorId id, double pitch, double yaw);
```

把实体的朝向设为俯仰角 `pitch` 和偏航角 `yaw`（单位为度）。Actor::setRotationWrapped。

- 调用形式：`api->actor_set_rotation(id, pitch, yaw)`
- 参数：
    - id : `PierActorId`
    - pitch : `double`
    - yaw : `double`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 112 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetRotation`](../go/entity.md#Entity.SetRotation)、[`Raw.ActorSetRotation`](../go/raw.md#Raw.ActorSetRotation)
    - Zig：[`Entity.setRotation`](../zig/entity.md#Entity.setRotation)

### `spawn_mob` {#spawn_mob}

```c
bool (*spawn_mob)(int32_t dim, PierStr type_name, double x, double y, double z, PierActorId* out);
```

生成一个生物（`Spawner::spawnMob`）；成功时 `*out` 是它的 `ActorUniqueID`。

- 调用形式：`api->spawn_mob(dim, type_name, x, y, z, out)`
- 参数：
    - dim : `int32_t`
    - type_name : `PierStr`
    - x : `double`
    - y : `double`
    - z : `double`
    - out : `PierActorId*`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 113 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`SpawnMob`](../go/entity.md#SpawnMob)、[`Raw.SpawnMob`](../go/raw.md#Raw.SpawnMob)
    - Zig：[`world.spawnMob`](../zig/world.md#world.spawnMob)

### `actor_get_vehicle` {#actor_get_vehicle}

```c
bool (*actor_get_vehicle)(PierActorId id, PierActorId* out);
```

- 调用形式：`api->actor_get_vehicle(id, out)`
- 参数：
    - id : `PierActorId`
    - out : `PierActorId*`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 208 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Vehicle`](../go/entity.md#Entity.Vehicle)、[`Raw.ActorGetVehicle`](../go/raw.md#Raw.ActorGetVehicle)

### `actor_get_first_passenger` {#actor_get_first_passenger}

```c
bool (*actor_get_first_passenger)(PierActorId id, PierActorId* out);
```

- 调用形式：`api->actor_get_first_passenger(id, out)`
- 参数：
    - id : `PierActorId`
    - out : `PierActorId*`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 209 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.FirstPassenger`](../go/entity.md#Entity.FirstPassenger)、[`Raw.ActorGetFirstPassenger`](../go/raw.md#Raw.ActorGetFirstPassenger)

### `actor_get_owner` {#actor_get_owner}

```c
bool (*actor_get_owner)(PierActorId id, PierActorId* out);
```

- 调用形式：`api->actor_get_owner(id, out)`
- 参数：
    - id : `PierActorId`
    - out : `PierActorId*`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 210 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Owner`](../go/entity.md#Entity.Owner)、[`Raw.ActorGetOwner`](../go/raw.md#Raw.ActorGetOwner)

### `actor_get_target` {#actor_get_target}

```c
bool (*actor_get_target)(PierActorId id, PierActorId* out);
```

- 调用形式：`api->actor_get_target(id, out)`
- 参数：
    - id : `PierActorId`
    - out : `PierActorId*`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 211 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Target`](../go/entity.md#Entity.Target)、[`Raw.ActorGetTarget`](../go/raw.md#Raw.ActorGetTarget)

### `actor_get_equipped_item` {#actor_get_equipped_item}

```c
bool (*actor_get_equipped_item)(PierActorId id, int32_t slot, void* ctx, PierStrSink sink);
```

`slot`：0=主手，1=副手，2=头盔，3=胸甲，4=护腿，5=靴子

- 调用形式：`api->actor_get_equipped_item(id, slot, ctx, sink)`
- 参数：
    - id : `PierActorId`
    - slot : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 212 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.EquippedItem`](../go/entity.md#Entity.EquippedItem)、[`Raw.ActorGetEquippedItem`](../go/raw.md#Raw.ActorGetEquippedItem)
    - Zig：[`Entity.equippedItem`](../zig/entity.md#Entity.equippedItem)

### `actor_set_equipped_item` {#actor_set_equipped_item}

```c
bool (*actor_set_equipped_item)(PierActorId id, int32_t slot, PierStr item_snbt);
```

- 调用形式：`api->actor_set_equipped_item(id, slot, item_snbt)`
- 参数：
    - id : `PierActorId`
    - slot : `int32_t`
    - item_snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 213 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetEquippedItem`](../go/entity.md#Entity.SetEquippedItem)、[`Raw.ActorSetEquippedItem`](../go/raw.md#Raw.ActorSetEquippedItem)
    - Zig：[`Entity.setEquippedItem`](../zig/entity.md#Entity.setEquippedItem)

### `actor_get_effects` {#actor_get_effects}

```c
bool (*actor_get_effects)(PierActorId id, void* ctx, PierStrSink sink);
```

SNBT `[{id, ticks, amplifier, visible},…]`

- 调用形式：`api->actor_get_effects(id, ctx, sink)`
- 参数：
    - id : `PierActorId`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 214 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Effects`](../go/entity.md#Entity.Effects)、[`Raw.ActorGetEffects`](../go/raw.md#Raw.ActorGetEffects)
    - Zig：[`Entity.effects`](../zig/entity.md#Entity.effects)

### `actor_get_status_flag` {#actor_get_status_flag}

```c
bool (*actor_get_status_flag)(PierActorId id, int32_t flag_index);
```

`flag_index`：`ActorFlags` 枚举的值（从 0 开始）。

- 调用形式：`api->actor_get_status_flag(id, flag_index)`
- 参数：
    - id : `PierActorId`
    - flag_index : `int32_t`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 215 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.StatusFlag`](../go/entity.md#Entity.StatusFlag)、[`Raw.ActorGetStatusFlag`](../go/raw.md#Raw.ActorGetStatusFlag)
    - Zig：[`Entity.statusFlag`](../zig/entity.md#Entity.statusFlag)

### `actor_set_status_flag` {#actor_set_status_flag}

```c
bool (*actor_set_status_flag)(PierActorId id, int32_t flag_index, bool value);
```

- 调用形式：`api->actor_set_status_flag(id, flag_index, value)`
- 参数：
    - id : `PierActorId`
    - flag_index : `int32_t`
    - value : `bool`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 216 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.SetStatusFlag`](../go/entity.md#Entity.SetStatusFlag)、[`Raw.ActorSetStatusFlag`](../go/raw.md#Raw.ActorSetStatusFlag)
    - Zig：[`Entity.setStatusFlag`](../zig/entity.md#Entity.setStatusFlag)

### `actor_trace_ray` {#actor_trace_ray}

```c
bool (*actor_trace_ray)(PierActorId id, float max_dist, bool include_actors, bool include_blocks, void* ctx,
                        PierStrSink sink);
```

SNBT `{type:"entity"|"block"|"none", pos:[x,y,z], entity_id?, block_name?}`

- 调用形式：`api->actor_trace_ray(id, max_dist, include_actors, include_blocks, ctx, sink)`
- 参数：
    - id : `PierActorId`
    - max_dist : `float`
    - include_actors : `bool`
    - include_blocks : `bool`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 217 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.TraceRay`](../go/entity.md#Entity.TraceRay)、[`Raw.ActorTraceRay`](../go/raw.md#Raw.ActorTraceRay)
    - Zig：[`Entity.traceRay`](../zig/entity.md#Entity.traceRay)

### `actor_distance_to` {#actor_distance_to}

```c
bool (*actor_distance_to)(PierActorId id, PierActorId other, double* out);
```

- 调用形式：`api->actor_distance_to(id, other, out)`
- 参数：
    - id : `PierActorId`
    - other : `PierActorId`
    - out : `double*`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 218 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.DistanceTo`](../go/entity.md#Entity.DistanceTo)、[`Raw.ActorDistanceTo`](../go/raw.md#Raw.ActorDistanceTo)
    - Zig：[`Entity.distanceTo`](../zig/entity.md#Entity.distanceTo)

### `actor_get_aabb` {#actor_get_aabb}

```c
bool (*actor_get_aabb)(PierActorId id, void* ctx, PierStrSink sink);
```

SNBT `{min:[x,y,z], max:[x,y,z]}`

- 调用形式：`api->actor_get_aabb(id, ctx, sink)`
- 参数：
    - id : `PierActorId`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 219 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.AABB`](../go/entity.md#Entity.AABB)、[`Raw.ActorGetAabb`](../go/raw.md#Raw.ActorGetAabb)
    - Zig：[`Entity.aabb`](../zig/entity.md#Entity.aabb)

### `actor_clone` {#actor_clone}

```c
bool (*actor_clone)(PierActorId id, int32_t dim, double x, double y, double z, PierActorId* out);
```

- 调用形式：`api->actor_clone(id, dim, x, y, z, out)`
- 参数：
    - id : `PierActorId`
    - dim : `int32_t`
    - x : `double`
    - y : `double`
    - z : `double`
    - out : `PierActorId*`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 220 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.Clone`](../go/entity.md#Entity.Clone)、[`Raw.ActorClone`](../go/raw.md#Raw.ActorClone)
    - Zig：[`Entity.cloneAt`](../zig/entity.md#Entity.cloneAt)

### `actor_trace_without_liquids` {#actor_trace_without_liquids}

```c
bool (*actor_trace_without_liquids)(PierActorId actor, float max_dist, bool include_actors, void* ctx, PierStrSink sink);
```

沿实体视线检测非液体材质的方块。include_actors 为真时也可先命中前方的实体。返回结构与 edit_trace_ray 相同；未命中仍是成功的查询。在服务端线程调用。实体或回调不存在或距离无效时返回 false。

- 调用形式：`api->actor_trace_without_liquids(actor, max_dist, include_actors, ctx, sink)`
- 参数：
    - actor : `PierActorId`
    - max_dist : `float`
    - include_actors : `bool`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 376 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ActorTraceWithoutLiquids`](../go/raw.md#Raw.ActorTraceWithoutLiquids)

### `actor_keep_contacts` {#actor_keep_contacts}

```c
bool (*actor_keep_contacts)(PierModHandle mod, bool enabled);
```

让扎在方块里的弹射物（例如箭和三叉戟）在所在区块加载时留在存档时的位置。引擎的第一次碰撞会把嵌在方块里的弹射物推出来，它随后就掉下去了。只有扎着的那个方块还在时才会放回去。

默认关闭，只要有一个模组要求就生效。模组卸载，或者把 `enabled` 设为 false，本模组的要求就结束。钩子装不上时返回 false。线程安全。

- 调用形式：`api->actor_keep_contacts(mod, enabled)`
- 参数：
    - mod : `PierModHandle`
    - enabled : `bool`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 411 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ActorKeepContacts`](../go/raw.md#Raw.ActorKeepContacts)

### `actor_rest_in_block` {#actor_rest_in_block}

```c
bool (*actor_rest_in_block)(PierActorId id, double x, double y, double z,
                            double hit_x, double hit_y, double hit_z);
```

让弹射物停在它的 StuckToBlockPos 所指的方块上，就像箭或三叉戟射中之后停在那里一样。edit_spawn_entity_nbt 由存档数据生成的弹射物，会被引擎的碰撞处理挤出方块，然后掉落；在同一刻调用它，就能放回去。x、y、z 是它停的位置，hit_* 是它击中的点，都是世界坐标，都要在那个方块之内。击中时发生的事不会再发生一次。实体不是弹射物或者正在运动、有一个点在方块之外、方块是空气或没有加载时返回 false。只能在服务端线程调用。

- 调用形式：`api->actor_rest_in_block(id, x, y, z, hit_x, hit_y, hit_z)`
- 参数：
    - id : `PierActorId`
    - x : `double`
    - y : `double`
    - z : `double`
    - hit_x : `double`
    - hit_y : `double`
    - hit_z : `double`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 412 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ActorRestInBlock`](../go/raw.md#Raw.ActorRestInBlock)

## `PierActorNumProp` {#PierActorNumProp}

`actor_get_num` / `actor_set_num` 的键。(S) 表示可以用 `actor_set_num` 写入。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_APROP_POS_X"></span>`PIER_APROP_POS_X` | `0` | (G) `Actor::getPosition().x`（玩家的脚下位置要用 `getFeetPos`；`POS_*` 用的是 `getPosition`） |
| <span id="PIER_APROP_POS_Y"></span>`PIER_APROP_POS_Y` | `1` | (G) |
| <span id="PIER_APROP_POS_Z"></span>`PIER_APROP_POS_Z` | `2` | (G) |
| <span id="PIER_APROP_ROT_PITCH"></span>`PIER_APROP_ROT_PITCH` | `3` | (G) `Actor::getRotation().x` |
| <span id="PIER_APROP_ROT_YAW"></span>`PIER_APROP_ROT_YAW` | `4` | (G) `Actor::getRotation().y` |
| <span id="PIER_APROP_DIMENSION"></span>`PIER_APROP_DIMENSION` | `5` | (G) `Actor::getDimensionId` |
| <span id="PIER_APROP_HEALTH"></span>`PIER_APROP_HEALTH` | `6` | (G) `Actor::getHealth`；治疗和伤害用动作完成 |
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
| <span id="PIER_APROP_VIEW_X"></span>`PIER_APROP_VIEW_X` | `19` | (G) `Actor::getViewVector().x` |
| <span id="PIER_APROP_VIEW_Y"></span>`PIER_APROP_VIEW_Y` | `20` | (G) `Actor::getViewVector().y` |
| <span id="PIER_APROP_VIEW_Z"></span>`PIER_APROP_VIEW_Z` | `21` | (G) `Actor::getViewVector().z` |
| <span id="PIER_APROP_VEL_X"></span>`PIER_APROP_VEL_X` | `22` | (G) `Actor::getVelocity().x` |
| <span id="PIER_APROP_VEL_Y"></span>`PIER_APROP_VEL_Y` | `23` | (G) `Actor::getVelocity().y` |
| <span id="PIER_APROP_VEL_Z"></span>`PIER_APROP_VEL_Z` | `24` | (G) `Actor::getVelocity().z` |
| <span id="PIER_APROP_HEAD_X"></span>`PIER_APROP_HEAD_X` | `25` | (G) `Actor::getHeadPos().x` |
| <span id="PIER_APROP_HEAD_Y"></span>`PIER_APROP_HEAD_Y` | `26` | (G) `Actor::getHeadPos().y` |
| <span id="PIER_APROP_HEAD_Z"></span>`PIER_APROP_HEAD_Z` | `27` | (G) `Actor::getHeadPos().z` |
| <span id="PIER_APROP_FEET_X"></span>`PIER_APROP_FEET_X` | `28` | (G) `Actor::getFeetPos().x` |
| <span id="PIER_APROP_FEET_Y"></span>`PIER_APROP_FEET_Y` | `29` | (G) `Actor::getFeetPos().y` |
| <span id="PIER_APROP_FEET_Z"></span>`PIER_APROP_FEET_Z` | `30` | (G) `Actor::getFeetPos().z` |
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
| <span id="PIER_APROP_IS_IN_LOVE"></span>`PIER_APROP_IS_IN_LOVE` | `45` | (G) `Actor::isInLove`，返回实体是否处于繁殖状态。 |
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
| <span id="PIER_APROP_ENTITY_TYPE"></span>`PIER_APROP_ENTITY_TYPE` | `56` | `Actor::getEntityTypeId`，含义与 registry_list 实体条目中的类型位相同 |
| <span id="PIER_APROP_CAN_FLY"></span>`PIER_APROP_CAN_FLY` | `57` | `Actor::canFly` |
| <span id="PIER_APROP_IS_SURFACE_MOB"></span>`PIER_APROP_IS_SURFACE_MOB` | `58` | 刷怪器记录的地表分类。 |

## `PierActorStrProp` {#PierActorStrProp}

`actor_get_str` 的键。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_ASTR_TYPE_NAME"></span>`PIER_ASTR_TYPE_NAME` | `0` | 取自 `Actor::getTypeName` |
| <span id="PIER_ASTR_NAME_TAG"></span>`PIER_ASTR_NAME_TAG` | `1` | 取自 `Actor::getNameTag` |
| <span id="PIER_ASTR_SCORE_TAG"></span>`PIER_ASTR_SCORE_TAG` | `2` | 适用于具有同步 `Score` 字段的实体。 |
| <span id="PIER_ASTR_FILTERED_NAME"></span>`PIER_ASTR_FILTERED_NAME` | `3` | 取自 `Actor::getFilteredNameTag` |
| <span id="PIER_ASTR_TAGS"></span>`PIER_ASTR_TAGS` | `4` | `Actor::getTags`，字符串组成的 JSON 数组 |
| <span id="PIER_ASTR_OWNER_ID"></span>`PIER_ASTR_OWNER_ID` | `5` | `Actor::getOwnerId`，十进制的实体 id，没有主人时为 -1 |
