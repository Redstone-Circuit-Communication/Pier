# levilamina::game::registry

The engine's own registries: every block type, every item, every entity and every command
the running game has, with the facts a rule needs to pick from them.

A mod that hands out "a random block" or "a random rare item" should not keep a list of
names of its own: the game has more than any such list, and the list goes stale with every
version. It reads these instead and decides by rules (solid, not technical, of this rarity).
A host older than the `registry_list` slot answers with an error, never with an empty list
that would look like a game without content.

## Functions {#functions}

### `game::registry::blocks` {#fn.blocks}

```rust
pub fn blocks() -> Result<Vec<BlockType>>
```

Every block type.

- Return type: `Result<Vec<BlockType>>`
- Slots: [`registry_list`](../cpp/registry.md#registry_list)

### `game::registry::items` {#fn.items}

```rust
pub fn items() -> Result<Vec<ItemType>>
```

Every item, each once under its own full name.

- Return type: `Result<Vec<ItemType>>`
- Slots: [`registry_list`](../cpp/registry.md#registry_list)

### `game::registry::entities` {#fn.entities}

```rust
pub fn entities() -> Result<Vec<EntityType>>
```

Every entity the level knows.

- Return type: `Result<Vec<EntityType>>`
- Slots: [`registry_list`](../cpp/registry.md#registry_list)

### `game::registry::commands` {#fn.commands}

```rust
pub fn commands() -> Result<Vec<CommandType>>
```

Every command the engine's registry holds, whichever mod registered it. The registry
does not exist before the server has built it, and the call then answers with an error.

- Return type: `Result<Vec<CommandType>>`
- Slots: [`registry_list`](../cpp/registry.md#registry_list)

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

One entity the level knows.

- Implements: `Debug`, `Clone`, `PartialEq`, `serde::Deserialize`

### `EntityType::is_mob` {#EntityType.is_mob}

```rust
pub fn is_mob(&self) -> bool
```

Returns whether this entity type is a mob.

- Return type: `bool`

### `EntityType::is_monster` {#EntityType.is_monster}

```rust
pub fn is_monster(&self) -> bool
```

Returns whether this entity type is classified as a monster.

- Return type: `bool`

### `EntityType::is_animal` {#EntityType.is_animal}

```rust
pub fn is_animal(&self) -> bool
```

A land animal: the animal bit without the water-animal one.

- Return type: `bool`

### `EntityType::is_water_animal` {#EntityType.is_water_animal}

```rust
pub fn is_water_animal(&self) -> bool
```

Returns whether this entity type is classified as a water animal.

- Return type: `bool`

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

One block type, read from its default state.

- Implements: `Debug`, `Clone`, `PartialEq`, `serde::Deserialize`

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

One item.

- Implements: `Debug`, `Clone`, `PartialEq`, `serde::Deserialize`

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

One command the engine's registry holds.

- Implements: `Debug`, `Clone`, `PartialEq`, `serde::Deserialize`

## Constants {#constants}

| Name | Value | Description |
|---|---|---|
| <span id="ALL"></span>`ALL` | `0` | All creative categories. |
| <span id="CONSTRUCTION"></span>`CONSTRUCTION` | `1` | Building blocks and construction materials. |
| <span id="NATURE"></span>`NATURE` | `2` | Natural blocks such as plants and terrain. |
| <span id="EQUIPMENT"></span>`EQUIPMENT` | `3` | Wearable and usable equipment. |
| <span id="ITEMS"></span>`ITEMS` | `4` | General inventory items. |
| <span id="COMMAND_ONLY"></span>`COMMAND_ONLY` | `5` | Reachable by commands only: barriers, command blocks, structure blocks and the like. |
| <span id="UNDEFINED"></span>`UNDEFINED` | `6` | Items or blocks without a creative category. |
