# NBT 与键值数据库

??? note "abi.h 里的分节说明"

    **§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）**

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    世界快照。服务器线程。成功的调用向 sink 写入一个 UTF-8 JSON 值。
    返回 false 表示世界或区块不可用，或参数无效。
    区块查询从不加载区块。快照与之后的世界变化无关。

    **ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）**

    宿主的函数表如果在其中某个槽位之前就结束了，会拒绝照着它编译的 mod。

## 槽位 {#slots}

### `nbt_snbt_to_binary` {#nbt_snbt_to_binary}

```c
bool (*nbt_snbt_to_binary)(PierStr snbt, int32_t fmt, void* ctx, PierBytesSink sink);
```

`fmt`：0=磁盘格式（小端），1=网络格式。

- 调用形式：`api->nbt_snbt_to_binary(snbt, fmt, ctx, sink)`
- 参数：
    - snbt : `PierStr`
    - fmt : `int32_t`
    - ctx : `void*`
    - sink : `PierBytesSink`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 157 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`SnbtToBinary`](../go/data.md#SnbtToBinary)
    - Zig：[`nbt.snbtToBinary`](../zig/nbt.md#nbt.snbtToBinary)

### `nbt_binary_to_snbt` {#nbt_binary_to_snbt}

```c
bool (*nbt_binary_to_snbt)(uint8_t const* data, size_t len, int32_t fmt, void* ctx, PierStrSink sink);
```

- 调用形式：`api->nbt_binary_to_snbt(data, len, fmt, ctx, sink)`
- 参数：
    - data : `uint8_t const*`
    - len : `size_t`
    - fmt : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 158 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BinaryToSnbt`](../go/data.md#BinaryToSnbt)、[`Raw.NbtBinaryToSnbt`](../go/raw.md#Raw.NbtBinaryToSnbt)
    - Zig：[`nbt.binaryToSnbt`](../zig/nbt.md#nbt.binaryToSnbt)

### `kvdb_open` {#kvdb_open}

```c
PierKvDbHandle (*kvdb_open)(PierModHandle mod, PierStr path, bool create_if_missing);
```

!!! note "分组说明"

    KvDb：线程安全（内部有互斥锁）。路径限定在模组自己的数据目录里，带 `..` 的路径和绝对路径会被拒绝。句柄归加载器所有，模组卸载时会被强制关闭，并记一条警告。

- 调用形式：`api->kvdb_open(mod, path, create_if_missing)`
- 参数：
    - mod : `PierModHandle`
    - path : `PierStr`
    - create_if_missing : `bool`
- 返回值类型：`PierKvDbHandle`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 159 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`OpenKvDb`](../go/data.md#OpenKvDb)、[`Raw.KvdbOpen`](../go/raw.md#Raw.KvdbOpen)

### `kvdb_close` {#kvdb_close}

```c
void (*kvdb_close)(PierKvDbHandle h);
```

!!! note "分组说明"

    KvDb：线程安全（内部有互斥锁）。路径限定在模组自己的数据目录里，带 `..` 的路径和绝对路径会被拒绝。句柄归加载器所有，模组卸载时会被强制关闭，并记一条警告。

- 调用形式：`api->kvdb_close(h)`
- 参数：
    - h : `PierKvDbHandle`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 160 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`KvDb.Close`](../go/data.md#KvDb.Close)、[`Raw.KvdbClose`](../go/raw.md#Raw.KvdbClose)
    - Zig：[`kvdb.KvDb.close`](../zig/data.md#kvdb.KvDb.close)

### `kvdb_get` {#kvdb_get}

```c
bool (*kvdb_get)(PierKvDbHandle h, PierStr key, void* ctx, PierStrSink sink);
```

!!! note "分组说明"

    KvDb：线程安全（内部有互斥锁）。路径限定在模组自己的数据目录里，带 `..` 的路径和绝对路径会被拒绝。句柄归加载器所有，模组卸载时会被强制关闭，并记一条警告。

- 调用形式：`api->kvdb_get(h, key, ctx, sink)`
- 参数：
    - h : `PierKvDbHandle`
    - key : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 161 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`KvDb.Get`](../go/data.md#KvDb.Get)、[`Raw.KvdbGet`](../go/raw.md#Raw.KvdbGet)
    - Zig：[`kvdb.KvDb.get`](../zig/data.md#kvdb.KvDb.get)

### `kvdb_set` {#kvdb_set}

```c
bool (*kvdb_set)(PierKvDbHandle h, PierStr key, PierStr value);
```

!!! note "分组说明"

    KvDb：线程安全（内部有互斥锁）。路径限定在模组自己的数据目录里，带 `..` 的路径和绝对路径会被拒绝。句柄归加载器所有，模组卸载时会被强制关闭，并记一条警告。

- 调用形式：`api->kvdb_set(h, key, value)`
- 参数：
    - h : `PierKvDbHandle`
    - key : `PierStr`
    - value : `PierStr`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 162 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`KvDb.Set`](../go/data.md#KvDb.Set)、[`Raw.KvdbSet`](../go/raw.md#Raw.KvdbSet)
    - Zig：[`kvdb.KvDb.set`](../zig/data.md#kvdb.KvDb.set)

### `kvdb_del` {#kvdb_del}

```c
bool (*kvdb_del)(PierKvDbHandle h, PierStr key);
```

!!! note "分组说明"

    KvDb：线程安全（内部有互斥锁）。路径限定在模组自己的数据目录里，带 `..` 的路径和绝对路径会被拒绝。句柄归加载器所有，模组卸载时会被强制关闭，并记一条警告。

- 调用形式：`api->kvdb_del(h, key)`
- 参数：
    - h : `PierKvDbHandle`
    - key : `PierStr`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 163 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`KvDb.Delete`](../go/data.md#KvDb.Delete)、[`Raw.KvdbDel`](../go/raw.md#Raw.KvdbDel)
    - Zig：[`kvdb.KvDb.del`](../zig/data.md#kvdb.KvDb.del)

### `kvdb_has` {#kvdb_has}

```c
bool (*kvdb_has)(PierKvDbHandle h, PierStr key);
```

!!! note "分组说明"

    KvDb：线程安全（内部有互斥锁）。路径限定在模组自己的数据目录里，带 `..` 的路径和绝对路径会被拒绝。句柄归加载器所有，模组卸载时会被强制关闭，并记一条警告。

- 调用形式：`api->kvdb_has(h, key)`
- 参数：
    - h : `PierKvDbHandle`
    - key : `PierStr`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 164 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`KvDb.Has`](../go/data.md#KvDb.Has)、[`Raw.KvdbHas`](../go/raw.md#Raw.KvdbHas)
    - Zig：[`kvdb.KvDb.has`](../zig/data.md#kvdb.KvDb.has)

### `kvdb_is_empty` {#kvdb_is_empty}

```c
bool (*kvdb_is_empty)(PierKvDbHandle h);
```

!!! note "分组说明"

    KvDb：线程安全（内部有互斥锁）。路径限定在模组自己的数据目录里，带 `..` 的路径和绝对路径会被拒绝。句柄归加载器所有，模组卸载时会被强制关闭，并记一条警告。

- 调用形式：`api->kvdb_is_empty(h)`
- 参数：
    - h : `PierKvDbHandle`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 165 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`KvDb.IsEmpty`](../go/data.md#KvDb.IsEmpty)、[`Raw.KvdbIsEmpty`](../go/raw.md#Raw.KvdbIsEmpty)
    - Zig：[`kvdb.KvDb.isEmpty`](../zig/data.md#kvdb.KvDb.isEmpty)

### `kvdb_iter` {#kvdb_iter}

```c
void (*kvdb_iter)(PierKvDbHandle h, void* ctx, PierKvSink sink);
```

!!! note "分组说明"

    KvDb：线程安全（内部有互斥锁）。路径限定在模组自己的数据目录里，带 `..` 的路径和绝对路径会被拒绝。句柄归加载器所有，模组卸载时会被强制关闭，并记一条警告。

- 调用形式：`api->kvdb_iter(h, ctx, sink)`
- 参数：
    - h : `PierKvDbHandle`
    - ctx : `void*`
    - sink : `PierKvSink`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 166 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`KvDb.Iter`](../go/data.md#KvDb.Iter)
    - Zig：[`kvdb.KvDb.pairs`](../zig/data.md#kvdb.KvDb.pairs)

### `kvdb_open_world` {#kvdb_open_world}

```c
PierKvDbHandle (*kvdb_open_world)(PierModHandle mod, PierStr path, bool create_if_missing);
```

在当前世界分配给此模组的数据目录中打开数据库。没有本地世界或无法打开指定的相对路径时返回 NULL。请在服务端线程调用，用 kvdb_close 关闭句柄。

- 调用形式：`api->kvdb_open_world(mod, path, create_if_missing)`
- 参数：
    - mod : `PierModHandle`
    - path : `PierStr`
    - create_if_missing : `bool`
- 返回值类型：`PierKvDbHandle`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 372 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.KvdbOpenWorld`](../go/raw.md#Raw.KvdbOpenWorld)

### `nbt_display` {#nbt_display}

```c
bool (*nbt_display)(int32_t source, PierActorId actor, int32_t dim, int32_t x, int32_t y, int32_t z, PierStr path, void* ctx, PierStrSink sink);
```

把一个实时的标签格式化成可在聊天里显示的文本，带引擎的颜色和缩进。服务器线程。source 为 0 读方块的
 序列化，1 读 (dim,x,y,z) 处的方块实体，2 保存实体，3 保存那名玩家选中的物品。只有方块来源使用坐标。
 path 是由复合键（字符串）和列表下标（无符号整数）组成的 JSON 数组；[] 表示整个标签。同步的 sink
 只收到一次文本。来源不可用、路径缺失或无效、保存失败时返回 false。

- 调用形式：`api->nbt_display(source, actor, dim, x, y, z, path, ctx, sink)`
- 参数：
    - source : `int32_t`
    - actor : `PierActorId`
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - path : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 375 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.NbtDisplay`](../go/raw.md#Raw.NbtDisplay)

### `nbt_snapshot_le` {#nbt_snapshot_le}

```c
bool (*nbt_snapshot_le)(int32_t source, PierActorId id, int32_t dimension,
                        int32_t x, int32_t y, int32_t z, void* ctx, PierBytesSink sink);
```

把一个活着的对象按存档格式取出来，格式是小端 NBT，一个根 compound，直接来自引擎。转成文本会丢掉不是文本的内容，例如存储键里的原始字节。

`source` 的编号和 nbt_display 相同：0 是 (dimension, x, y, z) 处的方块，1 是它的方块实体，2 是实体 `id`，3 是这名玩家选中的物品；另外 4 是和方块同处一格的那个方块，例如水。取实体时忽略坐标，取方块时忽略 `id`。

对象不存在，或者区块没有加载时返回 false。只能在服务端线程调用。

- 调用形式：`api->nbt_snapshot_le(source, id, dimension, x, y, z, ctx, sink)`
- 参数：
    - source : `int32_t`
    - id : `PierActorId`
    - dimension : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierBytesSink`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 410 个槽位（从 0 数起）

## 类型 {#types}

### `PierBytesSink` {#PierBytesSink}

```c
typedef void (*PierBytesSink)(void* ctx, uint8_t const* data, size_t len);
```

原始字节的输出回调（二进制 NBT）。字节只在当前调用帧内有效。

### `PierKvSink` {#PierKvSink}

```c
typedef void (*PierKvSink)(void* ctx, PierStr key, PierStr value);
```

键值对的输出回调（`kvdb_iter`）。两个视图只在当前调用帧内有效。

### `PierKvDbHandle` {#PierKvDbHandle}

```c
typedef void* PierKvDbHandle;
```

指向一个已打开的键值数据库的不透明句柄，数据库归加载器所有。
