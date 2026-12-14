# levilamina::game::dimensions

Custom dimensions: the facade of the optional `pier-dimensions` capability package.

When it is not built into the host the whole family of slots is NULL,
[`is_available`](client.md#fn.is_available) returns false and every other call returns an `Err` saying the host
does not provide it. That is rule 3 of contract §1 at runtime: the optional package is
absent, the layout is unchanged, and the slots are empty.

Registration is idempotent: [`add_dimension`](dimensions.md#fn.add_dimension) and [`add_dimension_generated`](dimensions.md#fn.add_dimension_generated) return the
same persisted id for the same name on the next startup, so a mod registers at startup
rather than probing with [`dimension_id`](dimensions.md#fn.dimension_id) first, which misses on the first startup.
Terrain files and generation rules belong to the plugin.

## Functions {#functions}

### `game::dimensions::is_available` {#fn.is_available}

```rust
pub fn is_available() -> bool
```

Whether this host was built with the custom dimension capability.

- Return type: `bool`

### `game::dimensions::dimension_id` {#fn.dimension_id}

```rust
pub fn dimension_id(name: &str) -> Option<i32>
```

Looks up a dimension id by name.

It gives an id only for a name really registered and returns `None` otherwise, rather
than the undefined dimension whose value changes at runtime while looking like a valid
id.

It is rarely needed; see the note on registering unconditionally in the module
documentation.

- Parameters:
    - name : `&str`
- Return type: `Option<i32>`

### `game::dimensions::list` {#fn.list}

```rust
pub fn list() -> Vec<ExistingDimension>
```

Every registered custom dimension.

A world manager adopting an existing save has to ask this first: the dimensions a
previous plugin created are alive in the save and players can teleport into them while
the manager's table has no row for them. The consequence is not a few missing rows but
those dimensions being governed by no rule, and a newly created world possibly being
assigned a dimension id that collides with theirs.

- Return type: `Vec<ExistingDimension>`

### `game::dimensions::set_rule` {#fn.set_rule}

```rust
pub fn set_rule(dimension: i32, rule: DimensionRule, allow: bool) -> Result<()>
```

Sets one per-dimension rule.

- Parameters:
    - dimension : `i32`
    - rule : `DimensionRule`
    - allow : `bool`
- Return type: `Result<()>`

### `game::dimensions::rule` {#fn.rule}

```rust
pub fn rule(dimension: i32, rule: DimensionRule) -> Result<Option<bool>>
```

Reads one rule. A dimension with no explicit registration for that rule gives
`Ok(None)`, meaning it follows vanilla behavior, which is different from being
registered with the value false. A host older than this SDK that does not know `rule`
also answers `Ok(None)`; the ABI gives no way to tell the two apart.

- Parameters:
    - dimension : `i32`
    - rule : `DimensionRule`
- Return type: `Result<Option<bool>>`

### `game::dimensions::clear_rules` {#fn.clear_rules}

```rust
pub fn clear_rules(dimension: i32) -> Result<()>
```

Clears every rule of a dimension, for when the world was deleted.

- Parameters:
    - dimension : `i32`
- Return type: `Result<()>`

### `game::dimensions::set_plot_merges` {#fn.set_plot_merges}

```rust
pub fn set_plot_merges(dimension: i32, merges: &[PlotMerge]) -> Result<()>
```

Replaces the merge marks of a dimension as a whole.

As a whole and not incrementally: an increment requires both sides to agree at all
times on the same current state, while unlinking clears the neighbor before storing
itself, and a failure in between makes the two views diverge with no way back. A whole
push pulls both sides back into agreement every time.

Set cell geometry before publishing merges.

- Parameters:
    - dimension : `i32`
    - merges : `&[PlotMerge]`
- Return type: `Result<()>`

### `game::dimensions::add_dimension` {#fn.add_dimension}

```rust
pub fn add_dimension(name: &str, spec_snbt: &str) -> Result<i32>
```

Adds a custom dimension with a native terrain; see `md_add_dimension` in `abi.h`.

The host interprets the SNBT recipe. For a plugin callback instead of a native-only
generator, use [`add_dimension_generated`](dimensions.md#fn.add_dimension_generated).

- Parameters:
    - name : `&str`
    - spec_snbt : `&str`
- Return type: `Result<i32>`

### `game::dimensions::set_suspended` {#fn.set_suspended}

```rust
pub fn set_suspended(dimension: i32, suspended: bool) -> Result<()>
```

Suspends or resumes a custom dimension; see `md_set_dimension_suspended` in `abi.h`.

A suspended dimension is not ticked: nothing in it moves, grows, spawns or computes a
circuit, and the chunks nobody holds are unloaded. Its data and id stay. A player inside
stands in a frozen world, so the caller keeps players out and resumes first. The
suspension belongs to this mod and is lifted when it unloads.

- Parameters:
    - dimension : `i32`
    - suspended : `bool`
- Return type: `Result<()>`

### `game::dimensions::is_suspended` {#fn.is_suspended}

```rust
pub fn is_suspended(dimension: i32) -> Result<Option<bool>>
```

Whether a custom dimension is suspended; `None` when it is not a custom dimension of this
host.

- Parameters:
    - dimension : `i32`
- Return type: `Result<Option<bool>>`

### `game::dimensions::retire_dimension` {#fn.retire_dimension}

```rust
pub fn retire_dimension(name: &str) -> Result<Retired>
```

Retires a custom dimension; see `md_retire_dimension` in `abi.h`.

The host drops the name from `dimension_config.json`, from its own tables and from the
dimension factory, so it is not registered again on the next boot. Nothing in the
running engine is undone: the dimension built for this session stays and a player
inside it is not moved.

The chunks stay in the save and the id is not handed out again: the same name registered
afterwards is a new dimension with a new id.

`Ok(Retired::NotFound)` is a name the host does not have, also the answer to a second
call. An `Err` changed nothing on the host, so a caller keeps what it holds about the
dimension on everything but `Ok(Retired::Done)`.

- Parameters:
    - name : `&str`
- Return type: `Result<Retired>`

### `game::dimensions::add_dimension_with_structures` {#fn.add_dimension_with_structures}

```rust
pub fn add_dimension_with_structures(
    name: &str,
    spec_snbt: &str,
    terrain: Terrain,
    structures: Vec<NativeStructure>,
) -> Result<i32>
```

Registers supplied terrain and its native structure features together, before chunk generation.
Bedrock owns the blueprints, and places each tile during structure post-processing. No
behavior pack is needed for templates. Registration rejects invalid templates and old hosts
that do not understand explicit `terrain.kind = "supplied"`. Assets are not saved in the dimension recipe.

- Parameters:
    - name : `&str`
    - spec_snbt : `&str`
    - terrain : `Terrain`
    - structures : `Vec<NativeStructure>`
- Return type: `Result<i32>`

### `game::dimensions::add_dimension_with_seeded_chests` {#fn.add_dimension_with_seeded_chests}

```rust
pub fn add_dimension_with_seeded_chests(
    name: &str,
    spec_snbt: &str,
    terrain: Terrain,
    structures: Vec<NativeStructure>,
    base_seed: i64,
) -> Result<i32>
```

Registers structures whose `Chest` block entities reference native loot tables.
For a chest with `LootTable` and no explicit `LootTableSeed`, Bedrock receives a seed
derived from `base_seed`, the dimension name, table path and final block position.
Pass `World::get().seed()?` to reproduce rewards across saves with the same world seed.
The table must be loaded before registration. A seeded chest cannot contain preset items.

- Parameters:
    - name : `&str`
    - spec_snbt : `&str`
    - terrain : `Terrain`
    - structures : `Vec<NativeStructure>`
    - base_seed : `i64`
- Return type: `Result<i32>`

### `game::dimensions::add_dimension_generated` {#fn.add_dimension_generated}

```rust
pub fn add_dimension_generated(name: &str, spec_snbt: &str, terrain: Terrain) -> Result<i32>
```

Registers a dimension whose terrain this mod fills; see `md_add_dimension_generated` in
`abi.h`.

Omit `terrain` for generation from scratch. To edit an engine-generated Nether,
use `terrain:{kind:"native",generator:"nether",post_process:1b,structures:0b}`.
The callback edits only its own chunk, after native decoration. Unlisted cells are
preserved. In overlay mode use `biomes_3d`; the column buffer is not applied.

Ownership transfers on success. Replacement, retirement and unload drop the source after the last callback.

- Parameters:
    - name : `&str`
    - spec_snbt : `&str`
    - terrain : `Terrain`
- Return type: `Result<i32>`

### `game::dimensions::set_dimension_cells` {#fn.set_dimension_cells}

```rust
pub fn set_dimension_cells(dim_id: i32, cell: i32, gap: i32) -> Result<()>
```

Gives a dimension the cell geometry its confinement rules use; see
`md_set_dimension_cells`.

`cell` is the edge of a cell and `gap` the space between cells, both in blocks. A `cell`
of 0 removes the geometry, after which the two `PIER_DIMRULE_*_CROSS_CELL` rules have
nothing to answer from.

- Parameters:
    - dim_id : `i32`
    - cell : `i32`
    - gap : `i32`
- Return type: `Result<()>`

## `StructureBuilder` {#StructureBuilder}

```rust
pub struct StructureBuilder {
    // private fields
}
```

Builds a native structure using offsets from its start chunk and base Y. Unwritten
cells preserve existing terrain. Write `minecraft:air` explicitly to carve space.

### `StructureBuilder::set_block` {#StructureBuilder.set_block}

```rust
pub fn set_block(&mut self, pos: PositionI32, block: &str) -> Result<()>
```

Places a primary block by registry name or block-state SNBT. Use a compound with `name`
and `states` for blocks that need a particular orientation or variant. Replacing the
primary block clears its previous block entity and preserves the extra layer.

- Parameters:
    - pos : `PositionI32`
    - block : `&str`
- Return type: `Result<()>`

### `StructureBuilder::set_extra` {#StructureBuilder.set_extra}

```rust
pub fn set_extra(&mut self, pos: PositionI32, block: &str) -> Result<()>
```

Places a secondary block, such as water, without changing the primary block or its entity.

- Parameters:
    - pos : `PositionI32`
    - block : `&str`
- Return type: `Result<()>`

### `StructureBuilder::set_block_entity` {#StructureBuilder.set_block_entity}

```rust
pub fn set_block_entity(
        &mut self,
        pos: PositionI32,
        block: &str,
        data: NbtValue,
    ) -> Result<()>
```

Places a primary block and its block entity together. Supply a compound with a string `id`.
The builder writes tile-local `x`, `y` and `z` when it encodes the template.

- Parameters:
    - pos : `PositionI32`
    - block : `&str`
    - data : `NbtValue`
- Return type: `Result<()>`

### `StructureBuilder::set_loot_chest` {#StructureBuilder.set_loot_chest}

```rust
pub fn set_loot_chest(&mut self, pos: PositionI32, table: &str) -> Result<()>
```

Places a north-facing chest referencing a native loot table. Set `chest_loot_seed` in
`GenerationMode::Structures` for coordinate-based rewards.
Use `Self::set_block_entity` to choose a different facing or an explicit loot seed.

- Parameters:
    - pos : `PositionI32`
    - table : `&str`
- Return type: `Result<()>`

### `StructureBuilder::build` {#StructureBuilder.build}

```rust
pub fn build(self) -> Result<NativeStructure>
```

Encodes occupied 16-block sections as cropped Bedrock tiles. An empty structure is an error.
The host resolves block states and validates the structure ID, spacing and dimension height at registration.

- Return type: `Result<NativeStructure>`

## `GeneratorType` {#GeneratorType}

```rust
pub enum GeneratorType {
        /// The standard overworld generator.
        Overworld = 1,
        /// A flat-world generator.
        Flat = 2,
        /// The nether generator.
        Nether = 3,
        /// The End generator.
        TheEnd = 4,
        /// A void generator with no terrain by default.
        Void = 5,
}
```

The vanilla generator of a `terrain:{kind:"native"}` spec.

The values are the engine's `GeneratorType`, which starts at 1 and not 0: numbering from
0 would make superflat generate a nether. The spec itself names the generator with the
lower-case string of [`GeneratorType::spec_name`](dimensions.md#GeneratorType.spec_name); the numbers survive because
`md_list_dimensions` and old saves both carry them.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `GeneratorType::from_i32` {#GeneratorType.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<GeneratorType>
```

Converts a host generator value to a known generator type.

Returns `None` when the value is not recognized.

- Parameters:
    - v : `i32`
- Return type: `Option<GeneratorType>`

### `GeneratorType::as_i32` {#GeneratorType.as_i32}

```rust
pub fn as_i32(self) -> i32
```

Returns the numeric generator value used by the host.

- Return type: `i32`

### `GeneratorType::spec_name` {#GeneratorType.spec_name}

```rust
pub fn spec_name(self) -> &'static str
```

What `terrain.generator` and `sky.client` are spelled as in a spec.

- Return type: `&'static str`

### `GeneratorType::engine_name` {#GeneratorType.engine_name}

```rust
pub fn engine_name(self) -> &'static str
```

What the engine itself calls this generator.

Not the same string as [`GeneratorType::spec_name`](dimensions.md#GeneratorType.spec_name): this one appears in generation
parameters and in old saves. Use it when assembling something for the engine, not
`{:?}`.

- Return type: `&'static str`

## `ChunkBuffer` {#ChunkBuffer}

```rust
pub struct ChunkBuffer<'a> {
    /// Dimension id assigned by the engine.
    pub dimension: i32,
    /// Chunk position (in chunks, not blocks).
    pub position: (i32, i32),
    /// World Y at the bottom of the chunk, inclusive.
    pub min_y: i32,
    /// Number of blocks in a column.
    pub height: usize,
    /// Primary block palette indices, in X/Z/Y order. Zero is air.
    pub blocks: &'a mut [u16],
    /// Secondary block palette indices (e.g. water inside a stair), same layout.
    pub extra: &'a mut [u16],
    /// Biome palette index per column, indexed by x * 16 + z.
    pub biomes: &'a mut [u16],
    /// Per-cell biome overrides in X/Z/Y order. u16::MAX inherits the column.
    pub biomes_3d: &'a mut [u16],
    /// False for an empty chunk, true after native decoration. In overlay mode u16::MAX
    /// represents an unlisted original value. Leave it untouched to preserve that cell.
    pub native_overlay: bool,
    // private fields
}
```

Generation-worker buffers. All coordinates in a column use world Y and local X/Z.
Borrowed only for the duration of one callback; no live level calls are permitted.

### `ChunkBuffer::original` {#ChunkBuffer.original}

```rust
pub fn original(&self, x: u8, y: i32, z: u8, kind: OriginalCell) -> Option<String>
```

Copies the original value even if it is not in the registration palettes.
Returns None outside the current chunk, in a blank generator, or when absent.

- Parameters:
    - x : `u8`
    - y : `i32`
    - z : `u8`
    - kind : `OriginalCell`
- Return type: `Option<String>`

### `ChunkBuffer::put_block_entity` {#ChunkBuffer.put_block_entity}

```rust
pub fn put_block_entity(&mut self, x: u8, y: i32, z: u8, snbt: &str) -> bool
```

Stages block entity data (for example a chest with Items or LootTable).
Write the matching block first. The host checks the final block type before
committing any edits. X/Z are local, Y is absolute. Later calls replace earlier data.

- Parameters:
    - x : `u8`
    - y : `i32`
    - z : `u8`
    - snbt : `&str`
- Return type: `bool`

### `ChunkBuffer::index` {#ChunkBuffer.index}

```rust
pub fn index(&self, x: u8, world_y: i32, z: u8) -> Option<usize>
```

Returns the index for a block, secondary block or biome override, or None outside the chunk.

- Parameters:
    - x : `u8`
    - world_y : `i32`
    - z : `u8`
- Return type: `Option<usize>`

### `ChunkBuffer::columns_mut` {#ChunkBuffer.columns_mut}

```rust
pub fn columns_mut(&mut self) -> impl ExactSizeIterator<Item = ChunkColumn<'_>>
```

Borrows the host's columns in local X/Z order without allocating or initializing any layer.

- Return type: `impl ExactSizeIterator<Item = ChunkColumn<'_>>`

## `PlotMerge` {#PlotMerge}

```rust
pub struct PlotMerge {
    /// X coordinate of the plot cell.
    pub x: i32,
    /// Z coordinate of the plot cell.
    pub z: i32,
    /// A bit set where 1 is north, 2 east, 4 south and 8 west.
    pub mask: u32,
}
```

The merge marks of one plot.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `PlotMerge::is_empty` {#PlotMerge.is_empty}

```rust
pub fn is_empty(&self) -> bool
```

Returns whether no neighboring plot directions are enabled.

- Return type: `bool`

### `PlotMerge::from_dirs` {#PlotMerge.from_dirs}

```rust
pub fn from_dirs(x: i32, z: i32, dirs: [bool; 4]) -> PlotMerge
```

Assembles a mask from the four directions in the order north, east, south, west.

The order is the bit order, with `NORTH` as bit 0. Writing `1 | 4` by hand makes a
reader look the table up in reverse, and getting it backwards shows up as plots merging
in the wrong direction.

- Parameters:
    - x : `i32`
    - z : `i32`
    - dirs : `[bool; 4]`
- Return type: `PlotMerge`

## `DimensionRule` {#DimensionRule}

```rust
pub enum DimensionRule {
        /// Allow monsters to spawn in the dimension.
        SpawnMonster = 0,
        /// Allow animals to spawn in the dimension.
        SpawnAnimal = 1,
        /// Allow spawners to create mobs in the dimension.
        SpawnSpawner = 2,
        /// Allow explosions to break blocks.
        ExplodeBlocks = 3,
        /// Allow fire to spread and ignite blocks.
        FireSpread = 4,
        /// Allow mobs to alter blocks and interact with the environment.
        MobGriefing = 5,
        /// Allow projectiles to affect the dimension.
        Projectile = 6,
        /// Allow pistons to push blocks.
        PistonPush = 7,
        /// Allow liquids to flow between cells.
        LiquidFlow = 8,
        /// Allow farmland to decay when affected by entities.
        FarmlandDecay = 9,
        /// Allow actors to ride vehicles.
        Ride = 10,
        /// Blocks only a piston push crossing a cell boundary, leaving the cell interior alone. It
        /// applies together with [`DimensionRule::PistonPush`] and either one forbidding stops
        /// the push.
        PistonCrossCell = 11,
        /// Blocks only actor movement crossing a cell boundary. Players and ridden vehicles are
        /// never restricted.
        EntityCrossCell = 12,
        /// Blocks actor movement on a gap, the ground between the cells.
        ///
        /// [`DimensionRule::EntityCrossCell`] keeps an actor inside its cell and leaves the gap
        /// free, so a mob that spawns on the road walks the road; with this one forbidden the
        /// road stops being a corridor as well and everything that is not a player stays where
        /// it stands on it. Same exemptions: players and ridden vehicles pass, and vertical
        /// movement is untouched.
        ///
        /// No host acts on this rule yet: `abi.h` numbers the rules up to 12 and a host ignores a
        /// rule number it does not know, so setting it changes nothing and reading it gives `None`.
        EntityOnGap = 13,
}
```

Per-dimension rules. The values correspond to `PIER_DIMRULE_*`.

Why not a game rule: a Bedrock game rule applies to the whole server, so turning
`doMobSpawning` off for a creative plot world turns it off for the survival world too.
These flags are checked at the real call sites, `Spawner::spawnMob`, `Level::explode`
and others, so they really are per dimension.

A dimension that was never registered is entirely unaffected: the hook falls straight
through to the vanilla implementation and a caller need not allow vanilla dimensions
explicitly.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `DimensionRule::as_i32` {#DimensionRule.as_i32}

```rust
pub fn as_i32(self) -> i32
```

Returns the numeric rule value used by the host.

- Return type: `i32`

## `ChunkSource` {#ChunkSource}

```rust
pub trait ChunkSource: Send + Sync + 'static { /* ... */ }
```

A dimension whose terrain the mod fills itself.

An implementation is handed to the chunk worker threads, so it is `Send + Sync`, and it
must not change once registered. That is the contract of `PierGenerateChunkFn` in
`abi.h`: the host calls it concurrently, the same coordinates must always give the same
answer, and the callback must not call any other slot of the host.

A generator that reads only what it mounted satisfies all three; one that consults the
current state of the world satisfies none.

### `ChunkSource::fill` {#ChunkSource.fill}

```rust
fn fill(&self, chunk: &mut ChunkBuffer<'_>) -> bool
```

Writes a deterministic chunk. Return false to discard the entire output.

- Parameters:
    - chunk : `&mut ChunkBuffer<'_>`
- Return type: `bool`

## `Terrain` {#Terrain}

```rust
pub struct Terrain {
    /// Deterministic, thread-safe chunk generator retained by the host after registration.
    pub source: Box<dyn ChunkSource>,
    /// Entry 0 must be `minecraft:air`: the host reads it as "nothing was written here".
    pub materials: Vec<String>,
    /// Biome palette; callback indices refer to this vector.
    pub biomes: Vec<String>,
}
```

What is handed to the host at registration, with its two palettes.

- Implements: `Debug`

### `Terrain::new` {#Terrain.new}

```rust
pub fn new(
        source: impl ChunkSource,
        materials: impl IntoIterator<Item = impl AsRef<str>>,
        biomes: impl IntoIterator<Item = impl AsRef<str>>,
    ) -> Self
```

Takes a chunk source or generator function and copies the palettes in iteration order.
```rust
use levilamina::game::dimensions::{ChunkBuffer, Terrain};
fn generate(chunk: &mut ChunkBuffer<'_>) -> bool {
    for mut column in chunk.columns_mut() {
        let ground = if column.x == column.z { 50 } else { 48 };
        for (y, block) in column.blocks_mut() { *block = u16::from(y <= ground); }
    }
    true
}
let terrain = Terrain::new(generate, ["minecraft:air", "minecraft:stone"], ["minecraft:plains"]);
assert_eq!(terrain.materials[1], "minecraft:stone");
```

- Parameters:
    - source : `impl ChunkSource`
    - materials : `impl IntoIterator<Item = impl AsRef<str>>`
    - biomes : `impl IntoIterator<Item = impl AsRef<str>>`
- Return type: `Self`

## `NativeStructure` {#NativeStructure}

```rust
pub struct NativeStructure {
    /// Namespaced structure ID, also used by `/locate structure`.
    pub id: String,
    /// Distance between starts, in chunks (1–1024).
    pub spacing: i32,
    /// Absolute Y of the structure origin.
    pub y: i32,
    /// Templates to place; each must fit horizontally within a single chunk.
    /// Tile chunk offsets must be within 32 chunks of the start on each axis.
    pub tiles: Vec<StructureTile>,
}
```

A native Bedrock structure feature in a plugin-generated dimension.
One start lies at chunk `(i * spacing, j * spacing)` for every integer `i`, `j`.

- Implements: `Debug`

### `NativeStructure::builder` {#NativeStructure.builder}

```rust
pub fn builder(id: impl Into<String>, spacing: i32, y: i32) -> StructureBuilder
```

Starts a structure with one origin every `spacing` chunks at absolute `y`.
```rust
use levilamina::game::dimensions::NativeStructure;
let mut ruin = NativeStructure::builder("demo:ruin", 8, 56);
for x in -2..=18 { ruin.set_block((x, 0, 0), "minecraft:stone_bricks")?; }
ruin.set_loot_chest((18, 1, 0), "loot_tables/demo/reward.json")?;
let ruin = ruin.build()?;
assert_eq!(ruin.tiles.len(), 3);
```

- Parameters:
    - id : `impl Into<String>`
    - spacing : `i32`
    - y : `i32`
- Return type: `StructureBuilder`

## `ChunkColumn` {#ChunkColumn}

```rust
pub struct ChunkColumn<'a> {
    /// World X in blocks.
    pub x: i32,
    /// World Z in blocks.
    pub z: i32,
    /// World Y of the first block in each slice.
    pub min_y: i32,
    /// Primary blocks from bottom to top.
    pub blocks: &'a mut [u16],
    /// Secondary blocks from bottom to top.
    pub extra: &'a mut [u16],
    /// Column biome for supplied terrain. Native overlays use `biomes_3d`.
    pub biome: &'a mut u16,
    /// Per-cell biomes. Leave unlisted native values (`u16::MAX`) untouched to preserve them.
    pub biomes_3d: &'a mut [u16],
}
```

Mutable layers of one terrain column. Slice index zero corresponds to `min_y`.

### `ChunkColumn::blocks_mut` {#ChunkColumn.blocks_mut}

```rust
pub fn blocks_mut(&mut self) -> impl Iterator<Item = (i32, &mut u16)>
```

Pairs each primary block with its absolute Y, starting at the bottom of the column.

- Return type: `impl Iterator<Item = (i32, &mut u16)>`

## `GeneratedDimension` {#GeneratedDimension}

```rust
pub struct GeneratedDimension {
    /// Seed passed to Bedrock. Capture it in the terrain source if the callback uses it for noise.
    pub seed: u32,
    /// Registry name used by the dimension definition. The host uses plains when omitted.
    pub default_biome: Option<String>,
    /// Inclusive bottom and exclusive top, in blocks on subchunk boundaries.
    /// The host applies its world bounds. Native overlays use the engine generator's height.
    pub height: Option<Range<i32>>,
    /// Sky shown by the client.
    pub sky: NativeEnvironment,
    /// Override the selected sky's default skylight setting.
    pub skylight: Option<bool>,
    /// Override the selected sky's default weather setting.
    pub weather: Option<bool>,
    /// Fixed time of day in 0..24000. Omit to follow the level clock on an Overworld sky.
    pub fixed_time: Option<u16>,
    /// Chunk generation and structure placement for this dimension.
    pub mode: GenerationMode,
}
```

Registration settings for a plugin-generated dimension. Defaults use a blank generator
and the host's default biome, height and Overworld sky.

- Implements: `Debug`, `Default`

### `GeneratedDimension::register` {#GeneratedDimension.register}

```rust
pub fn register(self, name: &str, terrain: Terrain) -> Result<i32>
```

Registers the recipe and transfers the terrain source to the host on success.
```rust
use levilamina::game::dimensions::{GeneratedDimension, GenerationMode, NativeEnvironment, Terrain};
GeneratedDimension {
    sky: NativeEnvironment::Nether,
    mode: GenerationMode::NativeOverlay {
        environment: NativeEnvironment::Nether, vanilla_structures: true,
    },
    ..Default::default()
}.register("demo:deep", terrain)
```

- Parameters:
    - name : `&str`
    - terrain : `Terrain`
- Return type: `Result<i32>`

## `ExistingDimension` {#ExistingDimension}

```rust
pub struct ExistingDimension {
    /// Registered dimension name.
    pub name: String,
    /// Numeric dimension identifier assigned by the host.
    pub dim: i32,
    /// The raw generation parameters, interpreted by the caller.
    pub snbt: String,
}
```

One custom dimension that has been registered.

- Implements: `Debug`, `Clone`, `PartialEq`

## `Retired` {#Retired}

```rust
pub enum Retired {
        /// The name was dropped from the host's config, tables and factory.
        Done,
        /// The host had no dimension of that name.
        NotFound,
}
```

What [`retire_dimension`](dimensions.md#fn.retire_dimension) did when the host could answer.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

## `OriginalCell` {#OriginalCell}

```rust
pub enum OriginalCell {
        /// Original primary block, including all states.
        Block,
        /// Original secondary block, including liquid states.
        Extra,
        /// Namespaced biome identifier.
        Biome,
        /// Serialized block entity, if present.
        BlockEntity,
}
```

Original data available during a native overlay. Block states and entities return SNBT.

- Implements: `Clone`, `Copy`, `Debug`

## `StructureTile` {#StructureTile}

```rust
pub struct StructureTile {
    /// Relative X, Y and Z of the template's minimum corner.
    pub offset: (i32, i32, i32),
    /// Bedrock template data, including both block layers and optional block entities.
    pub template: crate::NbtValue,
}
```

One chunk-contained Bedrock template in a native structure. Offsets are in
blocks from the start chunk's northwest corner and the structure's base Y.
`template` is the root compound of a `.mcstructure`, not a path or a Java template.

- Implements: `Debug`

## `NativeEnvironment` {#NativeEnvironment}

```rust
pub enum NativeEnvironment {
        /// Overworld sky or terrain.
        #[default]
        Overworld,
        /// Nether sky or terrain.
        Nether,
        /// End sky or terrain.
        End,
}
```

A client sky or an engine generator that supports post-processing by a plugin.

- Implements: `Clone`, `Copy`, `Debug`, `Default`, `PartialEq`, `Eq`

## `GenerationMode` {#GenerationMode}

```rust
pub enum GenerationMode {
        /// The callback fills a blank chunk.
        #[default]
        Blank,
        /// The callback fills a blank chunk, then Bedrock places the registered structures.
        Structures {
            /// Native blueprints shared by all starts in this dimension. Supply at least one.
            structures: Vec<NativeStructure>,
            /// Base for coordinate-seeded reward chests. Use the level seed for world-specific rewards.
            chest_loot_seed: Option<i64>,
        },
        /// The callback edits a decorated native chunk. Untouched cells retain their original values.
        NativeOverlay {
            /// Native terrain generator, independent of the client sky.
            environment: NativeEnvironment,
            /// Whether the engine generates its usual structures before the callback.
            vanilla_structures: bool,
        },
}
```

Selects when Bedrock calls the terrain generator and who places structures.

- Implements: `Debug`, `Default`

## Macros {#macros}

### `terrain_palette!` {#macro.terrain_palette}

```rust
terrain_palette! ($(#[doc = $doc:literal])* $vis:vis enum $name:ident { $($variant:ident = $id:literal),+ $(,)? })
```

Declares palette indices and their registry names in the same order. The first
material must be air. The same macro can declare a biome palette.
```rust
use levilamina::terrain_palette;
terrain_palette! { enum Ground { Air = "minecraft:air", Gold = "minecraft:gold_block" } }
assert_eq!(Ground::Gold as u16, 1);
assert_eq!(Ground::NAMES[Ground::Air as usize], "minecraft:air");
```
