# Bulk world editing

??? note "Section notes in abi.h"

    **Bulk world editing, appended and struct\_size-gated.**

    What `set_block` does for one block and its default state, for block states and block entities as NBT, for whole regions, and for entities respawned from saved NBT.

    `update_flags` is a bitmask: 1 = notify neighbours, 2 = sync client, 3 = both (equivalent to /setblock), 0 = neither (fastest for bulk fills, but the caller must resync afterwards). Server thread only.

    **Appended: bulk block reads and writes**

    **Host information. Thread-safe.**

    World snapshots. Server thread. A successful call sinks one UTF-8 JSON value. False indicates an unavailable world or chunk, or invalid arguments. Chunk queries never load a chunk. The snapshot is independent of later world changes.

    **Added since ABI v3 was released.**

    A host whose table ends before one of these refuses a mod that was built against it.

## Slots {#slots}

### `edit_set_block_nbt` {#edit_set_block_nbt}

```c
bool (*edit_set_block_nbt)(
    int32_t dim, int32_t x, int32_t y, int32_t z, PierStr snbt, int32_t update_flags);
```

Write a block from serialized NBT ({name,states,version}, i.e. the shape `get_block` produces).

- Call: `api->edit_set_block_nbt(dim, x, y, z, snbt, update_flags)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - snbt : `PierStr`
    - update_flags : `int32_t`
- Return type: `bool`
- Section of abi.h: Bulk world editing, appended and struct\_size-gated.
- Position in the table: slot 266, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.SetNBT`](../go/block.md#BlockAt.SetNBT), [`Raw.EditSetBlockNbt`](../go/raw.md#Raw.EditSetBlockNbt)
    - Zig: [`world.setBlockNbt`](../zig/world.md#world.setBlockNbt)

### `edit_set_block_states` {#edit_set_block_states}

```c
bool (*edit_set_block_states)(
    int32_t dim, int32_t x, int32_t y, int32_t z, PierStr name, PierStr states_snbt,
    int32_t update_flags);
```

Write a block from a name + optional partial states. An empty `states_snbt` means all-default states; the version is taken from the default state on the loader side — the caller must not supply one.

- Call: `api->edit_set_block_states(dim, x, y, z, name, states_snbt, update_flags)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - name : `PierStr`
    - states_snbt : `PierStr`
    - update_flags : `int32_t`
- Return type: `bool`
- Section of abi.h: Bulk world editing, appended and struct\_size-gated.
- Position in the table: slot 267, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.SetStates`](../go/block.md#BlockAt.SetStates), [`Raw.EditSetBlockStates`](../go/raw.md#Raw.EditSetBlockStates)
    - Zig: [`world.setBlockStates`](../zig/world.md#world.setBlockStates)

### `edit_set_block_entity` {#edit_set_block_entity}

```c
bool (*edit_set_block_entity)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr snbt);
```

Write a block entity's NBT back (`BlockActor::load`). The cell must already hold the matching block.

- Call: `api->edit_set_block_entity(dim, x, y, z, snbt)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: Bulk world editing, appended and struct\_size-gated.
- Position in the table: slot 268, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.SetEntitySNBT`](../go/block.md#BlockAt.SetEntitySNBT), [`Raw.EditSetBlockEntity`](../go/raw.md#Raw.EditSetBlockEntity)
    - Zig: [`world.setBlockEntity`](../zig/world.md#world.setBlockEntity)

### `edit_spawn_entity_nbt` {#edit_spawn_entity_nbt}

```c
bool (*edit_spawn_entity_nbt)(
    int32_t dim, PierStr snbt, bool use_pos, double x, double y, double z,
    PierActorId* out);
```

Spawn an entity from full NBT (the inverse of `actor_snapshot`). When `use_pos` is true, (x,y,z) overrides the Pos tag; the UniqueID is reassigned by the engine and returned via out.

- Call: `api->edit_spawn_entity_nbt(dim, snbt, use_pos, x, y, z, out)`
- Parameters:
    - dim : `int32_t`
    - snbt : `PierStr`
    - use_pos : `bool`
    - x : `double`
    - y : `double`
    - z : `double`
    - out : `PierActorId*`
- Return type: `bool`
- Section of abi.h: Bulk world editing, appended and struct\_size-gated.
- Position in the table: slot 269, counting from 0
- Callers in each binding:
    - Go: [`SpawnEntityNBT`](../go/edit.md#SpawnEntityNBT), [`Raw.EditSpawnEntityNbt`](../go/raw.md#Raw.EditSpawnEntityNbt)
    - Zig: [`world.spawnEntityNbt`](../zig/world.md#world.spawnEntityNbt)

### `edit_trace_ray` {#edit_trace_ray}

```c
bool (*edit_trace_ray)(
    PierActorId id, float max_dist, bool include_actors, bool include_blocks, void* ctx,
    PierStrSink sink);
```

Ray trace yielding the BLOCK coordinate and hit face: {type, block:\[x,y,z\], facing, pos:\[x,y,z\], entity}. Type is 0 for a block, 1 for an actor, 2 for an out-of-range actor, or 3 for a miss. On block hits, new hosts also supply `block_name`.

- Call: `api->edit_trace_ray(id, max_dist, include_actors, include_blocks, ctx, sink)`
- Parameters:
    - id : `PierActorId`
    - max_dist : `float`
    - include_actors : `bool`
    - include_blocks : `bool`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Bulk world editing, appended and struct\_size-gated.
- Position in the table: slot 270, counting from 0
- Callers in each binding:
    - Go: [`Entity.TraceRayBlocks`](../go/entity.md#Entity.TraceRayBlocks), [`Raw.EditTraceRay`](../go/raw.md#Raw.EditTraceRay)
    - Zig: [`Entity.traceRayBlocks`](../zig/entity.md#Entity.traceRayBlocks)

### `edit_fill_region` {#edit_fill_region}

```c
int64_t (*edit_fill_region)(int32_t dimension, int32_t x1, int32_t y1, int32_t z1,
                            int32_t x2, int32_t y2, int32_t z2, PierStr block_spec,
                            int32_t update_flags);
```

Fills a box with one block. `block_spec` is a bare name such as "minecraft:stone" or full SNBT; it is resolved once for the whole box. `update_flags` is as in `edit_set_block_nbt`: bit 1 notifies neighbours, bit 2 syncs the client; 0 is the fastest and leaves the client to catch up on the next chunk send. Returns the number of cells written, or -1 if the dimension is not ready, the spec does not resolve, or the box exceeds 2^24 cells. Server thread only.

- Call: `api->edit_fill_region(dimension, x1, y1, z1, x2, y2, z2, block_spec, update_flags)`
- Parameters:
    - dimension : `int32_t`
    - x1 : `int32_t`
    - y1 : `int32_t`
    - z1 : `int32_t`
    - x2 : `int32_t`
    - y2 : `int32_t`
    - z2 : `int32_t`
    - block_spec : `PierStr`
    - update_flags : `int32_t`
- Return type: `int64_t`
- Section of abi.h: Appended: bulk block reads and writes
- Position in the table: slot 289, counting from 0
- Callers in each binding:
    - Go: [`FillRegion`](../go/edit.md#FillRegion), [`Raw.EditFillRegion`](../go/raw.md#Raw.EditFillRegion)
    - Zig: [`world.fillRegion`](../zig/world.md#world.fillRegion)

### `edit_set_blocks` {#edit_set_blocks}

```c
int64_t (*edit_set_blocks)(int32_t dimension, PierStr const* palette, uint32_t palette_count,
                           PierBlockCell const* cells, size_t cell_count, int32_t update_flags);
```

Writes many cells in one call. palette holds `palette_count` block specs, each resolved once; every cell names one by index. A cell whose index is out of range, or whose block did not resolve, is skipped and counted in the return value's complement. Returns the number of cells written, or -1 if the dimension is not ready or a pointer is null with a non-zero count. Server thread only.

- Call: `api->edit_set_blocks(dimension, palette, palette_count, cells, cell_count, update_flags)`
- Parameters:
    - dimension : `int32_t`
    - palette : `PierStr const*`
    - palette_count : `uint32_t`
    - cells : `PierBlockCell const*`
    - cell_count : `size_t`
    - update_flags : `int32_t`
- Return type: `int64_t`
- Section of abi.h: Appended: bulk block reads and writes
- Position in the table: slot 290, counting from 0
- Callers in each binding:
    - Go: [`SetBlocks`](../go/edit.md#SetBlocks)
    - Zig: [`world.setBlocks`](../zig/world.md#world.setBlocks)

### `replace_block_preserving_entity` {#replace_block_preserving_entity}

```c
bool (*replace_block_preserving_entity)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr block, int32_t flags);
```

Replaces the block at a loaded position and retains its compatible block actor. Refuses an incompatible replacement before changing the cell.

- Call: `api->replace_block_preserving_entity(dim, x, y, z, block, flags)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - block : `PierStr`
    - flags : `int32_t`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 367, counting from 0
- Callers in each binding:
    - Go: [`Raw.ReplaceBlockPreservingEntity`](../go/raw.md#Raw.ReplaceBlockPreservingEntity)

### `redstone_snapshot` {#redstone_snapshot}

```c
bool (*redstone_snapshot)(int32_t dimension, int32_t min_x, int32_t min_y, int32_t min_z,
                          int32_t max_x, int32_t max_y, int32_t max_z,
                          void* ctx, PierBytesSink sink);
```

What the redstone inside a box remembers and no block state shows: the delay lines of repeaters, what comparators have measured, burnout counters, pulses, power levels and the block ticks still pending. Little-endian NBT, one root compound. The caller keeps it as it is and hands it to `edit_place` with a copy of the same box, at any position. Take it in the same tick as the blocks. Corners are inclusive. False for a dimension that is not ready, a chunk that is not loaded, or a box of more than 2^20 cells. Server thread only.

- Call: `api->redstone_snapshot(dimension, min_x, min_y, min_z, max_x, max_y, max_z, ctx, sink)`
- Parameters:
    - dimension : `int32_t`
    - min_x : `int32_t`
    - min_y : `int32_t`
    - min_z : `int32_t`
    - max_x : `int32_t`
    - max_y : `int32_t`
    - max_z : `int32_t`
    - ctx : `void*`
    - sink : `PierBytesSink`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 413, counting from 0

### `edit_place` {#edit_place}

```c
bool (*edit_place)(PierModHandle mod, PierPlacement const* what, void* ctx, PierStrSink sink);
```

Puts a saved box down as it was saved and keeps it that way while it settles. Placing a block runs its own code, which can change what was written: a redstone wire comes out dark. Every cell is read back and corrected, then the redstone gets the state it was saved with, or without a snapshot the one its blocks show. Clients get each block entity together with its block, so an extended piston is never drawn retracted. For `hold_ticks` the box refuses every change, a player's and a command's too, and what a player tried is shown to them as it still is. Entities inside stand still. What gets past that is put back, at the latest when the time is over. A placement that reaches into one still held ends the older hold first. Nothing is written unless the whole request can be read. A successful call sinks one JSON object of counts: written (cells changed), corrected (cells the placing code had altered), wrong (blocks that still differ), components (redstone given its saved state), derived (redstone set from its blocks), unmatched (saved redstone with no counterpart), ticks, `block_entities` and `without_entity`. Beside them stand altered, the corrected cells by block name; restless, the derived redstone by block name that will change at once, as it was running when saved or gets power from outside; and memory, which is "saved", "none" or "unreadable" for the snapshot. False with the reason in the log for a dimension that is not ready, a chunk that is not loaded, an unknown block, a box of more than 2^20 cells or past the height limits, or a call from inside a redstone update. Server thread only.

- Call: `api->edit_place(mod, what, ctx, sink)`
- Parameters:
    - mod : `PierModHandle`
    - what : `PierPlacement const*`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 414, counting from 0

### `region_hold` {#region_hold}

```c
uint64_t (*region_hold)(PierModHandle mod, int32_t dimension, int32_t min_x, int32_t min_y, int32_t min_z,
                        int32_t max_x, int32_t max_y, int32_t max_z);
```

Stops everything inside a box until `region_release`, or until the mod unloads or the world closes: neighbor updates, scheduled and random ticks, block entities, redstone, entities, liquids, pistons and explosions from outside, hoppers beside it. Pending ticks keep their distance and run out after the release. Players can still build and break inside, and commands, scripts and mods can write; no update follows from it. A lever can be turned and takes effect at the release. Players and what they ride move freely. Corners are inclusive, up to 1024 blocks a side. Returns the hold, or 0 for a dimension that is not ready, corners the wrong way round, a longer side, or hooks this version does not allow. Server thread only.

- Call: `api->region_hold(mod, dimension, min_x, min_y, min_z, max_x, max_y, max_z)`
- Parameters:
    - mod : `PierModHandle`
    - dimension : `int32_t`
    - min_x : `int32_t`
    - min_y : `int32_t`
    - min_z : `int32_t`
    - max_x : `int32_t`
    - max_y : `int32_t`
    - max_z : `int32_t`
- Return type: `uint64_t`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 415, counting from 0
- Callers in each binding:
    - Go: [`Raw.RegionHold`](../go/raw.md#Raw.RegionHold)

### `region_release` {#region_release}

```c
bool (*region_release)(PierModHandle mod, uint64_t hold);
```

Ends a hold with one of the next two ticks, the one on the beat redstone was stopped on. False for one that is not the calling mod's or is ending already. Thread-safe.

- Call: `api->region_release(mod, hold)`
- Parameters:
    - mod : `PierModHandle`
    - hold : `uint64_t`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 416, counting from 0
- Callers in each binding:
    - Go: [`Raw.RegionRelease`](../go/raw.md#Raw.RegionRelease)

## Types {#types}

### `PierCellData` {#PierCellData}

```c
typedef struct PierCellData
{
    uint32_t cell;
    PierStr snbt;
} PierCellData;
```

The block entity of one cell of a PierPlacement, as SNBT.

### `PierPlacement` {#PierPlacement}

```c
typedef struct PierPlacement
{
    uint32_t struct_size;
    int32_t dimension;
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t size_x;
    int32_t size_y;
    int32_t size_z;
    uint32_t palette_count;
    uint32_t hold_ticks;
    PierStr const* palette;
    int32_t const* cells;
    size_t cell_count;
    PierCellData const* block_entities;
    size_t block_entity_count;
    uint8_t const* redstone;
    size_t redstone_len;
    bool notify;
    uint8_t rotation;
} PierPlacement;
```

What `edit_place` puts down: a saved box of blocks whose lowest corner comes to x, y, z. Cells count as in a Bedrock structure file, (x \* `size_y` + y) \* `size_z` + z from the lowest corner of the box as it was saved.

```text
struct_size    : sizeof(PierPlacement) in the caller's build. The host reads fields past
                 it as zero, so later ones can be added at the end.
palette        : block specs, as edit_set_blocks takes them.
cells          : two palette indices per cell, the block and then the block sharing its
                 cell, such as water. -1 leaves the block that is there; a cell with a
                 block of its own and -1 beside it loses the water it had.
block_entities : coordinates inside the SNBT are replaced by those of the cell. Any
                 other position in it has to be the one it has in the new place.
redstone       : bytes of redstone_snapshot for a box of this size, or empty.
hold_ticks     : how long nothing may change the box afterwards, 0 to 1200 game ticks.
notify         : tells the blocks on both sides of the box's faces about each other once
                 that time is over. Without it nothing beside the box is updated.
rotation       : quarter turns, clockwise seen from above, 0 to 3. Sizes, cells and the
                 rest are given as saved; the host turns them, blocks included, as the
                 game does with a structure it loads. An odd turn swaps the box's x and z.
```
