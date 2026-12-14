# Zig：实体

## `Entity` {#Entity}

```zig
pub const Entity = struct {
    actor_id: i64,
    // ...
};
```

一个实体，由它的唯一 id 指定，也就是事件载荷里的 uid。

### `Entity.of` {#Entity.of}

```zig
pub fn of(actor_id_value: i64) Entity
```

- 参数：
    - actor_id_value : `i64`
- 返回值类型：`Entity`

### `Entity.posX` {#Entity.posX}

```zig
pub fn posX(self: Entity) core.Error!f64
```

`PIER_APROP_POS_X`：(G) `Actor::getPosition().x`（玩家的脚下位置要用 `getFeetPos`；`POS_*` 用的是 `getPosition`）

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.posY` {#Entity.posY}

```zig
pub fn posY(self: Entity) core.Error!f64
```

`PIER_APROP_POS_Y`：(G)

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.posZ` {#Entity.posZ}

```zig
pub fn posZ(self: Entity) core.Error!f64
```

`PIER_APROP_POS_Z`：(G)

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.rotPitch` {#Entity.rotPitch}

```zig
pub fn rotPitch(self: Entity) core.Error!f64
```

`PIER_APROP_ROT_PITCH`：(G) `Actor::getRotation().x`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.rotYaw` {#Entity.rotYaw}

```zig
pub fn rotYaw(self: Entity) core.Error!f64
```

`PIER_APROP_ROT_YAW`：(G) `Actor::getRotation().y`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.dimension` {#Entity.dimension}

```zig
pub fn dimension(self: Entity) core.Error!f64
```

`PIER_APROP_DIMENSION`：(G) `Actor::getDimensionId`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.health` {#Entity.health}

```zig
pub fn health(self: Entity) core.Error!f64
```

`PIER_APROP_HEALTH`：(G) `Actor::getHealth`；治疗和伤害用动作完成

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.maxHealth` {#Entity.maxHealth}

```zig
pub fn maxHealth(self: Entity) core.Error!f64
```

`PIER_APROP_MAX_HEALTH`：(G) `Actor::getMaxHealth`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isAlive` {#Entity.isAlive}

```zig
pub fn isAlive(self: Entity) core.Error!bool
```

`PIER_APROP_IS_ALIVE`：(G) `Actor::isAlive`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isOnGround` {#Entity.isOnGround}

```zig
pub fn isOnGround(self: Entity) core.Error!bool
```

`PIER_APROP_IS_ON_GROUND`：(G) `Actor::isOnGround`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isInWater` {#Entity.isInWater}

```zig
pub fn isInWater(self: Entity) core.Error!bool
```

`PIER_APROP_IS_IN_WATER`：(G) `Actor::isInWater`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isInLava` {#Entity.isInLava}

```zig
pub fn isInLava(self: Entity) core.Error!bool
```

`PIER_APROP_IS_IN_LAVA`：(G) `Actor::isInLava`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isOnFire` {#Entity.isOnFire}

```zig
pub fn isOnFire(self: Entity) core.Error!bool
```

`PIER_APROP_IS_ON_FIRE`：(G) `Actor::isOnFire`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isInvisible` {#Entity.isInvisible}

```zig
pub fn isInvisible(self: Entity) core.Error!bool
```

`PIER_APROP_IS_INVISIBLE`：(G) `Actor::isInvisible`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isSneaking` {#Entity.isSneaking}

```zig
pub fn isSneaking(self: Entity) core.Error!bool
```

`PIER_APROP_IS_SNEAKING`：(G) `Actor::isSneaking`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isBaby` {#Entity.isBaby}

```zig
pub fn isBaby(self: Entity) core.Error!bool
```

`PIER_APROP_IS_BABY`：(G) `Actor::isBaby`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isRiding` {#Entity.isRiding}

```zig
pub fn isRiding(self: Entity) core.Error!bool
```

`PIER_APROP_IS_RIDING`：(G) `Actor::isRiding`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isTame` {#Entity.isTame}

```zig
pub fn isTame(self: Entity) core.Error!bool
```

`PIER_APROP_IS_TAME`：(G) `Actor::isTame`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.speed` {#Entity.speed}

```zig
pub fn speed(self: Entity) core.Error!f64
```

`PIER_APROP_SPEED`：(G) `Actor::getSpeedInMetersPerSecond`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.viewX` {#Entity.viewX}

```zig
pub fn viewX(self: Entity) core.Error!f64
```

`PIER_APROP_VIEW_X`：(G) `Actor::getViewVector().x`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.viewY` {#Entity.viewY}

```zig
pub fn viewY(self: Entity) core.Error!f64
```

`PIER_APROP_VIEW_Y`：(G) `Actor::getViewVector().y`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.viewZ` {#Entity.viewZ}

```zig
pub fn viewZ(self: Entity) core.Error!f64
```

`PIER_APROP_VIEW_Z`：(G) `Actor::getViewVector().z`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.velX` {#Entity.velX}

```zig
pub fn velX(self: Entity) core.Error!f64
```

`PIER_APROP_VEL_X`：(G) `Actor::getVelocity().x`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.velY` {#Entity.velY}

```zig
pub fn velY(self: Entity) core.Error!f64
```

`PIER_APROP_VEL_Y`：(G) `Actor::getVelocity().y`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.velZ` {#Entity.velZ}

```zig
pub fn velZ(self: Entity) core.Error!f64
```

`PIER_APROP_VEL_Z`：(G) `Actor::getVelocity().z`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.headX` {#Entity.headX}

```zig
pub fn headX(self: Entity) core.Error!f64
```

`PIER_APROP_HEAD_X`：(G) `Actor::getHeadPos().x`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.headY` {#Entity.headY}

```zig
pub fn headY(self: Entity) core.Error!f64
```

`PIER_APROP_HEAD_Y`：(G) `Actor::getHeadPos().y`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.headZ` {#Entity.headZ}

```zig
pub fn headZ(self: Entity) core.Error!f64
```

`PIER_APROP_HEAD_Z`：(G) `Actor::getHeadPos().z`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.feetX` {#Entity.feetX}

```zig
pub fn feetX(self: Entity) core.Error!f64
```

`PIER_APROP_FEET_X`：(G) `Actor::getFeetPos().x`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.feetY` {#Entity.feetY}

```zig
pub fn feetY(self: Entity) core.Error!f64
```

`PIER_APROP_FEET_Y`：(G) `Actor::getFeetPos().y`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.feetZ` {#Entity.feetZ}

```zig
pub fn feetZ(self: Entity) core.Error!f64
```

`PIER_APROP_FEET_Z`：(G) `Actor::getFeetPos().z`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.fallDistance` {#Entity.fallDistance}

```zig
pub fn fallDistance(self: Entity) core.Error!f64
```

`PIER_APROP_FALL_DISTANCE`：(G) `Actor::getFallDistance`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isPersistent` {#Entity.isPersistent}

```zig
pub fn isPersistent(self: Entity) core.Error!bool
```

`PIER_APROP_IS_PERSISTENT`：(G) `Actor::isPersistent`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isLeashed` {#Entity.isLeashed}

```zig
pub fn isLeashed(self: Entity) core.Error!bool
```

`PIER_APROP_IS_LEASHED`：(G) `Actor::isLeashed`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isInvulnerable` {#Entity.isInvulnerable}

```zig
pub fn isInvulnerable(self: Entity) core.Error!bool
```

`PIER_APROP_IS_INVULNERABLE`：(G) `Actor::isInvulnerable`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.variant` {#Entity.variant}

```zig
pub fn variant(self: Entity) core.Error!f64
```

`PIER_APROP_VARIANT`：(G) `Actor::getVariant`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.markVariant` {#Entity.markVariant}

```zig
pub fn markVariant(self: Entity) core.Error!f64
```

`PIER_APROP_MARK_VARIANT`：(G) `Actor::getMarkVariant`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.scale` {#Entity.scale}

```zig
pub fn scale(self: Entity) core.Error!f64
```

`PIER_APROP_SCALE`：(G) `Actor::getScaleFactor`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.brightness` {#Entity.brightness}

```zig
pub fn brightness(self: Entity) core.Error!f64
```

`PIER_APROP_BRIGHTNESS`：(G) `Actor::getBrightness`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.radius` {#Entity.radius}

```zig
pub fn radius(self: Entity) core.Error!f64
```

`PIER_APROP_RADIUS`：(G) `Actor::getRadius`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.hasTotem` {#Entity.hasTotem}

```zig
pub fn hasTotem(self: Entity) core.Error!bool
```

`PIER_APROP_HAS_TOTEM`：(G) `Actor::hasTotemEquipped`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isInRain` {#Entity.isInRain}

```zig
pub fn isInRain(self: Entity) core.Error!bool
```

`PIER_APROP_IS_IN_RAIN`：(G) `Actor::isInRain`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isInSnow` {#Entity.isInSnow}

```zig
pub fn isInSnow(self: Entity) core.Error!bool
```

`PIER_APROP_IS_IN_SNOW`：(G) `Actor::isInSnow`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isInThunderstorm` {#Entity.isInThunderstorm}

```zig
pub fn isInThunderstorm(self: Entity) core.Error!bool
```

`PIER_APROP_IS_IN_THUNDERSTORM`：(G) `Actor::isInThunderstorm`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isFrozen` {#Entity.isFrozen}

```zig
pub fn isFrozen(self: Entity) core.Error!bool
```

`PIER_APROP_IS_FROZEN`：(G) `Actor::isFrozen`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isInLove` {#Entity.isInLove}

```zig
pub fn isInLove(self: Entity) core.Error!bool
```

`PIER_APROP_IS_IN_LOVE`：(G) `Actor::isInLove`，返回实体是否处于繁殖状态。

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.deathTime` {#Entity.deathTime}

```zig
pub fn deathTime(self: Entity) core.Error!f64
```

`PIER_APROP_DEATH_TIME`：(G) `Actor::getDeathTime`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.hasPassenger` {#Entity.hasPassenger}

```zig
pub fn hasPassenger(self: Entity) core.Error!bool
```

`PIER_APROP_HAS_PASSENGER`：(G) `Actor::hasPassenger`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isSprinting` {#Entity.isSprinting}

```zig
pub fn isSprinting(self: Entity) core.Error!bool
```

`PIER_APROP_IS_SPRINTING`：`Actor::isSprinting`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isSwimming` {#Entity.isSwimming}

```zig
pub fn isSwimming(self: Entity) core.Error!bool
```

`PIER_APROP_IS_SWIMMING`：`Actor::isSwimming`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isSleeping` {#Entity.isSleeping}

```zig
pub fn isSleeping(self: Entity) core.Error!bool
```

`PIER_APROP_IS_SLEEPING`：`Actor::isSleeping`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isSitting` {#Entity.isSitting}

```zig
pub fn isSitting(self: Entity) core.Error!bool
```

`PIER_APROP_IS_SITTING`：`Actor::isSitting`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isAngry` {#Entity.isAngry}

```zig
pub fn isAngry(self: Entity) core.Error!bool
```

`PIER_APROP_IS_ANGRY`：`Actor::isAngry`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.strength` {#Entity.strength}

```zig
pub fn strength(self: Entity) core.Error!f64
```

`PIER_APROP_STRENGTH`：`Actor::getStrength`

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isPlayer` {#Entity.isPlayer}

```zig
pub fn isPlayer(self: Entity) core.Error!bool
```

`PIER_APROP_IS_PLAYER`：`Actor::isPlayer`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isSimulatedPlayer` {#Entity.isSimulatedPlayer}

```zig
pub fn isSimulatedPlayer(self: Entity) core.Error!bool
```

`PIER_APROP_IS_SIMULATED_PLAYER`：`Actor::isSimulatedPlayer`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.entityType` {#Entity.entityType}

```zig
pub fn entityType(self: Entity) core.Error!f64
```

`PIER_APROP_ENTITY_TYPE`：`Actor::getEntityTypeId`，含义与 registry_list 实体条目中的类型位相同

- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.canFly` {#Entity.canFly}

```zig
pub fn canFly(self: Entity) core.Error!bool
```

`PIER_APROP_CAN_FLY`：`Actor::canFly`

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.isSurfaceMob` {#Entity.isSurfaceMob}

```zig
pub fn isSurfaceMob(self: Entity) core.Error!bool
```

`PIER_APROP_IS_SURFACE_MOB`：刷怪器记录的地表分类。

- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.typeName` {#Entity.typeName}

```zig
pub fn typeName(self: Entity, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_ASTR_TYPE_NAME`：取自 `Actor::getTypeName`

- 参数：
    - allocator : `std.mem.Allocator`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.nameTag` {#Entity.nameTag}

```zig
pub fn nameTag(self: Entity, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_ASTR_NAME_TAG`：取自 `Actor::getNameTag`

- 参数：
    - allocator : `std.mem.Allocator`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.scoreTag` {#Entity.scoreTag}

```zig
pub fn scoreTag(self: Entity, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_ASTR_SCORE_TAG`：适用于具有同步 `Score` 字段的实体。

- 参数：
    - allocator : `std.mem.Allocator`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.filteredName` {#Entity.filteredName}

```zig
pub fn filteredName(self: Entity, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_ASTR_FILTERED_NAME`：取自 `Actor::getFilteredNameTag`

- 参数：
    - allocator : `std.mem.Allocator`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.tags` {#Entity.tags}

```zig
pub fn tags(self: Entity, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_ASTR_TAGS`：`Actor::getTags`，字符串组成的 JSON 数组

- 参数：
    - allocator : `std.mem.Allocator`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.ownerId` {#Entity.ownerId}

```zig
pub fn ownerId(self: Entity, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_ASTR_OWNER_ID`：`Actor::getOwnerId`，十进制的实体 id，没有主人时为 -1

- 参数：
    - allocator : `std.mem.Allocator`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.kill` {#Entity.kill}

```zig
pub fn kill(self: Entity) core.Error!void
```

调用 `actor_kill` 槽位。

- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_kill`](../cpp/entity.md#actor_kill)

### `Entity.despawn` {#Entity.despawn}

```zig
pub fn despawn(self: Entity) core.Error!void
```

调用 `actor_despawn` 槽位。

- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_despawn`](../cpp/entity.md#actor_despawn)

### `Entity.heal` {#Entity.heal}

```zig
pub fn heal(self: Entity, arg_amount: i32) core.Error!void
```

调用 `actor_heal` 槽位。

- 参数：
    - arg_amount : `i32`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_heal`](../cpp/entity.md#actor_heal)

### `Entity.setOnFire` {#Entity.setOnFire}

```zig
pub fn setOnFire(self: Entity, arg_seconds: i32) core.Error!void
```

调用 `actor_set_on_fire` 槽位。

- 参数：
    - arg_seconds : `i32`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_on_fire`](../cpp/entity.md#actor_set_on_fire)

### `Entity.teleport` {#Entity.teleport}

```zig
pub fn teleport(self: Entity, arg_dim: i32, arg_x: f64, arg_y: f64, arg_z: f64) core.Error!void
```

调用 `actor_teleport` 槽位。

- 参数：
    - arg_dim : `i32`
    - arg_x : `f64`
    - arg_y : `f64`
    - arg_z : `f64`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_teleport`](../cpp/entity.md#actor_teleport)

### `Entity.setNameTag` {#Entity.setNameTag}

```zig
pub fn setNameTag(self: Entity, arg_name: []const u8) core.Error!void
```

调用 `actor_set_name_tag` 槽位。

- 参数：
    - arg_name : `[]const u8`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_name_tag`](../cpp/entity.md#actor_set_name_tag)

### `Entity.addTag` {#Entity.addTag}

```zig
pub fn addTag(self: Entity, allocator: std.mem.Allocator, arg_tag: []const u8) core.Error![]u8
```

调用 `actor_add_tag` 槽位。

- 参数：
    - allocator : `std.mem.Allocator`
    - arg_tag : `[]const u8`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_add_tag`](../cpp/entity.md#actor_add_tag)

### `Entity.removeTag` {#Entity.removeTag}

```zig
pub fn removeTag(self: Entity, allocator: std.mem.Allocator, arg_tag: []const u8) core.Error![]u8
```

调用 `actor_remove_tag` 槽位。

- 参数：
    - allocator : `std.mem.Allocator`
    - arg_tag : `[]const u8`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_remove_tag`](../cpp/entity.md#actor_remove_tag)

### `Entity.hasTag` {#Entity.hasTag}

```zig
pub fn hasTag(self: Entity, allocator: std.mem.Allocator, arg_tag: []const u8) core.Error![]u8
```

调用 `actor_has_tag` 槽位。

- 参数：
    - allocator : `std.mem.Allocator`
    - arg_tag : `[]const u8`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_has_tag`](../cpp/entity.md#actor_has_tag)

### `Entity.addEffect` {#Entity.addEffect}

```zig
pub fn addEffect(self: Entity, arg_effect: []const u8, arg_ticks: i32, arg_amplifier: i32, arg_visible: bool) core.Error!void
```

调用 `actor_add_effect` 槽位。

- 参数：
    - arg_effect : `[]const u8`
    - arg_ticks : `i32`
    - arg_amplifier : `i32`
    - arg_visible : `bool`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_add_effect`](../cpp/entity.md#actor_add_effect)

### `Entity.removeEffect` {#Entity.removeEffect}

```zig
pub fn removeEffect(self: Entity, arg_effect: []const u8) core.Error!void
```

调用 `actor_remove_effect` 槽位。

- 参数：
    - arg_effect : `[]const u8`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_remove_effect`](../cpp/entity.md#actor_remove_effect)

### `Entity.clearEffects` {#Entity.clearEffects}

```zig
pub fn clearEffects(self: Entity) core.Error!void
```

调用 `actor_clear_effects` 槽位。

- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_clear_effects`](../cpp/entity.md#actor_clear_effects)

### `Entity.hurt` {#Entity.hurt}

```zig
pub fn hurt(self: Entity, arg_damage: f32) core.Error!void
```

调用 `actor_hurt` 槽位。

- 参数：
    - arg_damage : `f32`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_hurt`](../cpp/entity.md#actor_hurt)

### `Entity.attributeGet` {#Entity.attributeGet}

```zig
pub fn attributeGet(self: Entity, allocator: std.mem.Allocator, arg_name: []const u8) core.Error![]u8
```

调用 `actor_attribute_get` 槽位。

- 参数：
    - allocator : `std.mem.Allocator`
    - arg_name : `[]const u8`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_attribute_get`](../cpp/entity.md#actor_attribute_get)

### `Entity.attributeInfo` {#Entity.attributeInfo}

```zig
pub fn attributeInfo(self: Entity, allocator: std.mem.Allocator, arg_name: []const u8) core.Error![]u8
```

调用 `actor_attribute_info` 槽位。

- 参数：
    - allocator : `std.mem.Allocator`
    - arg_name : `[]const u8`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_attribute_info`](../cpp/entity.md#actor_attribute_info)

### `Entity.setVariant` {#Entity.setVariant}

```zig
pub fn setVariant(self: Entity, arg_variant: f64) core.Error!void
```

调用 `actor_set_variant` 槽位。

- 参数：
    - arg_variant : `f64`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_variant`](../cpp/entity.md#actor_set_variant)

### `Entity.setMarkVariant` {#Entity.setMarkVariant}

```zig
pub fn setMarkVariant(self: Entity, arg_variant: f64) core.Error!void
```

调用 `actor_set_mark_variant` 槽位。

- 参数：
    - arg_variant : `f64`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_mark_variant`](../cpp/entity.md#actor_set_mark_variant)

### `Entity.setPersistent` {#Entity.setPersistent}

```zig
pub fn setPersistent(self: Entity) core.Error!void
```

调用 `actor_set_persistent` 槽位。

- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_persistent`](../cpp/entity.md#actor_set_persistent)

### `Entity.setLeashHolder` {#Entity.setLeashHolder}

```zig
pub fn setLeashHolder(self: Entity, arg_holder: i64) core.Error!void
```

调用 `actor_set_leash_holder` 槽位。

- 参数：
    - arg_holder : `i64`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_leash_holder`](../cpp/entity.md#actor_set_leash_holder)

### `Entity.setInvisible` {#Entity.setInvisible}

```zig
pub fn setInvisible(self: Entity, arg_value: bool) core.Error!void
```

调用 `actor_set_invisible` 槽位。

- 参数：
    - arg_value : `bool`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_invisible`](../cpp/entity.md#actor_set_invisible)

### `Entity.setSneaking` {#Entity.setSneaking}

```zig
pub fn setSneaking(self: Entity, arg_value: bool) core.Error!void
```

调用 `actor_set_sneaking` 槽位。

- 参数：
    - arg_value : `bool`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_sneaking`](../cpp/entity.md#actor_set_sneaking)

### `Entity.setNameTagVisible` {#Entity.setNameTagVisible}

```zig
pub fn setNameTagVisible(self: Entity, arg_value: bool) core.Error!void
```

调用 `actor_set_name_tag_visible` 槽位。

- 参数：
    - arg_value : `bool`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_name_tag_visible`](../cpp/entity.md#actor_set_name_tag_visible)

### `Entity.setTarget` {#Entity.setTarget}

```zig
pub fn setTarget(self: Entity, arg_target: i64) core.Error!void
```

调用 `actor_set_target` 槽位。

- 参数：
    - arg_target : `i64`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_target`](../cpp/entity.md#actor_set_target)

### `Entity.setOwner` {#Entity.setOwner}

```zig
pub fn setOwner(self: Entity, arg_owner: i64) core.Error!void
```

调用 `actor_set_owner` 槽位。

- 参数：
    - arg_owner : `i64`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_owner`](../cpp/entity.md#actor_set_owner)

### `Entity.burn` {#Entity.burn}

```zig
pub fn burn(self: Entity, arg_damage: i32) core.Error!void
```

调用 `actor_burn` 槽位。

- 参数：
    - arg_damage : `i32`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_burn`](../cpp/entity.md#actor_burn)

### `Entity.stopFire` {#Entity.stopFire}

```zig
pub fn stopFire(self: Entity) core.Error!void
```

调用 `actor_stop_fire` 槽位。

- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_stop_fire`](../cpp/entity.md#actor_stop_fire)

### `Entity.setVelocity` {#Entity.setVelocity}

```zig
pub fn setVelocity(self: Entity, arg_x: f32, arg_y: f32, arg_z: f32) core.Error!void
```

调用 `actor_set_velocity` 槽位。

- 参数：
    - arg_x : `f32`
    - arg_y : `f32`
    - arg_z : `f32`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_velocity`](../cpp/entity.md#actor_set_velocity)

### `Entity.applyImpulse` {#Entity.applyImpulse}

```zig
pub fn applyImpulse(self: Entity, arg_x: f32, arg_y: f32, arg_z: f32) core.Error!void
```

调用 `actor_apply_impulse` 槽位。

- 参数：
    - arg_x : `f32`
    - arg_y : `f32`
    - arg_z : `f32`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_apply_impulse`](../cpp/entity.md#actor_apply_impulse)

### `Entity.setScoreTag` {#Entity.setScoreTag}

```zig
pub fn setScoreTag(self: Entity, arg_text: []const u8) core.Error!void
```

调用 `actor_set_score_tag` 槽位。

- 参数：
    - arg_text : `[]const u8`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_score_tag`](../cpp/entity.md#actor_set_score_tag)

### `Entity.setSkinId` {#Entity.setSkinId}

```zig
pub fn setSkinId(self: Entity, arg_skin: i32) core.Error!void
```

调用 `actor_set_skin_id` 槽位。

- 参数：
    - arg_skin : `i32`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_skin_id`](../cpp/entity.md#actor_set_skin_id)

### `Entity.setStrength` {#Entity.setStrength}

```zig
pub fn setStrength(self: Entity, arg_strength: i32) core.Error!void
```

调用 `actor_set_strength` 槽位。

- 参数：
    - arg_strength : `i32`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_strength`](../cpp/entity.md#actor_set_strength)

### `Entity.removeAllPassengers` {#Entity.removeAllPassengers}

```zig
pub fn removeAllPassengers(self: Entity) core.Error!void
```

调用 `actor_remove_all_passengers` 槽位。

- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_remove_all_passengers`](../cpp/entity.md#actor_remove_all_passengers)

### `Entity.executeEvent` {#Entity.executeEvent}

```zig
pub fn executeEvent(self: Entity, arg_event: []const u8) core.Error!void
```

调用 `actor_execute_event` 槽位。

- 参数：
    - arg_event : `[]const u8`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_execute_event`](../cpp/entity.md#actor_execute_event)

### `Entity.setSitting` {#Entity.setSitting}

```zig
pub fn setSitting(self: Entity, arg_value: bool) core.Error!void
```

调用 `actor_set_sitting` 槽位。

- 参数：
    - arg_value : `bool`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_sitting`](../cpp/entity.md#actor_set_sitting)

### `Entity.startRiding` {#Entity.startRiding}

```zig
pub fn startRiding(self: Entity, arg_vehicle_id: i64, arg_force: bool) core.Error!void
```

调用 `actor_start_riding` 槽位。

- 参数：
    - arg_vehicle_id : `i64`
    - arg_force : `bool`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_start_riding`](../cpp/entity.md#actor_start_riding)

### `Entity.attributeSet` {#Entity.attributeSet}

```zig
pub fn attributeSet(self: Entity, arg_name: []const u8, arg_amount: f32) core.Error!void
```

调用 `actor_attribute_set` 槽位。

- 参数：
    - arg_name : `[]const u8`
    - arg_amount : `f32`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_attribute_set`](../cpp/entity.md#actor_attribute_set)

### `Entity.attributeSetMax` {#Entity.attributeSetMax}

```zig
pub fn attributeSetMax(self: Entity, arg_name: []const u8, arg_amount: f32) core.Error!void
```

调用 `actor_attribute_set_max` 槽位。

- 参数：
    - arg_name : `[]const u8`
    - arg_amount : `f32`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_attribute_set_max`](../cpp/entity.md#actor_attribute_set_max)

### `Entity.attributeSetDefault` {#Entity.attributeSetDefault}

```zig
pub fn attributeSetDefault(self: Entity, arg_name: []const u8, arg_amount: f32) core.Error!void
```

调用 `actor_attribute_set_default` 槽位。

- 参数：
    - arg_name : `[]const u8`
    - arg_amount : `f32`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_attribute_set_default`](../cpp/entity.md#actor_attribute_set_default)

### `Entity.attributeList` {#Entity.attributeList}

```zig
pub fn attributeList(self: Entity, allocator: std.mem.Allocator) core.Error![]u8
```

调用 `actor_attribute_list` 槽位。

- 参数：
    - allocator : `std.mem.Allocator`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_attribute_list`](../cpp/entity.md#actor_attribute_list)

### `Entity.setRotation` {#Entity.setRotation}

```zig
pub fn setRotation(self: Entity, arg_pitch: f64, arg_yaw: f64) core.Error!void
```

调用 `actor_set_rotation` 槽位。

- 参数：
    - arg_pitch : `f64`
    - arg_yaw : `f64`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_rotation`](../cpp/entity.md#actor_set_rotation)

### `Entity.snapshot` {#Entity.snapshot}

```zig
pub fn snapshot(self: Entity, allocator: std.mem.Allocator) core.Error![]u8
```

整个实体的 SNBT，由调用方持有。

- 参数：
    - allocator : `std.mem.Allocator`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_snapshot`](../cpp/entity.md#actor_snapshot)

### `Entity.cloneAt` {#Entity.cloneAt}

```zig
pub fn cloneAt(self: Entity, dim: i32, x: f64, y: f64, z: f64) core.Error!Entity
```

把这个实体克隆到一个给定的位置。

- 参数：
    - dim : `i32`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- 返回值类型：`core.Error!Entity`
- 对应槽位：[`actor_clone`](../cpp/entity.md#actor_clone)

### `Entity.distanceTo` {#Entity.distanceTo}

```zig
pub fn distanceTo(self: Entity, other: Entity) core.Error!f64
```

两个实体之间的距离。跨维度时宿主会拒绝。

- 参数：
    - other : `Entity`
- 返回值类型：`core.Error!f64`
- 对应槽位：[`actor_distance_to`](../cpp/entity.md#actor_distance_to)

### `Entity.aabb` {#Entity.aabb}

```zig
pub fn aabb(self: Entity, allocator: std.mem.Allocator) core.Error!types.Aabb
```

碰撞箱。

- 参数：
    - allocator : `std.mem.Allocator`
- 返回值类型：`core.Error!types.Aabb`
- 对应槽位：[`actor_get_aabb`](../cpp/entity.md#actor_get_aabb)

### `Entity.effects` {#Entity.effects}

```zig
pub fn effects(self: Entity, allocator: std.mem.Allocator) core.Error!types.Owned(types.Effect)
```

这个实体身上的每一个状态效果。

- 参数：
    - allocator : `std.mem.Allocator`
- 返回值类型：`core.Error!types.Owned(types.Effect)`
- 对应槽位：[`actor_get_effects`](../cpp/entity.md#actor_get_effects)

### `Entity.equippedItem` {#Entity.equippedItem}

```zig
pub fn equippedItem(self: Entity, allocator: std.mem.Allocator, slot: types.EquipSlot) core.Error![]u8
```

一个槽位里装备的东西，物品 SNBT 形式，由调用方持有。

- 参数：
    - allocator : `std.mem.Allocator`
    - slot : `types.EquipSlot`
- 返回值类型：`core.Error![]u8`
- 对应槽位：[`actor_get_equipped_item`](../cpp/entity.md#actor_get_equipped_item)

### `Entity.setEquippedItem` {#Entity.setEquippedItem}

```zig
pub fn setEquippedItem(self: Entity, slot: types.EquipSlot, item_snbt: []const u8) core.Error!void
```

- 参数：
    - slot : `types.EquipSlot`
    - item_snbt : `[]const u8`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_equipped_item`](../cpp/entity.md#actor_set_equipped_item)

### `Entity.vehicle` {#Entity.vehicle}

```zig
pub fn vehicle(self: Entity) core.Error!?Entity
```

正在骑乘的载具。没有骑乘任何东西时为 null，只有槽位缺失才是错误。

- 返回值类型：`core.Error!?Entity`

### `Entity.firstPassenger` {#Entity.firstPassenger}

```zig
pub fn firstPassenger(self: Entity) core.Error!?Entity
```

- 返回值类型：`core.Error!?Entity`

### `Entity.owner` {#Entity.owner}

```zig
pub fn owner(self: Entity) core.Error!?Entity
```

- 返回值类型：`core.Error!?Entity`

### `Entity.target` {#Entity.target}

```zig
pub fn target(self: Entity) core.Error!?Entity
```

- 返回值类型：`core.Error!?Entity`

### `Entity.statusFlag` {#Entity.statusFlag}

```zig
pub fn statusFlag(self: Entity, flag_index: i32) core.Error!bool
```

读取 `ActorFlags` 的一位。

- 参数：
    - flag_index : `i32`
- 返回值类型：`core.Error!bool`
- 对应槽位：[`actor_get_status_flag`](../cpp/entity.md#actor_get_status_flag)

### `Entity.setStatusFlag` {#Entity.setStatusFlag}

```zig
pub fn setStatusFlag(self: Entity, flag_index: i32, value: bool) core.Error!void
```

- 参数：
    - flag_index : `i32`
    - value : `bool`
- 返回值类型：`core.Error!void`
- 对应槽位：[`actor_set_status_flag`](../cpp/entity.md#actor_set_status_flag)

### `Entity.traceRay` {#Entity.traceRay}

```zig
pub fn traceRay(self: Entity, allocator: std.mem.Allocator, max_dist: f32, include_actors: bool, include_blocks: bool) core.Error!types.RayHit
```

沿着这个实体的视线射出一条射线，报告它撞到了什么。撞到方块时，名字由 `allocator` 持有，用 `RayHit.deinit` 释放。

- 参数：
    - allocator : `std.mem.Allocator`
    - max_dist : `f32`
    - include_actors : `bool`
    - include_blocks : `bool`
- 返回值类型：`core.Error!types.RayHit`
- 对应槽位：[`actor_trace_ray`](../cpp/entity.md#actor_trace_ray)

### `Entity.traceRayBlocks` {#Entity.traceRayBlocks}

```zig
pub fn traceRayBlocks(self: Entity, allocator: std.mem.Allocator, max_dist: f32, include_actors: bool, include_blocks: bool) core.Error!types.RayHit
```

同 `traceRay`，但把命中结果报告为一个方块格子，并带上被击中的那一面。

- 参数：
    - allocator : `std.mem.Allocator`
    - max_dist : `f32`
    - include_actors : `bool`
    - include_blocks : `bool`
- 返回值类型：`core.Error!types.RayHit`
- 对应槽位：[`edit_trace_ray`](../cpp/edit.md#edit_trace_ray)
