# levilamina::data::types · 通用类型

各个领域共用的值类型。

只有不带行为的东西放在这里：坐标、枚举和位标志。它们不碰 `PierApi`，所以各个领域的模块可以共用它们，而不用互相依赖。

**枚举带有 `from_i32`，并返回 `Option`**

宿主可能比模组新，报告一个这一侧不认识的值（契约 §2.2）。`from_i32` 返回 `None` 表示宿主报告了一个不认识的值，这和值为 0 是两回事（§5.2）。反方向用 `as_i32`，那里不会出现未知的值。

## `Bounds` {#Bounds}

```rust
pub struct Bounds {
    /// Lowest block coordinate on each axis; this corner is included.
    pub min: PositionI32,
    /// Highest block coordinate on each axis; this corner is included.
    pub max: PositionI32,
}
```

一个闭区间的长方体，两个角都包含在内。

- 实现的 trait：`serde::Deserialize`、`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `Bounds::new` {#Bounds.new}

```rust
pub fn new(a: PositionI32, b: PositionI32) -> Bounds
```

用任意两个角构造一个长方体，每个轴分别取较小值和较大值，调用方不需要先排序。

- 参数：
    - a : `PositionI32`
    - b : `PositionI32`
- 返回值类型：`Bounds`

### `Bounds::size` {#Bounds.size}

```rust
pub fn size(&self) -> (u64, u64, u64)
```

每个轴上的格子数。区间是闭的，所以是 max - min + 1。

- 返回值类型：`(u64, u64, u64)`

### `Bounds::volume` {#Bounds.volume}

```rust
pub fn volume(&self) -> u64
```

总格子数。用 `u64`，因为一个跨越整个维度的选区很容易超出 `u32`。

- 返回值类型：`u64`

### `Bounds::contains` {#Bounds.contains}

```rust
pub fn contains(&self, p: PositionI32) -> bool
```

判断闭合边界框是否包含指定的方块坐标，边界本身也计入。

- 参数：
    - p : `PositionI32`
- 返回值类型：`bool`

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

引擎射线检测的结果：方块、实体或未命中。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`

### `RayHit::block_pos` {#RayHit.block_pos}

```rust
pub fn block_pos(&self) -> Option<PositionI32>
```

返回射线命中的方块坐标。命中实体或未命中时返回 `None`。

- 返回值类型：`Option<PositionI32>`

### `RayHit::entity_id` {#RayHit.entity_id}

```rust
pub fn entity_id(&self) -> Option<i64>
```

返回射线命中的实体标识符。命中方块或未命中时返回 `None`。

- 返回值类型：`Option<i64>`

### `RayHit::is_none` {#RayHit.is_none}

```rust
pub fn is_none(&self) -> bool
```

判断射线是否结束且没有命中实体或方块。

- 返回值类型：`bool`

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

游戏模式。取值属于 ABI，经 `player_set_gamemode` 传递。

注意 `Spectator` 是 6，不是 3：中间的值在引擎里有别的含义，按顺序猜一个值，会在没有任何报错的情况下把玩家设成另一种模式。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `GameMode::from_i32` {#GameMode.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<GameMode>
```

将宿主 ABI 值转换为已知游戏模式。无法识别时返回 `None`。

- 参数：
    - v : `i32`
- 返回值类型：`Option<GameMode>`

### `GameMode::as_i32` {#GameMode.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主 ABI 使用的数值。

- 返回值类型：`i32`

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

玩家的权限等级，经 `PIER_PACT_SET_PERMISSION_LEVEL` 和 `PIER_PPROP_PERMISSION_LEVEL` 传递。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `PlayerPermission::from_i32` {#PlayerPermission.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<PlayerPermission>
```

将宿主 ABI 值转换为已知权限等级。无法识别时返回 `None`。

- 参数：
    - v : `i32`
- 返回值类型：`Option<PlayerPermission>`

### `PlayerPermission::as_i32` {#PlayerPermission.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主 ABI 使用的数值。

- 返回值类型：`i32`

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

天气。`set_weather` 的三种状态。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `Weather::from_i32` {#Weather.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<Weather>
```

将宿主 ABI 值转换为已知天气状态。无法识别时返回 `None`。

- 参数：
    - v : `i32`
- 返回值类型：`Option<Weather>`

### `Weather::as_i32` {#Weather.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主 ABI 使用的数值。

- 返回值类型：`i32`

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

难度。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `Difficulty::from_i32` {#Difficulty.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<Difficulty>
```

将宿主 ABI 值转换为已知难度。无法识别时返回 `None`。

- 参数：
    - v : `i32`
- 返回值类型：`Option<Difficulty>`

### `Difficulty::as_i32` {#Difficulty.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主 ABI 使用的数值。

- 返回值类型：`i32`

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

`player_send_title` 用的 `SetTitlePacketPayload::TitleType`。

6 到 8 的三种 TextObject 变体需要 `ResolvedTextObject`，宿主会明确拒绝，所以这里根本不提供它们。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `TitleKind::as_i32` {#TitleKind.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主 ABI 使用的数值。

- 返回值类型：`i32`

### `TitleKind::uses_text` {#TitleKind.uses_text}

```rust
pub fn uses_text(self) -> bool
```

判断此标题类型是否使用传入的 `text`。宿主处理 Clear、Reset 和 Times 时会忽略该参数。

- 返回值类型：`bool`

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

装备槽位。`actor_get_equipped_item` 和 `player_get_equipment` 用的编号。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `EquipSlot::from_i32` {#EquipSlot.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<EquipSlot>
```

将宿主 ABI 值转换为装备槽。无法识别时返回 `None`。

- 参数：
    - v : `i32`
- 返回值类型：`Option<EquipSlot>`

### `EquipSlot::as_i32` {#EquipSlot.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主 ABI 使用的数值。

- 返回值类型：`i32`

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

玩家能力位。对应 `PIER_PACT_SET_ABILITY` 和 `PIER_PACT_CAN_USE_ABILITY` 的索引。

三个带 `Speed` 的能力使用浮点值，其余使用布尔值。传入错误类型不会返回错误，只会被按另一种含义解释；因此 [`Ability::is_float`](types.md#Ability.is_float) 会检查类型，而 [`crate::game::player::Player::set_ability`](player.md#Player.set_ability) 会据此校验。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `Ability::is_float` {#Ability.is_float}

```rust
pub fn is_float(self) -> bool
```

判断此能力是否使用浮点值存储。其余能力使用布尔值。

- 返回值类型：`bool`

### `Ability::as_i32` {#Ability.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主 ABI 使用的数值。

- 返回值类型：`i32`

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

`player_send_message_typed` 用的 `TextPacketType`。

超出范围的值，宿主会按 `Raw` 处理，所以这里不需要兜底的分支。带作者或参数的变体，即 Chat、Whisper 和 Translate，在 ABI 上只接收一个消息体字符串，作者字段到达客户端时是空的。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `MessageType::as_i32` {#MessageType.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主 ABI 使用的数值。

- 返回值类型：`i32`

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

标题的三个时长，单位是刻。

三个要么一起给，要么都不给：只指定一部分的组合会被宿主拒绝，它不替调用方猜剩下的值，因为一半的时长没有合理的默认值。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`、`Default`

### `TitleTimes::new` {#TitleTimes.new}

```rust
pub const fn new(fade_in: i32, stay: i32, fade_out: i32) -> TitleTimes
```

创建以游戏刻计量的完整标题时间设置。

- 参数：
    - fade_in : `i32`
    - stay : `i32`
    - fade_out : `i32`
- 返回值类型：`TitleTimes`

## `BlockUpdate` {#BlockUpdate}

```rust
pub struct BlockUpdate(pub i32);
```

告诉引擎一次方块写入之后需要做哪些后续工作。

`NONE` 最快，但客户端不知道方块变了，所以批量填充之后必须重新同步，否则玩家会一直看到旧的世界，直到那个区块被重新发送。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`、`Default`

### `BlockUpdate::bits` {#BlockUpdate.bits}

```rust
pub fn bits(self) -> i32
```

返回传给宿主的原始更新标志位。

- 返回值类型：`i32`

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

玩家自己的一组输入，服务器可以锁住它，见 [`crate::game::player::Player::set_input_lock`](player.md#Player.set_input_lock)。对应引擎的 `ClientInputLockCategory`。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`、`Hash`

### `InputGroup::as_i32` {#InputGroup.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主 ABI 使用的数值。

- 返回值类型：`i32`

## `AbilityValue` {#AbilityValue}

```rust
pub trait AbilityValue: Copy { /* ... */ }
```

能力位可以取的值。有布尔和浮点两类，由 [`Ability::is_float`](types.md#Ability.is_float) 决定用哪一类。

### `AbilityValue::as_f64` {#AbilityValue.as_f64}

```rust
fn as_f64(self) -> f64
```

将值转换为通过 ABI 传递的浮点表示。

- 返回值类型：`f64`

## `PositionI32` {#PositionI32}

```rust
pub type PositionI32 = (i32, i32, i32);
```

世界空间中的整数方块坐标 `(x, y, z)`。

## `PositionF64` {#PositionF64}

```rust
pub type PositionF64 = (f64, f64, f64);
```

世界空间中的精确坐标 `(x, y, z)`，以方块为单位。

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

本地时间，取自 `PIER_SYS_LOCAL_TIME`。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`、`Default`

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

实体的一个属性，即 `Entity::attribute_info` 读到的内容。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`
