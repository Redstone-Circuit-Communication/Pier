# Go: Actors

## Functions {#functions}

### `ListActors` {#ListActors}

```go
func ListActors(dim int32) ([]ActorInfo, error)
```

ListActors lists every actor in a dimension. Server thread only.

- Parameters:
    - dim : `int32`
- Return type: `([]ActorInfo, error)`
- Slots: [`list_actors`](../cpp/entity.md#list_actors)

### `EntityByID` {#EntityByID}

```go
func EntityByID(id ActorID) Entity
```

EntityByID is the actor with this unique id, the uid of event payloads.

- Parameters:
    - id : `ActorID`
- Return type: `Entity`

### `SpawnMob` {#SpawnMob}

```go
func SpawnMob(dim int32, typeName string, x, y, z float64) (Entity, error)
```

SpawnMob spawns a mob and returns it.

- Parameters:
    - dim : `int32`
    - typeName : `string`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `(Entity, error)`
- Slots: [`spawn_mob`](../cpp/entity.md#spawn_mob)

## `Entity` {#Entity}

```go
type Entity struct {
    ID ActorID
}
```

Entity is one actor, named by its unique id.

### `Entity.Snapshot` {#Entity.Snapshot}

```go
func (e Entity) Snapshot() (string, error)
```

Snapshot is the actor's full NBT as SNBT.

- Return type: `(string, error)`
- Slots: [`actor_snapshot`](../cpp/entity.md#actor_snapshot)

### `Entity.Vehicle` {#Entity.Vehicle}

```go
func (e Entity) Vehicle() (Entity, error)
```

Vehicle is what the actor rides.

- Return type: `(Entity, error)`
- Slots: [`actor_get_vehicle`](../cpp/entity.md#actor_get_vehicle)

### `Entity.Owner` {#Entity.Owner}

```go
func (e Entity) Owner() (Entity, error)
```

Owner is the actor's owner, for a tamed or summoned one.

- Return type: `(Entity, error)`
- Slots: [`actor_get_owner`](../cpp/entity.md#actor_get_owner)

### `Entity.Target` {#Entity.Target}

```go
func (e Entity) Target() (Entity, error)
```

Target is the actor's current target.

- Return type: `(Entity, error)`
- Slots: [`actor_get_target`](../cpp/entity.md#actor_get_target)

### `Entity.DistanceTo` {#Entity.DistanceTo}

```go
func (e Entity) DistanceTo(other Entity) (float64, error)
```

DistanceTo is the distance to another actor.

- Parameters:
    - other : `Entity`
- Return type: `(float64, error)`
- Slots: [`actor_distance_to`](../cpp/entity.md#actor_distance_to)

### `Entity.Clone` {#Entity.Clone}

```go
func (e Entity) Clone(dim int32, x, y, z float64) (Entity, error)
```

Clone copies the actor to a position and returns the copy.

- Parameters:
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `(Entity, error)`
- Slots: [`actor_clone`](../cpp/entity.md#actor_clone)

### `Entity.AABB` {#Entity.AABB}

```go
func (e Entity) AABB() (AABB, error)
```

AABB reads the bounding box of the actor.

- Return type: `(AABB, error)`
- Slots: [`actor_get_aabb`](../cpp/entity.md#actor_get_aabb)

### `Entity.Effects` {#Entity.Effects}

```go
func (e Entity) Effects() ([]Effect, error)
```

Effects lists every status effect on the actor.

- Return type: `([]Effect, error)`
- Slots: [`actor_get_effects`](../cpp/entity.md#actor_get_effects)

### `Entity.EquippedItem` {#Entity.EquippedItem}

```go
func (e Entity) EquippedItem(slot int32) (Item, error)
```

EquippedItem is what the actor wears or holds in one equipment slot.

- Parameters:
    - slot : `int32`
- Return type: `(Item, error)`
- Slots: [`actor_get_equipped_item`](../cpp/entity.md#actor_get_equipped_item)

### `Entity.SetEquippedItem` {#Entity.SetEquippedItem}

```go
func (e Entity) SetEquippedItem(slot int32, item Item) error
```

SetEquippedItem puts an item into one equipment slot.

- Parameters:
    - slot : `int32`
    - item : `Item`
- Return type: `error`
- Slots: [`actor_set_equipped_item`](../cpp/entity.md#actor_set_equipped_item)

### `Entity.FirstPassenger` {#Entity.FirstPassenger}

```go
func (e Entity) FirstPassenger() (Entity, error)
```

FirstPassenger is the first actor riding this one.

- Return type: `(Entity, error)`
- Slots: [`actor_get_first_passenger`](../cpp/entity.md#actor_get_first_passenger)

### `Entity.StatusFlag` {#Entity.StatusFlag}

```go
func (e Entity) StatusFlag(flagIndex int32) (bool, error)
```

StatusFlag reads one bit of the engine's ActorFlags.

- Parameters:
    - flagIndex : `int32`
- Return type: `(bool, error)`
- Slots: [`actor_get_status_flag`](../cpp/entity.md#actor_get_status_flag)

### `Entity.SetStatusFlag` {#Entity.SetStatusFlag}

```go
func (e Entity) SetStatusFlag(flagIndex int32, value bool) error
```

SetStatusFlag writes one bit of the engine's ActorFlags.

- Parameters:
    - flagIndex : `int32`
    - value : `bool`
- Return type: `error`
- Slots: [`actor_set_status_flag`](../cpp/entity.md#actor_set_status_flag)

### `Entity.TraceRay` {#Entity.TraceRay}

```go
func (e Entity) TraceRay(maxDist float32, includeActors, includeBlocks bool) (RayHit, error)
```

TraceRay casts a ray along the line of sight of the actor and reports what it hits.

- Parameters:
    - maxDist : `float32`
    - includeActors : `bool`
    - includeBlocks : `bool`
- Return type: `(RayHit, error)`
- Slots: [`actor_trace_ray`](../cpp/entity.md#actor_trace_ray)

### `Entity.TraceRayBlocks` {#Entity.TraceRayBlocks}

```go
func (e Entity) TraceRayBlocks(maxDist float32, includeActors, includeBlocks bool) (RayHit, error)
```

TraceRayBlocks is TraceRay reporting the hit as a block cell, with the face that was hit.

- Parameters:
    - maxDist : `float32`
    - includeActors : `bool`
    - includeBlocks : `bool`
- Return type: `(RayHit, error)`
- Slots: [`edit_trace_ray`](../cpp/edit.md#edit_trace_ray)

### `Entity.PosX` {#Entity.PosX}

```go
func (e Entity) PosX() (float64, error)
```

PosX reads `PIER_APROP_POS_X`: (G) `Actor::getPosition()`.x (feet: getFeetPos for players; POS\_\* uses getPosition)

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.PosY` {#Entity.PosY}

```go
func (e Entity) PosY() (float64, error)
```

PosY reads `PIER_APROP_POS_Y`: (G)

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.PosZ` {#Entity.PosZ}

```go
func (e Entity) PosZ() (float64, error)
```

PosZ reads `PIER_APROP_POS_Z`: (G)

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.RotPitch` {#Entity.RotPitch}

```go
func (e Entity) RotPitch() (float64, error)
```

RotPitch reads `PIER_APROP_ROT_PITCH`: (G) `Actor::getRotation()`.x

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.RotYaw` {#Entity.RotYaw}

```go
func (e Entity) RotYaw() (float64, error)
```

RotYaw reads `PIER_APROP_ROT_YAW`: (G) `Actor::getRotation()`.y

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Dimension` {#Entity.Dimension}

```go
func (e Entity) Dimension() (float64, error)
```

Dimension reads `PIER_APROP_DIMENSION`: (G) `Actor::getDimensionId`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Health` {#Entity.Health}

```go
func (e Entity) Health() (float64, error)
```

Health reads `PIER_APROP_HEALTH`: (G) `Actor::getHealth`; heal/hurt via actions

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.MaxHealth` {#Entity.MaxHealth}

```go
func (e Entity) MaxHealth() (float64, error)
```

MaxHealth reads `PIER_APROP_MAX_HEALTH`: (G) `Actor::getMaxHealth`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsAlive` {#Entity.IsAlive}

```go
func (e Entity) IsAlive() (bool, error)
```

IsAlive reads `PIER_APROP_IS_ALIVE`: (G) `Actor::isAlive`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsOnGround` {#Entity.IsOnGround}

```go
func (e Entity) IsOnGround() (bool, error)
```

IsOnGround reads `PIER_APROP_IS_ON_GROUND`: (G) `Actor::isOnGround`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInWater` {#Entity.IsInWater}

```go
func (e Entity) IsInWater() (bool, error)
```

IsInWater reads `PIER_APROP_IS_IN_WATER`: (G) `Actor::isInWater`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInLava` {#Entity.IsInLava}

```go
func (e Entity) IsInLava() (bool, error)
```

IsInLava reads `PIER_APROP_IS_IN_LAVA`: (G) `Actor::isInLava`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsOnFire` {#Entity.IsOnFire}

```go
func (e Entity) IsOnFire() (bool, error)
```

IsOnFire reads `PIER_APROP_IS_ON_FIRE`: (G) `Actor::isOnFire`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInvisible` {#Entity.IsInvisible}

```go
func (e Entity) IsInvisible() (bool, error)
```

IsInvisible reads `PIER_APROP_IS_INVISIBLE`: (G) `Actor::isInvisible`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSneaking` {#Entity.IsSneaking}

```go
func (e Entity) IsSneaking() (bool, error)
```

IsSneaking reads `PIER_APROP_IS_SNEAKING`: (G) `Actor::isSneaking`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsBaby` {#Entity.IsBaby}

```go
func (e Entity) IsBaby() (bool, error)
```

IsBaby reads `PIER_APROP_IS_BABY`: (G) `Actor::isBaby`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsRiding` {#Entity.IsRiding}

```go
func (e Entity) IsRiding() (bool, error)
```

IsRiding reads `PIER_APROP_IS_RIDING`: (G) `Actor::isRiding`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsTame` {#Entity.IsTame}

```go
func (e Entity) IsTame() (bool, error)
```

IsTame reads `PIER_APROP_IS_TAME`: (G) `Actor::isTame`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Speed` {#Entity.Speed}

```go
func (e Entity) Speed() (float64, error)
```

Speed reads `PIER_APROP_SPEED`: (G) `Actor::getSpeedInMetersPerSecond`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.ViewX` {#Entity.ViewX}

```go
func (e Entity) ViewX() (float64, error)
```

ViewX reads `PIER_APROP_VIEW_X`: (G) `Actor::getViewVector()`.x

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.ViewY` {#Entity.ViewY}

```go
func (e Entity) ViewY() (float64, error)
```

ViewY reads `PIER_APROP_VIEW_Y`: (G) `Actor::getViewVector()`.y

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.ViewZ` {#Entity.ViewZ}

```go
func (e Entity) ViewZ() (float64, error)
```

ViewZ reads `PIER_APROP_VIEW_Z`: (G) `Actor::getViewVector()`.z

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.VelX` {#Entity.VelX}

```go
func (e Entity) VelX() (float64, error)
```

VelX reads `PIER_APROP_VEL_X`: (G) `Actor::getVelocity()`.x

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.VelY` {#Entity.VelY}

```go
func (e Entity) VelY() (float64, error)
```

VelY reads `PIER_APROP_VEL_Y`: (G) `Actor::getVelocity()`.y

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.VelZ` {#Entity.VelZ}

```go
func (e Entity) VelZ() (float64, error)
```

VelZ reads `PIER_APROP_VEL_Z`: (G) `Actor::getVelocity()`.z

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.HeadX` {#Entity.HeadX}

```go
func (e Entity) HeadX() (float64, error)
```

HeadX reads `PIER_APROP_HEAD_X`: (G) `Actor::getHeadPos()`.x

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.HeadY` {#Entity.HeadY}

```go
func (e Entity) HeadY() (float64, error)
```

HeadY reads `PIER_APROP_HEAD_Y`: (G) `Actor::getHeadPos()`.y

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.HeadZ` {#Entity.HeadZ}

```go
func (e Entity) HeadZ() (float64, error)
```

HeadZ reads `PIER_APROP_HEAD_Z`: (G) `Actor::getHeadPos()`.z

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.FeetX` {#Entity.FeetX}

```go
func (e Entity) FeetX() (float64, error)
```

FeetX reads `PIER_APROP_FEET_X`: (G) `Actor::getFeetPos()`.x

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.FeetY` {#Entity.FeetY}

```go
func (e Entity) FeetY() (float64, error)
```

FeetY reads `PIER_APROP_FEET_Y`: (G) `Actor::getFeetPos()`.y

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.FeetZ` {#Entity.FeetZ}

```go
func (e Entity) FeetZ() (float64, error)
```

FeetZ reads `PIER_APROP_FEET_Z`: (G) `Actor::getFeetPos()`.z

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.FallDistance` {#Entity.FallDistance}

```go
func (e Entity) FallDistance() (float64, error)
```

FallDistance reads `PIER_APROP_FALL_DISTANCE`: (G) `Actor::getFallDistance`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsPersistent` {#Entity.IsPersistent}

```go
func (e Entity) IsPersistent() (bool, error)
```

IsPersistent reads `PIER_APROP_IS_PERSISTENT`: (G) `Actor::isPersistent`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsLeashed` {#Entity.IsLeashed}

```go
func (e Entity) IsLeashed() (bool, error)
```

IsLeashed reads `PIER_APROP_IS_LEASHED`: (G) `Actor::isLeashed`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInvulnerable` {#Entity.IsInvulnerable}

```go
func (e Entity) IsInvulnerable() (bool, error)
```

IsInvulnerable reads `PIER_APROP_IS_INVULNERABLE`: (G) `Actor::isInvulnerable`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Variant` {#Entity.Variant}

```go
func (e Entity) Variant() (float64, error)
```

Variant reads `PIER_APROP_VARIANT`: (G) `Actor::getVariant`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.MarkVariant` {#Entity.MarkVariant}

```go
func (e Entity) MarkVariant() (float64, error)
```

MarkVariant reads `PIER_APROP_MARK_VARIANT`: (G) `Actor::getMarkVariant`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Scale` {#Entity.Scale}

```go
func (e Entity) Scale() (float64, error)
```

Scale reads `PIER_APROP_SCALE`: (G) `Actor::getScaleFactor`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Brightness` {#Entity.Brightness}

```go
func (e Entity) Brightness() (float64, error)
```

Brightness reads `PIER_APROP_BRIGHTNESS`: (G) `Actor::getBrightness`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Radius` {#Entity.Radius}

```go
func (e Entity) Radius() (float64, error)
```

Radius reads `PIER_APROP_RADIUS`: (G) `Actor::getRadius`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.HasTotem` {#Entity.HasTotem}

```go
func (e Entity) HasTotem() (bool, error)
```

HasTotem reads `PIER_APROP_HAS_TOTEM`: (G) `Actor::hasTotemEquipped`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInRain` {#Entity.IsInRain}

```go
func (e Entity) IsInRain() (bool, error)
```

IsInRain reads `PIER_APROP_IS_IN_RAIN`: (G) `Actor::isInRain`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInSnow` {#Entity.IsInSnow}

```go
func (e Entity) IsInSnow() (bool, error)
```

IsInSnow reads `PIER_APROP_IS_IN_SNOW`: (G) `Actor::isInSnow`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInThunderstorm` {#Entity.IsInThunderstorm}

```go
func (e Entity) IsInThunderstorm() (bool, error)
```

IsInThunderstorm reads `PIER_APROP_IS_IN_THUNDERSTORM`: (G) `Actor::isInThunderstorm`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsFrozen` {#Entity.IsFrozen}

```go
func (e Entity) IsFrozen() (bool, error)
```

IsFrozen reads `PIER_APROP_IS_FROZEN`: (G) `Actor::isFrozen`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsInLove` {#Entity.IsInLove}

```go
func (e Entity) IsInLove() (bool, error)
```

IsInLove reads `PIER_APROP_IS_IN_LOVE`: (G) `Actor::isInLove`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.DeathTime` {#Entity.DeathTime}

```go
func (e Entity) DeathTime() (float64, error)
```

DeathTime reads `PIER_APROP_DEATH_TIME`: (G) `Actor::getDeathTime`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.HasPassenger` {#Entity.HasPassenger}

```go
func (e Entity) HasPassenger() (bool, error)
```

HasPassenger reads `PIER_APROP_HAS_PASSENGER`: (G) `Actor::hasPassenger`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSprinting` {#Entity.IsSprinting}

```go
func (e Entity) IsSprinting() (bool, error)
```

IsSprinting reads `PIER_APROP_IS_SPRINTING`: `Actor::isSprinting`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSwimming` {#Entity.IsSwimming}

```go
func (e Entity) IsSwimming() (bool, error)
```

IsSwimming reads `PIER_APROP_IS_SWIMMING`: `Actor::isSwimming`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSleeping` {#Entity.IsSleeping}

```go
func (e Entity) IsSleeping() (bool, error)
```

IsSleeping reads `PIER_APROP_IS_SLEEPING`: `Actor::isSleeping`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSitting` {#Entity.IsSitting}

```go
func (e Entity) IsSitting() (bool, error)
```

IsSitting reads `PIER_APROP_IS_SITTING`: `Actor::isSitting`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsAngry` {#Entity.IsAngry}

```go
func (e Entity) IsAngry() (bool, error)
```

IsAngry reads `PIER_APROP_IS_ANGRY`: `Actor::isAngry`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.Strength` {#Entity.Strength}

```go
func (e Entity) Strength() (float64, error)
```

Strength reads `PIER_APROP_STRENGTH`: `Actor::getStrength`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsPlayer` {#Entity.IsPlayer}

```go
func (e Entity) IsPlayer() (bool, error)
```

IsPlayer reads `PIER_APROP_IS_PLAYER`: `Actor::isPlayer`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSimulatedPlayer` {#Entity.IsSimulatedPlayer}

```go
func (e Entity) IsSimulatedPlayer() (bool, error)
```

IsSimulatedPlayer reads `PIER_APROP_IS_SIMULATED_PLAYER`: `Actor::isSimulatedPlayer`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.EntityType` {#Entity.EntityType}

```go
func (e Entity) EntityType() (float64, error)
```

EntityType reads `PIER_APROP_ENTITY_TYPE`: `Actor::getEntityTypeId`, the bits of an entity entry of `registry_list`

- Return type: `(float64, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.CanFly` {#Entity.CanFly}

```go
func (e Entity) CanFly() (bool, error)
```

CanFly reads `PIER_APROP_CAN_FLY`: `Actor::canFly`

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.IsSurfaceMob` {#Entity.IsSurfaceMob}

```go
func (e Entity) IsSurfaceMob() (bool, error)
```

IsSurfaceMob reads `PIER_APROP_IS_SURFACE_MOB`: Surface classification recorded by the spawner.

- Return type: `(bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Entity.TypeName` {#Entity.TypeName}

```go
func (e Entity) TypeName() (string, error)
```

TypeName reads `PIER_ASTR_TYPE_NAME`: `Actor::getTypeName`

- Return type: `(string, error)`
- Slots: [`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.NameTag` {#Entity.NameTag}

```go
func (e Entity) NameTag() (string, error)
```

NameTag reads `PIER_ASTR_NAME_TAG`: `Actor::getNameTag`

- Return type: `(string, error)`
- Slots: [`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.ScoreTag` {#Entity.ScoreTag}

```go
func (e Entity) ScoreTag() (string, error)
```

ScoreTag reads `PIER_ASTR_SCORE_TAG`: Only actors with synchronized Score data.

- Return type: `(string, error)`
- Slots: [`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.FilteredName` {#Entity.FilteredName}

```go
func (e Entity) FilteredName() (string, error)
```

FilteredName reads `PIER_ASTR_FILTERED_NAME`: `Actor::getFilteredNameTag`

- Return type: `(string, error)`
- Slots: [`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.Tags` {#Entity.Tags}

```go
func (e Entity) Tags() (string, error)
```

Tags reads `PIER_ASTR_TAGS`: `Actor::getTags` as a JSON array of strings

- Return type: `(string, error)`
- Slots: [`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.OwnerId` {#Entity.OwnerId}

```go
func (e Entity) OwnerId() (string, error)
```

OwnerId reads `PIER_ASTR_OWNER_ID`: `Actor::getOwnerId` as a decimal actor id, -1 when it has none

- Return type: `(string, error)`
- Slots: [`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Entity.Kill` {#Entity.Kill}

```go
func (e Entity) Kill() error
```

Kill calls the `actor_kill` slot.

- Return type: `error`
- Slots: [`actor_kill`](../cpp/entity.md#actor_kill)

### `Entity.Despawn` {#Entity.Despawn}

```go
func (e Entity) Despawn() error
```

Despawn calls the `actor_despawn` slot.

- Return type: `error`
- Slots: [`actor_despawn`](../cpp/entity.md#actor_despawn)

### `Entity.Heal` {#Entity.Heal}

```go
func (e Entity) Heal(amount int32) error
```

Heal calls the `actor_heal` slot.

- Parameters:
    - amount : `int32`
- Return type: `error`
- Slots: [`actor_heal`](../cpp/entity.md#actor_heal)

### `Entity.SetOnFire` {#Entity.SetOnFire}

```go
func (e Entity) SetOnFire(seconds int32) error
```

SetOnFire calls the `actor_set_on_fire` slot.

- Parameters:
    - seconds : `int32`
- Return type: `error`
- Slots: [`actor_set_on_fire`](../cpp/entity.md#actor_set_on_fire)

### `Entity.Teleport` {#Entity.Teleport}

```go
func (e Entity) Teleport(dim int32, x float64, y float64, z float64) error
```

Teleport calls the `actor_teleport` slot.

- Parameters:
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `error`
- Slots: [`actor_teleport`](../cpp/entity.md#actor_teleport)

### `Entity.SetNameTag` {#Entity.SetNameTag}

```go
func (e Entity) SetNameTag(name string) error
```

SetNameTag calls the `actor_set_name_tag` slot.

- Parameters:
    - name : `string`
- Return type: `error`
- Slots: [`actor_set_name_tag`](../cpp/entity.md#actor_set_name_tag)

### `Entity.AddTag` {#Entity.AddTag}

```go
func (e Entity) AddTag(tag string) (string, error)
```

AddTag calls the `actor_add_tag` slot.

- Parameters:
    - tag : `string`
- Return type: `(string, error)`
- Slots: [`actor_add_tag`](../cpp/entity.md#actor_add_tag)

### `Entity.RemoveTag` {#Entity.RemoveTag}

```go
func (e Entity) RemoveTag(tag string) (string, error)
```

RemoveTag calls the `actor_remove_tag` slot.

- Parameters:
    - tag : `string`
- Return type: `(string, error)`
- Slots: [`actor_remove_tag`](../cpp/entity.md#actor_remove_tag)

### `Entity.HasTag` {#Entity.HasTag}

```go
func (e Entity) HasTag(tag string) (string, error)
```

HasTag calls the `actor_has_tag` slot.

- Parameters:
    - tag : `string`
- Return type: `(string, error)`
- Slots: [`actor_has_tag`](../cpp/entity.md#actor_has_tag)

### `Entity.AddEffect` {#Entity.AddEffect}

```go
func (e Entity) AddEffect(effect string, ticks int32, amplifier int32, visible bool) error
```

AddEffect calls the `actor_add_effect` slot.

- Parameters:
    - effect : `string`
    - ticks : `int32`
    - amplifier : `int32`
    - visible : `bool`
- Return type: `error`
- Slots: [`actor_add_effect`](../cpp/entity.md#actor_add_effect)

### `Entity.RemoveEffect` {#Entity.RemoveEffect}

```go
func (e Entity) RemoveEffect(effect string) error
```

RemoveEffect calls the `actor_remove_effect` slot.

- Parameters:
    - effect : `string`
- Return type: `error`
- Slots: [`actor_remove_effect`](../cpp/entity.md#actor_remove_effect)

### `Entity.ClearEffects` {#Entity.ClearEffects}

```go
func (e Entity) ClearEffects() error
```

ClearEffects calls the `actor_clear_effects` slot.

- Return type: `error`
- Slots: [`actor_clear_effects`](../cpp/entity.md#actor_clear_effects)

### `Entity.Hurt` {#Entity.Hurt}

```go
func (e Entity) Hurt(damage float32) error
```

Hurt calls the `actor_hurt` slot.

- Parameters:
    - damage : `float32`
- Return type: `error`
- Slots: [`actor_hurt`](../cpp/entity.md#actor_hurt)

### `Entity.AttributeGet` {#Entity.AttributeGet}

```go
func (e Entity) AttributeGet(name string) (string, error)
```

AttributeGet calls the `actor_attribute_get` slot.

- Parameters:
    - name : `string`
- Return type: `(string, error)`
- Slots: [`actor_attribute_get`](../cpp/entity.md#actor_attribute_get)

### `Entity.AttributeInfo` {#Entity.AttributeInfo}

```go
func (e Entity) AttributeInfo(name string) (string, error)
```

AttributeInfo calls the `actor_attribute_info` slot.

- Parameters:
    - name : `string`
- Return type: `(string, error)`
- Slots: [`actor_attribute_info`](../cpp/entity.md#actor_attribute_info)

### `Entity.SetVariant` {#Entity.SetVariant}

```go
func (e Entity) SetVariant(variant float64) error
```

SetVariant calls the `actor_set_variant` slot.

- Parameters:
    - variant : `float64`
- Return type: `error`
- Slots: [`actor_set_variant`](../cpp/entity.md#actor_set_variant)

### `Entity.SetMarkVariant` {#Entity.SetMarkVariant}

```go
func (e Entity) SetMarkVariant(variant float64) error
```

SetMarkVariant calls the `actor_set_mark_variant` slot.

- Parameters:
    - variant : `float64`
- Return type: `error`
- Slots: [`actor_set_mark_variant`](../cpp/entity.md#actor_set_mark_variant)

### `Entity.SetPersistent` {#Entity.SetPersistent}

```go
func (e Entity) SetPersistent() error
```

SetPersistent calls the `actor_set_persistent` slot.

- Return type: `error`
- Slots: [`actor_set_persistent`](../cpp/entity.md#actor_set_persistent)

### `Entity.SetLeashHolder` {#Entity.SetLeashHolder}

```go
func (e Entity) SetLeashHolder(holder ActorID) error
```

SetLeashHolder calls the `actor_set_leash_holder` slot.

- Parameters:
    - holder : `ActorID`
- Return type: `error`
- Slots: [`actor_set_leash_holder`](../cpp/entity.md#actor_set_leash_holder)

### `Entity.SetInvisible` {#Entity.SetInvisible}

```go
func (e Entity) SetInvisible(value bool) error
```

SetInvisible calls the `actor_set_invisible` slot.

- Parameters:
    - value : `bool`
- Return type: `error`
- Slots: [`actor_set_invisible`](../cpp/entity.md#actor_set_invisible)

### `Entity.SetSneaking` {#Entity.SetSneaking}

```go
func (e Entity) SetSneaking(value bool) error
```

SetSneaking calls the `actor_set_sneaking` slot.

- Parameters:
    - value : `bool`
- Return type: `error`
- Slots: [`actor_set_sneaking`](../cpp/entity.md#actor_set_sneaking)

### `Entity.SetNameTagVisible` {#Entity.SetNameTagVisible}

```go
func (e Entity) SetNameTagVisible(value bool) error
```

SetNameTagVisible calls the `actor_set_name_tag_visible` slot.

- Parameters:
    - value : `bool`
- Return type: `error`
- Slots: [`actor_set_name_tag_visible`](../cpp/entity.md#actor_set_name_tag_visible)

### `Entity.SetTarget` {#Entity.SetTarget}

```go
func (e Entity) SetTarget(target ActorID) error
```

SetTarget calls the `actor_set_target` slot.

- Parameters:
    - target : `ActorID`
- Return type: `error`
- Slots: [`actor_set_target`](../cpp/entity.md#actor_set_target)

### `Entity.SetOwner` {#Entity.SetOwner}

```go
func (e Entity) SetOwner(owner ActorID) error
```

SetOwner calls the `actor_set_owner` slot.

- Parameters:
    - owner : `ActorID`
- Return type: `error`
- Slots: [`actor_set_owner`](../cpp/entity.md#actor_set_owner)

### `Entity.Burn` {#Entity.Burn}

```go
func (e Entity) Burn(damage int32) error
```

Burn calls the `actor_burn` slot.

- Parameters:
    - damage : `int32`
- Return type: `error`
- Slots: [`actor_burn`](../cpp/entity.md#actor_burn)

### `Entity.StopFire` {#Entity.StopFire}

```go
func (e Entity) StopFire() error
```

StopFire calls the `actor_stop_fire` slot.

- Return type: `error`
- Slots: [`actor_stop_fire`](../cpp/entity.md#actor_stop_fire)

### `Entity.SetVelocity` {#Entity.SetVelocity}

```go
func (e Entity) SetVelocity(x float32, y float32, z float32) error
```

SetVelocity calls the `actor_set_velocity` slot.

- Parameters:
    - x : `float32`
    - y : `float32`
    - z : `float32`
- Return type: `error`
- Slots: [`actor_set_velocity`](../cpp/entity.md#actor_set_velocity)

### `Entity.ApplyImpulse` {#Entity.ApplyImpulse}

```go
func (e Entity) ApplyImpulse(x float32, y float32, z float32) error
```

ApplyImpulse calls the `actor_apply_impulse` slot.

- Parameters:
    - x : `float32`
    - y : `float32`
    - z : `float32`
- Return type: `error`
- Slots: [`actor_apply_impulse`](../cpp/entity.md#actor_apply_impulse)

### `Entity.SetScoreTag` {#Entity.SetScoreTag}

```go
func (e Entity) SetScoreTag(text string) error
```

SetScoreTag calls the `actor_set_score_tag` slot.

- Parameters:
    - text : `string`
- Return type: `error`
- Slots: [`actor_set_score_tag`](../cpp/entity.md#actor_set_score_tag)

### `Entity.SetSkinId` {#Entity.SetSkinId}

```go
func (e Entity) SetSkinId(skin int32) error
```

SetSkinId calls the `actor_set_skin_id` slot.

- Parameters:
    - skin : `int32`
- Return type: `error`
- Slots: [`actor_set_skin_id`](../cpp/entity.md#actor_set_skin_id)

### `Entity.SetStrength` {#Entity.SetStrength}

```go
func (e Entity) SetStrength(strength int32) error
```

SetStrength calls the `actor_set_strength` slot.

- Parameters:
    - strength : `int32`
- Return type: `error`
- Slots: [`actor_set_strength`](../cpp/entity.md#actor_set_strength)

### `Entity.RemoveAllPassengers` {#Entity.RemoveAllPassengers}

```go
func (e Entity) RemoveAllPassengers() error
```

RemoveAllPassengers calls the `actor_remove_all_passengers` slot.

- Return type: `error`
- Slots: [`actor_remove_all_passengers`](../cpp/entity.md#actor_remove_all_passengers)

### `Entity.ExecuteEvent` {#Entity.ExecuteEvent}

```go
func (e Entity) ExecuteEvent(event string) error
```

ExecuteEvent calls the `actor_execute_event` slot.

- Parameters:
    - event : `string`
- Return type: `error`
- Slots: [`actor_execute_event`](../cpp/entity.md#actor_execute_event)

### `Entity.SetSitting` {#Entity.SetSitting}

```go
func (e Entity) SetSitting(value bool) error
```

SetSitting calls the `actor_set_sitting` slot.

- Parameters:
    - value : `bool`
- Return type: `error`
- Slots: [`actor_set_sitting`](../cpp/entity.md#actor_set_sitting)

### `Entity.StartRiding` {#Entity.StartRiding}

```go
func (e Entity) StartRiding(vehicleId ActorID, force bool) error
```

StartRiding calls the `actor_start_riding` slot.

- Parameters:
    - vehicleId : `ActorID`
    - force : `bool`
- Return type: `error`
- Slots: [`actor_start_riding`](../cpp/entity.md#actor_start_riding)

### `Entity.AttributeSet` {#Entity.AttributeSet}

```go
func (e Entity) AttributeSet(name string, amount float32) error
```

AttributeSet calls the `actor_attribute_set` slot.

- Parameters:
    - name : `string`
    - amount : `float32`
- Return type: `error`
- Slots: [`actor_attribute_set`](../cpp/entity.md#actor_attribute_set)

### `Entity.AttributeSetMax` {#Entity.AttributeSetMax}

```go
func (e Entity) AttributeSetMax(name string, amount float32) error
```

AttributeSetMax calls the `actor_attribute_set_max` slot.

- Parameters:
    - name : `string`
    - amount : `float32`
- Return type: `error`
- Slots: [`actor_attribute_set_max`](../cpp/entity.md#actor_attribute_set_max)

### `Entity.AttributeSetDefault` {#Entity.AttributeSetDefault}

```go
func (e Entity) AttributeSetDefault(name string, amount float32) error
```

AttributeSetDefault calls the `actor_attribute_set_default` slot.

- Parameters:
    - name : `string`
    - amount : `float32`
- Return type: `error`
- Slots: [`actor_attribute_set_default`](../cpp/entity.md#actor_attribute_set_default)

### `Entity.AttributeList` {#Entity.AttributeList}

```go
func (e Entity) AttributeList() (string, error)
```

AttributeList calls the `actor_attribute_list` slot.

- Return type: `(string, error)`
- Slots: [`actor_attribute_list`](../cpp/entity.md#actor_attribute_list)

### `Entity.SetRotation` {#Entity.SetRotation}

```go
func (e Entity) SetRotation(pitch float64, yaw float64) error
```

SetRotation calls the `actor_set_rotation` slot.

- Parameters:
    - pitch : `float64`
    - yaw : `float64`
- Return type: `error`
- Slots: [`actor_set_rotation`](../cpp/entity.md#actor_set_rotation)

## `ActorInfo` {#ActorInfo}

```go
type ActorInfo struct {
    ID   ActorID
    Type string
}
```

ActorInfo is one actor of a dimension: its unique id and its type name.

## `AABB` {#AABB}

```go
type AABB struct{ Min, Max [3]float64 }
type AABB struct{ Min, Max [3]float64 }
```

AABB is the axis-aligned bounding box of an actor.

## `Effect` {#Effect}

```go
type Effect struct {
    ID        string
    Ticks     int32
    Amplifier int32
    Visible   bool
}
```

Effect is one status effect of an actor.

## `RayKind` {#RayKind}

```go
type RayKind int32
```

RayKind says what a ray trace hit.

| Name | Value | Description |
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

RayHit is the result of one ray trace.

## `ActorID` {#ActorID}

```go
type ActorID int64
```

ActorID is an actor's unique id, the `uid` of event payloads. 0 never resolves.

## `Equip*` {#Equip}

The equipment slots of EquippedItem and SetEquippedItem.

| Name | Value | Description |
|---|---|---|
| <span id="EquipMainHand"></span>`EquipMainHand` | `0` |  |
| <span id="EquipOffHand"></span>`EquipOffHand` | `1` |  |
| <span id="EquipHelmet"></span>`EquipHelmet` | `2` |  |
| <span id="EquipChestplate"></span>`EquipChestplate` | `3` |  |
| <span id="EquipLeggings"></span>`EquipLeggings` | `4` |  |
| <span id="EquipBoots"></span>`EquipBoots` | `5` |  |

## `AProp*` {#AProp}

| Name | Value | Description |
|---|---|---|
| <span id="APropPosX"></span>`APropPosX` | `0` | APropPosX is `PIER_APROP_POS_X`: (G) `Actor::getPosition()`.x (feet: getFeetPos for players; POS\_\* uses getPosition) |
| <span id="APropPosY"></span>`APropPosY` | `1` | APropPosY is `PIER_APROP_POS_Y`: (G) |
| <span id="APropPosZ"></span>`APropPosZ` | `2` | APropPosZ is `PIER_APROP_POS_Z`: (G) |
| <span id="APropRotPitch"></span>`APropRotPitch` | `3` | APropRotPitch is `PIER_APROP_ROT_PITCH`: (G) `Actor::getRotation()`.x |
| <span id="APropRotYaw"></span>`APropRotYaw` | `4` | APropRotYaw is `PIER_APROP_ROT_YAW`: (G) `Actor::getRotation()`.y |
| <span id="APropDimension"></span>`APropDimension` | `5` | APropDimension is `PIER_APROP_DIMENSION`: (G) `Actor::getDimensionId` |
| <span id="APropHealth"></span>`APropHealth` | `6` | APropHealth is `PIER_APROP_HEALTH`: (G) `Actor::getHealth`; heal/hurt via actions |
| <span id="APropMaxHealth"></span>`APropMaxHealth` | `7` | APropMaxHealth is `PIER_APROP_MAX_HEALTH`: (G) `Actor::getMaxHealth` |
| <span id="APropIsAlive"></span>`APropIsAlive` | `8` | APropIsAlive is `PIER_APROP_IS_ALIVE`: (G) `Actor::isAlive` |
| <span id="APropIsOnGround"></span>`APropIsOnGround` | `9` | APropIsOnGround is `PIER_APROP_IS_ON_GROUND`: (G) `Actor::isOnGround` |
| <span id="APropIsInWater"></span>`APropIsInWater` | `10` | APropIsInWater is `PIER_APROP_IS_IN_WATER`: (G) `Actor::isInWater` |
| <span id="APropIsInLava"></span>`APropIsInLava` | `11` | APropIsInLava is `PIER_APROP_IS_IN_LAVA`: (G) `Actor::isInLava` |
| <span id="APropIsOnFire"></span>`APropIsOnFire` | `12` | APropIsOnFire is `PIER_APROP_IS_ON_FIRE`: (G) `Actor::isOnFire` |
| <span id="APropIsInvisible"></span>`APropIsInvisible` | `13` | APropIsInvisible is `PIER_APROP_IS_INVISIBLE`: (G) `Actor::isInvisible` |
| <span id="APropIsSneaking"></span>`APropIsSneaking` | `14` | APropIsSneaking is `PIER_APROP_IS_SNEAKING`: (G) `Actor::isSneaking` |
| <span id="APropIsBaby"></span>`APropIsBaby` | `15` | APropIsBaby is `PIER_APROP_IS_BABY`: (G) `Actor::isBaby` |
| <span id="APropIsRiding"></span>`APropIsRiding` | `16` | APropIsRiding is `PIER_APROP_IS_RIDING`: (G) `Actor::isRiding` |
| <span id="APropIsTame"></span>`APropIsTame` | `17` | APropIsTame is `PIER_APROP_IS_TAME`: (G) `Actor::isTame` |
| <span id="APropSpeed"></span>`APropSpeed` | `18` | APropSpeed is `PIER_APROP_SPEED`: (G) `Actor::getSpeedInMetersPerSecond` |
| <span id="APropViewX"></span>`APropViewX` | `19` | APropViewX is `PIER_APROP_VIEW_X`: (G) `Actor::getViewVector()`.x |
| <span id="APropViewY"></span>`APropViewY` | `20` | APropViewY is `PIER_APROP_VIEW_Y`: (G) `Actor::getViewVector()`.y |
| <span id="APropViewZ"></span>`APropViewZ` | `21` | APropViewZ is `PIER_APROP_VIEW_Z`: (G) `Actor::getViewVector()`.z |
| <span id="APropVelX"></span>`APropVelX` | `22` | APropVelX is `PIER_APROP_VEL_X`: (G) `Actor::getVelocity()`.x |
| <span id="APropVelY"></span>`APropVelY` | `23` | APropVelY is `PIER_APROP_VEL_Y`: (G) `Actor::getVelocity()`.y |
| <span id="APropVelZ"></span>`APropVelZ` | `24` | APropVelZ is `PIER_APROP_VEL_Z`: (G) `Actor::getVelocity()`.z |
| <span id="APropHeadX"></span>`APropHeadX` | `25` | APropHeadX is `PIER_APROP_HEAD_X`: (G) `Actor::getHeadPos()`.x |
| <span id="APropHeadY"></span>`APropHeadY` | `26` | APropHeadY is `PIER_APROP_HEAD_Y`: (G) `Actor::getHeadPos()`.y |
| <span id="APropHeadZ"></span>`APropHeadZ` | `27` | APropHeadZ is `PIER_APROP_HEAD_Z`: (G) `Actor::getHeadPos()`.z |
| <span id="APropFeetX"></span>`APropFeetX` | `28` | APropFeetX is `PIER_APROP_FEET_X`: (G) `Actor::getFeetPos()`.x |
| <span id="APropFeetY"></span>`APropFeetY` | `29` | APropFeetY is `PIER_APROP_FEET_Y`: (G) `Actor::getFeetPos()`.y |
| <span id="APropFeetZ"></span>`APropFeetZ` | `30` | APropFeetZ is `PIER_APROP_FEET_Z`: (G) `Actor::getFeetPos()`.z |
| <span id="APropFallDistance"></span>`APropFallDistance` | `31` | APropFallDistance is `PIER_APROP_FALL_DISTANCE`: (G) `Actor::getFallDistance` |
| <span id="APropIsPersistent"></span>`APropIsPersistent` | `32` | APropIsPersistent is `PIER_APROP_IS_PERSISTENT`: (G) `Actor::isPersistent` |
| <span id="APropIsLeashed"></span>`APropIsLeashed` | `33` | APropIsLeashed is `PIER_APROP_IS_LEASHED`: (G) `Actor::isLeashed` |
| <span id="APropIsInvulnerable"></span>`APropIsInvulnerable` | `34` | APropIsInvulnerable is `PIER_APROP_IS_INVULNERABLE`: (G) `Actor::isInvulnerable` |
| <span id="APropVariant"></span>`APropVariant` | `35` | APropVariant is `PIER_APROP_VARIANT`: (G) `Actor::getVariant` |
| <span id="APropMarkVariant"></span>`APropMarkVariant` | `36` | APropMarkVariant is `PIER_APROP_MARK_VARIANT`: (G) `Actor::getMarkVariant` |
| <span id="APropScale"></span>`APropScale` | `37` | APropScale is `PIER_APROP_SCALE`: (G) `Actor::getScaleFactor` |
| <span id="APropBrightness"></span>`APropBrightness` | `38` | APropBrightness is `PIER_APROP_BRIGHTNESS`: (G) `Actor::getBrightness` |
| <span id="APropRadius"></span>`APropRadius` | `39` | APropRadius is `PIER_APROP_RADIUS`: (G) `Actor::getRadius` |
| <span id="APropHasTotem"></span>`APropHasTotem` | `40` | APropHasTotem is `PIER_APROP_HAS_TOTEM`: (G) `Actor::hasTotemEquipped` |
| <span id="APropIsInRain"></span>`APropIsInRain` | `41` | APropIsInRain is `PIER_APROP_IS_IN_RAIN`: (G) `Actor::isInRain` |
| <span id="APropIsInSnow"></span>`APropIsInSnow` | `42` | APropIsInSnow is `PIER_APROP_IS_IN_SNOW`: (G) `Actor::isInSnow` |
| <span id="APropIsInThunderstorm"></span>`APropIsInThunderstorm` | `43` | APropIsInThunderstorm is `PIER_APROP_IS_IN_THUNDERSTORM`: (G) `Actor::isInThunderstorm` |
| <span id="APropIsFrozen"></span>`APropIsFrozen` | `44` | APropIsFrozen is `PIER_APROP_IS_FROZEN`: (G) `Actor::isFrozen` |
| <span id="APropIsInLove"></span>`APropIsInLove` | `45` | APropIsInLove is `PIER_APROP_IS_IN_LOVE`: (G) `Actor::isInLove` |
| <span id="APropDeathTime"></span>`APropDeathTime` | `46` | APropDeathTime is `PIER_APROP_DEATH_TIME`: (G) `Actor::getDeathTime` |
| <span id="APropHasPassenger"></span>`APropHasPassenger` | `47` | APropHasPassenger is `PIER_APROP_HAS_PASSENGER`: (G) `Actor::hasPassenger` |
| <span id="APropIsSprinting"></span>`APropIsSprinting` | `48` | APropIsSprinting is `PIER_APROP_IS_SPRINTING`: `Actor::isSprinting` |
| <span id="APropIsSwimming"></span>`APropIsSwimming` | `49` | APropIsSwimming is `PIER_APROP_IS_SWIMMING`: `Actor::isSwimming` |
| <span id="APropIsSleeping"></span>`APropIsSleeping` | `50` | APropIsSleeping is `PIER_APROP_IS_SLEEPING`: `Actor::isSleeping` |
| <span id="APropIsSitting"></span>`APropIsSitting` | `51` | APropIsSitting is `PIER_APROP_IS_SITTING`: `Actor::isSitting` |
| <span id="APropIsAngry"></span>`APropIsAngry` | `52` | APropIsAngry is `PIER_APROP_IS_ANGRY`: `Actor::isAngry` |
| <span id="APropStrength"></span>`APropStrength` | `53` | APropStrength is `PIER_APROP_STRENGTH`: `Actor::getStrength` |
| <span id="APropIsPlayer"></span>`APropIsPlayer` | `54` | APropIsPlayer is `PIER_APROP_IS_PLAYER`: `Actor::isPlayer` |
| <span id="APropIsSimulatedPlayer"></span>`APropIsSimulatedPlayer` | `55` | APropIsSimulatedPlayer is `PIER_APROP_IS_SIMULATED_PLAYER`: `Actor::isSimulatedPlayer` |
| <span id="APropEntityType"></span>`APropEntityType` | `56` | APropEntityType is `PIER_APROP_ENTITY_TYPE`: `Actor::getEntityTypeId`, the bits of an entity entry of `registry_list` |
| <span id="APropCanFly"></span>`APropCanFly` | `57` | APropCanFly is `PIER_APROP_CAN_FLY`: `Actor::canFly` |
| <span id="APropIsSurfaceMob"></span>`APropIsSurfaceMob` | `58` | APropIsSurfaceMob is `PIER_APROP_IS_SURFACE_MOB`: Surface classification recorded by the spawner. |

## `AStr*` {#AStr}

| Name | Value | Description |
|---|---|---|
| <span id="AStrTypeName"></span>`AStrTypeName` | `0` | AStrTypeName is `PIER_ASTR_TYPE_NAME`: `Actor::getTypeName` |
| <span id="AStrNameTag"></span>`AStrNameTag` | `1` | AStrNameTag is `PIER_ASTR_NAME_TAG`: `Actor::getNameTag` |
| <span id="AStrScoreTag"></span>`AStrScoreTag` | `2` | AStrScoreTag is `PIER_ASTR_SCORE_TAG`: Only actors with synchronized Score data. |
| <span id="AStrFilteredName"></span>`AStrFilteredName` | `3` | AStrFilteredName is `PIER_ASTR_FILTERED_NAME`: `Actor::getFilteredNameTag` |
| <span id="AStrTags"></span>`AStrTags` | `4` | AStrTags is `PIER_ASTR_TAGS`: `Actor::getTags` as a JSON array of strings |
| <span id="AStrOwnerId"></span>`AStrOwnerId` | `5` | AStrOwnerId is `PIER_ASTR_OWNER_ID`: `Actor::getOwnerId` as a decimal actor id, -1 when it has none |
