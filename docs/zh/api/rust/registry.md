# levilamina::game::registry · 注册表

引擎自己的注册表：正在运行的游戏里的每一种方块、每一种物品、每一种实体和每一条命令，连同按规则从中挑选时需要的信息。

发放「一个随机方块」或者「一个随机稀有物品」的模组，不应该自己维护一份名字列表：游戏里的东西比任何这样的列表都多，而且每个版本都会让列表过时。改为读取这些注册表，按规则（实心的、不是技术性方块、某个稀有度）来挑。比 `registry_list` 槽位旧的宿主会返回错误，永远不会返回一个看起来像是游戏没有任何内容的空列表。

## 函数 {#functions}

### `game::registry::blocks` {#fn.blocks}

```rust
pub fn blocks() -> Result<Vec<BlockType>>
```

所有方块类型。

- 返回值类型：`Result<Vec<BlockType>>`
- 对应槽位：[`registry_list`](../cpp/registry.md#registry_list)

### `game::registry::items` {#fn.items}

```rust
pub fn items() -> Result<Vec<ItemType>>
```

所有物品，每种以它完整的名字出现一次。

- 返回值类型：`Result<Vec<ItemType>>`
- 对应槽位：[`registry_list`](../cpp/registry.md#registry_list)

### `game::registry::entities` {#fn.entities}

```rust
pub fn entities() -> Result<Vec<EntityType>>
```

关卡知道的所有实体。

- 返回值类型：`Result<Vec<EntityType>>`
- 对应槽位：[`registry_list`](../cpp/registry.md#registry_list)

### `game::registry::commands` {#fn.commands}

```rust
pub fn commands() -> Result<Vec<CommandType>>
```

引擎注册表里的每一条命令，不论是哪个模组注册的。服务器建好注册表之前它并不存在，这时调用会返回错误。

- 返回值类型：`Result<Vec<CommandType>>`
- 对应槽位：[`registry_list`](../cpp/registry.md#registry_list)

## `EntityType` {#EntityType}

```rust
pub struct EntityType {
    /// Namespaced entity identifier, such as `minecraft:zombie`.
    pub name: String,
    #[serde(default)]
    /// Whether the creative inventory has a spawn egg for this entity.
    pub spawn_egg: bool,
    #[serde(default)]
    /// Whether the engine permits this entity to be summoned.
    pub summonable: bool,
    /// An experiment has to be on for it to exist.
    #[serde(default)]
    pub experimental: bool,
    /// The engine's actor type number; see [`EntityType::is_monster`] and the others.
    #[serde(default, rename = "type", deserialize_with = "whole")]
    pub type_id: i64,
}
```

关卡知道的一种实体。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`serde::Deserialize`

### `EntityType::is_mob` {#EntityType.is_mob}

```rust
pub fn is_mob(&self) -> bool
```

判断此实体类型是否为生物。

- 返回值类型：`bool`

### `EntityType::is_monster` {#EntityType.is_monster}

```rust
pub fn is_monster(&self) -> bool
```

判断此实体类型是否归为怪物。

- 返回值类型：`bool`

### `EntityType::is_animal` {#EntityType.is_animal}

```rust
pub fn is_animal(&self) -> bool
```

陆地动物：有动物位，没有水生动物位。

- 返回值类型：`bool`

### `EntityType::is_water_animal` {#EntityType.is_water_animal}

```rust
pub fn is_water_animal(&self) -> bool
```

判断此实体类型是否归为水生生物。

- 返回值类型：`bool`

## `BlockType` {#BlockType}

```rust
pub struct BlockType {
    /// Namespaced block identifier, such as `minecraft:stone`.
    pub name: String,
    /// A [`category`] value.
    #[serde(default, deserialize_with = "whole")]
    pub category: i32,
    #[serde(default)]
    /// Whether the block has a solid collision shape.
    pub solid: bool,
    #[serde(default)]
    /// Whether the block is part of the base game rather than an add-on.
    pub vanilla: bool,
    #[serde(default)]
    /// Whether the block can hold an inventory.
    pub container: bool,
    /// Gives a redstone signal of its own, as a lever or a button does.
    #[serde(default)]
    pub signal: bool,
    #[serde(default)]
    /// Whether the block has fence-like connection behavior.
    pub fence: bool,
    #[serde(default)]
    /// Whether the block behaves as a rail.
    pub rail: bool,
    #[serde(default)]
    /// Whether the block is a slab.
    pub slab: bool,
    #[serde(default)]
    /// Whether the block is a wall.
    pub wall: bool,
    #[serde(default)]
    /// Whether the block is a crop.
    pub crop: bool,
    /// Holds a block entity: a chest, a sign, a spawner, a bed.
    #[serde(default)]
    pub entity: bool,
    /// Bare-hand destroy speed; negative for a block nothing breaks.
    #[serde(default)]
    pub destroy: f64,
    #[serde(default)]
    /// Explosion resistance reported by the block registry.
    pub resistance: f64,
    /// The light it emits, 0 to 15.
    #[serde(default, deserialize_with = "whole")]
    pub light: i32,
    /// The localization key.
    #[serde(default)]
    pub description: String,
}
```

一种方块，按它的默认状态读取。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`serde::Deserialize`

## `ItemType` {#ItemType}

```rust
pub struct ItemType {
    /// Namespaced item identifier, such as `minecraft:diamond`.
    pub name: String,
    /// 0 common, 1 uncommon, 2 rare, 3 epic.
    #[serde(default, deserialize_with = "whole")]
    pub rarity: i32,
    #[serde(default, deserialize_with = "whole")]
    /// Maximum stack size for this item type.
    pub stack: i32,
    /// A [`category`] value.
    #[serde(default, deserialize_with = "whole")]
    pub category: i32,
    /// Commands do not offer it.
    #[serde(default)]
    pub hidden: bool,
}
```

一种物品。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`serde::Deserialize`

## `CommandType` {#CommandType}

```rust
pub struct CommandType {
    /// The canonical name, without the slash.
    pub name: String,
    /// The localization key of the description.
    #[serde(default)]
    pub description: String,
    /// The permission level as the engine numbers it: 0 any, 1 game directors, 2 admin, 3 host,
    /// 4 owner, 5 internal.
    #[serde(default, deserialize_with = "whole")]
    pub permission: i32,
    /// The raw flag bits of the command.
    #[serde(default, deserialize_with = "whole")]
    pub flags: i32,
    /// Hidden from players: the command is not in the list a player's client shows.
    #[serde(default)]
    pub hidden: bool,
    /// The other names that run this command.
    #[serde(default)]
    pub aliases: Vec<String>,
}
```

引擎注册表里的一条命令。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`serde::Deserialize`

## 常量 {#constants}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="ALL"></span>`ALL` | `0` | 所有创造模式物品分类。 |
| <span id="CONSTRUCTION"></span>`CONSTRUCTION` | `1` | 建筑方块和建筑材料。 |
| <span id="NATURE"></span>`NATURE` | `2` | 植物、地形方块等自然方块。 |
| <span id="EQUIPMENT"></span>`EQUIPMENT` | `3` | 可穿戴和可使用的装备。 |
| <span id="ITEMS"></span>`ITEMS` | `4` | 常规物品栏物品。 |
| <span id="COMMAND_ONLY"></span>`COMMAND_ONLY` | `5` | 只能通过命令获得：屏障、命令方块、结构方块之类。 |
| <span id="UNDEFINED"></span>`UNDEFINED` | `6` | 未归入创造模式分类的物品或方块。 |
