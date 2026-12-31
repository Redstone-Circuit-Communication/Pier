# levilamina::game::world

The world: reads and writes at the level layer, covering time, weather, difficulty,
game rules, biomes and chunks.

The boundary with [`crate::runtime::host`](host.md) is whether something speaks about the host or the
world. The server stage, scheduling and executing a command belong to the host and hold
for another game; time, weather and chunks belong to the world.

The switches of the level itself are here, changing things inside the world is in
`edit`, and assembling commands is in `commands`.

## Functions {#functions}

### `game::world::split_box` {#fn.split_box}

```rust
pub fn split_box(from: PositionI32, to: PositionI32) -> Vec<Box3D>
```

Cuts a cuboid along y into slices, each within [`MAX_FILL_VOLUME`](world.md#MAX_FILL_VOLUME).

Along y rather than along the longest edge: the cost of a `/fill` lies mostly in how
many chunks it spans, and the cells of one y column are necessarily in the same chunk.

- Parameters:
    - from : `PositionI32`
    - to : `PositionI32`
- Return type: `Vec<Box3D>`

### `game::world::is_valid_ticking_area_name` {#fn.is_valid_ticking_area_name}

```rust
pub fn is_valid_ticking_area_name(name: &str) -> bool
```

Whether the name of a ticking area is valid.

The engine accepts `A-Z a-z 0-9 _` only. A name containing a space or a non-ASCII
character makes `/tickingarea add` parse the name as the next argument, and the error
it reports has nothing to do with the name.

- Parameters:
    - name : `&str`
- Return type: `bool`

## `World` {#World}

```rust
pub struct World(/* private */);
```

A zero-sized handle to the current server world. It does not own or extend the world lifetime.

- Implements: `Clone`, `Copy`, `Debug`

### `World::get` {#World.get}

```rust
pub fn get() -> World
```

Returns a handle to the current server world.

- Return type: `World`

### `World::time` {#World.time}

```rust
pub fn time(&self) -> Result<i64>
```

Returns the current world time in engine ticks.

- Return type: `Result<i64>`

### `World::set_time` {#World.set_time}

```rust
pub fn set_time(&self, t: i64) -> Result<()>
```

Sets the world time in engine ticks.

- Parameters:
    - t : `i64`
- Return type: `Result<()>`

### `World::set_weather` {#World.set_weather}

```rust
pub fn set_weather(&self, weather: Weather) -> Result<()>
```

Sets the world weather.

- Parameters:
    - weather : `Weather`
- Return type: `Result<()>`

### `World::update_weather` {#World.update_weather}

```rust
pub fn update_weather(
        &self,
        rain_level: f32,
        rain_ticks: i32,
        lightning_level: f32,
        lightning_ticks: i32,
    ) -> Result<()>
```

Sets the level and the remaining duration, in ticks, of rain and of lightning
individually.

Finer than [`World::set_weather`](world.md#World.set_weather), which has three settings, this can do light rain for
three minutes.

- Parameters:
    - rain_level : `f32`
    - rain_ticks : `i32`
    - lightning_level : `f32`
    - lightning_ticks : `i32`
- Return type: `Result<()>`

### `World::difficulty` {#World.difficulty}

```rust
pub fn difficulty(&self) -> Result<Difficulty>
```

Returns the current world difficulty.

- Return type: `Result<Difficulty>`

### `World::set_difficulty` {#World.set_difficulty}

```rust
pub fn set_difficulty(&self, d: Difficulty) -> Result<()>
```

Sets the world difficulty.

- Parameters:
    - d : `Difficulty`
- Return type: `Result<()>`

### `World::seed` {#World.seed}

```rust
pub fn seed(&self) -> Result<i64>
```

Returns the world seed.

- Return type: `Result<i64>`

### `World::game_rule` {#World.game_rule}

```rust
pub fn game_rule(&self, name: &str) -> Result<GameRuleValue>
```

Reads one game rule. An unrecognized rule name is an `Err` and not some default value.

- Parameters:
    - name : `&str`
- Return type: `Result<GameRuleValue>`

### `World::set_game_rule` {#World.set_game_rule}

```rust
pub fn set_game_rule(&self, name: &str, value: &str) -> Result<()>
```

Sets a game rule, named in any case, for the server and its clients.

The value is `true` or `false`, a number, or a word the rule has for one of its numbers,
as `playerWaypoints` has `off` and `everyone`; which one is up to the rule.

- Parameters:
    - name : `&str`
    - value : `&str`
- Return type: `Result<()>`

### `World::default_spawn` {#World.default_spawn}

```rust
pub fn default_spawn(&self) -> Result<PositionI32>
```

Returns the world's default spawn block coordinate.

- Return type: `Result<PositionI32>`

### `World::set_default_spawn` {#World.set_default_spawn}

```rust
pub fn set_default_spawn(&self, x: i32, y: i32, z: i32) -> Result<()>
```

Sets the world's default spawn block coordinate.

- Parameters:
    - x : `i32`
    - y : `i32`
    - z : `i32`
- Return type: `Result<()>`

### `World::save` {#World.save}

```rust
pub fn save(&self) -> Result<()>
```

Saves to disk immediately.

- Return type: `Result<()>`

### `World::sleep_status` {#World.sleep_status}

```rust
pub fn sleep_status(&self) -> Result<SleepStatus>
```

Returns the current player counts used by the world sleep check.

- Return type: `Result<SleepStatus>`

### `World::biome` {#World.biome}

```rust
pub fn biome(&self, dim: i32, x: i32, y: i32, z: i32) -> Result<String>
```

Returns the biome identifier at a block coordinate in the given dimension.

- Parameters:
    - dim : `i32`
    - x : `i32`
    - y : `i32`
    - z : `i32`
- Return type: `Result<String>`

### `World::set_biome` {#World.set_biome}

```rust
pub fn set_biome(
        &self,
        dim: i32,
        from: (i32, i32),
        to: (i32, i32),
        biome: &str,
    ) -> Result<i32>
```

Sets the biome of a region, column by column.

It takes no y. `setBiome3d` works per y while Bedrock stores a biome per column, and
taking a y would suggest layers can be set separately. It returns how many columns were
set, and 0 means none were, because the chunks are not loaded or the biome name is
unrecognized, rather than being set with nothing changing.

- Parameters:
    - dim : `i32`
    - from : `(i32, i32)`
    - to : `(i32, i32)`
    - biome : `&str`
- Return type: `Result<i32>`

### `World::try_villages` {#World.try_villages}

```rust
pub fn try_villages(&self, dim: i32) -> Result<Vec<VillageInfo>>
```

The villages in one dimension, and `Err` for a host without the villages slot, which
an empty list would hide.

- Parameters:
    - dim : `i32`
- Return type: `Result<Vec<VillageInfo>>`

### `World::villages` {#World.villages}

!!! warning "Deprecated since 26.51.2"

    use try_villages: this answers an empty list when the host has no villages slot

```rust
pub fn villages(&self, dim: i32) -> Vec<VillageInfo>
```

The villages in one dimension, and an empty list when the host cannot list them.

- Parameters:
    - dim : `i32`
- Return type: `Vec<VillageInfo>`

### `World::try_structures_near` {#World.try_structures_near}

```rust
pub fn try_structures_near(
        &self,
        dim: i32,
        x: i32,
        y: i32,
        z: i32,
        radius: i32,
    ) -> Result<Vec<StructureInfo>>
```

The hardcoded generation areas in the loaded chunks within a radius.

Only loaded chunks are examined, since a read-only query should not force chunks to
load. An empty result therefore means either that there are none nearby or that the
nearby chunks are not loaded; a host without the slot is an `Err`.

- Parameters:
    - dim : `i32`
    - x : `i32`
    - y : `i32`
    - z : `i32`
    - radius : `i32`
- Return type: `Result<Vec<StructureInfo>>`

### `World::structures_near` {#World.structures_near}

!!! warning "Deprecated since 26.51.2"

    use try_structures_near: this answers an empty list when the host has no structures slot

```rust
pub fn structures_near(
        &self,
        dim: i32,
        x: i32,
        y: i32,
        z: i32,
        radius: i32,
    ) -> Vec<StructureInfo>
```

As `Self::try_structures_near`, with an empty list when the host cannot answer.

- Parameters:
    - dim : `i32`
    - x : `i32`
    - y : `i32`
    - z : `i32`
    - radius : `i32`
- Return type: `Vec<StructureInfo>`

### `World::chunks_loaded` {#World.chunks_loaded}

```rust
pub fn chunks_loaded(
        &self,
        dim: i32,
        min_x: i32,
        min_z: i32,
        max_x: i32,
        max_z: i32,
    ) -> Result<bool>
```

Whether every chunk covered by `[min..max]` is in memory.

This has to be asked before deleting a save key: a loaded chunk has a copy in memory
and writes the key just deleted straight back on unload, while the deletion itself
succeeded and reported a positive number.

- Parameters:
    - dim : `i32`
    - min_x : `i32`
    - min_z : `i32`
    - max_x : `i32`
    - max_z : `i32`
- Return type: `Result<bool>`

### `World::delete_chunk_keys` {#World.delete_chunk_keys}

```rust
pub fn delete_chunk_keys(&self, dim: i32, chunk_x: i32, chunk_z: i32) -> Result<i32>
```

Deletes every save key of a chunk, so the engine regenerates it from the generator on
the next load.

The chunk must be unloaded first; see [`World::chunks_loaded`](world.md#World.chunks_loaded). Getting a chunk
unloaded is the caller's business, since who is nearby and when unloading is possible
needs domain knowledge this layer should not have.

It returns how many keys were deleted. A 0 is a normal result and means that chunk was
never generated.

- Parameters:
    - dim : `i32`
    - chunk_x : `i32`
    - chunk_z : `i32`
- Return type: `Result<i32>`

### `World::chunk_keys` {#World.chunk_keys}

```rust
pub fn chunk_keys(&self, dim: i32, chunk_x: i32, chunk_z: i32) -> Result<Vec<Vec<u8>>>
```

Lists every save key of a chunk.

A key is binary and contains zero bytes, so it is a `Vec<u8>` and not a `String`: a
UTF-8 conversion would corrupt it into a key that cannot be deleted.

- Parameters:
    - dim : `i32`
    - chunk_x : `i32`
    - chunk_z : `i32`
- Return type: `Result<Vec<Vec<u8>>>`

### `World::delete_key` {#World.delete_key}

```rust
pub fn delete_key(&self, key: &[u8]) -> Result<()>
```

Deletes one save key byte for byte. The content is not interpreted and what is passed
is what is deleted.

- Parameters:
    - key : `&[u8]`
- Return type: `Result<()>`

### `World::weather_value` {#World.weather_value}

```rust
pub fn weather_value(&self, dim: i32, prop: i32) -> crate::Result<f64>
```

One weather value of a dimension by its `PIER_WPROP_*` key.

- Parameters:
    - dim : `i32`
    - prop : `i32`
- Return type: `crate::Result<f64>`

### `World::rain_level` {#World.rain_level}

```rust
pub fn rain_level(&self, dim: i32) -> crate::Result<f64>
```

The rain level of a dimension, 0 for none to 1 for full rain.

- Parameters:
    - dim : `i32`
- Return type: `crate::Result<f64>`

### `World::target_rain_level` {#World.target_rain_level}

```rust
pub fn target_rain_level(&self, dim: i32) -> crate::Result<f64>
```

Returns the target rain intensity for the given dimension.

- Parameters:
    - dim : `i32`
- Return type: `crate::Result<f64>`

### `World::lightning_level` {#World.lightning_level}

```rust
pub fn lightning_level(&self, dim: i32) -> crate::Result<f64>
```

The lightning level of a dimension, 0 for none to 1 for a storm.

- Parameters:
    - dim : `i32`
- Return type: `crate::Result<f64>`

### `World::target_lightning_level` {#World.target_lightning_level}

```rust
pub fn target_lightning_level(&self, dim: i32) -> crate::Result<f64>
```

Returns the target lightning intensity for the given dimension.

- Parameters:
    - dim : `i32`
- Return type: `crate::Result<f64>`

### `World::fog_level` {#World.fog_level}

```rust
pub fn fog_level(&self, dim: i32) -> crate::Result<f64>
```

Returns the current fog intensity for the given dimension.

- Parameters:
    - dim : `i32`
- Return type: `crate::Result<f64>`

### `World::sky_flash_time` {#World.sky_flash_time}

```rust
pub fn sky_flash_time(&self, dim: i32) -> crate::Result<i32>
```

Returns the remaining sky-flash time for the given dimension.

- Parameters:
    - dim : `i32`
- Return type: `crate::Result<i32>`

### `World::fill_blocks` {#World.fill_blocks}

!!! warning "Deprecated since 3.1.0"

    use fill_region: it takes the region whole and returns the cells it wrote

```rust
pub fn fill_blocks(
        &self,
        dim: i32,
        from: PositionI32,
        to: PositionI32,
        block: &str,
    ) -> Result<usize>
```

Fills a region with one block, in slices of at most [`MAX_FILL_VOLUME`](world.md#MAX_FILL_VOLUME) cells, and
returns how many slices there were.

`block` is a bare name or SNBT, as for [`World::fill_region`](world.md#World.fill_region). A failure partway stops
there and returns `Err` rather than continuing.

- Parameters:
    - dim : `i32`
    - from : `PositionI32`
    - to : `PositionI32`
    - block : `&str`
- Return type: `Result<usize>`

### `World::add_ticking_area` {#World.add_ticking_area}

!!! warning "Deprecated since 3.1.0"

    it runs /tickingarea; use hold_chunks, which ends with the mod and is not saved

```rust
pub fn add_ticking_area(
        &self,
        dim: i32,
        from: (i32, i32),
        to: (i32, i32),
        name: &str,
    ) -> Result<()>
```

Creates a ticking area.

A ticking area belongs to the save, survives a restart and belongs to no mod, so it is
not removed automatically when a mod unloads and needs
[`World::remove_ticking_area`](world.md#World.remove_ticking_area).

- Parameters:
    - dim : `i32`
    - from : `(i32, i32)`
    - to : `(i32, i32)`
    - name : `&str`
- Return type: `Result<()>`

### `World::remove_ticking_area` {#World.remove_ticking_area}

!!! warning "Deprecated since 3.1.0"

    it runs /tickingarea; use hold_chunks, which ends with the mod and is not saved

```rust
pub fn remove_ticking_area(&self, dim: i32, name: &str) -> Result<()>
```

Removes the named ticking area from `dim`.

Names must be non-empty ASCII letters, digits, or underscores.

- Parameters:
    - dim : `i32`
    - name : `&str`
- Return type: `Result<()>`

### `World::list_ticking_areas` {#World.list_ticking_areas}

!!! warning "Deprecated since 3.1.0"

    it runs /tickingarea; use hold_chunks, which ends with the mod and is not saved

```rust
pub fn list_ticking_areas(&self, dim: i32) -> Result<Vec<String>>
```

Lists the ticking area names of one dimension.

The engine output is prose meant for a human, split here on commas and whitespace. The
format follows the version, so failing to split returns an empty table rather than an
error, and the raw output is in the log.

- Parameters:
    - dim : `i32`
- Return type: `Result<Vec<String>>`

### `World::is_chunk_saved` {#World.is_chunk_saved}

```rust
pub fn is_chunk_saved(&self, dim: i32, cx: i32, cz: i32) -> Result<bool>
```

Reads whether chunk storage has a saved record, including for unloaded chunks.

- Parameters:
    - dim : `i32`
    - cx : `i32`
    - cz : `i32`
- Return type: `Result<bool>`

### `World::scan` {#World.scan}

```rust
pub fn scan(&self, dim: i32, bounds: Bounds) -> Result<Scan>
```

Scans a region and collects every block and actor into memory.

A large region uses [`World::scan_with`](world.md#World.scan_with) instead, since the memory this function uses
is proportional to the cell count.

- Parameters:
    - dim : `i32`
    - bounds : `Bounds`
- Return type: `Result<Scan>`

### `World::scan_with` {#World.scan_with}

```rust
pub fn scan_with(
        &self,
        dim: i32,
        bounds: Bounds,
        on_block: &mut dyn FnMut(BlockInfo),
        on_entity: &mut dyn FnMut(EntityInfo),
    ) -> Result<()>
```

A streaming scan: the callback runs once per entry the host sinks and nothing is
accumulated.

Both callbacks run synchronously during this call, the pointers the host passes become
invalid the moment it returns, and a callback therefore receives an already copied
`String` (contract §3).

- Parameters:
    - dim : `i32`
    - bounds : `Bounds`
    - on_block : `&mut dyn FnMut(BlockInfo)`
    - on_entity : `&mut dyn FnMut(EntityInfo)`
- Return type: `Result<()>`

### `World::scan_indexed` {#World.scan_indexed}

```rust
pub fn scan_indexed(&self, dim: i32, bounds: Bounds) -> Result<IndexedScan>
```

Scans the blocks of a region into a palette plus cells.

The host serializes each distinct block state once and reports every cell as an
index, so a large region costs a few strings instead of two per cell; this is the
form for copying, saving and diffing regions. Entities are not included; use
[`World::scan`](world.md#World.scan) with the entity half for those. The same 2^24-cell limit applies.

- Parameters:
    - dim : `i32`
    - bounds : `Bounds`
- Return type: `Result<IndexedScan>`

### `World::scan_extras_indexed` {#World.scan_extras_indexed}

```rust
pub fn scan_extras_indexed(&self, dim: i32, bounds: Bounds) -> Result<IndexedScan>
```

Scans only non-air cells on layer 1 (e.g. waterlogging). Entries include
complete states and version. Its palette is independent of the main layer.

- Parameters:
    - dim : `i32`
    - bounds : `Bounds`
- Return type: `Result<IndexedScan>`

### `World::fill_region` {#World.fill_region}

```rust
pub fn fill_region(
        &self,
        dim: i32,
        bounds: Bounds,
        spec: &str,
        update: BlockUpdate,
    ) -> Result<u64>
```

Fills a box with one block. `spec` is a bare name such as `minecraft:stone` or full
SNBT, resolved once for the whole box. `update_flags` is as in
[`crate::Block::set_nbt`](block.md#Block.set_nbt): `BlockUpdate::NONE` is the fastest and leaves the client to
catch up on the next chunk send. Returns the number of cells written.

One call replaces a loop over `set_block`, which cost an FFI call, a dimension lookup
and a spec parse per cell.

- Parameters:
    - dim : `i32`
    - bounds : `Bounds`
    - spec : `&str`
    - update : `BlockUpdate`
- Return type: `Result<u64>`

### `World::set_blocks` {#World.set_blocks}

```rust
pub fn set_blocks(
        &self,
        dim: i32,
        palette: &[&str],
        cells: &[BlockCell],
        update: BlockUpdate,
    ) -> Result<u64>
```

Writes many cells in one call. Each entry of `palette` is a block spec resolved once,
and each cell names one by index. Returns the number of cells written; a cell whose
index is out of range or whose spec did not resolve is skipped, so a result below
`cells.len()` means some were.

Pasting an [`IndexedScan`](world.md#IndexedScan) is `set_blocks(dim, &scan.palette_specs(), &scan.cells, BlockUpdate::NONE)`.

- Parameters:
    - dim : `i32`
    - palette : `&[&str]`
    - cells : `&[BlockCell]`
    - update : `BlockUpdate`
- Return type: `Result<u64>`

### `World::keep_contacts` {#World.keep_contacts}

```rust
pub fn keep_contacts(&self, enabled: bool) -> Result<()>
```

Keeps projectiles that rest in a block, such as arrows and tridents, where they were
saved when their chunk loads.

The engine's first collision pass pushes an embedded one out of its block, and it falls.
Only one whose block is still there is put back. Off by default, and on while any mod asks
for it; `false` or unloading ends only this mod's request. May be called before a level
exists.

**Errors**
A hook could not be installed, or the mod is unloading.

- Parameters:
    - enabled : `bool`
- Return type: `Result<()>`

### `World::spawn_mob` {#World.spawn_mob}

```rust
pub fn spawn_mob(&self, dim: i32, type_name: &str, x: f64, y: f64, z: f64) -> Result<Entity>
```

Spawns a mob of type `type_name` at the given world coordinates in `dim`.

Returns the new entity handle, or an error that says what stood in the way: the
dimension, the chunk, a type no active behavior pack defines, or the spawner itself.

- Parameters:
    - dim : `i32`
    - type_name : `&str`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- Return type: `Result<Entity>`

### `World::spawn_entity_nbt` {#World.spawn_entity_nbt}

```rust
pub fn spawn_entity_nbt(
        &self,
        dim: i32,
        snbt: &str,
        pos: Option<(f64, f64, f64)>,
    ) -> Result<Entity>
```

Spawns an actor from full NBT, the inverse of [`Entity::snapshot`](entity.md#Entity.snapshot).

A given `pos` overrides the `Pos` inside the NBT. The engine allocates a new UniqueID,
so the id from the save is not reused.

- Parameters:
    - dim : `i32`
    - snbt : `&str`
    - pos : `Option<(f64, f64, f64)>`
- Return type: `Result<Entity>`

### `World::explode` {#World.explode}

```rust
pub fn explode(
        &self,
        dim: i32,
        x: f64,
        y: f64,
        z: f64,
        radius: f32,
        max_resistance: f32,
        source: Option<Entity>,
        fire: bool,
        breaks_blocks: bool,
        allow_underwater: bool,
    ) -> Result<()>
```

Detonates. A `source` of `None` means there is no source actor.

- Parameters:
    - dim : `i32`
    - x : `f64`
    - y : `f64`
    - z : `f64`
    - radius : `f32`
    - max_resistance : `f32`
    - source : `Option<Entity>`
    - fire : `bool`
    - breaks_blocks : `bool`
    - allow_underwater : `bool`
- Return type: `Result<()>`

### `World::spawn_particle` {#World.spawn_particle}

```rust
pub fn spawn_particle(&self, dim: i32, effect: &str, x: f64, y: f64, z: f64) -> Result<()>
```

A particle visible across the whole dimension. Showing it to one person only uses
[`crate::game::player::Player::spawn_particle`](player.md#Player.spawn_particle).

- Parameters:
    - dim : `i32`
    - effect : `&str`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- Return type: `Result<()>`

### `World::find_path` {#World.find_path}

```rust
pub fn find_path(&self, who: Entity, x: i32, y: i32, z: i32) -> Result<NbtValue>
```

Previews a route without moving the actor. `nodes` contains block positions;
`reached` is false if navigation stopped short of the requested cell.
Actors without navigation return an error.

- Parameters:
    - who : `Entity`
    - x : `i32`
    - y : `i32`
    - z : `i32`
- Return type: `Result<NbtValue>`

### `World::hold_chunks` {#World.hold_chunks}

```rust
pub fn hold_chunks(&self, dim: i32, from: (i32, i32), to: (i32, i32)) -> Result<ChunkHold>
```

Keeps the chunks that cover the block columns `from` to `to`, both as `(x, z)` and
inclusive, loaded and ticking whether or not a player is near.

They load over the next ticks; [`World::chunks_loaded`](world.md#World.chunks_loaded) says when they are there.

**Errors**
For a dimension that is not there and for a side longer than 255 chunks.

- Parameters:
    - dim : `i32`
    - from : `(i32, i32)`
    - to : `(i32, i32)`
- Return type: `Result<ChunkHold>`

### `World::hold_region` {#World.hold_region}

```rust
pub fn hold_region(&self, dim: i32, bounds: Bounds) -> Result<RegionHold>
```

Stops everything inside `bounds`: neighbor updates, scheduled and random ticks, block
entities, redstone, entities, liquids, pistons and explosions from outside, and hoppers
beside it. Pending ticks keep their distance and run out afterwards.

Players can still build and break inside, and commands, scripts and mods can write; no
update follows from it. A lever can be turned and takes effect at the end. Players and
what they ride move freely.

**Errors**
For a dimension that is not ready, a side longer than 1024 blocks, and hooks this
version of the game does not allow. Server thread only.

- Parameters:
    - dim : `i32`
    - bounds : `Bounds`
- Return type: `Result<RegionHold>`

### `World::block_entities_in` {#World.block_entities_in}

```rust
pub fn block_entities_in(&self, dim: i32, bounds: Aabb) -> Result<Vec<PositionI32>>
```

Lists the live block entity positions the engine finds for the box, in engine order.
The engine may include other positions in the same chunks. Filter the list for exact bounds.
Returns an empty list for no matches, or an error for invalid bounds or an unloaded dimension.

- Parameters:
    - dim : `i32`
    - bounds : `Aabb`
- Return type: `Result<Vec<PositionI32>>`

### `World::chunk_ticks` {#World.chunk_ticks}

```rust
pub fn chunk_ticks(
        &self,
        dim: i32,
        cx: i32,
        cz: i32,
        queue: TickQueue,
    ) -> Result<Vec<BlockTick>>
```

Reads the next-tick heap without advancing it. Sort by `(due, priority)` for display.

- Parameters:
    - dim : `i32`
    - cx : `i32`
    - cz : `i32`
    - queue : `TickQueue`
- Return type: `Result<Vec<BlockTick>>`

### `World::chunk_structures` {#World.chunk_structures}

```rust
pub fn chunk_structures(&self, dim: i32, cx: i32, cz: i32) -> Result<ChunkStructures>
```

Reads hardcoded spawn positions and structure-piece boxes without loading the chunk.

- Parameters:
    - dim : `i32`
    - cx : `i32`
    - cz : `i32`
- Return type: `Result<ChunkStructures>`

### `World::chunk_circuits` {#World.chunk_circuits}

```rust
pub fn chunk_circuits(&self, dim: i32, cx: i32, cz: i32) -> Result<Vec<PositionI32>>
```

Lists positions of active redstone components in a loaded chunk.

- Parameters:
    - dim : `i32`
    - cx : `i32`
    - cz : `i32`
- Return type: `Result<Vec<PositionI32>>`

### `World::circuit_component` {#World.circuit_component}

```rust
pub fn circuit_component(
        &self,
        dim: i32,
        pos: PositionI32,
    ) -> Result<Option<CircuitComponent>>
```

Reads a component and its graph links. A loaded block without a component yields `Ok(None)`.

- Parameters:
    - dim : `i32`
    - pos : `PositionI32`
- Return type: `Result<Option<CircuitComponent>>`

### `World::village_summaries` {#World.village_summaries}

```rust
pub fn village_summaries(&self, dim: i32) -> Result<Vec<VillageSummary>>
```

Reads village centers and bounds at engine precision, including on hosts with only the original village slot.

- Parameters:
    - dim : `i32`
- Return type: `Result<Vec<VillageSummary>>`

### `World::village_details` {#World.village_details}

```rust
pub fn village_details(&self, dim: i32, uuid: &str) -> Result<Option<VillageDetails>>
```

Reads residents, POI bindings and raid bounds. A village that has disappeared yields `Ok(None)`.

- Parameters:
    - dim : `i32`
    - uuid : `&str`
- Return type: `Result<Option<VillageDetails>>`

### `World::portal_records` {#World.portal_records}

```rust
pub fn portal_records(&self) -> Result<Vec<PortalRecord>>
```

Lists the live portal manager records across all dimensions.

- Return type: `Result<Vec<PortalRecord>>`

### `World::place` {#World.place}

```rust
pub fn place(&self, dim: i32, what: &Placement<'_>) -> Result<Placed>
```

Puts a saved box down as it was saved and keeps it that way while it settles.

Placing a block runs its own code, which can change what was written: a redstone wire
comes out dark. The host corrects every cell afterwards, gives redstone its saved inner
state and shows clients each block entity together with its block. For `hold_ticks` it
refuses every change inside, a player's too, and entities there stand still.

**Errors**
The dimension is not ready, a chunk is not loaded, a block is unknown, or the box is too
large or past the height limits. The reason is in the log, and nothing was written.

- Parameters:
    - dim : `i32`
    - what : `&Placement<'_>`
- Return type: `Result<Placed>`

### `World::redstone_snapshot` {#World.redstone_snapshot}

```rust
pub fn redstone_snapshot(&self, dim: i32, bounds: Bounds) -> Result<Vec<u8>>
```

Reads what the redstone in a box remembers and no block state shows: delay lines,
burnout counters, pulses, power levels and pending block ticks.

Take it in the same tick as the blocks, keep the bytes as they are and pass them to
[`World::place`](world.md#World.place) with a copy of the same box, at any position.

**Errors**
The dimension is not ready, a chunk is not loaded, or the box has more than
[`MAX_PLACE_CELLS`](world.md#MAX_PLACE_CELLS) cells.

- Parameters:
    - dim : `i32`
    - bounds : `Bounds`
- Return type: `Result<Vec<u8>>`

### `World::set_global_spawn_cap` {#World.set_global_spawn_cap}

```rust
pub fn set_global_spawn_cap(&self, cap: Option<u32>) -> Result<()>
```

Overrides the global natural spawn budget. `None` restores vanilla. The host releases the override on unload.

- Parameters:
    - cap : `Option<u32>`
- Return type: `Result<()>`

### `World::set_native_spawn_profile` {#World.set_native_spawn_profile}

```rust
pub fn set_native_spawn_profile(&self, dim: i32, profile_snbt: &str) -> Result<()>
```

Installs a data-only native natural-spawn candidate profile for one dimension.

The profile selects canonical entity identifiers already present in Bedrock's biome
spawn tables. Their behavior-pack spawn rules stay in the native engine, so brightness,
height, fluids, blocks, distance, difficulty, world age, placement, collision, density,
herd, caps and spawn events do not cross the Rust ABI on each attempt. The optional
`rules` object adds profile gates for brightness, height and surface/fluid kind.

Pass an empty string to remove this mod-owned profile. `{entries:[]}` suppresses natural
candidates in the dimension. The entity must have native spawn rules in the behavior pack;
this API does not construct unavailable Bedrock `MobSpawnRules` objects in Rust.

- Parameters:
    - dim : `i32`
    - profile_snbt : `&str`
- Return type: `Result<()>`

### `World::spawn_natural_mob` {#World.spawn_natural_mob}

```rust
pub fn spawn_natural_mob(
        &self,
        dim: i32,
        type_name: &str,
        floor: PositionI32,
    ) -> Result<crate::game::entity::Entity>
```

Spawns one mob of the requested type above a loaded floor using natural-spawn placement.
Bedrock offsets land mobs towards the block center and places aquatic mobs at the corner.

- Parameters:
    - dim : `i32`
    - type_name : `&str`
    - floor : `PositionI32`
- Return type: `Result<crate::game::entity::Entity>`

### `World::spawn_cluster` {#World.spawn_cluster}

```rust
pub fn spawn_cluster(
        &self,
        dim: i32,
        pos: PositionI32,
        global_cap: u32,
    ) -> Result<Vec<String>>
```

Attempts a natural herd at an explicit floor or below an air block. Empty means no mobs passed the rules.
`global_cap` is the caller's configured population limit (vanilla uses 200).

- Parameters:
    - dim : `i32`
    - pos : `PositionI32`
    - global_cap : `u32`
- Return type: `Result<Vec<String>>`

### `World::spawn_density` {#World.spawn_density}

```rust
pub fn spawn_density(&self, dim: i32, cx: i32, cz: i32) -> Result<SpawnDensity>
```

Refreshes and reads both natural spawning pools around a loaded chunk.

- Parameters:
    - dim : `i32`
    - cx : `i32`
    - cz : `i32`
- Return type: `Result<SpawnDensity>`

### `World::spawn_conditions` {#World.spawn_conditions}

```rust
pub fn spawn_conditions(&self, dim: i32, pos: PositionI32) -> Result<Option<SpawnConditions>>
```

Evaluates natural spawning rules at a ground block. `None` means it is not a spawn floor.

- Parameters:
    - dim : `i32`
    - pos : `PositionI32`
- Return type: `Result<Option<SpawnConditions>>`

### `World::override_spawn_caps` {#World.override_spawn_caps}

```rust
pub fn override_spawn_caps(
        &self,
        dim: i32,
        surface: bool,
        limits: [Option<f32>; 7],
    ) -> Result<()>
```

Overrides selected spawning categories, including in dimensions not yet initialized.
A `None` entry keeps the original category limit. Removing all overrides or unloading the mod restores the pool.

- Parameters:
    - dim : `i32`
    - surface : `bool`
    - limits : `[Option<f32>; 7]`
- Return type: `Result<()>`

### `World::set_spawn_density_caps` {#World.set_spawn_density_caps}

```rust
pub fn set_spawn_density_caps(&self, dim: i32, surface: bool, caps: [f32; 7]) -> Result<()>
```

Replaces one dimension's seven category caps. Read the previous caps through `Self::spawn_density`.

- Parameters:
    - dim : `i32`
    - surface : `bool`
    - caps : `[f32; 7]`
- Return type: `Result<()>`

## `IndexedScan` {#IndexedScan}

```rust
pub struct IndexedScan {
    /// Each distinct block state present in the region, stored once.
    pub palette: Vec<PaletteEntry>,
    /// One entry per scanned cell, referring to `palette` by index.
    pub cells: Vec<BlockCell>,
}
```

The result of one [`World::scan_indexed`](world.md#World.scan_indexed): every distinct block state once, and one
small cell per position. A region of a million stone cells holds one `String` pair here
where [`Scan`](world.md#Scan) holds two million.

- Implements: `Debug`, `Clone`, `Default`

### `IndexedScan::block_of` {#IndexedScan.block_of}

```rust
pub fn block_of(&self, cell: &BlockCell) -> Option<&PaletteEntry>
```

The palette entry of a cell.

- Parameters:
    - cell : `&BlockCell`
- Return type: `Option<&PaletteEntry>`

### `IndexedScan::palette_specs` {#IndexedScan.palette_specs}

```rust
pub fn palette_specs(&self) -> Vec<&str>
```

The palette as block specs, the shape [`World::set_blocks`](world.md#World.set_blocks) takes.

- Return type: `Vec<&str>`

### `IndexedScan::non_air_count` {#IndexedScan.non_air_count}

```rust
pub fn non_air_count(&self) -> usize
```

Cells that are not air, by palette name.
Counts scanned cells whose block is not air.

- Return type: `usize`

## `Scan` {#Scan}

```rust
pub struct Scan {
    /// Blocks found in the scanned region.
    pub blocks: Vec<BlockInfo>,
    /// Actors found in the scanned region.
    pub entities: Vec<EntityInfo>,
}
```

The result of one scan.

- Implements: `Debug`, `Clone`, `Default`, `PartialEq`

### `Scan::block_map` {#Scan.block_map}

```rust
pub fn block_map(&self) -> std::collections::HashMap<PositionI32, &BlockInfo>
```

Indexes a block by coordinate.

It rebuilds a table on every call, so it does not belong in a loop, where it is O(n^2).
Repeated lookups keep the returned value. The ABI does not guarantee the traversal
order of the sink, so a position cannot be computed from an index.

- Return type: `std::collections::HashMap<PositionI32, &BlockInfo>`

### `Scan::non_air_count` {#Scan.non_air_count}

```rust
pub fn non_air_count(&self) -> usize
```

Counts scanned blocks that are not air.

- Return type: `usize`

### `Scan::entity_count` {#Scan.entity_count}

```rust
pub fn entity_count(&self) -> usize
```

How many actors fell inside this region.

- Return type: `usize`

## `DecorationWatch` {#DecorationWatch}

```rust
pub struct DecorationWatch(/* private */);
```

Collects decoration data for this mod until dropped. Drain it regularly on the server thread.

- Implements: `Drop`

### `DecorationWatch::start` {#DecorationWatch.start}

```rust
pub fn start() -> Result<Self>
```

Starts an independent stream. One stream per mod can be active.

- Return type: `Result<Self>`

### `DecorationWatch::start_lossless` {#DecorationWatch.start_lossless}

```rust
pub fn start_lossless() -> Result<Self>
```

Retains all completed passes until `Self::take` or drop, including large generation bursts.
Drain on the server thread each tick to release the memory held by unread passes.

- Return type: `Result<Self>`

### `DecorationWatch::take` {#DecorationWatch.take}

```rust
pub fn take(&self) -> Result<Vec<Decoration>>
```

Drains the completed passes since the last read. Generation continues while consumers process them.
A watch created with `Self::start` reports an error and resets its window after 4096 unread
passes are exceeded. `Self::start_lossless` retains them all.

- Return type: `Result<Vec<Decoration>>`

## `EntityInfo` {#EntityInfo}

```rust
pub struct EntityInfo {
    /// The cell the actor is in, its position floored.
    pub cell: PositionI32,
    /// Namespaced actor type identifier.
    pub type_name: String,
    /// The full NBT of `Actor::save`.
    pub snbt: String,
}
```

One actor that fell inside the region during a scan.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`

## `PaletteEntry` {#PaletteEntry}

```rust
pub struct PaletteEntry {
    /// Namespaced block identifier for this palette entry.
    pub name: String,
    /// The full block serialization, name + states + version, as SNBT.
    pub snbt: String,
}
```

One distinct block state met by [`World::scan_indexed`](world.md#World.scan_indexed).

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`

## `BlockCell` {#BlockCell}

```rust
pub struct BlockCell {
    /// World block coordinate represented by this cell.
    pub pos: PositionI32,
    /// Index into the palette associated with this scan or write.
    pub index: u32,
}
```

One cell of [`World::scan_indexed`](world.md#World.scan_indexed) or [`World::set_blocks`](world.md#World.set_blocks): a position and an index
into the palette that travels with it.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

## `VillageInfo` {#VillageInfo}

```rust
pub struct VillageInfo {
    /// Engine identifier of the village.
    pub uuid: String,
    /// Block containing the center. [`VillageSummary::center`] preserves half-block coordinates.
    pub center: PositionI32,
    /// Bounding box rounded outward to block coordinates.
    pub bounds: Bounds,
    /// Number of entries in the unclaimed POI stacks.
    pub poi_count: i32,
}
```

One village.

- Implements: `Debug`, `Clone`, `PartialEq`, `From`

## `StructureInfo` {#StructureInfo}

```rust
pub struct StructureInfo {
    /// Namespaced structure kind, such as a stronghold or monument.
    pub kind: String,
    /// Bounding box occupied by the structure.
    pub bounds: Bounds,
}
```

One hardcoded generation area: a stronghold, a witch hut, an ocean monument or a
pillager outpost.

- Implements: `Debug`, `Clone`, `PartialEq`

## `GameRuleValue` {#GameRuleValue}

```rust
pub enum GameRuleValue {
        /// A boolean game-rule value.
        Bool(bool),
        /// An integer game-rule value.
        Int(i64),
        /// A floating-point game-rule value.
        Float(f64),
}
```

The value of one game rule.

- Implements: `Debug`, `Clone`, `PartialEq`

## `SleepStatus` {#SleepStatus}

```rust
pub struct SleepStatus {
    /// Whether the world currently considers the required players asleep.
    pub sleeping: bool,
    /// Number of players counted toward the sleep check.
    pub total_players: i32,
    /// Number of players currently sleeping.
    pub active_sleeping: i32,
}
```

The sleep status, from `level_get_sleep_status`.

- Implements: `Debug`, `Clone`, `Copy`, `Default`, `PartialEq`, `Eq`

## `Box3D` {#Box3D}

```rust
pub type Box3D = (PositionI32, PositionI32);
```

A cuboid in whole cells, as `(min, max)`.

## `FeaturePlacement` {#FeaturePlacement}

```rust
pub struct FeaturePlacement {
    /// Spring, fire, glowstone, mushroom, ore, scattered_ore, end_island, chorus or end_gateway.
    pub kind: String,
    /// World position supplied to the generator.
    pub pos: PositionI32,
    /// Placed block type for mushrooms and ores.
    pub block: Option<String>,
    /// Block at the start position before glowstone generation.
    pub at: Option<String>,
    /// Block above the start position before glowstone generation.
    pub above: Option<String>,
    /// Root position for an outermost chorus placement.
    pub root: Option<PositionI32>,
    /// Island layer radii in descending Y order, evaluated with a copy of the placement RNG.
    #[serde(default)]
    pub layer_radii: Vec<f32>,
    /// Scattered ore candidates within six blocks of the origin.
    #[serde(default)]
    pub samples: Vec<OreSample>,
}
```

Input to a feature placement in one decoration pass, in execution order.

- Implements: `Debug`, `Clone`, `Deserialize`

## `OreSample` {#OreSample}

```rust
pub struct OreSample {
    /// Predicted block position in world coordinates.
    pub pos: PositionI32,
    /// Whether the position shifted by the origin-to-candidate chunk delta is solid inside the origin chunk.
    pub neighbor_test_solid: bool,
}
```

One position visited by the scattered ore feature's random walk.

- Implements: `Debug`, `Clone`, `Deserialize`

## `Decoration` {#Decoration}

```rust
pub struct Decoration {
    /// Dimension identifier, currently Nether or End.
    pub dim: i32,
    /// Decorated chunk coordinates.
    pub chunk: [i32; 2],
    /// Saved flags at entry for the 3 by 3 neighborhood, ordered by increasing Z then X.
    pub saved: [bool; 9],
    /// The result returned by the engine generator.
    pub completed: bool,
    /// Ordered placement inputs recorded during the pass.
    pub features: Vec<FeaturePlacement>,
}
```

One completed generator call. Several passes may refer to the same chunk.

- Implements: `Debug`, `Clone`, `Deserialize`

## `ChunkHold` {#ChunkHold}

```rust
pub struct ChunkHold {
    // private fields
}
```

Chunks that stay loaded and ticking while this value lives.

Dropping it lets them unload as they would have without it, and so does unloading the mod.
Nothing is saved with the world. Server thread only, dropping it included.

- Implements: `Debug`, `Drop`

## `RegionHold` {#RegionHold}

```rust
pub struct RegionHold {
    // private fields
}
```

A box of blocks in which nothing updates while this value lives.

Dropping it lets everything run on from where it stood, and so does unloading the mod or
closing the world. It may be dropped on any thread.

- Implements: `Debug`, `Drop`

## `TickQueue` {#TickQueue}

```rust
pub enum TickQueue {
        /// Block updates explicitly scheduled for a later tick.
        Scheduled,
        /// Updates stored in the chunk's random tick queue.
        Random,
}
```

The two independent block queues maintained by each loaded chunk.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`, `Eq`

## `BlockTick` {#BlockTick}

```rust
pub struct BlockTick {
    /// World-space block position.
    pub pos: PositionI32,
    /// Namespaced block identifier.
    pub block: String,
    /// Absolute level tick at which this entry becomes eligible.
    pub due: u64,
    /// Engine ordering offset for entries due on the same tick.
    pub priority: i32,
    /// Whether this entry was marked for removal.
    pub removed: bool,
}
```

One pending entry, including entries marked for removal by the engine.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`, `Deserialize`

## `ChunkStructures` {#ChunkStructures}

```rust
pub struct ChunkStructures {
    /// Individual hardcoded structure spawning positions.
    pub spawn_positions: Vec<PositionI32>,
    /// Structure-piece boxes from this chunk's component registry, with inclusive endpoints.
    pub pieces: Vec<Bounds>,
}
```

Structure metadata stored in a loaded chunk.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`, `Deserialize`

## `CircuitSource` {#CircuitSource}

```rust
pub struct CircuitSource {
    /// Block position of the source component.
    pub pos: PositionI32,
    /// Strength lost along the link.
    pub dampening: i32,
    /// Whether the source powers the component directly.
    pub direct: bool,
    /// Current source strength, or `None` for a link awaiting removal.
    pub strength: Option<i32>,
}
```

An incoming link in the engine's redstone circuit graph.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`, `Deserialize`

## `CircuitComponent` {#CircuitComponent}

```rust
pub struct CircuitComponent {
    /// Current strength reported by this component.
    pub strength: i32,
    /// Engine facing code.
    pub direction: u8,
    /// Whether this component is secondarily powered.
    pub secondary: bool,
    /// Whether consumers can power this component.
    pub consumer: bool,
    /// Whether this component can interrupt power.
    pub stops_power: bool,
    /// Whether this is a half pulse.
    pub half_pulse: bool,
    /// Upstream components in engine order.
    pub sources: Vec<CircuitSource>,
    /// Positions in this component's downstream association list.
    pub associated: Vec<PositionI32>,
}
```

Live circuit state at one position, including the graph used to propagate power.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`, `Deserialize`

## `VillageSummary` {#VillageSummary}

```rust
pub struct VillageSummary {
    /// Persistent village UUID.
    pub uuid: String,
    /// Midpoint of the village bounds in blocks.
    pub center: PositionF64,
    /// Exact village bounds in world space.
    pub bounds: Aabb,
    /// Entries in the unclaimed POI stacks. Claimed links are available in [`VillageDetails`].
    pub unclaimed_poi_count: i32,
}
```

Summary of one loaded village, preserving the engine's fractional coordinates.

- Implements: `Debug`, `Clone`, `PartialEq`

## `Dweller` {#Dweller}

```rust
pub struct Dweller {
    /// Actor unique ID, even when the actor is unloaded.
    pub actor: i64,
    /// Bedrock dweller role index.
    pub role: u8,
    /// Village manager's last saved block position.
    pub last_pos: PositionI32,
    /// Last tick recorded for the resident.
    pub last_tick: u64,
}
```

A resident in one of the four village role tables.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`, `Deserialize`

## `PointOfInterest` {#PointOfInterest}

```rust
pub struct PointOfInterest {
    /// Location of the point of interest.
    pub pos: PositionI32,
    /// Bedrock POI type (0 bed, 1 meeting area, 2 job site).
    pub kind: i32,
    /// Registered POI name.
    pub name: String,
    /// Unique ID of the claiming actor, absent for an unclaimed entry.
    pub owner: Option<i64>,
    /// Index in the resident's binding array or the manager's unclaimed stacks.
    pub slot: u8,
    /// Number of owners recorded on the POI itself.
    pub owner_count: u64,
    /// Maximum number of owners.
    pub capacity: u64,
    /// Radius recorded by the village manager.
    pub radius: f32,
    /// Selection weight.
    pub weight: u64,
}
```

One claimed or unclaimed POI entry. A shared POI can appear under multiple actors.

- Implements: `Debug`, `Clone`, `PartialEq`, `Deserialize`

## `VillageDetails` {#VillageDetails}

```rust
pub struct VillageDetails {
    /// Static raid bounds in world coordinates.
    pub raid_bounds: Aabb,
    /// Residents, grouped by their role field.
    pub dwellers: Vec<Dweller>,
    /// Live POI entries, omitting expired weak links.
    pub points_of_interest: Vec<PointOfInterest>,
}
```

Details read from one village on demand.

- Implements: `Debug`, `Clone`, `PartialEq`, `Deserialize`

## `PortalRecord` {#PortalRecord}

```rust
pub struct PortalRecord {
    /// Dimension containing the portal.
    pub dimension: i32,
    /// Base block position.
    pub pos: PositionI32,
    /// Width recorded by the engine.
    pub span: i8,
    /// Direction increment on the x axis.
    pub x_step: i8,
    /// Direction increment on the z axis.
    pub z_step: i8,
}
```

One record maintained by the portal manager.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`, `Deserialize`

## `Placement` {#Placement}

```rust
pub struct Placement<'a> {
    /// Where the lowest corner of the box comes to.
    pub at: (i32, i32, i32),
    /// Blocks along x, y and z, as saved.
    pub size: (i32, i32, i32),
    /// Block specs, as [`World::set_blocks`] takes them.
    pub palette: &'a [&'a str],
    /// Per cell the palette index of the block and of the one sharing its cell, such as water.
    /// `-1` leaves the block that is there; a cell with a block of its own and `-1` beside it
    /// loses the water it had.
    pub cells: &'a [[i32; 2]],
    /// SNBT of block entities by cell. Their own coordinates are filled in; any other position
    /// inside has to be the one it has in the new place.
    pub block_entities: &'a [(u32, String)],
    /// What [`World::redstone_snapshot`] returned for the box this was saved from, or empty.
    pub redstone: &'a [u8],
    /// How long nothing may change the box afterwards, up to [`MAX_HOLD_TICKS`] game ticks.
    pub hold_ticks: u32,
    /// Tells the blocks on both sides of the box's faces about each other once that time is
    /// over. Without it nothing beside the box is updated.
    pub notify: bool,
    /// Quarter turns, clockwise seen from above, 0 to 3. Everything else here is given as
    /// saved; the host turns it, blocks included. An odd turn swaps the box's x and z.
    pub rotation: u8,
}
```

A saved box of blocks for [`World::place`](world.md#World.place).

Cells count as in a Bedrock structure file: `(x * size.1 + y) * size.2 + z` from the lowest
corner of the box as it was saved.

- Implements: `Clone`, `Copy`, `Debug`

## `Placed` {#Placed}

```rust
pub struct Placed {
    /// Cells that held something else before.
    pub written: usize,
    /// Cells the placing code had altered and that were put right.
    pub corrected: usize,
    /// The corrected cells by block name.
    pub altered: BTreeMap<String, usize>,
    /// Blocks that still differ from the saved ones.
    pub wrong: usize,
    /// Redstone components given their saved state.
    pub components: usize,
    /// Redstone components set from what their blocks show.
    pub derived: usize,
    /// Derived components, by block name, that will change at once: they were running when
    /// saved, or get power from outside.
    pub restless: BTreeMap<String, usize>,
    /// Saved redstone components with no counterpart in the world.
    pub unmatched: usize,
    /// Pending block ticks queued again.
    pub ticks: usize,
    /// Block entities filled in.
    pub block_entities: usize,
    /// Saved block entities whose cell has none.
    pub without_entity: usize,
    /// `saved`, `none` or `unreadable`, for the redstone snapshot.
    pub memory: String,
}
```

What [`World::place`](world.md#World.place) did.

- Implements: `Clone`, `Debug`, `Default`, `PartialEq`, `Eq`, `Deserialize`

## `SpawnPool` {#SpawnPool}

```rust
pub struct SpawnPool {
    /// Animal, monster, water animal, villager, ambient, cat and pillager counts, in that order.
    pub counts: [i32; 7],
    /// Dimension limits in the same category order. Limits may be fractional.
    pub caps: [f32; 7],
    /// Current counts keyed by canonical entity identifier.
    pub by_type: BTreeMap<String, i32>,
}
```

Counters for one side of the chunk spawning pool.

- Implements: `Debug`, `Clone`, `PartialEq`, `Deserialize`

## `SpawnDensity` {#SpawnDensity}

```rust
pub struct SpawnDensity {
    /// Global spawnable mob tick count.
    pub active: u32,
    /// Surface pool counters and limits.
    pub surface: SpawnPool,
    /// Underground pool counters and limits.
    pub underground: SpawnPool,
}
```

Density counters refreshed for one loaded chunk.

- Implements: `Debug`, `Clone`, `PartialEq`, `Deserialize`

## `SpawnCandidate` {#SpawnCandidate}

```rust
pub struct SpawnCandidate {
    /// Canonical entity identifier.
    pub name: String,
    /// Weight relative to other matching rules.
    pub weight: i32,
    /// Whether the engine would accept the block immediately above the floor.
    pub position_ok: bool,
    /// Per-type cap on the surface. Negative means unlimited.
    pub surface_cap: i32,
    /// Per-type cap underground. Negative means unlimited.
    pub underground_cap: i32,
}
```

A biome spawn rule which passed the environmental checks.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`, `Deserialize`

## `SpawnConditions` {#SpawnConditions}

```rust
pub struct SpawnConditions {
    /// Whether this is the first spawn floor from the top of the column.
    pub surface: bool,
    /// Whether the spawning space meets the water requirement.
    pub water: bool,
    /// Whether the spawning space meets the bubble column requirement.
    pub bubble: bool,
    /// Whether the spawning space meets the lava requirement.
    pub lava: bool,
    /// Brightness used to evaluate the biome rules.
    pub brightness: i32,
    /// Biome at the native selection position: the feet for land, the supplied floor for water or lava.
    pub biome: String,
    /// Matching rules in engine order.
    pub candidates: Vec<SpawnCandidate>,
}
```

Conditions evaluated at a specific spawn floor.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`, `Deserialize`

## Constants {#constants}

| Name | Value | Description |
|---|---|---|
| <span id="MAX_FILL_VOLUME"></span>`MAX_FILL_VOLUME` | `32_768` | The volume cap of one `/fill` command, which [`split_box`](world.md#fn.split_box) cuts by. Exceeding it fails the whole command: not a few cells short, but not one cell filled. [`World::fill_region`](world.md#World.fill_region) takes up to 2^24 cells at once. |
| <span id="MAX_PLACE_CELLS"></span>`MAX_PLACE_CELLS` | `1 << 20` | The most cells one [`World::place`](world.md#World.place) or [`World::redstone_snapshot`](world.md#World.redstone_snapshot) takes. |
| <span id="MAX_HOLD_TICKS"></span>`MAX_HOLD_TICKS` | `1200` | The longest a placement can be held afterwards, in game ticks. |
