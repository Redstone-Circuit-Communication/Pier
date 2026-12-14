# Go：实体

## 函数 {#functions}

### `ListActors` {#ListActors}

```go
func ListActors(dim int32) ([]ActorInfo, error)
```

列出一个维度里的所有实体。只能在服务器线程调用。

- 参数：
    - dim : `int32`
- 返回值类型：`([]ActorInfo, error)`
- 对应槽位：[`list_actors`](../cpp/entity.md#list_actors)

### `EntityByID` {#EntityByID}

```go
func EntityByID(id ActorID) Entity
```

这个唯一 id 的实体，id 就是事件载荷里的 uid。

- 参数：
    - id : `ActorID`
- 返回值类型：`Entity`

### `SpawnMob` {#SpawnMob}

```go
func SpawnMob(dim int32, typeName string, x, y, z float64) (Entity, error)
```

生成一个生物，并返回它。

- 参数：
    - dim : `int32`
    - typeName : `string`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`(Entity, error)`
- 对应槽位：[`spawn_mob`](../cpp/entity.md#spawn_mob)

## `Entity` {#Entity}

```go
type Entity struct {
    ID ActorID
}
```

一个实体，由它的唯一 id 指定。

### `Entity.Snapshot` {#Entity.Snapshot}

```go
func (e Entity) Snapshot() (string, error)
```

这个实体完整的 NBT，以 SNBT 给出。

- 返回值类型：`(string, error)`
- 对应槽位：[`actor_snapshot`](../cpp/entity.md#actor_snapshot)

### `Entity.Vehicle` {#Entity.Vehicle}

```go
func (e Entity) Vehicle() (Entity, error)
```

这个实体骑着的东西。

- 返回值类型：`(Entity, error)`
- 对应槽位：[`actor_get_vehicle`](../cpp/entity.md#actor_get_vehicle)

### `Entity.Owner` {#Entity.Owner}

```go
func (e Entity) Owner() (Entity, error)
```

这个实体的主人，用于驯服的或召唤出来的实体。

- 返回值类型：`(Entity, error)`
- 对应槽位：[`actor_get_owner`](../cpp/entity.md#actor_get_owner)

### `Entity.Target` {#Entity.Target}

```go
func (e Entity) Target() (Entity, error)
```

这个实体当前的目标。

- 返回值类型：`(Entity, error)`
- 对应槽位：[`actor_get_target`](../cpp/entity.md#actor_get_target)

### `Entity.DistanceTo` {#Entity.DistanceTo}

```go
func (e Entity) DistanceTo(other Entity) (float64, error)
```

到另一个实体的距离。

- 参数：
    - other : `Entity`
- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_distance_to`](../cpp/entity.md#actor_distance_to)

### `Entity.Clone` {#Entity.Clone}

```go
func (e Entity) Clone(dim int32, x, y, z float64) (Entity, error)
```

把这个实体复制到一个位置，返回复制出来的实体。

- 参数：
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`(Entity, error)`
- 对应槽位：[`actor_clone`](../cpp/entity.md#actor_clone)

### `Entity.AABB` {#Entity.AABB}

```go
func (e Entity) AABB() (AABB, error)
```

AABB 读取这个实体的包围盒。

- 返回值类型：`(AABB, error)`
- 对应槽位：[`actor_get_aabb`](../cpp/entity.md#actor_get_aabb)

### `Entity.Effects` {#Entity.Effects}

```go
func (e Entity) Effects() ([]Effect, error)
```

Effects 列出这个实体身上的每一个状态效果。

- 返回值类型：`([]Effect, error)`
- 对应槽位：[`actor_get_effects`](../cpp/entity.md#actor_get_effects)

### `Entity.EquippedItem` {#Entity.EquippedItem}

```go
func (e Entity) EquippedItem(slot int32) (Item, error)
```

EquippedItem 是这个实体在某个装备槽里穿戴或手持的东西。

- 参数：
    - slot : `int32`
- 返回值类型：`(Item, error)`
- 对应槽位：[`actor_get_equipped_item`](../cpp/entity.md#actor_get_equipped_item)

### `Entity.SetEquippedItem` {#Entity.SetEquippedItem}

```go
func (e Entity) SetEquippedItem(slot int32, item Item) error
```

SetEquippedItem 把一个物品放进一个装备槽。

- 参数：
    - slot : `int32`
    - item : `Item`
- 返回值类型：`error`
- 对应槽位：[`actor_set_equipped_item`](../cpp/entity.md#actor_set_equipped_item)

### `Entity.FirstPassenger` {#Entity.FirstPassenger}

```go
func (e Entity) FirstPassenger() (Entity, error)
```

FirstPassenger 是骑在这个实体上的第一个实体。

- 返回值类型：`(Entity, error)`
- 对应槽位：[`actor_get_first_passenger`](../cpp/entity.md#actor_get_first_passenger)

### `Entity.StatusFlag` {#Entity.StatusFlag}

```go
func (e Entity) StatusFlag(flagIndex int32) (bool, error)
```

StatusFlag 读取引擎 ActorFlags 的一位。

- 参数：
    - flagIndex : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_status_flag`](../cpp/entity.md#actor_get_status_flag)

### `Entity.SetStatusFlag` {#Entity.SetStatusFlag}

```go
func (e Entity) SetStatusFlag(flagIndex int32, value bool) error
```

SetStatusFlag 写入引擎 ActorFlags 的一位。

- 参数：
    - flagIndex : `int32`
    - value : `bool`
- 返回值类型：`error`
- 对应槽位：[`actor_set_status_flag`](../cpp/entity.md#actor_set_status_flag)

### `Entity.TraceRay` {#Entity.TraceRay}

```go
func (e Entity) TraceRay(maxDist float32, includeActors, includeBlocks bool) (RayHit, error)
```

TraceRay 沿着这个实体的视线射出一条射线，报告它撞到了什么。

- 参数：
    - maxDist : `float32`
    - includeActors : `bool`
    - includeBlocks : `bool`
- 返回值类型：`(RayHit, error)`
- 对应槽位：[`actor_trace_ray`](../cpp/entity.md#actor_trace_ray)

### `Entity.TraceRayBlocks` {#Entity.TraceRayBlocks}

```go
func (e Entity) TraceRayBlocks(maxDist float32, includeActors, includeBlocks bool) (RayHit, error)
```

TraceRayBlocks 同 TraceRay，但把命中结果报告为一个方块格子，并带上被击中的那一面。

- 参数：
    - maxDist : `float32`
    - includeActors : `bool`
    - includeBlocks : `bool`
- 返回值类型：`(RayHit, error)`
- 对应槽位：[`edit_trace_ray`](../cpp/edit.md#edit_trace_ray)

### `Entity.PosX` {#Entity.PosX}

```go
func (e Entity) PosX() (float64, error)
```

读取 `PIER_APROP_POS_X`：(G) `Actor::getPosition().x`（玩家的脚下位置要用 `getFeetPos`；`POS_*` 用的是 `getPosition`）

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.PosY` {#Entity.PosY}

```go
func (e Entity) PosY() (float64, error)
```

读取 `PIER_APROP_POS_Y`：(G)

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.PosZ` {#Entity.PosZ}

```go
func (e Entity) PosZ() (float64, error)
```

读取 `PIER_APROP_POS_Z`：(G)

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.RotPitch` {#Entity.RotPitch}

```go
func (e Entity) RotPitch() (float64, error)
```

读取 `PIER_APROP_ROT_PITCH`：(G) `Actor::getRotation().x`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.RotYaw` {#Entity.RotYaw}

```go
func (e Entity) RotYaw() (float64, error)
```

读取 `PIER_APROP_ROT_YAW`：(G) `Actor::getRotation().y`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Dimension` {#Entity.Dimension}

```go
func (e Entity) Dimension() (float64, error)
```

读取 `PIER_APROP_DIMENSION`：(G) `Actor::getDimensionId`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Health` {#Entity.Health}

```go
func (e Entity) Health() (float64, error)
```

读取 `PIER_APROP_HEALTH`：(G) `Actor::getHealth`；治疗和伤害用动作完成

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.MaxHealth` {#Entity.MaxHealth}

```go
func (e Entity) MaxHealth() (float64, error)
```

读取 `PIER_APROP_MAX_HEALTH`：(G) `Actor::getMaxHealth`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsAlive` {#Entity.IsAlive}

```go
func (e Entity) IsAlive() (bool, error)
```

读取 `PIER_APROP_IS_ALIVE`：(G) `Actor::isAlive`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsOnGround` {#Entity.IsOnGround}

```go
func (e Entity) IsOnGround() (bool, error)
```

读取 `PIER_APROP_IS_ON_GROUND`：(G) `Actor::isOnGround`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInWater` {#Entity.IsInWater}

```go
func (e Entity) IsInWater() (bool, error)
```

读取 `PIER_APROP_IS_IN_WATER`：(G) `Actor::isInWater`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInLava` {#Entity.IsInLava}

```go
func (e Entity) IsInLava() (bool, error)
```

读取 `PIER_APROP_IS_IN_LAVA`：(G) `Actor::isInLava`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsOnFire` {#Entity.IsOnFire}

```go
func (e Entity) IsOnFire() (bool, error)
```

读取 `PIER_APROP_IS_ON_FIRE`：(G) `Actor::isOnFire`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInvisible` {#Entity.IsInvisible}

```go
func (e Entity) IsInvisible() (bool, error)
```

读取 `PIER_APROP_IS_INVISIBLE`：(G) `Actor::isInvisible`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSneaking` {#Entity.IsSneaking}

```go
func (e Entity) IsSneaking() (bool, error)
```

读取 `PIER_APROP_IS_SNEAKING`：(G) `Actor::isSneaking`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsBaby` {#Entity.IsBaby}

```go
func (e Entity) IsBaby() (bool, error)
```

读取 `PIER_APROP_IS_BABY`：(G) `Actor::isBaby`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsRiding` {#Entity.IsRiding}

```go
func (e Entity) IsRiding() (bool, error)
```

读取 `PIER_APROP_IS_RIDING`：(G) `Actor::isRiding`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsTame` {#Entity.IsTame}

```go
func (e Entity) IsTame() (bool, error)
```

读取 `PIER_APROP_IS_TAME`：(G) `Actor::isTame`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Speed` {#Entity.Speed}

```go
func (e Entity) Speed() (float64, error)
```

读取 `PIER_APROP_SPEED`：(G) `Actor::getSpeedInMetersPerSecond`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.ViewX` {#Entity.ViewX}

```go
func (e Entity) ViewX() (float64, error)
```

读取 `PIER_APROP_VIEW_X`：(G) `Actor::getViewVector().x`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.ViewY` {#Entity.ViewY}

```go
func (e Entity) ViewY() (float64, error)
```

读取 `PIER_APROP_VIEW_Y`：(G) `Actor::getViewVector().y`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.ViewZ` {#Entity.ViewZ}

```go
func (e Entity) ViewZ() (float64, error)
```

读取 `PIER_APROP_VIEW_Z`：(G) `Actor::getViewVector().z`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.VelX` {#Entity.VelX}

```go
func (e Entity) VelX() (float64, error)
```

读取 `PIER_APROP_VEL_X`：(G) `Actor::getVelocity().x`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.VelY` {#Entity.VelY}

```go
func (e Entity) VelY() (float64, error)
```

读取 `PIER_APROP_VEL_Y`：(G) `Actor::getVelocity().y`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.VelZ` {#Entity.VelZ}

```go
func (e Entity) VelZ() (float64, error)
```

读取 `PIER_APROP_VEL_Z`：(G) `Actor::getVelocity().z`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.HeadX` {#Entity.HeadX}

```go
func (e Entity) HeadX() (float64, error)
```

读取 `PIER_APROP_HEAD_X`：(G) `Actor::getHeadPos().x`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.HeadY` {#Entity.HeadY}

```go
func (e Entity) HeadY() (float64, error)
```

读取 `PIER_APROP_HEAD_Y`：(G) `Actor::getHeadPos().y`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.HeadZ` {#Entity.HeadZ}

```go
func (e Entity) HeadZ() (float64, error)
```

读取 `PIER_APROP_HEAD_Z`：(G) `Actor::getHeadPos().z`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.FeetX` {#Entity.FeetX}

```go
func (e Entity) FeetX() (float64, error)
```

读取 `PIER_APROP_FEET_X`：(G) `Actor::getFeetPos().x`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.FeetY` {#Entity.FeetY}

```go
func (e Entity) FeetY() (float64, error)
```

读取 `PIER_APROP_FEET_Y`：(G) `Actor::getFeetPos().y`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.FeetZ` {#Entity.FeetZ}

```go
func (e Entity) FeetZ() (float64, error)
```

读取 `PIER_APROP_FEET_Z`：(G) `Actor::getFeetPos().z`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.FallDistance` {#Entity.FallDistance}

```go
func (e Entity) FallDistance() (float64, error)
```

读取 `PIER_APROP_FALL_DISTANCE`：(G) `Actor::getFallDistance`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsPersistent` {#Entity.IsPersistent}

```go
func (e Entity) IsPersistent() (bool, error)
```

读取 `PIER_APROP_IS_PERSISTENT`：(G) `Actor::isPersistent`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsLeashed` {#Entity.IsLeashed}

```go
func (e Entity) IsLeashed() (bool, error)
```

读取 `PIER_APROP_IS_LEASHED`：(G) `Actor::isLeashed`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInvulnerable` {#Entity.IsInvulnerable}

```go
func (e Entity) IsInvulnerable() (bool, error)
```

读取 `PIER_APROP_IS_INVULNERABLE`：(G) `Actor::isInvulnerable`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Variant` {#Entity.Variant}

```go
func (e Entity) Variant() (float64, error)
```

读取 `PIER_APROP_VARIANT`：(G) `Actor::getVariant`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.MarkVariant` {#Entity.MarkVariant}

```go
func (e Entity) MarkVariant() (float64, error)
```

读取 `PIER_APROP_MARK_VARIANT`：(G) `Actor::getMarkVariant`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Scale` {#Entity.Scale}

```go
func (e Entity) Scale() (float64, error)
```

读取 `PIER_APROP_SCALE`：(G) `Actor::getScaleFactor`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Brightness` {#Entity.Brightness}

```go
func (e Entity) Brightness() (float64, error)
```

读取 `PIER_APROP_BRIGHTNESS`：(G) `Actor::getBrightness`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Radius` {#Entity.Radius}

```go
func (e Entity) Radius() (float64, error)
```

读取 `PIER_APROP_RADIUS`：(G) `Actor::getRadius`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.HasTotem` {#Entity.HasTotem}

```go
func (e Entity) HasTotem() (bool, error)
```

读取 `PIER_APROP_HAS_TOTEM`：(G) `Actor::hasTotemEquipped`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInRain` {#Entity.IsInRain}

```go
func (e Entity) IsInRain() (bool, error)
```

读取 `PIER_APROP_IS_IN_RAIN`：(G) `Actor::isInRain`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInSnow` {#Entity.IsInSnow}

```go
func (e Entity) IsInSnow() (bool, error)
```

读取 `PIER_APROP_IS_IN_SNOW`：(G) `Actor::isInSnow`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInThunderstorm` {#Entity.IsInThunderstorm}

```go
func (e Entity) IsInThunderstorm() (bool, error)
```

读取 `PIER_APROP_IS_IN_THUNDERSTORM`：(G) `Actor::isInThunderstorm`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsFrozen` {#Entity.IsFrozen}

```go
func (e Entity) IsFrozen() (bool, error)
```

读取 `PIER_APROP_IS_FROZEN`：(G) `Actor::isFrozen`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInLove` {#Entity.IsInLove}

```go
func (e Entity) IsInLove() (bool, error)
```

读取 `PIER_APROP_IS_IN_LOVE`：(G) `Actor::isInLove`，返回实体是否处于繁殖状态。

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.DeathTime` {#Entity.DeathTime}

```go
func (e Entity) DeathTime() (float64, error)
```

读取 `PIER_APROP_DEATH_TIME`：(G) `Actor::getDeathTime`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.HasPassenger` {#Entity.HasPassenger}

```go
func (e Entity) HasPassenger() (bool, error)
```

读取 `PIER_APROP_HAS_PASSENGER`：(G) `Actor::hasPassenger`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSprinting` {#Entity.IsSprinting}

```go
func (e Entity) IsSprinting() (bool, error)
```

读取 `PIER_APROP_IS_SPRINTING`：`Actor::isSprinting`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSwimming` {#Entity.IsSwimming}

```go
func (e Entity) IsSwimming() (bool, error)
```

读取 `PIER_APROP_IS_SWIMMING`：`Actor::isSwimming`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSleeping` {#Entity.IsSleeping}

```go
func (e Entity) IsSleeping() (bool, error)
```

读取 `PIER_APROP_IS_SLEEPING`：`Actor::isSleeping`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSitting` {#Entity.IsSitting}

```go
func (e Entity) IsSitting() (bool, error)
```

读取 `PIER_APROP_IS_SITTING`：`Actor::isSitting`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsAngry` {#Entity.IsAngry}

```go
func (e Entity) IsAngry() (bool, error)
```

读取 `PIER_APROP_IS_ANGRY`：`Actor::isAngry`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Strength` {#Entity.Strength}

```go
func (e Entity) Strength() (float64, error)
```

读取 `PIER_APROP_STRENGTH`：`Actor::getStrength`

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsPlayer` {#Entity.IsPlayer}

```go
func (e Entity) IsPlayer() (bool, error)
```

读取 `PIER_APROP_IS_PLAYER`：`Actor::isPlayer`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSimulatedPlayer` {#Entity.IsSimulatedPlayer}

```go
func (e Entity) IsSimulatedPlayer() (bool, error)
```

读取 `PIER_APROP_IS_SIMULATED_PLAYER`：`Actor::isSimulatedPlayer`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.EntityType` {#Entity.EntityType}

```go
func (e Entity) EntityType() (float64, error)
```

读取 `PIER_APROP_ENTITY_TYPE`：`Actor::getEntityTypeId`，含义与 registry_list 实体条目中的类型位相同

- 返回值类型：`(float64, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.CanFly` {#Entity.CanFly}

```go
func (e Entity) CanFly() (bool, error)
```

读取 `PIER_APROP_CAN_FLY`：`Actor::canFly`

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSurfaceMob` {#Entity.IsSurfaceMob}

```go
func (e Entity) IsSurfaceMob() (bool, error)
```

读取 `PIER_APROP_IS_SURFACE_MOB`：刷怪器记录的地表分类。

- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.TypeName` {#Entity.TypeName}

```go
func (e Entity) TypeName() (string, error)
```

读取 `PIER_ASTR_TYPE_NAME`：取自 `Actor::getTypeName`

- 返回值类型：`(string, error)`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.NameTag` {#Entity.NameTag}

```go
func (e Entity) NameTag() (string, error)
```

读取 `PIER_ASTR_NAME_TAG`：取自 `Actor::getNameTag`

- 返回值类型：`(string, error)`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.ScoreTag` {#Entity.ScoreTag}

```go
func (e Entity) ScoreTag() (string, error)
```

读取 `PIER_ASTR_SCORE_TAG`：适用于具有同步 `Score` 字段的实体。

- 返回值类型：`(string, error)`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.FilteredName` {#Entity.FilteredName}

```go
func (e Entity) FilteredName() (string, error)
```

读取 `PIER_ASTR_FILTERED_NAME`：取自 `Actor::getFilteredNameTag`

- 返回值类型：`(string, error)`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.Tags` {#Entity.Tags}

```go
func (e Entity) Tags() (string, error)
```

读取 `PIER_ASTR_TAGS`：`Actor::getTags`，字符串组成的 JSON 数组

- 返回值类型：`(string, error)`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.OwnerId` {#Entity.OwnerId}

```go
func (e Entity) OwnerId() (string, error)
```

读取 `PIER_ASTR_OWNER_ID`：`Actor::getOwnerId`，十进制的实体 id，没有主人时为 -1

- 返回值类型：`(string, error)`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.Kill` {#Entity.Kill}

```go
func (e Entity) Kill() error
```

调用 `actor_kill` 槽位。

- 返回值类型：`error`
- 对应槽位：[`actor_kill`](../cpp/entity.md#actor_kill)

### `Entity.Despawn` {#Entity.Despawn}

```go
func (e Entity) Despawn() error
```

调用 `actor_despawn` 槽位。

- 返回值类型：`error`
- 对应槽位：[`actor_despawn`](../cpp/entity.md#actor_despawn)

### `Entity.Heal` {#Entity.Heal}

```go
func (e Entity) Heal(amount int32) error
```

调用 `actor_heal` 槽位。

- 参数：
    - amount : `int32`
- 返回值类型：`error`
- 对应槽位：[`actor_heal`](../cpp/entity.md#actor_heal)

### `Entity.SetOnFire` {#Entity.SetOnFire}

```go
func (e Entity) SetOnFire(seconds int32) error
```

调用 `actor_set_on_fire` 槽位。

- 参数：
    - seconds : `int32`
- 返回值类型：`error`
- 对应槽位：[`actor_set_on_fire`](../cpp/entity.md#actor_set_on_fire)

### `Entity.Teleport` {#Entity.Teleport}

```go
func (e Entity) Teleport(dim int32, x float64, y float64, z float64) error
```

调用 `actor_teleport` 槽位。

- 参数：
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`error`
- 对应槽位：[`actor_teleport`](../cpp/entity.md#actor_teleport)

### `Entity.SetNameTag` {#Entity.SetNameTag}

```go
func (e Entity) SetNameTag(name string) error
```

调用 `actor_set_name_tag` 槽位。

- 参数：
    - name : `string`
- 返回值类型：`error`
- 对应槽位：[`actor_set_name_tag`](../cpp/entity.md#actor_set_name_tag)

### `Entity.AddTag` {#Entity.AddTag}

```go
func (e Entity) AddTag(tag string) (string, error)
```

调用 `actor_add_tag` 槽位。

- 参数：
    - tag : `string`
- 返回值类型：`(string, error)`
- 对应槽位：[`actor_add_tag`](../cpp/entity.md#actor_add_tag)

### `Entity.RemoveTag` {#Entity.RemoveTag}

```go
func (e Entity) RemoveTag(tag string) (string, error)
```

调用 `actor_remove_tag` 槽位。

- 参数：
    - tag : `string`
- 返回值类型：`(string, error)`
- 对应槽位：[`actor_remove_tag`](../cpp/entity.md#actor_remove_tag)

### `Entity.HasTag` {#Entity.HasTag}

```go
func (e Entity) HasTag(tag string) (string, error)
```

调用 `actor_has_tag` 槽位。

- 参数：
    - tag : `string`
- 返回值类型：`(string, error)`
- 对应槽位：[`actor_has_tag`](../cpp/entity.md#actor_has_tag)

### `Entity.AddEffect` {#Entity.AddEffect}

```go
func (e Entity) AddEffect(effect string, ticks int32, amplifier int32, visible bool) error
```

调用 `actor_add_effect` 槽位。

- 参数：
    - effect : `string`
    - ticks : `int32`
    - amplifier : `int32`
    - visible : `bool`
- 返回值类型：`error`
- 对应槽位：[`actor_add_effect`](../cpp/entity.md#actor_add_effect)

### `Entity.RemoveEffect` {#Entity.RemoveEffect}

```go
func (e Entity) RemoveEffect(effect string) error
```

调用 `actor_remove_effect` 槽位。

- 参数：
    - effect : `string`
- 返回值类型：`error`
- 对应槽位：[`actor_remove_effect`](../cpp/entity.md#actor_remove_effect)

### `Entity.ClearEffects` {#Entity.ClearEffects}

```go
func (e Entity) ClearEffects() error
```

调用 `actor_clear_effects` 槽位。

- 返回值类型：`error`
- 对应槽位：[`actor_clear_effects`](../cpp/entity.md#actor_clear_effects)

### `Entity.Hurt` {#Entity.Hurt}

```go
func (e Entity) Hurt(damage float32) error
```

调用 `actor_hurt` 槽位。

- 参数：
    - damage : `float32`
- 返回值类型：`error`
- 对应槽位：[`actor_hurt`](../cpp/entity.md#actor_hurt)

### `Entity.AttributeGet` {#Entity.AttributeGet}

```go
func (e Entity) AttributeGet(name string) (string, error)
```

调用 `actor_attribute_get` 槽位。

- 参数：
    - name : `string`
- 返回值类型：`(string, error)`
- 对应槽位：[`actor_attribute_get`](../cpp/entity.md#actor_attribute_get)

### `Entity.AttributeInfo` {#Entity.AttributeInfo}

```go
func (e Entity) AttributeInfo(name string) (string, error)
```

调用 `actor_attribute_info` 槽位。

- 参数：
    - name : `string`
- 返回值类型：`(string, error)`
- 对应槽位：[`actor_attribute_info`](../cpp/entity.md#actor_attribute_info)

### `Entity.SetVariant` {#Entity.SetVariant}

```go
func (e Entity) SetVariant(variant float64) error
```

调用 `actor_set_variant` 槽位。

- 参数：
    - variant : `float64`
- 返回值类型：`error`
- 对应槽位：[`actor_set_variant`](../cpp/entity.md#actor_set_variant)

### `Entity.SetMarkVariant` {#Entity.SetMarkVariant}

```go
func (e Entity) SetMarkVariant(variant float64) error
```

调用 `actor_set_mark_variant` 槽位。

- 参数：
    - variant : `float64`
- 返回值类型：`error`
- 对应槽位：[`actor_set_mark_variant`](../cpp/entity.md#actor_set_mark_variant)

### `Entity.SetPersistent` {#Entity.SetPersistent}

```go
func (e Entity) SetPersistent() error
```

调用 `actor_set_persistent` 槽位。

- 返回值类型：`error`
- 对应槽位：[`actor_set_persistent`](../cpp/entity.md#actor_set_persistent)

### `Entity.SetLeashHolder` {#Entity.SetLeashHolder}

```go
func (e Entity) SetLeashHolder(holder ActorID) error
```

调用 `actor_set_leash_holder` 槽位。

- 参数：
    - holder : `ActorID`
- 返回值类型：`error`
- 对应槽位：[`actor_set_leash_holder`](../cpp/entity.md#actor_set_leash_holder)

### `Entity.SetInvisible` {#Entity.SetInvisible}

```go
func (e Entity) SetInvisible(value bool) error
```

调用 `actor_set_invisible` 槽位。

- 参数：
    - value : `bool`
- 返回值类型：`error`
- 对应槽位：[`actor_set_invisible`](../cpp/entity.md#actor_set_invisible)

### `Entity.SetSneaking` {#Entity.SetSneaking}

```go
func (e Entity) SetSneaking(value bool) error
```

调用 `actor_set_sneaking` 槽位。

- 参数：
    - value : `bool`
- 返回值类型：`error`
- 对应槽位：[`actor_set_sneaking`](../cpp/entity.md#actor_set_sneaking)

### `Entity.SetNameTagVisible` {#Entity.SetNameTagVisible}

```go
func (e Entity) SetNameTagVisible(value bool) error
```

调用 `actor_set_name_tag_visible` 槽位。

- 参数：
    - value : `bool`
- 返回值类型：`error`
- 对应槽位：[`actor_set_name_tag_visible`](../cpp/entity.md#actor_set_name_tag_visible)

### `Entity.SetTarget` {#Entity.SetTarget}

```go
func (e Entity) SetTarget(target ActorID) error
```

调用 `actor_set_target` 槽位。

- 参数：
    - target : `ActorID`
- 返回值类型：`error`
- 对应槽位：[`actor_set_target`](../cpp/entity.md#actor_set_target)

### `Entity.SetOwner` {#Entity.SetOwner}

```go
func (e Entity) SetOwner(owner ActorID) error
```

调用 `actor_set_owner` 槽位。

- 参数：
    - owner : `ActorID`
- 返回值类型：`error`
- 对应槽位：[`actor_set_owner`](../cpp/entity.md#actor_set_owner)

### `Entity.Burn` {#Entity.Burn}

```go
func (e Entity) Burn(damage int32) error
```

调用 `actor_burn` 槽位。

- 参数：
    - damage : `int32`
- 返回值类型：`error`
- 对应槽位：[`actor_burn`](../cpp/entity.md#actor_burn)

### `Entity.StopFire` {#Entity.StopFire}

```go
func (e Entity) StopFire() error
```

调用 `actor_stop_fire` 槽位。

- 返回值类型：`error`
- 对应槽位：[`actor_stop_fire`](../cpp/entity.md#actor_stop_fire)

### `Entity.SetVelocity` {#Entity.SetVelocity}

```go
func (e Entity) SetVelocity(x float32, y float32, z float32) error
```

调用 `actor_set_velocity` 槽位。

- 参数：
    - x : `float32`
    - y : `float32`
    - z : `float32`
- 返回值类型：`error`
- 对应槽位：[`actor_set_velocity`](../cpp/entity.md#actor_set_velocity)

### `Entity.ApplyImpulse` {#Entity.ApplyImpulse}

```go
func (e Entity) ApplyImpulse(x float32, y float32, z float32) error
```

调用 `actor_apply_impulse` 槽位。

- 参数：
    - x : `float32`
    - y : `float32`
    - z : `float32`
- 返回值类型：`error`
- 对应槽位：[`actor_apply_impulse`](../cpp/entity.md#actor_apply_impulse)

### `Entity.SetScoreTag` {#Entity.SetScoreTag}

```go
func (e Entity) SetScoreTag(text string) error
```

调用 `actor_set_score_tag` 槽位。

- 参数：
    - text : `string`
- 返回值类型：`error`
- 对应槽位：[`actor_set_score_tag`](../cpp/entity.md#actor_set_score_tag)

### `Entity.SetSkinId` {#Entity.SetSkinId}

```go
func (e Entity) SetSkinId(skin int32) error
```

调用 `actor_set_skin_id` 槽位。

- 参数：
    - skin : `int32`
- 返回值类型：`error`
- 对应槽位：[`actor_set_skin_id`](../cpp/entity.md#actor_set_skin_id)

### `Entity.SetStrength` {#Entity.SetStrength}

```go
func (e Entity) SetStrength(strength int32) error
```

调用 `actor_set_strength` 槽位。

- 参数：
    - strength : `int32`
- 返回值类型：`error`
- 对应槽位：[`actor_set_strength`](../cpp/entity.md#actor_set_strength)

### `Entity.RemoveAllPassengers` {#Entity.RemoveAllPassengers}

```go
func (e Entity) RemoveAllPassengers() error
```

调用 `actor_remove_all_passengers` 槽位。

- 返回值类型：`error`
- 对应槽位：[`actor_remove_all_passengers`](../cpp/entity.md#actor_remove_all_passengers)

### `Entity.ExecuteEvent` {#Entity.ExecuteEvent}

```go
func (e Entity) ExecuteEvent(event string) error
```

调用 `actor_execute_event` 槽位。

- 参数：
    - event : `string`
- 返回值类型：`error`
- 对应槽位：[`actor_execute_event`](../cpp/entity.md#actor_execute_event)

### `Entity.SetSitting` {#Entity.SetSitting}

```go
func (e Entity) SetSitting(value bool) error
```

调用 `actor_set_sitting` 槽位。

- 参数：
    - value : `bool`
- 返回值类型：`error`
- 对应槽位：[`actor_set_sitting`](../cpp/entity.md#actor_set_sitting)

### `Entity.StartRiding` {#Entity.StartRiding}

```go
func (e Entity) StartRiding(vehicleId ActorID, force bool) error
```

调用 `actor_start_riding` 槽位。

- 参数：
    - vehicleId : `ActorID`
    - force : `bool`
- 返回值类型：`error`
- 对应槽位：[`actor_start_riding`](../cpp/entity.md#actor_start_riding)

### `Entity.AttributeSet` {#Entity.AttributeSet}

```go
func (e Entity) AttributeSet(name string, amount float32) error
```

调用 `actor_attribute_set` 槽位。

- 参数：
    - name : `string`
    - amount : `float32`
- 返回值类型：`error`
- 对应槽位：[`actor_attribute_set`](../cpp/entity.md#actor_attribute_set)

### `Entity.AttributeSetMax` {#Entity.AttributeSetMax}

```go
func (e Entity) AttributeSetMax(name string, amount float32) error
```

调用 `actor_attribute_set_max` 槽位。

- 参数：
    - name : `string`
    - amount : `float32`
- 返回值类型：`error`
- 对应槽位：[`actor_attribute_set_max`](../cpp/entity.md#actor_attribute_set_max)

### `Entity.AttributeSetDefault` {#Entity.AttributeSetDefault}

```go
func (e Entity) AttributeSetDefault(name string, amount float32) error
```

调用 `actor_attribute_set_default` 槽位。

- 参数：
    - name : `string`
    - amount : `float32`
- 返回值类型：`error`
- 对应槽位：[`actor_attribute_set_default`](../cpp/entity.md#actor_attribute_set_default)

### `Entity.AttributeList` {#Entity.AttributeList}

```go
func (e Entity) AttributeList() (string, error)
```

调用 `actor_attribute_list` 槽位。

- 返回值类型：`(string, error)`
- 对应槽位：[`actor_attribute_list`](../cpp/entity.md#actor_attribute_list)

### `Entity.SetRotation` {#Entity.SetRotation}

```go
func (e Entity) SetRotation(pitch float64, yaw float64) error
```

调用 `actor_set_rotation` 槽位。

- 参数：
    - pitch : `float64`
    - yaw : `float64`
- 返回值类型：`error`
- 对应槽位：[`actor_set_rotation`](../cpp/entity.md#actor_set_rotation)

## `ActorInfo` {#ActorInfo}

```go
type ActorInfo struct {
    ID   ActorID
    Type string
}
```

一个维度里的一个实体：它的唯一 id 和类型名。

## `AABB` {#AABB}

```go
type AABB struct{ Min, Max [3]float64 }
type AABB struct{ Min, Max [3]float64 }
```

AABB 是一个实体的轴对齐包围盒。

## `Effect` {#Effect}

```go
type Effect struct {
    ID        string
    Ticks     int32
    Amplifier int32
    Visible   bool
}
```

Effect 是一个实体的一个状态效果。

## `RayKind` {#RayKind}

```go
type RayKind int32
```

RayKind 表示一次射线追踪撞到了什么。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="RayNone"></span>`RayNone` | `0` |  |
| <span id="RayEntity"></span>`RayEntity` | `1` |  |
| <span id="RayBlock"></span>`RayBlock` | `2` |  |

## `RayHit` {#RayHit}

```go
type RayHit struct {
    Kind RayKind
    // EntityID is the actor hit, for RayEntity.
    EntityID ActorID
    // Block is the cell hit, for RayBlock, with the face in Facing and the block's name in
    // BlockName.
    Block     [3]int32
    Facing    int32
    BlockName string
    // Pos is the exact point of the hit.
    Pos [3]float64
}
```

RayHit 是一次射线追踪的结果。

## `ActorID` {#ActorID}

```go
type ActorID int64
```

实体的唯一 id，即事件载荷里的 `uid`。0 永远解析不到。

## `Equip*` {#Equip}

EquippedItem 和 SetEquippedItem 使用的装备槽。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="EquipMainHand"></span>`EquipMainHand` | `0` |  |
| <span id="EquipOffHand"></span>`EquipOffHand` | `1` |  |
| <span id="EquipHelmet"></span>`EquipHelmet` | `2` |  |
| <span id="EquipChestplate"></span>`EquipChestplate` | `3` |  |
| <span id="EquipLeggings"></span>`EquipLeggings` | `4` |  |
| <span id="EquipBoots"></span>`EquipBoots` | `5` |  |

## `AProp*` {#AProp}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="APropPosX"></span>`APropPosX` | `0` | 即 `PIER_APROP_POS_X`：(G) `Actor::getPosition().x`（玩家的脚下位置要用 `getFeetPos`；`POS_*` 用的是 `getPosition`） |
| <span id="APropPosY"></span>`APropPosY` | `1` | 即 `PIER_APROP_POS_Y`：(G) |
| <span id="APropPosZ"></span>`APropPosZ` | `2` | 即 `PIER_APROP_POS_Z`：(G) |
| <span id="APropRotPitch"></span>`APropRotPitch` | `3` | 即 `PIER_APROP_ROT_PITCH`：(G) `Actor::getRotation().x` |
| <span id="APropRotYaw"></span>`APropRotYaw` | `4` | 即 `PIER_APROP_ROT_YAW`：(G) `Actor::getRotation().y` |
| <span id="APropDimension"></span>`APropDimension` | `5` | 即 `PIER_APROP_DIMENSION`：(G) `Actor::getDimensionId` |
| <span id="APropHealth"></span>`APropHealth` | `6` | 即 `PIER_APROP_HEALTH`：(G) `Actor::getHealth`；治疗和伤害用动作完成 |
| <span id="APropMaxHealth"></span>`APropMaxHealth` | `7` | 即 `PIER_APROP_MAX_HEALTH`：(G) `Actor::getMaxHealth` |
| <span id="APropIsAlive"></span>`APropIsAlive` | `8` | 即 `PIER_APROP_IS_ALIVE`：(G) `Actor::isAlive` |
| <span id="APropIsOnGround"></span>`APropIsOnGround` | `9` | 即 `PIER_APROP_IS_ON_GROUND`：(G) `Actor::isOnGround` |
| <span id="APropIsInWater"></span>`APropIsInWater` | `10` | 即 `PIER_APROP_IS_IN_WATER`：(G) `Actor::isInWater` |
| <span id="APropIsInLava"></span>`APropIsInLava` | `11` | 即 `PIER_APROP_IS_IN_LAVA`：(G) `Actor::isInLava` |
| <span id="APropIsOnFire"></span>`APropIsOnFire` | `12` | 即 `PIER_APROP_IS_ON_FIRE`：(G) `Actor::isOnFire` |
| <span id="APropIsInvisible"></span>`APropIsInvisible` | `13` | 即 `PIER_APROP_IS_INVISIBLE`：(G) `Actor::isInvisible` |
| <span id="APropIsSneaking"></span>`APropIsSneaking` | `14` | 即 `PIER_APROP_IS_SNEAKING`：(G) `Actor::isSneaking` |
| <span id="APropIsBaby"></span>`APropIsBaby` | `15` | 即 `PIER_APROP_IS_BABY`：(G) `Actor::isBaby` |
| <span id="APropIsRiding"></span>`APropIsRiding` | `16` | 即 `PIER_APROP_IS_RIDING`：(G) `Actor::isRiding` |
| <span id="APropIsTame"></span>`APropIsTame` | `17` | 即 `PIER_APROP_IS_TAME`：(G) `Actor::isTame` |
| <span id="APropSpeed"></span>`APropSpeed` | `18` | 即 `PIER_APROP_SPEED`：(G) `Actor::getSpeedInMetersPerSecond` |
| <span id="APropViewX"></span>`APropViewX` | `19` | 即 `PIER_APROP_VIEW_X`：(G) `Actor::getViewVector().x` |
| <span id="APropViewY"></span>`APropViewY` | `20` | 即 `PIER_APROP_VIEW_Y`：(G) `Actor::getViewVector().y` |
| <span id="APropViewZ"></span>`APropViewZ` | `21` | 即 `PIER_APROP_VIEW_Z`：(G) `Actor::getViewVector().z` |
| <span id="APropVelX"></span>`APropVelX` | `22` | 即 `PIER_APROP_VEL_X`：(G) `Actor::getVelocity().x` |
| <span id="APropVelY"></span>`APropVelY` | `23` | 即 `PIER_APROP_VEL_Y`：(G) `Actor::getVelocity().y` |
| <span id="APropVelZ"></span>`APropVelZ` | `24` | 即 `PIER_APROP_VEL_Z`：(G) `Actor::getVelocity().z` |
| <span id="APropHeadX"></span>`APropHeadX` | `25` | 即 `PIER_APROP_HEAD_X`：(G) `Actor::getHeadPos().x` |
| <span id="APropHeadY"></span>`APropHeadY` | `26` | 即 `PIER_APROP_HEAD_Y`：(G) `Actor::getHeadPos().y` |
| <span id="APropHeadZ"></span>`APropHeadZ` | `27` | 即 `PIER_APROP_HEAD_Z`：(G) `Actor::getHeadPos().z` |
| <span id="APropFeetX"></span>`APropFeetX` | `28` | 即 `PIER_APROP_FEET_X`：(G) `Actor::getFeetPos().x` |
| <span id="APropFeetY"></span>`APropFeetY` | `29` | 即 `PIER_APROP_FEET_Y`：(G) `Actor::getFeetPos().y` |
| <span id="APropFeetZ"></span>`APropFeetZ` | `30` | 即 `PIER_APROP_FEET_Z`：(G) `Actor::getFeetPos().z` |
| <span id="APropFallDistance"></span>`APropFallDistance` | `31` | 即 `PIER_APROP_FALL_DISTANCE`：(G) `Actor::getFallDistance` |
| <span id="APropIsPersistent"></span>`APropIsPersistent` | `32` | 即 `PIER_APROP_IS_PERSISTENT`：(G) `Actor::isPersistent` |
| <span id="APropIsLeashed"></span>`APropIsLeashed` | `33` | 即 `PIER_APROP_IS_LEASHED`：(G) `Actor::isLeashed` |
| <span id="APropIsInvulnerable"></span>`APropIsInvulnerable` | `34` | 即 `PIER_APROP_IS_INVULNERABLE`：(G) `Actor::isInvulnerable` |
| <span id="APropVariant"></span>`APropVariant` | `35` | 即 `PIER_APROP_VARIANT`：(G) `Actor::getVariant` |
| <span id="APropMarkVariant"></span>`APropMarkVariant` | `36` | 即 `PIER_APROP_MARK_VARIANT`：(G) `Actor::getMarkVariant` |
| <span id="APropScale"></span>`APropScale` | `37` | 即 `PIER_APROP_SCALE`：(G) `Actor::getScaleFactor` |
| <span id="APropBrightness"></span>`APropBrightness` | `38` | 即 `PIER_APROP_BRIGHTNESS`：(G) `Actor::getBrightness` |
| <span id="APropRadius"></span>`APropRadius` | `39` | 即 `PIER_APROP_RADIUS`：(G) `Actor::getRadius` |
| <span id="APropHasTotem"></span>`APropHasTotem` | `40` | 即 `PIER_APROP_HAS_TOTEM`：(G) `Actor::hasTotemEquipped` |
| <span id="APropIsInRain"></span>`APropIsInRain` | `41` | 即 `PIER_APROP_IS_IN_RAIN`：(G) `Actor::isInRain` |
| <span id="APropIsInSnow"></span>`APropIsInSnow` | `42` | 即 `PIER_APROP_IS_IN_SNOW`：(G) `Actor::isInSnow` |
| <span id="APropIsInThunderstorm"></span>`APropIsInThunderstorm` | `43` | 即 `PIER_APROP_IS_IN_THUNDERSTORM`：(G) `Actor::isInThunderstorm` |
| <span id="APropIsFrozen"></span>`APropIsFrozen` | `44` | 即 `PIER_APROP_IS_FROZEN`：(G) `Actor::isFrozen` |
| <span id="APropIsInLove"></span>`APropIsInLove` | `45` | 即 `PIER_APROP_IS_IN_LOVE`：(G) `Actor::isInLove`，返回实体是否处于繁殖状态。 |
| <span id="APropDeathTime"></span>`APropDeathTime` | `46` | 即 `PIER_APROP_DEATH_TIME`：(G) `Actor::getDeathTime` |
| <span id="APropHasPassenger"></span>`APropHasPassenger` | `47` | 即 `PIER_APROP_HAS_PASSENGER`：(G) `Actor::hasPassenger` |
| <span id="APropIsSprinting"></span>`APropIsSprinting` | `48` | 即 `PIER_APROP_IS_SPRINTING`：`Actor::isSprinting` |
| <span id="APropIsSwimming"></span>`APropIsSwimming` | `49` | 即 `PIER_APROP_IS_SWIMMING`：`Actor::isSwimming` |
| <span id="APropIsSleeping"></span>`APropIsSleeping` | `50` | 即 `PIER_APROP_IS_SLEEPING`：`Actor::isSleeping` |
| <span id="APropIsSitting"></span>`APropIsSitting` | `51` | 即 `PIER_APROP_IS_SITTING`：`Actor::isSitting` |
| <span id="APropIsAngry"></span>`APropIsAngry` | `52` | 即 `PIER_APROP_IS_ANGRY`：`Actor::isAngry` |
| <span id="APropStrength"></span>`APropStrength` | `53` | 即 `PIER_APROP_STRENGTH`：`Actor::getStrength` |
| <span id="APropIsPlayer"></span>`APropIsPlayer` | `54` | 即 `PIER_APROP_IS_PLAYER`：`Actor::isPlayer` |
| <span id="APropIsSimulatedPlayer"></span>`APropIsSimulatedPlayer` | `55` | 即 `PIER_APROP_IS_SIMULATED_PLAYER`：`Actor::isSimulatedPlayer` |
| <span id="APropEntityType"></span>`APropEntityType` | `56` | 即 `PIER_APROP_ENTITY_TYPE`：`Actor::getEntityTypeId`，含义与 registry_list 实体条目中的类型位相同 |
| <span id="APropCanFly"></span>`APropCanFly` | `57` | 即 `PIER_APROP_CAN_FLY`：`Actor::canFly` |
| <span id="APropIsSurfaceMob"></span>`APropIsSurfaceMob` | `58` | 即 `PIER_APROP_IS_SURFACE_MOB`：刷怪器记录的地表分类。 |

## `AStr*` {#AStr}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="AStrTypeName"></span>`AStrTypeName` | `0` | 即 `PIER_ASTR_TYPE_NAME`：取自 `Actor::getTypeName` |
| <span id="AStrNameTag"></span>`AStrNameTag` | `1` | 即 `PIER_ASTR_NAME_TAG`：取自 `Actor::getNameTag` |
| <span id="AStrScoreTag"></span>`AStrScoreTag` | `2` | 即 `PIER_ASTR_SCORE_TAG`：适用于具有同步 `Score` 字段的实体。 |
| <span id="AStrFilteredName"></span>`AStrFilteredName` | `3` | 即 `PIER_ASTR_FILTERED_NAME`：取自 `Actor::getFilteredNameTag` |
| <span id="AStrTags"></span>`AStrTags` | `4` | 即 `PIER_ASTR_TAGS`：`Actor::getTags`，字符串组成的 JSON 数组 |
| <span id="AStrOwnerId"></span>`AStrOwnerId` | `5` | 即 `PIER_ASTR_OWNER_ID`：`Actor::getOwnerId`，十进制的实体 id，没有主人时为 -1 |
