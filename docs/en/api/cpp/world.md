# World

??? note "Section notes in abi.h"

    **Appended**

    **§A world read/write & clock**

    **§C actors (players resolve here too, via player\_resolve)**

    **§I NBT binary, KvDb (thread-safe), system & server info**

    **Level: biome, spawn, save, weather, path, sleep (dedicated fns)**

    **Same-toolchain fast lane, appended and struct\_size-gated.**

    Five slots appended without touching `PIER_ABI_VERSION`: a pure append is not a version change, and `struct_size` is the precise gate.

    Both directions hold. A new loader running an old mod: the old table is a byte-identical prefix of the new one, the mod cannot reach these five slots, and it works unchanged. A new mod on an old loader: SDK runtime init compares `struct_size`, finds the loader's table shorter than the one it was compiled against, and refuses to load. That is the right outcome, since a mod that reads the `lane_publish` cell on a loader without it would read out of bounds.

    In short: the version number tracks "semantics changed", `struct_size` tracks "the table grew". This change is only the latter.

    See the long comment at PierLaneDesc above. In one line: service is the cross-language (name, JSON) -&gt; JSON channel, while this is a direct function-table call that holds only when both sides were built by the same toolchain; a fingerprint mismatch yields no pointer and the consumer falls back to service.

    Server thread only.

    **Appended slots. Added at the tail only, guarded by struct\_size.**

    Removing an actor and healing one already exist as `actor_action`'s `AACT_DESPAWN` and `AACT_HEAL`. A separate slot would do the same job twice, and two implementations eventually drift.

    Actor enumeration already exists as `list_actors` (everything in a dimension, with type names); combined with `actor_get_num` for positions it filters to a box. An `actors_in_box` slot would do the same job twice, and two implementations eventually drift.

    **Appended: the liquid layer (waterlogged blocks).**

    In Bedrock, waterlogging is not a block state but a second block in the same cell: stairs, fences or coral in the main layer and water in the liquid layer. `get_block` and `set_block` see the main layer only, so copying and pasting waterlogged stairs loses all the water: the main layer is exactly right and the other layer is missing.

    These two slots expose the liquid layer. An empty layer reads back as "minecraft:air".

    **Appended: bulk block reads and writes**

    **World state readers. Server thread only.**

    **Host information. Thread-safe.**

    World snapshots. Server thread. A successful call sinks one UTF-8 JSON value. False indicates an unavailable world or chunk, invalid arguments, or a null sink. Chunk queries never load a chunk. The snapshot is independent of later world changes.

## Slots {#slots}

### `spawn_particle` {#spawn_particle}

```c
bool (*spawn_particle)(int32_t dimension, PierStr effect_name, double x, double y, double z);
```

Spawn a particle effect at a world coordinate. Used to outline a selection box edge-by-edge. Server thread only. Returns false if the level/dimension is not ready.

```text
dimension   : 0 = overworld, 1 = nether, 2 = the end.
effect_name : e.g. "minecraft:basic_flame_particle" or
              "minecraft:redstone_wire_dust_particle".
```

- Call: `api->spawn_particle(dimension, effect_name, x, y, z)`
- Parameters:
    - dimension : `int32_t`
    - effect_name : `PierStr`
    - x : `double`
    - y : `double`
    - z : `double`
- Return type: `bool`
- Section of abi.h: Appended
- Position in the table: slot 13, counting from 0
- Callers in each binding:
    - Rust: [`World::spawn_particle`](../rust/world.md#World.spawn_particle)
    - Go: [`SpawnParticle`](../go/world.md#SpawnParticle), [`Raw.SpawnParticle`](../go/raw.md#Raw.SpawnParticle)
    - Zig: [`world.spawnParticle`](../zig/world.md#world.spawnParticle)

### `scan_region` {#scan_region}

```c
bool (*scan_region)(
    int32_t dimension,
    int32_t x1,
    int32_t y1,
    int32_t z1,
    int32_t x2,
    int32_t y2,
    int32_t z2,
    void* ctx,
    PierBlockSink blocks_sink,
    PierEntitySink entities_sink
);
```

Scan a cuboid region, corners inclusive (order-independent). For every cell in the box, `blocks_sink` is called with the block name + full SNBT. For every entity whose position lies within the box, `entities_sink` is called with the containing cell and the entity's SNBT. Both sinks run synchronously within this call; nothing is retained afterwards. Server thread only. Returns false if the level/dimension is not ready.

- Call: `api->scan_region(dimension, x1, y1, z1, x2, y2, z2, ctx, blocks_sink, entities_sink)`
- Parameters:
    - dimension : `int32_t`
    - x1 : `int32_t`
    - y1 : `int32_t`
    - z1 : `int32_t`
    - x2 : `int32_t`
    - y2 : `int32_t`
    - z2 : `int32_t`
    - ctx : `void*`
    - blocks_sink : `PierBlockSink`
    - entities_sink : `PierEntitySink`
- Return type: `bool`
- Section of abi.h: Appended
- Position in the table: slot 15, counting from 0
- Callers in each binding:
    - Rust: [`World::scan`](../rust/world.md#World.scan), [`World::scan_with`](../rust/world.md#World.scan_with)
    - Go: [`ScanRegion`](../go/world.md#ScanRegion)
    - Zig: [`world.scan`](../zig/world.md#world.scan)

### `get_block` {#get_block}

```c
bool (*get_block)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierBlockSink sink);
```

Read one block: sink called once with (x,y,z, type name, full SNBT).

- Call: `api->get_block(dim, x, y, z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierBlockSink`
- Return type: `bool`
- Section of abi.h: §A world read/write & clock
- Position in the table: slot 16, counting from 0
- Callers in each binding:
    - Rust: [`Block::read`](../rust/block.md#Block.read)
    - Go: [`GetBlock`](../go/world.md#GetBlock), [`BlockAt.Info`](../go/block.md#BlockAt.Info)
    - Zig: [`world.getBlock`](../zig/world.md#world.getBlock)

### `set_block` {#set_block}

```c
bool (*set_block)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr block_spec);
```

Place a block natively (`BlockSource::setBlock`, DEFAULT update flags). `block_spec` = "minecraft:stone" / "stone" (default state) or a full {name,states,...} SNBT. Unknown names fail instead of placing a placeholder.

- Call: `api->set_block(dim, x, y, z, block_spec)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - block_spec : `PierStr`
- Return type: `bool`
- Section of abi.h: §A world read/write & clock
- Position in the table: slot 17, counting from 0
- Callers in each binding:
    - Rust: [`Block::set`](../rust/block.md#Block.set)
    - Go: [`BlockAt.Set`](../go/block.md#BlockAt.Set), [`Raw.SetBlock`](../go/raw.md#Raw.SetBlock)
    - Zig: [`world.setBlock`](../zig/world.md#world.setBlock)

### `get_time` {#get_time}

```c
bool (*get_time)(int64_t* out);
```

World time (`Level::getTime`).

- Call: `api->get_time(out)`
- Parameters:
    - out : `int64_t*`
- Return type: `bool`
- Section of abi.h: §A world read/write & clock
- Position in the table: slot 18, counting from 0
- Callers in each binding:
    - Rust: [`World::time`](../rust/world.md#World.time)
    - Go: [`Time`](../go/world.md#Time), [`Raw.GetTime`](../go/raw.md#Raw.GetTime)
    - Zig: [`world.time`](../zig/world.md#world.time)

### `set_time` {#set_time}

```c
bool (*set_time)(int64_t t);
```

Set world time natively (`Level::setTime`).

- Call: `api->set_time(t)`
- Parameters:
    - t : `int64_t`
- Return type: `bool`
- Section of abi.h: §A world read/write & clock
- Position in the table: slot 19, counting from 0
- Callers in each binding:
    - Rust: [`World::set_time`](../rust/world.md#World.set_time)
    - Go: [`SetTime`](../go/world.md#SetTime), [`Raw.SetTime`](../go/raw.md#Raw.SetTime)
    - Zig: [`world.setTime`](../zig/world.md#world.setTime)

### `set_weather` {#set_weather}

```c
bool (*set_weather)(int32_t weather);
```

0=clear 1=rain 2=thunder, native (`Level::updateWeather`).

- Call: `api->set_weather(weather)`
- Parameters:
    - weather : `int32_t`
- Return type: `bool`
- Section of abi.h: §A world read/write & clock
- Position in the table: slot 20, counting from 0
- Callers in each binding:
    - Rust: [`World::set_weather`](../rust/world.md#World.set_weather)
    - Go: [`SetWeather`](../go/world.md#SetWeather), [`Raw.SetWeather`](../go/raw.md#Raw.SetWeather)
    - Zig: [`world.setWeather`](../zig/world.md#world.setWeather)

### `explode` {#explode}

```c
bool (*explode)(
    int32_t dim,
    double x,
    double y,
    double z,
    float radius,
    float max_resistance,
    PierActorId source,
    bool fire,
    bool breaks_blocks,
    bool allow_underwater
);
```

`Level::explode`. source may be 0 (no source actor).

- Call: `api->explode(dim, x, y, z, radius, max_resistance, source, fire, breaks_blocks, allow_underwater)`
- Parameters:
    - dim : `int32_t`
    - x : `double`
    - y : `double`
    - z : `double`
    - radius : `float`
    - max_resistance : `float`
    - source : `PierActorId`
    - fire : `bool`
    - breaks_blocks : `bool`
    - allow_underwater : `bool`
- Return type: `bool`
- Section of abi.h: §C actors (players resolve here too, via player\_resolve)
- Position in the table: slot 38, counting from 0
- Callers in each binding:
    - Rust: [`World::explode`](../rust/world.md#World.explode)
    - Go: [`Explode`](../go/world.md#Explode), [`Raw.Explode`](../go/raw.md#Raw.Explode)
    - Zig: [`world.explode`](../zig/world.md#world.explode)

### `get_difficulty` {#get_difficulty}

```c
bool (*get_difficulty)(int32_t* out);
```

!!! note "Group note"

    Server / world-level settings.

`Level::getDifficulty`

- Call: `api->get_difficulty(out)`
- Parameters:
    - out : `int32_t*`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 72, counting from 0
- Callers in each binding:
    - Rust: [`World::difficulty`](../rust/world.md#World.difficulty)
    - Go: [`Difficulty`](../go/world.md#Difficulty), [`Raw.GetDifficulty`](../go/raw.md#Raw.GetDifficulty)
    - Zig: [`world.difficulty`](../zig/world.md#world.difficulty)

### `set_difficulty` {#set_difficulty}

```c
bool (*set_difficulty)(int32_t d);
```

!!! note "Group note"

    Server / world-level settings.

native `Level::setDifficulty`

- Call: `api->set_difficulty(d)`
- Parameters:
    - d : `int32_t`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 73, counting from 0
- Callers in each binding:
    - Rust: [`World::set_difficulty`](../rust/world.md#World.set_difficulty)
    - Go: [`SetDifficulty`](../go/world.md#SetDifficulty), [`Raw.SetDifficulty`](../go/raw.md#Raw.SetDifficulty)
    - Zig: [`world.setDifficulty`](../zig/world.md#world.setDifficulty)

### `get_seed` {#get_seed}

```c
bool (*get_seed)(int64_t* out);
```

!!! note "Group note"

    Server / world-level settings.

`Level::getLevelSeed64`

- Call: `api->get_seed(out)`
- Parameters:
    - out : `int64_t*`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 74, counting from 0
- Callers in each binding:
    - Rust: [`World::seed`](../rust/world.md#World.seed)
    - Go: [`Seed`](../go/world.md#Seed), [`Raw.GetSeed`](../go/raw.md#Raw.GetSeed)
    - Zig: [`world.seed`](../zig/world.md#world.seed)

### `game_rule_get` {#game_rule_get}

```c
bool (*game_rule_get)(PierStr name, void* ctx, PierStrSink sink);
```

!!! note "Group note"

    Server / world-level settings.

out sink receives SNBT {type:"bool"|"int"|"float", value:…}; false if unknown rule.

- Call: `api->game_rule_get(name, ctx, sink)`
- Parameters:
    - name : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 75, counting from 0
- Callers in each binding:
    - Rust: [`World::game_rule`](../rust/world.md#World.game_rule)
    - Go: [`GameRule`](../go/world.md#GameRule), [`Raw.GameRuleGet`](../go/raw.md#Raw.GameRuleGet)
    - Zig: [`world.gameRule`](../zig/world.md#world.gameRule)

### `game_rule_set` {#game_rule_set}

```c
bool (*game_rule_set)(PierStr name, PierStr value);
```

!!! note "Group note"

    Server / world-level settings.

/gamerule

- Call: `api->game_rule_set(name, value)`
- Parameters:
    - name : `PierStr`
    - value : `PierStr`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 76, counting from 0
- Callers in each binding:
    - Rust: [`World::set_game_rule`](../rust/world.md#World.set_game_rule)
    - Go: [`SetGameRule`](../go/world.md#SetGameRule), [`Raw.GameRuleSet`](../go/raw.md#Raw.GameRuleSet)
    - Zig: [`world.setGameRule`](../zig/world.md#world.setGameRule)

### `spawn_particle_for` {#spawn_particle_for}

```c
bool (*spawn_particle_for)(
    PierPlayerSel sel, int32_t dimension, PierStr effect_name, double x, double y, double z);
```

!!! note "Group note"

    Per-player particle packet (additive, gated by `struct_size`). Sends a SpawnParticleEffectPacket ONLY to the resolved player (`Player::sendNetworkPacket`) instead of `Level::spawnParticleEffect`'s dimension-wide broadcast — other clients never receive it. `dimension` is the vanilla dimension id carried in the packet; pass the dimension the coordinates refer to (normally the player's own — clients don't render particles for another dimension). False if the player is offline / can't be resolved.

- Call: `api->spawn_particle_for(sel, dimension, effect_name, x, y, z)`
- Parameters:
    - sel : `PierPlayerSel`
    - dimension : `int32_t`
    - effect_name : `PierStr`
    - x : `double`
    - y : `double`
    - z : `double`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 78, counting from 0
- Callers in each binding:
    - Rust: [`Player::spawn_particle`](../rust/player.md#Player.spawn_particle)
    - Go: [`Player.ShowParticle`](../go/player.md#Player.ShowParticle), [`Raw.SpawnParticleFor`](../go/raw.md#Raw.SpawnParticleFor)
    - Zig: [`world.spawnParticleFor`](../zig/world.md#world.spawnParticleFor)

### `villages` {#villages}

```c
void (*villages)(int32_t dimension, void* ctx, PierStrSink snbt_sink);
```

!!! note "Group note"

    Read-only world-data queries (additive, gated by `struct_size`). Both stream one SNBT object per result through the sink; observational only. Server thread only.

Enumerate villages in a dimension. Each: {uuid, center:\[x,y,z\], bounds:{min,max}, `poi_count`}.

- Call: `api->villages(dimension, ctx, snbt_sink)`
- Parameters:
    - dimension : `int32_t`
    - ctx : `void*`
    - snbt_sink : `PierStrSink`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 89, counting from 0
- Callers in each binding:
    - Rust: [`World::try_villages`](../rust/world.md#World.try_villages), [`World::villages`](../rust/world.md#World.villages), [`World::village_summaries`](../rust/world.md#World.village_summaries)
    - Go: [`Villages`](../go/world.md#Villages), [`Raw.Villages`](../go/raw.md#Raw.Villages)
    - Zig: [`world.villages`](../zig/world.md#world.villages)

### `structures_near` {#structures_near}

```c
void (*structures_near)(
    int32_t dimension, int32_t x, int32_t y, int32_t z, int32_t radius, void* ctx,
    PierStrSink snbt_sink);
```

!!! note "Group note"

    Read-only world-data queries (additive, gated by `struct_size`). Both stream one SNBT object per result through the sink; observational only. Server thread only.

Hardcoded spawn areas (nether fortress / witch hut / ocean monument / pillager outpost) whose chunks intersect a radius around (x,y,z). Each: {type, bounds:{min,max}}. Only LOADED chunks are inspected — a read-only query never force-loads.

- Call: `api->structures_near(dimension, x, y, z, radius, ctx, snbt_sink)`
- Parameters:
    - dimension : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - radius : `int32_t`
    - ctx : `void*`
    - snbt_sink : `PierStrSink`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 90, counting from 0
- Callers in each binding:
    - Rust: [`World::try_structures_near`](../rust/world.md#World.try_structures_near), [`World::structures_near`](../rust/world.md#World.structures_near)
    - Go: [`StructuresNear`](../go/world.md#StructuresNear), [`Raw.StructuresNear`](../go/raw.md#Raw.StructuresNear)
    - Zig: [`world.structuresNear`](../zig/world.md#world.structuresNear)

### `level_get_biome` {#level_get_biome}

```c
bool (*level_get_biome)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

- Call: `api->level_get_biome(dim, x, y, z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Level: biome, spawn, save, weather, path, sleep (dedicated fns)
- Position in the table: slot 129, counting from 0
- Callers in each binding:
    - Rust: [`World::biome`](../rust/world.md#World.biome)
    - Go: [`BlockAt.Biome`](../go/block.md#BlockAt.Biome), [`Raw.LevelGetBiome`](../go/raw.md#Raw.LevelGetBiome)
    - Zig: [`world.biome`](../zig/world.md#world.biome)

### `level_get_default_spawn` {#level_get_default_spawn}

```c
bool (*level_get_default_spawn)(int32_t* x, int32_t* y, int32_t* z);
```

- Call: `api->level_get_default_spawn(x, y, z)`
- Parameters:
    - x : `int32_t*`
    - y : `int32_t*`
    - z : `int32_t*`
- Return type: `bool`
- Section of abi.h: Level: biome, spawn, save, weather, path, sleep (dedicated fns)
- Position in the table: slot 130, counting from 0
- Callers in each binding:
    - Rust: [`World::default_spawn`](../rust/world.md#World.default_spawn)
    - Go: [`DefaultSpawn`](../go/world.md#DefaultSpawn), [`Raw.LevelGetDefaultSpawn`](../go/raw.md#Raw.LevelGetDefaultSpawn)
    - Zig: [`world.defaultSpawn`](../zig/world.md#world.defaultSpawn)

### `level_set_default_spawn` {#level_set_default_spawn}

```c
bool (*level_set_default_spawn)(int32_t x, int32_t y, int32_t z);
```

- Call: `api->level_set_default_spawn(x, y, z)`
- Parameters:
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
- Return type: `bool`
- Section of abi.h: Level: biome, spawn, save, weather, path, sleep (dedicated fns)
- Position in the table: slot 131, counting from 0
- Callers in each binding:
    - Rust: [`World::set_default_spawn`](../rust/world.md#World.set_default_spawn)
    - Go: [`SetDefaultSpawn`](../go/world.md#SetDefaultSpawn), [`Raw.LevelSetDefaultSpawn`](../go/raw.md#Raw.LevelSetDefaultSpawn)
    - Zig: [`world.setDefaultSpawn`](../zig/world.md#world.setDefaultSpawn)

### `level_save` {#level_save}

```c
bool (*level_save)(void);
```

- Call: `api->level_save()`
- Return type: `bool`
- Section of abi.h: Level: biome, spawn, save, weather, path, sleep (dedicated fns)
- Position in the table: slot 132, counting from 0
- Callers in each binding:
    - Rust: [`World::save`](../rust/world.md#World.save)
    - Go: [`SaveLevel`](../go/world.md#SaveLevel), [`Raw.LevelSave`](../go/raw.md#Raw.LevelSave)
    - Zig: [`world.save`](../zig/world.md#world.save)

### `level_get_sleep_status` {#level_get_sleep_status}

```c
bool (*level_get_sleep_status)(void* ctx, PierStrSink sink);
```

SNBT {sleeping, `total_players`, `active_sleeping`}

- Call: `api->level_get_sleep_status(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Level: biome, spawn, save, weather, path, sleep (dedicated fns)
- Position in the table: slot 133, counting from 0
- Callers in each binding:
    - Rust: [`World::sleep_status`](../rust/world.md#World.sleep_status)
    - Go: [`LevelSleepStatus`](../go/world.md#LevelSleepStatus), [`Raw.LevelGetSleepStatus`](../go/raw.md#Raw.LevelGetSleepStatus)
    - Zig: [`world.sleepStatus`](../zig/world.md#world.sleepStatus)

### `level_update_weather` {#level_update_weather}

```c
bool (*level_update_weather)(float rain_level, int32_t rain_time, float lightning_level, int32_t lightning_time);
```

- Call: `api->level_update_weather(rain_level, rain_time, lightning_level, lightning_time)`
- Parameters:
    - rain_level : `float`
    - rain_time : `int32_t`
    - lightning_level : `float`
    - lightning_time : `int32_t`
- Return type: `bool`
- Section of abi.h: Level: biome, spawn, save, weather, path, sleep (dedicated fns)
- Position in the table: slot 134, counting from 0
- Callers in each binding:
    - Rust: [`World::update_weather`](../rust/world.md#World.update_weather)
    - Go: [`UpdateWeather`](../go/world.md#UpdateWeather), [`Raw.LevelUpdateWeather`](../go/raw.md#Raw.LevelUpdateWeather)
    - Zig: [`world.updateWeather`](../zig/world.md#world.updateWeather)

### `level_find_path` {#level_find_path}

```c
bool (*level_find_path)(PierActorId id, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

Preview a route without moving the actor. SNBT {nodes:\[{x,y,z},…\], reached:1b/0b}; partial or empty routes report false in reached. The slot itself returns false for actors without navigation.

- Call: `api->level_find_path(id, x, y, z, ctx, sink)`
- Parameters:
    - id : `PierActorId`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Level: biome, spawn, save, weather, path, sleep (dedicated fns)
- Position in the table: slot 135, counting from 0
- Callers in each binding:
    - Rust: [`World::find_path`](../rust/world.md#World.find_path)
    - Go: [`FindPath`](../go/world.md#FindPath), [`Raw.LevelFindPath`](../go/raw.md#Raw.LevelFindPath)
    - Zig: [`world.findPath`](../zig/world.md#world.findPath)

### `level_delete_chunk_keys` {#level_delete_chunk_keys}

```c
int32_t (*level_delete_chunk_keys)(int32_t dim, int32_t chunk_x, int32_t chunk_z);
```

Delete the persisted keys of one unloaded chunk. Returns the number of deleted keys, zero for an absent chunk, or -1 if the chunk is loaded or storage is unavailable.

- Call: `api->level_delete_chunk_keys(dim, chunk_x, chunk_z)`
- Parameters:
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
- Return type: `int32_t`
- Section of abi.h: Same-toolchain fast lane, appended and struct\_size-gated.
- Position in the table: slot 178, counting from 0
- Callers in each binding:
    - Rust: [`World::delete_chunk_keys`](../rust/world.md#World.delete_chunk_keys)
    - Go: [`DeleteChunkKeys`](../go/world.md#DeleteChunkKeys), [`Raw.LevelDeleteChunkKeys`](../go/raw.md#Raw.LevelDeleteChunkKeys)
    - Zig: [`world.deleteChunkKeys`](../zig/world.md#world.deleteChunkKeys)

### `level_chunks_loaded` {#level_chunks_loaded}

```c
int32_t (*level_chunks_loaded)(int32_t dim, int32_t min_x, int32_t min_z, int32_t max_x, int32_t max_z);
```

Are the chunks covering \[min..max\] currently loaded in memory?

Companion to `level_delete_chunk_keys`: erasing save keys only works on unloaded chunks, since a loaded one lives in memory and writes the deleted keys back verbatim on unload, while the erase itself "succeeds" and reports a positive key count. Without this slot a caller can only guess from "nobody is nearby", and guessing wrong fails silently.

@return 1 if all are loaded, 0 if at least one is not, -1 if the dimension

```text
is unavailable.
```

Pure append: `PIER_ABI_VERSION` is unchanged, `struct_size` is the gate.

- Call: `api->level_chunks_loaded(dim, min_x, min_z, max_x, max_z)`
- Parameters:
    - dim : `int32_t`
    - min_x : `int32_t`
    - min_z : `int32_t`
    - max_x : `int32_t`
    - max_z : `int32_t`
- Return type: `int32_t`
- Section of abi.h: Same-toolchain fast lane, appended and struct\_size-gated.
- Position in the table: slot 179, counting from 0
- Callers in each binding:
    - Rust: [`World::chunks_loaded`](../rust/world.md#World.chunks_loaded)
    - Go: [`ChunksLoaded`](../go/world.md#ChunksLoaded), [`Raw.LevelChunksLoaded`](../go/raw.md#Raw.LevelChunksLoaded)
    - Zig: [`world.chunksLoaded`](../zig/world.md#world.chunksLoaded)

### `level_chunk_keys` {#level_chunk_keys}

```c
int32_t (*level_chunk_keys)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);
```

Report each full binary save key for one chunk and dimension. The view is borrowed for the duration of the sink call. Returns the number of keys reported, or -1 if the save layer is unavailable.

- Call: `api->level_chunk_keys(dim, chunk_x, chunk_z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `int32_t`
- Section of abi.h: Same-toolchain fast lane, appended and struct\_size-gated.
- Position in the table: slot 181, counting from 0
- Callers in each binding:
    - Rust: [`World::chunk_keys`](../rust/world.md#World.chunk_keys)
    - Go: [`ChunkKeys`](../go/world.md#ChunkKeys), [`Raw.LevelChunkKeys`](../go/raw.md#Raw.LevelChunkKeys)
    - Zig: [`world.chunkKeys`](../zig/world.md#world.chunkKeys)

### `level_delete_key` {#level_delete_key}

```c
bool (*level_delete_key)(PierStr key);
```

Delete one chunk-category key, verbatim.

Companion to `level_chunk_keys`. The key's content is not interpreted: whatever is passed is what gets deleted, which is exactly why it is safe, since it need not understand the subchunk format.

- Call: `api->level_delete_key(key)`
- Parameters:
    - key : `PierStr`
- Return type: `bool`
- Section of abi.h: Same-toolchain fast lane, appended and struct\_size-gated.
- Position in the table: slot 182, counting from 0
- Callers in each binding:
    - Rust: [`World::delete_key`](../rust/world.md#World.delete_key)
    - Go: [`DeleteSaveKey`](../go/world.md#DeleteSaveKey), [`Raw.LevelDeleteKey`](../go/raw.md#Raw.LevelDeleteKey)
    - Zig: [`world.deleteKey`](../zig/world.md#world.deleteKey)

### `level_set_biome` {#level_set_biome}

```c
int32_t (*level_set_biome)(int32_t dim,
                           int32_t minX, int32_t minZ,
                           int32_t maxX, int32_t maxZ,
                           PierStr biome);
```

Set the biome over an area.

Applied per whole column, so no y is taken: setBiome3d works per y, but Bedrock stores biomes per column. biome is a biome name such as "minecraft:plains".

Returns how many columns were set. 0 means none were, either because the chunks are not loaded or because the name was not recognized.

- Call: `api->level_set_biome(dim, minX, minZ, maxX, maxZ, biome)`
- Parameters:
    - dim : `int32_t`
    - minX : `int32_t`
    - minZ : `int32_t`
    - maxX : `int32_t`
    - maxZ : `int32_t`
    - biome : `PierStr`
- Return type: `int32_t`
- Section of abi.h: Appended slots. Added at the tail only, guarded by struct\_size.
- Position in the table: slot 183, counting from 0
- Callers in each binding:
    - Rust: [`World::set_biome`](../rust/world.md#World.set_biome)
    - Go: [`SetBiome`](../go/world.md#SetBiome), [`Raw.LevelSetBiome`](../go/raw.md#Raw.LevelSetBiome)
    - Zig: [`world.setBiome`](../zig/world.md#world.setBiome)

### `get_extra_block` {#get_extra_block}

```c
bool (*get_extra_block)(int32_t dim, int32_t x, int32_t y, int32_t z,
                        void* ctx, PierStrSink sink);
```

Read the liquid layer. The sink receives a block name such as "minecraft:water"; an empty layer gives air.

- Call: `api->get_extra_block(dim, x, y, z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Appended: the liquid layer (waterlogged blocks).
- Position in the table: slot 184, counting from 0
- Callers in each binding:
    - Rust: [`Block::extra`](../rust/block.md#Block.extra)
    - Go: [`BlockAt.ExtraBlock`](../go/block.md#BlockAt.ExtraBlock), [`Raw.GetExtraBlock`](../go/raw.md#Raw.GetExtraBlock)
    - Zig: [`world.getExtraBlock`](../zig/world.md#world.getExtraBlock)

### `set_extra_block` {#set_extra_block}

```c
bool (*set_extra_block)(int32_t dim, int32_t x, int32_t y, int32_t z,
                        PierStr block_spec, int32_t update_flags);
```

Write the liquid layer. `block_spec` takes a bare block name or full SNBT; write "minecraft:air" to clear it. `update_flags` is as in `edit_set_block_nbt`: bit 1 notifies neighbours, bit 2 syncs the client.

- Call: `api->set_extra_block(dim, x, y, z, block_spec, update_flags)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - block_spec : `PierStr`
    - update_flags : `int32_t`
- Return type: `bool`
- Section of abi.h: Appended: the liquid layer (waterlogged blocks).
- Position in the table: slot 185, counting from 0
- Callers in each binding:
    - Rust: [`Block::set_extra`](../rust/block.md#Block.set_extra)
    - Go: [`BlockAt.SetExtraBlock`](../go/block.md#BlockAt.SetExtraBlock), [`Raw.SetExtraBlock`](../go/raw.md#Raw.SetExtraBlock)
    - Zig: [`world.setExtraBlock`](../zig/world.md#world.setExtraBlock)

### `scan_region_indexed` {#scan_region_indexed}

```c
bool (*scan_region_indexed)(int32_t dimension, int32_t x1, int32_t y1, int32_t z1,
                            int32_t x2, int32_t y2, int32_t z2, void* ctx,
                            PierPaletteSink palette, PierCellSink cells);
```

As `scan_region` for blocks, but each distinct block state is serialized once through the palette sink and every cell reports only an index. A region of one million stone cells costs one SNBT serialization instead of one million. Entities are not covered; use `scan_region` with a null block sink for those. The same 2^24-cell limit applies. Server thread only. Returns false if the dimension is not ready or the region is too large.

- Call: `api->scan_region_indexed(dimension, x1, y1, z1, x2, y2, z2, ctx, palette, cells)`
- Parameters:
    - dimension : `int32_t`
    - x1 : `int32_t`
    - y1 : `int32_t`
    - z1 : `int32_t`
    - x2 : `int32_t`
    - y2 : `int32_t`
    - z2 : `int32_t`
    - ctx : `void*`
    - palette : `PierPaletteSink`
    - cells : `PierCellSink`
- Return type: `bool`
- Section of abi.h: Appended: bulk block reads and writes
- Position in the table: slot 189, counting from 0
- Callers in each binding:
    - Rust: [`World::scan_indexed`](../rust/world.md#World.scan_indexed)
    - Go: [`ScanRegionIndexed`](../go/world.md#ScanRegionIndexed)
    - Zig: [`world.scanIndexed`](../zig/world.md#world.scanIndexed)

### `world_get_num` {#world_get_num}

```c
bool (*world_get_num)(int32_t dim, int32_t prop, double* out);
```

Reads one PIER\_WPROP\_\* value of dimension `dim` into \*out. Returns false, leaving \*out alone, for an unknown key, a null `out`, a dimension that does not exist, or a level that is not ready. A custom dimension not built yet is built by this call, the same as a block read from it would build it.

- Call: `api->world_get_num(dim, prop, out)`
- Parameters:
    - dim : `int32_t`
    - prop : `int32_t`
    - out : `double*`
- Return type: `bool`
- Section of abi.h: World state readers. Server thread only.
- Position in the table: slot 218, counting from 0
- Callers in each binding:
    - Rust: [`World::weather_value`](../rust/world.md#World.weather_value), [`World::rain_level`](../rust/world.md#World.rain_level), [`World::target_rain_level`](../rust/world.md#World.target_rain_level), [`World::lightning_level`](../rust/world.md#World.lightning_level), [`World::target_lightning_level`](../rust/world.md#World.target_lightning_level), [`World::fog_level`](../rust/world.md#World.fog_level) and more, 7 in all
    - Go: [`Raw.WorldGetNum`](../go/raw.md#Raw.WorldGetNum)
    - Zig: [`world.weatherValue`](../zig/world.md#world.weatherValue), [`world.rainLevel`](../zig/world.md#world.rainLevel), [`world.targetRainLevel`](../zig/world.md#world.targetRainLevel), [`world.lightningLevel`](../zig/world.md#world.lightningLevel), [`world.targetLightningLevel`](../zig/world.md#world.targetLightningLevel), [`world.fogLevel`](../zig/world.md#world.fogLevel) and more, 7 in all

### `chunk_ticks` {#chunk_ticks}

```c
bool (*chunk_ticks)(int32_t dim, int32_t chunk_x, int32_t chunk_z, bool random, void* ctx, PierStrSink sink);
```

The next scheduled or random block ticks in a loaded chunk, in heap order, including removed entries. Each JSON entry has pos, block, due, priority and removed.

- Call: `api->chunk_ticks(dim, chunk_x, chunk_z, random, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - random : `bool`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 221, counting from 0
- Callers in each binding:
    - Rust: [`World::chunk_ticks`](../rust/world.md#World.chunk_ticks)
    - Go: [`Raw.ChunkTicks`](../go/raw.md#Raw.ChunkTicks)

### `chunk_structures` {#chunk_structures}

```c
bool (*chunk_structures)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);
```

Structure spawn positions and structure-piece boxes in one loaded chunk. The JSON fields are `spawn_positions` and pieces. Box corners are inclusive block coordinates.

- Call: `api->chunk_structures(dim, chunk_x, chunk_z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 222, counting from 0
- Callers in each binding:
    - Rust: [`World::chunk_structures`](../rust/world.md#World.chunk_structures)
    - Go: [`Raw.ChunkStructures`](../go/raw.md#Raw.ChunkStructures)

### `circuit_component` {#circuit_component}

```c
bool (*circuit_component)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

The live circuit component at a loaded block, or JSON null for no component. Includes its flags, upstream sources and associated positions.

- Call: `api->circuit_component(dim, x, y, z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 223, counting from 0
- Callers in each binding:
    - Rust: [`World::circuit_component`](../rust/world.md#World.circuit_component)
    - Go: [`Raw.CircuitComponent`](../go/raw.md#Raw.CircuitComponent)

### `chunk_circuits` {#chunk_circuits}

```c
bool (*chunk_circuits)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);
```

Block positions of the active redstone components in one loaded chunk.

- Call: `api->chunk_circuits(dim, chunk_x, chunk_z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 224, counting from 0
- Callers in each binding:
    - Rust: [`World::chunk_circuits`](../rust/world.md#World.chunk_circuits)
    - Go: [`Raw.ChunkCircuits`](../go/raw.md#Raw.ChunkCircuits)

### `village_details` {#village_details}

```c
bool (*village_details)(int32_t dim, PierStr uuid, void* ctx, PierStrSink sink);
```

One village by UUID, or JSON null if it no longer exists. Contains `raid_bounds`, dwellers and `points_of_interest` including owner links.

- Call: `api->village_details(dim, uuid, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - uuid : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 225, counting from 0
- Callers in each binding:
    - Rust: [`World::village_details`](../rust/world.md#World.village_details)
    - Go: [`Raw.VillageDetails`](../go/raw.md#Raw.VillageDetails)

### `portal_records` {#portal_records}

```c
bool (*portal_records)(void* ctx, PierStrSink sink);
```

The portal manager records as an array of {dimension, pos, span, `x_step`, `z_step`}.

- Call: `api->portal_records(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 226, counting from 0
- Callers in each binding:
    - Rust: [`World::portal_records`](../rust/world.md#World.portal_records)
    - Go: [`Raw.PortalRecords`](../go/raw.md#Raw.PortalRecords)

### `spawn_density` {#spawn_density}

```c
bool (*spawn_density)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);
```

Refreshes natural spawning counters for a loaded chunk and sinks one JSON snapshot with surface and underground counts and caps.

- Call: `api->spawn_density(dim, chunk_x, chunk_z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 232, counting from 0
- Callers in each binding:
    - Rust: [`World::spawn_density`](../rust/world.md#World.spawn_density)
    - Go: [`Raw.SpawnDensity`](../go/raw.md#Raw.SpawnDensity)

### `spawn_conditions` {#spawn_conditions}

```c
bool (*spawn_conditions)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

Evaluates biome spawn rules at this ground block. Sinks JSON null for a column without a matching spawn floor.

- Call: `api->spawn_conditions(dim, x, y, z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 233, counting from 0
- Callers in each binding:
    - Rust: [`World::spawn_conditions`](../rust/world.md#World.spawn_conditions)
    - Go: [`Raw.SpawnConditions`](../go/raw.md#Raw.SpawnConditions)

### `spawn_set_density_caps` {#spawn_set_density_caps}

```c
bool (*spawn_set_density_caps)(int32_t dim, bool surface, const float* caps, size_t count);
```

Replaces the seven natural spawning caps for one side of a dimension. Fractional engine caps are preserved. Refused while a mod owns an override for this pool.

- Call: `api->spawn_set_density_caps(dim, surface, caps, count)`
- Parameters:
    - dim : `int32_t`
    - surface : `bool`
    - caps : `const float*`
    - count : `size_t`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 234, counting from 0
- Callers in each binding:
    - Rust: [`World::set_spawn_density_caps`](../rust/world.md#World.set_spawn_density_caps)

### `draw_geometry` {#draw_geometry}

```c
uint64_t (*draw_geometry)(PierModHandle mod, int32_t dim, PierStr shapes);
```

Creates a group from a JSON array of line, box, arrow, cylinder or text primitives. Zero indicates failure. The calling mod owns the group.

- Call: `api->draw_geometry(mod, dim, shapes)`
- Parameters:
    - mod : `PierModHandle`
    - dim : `int32_t`
    - shapes : `PierStr`
- Return type: `uint64_t`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 235, counting from 0
- Callers in each binding:
    - Rust: [`Drawing::new`](../rust/geometry.md#Drawing.new)
    - Go: [`Raw.DrawGeometry`](../go/raw.md#Raw.DrawGeometry)

### `remove_geometry` {#remove_geometry}

```c
bool (*remove_geometry)(PierModHandle mod, uint64_t id);
```

Removes a geometry group owned by the caller and all of its primitives. Remaining groups are removed on mod unload.

- Call: `api->remove_geometry(mod, id)`
- Parameters:
    - mod : `PierModHandle`
    - id : `uint64_t`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 236, counting from 0
- Callers in each binding:
    - Rust: [`Drawing::remove`](../rust/geometry.md#Drawing.remove)
    - Go: [`Raw.RemoveGeometry`](../go/raw.md#Raw.RemoveGeometry)

### `decoration_watch` {#decoration_watch}

```c
bool (*decoration_watch)(PierModHandle mod, bool enable);
```

Starts or stops collecting completed Nether and End decoration passes for this mod. Worker threads only record owned data. Stopping discards unread passes.

- Call: `api->decoration_watch(mod, enable)`
- Parameters:
    - mod : `PierModHandle`
    - enable : `bool`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 239, counting from 0
- Callers in each binding:
    - Rust: [`DecorationWatch::start`](../rust/world.md#DecorationWatch.start)
    - Go: [`Raw.DecorationWatch`](../go/raw.md#Raw.DecorationWatch)

### `decoration_take` {#decoration_take}

```c
bool (*decoration_take)(PierModHandle mod, void* ctx, PierStrSink sink);
```

Drains completed decoration batches as one JSON array on the server thread. Each includes dimension, chunk, saved neighbors and feature placements in order. After 4096 unread passes, a failed read discards the incomplete window and collection resumes.

- Call: `api->decoration_take(mod, ctx, sink)`
- Parameters:
    - mod : `PierModHandle`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 240, counting from 0
- Callers in each binding:
    - Rust: [`DecorationWatch::take`](../rust/world.md#DecorationWatch.take)
    - Go: [`Raw.DecorationTake`](../go/raw.md#Raw.DecorationTake)

### `chunk_saved` {#chunk_saved}

```c
bool (*chunk_saved)(int32_t dim, int32_t chunk_x, int32_t chunk_z, bool* saved);
```

Reads the storage-backed saved flag without loading or generating the chunk.

- Call: `api->chunk_saved(dim, chunk_x, chunk_z, saved)`
- Parameters:
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - saved : `bool*`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 241, counting from 0
- Callers in each binding:
    - Rust: [`World::is_chunk_saved`](../rust/world.md#World.is_chunk_saved)
    - Go: [`Raw.ChunkSaved`](../go/raw.md#Raw.ChunkSaved)

### `spawn_cluster` {#spawn_cluster}

```c
bool (*spawn_cluster)(int32_t dim, int32_t x, int32_t y, int32_t z, uint32_t global_cap, void* ctx, PierStrSink sink);
```

Attempts an explicit natural herd at or below a loaded block. Applies biome, herd and density rules without the natural player-distance exclusion. Returns the identifiers of spawned mobs.

- Call: `api->spawn_cluster(dim, x, y, z, global_cap, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - global_cap : `uint32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 246, counting from 0
- Callers in each binding:
    - Rust: [`World::spawn_cluster`](../rust/world.md#World.spawn_cluster)
    - Go: [`Raw.SpawnCluster`](../go/raw.md#Raw.SpawnCluster)

### `spawn_set_global_cap` {#spawn_set_global_cap}

```c
bool (*spawn_set_global_cap)(PierModHandle mod, int32_t cap);
```

Overrides the natural global spawning limit after each mob-count update. Pass -1 or unload the owner to restore the vanilla budget.

- Call: `api->spawn_set_global_cap(mod, cap)`
- Parameters:
    - mod : `PierModHandle`
    - cap : `int32_t`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 247, counting from 0
- Callers in each binding:
    - Rust: [`World::set_global_spawn_cap`](../rust/world.md#World.set_global_spawn_cap)
    - Go: [`Raw.SpawnSetGlobalCap`](../go/raw.md#Raw.SpawnSetGlobalCap)

### `spawn_natural_mob` {#spawn_natural_mob}

```c
bool (*spawn_natural_mob)(int32_t dim, PierStr type_name, int32_t x, int32_t y, int32_t z, PierActorId* out);
```

Spawns one mob above a loaded floor position with the natural-spawn flag. The engine's aquatic spawn pools use the block corner. Other pools use a 0.49 offset on X and Z. Returns the new actor ID through out or false if the mob cannot be created.

- Call: `api->spawn_natural_mob(dim, type_name, x, y, z, out)`
- Parameters:
    - dim : `int32_t`
    - type_name : `PierStr`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - out : `PierActorId*`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 250, counting from 0
- Callers in each binding:
    - Rust: [`World::spawn_natural_mob`](../rust/world.md#World.spawn_natural_mob)
    - Go: [`Raw.SpawnNaturalMob`](../go/raw.md#Raw.SpawnNaturalMob)

### `spawn_override_caps` {#spawn_override_caps}

```c
bool (*spawn_override_caps)(PierModHandle mod, int32_t dim, bool surface, uint32_t mask, float const* caps);
```

Applies selected entries of a seven-float spawning pool on dimension initialization and immediately if already loaded. Each bit selects one category. A zero mask restores the original caps, as does unloading the owning mod. A different owner is refused.

- Call: `api->spawn_override_caps(mod, dim, surface, mask, caps)`
- Parameters:
    - mod : `PierModHandle`
    - dim : `int32_t`
    - surface : `bool`
    - mask : `uint32_t`
    - caps : `float const*`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 251, counting from 0
- Callers in each binding:
    - Rust: [`World::override_spawn_caps`](../rust/world.md#World.override_spawn_caps)

### `block_entities_in_box` {#block_entities_in_box}

```c
bool (*block_entities_in_box)(int32_t dim, double min_x, double min_y, double min_z, double max_x, double max_y, double max_z, void* ctx, PierStrSink sink);
```

Lists the \[x,y,z\] positions returned by the block source for a world-space search box. The engine can include positions outside the box from the same chunks. Its order is kept and preserved entities are excluded. The synchronous sink receives an array, empty for no matches. Returns false for an unloaded dimension, invalid bounds or an absent sink.

- Call: `api->block_entities_in_box(dim, min_x, min_y, min_z, max_x, max_y, max_z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - min_x : `double`
    - min_y : `double`
    - min_z : `double`
    - max_x : `double`
    - max_y : `double`
    - max_z : `double`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 255, counting from 0
- Callers in each binding:
    - Rust: [`World::block_entities_in`](../rust/world.md#World.block_entities_in)
    - Go: [`Raw.BlockEntitiesInBox`](../go/raw.md#Raw.BlockEntitiesInBox)

### `decoration_watch_all` {#decoration_watch_all}

```c
bool (*decoration_watch_all)(PierModHandle mod);
```

Collects every completed decoration pass for this mod until drained or stopped. Retained memory grows with pending passes. Read them with `decoration_take` and stop with `decoration_watch`(mod, false). Returns false if this mod already has a watch.

- Call: `api->decoration_watch_all(mod)`
- Parameters:
    - mod : `PierModHandle`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 258, counting from 0
- Callers in each binding:
    - Rust: [`DecorationWatch::start_lossless`](../rust/world.md#DecorationWatch.start_lossless)
    - Go: [`Raw.DecorationWatchAll`](../go/raw.md#Raw.DecorationWatchAll)

### `spawn_set_native_profile` {#spawn_set_native_profile}

```c
bool (*spawn_set_native_profile)(PierModHandle mod, int32_t dim, PierStr profile_snbt);
```

Installs or replaces a data-only native natural-spawn candidate profile for one dimension. The profile selects canonical entity identifiers already present in Bedrock's biome spawn tables; their behavior-pack MobSpawnRules remain native and continue to evaluate brightness, height, fluids, blocks, distance, difficulty, world age and entity-specific conditions. Bedrock then performs placement, space, collision, density, herd, cap and spawn-event processing. The optional rules object adds cheap profile gates for brightness, height and surface/fluid kind. An empty payload removes this mod-owned profile; {entries:\[\]} suppresses natural candidates in the dimension. Server thread only. Released automatically on mod unload.

- Call: `api->spawn_set_native_profile(mod, dim, profile_snbt)`
- Parameters:
    - mod : `PierModHandle`
    - dim : `int32_t`
    - profile_snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 272, counting from 0
- Callers in each binding:
    - Rust: [`World::set_native_spawn_profile`](../rust/world.md#World.set_native_spawn_profile)
    - Go: [`Raw.SpawnSetNativeProfile`](../go/raw.md#Raw.SpawnSetNativeProfile)

## `PierWorldNumProp` {#PierWorldNumProp}

`world_get_num` keys, read from the Weather object of one dimension. APPEND-ONLY.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_WPROP_RAIN_LEVEL"></span>`PIER_WPROP_RAIN_LEVEL` | `0` | `Weather::mRainLevel`, 0 for none to 1 for full rain |
| <span id="PIER_WPROP_TARGET_RAIN_LEVEL"></span>`PIER_WPROP_TARGET_RAIN_LEVEL` | `1` | `Weather::mTargetRainLevel`, the level rain moves toward |
| <span id="PIER_WPROP_LIGHTNING_LEVEL"></span>`PIER_WPROP_LIGHTNING_LEVEL` | `2` | `Weather::mLightningLevel`, 0 for none to 1 for a storm |
| <span id="PIER_WPROP_TARGET_LIGHTNING_LEVEL"></span>`PIER_WPROP_TARGET_LIGHTNING_LEVEL` | `3` | `Weather::mTargetLightningLevel` |
| <span id="PIER_WPROP_FOG_LEVEL"></span>`PIER_WPROP_FOG_LEVEL` | `4` | `Weather::mFogLevel` |
| <span id="PIER_WPROP_SKY_FLASH_TIME"></span>`PIER_WPROP_SKY_FLASH_TIME` | `5` | `Weather::mSkyFlashTime`, ticks left of a lightning flash |
| <span id="PIER_WPROP_WEATHER_TICK"></span>`PIER_WPROP_WEATHER_TICK` | `6` | `Weather::mTick` |
