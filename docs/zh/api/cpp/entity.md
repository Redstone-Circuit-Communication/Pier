# 实体

??? note "abi.h 里的分节说明"

    **§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）**

    **实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）**

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    在服务器线程读取世界快照。成功时回调一次，返回一个 UTF-8 JSON 值；世界或区块不可用、参数无效或回调为空时返回假。区块查询不会触发加载，快照独立于后续世界变化。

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
- 表内序号：第 32 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::list`](../rust/entity.md#Entity.list)、[`Entity::list`](../rust/entity.md#Entity.list)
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
- 表内序号：第 33 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::snapshot`](../rust/entity.md#Entity.snapshot)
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
- 表内序号：第 34 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::num`](../rust/entity.md#Entity.num)、[`Entity::pos`](../rust/entity.md#Entity.pos)、[`Entity::feet_pos`](../rust/entity.md#Entity.feet_pos)、[`Entity::head_pos`](../rust/entity.md#Entity.head_pos)、[`Entity::velocity`](../rust/entity.md#Entity.velocity)、[`Entity::view_vector`](../rust/entity.md#Entity.view_vector) 等，共 48 个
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
- 表内序号：第 35 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::exists`](../rust/entity.md#Entity.exists)、[`Entity::text`](../rust/entity.md#Entity.text)、[`Entity::tags`](../rust/entity.md#Entity.tags)、[`Entity::owner_id`](../rust/entity.md#Entity.owner_id)、[`Entity::type_name`](../rust/entity.md#Entity.type_name)、[`Entity::name_tag`](../rust/entity.md#Entity.name_tag) 等，共 10 个
    - Go：[`Entity.TypeName`](../go/entity.md#Entity.TypeName)、[`Entity.NameTag`](../go/entity.md#Entity.NameTag)、[`Entity.ScoreTag`](../go/entity.md#Entity.ScoreTag)、[`Entity.FilteredName`](../go/entity.md#Entity.FilteredName)、[`Entity.Tags`](../go/entity.md#Entity.Tags)、[`Entity.OwnerId`](../go/entity.md#Entity.OwnerId) 等，共 7 个
    - Zig：[`Entity.typeName`](../zig/entity.md#Entity.typeName)、[`Entity.nameTag`](../zig/entity.md#Entity.nameTag)、[`Entity.scoreTag`](../zig/entity.md#Entity.scoreTag)、[`Entity.filteredName`](../zig/entity.md#Entity.filteredName)、[`Entity.tags`](../zig/entity.md#Entity.tags)、[`Entity.ownerId`](../zig/entity.md#Entity.ownerId)

### `actor_action` {#actor_action}

```c
bool (*actor_action)(
    PierActorId id,
    int32_t action,
    PierStr sarg,
    double a,
    double b,
    double c,
    void* ctx,
    PierStrSink out
);
```

- 调用形式：`api->actor_action(id, action, sarg, a, b, c, ctx, out)`
- 参数：
    - id : `PierActorId`
    - action : `int32_t`
    - sarg : `PierStr`
    - a : `double`
    - b : `double`
    - c : `double`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 36 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::act`](../rust/entity.md#Entity.act)、[`Entity::kill`](../rust/entity.md#Entity.kill)、[`Entity::despawn`](../rust/entity.md#Entity.despawn)、[`Entity::clear_effects`](../rust/entity.md#Entity.clear_effects)、[`Entity::stop_fire`](../rust/entity.md#Entity.stop_fire)、[`Entity::remove_all_passengers`](../rust/entity.md#Entity.remove_all_passengers) 等，共 42 个
    - Go：[`Entity.Kill`](../go/entity.md#Entity.Kill)、[`Entity.Despawn`](../go/entity.md#Entity.Despawn)、[`Entity.Heal`](../go/entity.md#Entity.Heal)、[`Entity.SetOnFire`](../go/entity.md#Entity.SetOnFire)、[`Entity.Teleport`](../go/entity.md#Entity.Teleport)、[`Entity.SetNameTag`](../go/entity.md#Entity.SetNameTag) 等，共 41 个
    - Zig：[`Entity.kill`](../zig/entity.md#Entity.kill)、[`Entity.despawn`](../zig/entity.md#Entity.despawn)、[`Entity.heal`](../zig/entity.md#Entity.heal)、[`Entity.setOnFire`](../zig/entity.md#Entity.setOnFire)、[`Entity.teleport`](../zig/entity.md#Entity.teleport)、[`Entity.setNameTag`](../zig/entity.md#Entity.setNameTag) 等，共 40 个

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
- 表内序号：第 37 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::spawn_mob`](../rust/world.md#World.spawn_mob)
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
- 表内序号：第 109 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::vehicle`](../rust/entity.md#Entity.vehicle)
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
- 表内序号：第 110 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::first_passenger`](../rust/entity.md#Entity.first_passenger)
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
- 表内序号：第 111 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::owner`](../rust/entity.md#Entity.owner)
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
- 表内序号：第 112 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::target`](../rust/entity.md#Entity.target)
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
- 表内序号：第 113 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::equipped_item`](../rust/entity.md#Entity.equipped_item)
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
- 表内序号：第 114 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::set_equipped_item`](../rust/entity.md#Entity.set_equipped_item)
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
- 表内序号：第 115 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::effects`](../rust/entity.md#Entity.effects)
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
- 表内序号：第 116 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::status_flag`](../rust/entity.md#Entity.status_flag)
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
- 表内序号：第 117 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::set_status_flag`](../rust/entity.md#Entity.set_status_flag)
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
- 表内序号：第 118 个槽位（从 0 数起）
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
- 表内序号：第 119 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::distance_to`](../rust/entity.md#Entity.distance_to)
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
- 表内序号：第 120 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::aabb`](../rust/entity.md#Entity.aabb)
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
- 表内序号：第 121 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::clone_at`](../rust/entity.md#Entity.clone_at)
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
- 表内序号：第 259 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Entity::trace_ray_without_liquids`](../rust/entity.md#Entity.trace_ray_without_liquids)
    - Go：[`Raw.ActorTraceWithoutLiquids`](../go/raw.md#Raw.ActorTraceWithoutLiquids)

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

## `PierActorAction` {#PierActorAction}

`actor_action` 的动作。参数是 (sarg, a, b, c)；注明了有结果的动作，`out` 会收到结果。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_AACT_KILL"></span>`PIER_AACT_KILL` | `0` | 调用 `Actor::kill` |
| <span id="PIER_AACT_DESPAWN"></span>`PIER_AACT_DESPAWN` | `1` | 调用 `Actor::despawn` |
| <span id="PIER_AACT_HEAL"></span>`PIER_AACT_HEAL` | `2` | `a` 为治疗量，调用 `Actor::heal` |
| <span id="PIER_AACT_SET_ON_FIRE"></span>`PIER_AACT_SET_ON_FIRE` | `3` | `a` 为秒数，调用 `Actor::setOnFire` |
| <span id="PIER_AACT_TELEPORT"></span>`PIER_AACT_TELEPORT` | `4` | `a`、`b`、`c` 为坐标，`sarg` 为维度（`"0"` 到 `"2"`），调用 `Actor::teleport` |
| <span id="PIER_AACT_SET_NAME_TAG"></span>`PIER_AACT_SET_NAME_TAG` | `5` | `sarg` 为名字，调用 `Actor::setNameTag` |
| <span id="PIER_AACT_ADD_TAG"></span>`PIER_AACT_ADD_TAG` | `6` | `sarg` 为标签，输出 `"0"` 或 `"1"`，调用 `Actor::addTag` |
| <span id="PIER_AACT_REMOVE_TAG"></span>`PIER_AACT_REMOVE_TAG` | `7` | `sarg` 为标签，输出 `"0"` 或 `"1"`，调用 `Actor::removeTag` |
| <span id="PIER_AACT_HAS_TAG"></span>`PIER_AACT_HAS_TAG` | `8` | `sarg` 为标签，输出 `"0"` 或 `"1"`，调用 `Actor::hasTag` |
| <span id="PIER_AACT_ADD_EFFECT"></span>`PIER_AACT_ADD_EFFECT` | `9` | `sarg` 为效果名，`a` 为刻数，`b` 为效果等级，`c` 为是否显示粒子（0 或 1），经 `MobEffect::getByName` 和 `Actor::addEffect` 完成 |
| <span id="PIER_AACT_REMOVE_EFFECT"></span>`PIER_AACT_REMOVE_EFFECT` | `10` | `sarg` 为效果名，调用 `Actor::removeEffect(id)` |
| <span id="PIER_AACT_CLEAR_EFFECTS"></span>`PIER_AACT_CLEAR_EFFECTS` | `11` | 调用 `Actor::removeAllEffects` |
| <span id="PIER_AACT_HURT"></span>`PIER_AACT_HURT` | `12` | `a` 为伤害值（通用伤害来源），调用 `Actor::hurt` |
| <span id="PIER_AACT_ATTRIBUTE_GET"></span>`PIER_AACT_ATTRIBUTE_GET` | `13` | `sarg` 为属性名（`"minecraft:health"` 等），输出属性值 |
| <span id="PIER_AACT_SET_VARIANT"></span>`PIER_AACT_SET_VARIANT` | `14` | `a` 为变种值，调用 `Actor::setVariant` |
| <span id="PIER_AACT_SET_MARK_VARIANT"></span>`PIER_AACT_SET_MARK_VARIANT` | `15` | `a` 为变种值，调用 `Actor::setMarkVariant` |
| <span id="PIER_AACT_SET_PERSISTENT"></span>`PIER_AACT_SET_PERSISTENT` | `16` | 调用 `Actor::setPersistent` |
| <span id="PIER_AACT_SET_LEASH_HOLDER"></span>`PIER_AACT_SET_LEASH_HOLDER` | `17` | `a` 为牵引者的 `ActorUniqueID`，调用 `Actor::setLeashHolder` |
| <span id="PIER_AACT_SET_INVISIBLE"></span>`PIER_AACT_SET_INVISIBLE` | `18` | `a` 为 0 或 1，调用 `Actor::setInvisible` |
| <span id="PIER_AACT_SET_SNEAKING"></span>`PIER_AACT_SET_SNEAKING` | `19` | `a` 为 0 或 1，调用 `Actor::setSneaking` |
| <span id="PIER_AACT_SET_NAME_TAG_VISIBLE"></span>`PIER_AACT_SET_NAME_TAG_VISIBLE` | `20` | `a` 为 0 或 1，调用 `Actor::setNameTagVisible` |
| <span id="PIER_AACT_SET_TARGET"></span>`PIER_AACT_SET_TARGET` | `21` | `a` 为目标的 `ActorUniqueID`，调用 `Actor::setTarget` |
| <span id="PIER_AACT_SET_OWNER"></span>`PIER_AACT_SET_OWNER` | `22` | `a` 为主人的 `ActorUniqueID`，调用 `Actor::setOwner` |
| <span id="PIER_AACT_BURN"></span>`PIER_AACT_BURN` | `23` | `a` 为伤害值，调用 `Actor::burn` |
| <span id="PIER_AACT_STOP_FIRE"></span>`PIER_AACT_STOP_FIRE` | `24` | 调用 `Actor::extinguishFire` |
| <span id="PIER_AACT_SET_VELOCITY"></span>`PIER_AACT_SET_VELOCITY` | `25` | `a`、`b`、`c` 为速度，调用 `Actor::setVelocity` |
| <span id="PIER_AACT_APPLY_IMPULSE"></span>`PIER_AACT_APPLY_IMPULSE` | `26` | `a`、`b`、`c` 为冲量，调用 `Actor::applyImpulse` |
| <span id="PIER_AACT_SET_SCORE_TAG"></span>`PIER_AACT_SET_SCORE_TAG` | `27` | `sarg` 是计分文本。实体没有 `Score` 字段时返回失败。 |
| <span id="PIER_AACT_SET_SKIN_ID"></span>`PIER_AACT_SET_SKIN_ID` | `28` | `a` 为皮肤 id，调用 `Actor::setSkinID` |
| <span id="PIER_AACT_SET_STRENGTH"></span>`PIER_AACT_SET_STRENGTH` | `29` | `a` 为强度，调用 `Actor::setStrength` |
| <span id="PIER_AACT_REMOVE_ALL_PASSENGERS"></span>`PIER_AACT_REMOVE_ALL_PASSENGERS` | `30` | 调用 `Actor::removeAllPassengers` |
| <span id="PIER_AACT_EXECUTE_EVENT"></span>`PIER_AACT_EXECUTE_EVENT` | `31` | `sarg` 为事件名，调用 `Actor::executeEvent` |
| <span id="PIER_AACT_SET_ROTATION"></span>`PIER_AACT_SET_ROTATION` | `32` | `a` 为俯仰角，`b` 为偏航角，调用 `Actor::setRotationWrapped` |
| <span id="PIER_AACT_SET_SITTING"></span>`PIER_AACT_SET_SITTING` | `33` | a：非零时坐下。`Actor::setSitting` |
| <span id="PIER_AACT_START_RIDING"></span>`PIER_AACT_START_RIDING` | `34` | sarg：载具的十进制实体 id，a：非零时强制。`Actor::startRiding` |
| <span id="PIER_AACT_ATTRIBUTE_SET"></span>`PIER_AACT_ATTRIBUTE_SET` | `35` | sarg：属性名，a：值。`BaseAttributeMap::setCurrentValue` |
| <span id="PIER_AACT_ATTRIBUTE_SET_MAX"></span>`PIER_AACT_ATTRIBUTE_SET_MAX` | `36` | sarg：属性名，a：最大值。`BaseAttributeMap::setMaxValue` |
| <span id="PIER_AACT_ATTRIBUTE_SET_DEFAULT"></span>`PIER_AACT_ATTRIBUTE_SET_DEFAULT` | `37` | sarg：属性名，a：默认值。`BaseAttributeMap::setDefaultValue` |
| <span id="PIER_AACT_ATTRIBUTE_LIST"></span>`PIER_AACT_ATTRIBUTE_LIST` | `38` | out：这个实体拥有的属性名组成的 JSON 数组，限于属性动作认识的那些 |
| <span id="PIER_AACT_ATTRIBUTE_INFO"></span>`PIER_AACT_ATTRIBUTE_INFO` | `39` | sarg：属性名；out：JSON {current, min, max, default} |
