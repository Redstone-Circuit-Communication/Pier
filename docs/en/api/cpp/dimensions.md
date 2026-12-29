# Custom dimensions

??? note "Section notes in abi.h"

    **Capability group: custom dimensions (md\_\*). All NULL when pier-dimensions**

    was not built into the host.

    **Plot-boundary confinement**

    Backing store for `PIER_DIMRULE_PISTON_CROSS_CELL` and `PIER_DIMRULE_ENTITY_CROSS_CELL`. Those two rules ask "are these two columns in the same plot?", and the answer needs the grid geometry plus the merge markers. The question is asked from `PistonBlockActor::_checkAttachedBlocks` and `Actor::move` — engine tick paths, hundreds of calls a second — so the data is pushed here once and read natively rather than queried back across the FFI.

    The ownership rule implemented on the loader side mirrors the plugin's own `owning_plot`: a seam between two merged plots counts as plot, a junction counts as plot only when all four surrounding edges are merged. Divergence does not show up as "one column judged wrong" — it shows up as an owner who can place a block by hand on their merged plot but whose piston refuses to push there. Server thread only.

    **Same-toolchain fast lane, appended and struct\_size-gated.**

    Five slots appended without touching `PIER_ABI_VERSION`: a pure append is not a version change, and `struct_size` is the precise gate.

    Both directions hold. A new loader running an old mod: the old table is a byte-identical prefix of the new one, the mod cannot reach these five slots, and it works unchanged. A new mod on an old loader: SDK runtime init compares `struct_size`, finds the loader's table shorter than the one it was compiled against, and refuses to load. That is the right outcome, since a mod that reads the `lane_publish` cell on a loader without it would read out of bounds.

    In short: the version number tracks "semantics changed", `struct_size` tracks "the table grew". This change is only the latter.

    See the long comment at PierLaneDesc above. In one line: service is the cross-language (name, JSON) -&gt; JSON channel, while this is a direct function-table call that holds only when both sides were built by the same toolchain; a fingerprint mismatch yields no pointer and the consumer falls back to service.

    Server thread only.

    **Appended: bulk block reads and writes**

    **Dimensions whose terrain belongs to the mod**

    The three vanilla generators and the void are the engine's own, and this host serves them because they cost it nothing to serve. Everything past that -- a layer stack, a grid of plots, a noise field, a binary terrain format and the code that reads it -- is a mod's, and this host does not want to know its shape. These two slots are the whole of what it needs to know.

    **Host information. Thread-safe.**

    World snapshots. Server thread. A successful call sinks one UTF-8 JSON value. False indicates an unavailable world or chunk, or invalid arguments. Chunk queries never load a chunk. The snapshot is independent of later world changes.

## Slots {#slots}

### `md_is_available` {#md_is_available}

```c
bool (*md_is_available)(void);
```

Whether this host can register custom dimensions. NULL when pier-dimensions was not built in. Filled in, it answers from a probe of the engine's dimension definition table, so it can be false on an engine whose layout this build does not match; the answer is cached after the first call that can make it.

- Call: `api->md_is_available()`
- Return type: `bool`
- Section of abi.h: Capability group: custom dimensions (md\_\*). All NULL when pier-dimensions
- Position in the table: slot 245, counting from 0
- Callers in each binding:
    - Go: [`DimensionsAvailable`](../go/dimensions.md#DimensionsAvailable), [`Raw.MdIsAvailable`](../go/raw.md#Raw.MdIsAvailable)
    - Zig: [`dimensions.isAvailable`](../zig/dimensions.md#dimensions.isAvailable)

### `md_set_dimension_rule` {#md_set_dimension_rule}

```c
void (*md_set_dimension_rule)(int32_t dimension, int32_t rule, bool allow);
```

Per-dimension rules, consulted by the loader's own hooks.

Why this exists instead of gamerules: Bedrock gamerules are server-wide. Setting `doMobSpawning=false` to quiet a creative plot world also stops spawning in the survival world. These flags are checked inside hooks on the actual call sites (`Spawner::spawnMob`, `Level::explode`, ...), so they really are per-dimension.

`rule` is one of PierDimRule. Setting a rule on a dimension the loader doesn't know about is harmless — the tables are keyed by raw dimension id and consulted only when that id shows up in a hook.

Dimensions with no entry are left completely alone: the hooks fall through to origin(), so vanilla dimensions keep vanilla behavior without the caller having to opt out.

- Call: `api->md_set_dimension_rule(dimension, rule, allow)`
- Parameters:
    - dimension : `int32_t`
    - rule : `int32_t`
    - allow : `bool`
- Section of abi.h: Capability group: custom dimensions (md\_\*). All NULL when pier-dimensions
- Position in the table: slot 246, counting from 0
- Callers in each binding:
    - Go: [`SetDimensionRule`](../go/dimensions.md#SetDimensionRule), [`Raw.MdSetDimensionRule`](../go/raw.md#Raw.MdSetDimensionRule)
    - Zig: [`dimensions.setRule`](../zig/dimensions.md#dimensions.setRule)

### `md_get_dimension_rule` {#md_get_dimension_rule}

```c
bool (*md_get_dimension_rule)(int32_t dimension, int32_t rule, bool* outAllow);
```

Read back a rule. `outAllow` is only written when the dimension has an explicit entry for that rule; returns false otherwise. A rule number this host does not know is answered false as well, and `md_set_dimension_rule` ignores one, so a binding newer than the host cannot tell "not set" from "not supported" here.

- Call: `api->md_get_dimension_rule(dimension, rule, outAllow)`
- Parameters:
    - dimension : `int32_t`
    - rule : `int32_t`
    - outAllow : `bool*`
- Return type: `bool`
- Section of abi.h: Capability group: custom dimensions (md\_\*). All NULL when pier-dimensions
- Position in the table: slot 247, counting from 0
- Callers in each binding:
    - Go: [`DimensionRule`](../go/dimensions.md#DimensionRule), [`Raw.MdGetDimensionRule`](../go/raw.md#Raw.MdGetDimensionRule)
    - Zig: [`dimensions.rule`](../zig/dimensions.md#dimensions.rule)

### `md_clear_dimension_rules` {#md_clear_dimension_rules}

```c
void (*md_clear_dimension_rules)(int32_t dimension);
```

Drop every rule for a dimension (used when a world is deleted).

- Call: `api->md_clear_dimension_rules(dimension)`
- Parameters:
    - dimension : `int32_t`
- Section of abi.h: Capability group: custom dimensions (md\_\*). All NULL when pier-dimensions
- Position in the table: slot 248, counting from 0
- Callers in each binding:
    - Go: [`ClearDimensionRules`](../go/dimensions.md#ClearDimensionRules), [`Raw.MdClearDimensionRules`](../go/raw.md#Raw.MdClearDimensionRules)
    - Zig: [`dimensions.clearRules`](../zig/dimensions.md#dimensions.clearRules)

### `md_get_dimension_id` {#md_get_dimension_id}

```c
int32_t (*md_get_dimension_id)(PierStr name);
```

Resolve a dimension name to its id. Returns -1 if not found.

Only returns an id for names that are ACTUALLY registered: unknown names yield -1, never `VanillaDimensions::Undefined()` (whose numeric value is mutated at runtime and looks like a valid id).

This is rarely the right call. `md_add_dimension` and `md_add_dimension_generated` are idempotent, so re-registering the same name on a later boot returns the same persisted id, and a caller registers unconditionally at startup instead of probing first.

- Call: `api->md_get_dimension_id(name)`
- Parameters:
    - name : `PierStr`
- Return type: `int32_t`
- Section of abi.h: Capability group: custom dimensions (md\_\*). All NULL when pier-dimensions
- Position in the table: slot 249, counting from 0
- Callers in each binding:
    - Go: [`DimensionID`](../go/dimensions.md#DimensionID), [`Raw.MdGetDimensionId`](../go/raw.md#Raw.MdGetDimensionId)
    - Zig: [`dimensions.dimensionId`](../zig/dimensions.md#dimensions.dimensionId)

### `md_set_plot_merges` {#md_set_plot_merges}

```c
void (*md_set_plot_merges)(int32_t dimension, int32_t const* entries, int32_t count);
```

Replace a dimension's merge markers wholesale. `entries` is `count` triples `(x, z, mask)`, i.e. `count * 3` int32s; `mask` is a bitset of 1=north, 2=east, 4=south, 8=west matching the plugin's `merged[]` indices. Only plots that actually carry a marker need to be sent.

Wholesale, not incremental: incremental requires both sides to agree forever on what is currently in the table, and `unlink` clears the neighbour before storing itself — a failure in between leaves the two views apart with no way back. Replacing pulls them into agreement on every push. The plugin supplies the grid via `md_set_dimension_cells`; a push for a dimension without one is dropped with a warning. Cell geometry, which the mod side must match: with period = cell + gap, a column at world (x, z) is inside a cell when mod(x,period) &lt; cell && mod(z,period) &lt; cell.

- Call: `api->md_set_plot_merges(dimension, entries, count)`
- Parameters:
    - dimension : `int32_t`
    - entries : `int32_t const*`
    - count : `int32_t`
- Section of abi.h: Plot-boundary confinement
- Position in the table: slot 261, counting from 0
- Callers in each binding:
    - Go: [`SetPlotMerges`](../go/dimensions.md#SetPlotMerges), [`Raw.MdSetPlotMerges`](../go/raw.md#Raw.MdSetPlotMerges)
    - Zig: [`dimensions.setPlotMerges`](../zig/dimensions.md#dimensions.setPlotMerges)

### `md_list_dimensions` {#md_list_dimensions}

```c
void (*md_list_dimensions)(void* ctx, PierStrSink sink);
```

List every registered custom dimension as a JSON array: \[{"name":"`plot_world`","dim":1000,"snbt":"{…}"}\].

Without this slot the md\_\* family can only be queried by name (`md_get_dimension_id`), so a caller must already know the name. A world manager taking over an existing save would then be blind to dimensions created by a previous plugin: they sit in `dimension_config`.json, they are alive in the engine, players can teleport into them, and the manager's table has no row for them. The consequence is not a short listing but dimensions governed by no rules at all, plus the risk that a newly created world is assigned a number that collides with one of them, leaving two worlds sharing a dimension id.

name comes from the config file key, dim is the engine-assigned and persisted number, and snbt is the verbatim generation parameters (a plot world gives {layout:{…},seed:N}, a simple world {generatorType:Flat, seed:N}) for the caller to interpret.

The sink is invoked ONCE PER DIMENSION, each with one JSON object -- not once with an array. Contrast `lane_list` above, which hands over a single JSON array. Both shapes exist in this table; each slot says which.

The callback is not invoked at all when `md_is_available()` is false.

- Call: `api->md_list_dimensions(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Section of abi.h: Same-toolchain fast lane, appended and struct\_size-gated.
- Position in the table: slot 276, counting from 0
- Callers in each binding:
    - Go: [`ListDimensions`](../go/dimensions.md#ListDimensions), [`ExistingDimensions`](../go/dimensions.md#ExistingDimensions), [`Raw.MdListDimensions`](../go/raw.md#Raw.MdListDimensions)
    - Zig: [`dimensions.list`](../zig/dimensions.md#dimensions.list)

### `md_add_dimension` {#md_add_dimension}

```c
int32_t (*md_add_dimension)(PierStr name, PierStr spec_snbt);
```

Add a custom dimension with a native terrain from one declarative spec.

`spec_snbt` is a CompoundTag SNBT string:

```text
{seed:123,
 height:{min:-64,max:320},            optional, both multiples of 16
 sky:{client:"overworld"|"nether"|"end", skylight:true, weather:true,
      time:12000},                       optional, 0..23999
 sky.time holds this dimension at one tick of day and leaves every other
 dimension on the level clock. A nether or end client sky has no day cycle to
 begin with, so the field only changes what an overworld sky shows.
 terrain:{kind:"native",
          generator:"overworld"|"nether"|"end"|"flat"|"void",
          biome:"minecraft:plains"}       biome is read for void only
```

The three vanilla generators carry their structures (villages, fortresses, end cities); what differs from the vanilla dimension is the seed, the height and the sky.

`sky.client` is what the client is told in DimensionDefinition: nether and end skies have no day/night, which is how those dimensions lock time. It is independent of the server-side generator.

Use `md_add_dimension_generated` for plugin-defined terrain.

Idempotent by name. Returns dim id (&gt;=3) or -1.

- Call: `api->md_add_dimension(name, spec_snbt)`
- Parameters:
    - name : `PierStr`
    - spec_snbt : `PierStr`
- Return type: `int32_t`
- Section of abi.h: Appended: bulk block reads and writes
- Position in the table: slot 292, counting from 0
- Callers in each binding:
    - Go: [`AddDimension`](../go/dimensions.md#AddDimension), [`Raw.MdAddDimension`](../go/raw.md#Raw.MdAddDimension)
    - Zig: [`dimensions.addDimension`](../zig/dimensions.md#dimensions.addDimension)

### `md_retire_dimension` {#md_retire_dimension}

```c
int32_t (*md_retire_dimension)(PierStr name);
```

Retire a custom dimension: drop it from `dimension_config`.json, from the host's own tables and from the dimension factory, so nothing registers it on the next boot and it stops appearing in `md_list_dimensions`.

This is not a delete. The chunks the dimension wrote are still in the save, the engine still holds the id it was given for this session, and a player standing in it is not moved. What ends is the host's willingness to register the name again from its own config.

The id is not returned to the pool. A retired name registered again is a new dimension and gets a fresh id, which leaves the old chunks orphaned on disk and costs space. Handing the number back instead would point the new dimension at the terrain of the old one, and nothing about that is recoverable, so the cheaper mistake is the one this makes.

Returns one of PIER\_RETIRE\_\*. Only `PIER_RETIRE_OK` changed anything; every other answer leaves the config, the tables and the factory as they were, so a caller that owns data about the dimension keeps it.

- Call: `api->md_retire_dimension(name)`
- Parameters:
    - name : `PierStr`
- Return type: `int32_t`
- Section of abi.h: Appended: bulk block reads and writes
- Position in the table: slot 293, counting from 0
- Callers in each binding:
    - Go: [`RetireDimension`](../go/dimensions.md#RetireDimension), [`Raw.MdRetireDimension`](../go/raw.md#Raw.MdRetireDimension)
    - Zig: [`dimensions.retireDimension`](../zig/dimensions.md#dimensions.retireDimension)

### `md_add_dimension_generated` {#md_add_dimension_generated}

```c
int32_t (*md_add_dimension_generated)(PierModHandle mod, PierStr name, PierStr spec_snbt,
                                      PierStr material_palette, PierStr biome_palette,
                                      PierGenerateChunkFn fn, void* user, PierReleaseFn release);
```

Register a dimension the calling mod fills itself.

`spec_snbt` is the shape of `md_add_dimension` without its terrain section:

```text
{seed:<u32>,
 height:{min:<int>,max:<int>},        multiples of 16, inside the world range
 sky:{client:"overworld"|"nether"|"end", skylight:<bool>, weather:<bool>,
      time:<0..23999, optional>}}
```

For native structure blueprints use terrain:{kind:"supplied",structures:\[{id, spacing,y,tiles:\[{x,y,z,template}\]}\]}. spacing is 1..1024 chunks; start chunks are integer multiples on both axes. Tile offsets are blocks relative to the start chunk's NW corner and base Y. Each Bedrock template compound fits one chunk horizontally and the dimension height; its chunk offset is within 32 chunks on each axis. Blocks and block entities are supported, not actors. An optional long terrain.chest\_loot\_seed seeds each template Chest that has a LootTable string but no LootTableSeed. The table must resolve to native pools at registration and Items must be absent or empty. At placement the host mixes the supplied base seed, dimension name, table path and absolute block position. An explicit int LootTableSeed keeps its native behavior. Saved chests are not reseeded. Templates are compiled at registration, not stored in the dimension config. A live generator cannot change its structures until the next server start.

Alternatively give terrain:{kind:"native",generator:"nether",`post_process`:1b, structures:0b} for a callback after native decoration (overworld, nether, end). structures defaults to true. Unlisted blocks are preserved on an overlay.

`material_palette` and `biome_palette` are newline-separated names. Material index 0 must be air and is what an untouched column holds. Every name is resolved once, here: a name outside the block or biome registry refuses the registration rather than becoming a hole in the terrain later.

`fn` is called on chunk worker threads; the contract is on PierGenerateChunkFn and is not the usual one. `user` is passed back untouched and is never read.

The dimension, its id and its spec are persisted exactly as `md_add_dimension` persists them, so it comes back on the next boot -- but the terrain does not until a provider registers again. Generation never requests neighbouring chunks. A material may be a namespaced block or single-line block-state SNBT. On success the host calls optional release(user) once, on replacement, retirement or teardown before unloading the DLL, after all fills finish. On failure the caller retains user. Release must not throw or call host slots.

Idempotent by name. Returns dim id (&gt;=3) or -1.

- Call: `api->md_add_dimension_generated(mod, name, spec_snbt, material_palette, biome_palette, fn, user, release)`
- Parameters:
    - mod : `PierModHandle`
    - name : `PierStr`
    - spec_snbt : `PierStr`
    - material_palette : `PierStr`
    - biome_palette : `PierStr`
    - fn : `PierGenerateChunkFn`
    - user : `void*`
    - release : `PierReleaseFn`
- Return type: `int32_t`
- Section of abi.h: Dimensions whose terrain belongs to the mod
- Position in the table: slot 295, counting from 0
- Callers in each binding:
    - Go: [`AddGeneratedDimension`](../go/dimensions.md#AddGeneratedDimension)
    - Zig: [`dimensions.addDimensionGenerated`](../zig/dimensions.md#dimensions.addDimensionGenerated)

### `md_set_dimension_cells` {#md_set_dimension_cells}

```c
bool (*md_set_dimension_cells)(int32_t dim_id, int32_t cell, int32_t gap);
```

Give a generated dimension the cell geometry its confinement rules use.

`PIER_DIMRULE_PISTON_CROSS_CELL` and `PIER_DIMRULE_ENTITY_CROSS_CELL` ask whether two positions are in the same cell, and that needs the grid. The geometry belongs to whatever the mod generated, so the mod states it; the hooks stay here because they are engine hooks. `cell` and `gap` are in blocks, `cell` positive; a gap of zero means the cells touch. Passing cell 0 removes the geometry and with it any answer the two rules could give.

Returns false when the id is not a dimension this host registered.

- Call: `api->md_set_dimension_cells(dim_id, cell, gap)`
- Parameters:
    - dim_id : `int32_t`
    - cell : `int32_t`
    - gap : `int32_t`
- Return type: `bool`
- Section of abi.h: Dimensions whose terrain belongs to the mod
- Position in the table: slot 296, counting from 0
- Callers in each binding:
    - Go: [`SetDimensionCells`](../go/dimensions.md#SetDimensionCells), [`Raw.MdSetDimensionCells`](../go/raw.md#Raw.MdSetDimensionCells)
    - Zig: [`dimensions.setDimensionCells`](../zig/dimensions.md#dimensions.setDimensionCells)

### `md_set_dimension_suspended` {#md_set_dimension_suspended}

```c
bool (*md_set_dimension_suspended)(PierModHandle mod, int32_t dim, bool suspended);
```

Suspends or resumes a custom dimension. A suspended dimension is not ticked: `Dimension::tick` and `Dimension::tickRedstone` return before the engine runs them, so nothing in it moves, grows, spawns or computes a circuit, and the chunks nobody holds go to the chunk garbage collector. The dimension object, its saved data and its id stay, and resuming clears the flag. A player inside stands in a frozen world: keeping players out, and resuming before one enters, is the caller's job. A suspension belongs to the mod that set it, another mod cannot lift it, and it is lifted when that mod unloads. Returns false when dim is not a custom dimension of this host, when another mod holds the suspension, or when the hooks cannot be installed. Server thread only.

- Call: `api->md_set_dimension_suspended(mod, dim, suspended)`
- Parameters:
    - mod : `PierModHandle`
    - dim : `int32_t`
    - suspended : `bool`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 394, counting from 0
- Callers in each binding:
    - Go: [`Raw.MdSetDimensionSuspended`](../go/raw.md#Raw.MdSetDimensionSuspended)

### `md_dimension_suspended` {#md_dimension_suspended}

```c
int32_t (*md_dimension_suspended)(int32_t dim);
```

1 when the custom dimension is suspended, 0 when it runs, -1 when dim is not a custom dimension of this host.

- Call: `api->md_dimension_suspended(dim)`
- Parameters:
    - dim : `int32_t`
- Return type: `int32_t`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 395, counting from 0
- Callers in each binding:
    - Go: [`Raw.MdDimensionSuspended`](../go/raw.md#Raw.MdDimensionSuspended)

## Types {#types}

### `PierChunkRequest` {#PierChunkRequest}

```c
typedef struct PierChunkRequest
{
    int32_t dim_id;
    int32_t chunk_x;
    int32_t chunk_z;
    int32_t min_y;
    int32_t height;
    uint16_t* out_materials;
    uint16_t* out_biomes;
    /** Secondary block layer, same layout as out_materials; zero means air. */
    uint16_t* out_extra;
    /** Optional biome overrides (UINT16_MAX = use column). Same cell layout. */
    uint16_t* out_biomes_3d;
    /** Nonzero during native post-processing. Buffers start with native palette
     * indices, or UINT16_MAX for unlisted values. Unmodified cells are preserved.
     * Column biomes are unused in this mode; read/write the 3-D cells instead. */
    bool native_overlay;
    /** Stage block-entity SNBT for a local X/Z and absolute Y. The final block
     * determines the actor type; coordinates are supplied by the host. Calls
     * are synchronous and valid only inside this callback, on this thread. */
    void* context;
    bool (*put_block_entity)(void* context, uint8_t x, int32_t y, uint8_t z, PierStr snbt);
    /** Reads original native overlay data, never staged writes. Kind 0: primary block
     * state SNBT; 1: extra block state SNBT; 2: biome registry name; 3: block entity
     * SNBT. False when absent, out of bounds, or not an overlay. Copy during sink. */
    bool (*read_original)(void* context, int32_t kind, uint8_t x, int32_t y, uint8_t z,
                          void* sink_ctx, PierStrSink sink);
} PierChunkRequest;
```

One chunk asked of a mod that supplies its own terrain.

`out_materials` is 256 \* height entries, indexed (x \* 16 + z) \* height + y, y counted up from `min_y`. `out_biomes` is 256 entries, one per column. Both hold indices into the palettes given at registration; index 0 of the material palette is air. The host owns both buffers and reuses them, so a callback writes and keeps nothing.

The host resolves the indices to blocks and biomes once, at registration. That is why the terrain never crosses this boundary as block names: a chunk is 98k lookups, and doing them per chunk is the difference between a generator and a stall.

### `PierGenerateChunkFn` {#PierGenerateChunkFn}

```c
typedef int32_t (*PierGenerateChunkFn)(void* user, const PierChunkRequest* request);
```

Fills one chunk. Non-zero means filled; zero means the mod could not, and the host discards all output: a supplied chunk is empty for now and is not saved, so that it is asked for again when it is next loaded; an overlay keeps the native one.

THREADING, and this one is the opposite of the rest of this file: the host calls this on its CHUNK WORKER THREADS, several at once, for different chunks of the same dimension. The host serializes nothing.

```text
- It must be safe to run concurrently with itself.
- It must give the same answer for the same (dim_id, chunk_x, chunk_z) forever:
  chunks are generated once and saved, and a neighbour generated later from a
  different answer leaves a seam that no later edit can remove.
- It must not call any other slot on this API. Every one of them is written for the
  server thread, and a call from here reaches a state nothing is holding a lock on.
- It must not throw across the boundary.
```

A generator that reads only what registration handed it satisfies all four. One that consults live world state satisfies none of them.

### `PierPaletteSink` {#PierPaletteSink}

```c
typedef void (*PierPaletteSink)(void* ctx, uint32_t index, PierStr name, PierStr snbt);
```

Palette sink for `scan_region_indexed`: invoked once per distinct block state met in the region, before the first cell that uses it. Indices count from 0 in the order of first appearance and are valid for that one call only.

```text
name : block type name, e.g. "minecraft:stone".
snbt : full block serialization (name + states + version) as SNBT.
```

### `PierCellSink` {#PierCellSink}

```c
typedef void (*PierCellSink)(void* ctx, int32_t x, int32_t y, int32_t z, uint32_t index);
```

Cell sink for `scan_region_indexed`: one call per cell with its palette index.

### `PierBlockCell` {#PierBlockCell}

```c
typedef struct PierBlockCell
{
    int32_t x;
    int32_t y;
    int32_t z;
    uint32_t index;
} PierBlockCell;
```

One cell of `edit_set_blocks`: a position and an index into the palette the same call passes.

## `PierDimRule` {#PierDimRule}

Per-dimension behavior rules for `md_set_dimension_rule`.

These are deliberately NOT a mirror of any engine enum: they name things the loader intercepts itself. Values are ABI — append only, never renumber.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_DIMRULE_SPAWN_MONSTER"></span>`PIER_DIMRULE_SPAWN_MONSTER` | `0` | natural hostile spawns |
| <span id="PIER_DIMRULE_SPAWN_ANIMAL"></span>`PIER_DIMRULE_SPAWN_ANIMAL` | `1` | natural passive spawns |
| <span id="PIER_DIMRULE_SPAWN_SPAWNER"></span>`PIER_DIMRULE_SPAWN_SPAWNER` | `2` | spawns from mob spawners |
| <span id="PIER_DIMRULE_EXPLODE_BLOCKS"></span>`PIER_DIMRULE_EXPLODE_BLOCKS` | `3` | explosions damaging terrain |
| <span id="PIER_DIMRULE_FIRE_SPREAD"></span>`PIER_DIMRULE_FIRE_SPREAD` | `4` | fire spreading to neighbours |
| <span id="PIER_DIMRULE_MOB_GRIEFING"></span>`PIER_DIMRULE_MOB_GRIEFING` | `5` | mobs changing blocks |
| <span id="PIER_DIMRULE_PROJECTILE"></span>`PIER_DIMRULE_PROJECTILE` | `6` | projectile spawns |
| <span id="PIER_DIMRULE_PISTON_PUSH"></span>`PIER_DIMRULE_PISTON_PUSH` | `7` | pistons moving blocks |
| <span id="PIER_DIMRULE_LIQUID_FLOW"></span>`PIER_DIMRULE_LIQUID_FLOW` | `8` | water/lava spreading |
| <span id="PIER_DIMRULE_FARMLAND_DECAY"></span>`PIER_DIMRULE_FARMLAND_DECAY` | `9` | farmland trampled back to dirt |
| <span id="PIER_DIMRULE_RIDE"></span>`PIER_DIMRULE_RIDE` | `10` | mounting boats/minecarts/animals |
| <span id="PIER_DIMRULE_PISTON_CROSS_CELL"></span>`PIER_DIMRULE_PISTON_CROSS_CELL` | `11` | The same value under the spelling a plot world uses. Both names are permanent: removing one is a deletion, which §2.2 makes advance both version numbers. |
| <span id="PIER_DIMRULE_PISTON_CROSS_PLOT"></span>`PIER_DIMRULE_PISTON_CROSS_PLOT` | `11` | RETIRED since 26.20.3, use `PIER_DIMRULE_PISTON_CROSS_CELL` |
| <span id="PIER_DIMRULE_ENTITY_CROSS_CELL"></span>`PIER_DIMRULE_ENTITY_CROSS_CELL` | `12` |  |
| <span id="PIER_DIMRULE_ENTITY_CROSS_PLOT"></span>`PIER_DIMRULE_ENTITY_CROSS_PLOT` | `12` | RETIRED since 26.20.3, use `PIER_DIMRULE_ENTITY_CROSS_CELL` |

## `PIER_RETIRE_*` {#PIER_RETIRE_OK-group}

native\_\* return codes.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_RETIRE_OK"></span>`PIER_RETIRE_OK` | `0` | retired: dropped from the config, the tables and the factory |
| <span id="PIER_RETIRE_NOT_FOUND"></span>`PIER_RETIRE_NOT_FOUND` | `1` | the host has no dimension of this name; also a second call |
| <span id="PIER_RETIRE_UNVERIFIED"></span>`PIER_RETIRE_UNVERIFIED` | `2` | its id could not be confirmed against the config |
| <span id="PIER_RETIRE_SAVE_FAILED"></span>`PIER_RETIRE_SAVE_FAILED` | `3` | `dimension_config`.json could not be written |
| <span id="PIER_RETIRE_UNAVAILABLE"></span>`PIER_RETIRE_UNAVAILABLE` | `4` | this host was built without the dimension capability |
