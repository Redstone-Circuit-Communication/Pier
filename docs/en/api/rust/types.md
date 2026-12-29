# levilamina::data::types

The value types every domain shares.

Only things without behavior belong here: coordinates, enums and bit flags. They touch
no `PierApi`, so domain modules can share them without depending on one another.

**Enums carry `from_i32` and return an `Option`**

The host may be newer than the mod and report a value this side does not recognize
(contract §2.2). A `None` from `from_i32` means the host reported an unrecognized
value and stays apart from the value being 0 (§5.2). The other direction uses `as_i32`,
where no unknown value can arise.

## `Bounds` {#Bounds}

```rust
pub struct Bounds {
    /// Lowest block coordinate on each axis; this corner is included.
    pub min: PositionI32,
    /// Highest block coordinate on each axis; this corner is included.
    pub max: PositionI32,
}
```

A closed box, with both corners included.

- Implements: `serde::Deserialize`, `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `Bounds::new` {#Bounds.new}

```rust
pub fn new(a: PositionI32, b: PositionI32) -> Bounds
```

Builds a box from any two corners, taking the smaller and larger per axis, so a caller
need not sort them first.

- Parameters:
    - a : `PositionI32`
    - b : `PositionI32`
- Return type: `Bounds`

### `Bounds::size` {#Bounds.size}

```rust
pub fn size(&self) -> (u64, u64, u64)
```

The cell count per axis. The interval is closed, so it is max - min + 1.

- Return type: `(u64, u64, u64)`

### `Bounds::volume` {#Bounds.volume}

```rust
pub fn volume(&self) -> u64
```

The total cell count. A `u64` is used because a selection spanning a dimension easily
overflows a `u32`.

- Return type: `u64`

### `Bounds::contains` {#Bounds.contains}

```rust
pub fn contains(&self, p: PositionI32) -> bool
```

Returns whether the closed box contains the given block coordinate.

- Parameters:
    - p : `PositionI32`
- Return type: `bool`

## `RayHit` {#RayHit}

```rust
pub enum RayHit {
        /// It hit an actor.
        Entity {
            /// Persistent actor unique ID, suitable for `Entity::from_id`.
            id: i64,
            /// Exact hit position in world coordinates.
            pos: PositionF64,
        },
        /// It hit a block. `facing` is the face hit and `block` is the block cell coordinate.
        Block {
            /// Block-cell coordinate of the hit.
            block: PositionI32,
            /// Engine face index of the side that was hit.
            facing: i32,
            /// Runtime block name, such as `minecraft:stone`.
            name: String,
            /// Exact hit position in world coordinates.
            pos: PositionF64,
        },
        /// Nothing was within range. This is not an error and stays apart from the question being
        /// unanswerable (contract §5.2).
        None,
}
```

A block, actor, or miss reported by an engine ray trace.

- Implements: `Debug`, `Clone`, `PartialEq`

### `RayHit::block_pos` {#RayHit.block_pos}

```rust
pub fn block_pos(&self) -> Option<PositionI32>
```

Returns the hit block coordinate, or `None` for an entity hit or a miss.

- Return type: `Option<PositionI32>`

### `RayHit::entity_id` {#RayHit.entity_id}

```rust
pub fn entity_id(&self) -> Option<i64>
```

Returns the hit actor identifier, or `None` for a block hit or a miss.

- Return type: `Option<i64>`

### `RayHit::is_none` {#RayHit.is_none}

```rust
pub fn is_none(&self) -> bool
```

Returns whether the ray completed without hitting an actor or block.

- Return type: `bool`

## `GameMode` {#GameMode}

```rust
pub enum GameMode {
        /// Standard survival play with health and hunger rules.
        Survival = 0,
        /// Creative play with the engine's creative-mode rules.
        Creative = 1,
        /// Adventure play, where block interaction follows item restrictions.
        Adventure = 2,
        /// Spectator play; the host ABI value is `6`, not the next enum index.
        Spectator = 6,
}
```

The game mode. The values are part of the ABI, through `player_set_gamemode`.

Note that `Spectator` is 6 and not 3: the values in between mean other things in the
engine, and guessing one from the order sets the player to a different mode without an
error.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `GameMode::from_i32` {#GameMode.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<GameMode>
```

Converts a host ABI value to a known game mode.

Returns `None` when the value is not recognized.

- Parameters:
    - v : `i32`
- Return type: `Option<GameMode>`

### `GameMode::as_i32` {#GameMode.as_i32}

```rust
pub fn as_i32(self) -> i32
```

Returns the numeric value expected by the host ABI.

- Return type: `i32`

## `PlayerPermission` {#PlayerPermission}

```rust
pub enum PlayerPermission {
        /// A visitor with the most limited player permissions.
        Visitor = 0,
        /// A regular member of the world.
        Member = 1,
        /// An operator with elevated permissions.
        Operator = 2,
        /// In the engine this means customized per item and is not a level above Operator.
        Custom = 3,
}
```

The player permission level, through `PIER_PACT_SET_PERMISSION_LEVEL` and
`PIER_PPROP_PERMISSION_LEVEL`.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `PlayerPermission::from_i32` {#PlayerPermission.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<PlayerPermission>
```

Converts a host ABI value to a known permission level.

Returns `None` when the value is not recognized.

- Parameters:
    - v : `i32`
- Return type: `Option<PlayerPermission>`

### `PlayerPermission::as_i32` {#PlayerPermission.as_i32}

```rust
pub fn as_i32(self) -> i32
```

Returns the numeric value expected by the host ABI.

- Return type: `i32`

## `Weather` {#Weather}

```rust
pub enum Weather {
        /// Clear weather.
        Clear = 0,
        /// Rain without a thunderstorm.
        Rain = 1,
        /// A thunderstorm with rain and lightning.
        Thunder = 2,
}
```

The weather. The three states of `set_weather`.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `Weather::from_i32` {#Weather.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<Weather>
```

Converts a host ABI value to a known weather state.

Returns `None` when the value is not recognized.

- Parameters:
    - v : `i32`
- Return type: `Option<Weather>`

### `Weather::as_i32` {#Weather.as_i32}

```rust
pub fn as_i32(self) -> i32
```

Returns the numeric value expected by the host ABI.

- Return type: `i32`

## `Difficulty` {#Difficulty}

```rust
pub enum Difficulty {
        /// Peaceful difficulty.
        Peaceful = 0,
        /// Easy difficulty.
        Easy = 1,
        /// Normal difficulty.
        Normal = 2,
        /// Hard difficulty.
        Hard = 3,
}
```

The difficulty.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `Difficulty::from_i32` {#Difficulty.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<Difficulty>
```

Converts a host ABI value to a known difficulty.

Returns `None` when the value is not recognized.

- Parameters:
    - v : `i32`
- Return type: `Option<Difficulty>`

### `Difficulty::as_i32` {#Difficulty.as_i32}

```rust
pub fn as_i32(self) -> i32
```

Returns the numeric value expected by the host ABI.

- Return type: `i32`

## `TitleKind` {#TitleKind}

```rust
pub enum TitleKind {
        /// Clears the currently displayed title and subtitle.
        Clear = 0,
        /// Resets title display state to the client defaults.
        Reset = 1,
        /// Displays the main title.
        Title = 2,
        /// Displays a subtitle below the main title.
        Subtitle = 3,
        /// Displays text in the action bar.
        Actionbar = 4,
        /// Updates title timing without displaying text.
        Times = 5,
}
```

The `SetTitlePacketPayload::TitleType` of `player_send_title`.

The three TextObject variants at 6 through 8 need a `ResolvedTextObject`, which the
host refuses explicitly, so they are not offered here at all.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `TitleKind::as_i32` {#TitleKind.as_i32}

```rust
pub fn as_i32(self) -> i32
```

Returns the numeric value expected by the host ABI.

- Return type: `i32`

### `TitleKind::uses_text` {#TitleKind.uses_text}

```rust
pub fn uses_text(self) -> bool
```

The host does not read the `text` argument of Clear, Reset and Times.
Returns whether this title kind uses the supplied text argument.

- Return type: `bool`

## `EquipSlot` {#EquipSlot}

```rust
pub enum EquipSlot {
        /// The item held in the main hand.
        MainHand = 0,
        /// The item held in the off hand.
        OffHand = 1,
        /// The helmet armor slot.
        Helmet = 2,
        /// The chestplate armor slot.
        Chestplate = 3,
        /// The leggings armor slot.
        Leggings = 4,
        /// The boots armor slot.
        Boots = 5,
}
```

An equipment slot. The numbering `actor_get_equipped_item` and `player_get_equipment`
use.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `EquipSlot::from_i32` {#EquipSlot.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<EquipSlot>
```

Converts a host ABI value to an equipment slot.

Returns `None` when the value is not recognized.

- Parameters:
    - v : `i32`
- Return type: `Option<EquipSlot>`

### `EquipSlot::as_i32` {#EquipSlot.as_i32}

```rust
pub fn as_i32(self) -> i32
```

Returns the numeric value expected by the host ABI.

- Return type: `i32`

## `Ability` {#Ability}

```rust
pub enum Ability {
        /// May place blocks.
        Build = 0,
        /// May break blocks.
        Mine = 1,
        /// May use doors, switches, and similar controls.
        DoorsAndSwitches = 2,
        /// May open containers.
        OpenContainers = 3,
        /// May attack other players.
        AttackPlayers = 4,
        /// May attack non-player actors.
        AttackMobs = 5,
        /// Has operator-level privileges.
        Operator = 6,
        /// May use teleportation.
        Teleport = 7,
        /// Does not take damage.
        Invulnerable = 8,
        /// Is currently flying.
        Flying = 9,
        /// Is allowed to start flying.
        MayFly = 10,
        /// May use instant building behavior.
        Instabuild = 11,
        /// May summon lightning.
        Lightning = 12,
        /// The flying speed multiplier; this is a floating-point ability.
        FlySpeed = 13,
        /// The walking speed multiplier; this is a floating-point ability.
        WalkSpeed = 14,
        /// Cannot send chat messages.
        Muted = 15,
        /// Has world-builder privileges.
        WorldBuilder = 16,
        /// May move through blocks.
        NoClip = 17,
        /// Has privileged-builder capabilities.
        PrivilegedBuilder = 18,
        /// The vertical flying speed multiplier; this is a floating-point ability.
        VerticalFlySpeed = 19,
}
```

A player ability bit. The index of `PIER_PACT_SET_ABILITY` and
`PIER_PACT_CAN_USE_ABILITY`.

The three carrying `Speed` are floating-point abilities and the rest are boolean.
Passing the wrong type raises no error and only has the value interpreted differently,
which is why [`Ability::is_float`](types.md#Ability.is_float) exists and
[`crate::game::player::Player::set_ability`](player.md#Player.set_ability) checks against it.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `Ability::is_float` {#Ability.is_float}

```rust
pub fn is_float(self) -> bool
```

Returns whether this ability stores a floating-point value instead of a boolean.

- Return type: `bool`

### `Ability::as_i32` {#Ability.as_i32}

```rust
pub fn as_i32(self) -> i32
```

Returns the numeric value expected by the host ABI.

- Return type: `i32`

## `MessageType` {#MessageType}

```rust
pub enum MessageType {
        /// A plain message without chat formatting.
        Raw = 0,
        /// A player chat message.
        Chat = 1,
        /// A message interpreted by the client as a translation key.
        Translate = 2,
        /// A short popup message.
        Popup = 3,
        /// A popup displayed in the jukebox notification area.
        JukeboxPopup = 4,
        /// A small tip message displayed on screen.
        Tip = 5,
        /// A system-generated message.
        SystemMessage = 6,
        /// A whisper-style chat message.
        Whisper = 7,
        /// An announcement-style chat message.
        Announcement = 8,
        /// A whisper whose body is represented by a text object.
        TextObjectWhisper = 9,
        /// A message whose body is represented by a text object.
        TextObject = 10,
        /// An announcement whose body is represented by a text object.
        TextObjectAnnouncement = 11,
}
```

The `TextPacketType` of `player_send_message_typed`.

The host falls back to `Raw` on an out-of-range value, so no fallback branch is needed
here. The variants carrying an author or parameters, Chat, Whisper and Translate, take
a single body string on the ABI, and the author field reaches the client empty.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `MessageType::as_i32` {#MessageType.as_i32}

```rust
pub fn as_i32(self) -> i32
```

Returns the numeric value expected by the host ABI.

- Return type: `i32`

## `TitleTimes` {#TitleTimes}

```rust
pub struct TitleTimes {
    /// Ticks the title takes to fade in.
    pub fade_in: i32,
    /// Ticks the title remains fully visible.
    pub stay: i32,
    /// Ticks the title takes to fade out.
    pub fade_out: i32,
}
```

The three title durations, in ticks.

All three are given together or not at all: the host refuses a half-specified
combination rather than guessing the rest for the caller, since half a set of durations
has no sensible default.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`, `Default`

### `TitleTimes::new` {#TitleTimes.new}

```rust
pub const fn new(fade_in: i32, stay: i32, fade_out: i32) -> TitleTimes
```

Creates a complete set of title timings, measured in game ticks.

- Parameters:
    - fade_in : `i32`
    - stay : `i32`
    - fade_out : `i32`
- Return type: `TitleTimes`

## `BlockUpdate` {#BlockUpdate}

```rust
pub struct BlockUpdate(pub i32);
```

Tells the engine which follow-up work a block write needs.

`NONE` is fastest and leaves the client unaware that the block changed, so a bulk fill
has to resynchronize afterwards, otherwise the player keeps seeing the old world until
that chunk is resent.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`, `Default`

### `BlockUpdate::bits` {#BlockUpdate.bits}

```rust
pub fn bits(self) -> i32
```

Returns the raw update flags passed to the host.

- Return type: `i32`

## `InputGroup` {#InputGroup}

```rust
pub enum InputGroup {
        /// Turning the camera.
        Camera = 1,
        /// Every movement: lateral movement, sneaking, jumping, mounting and dismounting.
        Movement = 2,
        /// Walking in any direction, and the joystick.
        LateralMovement = 4,
        /// Sneaking, and flying down.
        Sneak = 5,
        /// Jumping, and flying up.
        Jump = 6,
        /// Getting onto an entity.
        Mount = 7,
        /// Getting off an entity.
        Dismount = 8,
        /// Walking forward.
        MoveForward = 9,
        /// Walking backward.
        MoveBackward = 10,
        /// Walking left.
        MoveLeft = 11,
        /// Walking right.
        MoveRight = 12,
}
```

A group of a player's own inputs, which the server can lock: see
[`crate::game::player::Player::set_input_lock`](player.md#Player.set_input_lock). The engine's `ClientInputLockCategory`.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`, `Hash`

### `InputGroup::as_i32` {#InputGroup.as_i32}

```rust
pub fn as_i32(self) -> i32
```

Returns the numeric value expected by the host ABI.

- Return type: `i32`

## `AbilityValue` {#AbilityValue}

```rust
pub trait AbilityValue: Copy { /* ... */ }
```

The value an ability bit can take. There is a boolean family and a floating-point
family, and [`Ability::is_float`](types.md#Ability.is_float) decides which applies.

### `AbilityValue::as_f64` {#AbilityValue.as_f64}

```rust
fn as_f64(self) -> f64
```

Converts the value to the floating-point representation passed through the ABI.

- Return type: `f64`

## `PositionI32` {#PositionI32}

```rust
pub type PositionI32 = (i32, i32, i32);
```

A block-cell coordinate as `(x, y, z)`, in world space.

## `PositionF64` {#PositionF64}

```rust
pub type PositionF64 = (f64, f64, f64);
```

An exact world-space coordinate as `(x, y, z)`, measured in blocks.

## `LocalTime` {#LocalTime}

```rust
pub struct LocalTime {
    /// Calendar year in local time.
    pub year: i32,
    /// Month of the year, as reported by the host.
    pub month: i32,
    /// Day of the month, as reported by the host.
    pub day: i32,
    /// Hour of the day in local time.
    pub hour: i32,
    /// Minute within the hour.
    pub minute: i32,
    /// Second within the minute.
    pub second: i32,
    /// Millisecond within the second.
    pub ms: i32,
}
```

The local time, from `PIER_SYS_LOCAL_TIME`.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`, `Default`

## `AttributeValue` {#AttributeValue}

```rust
pub struct AttributeValue {
    /// Current value of the attribute.
    pub current: f64,
    /// Lowest allowed value.
    pub min: f64,
    /// Highest allowed value.
    pub max: f64,
    /// Default value used when the attribute is reset.
    pub default: f64,
}
```

One attribute of an entity as `Entity::attribute_info` reads it.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`
