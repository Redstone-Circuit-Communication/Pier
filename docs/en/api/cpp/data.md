# NBT and the key-value database

??? note "Section notes in abi.h"

    **§I NBT binary, KvDb (thread-safe), system & server info**

    **Host information. Thread-safe.**

    World snapshots. Server thread. A successful call sinks one UTF-8 JSON value. False indicates an unavailable world or chunk, or invalid arguments. Chunk queries never load a chunk. The snapshot is independent of later world changes.

    **Added since ABI v3 was released.**

    A host whose table ends before one of these refuses a mod that was built against it.

## Slots {#slots}

### `nbt_snbt_to_binary` {#nbt_snbt_to_binary}

```c
bool (*nbt_snbt_to_binary)(PierStr snbt, int32_t fmt, void* ctx, PierBytesSink sink);
```

fmt: 0=disk little-endian, 1=network.

- Call: `api->nbt_snbt_to_binary(snbt, fmt, ctx, sink)`
- Parameters:
    - snbt : `PierStr`
    - fmt : `int32_t`
    - ctx : `void*`
    - sink : `PierBytesSink`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 157, counting from 0
- Callers in each binding:
    - Go: [`SnbtToBinary`](../go/data.md#SnbtToBinary)
    - Zig: [`nbt.snbtToBinary`](../zig/nbt.md#nbt.snbtToBinary)

### `nbt_binary_to_snbt` {#nbt_binary_to_snbt}

```c
bool (*nbt_binary_to_snbt)(uint8_t const* data, size_t len, int32_t fmt, void* ctx, PierStrSink sink);
```

- Call: `api->nbt_binary_to_snbt(data, len, fmt, ctx, sink)`
- Parameters:
    - data : `uint8_t const*`
    - len : `size_t`
    - fmt : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 158, counting from 0
- Callers in each binding:
    - Go: [`BinaryToSnbt`](../go/data.md#BinaryToSnbt), [`Raw.NbtBinaryToSnbt`](../go/raw.md#Raw.NbtBinaryToSnbt)
    - Zig: [`nbt.binaryToSnbt`](../zig/nbt.md#nbt.binaryToSnbt)

### `kvdb_open` {#kvdb_open}

```c
PierKvDbHandle (*kvdb_open)(PierModHandle mod, PierStr path, bool create_if_missing);
```

!!! note "Group note"

    KvDb: THREAD-SAFE (internal mutex). Paths are confined to the mod's own data directory; ".." and absolute paths are rejected. Handles are owned by the loader and force-closed (with a warning) at mod unload.

- Call: `api->kvdb_open(mod, path, create_if_missing)`
- Parameters:
    - mod : `PierModHandle`
    - path : `PierStr`
    - create_if_missing : `bool`
- Return type: `PierKvDbHandle`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 159, counting from 0
- Callers in each binding:
    - Go: [`OpenKvDb`](../go/data.md#OpenKvDb), [`Raw.KvdbOpen`](../go/raw.md#Raw.KvdbOpen)

### `kvdb_close` {#kvdb_close}

```c
void (*kvdb_close)(PierKvDbHandle h);
```

!!! note "Group note"

    KvDb: THREAD-SAFE (internal mutex). Paths are confined to the mod's own data directory; ".." and absolute paths are rejected. Handles are owned by the loader and force-closed (with a warning) at mod unload.

- Call: `api->kvdb_close(h)`
- Parameters:
    - h : `PierKvDbHandle`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 160, counting from 0
- Callers in each binding:
    - Go: [`KvDb.Close`](../go/data.md#KvDb.Close), [`Raw.KvdbClose`](../go/raw.md#Raw.KvdbClose)
    - Zig: [`kvdb.KvDb.close`](../zig/data.md#kvdb.KvDb.close)

### `kvdb_get` {#kvdb_get}

```c
bool (*kvdb_get)(PierKvDbHandle h, PierStr key, void* ctx, PierStrSink sink);
```

!!! note "Group note"

    KvDb: THREAD-SAFE (internal mutex). Paths are confined to the mod's own data directory; ".." and absolute paths are rejected. Handles are owned by the loader and force-closed (with a warning) at mod unload.

- Call: `api->kvdb_get(h, key, ctx, sink)`
- Parameters:
    - h : `PierKvDbHandle`
    - key : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 161, counting from 0
- Callers in each binding:
    - Go: [`KvDb.Get`](../go/data.md#KvDb.Get), [`Raw.KvdbGet`](../go/raw.md#Raw.KvdbGet)
    - Zig: [`kvdb.KvDb.get`](../zig/data.md#kvdb.KvDb.get)

### `kvdb_set` {#kvdb_set}

```c
bool (*kvdb_set)(PierKvDbHandle h, PierStr key, PierStr value);
```

!!! note "Group note"

    KvDb: THREAD-SAFE (internal mutex). Paths are confined to the mod's own data directory; ".." and absolute paths are rejected. Handles are owned by the loader and force-closed (with a warning) at mod unload.

- Call: `api->kvdb_set(h, key, value)`
- Parameters:
    - h : `PierKvDbHandle`
    - key : `PierStr`
    - value : `PierStr`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 162, counting from 0
- Callers in each binding:
    - Go: [`KvDb.Set`](../go/data.md#KvDb.Set), [`Raw.KvdbSet`](../go/raw.md#Raw.KvdbSet)
    - Zig: [`kvdb.KvDb.set`](../zig/data.md#kvdb.KvDb.set)

### `kvdb_del` {#kvdb_del}

```c
bool (*kvdb_del)(PierKvDbHandle h, PierStr key);
```

!!! note "Group note"

    KvDb: THREAD-SAFE (internal mutex). Paths are confined to the mod's own data directory; ".." and absolute paths are rejected. Handles are owned by the loader and force-closed (with a warning) at mod unload.

- Call: `api->kvdb_del(h, key)`
- Parameters:
    - h : `PierKvDbHandle`
    - key : `PierStr`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 163, counting from 0
- Callers in each binding:
    - Go: [`KvDb.Delete`](../go/data.md#KvDb.Delete), [`Raw.KvdbDel`](../go/raw.md#Raw.KvdbDel)
    - Zig: [`kvdb.KvDb.del`](../zig/data.md#kvdb.KvDb.del)

### `kvdb_has` {#kvdb_has}

```c
bool (*kvdb_has)(PierKvDbHandle h, PierStr key);
```

!!! note "Group note"

    KvDb: THREAD-SAFE (internal mutex). Paths are confined to the mod's own data directory; ".." and absolute paths are rejected. Handles are owned by the loader and force-closed (with a warning) at mod unload.

- Call: `api->kvdb_has(h, key)`
- Parameters:
    - h : `PierKvDbHandle`
    - key : `PierStr`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 164, counting from 0
- Callers in each binding:
    - Go: [`KvDb.Has`](../go/data.md#KvDb.Has), [`Raw.KvdbHas`](../go/raw.md#Raw.KvdbHas)
    - Zig: [`kvdb.KvDb.has`](../zig/data.md#kvdb.KvDb.has)

### `kvdb_is_empty` {#kvdb_is_empty}

```c
bool (*kvdb_is_empty)(PierKvDbHandle h);
```

!!! note "Group note"

    KvDb: THREAD-SAFE (internal mutex). Paths are confined to the mod's own data directory; ".." and absolute paths are rejected. Handles are owned by the loader and force-closed (with a warning) at mod unload.

- Call: `api->kvdb_is_empty(h)`
- Parameters:
    - h : `PierKvDbHandle`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 165, counting from 0
- Callers in each binding:
    - Go: [`KvDb.IsEmpty`](../go/data.md#KvDb.IsEmpty), [`Raw.KvdbIsEmpty`](../go/raw.md#Raw.KvdbIsEmpty)
    - Zig: [`kvdb.KvDb.isEmpty`](../zig/data.md#kvdb.KvDb.isEmpty)

### `kvdb_iter` {#kvdb_iter}

```c
void (*kvdb_iter)(PierKvDbHandle h, void* ctx, PierKvSink sink);
```

!!! note "Group note"

    KvDb: THREAD-SAFE (internal mutex). Paths are confined to the mod's own data directory; ".." and absolute paths are rejected. Handles are owned by the loader and force-closed (with a warning) at mod unload.

- Call: `api->kvdb_iter(h, ctx, sink)`
- Parameters:
    - h : `PierKvDbHandle`
    - ctx : `void*`
    - sink : `PierKvSink`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 166, counting from 0
- Callers in each binding:
    - Go: [`KvDb.Iter`](../go/data.md#KvDb.Iter)
    - Zig: [`kvdb.KvDb.pairs`](../zig/data.md#kvdb.KvDb.pairs)

### `kvdb_open_world` {#kvdb_open_world}

```c
PierKvDbHandle (*kvdb_open_world)(PierModHandle mod, PierStr path, bool create_if_missing);
```

Opens a database under this mod's data directory for the current world. Returns NULL without an active local world or when the relative path cannot be opened. The caller closes the handle with `kvdb_close`. Call from the server thread.

- Call: `api->kvdb_open_world(mod, path, create_if_missing)`
- Parameters:
    - mod : `PierModHandle`
    - path : `PierStr`
    - create_if_missing : `bool`
- Return type: `PierKvDbHandle`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 372, counting from 0
- Callers in each binding:
    - Go: [`Raw.KvdbOpenWorld`](../go/raw.md#Raw.KvdbOpenWorld)

### `nbt_display` {#nbt_display}

```c
bool (*nbt_display)(int32_t source, PierActorId actor, int32_t dim, int32_t x, int32_t y, int32_t z, PierStr path, void* ctx, PierStrSink sink);
```

Formats a live tag for display in chat, with engine colors and indentation. Server thread. source 0 reads block serialization, 1 reads its block entity at (dim,x,y,z), 2 saves actor, and 3 saves that player's selected item. Only block sources use the coordinates. path is a JSON array of compound keys (strings) and list indices (unsigned integers); \[\] selects the whole tag. The synchronous sink receives the text once. Returns false for an unavailable source, a missing or invalid path, or a failed save.

- Call: `api->nbt_display(source, actor, dim, x, y, z, path, ctx, sink)`
- Parameters:
    - source : `int32_t`
    - actor : `PierActorId`
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - path : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 375, counting from 0
- Callers in each binding:
    - Go: [`Raw.NbtDisplay`](../go/raw.md#Raw.NbtDisplay)

### `nbt_snapshot_le` {#nbt_snapshot_le}

```c
bool (*nbt_snapshot_le)(int32_t source, PierActorId id, int32_t dimension,
                        int32_t x, int32_t y, int32_t z, void* ctx, PierBytesSink sink);
```

The saved form of something live as little-endian NBT, one root compound, straight from the engine. Text loses what is not text, such as the raw bytes of a storage key. `source` counts as in `nbt_display`: 0 the block at (dimension, x, y, z), 1 its block entity, 2 the actor `id`, 3 the item that player has selected; and 4 the block that shares the cell, such as water. Actor sources ignore the coordinates, block sources `id`. False for a source that is not there or a chunk that is not loaded. Server thread only.

- Call: `api->nbt_snapshot_le(source, id, dimension, x, y, z, ctx, sink)`
- Parameters:
    - source : `int32_t`
    - id : `PierActorId`
    - dimension : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierBytesSink`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 410, counting from 0

## Types {#types}

### `PierBytesSink` {#PierBytesSink}

```c
typedef void (*PierBytesSink)(void* ctx, uint8_t const* data, size_t len);
```

Raw byte sink (binary NBT). Bytes valid only within the call frame.

### `PierKvSink` {#PierKvSink}

```c
typedef void (*PierKvSink)(void* ctx, PierStr key, PierStr value);
```

Key/value sink (`kvdb_iter`). Views valid only within the call frame.

### `PierKvDbHandle` {#PierKvDbHandle}

```c
typedef void* PierKvDbHandle;
```

Opaque handle to an open key-value database owned by the loader.
