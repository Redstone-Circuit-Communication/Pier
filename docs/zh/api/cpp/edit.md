# 批量编辑世界

??? note "abi.h 里的分节说明"

    **批量编辑世界，追加的槽位，受 `struct_size` 约束（`Bulk world editing, appended and struct_size-gated.`）**

    set_block 用默认状态写一个方块；这里补上用 NBT 写方块状态和方块实体、写整片区域，以及按保存的 NBT 重新生成实体。

    update_flags 是位掩码：1 = 通知相邻方块，2 = 同步给客户端，3 = 两者都做（相当于 /setblock），0 = 都不做（批量填充最快，但调用方之后必须自己重新同步）。只能在服务器线程调用。

    **追加：批量读写方块（`Appended: bulk block reads and writes`）**

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    世界快照。服务器线程。成功的调用向 sink 写入一个 UTF-8 JSON 值。
    返回 false 表示世界或区块不可用，或参数无效。
    区块查询从不加载区块。快照与之后的世界变化无关。

    **ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）**

    宿主的函数表如果在其中某个槽位之前就结束了，会拒绝照着它编译的 mod。

## 槽位 {#slots}

### `edit_set_block_nbt` {#edit_set_block_nbt}

```c
bool (*edit_set_block_nbt)(
    int32_t dim, int32_t x, int32_t y, int32_t z, PierStr snbt, int32_t update_flags);
```

用序列化的 NBT 写入一个方块，格式是 `{name,states,version}`，也就是 `get_block` 给出的形状。

- 调用形式：`api->edit_set_block_nbt(dim, x, y, z, snbt, update_flags)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - snbt : `PierStr`
    - update_flags : `int32_t`
- 返回值类型：`bool`
- 所在分节：批量编辑世界，追加的槽位，受 `struct_size` 约束（`Bulk world editing, appended and struct_size-gated.`）
- 表内序号：第 266 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.SetNBT`](../go/block.md#BlockAt.SetNBT)、[`Raw.EditSetBlockNbt`](../go/raw.md#Raw.EditSetBlockNbt)
    - Zig：[`world.setBlockNbt`](../zig/world.md#world.setBlockNbt)

### `edit_set_block_states` {#edit_set_block_states}

```c
bool (*edit_set_block_states)(
    int32_t dim, int32_t x, int32_t y, int32_t z, PierStr name, PierStr states_snbt,
    int32_t update_flags);
```

用方块名加上可选的部分状态写入一个方块。`states_snbt` 为空表示全部用默认状态；版本号取自加载器一侧的默认状态，调用方不能自己提供。

- 调用形式：`api->edit_set_block_states(dim, x, y, z, name, states_snbt, update_flags)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - name : `PierStr`
    - states_snbt : `PierStr`
    - update_flags : `int32_t`
- 返回值类型：`bool`
- 所在分节：批量编辑世界，追加的槽位，受 `struct_size` 约束（`Bulk world editing, appended and struct_size-gated.`）
- 表内序号：第 267 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.SetStates`](../go/block.md#BlockAt.SetStates)、[`Raw.EditSetBlockStates`](../go/raw.md#Raw.EditSetBlockStates)
    - Zig：[`world.setBlockStates`](../zig/world.md#world.setBlockStates)

### `edit_set_block_entity` {#edit_set_block_entity}

```c
bool (*edit_set_block_entity)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr snbt);
```

把一个方块实体的 NBT 写回去（`BlockActor::load`）。这一格里必须已经是对应的方块。

- 调用形式：`api->edit_set_block_entity(dim, x, y, z, snbt)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：批量编辑世界，追加的槽位，受 `struct_size` 约束（`Bulk world editing, appended and struct_size-gated.`）
- 表内序号：第 268 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.SetEntitySNBT`](../go/block.md#BlockAt.SetEntitySNBT)、[`Raw.EditSetBlockEntity`](../go/raw.md#Raw.EditSetBlockEntity)
    - Zig：[`world.setBlockEntity`](../zig/world.md#world.setBlockEntity)

### `edit_spawn_entity_nbt` {#edit_spawn_entity_nbt}

```c
bool (*edit_spawn_entity_nbt)(
    int32_t dim, PierStr snbt, bool use_pos, double x, double y, double z,
    PierActorId* out);
```

用完整 NBT 生成实体，与 `actor_snapshot` 配套使用。`use_pos` 为真时，`(x,y,z)` 覆盖 `Pos`。引擎为新实体分配唯一 ID，并通过 `out` 返回。

- 调用形式：`api->edit_spawn_entity_nbt(dim, snbt, use_pos, x, y, z, out)`
- 参数：
    - dim : `int32_t`
    - snbt : `PierStr`
    - use_pos : `bool`
    - x : `double`
    - y : `double`
    - z : `double`
    - out : `PierActorId*`
- 返回值类型：`bool`
- 所在分节：批量编辑世界，追加的槽位，受 `struct_size` 约束（`Bulk world editing, appended and struct_size-gated.`）
- 表内序号：第 269 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`SpawnEntityNBT`](../go/edit.md#SpawnEntityNBT)、[`Raw.EditSpawnEntityNbt`](../go/raw.md#Raw.EditSpawnEntityNbt)
    - Zig：[`world.spawnEntityNbt`](../zig/world.md#world.spawnEntityNbt)

### `edit_trace_ray` {#edit_trace_ray}

```c
bool (*edit_trace_ray)(
    PierActorId id, float max_dist, bool include_actors, bool include_blocks, void* ctx,
    PierStrSink sink);
```

返回命中方块格和面的射线检测：{type, block:[x,y,z], facing, pos:[x,y,z], entity}。type 为 0 表示方块，1 表示实体，2 表示实体超出范围，3 表示未命中。新宿主在命中方块时还会返回 block_name。

- 调用形式：`api->edit_trace_ray(id, max_dist, include_actors, include_blocks, ctx, sink)`
- 参数：
    - id : `PierActorId`
    - max_dist : `float`
    - include_actors : `bool`
    - include_blocks : `bool`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：批量编辑世界，追加的槽位，受 `struct_size` 约束（`Bulk world editing, appended and struct_size-gated.`）
- 表内序号：第 270 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Entity.TraceRayBlocks`](../go/entity.md#Entity.TraceRayBlocks)、[`Raw.EditTraceRay`](../go/raw.md#Raw.EditTraceRay)
    - Zig：[`Entity.traceRayBlocks`](../zig/entity.md#Entity.traceRayBlocks)

### `edit_fill_region` {#edit_fill_region}

```c
int64_t (*edit_fill_region)(int32_t dimension, int32_t x1, int32_t y1, int32_t z1,
                            int32_t x2, int32_t y2, int32_t z2, PierStr block_spec,
                            int32_t update_flags);
```

用同一种方块填满一个长方体。`block_spec` 可以是 `"minecraft:stone"` 这样的方块名，也可以是完整的 SNBT，整个长方体只解析一次。`update_flags` 的含义和 `edit_set_block_nbt` 一样：第 1 位通知相邻方块，第 2 位同步给客户端；传 0 最快，客户端要等下一次发送区块时才看到变化。返回写入的格子数；维度没有准备好、`block_spec` 解析不出来，或者长方体超过 2^24 个格子时返回 -1。只能在服务器线程调用。

- 调用形式：`api->edit_fill_region(dimension, x1, y1, z1, x2, y2, z2, block_spec, update_flags)`
- 参数：
    - dimension : `int32_t`
    - x1 : `int32_t`
    - y1 : `int32_t`
    - z1 : `int32_t`
    - x2 : `int32_t`
    - y2 : `int32_t`
    - z2 : `int32_t`
    - block_spec : `PierStr`
    - update_flags : `int32_t`
- 返回值类型：`int64_t`
- 所在分节：追加：批量读写方块（`Appended: bulk block reads and writes`）
- 表内序号：第 289 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`FillRegion`](../go/edit.md#FillRegion)、[`Raw.EditFillRegion`](../go/raw.md#Raw.EditFillRegion)
    - Zig：[`world.fillRegion`](../zig/world.md#world.fillRegion)

### `edit_set_blocks` {#edit_set_blocks}

```c
int64_t (*edit_set_blocks)(int32_t dimension, PierStr const* palette, uint32_t palette_count,
                           PierBlockCell const* cells, size_t cell_count, int32_t update_flags);
```

一次调用写入很多格。`palette` 里有 `palette_count` 个方块描述，每个只解析一次；每一格用索引指定其中一个。索引越界或方块解析失败的格子会被跳过，它们的数量就是总格数减去返回值。返回写入的格子数；维度没有就绪，或者数量不为零而指针为空时返回 -1。只能在服务器线程调用。

- 调用形式：`api->edit_set_blocks(dimension, palette, palette_count, cells, cell_count, update_flags)`
- 参数：
    - dimension : `int32_t`
    - palette : `PierStr const*`
    - palette_count : `uint32_t`
    - cells : `PierBlockCell const*`
    - cell_count : `size_t`
    - update_flags : `int32_t`
- 返回值类型：`int64_t`
- 所在分节：追加：批量读写方块（`Appended: bulk block reads and writes`）
- 表内序号：第 290 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`SetBlocks`](../go/edit.md#SetBlocks)
    - Zig：[`world.setBlocks`](../zig/world.md#world.setBlocks)

### `replace_block_preserving_entity` {#replace_block_preserving_entity}

```c
bool (*replace_block_preserving_entity)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr block, int32_t flags);
```

替换已加载位置的方块并保留兼容的方块实体。不兼容时会在修改原方块前拒绝操作。

- 调用形式：`api->replace_block_preserving_entity(dim, x, y, z, block, flags)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - block : `PierStr`
    - flags : `int32_t`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 367 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.ReplaceBlockPreservingEntity`](../go/raw.md#Raw.ReplaceBlockPreservingEntity)

### `redstone_snapshot` {#redstone_snapshot}

```c
bool (*redstone_snapshot)(int32_t dimension, int32_t min_x, int32_t min_y, int32_t min_z,
                          int32_t max_x, int32_t max_y, int32_t max_z,
                          void* ctx, PierBytesSink sink);
```

一块区域里红石记着、而方块状态看不出来的内容：中继器的延迟队列、比较器量到的数值、烧毁计数、脉冲、信号强度，以及还没执行的方块计划刻。格式是小端 NBT，一个根 compound。调用方原样保存，放置同一块区域的副本时交给 edit_place，放在哪里都可以。要和方块在同一刻读取。两个角都包含在内。

维度没准备好、有区块没加载，或者区域超过 2^20 格时返回 false。只能在服务端线程调用。

- 调用形式：`api->redstone_snapshot(dimension, min_x, min_y, min_z, max_x, max_y, max_z, ctx, sink)`
- 参数：
    - dimension : `int32_t`
    - min_x : `int32_t`
    - min_y : `int32_t`
    - min_z : `int32_t`
    - max_x : `int32_t`
    - max_y : `int32_t`
    - max_z : `int32_t`
    - ctx : `void*`
    - sink : `PierBytesSink`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 413 个槽位（从 0 数起）

### `edit_place` {#edit_place}

```c
bool (*edit_place)(PierModHandle mod, PierPlacement const* what, void* ctx, PierStrSink sink);
```

把存下来的一块区域按保存时的样子放下，并在它稳定之前一直保持那个样子。

放置方块时会执行方块自己的代码，它可能改掉刚写进去的内容，例如红石粉放下去是灭的。每一格都会读回来改正，然后把红石恢复成保存时的状态；没有快照时，恢复成方块所显示的状态。客户端会同时收到方块和它的方块实体数据，所以伸出的活塞不会先画成缩回的样子。

在 hold_ticks 期间，区域会拒绝任何改动，包括玩家和命令的；玩家试图改动的地方，会重新发给他实际的样子。里面的实体保持不动。漏过去的改动会被改回来，最迟在时间结束时。新的放置如果和还在保持中的旧放置重叠，旧的那次会先结束。

请求没有全部读懂之前不会写入任何内容。成功时向 sink 交出一个 JSON 对象，里面是各项计数：written（改动的格数）、corrected（被放置代码改掉又改回来的格数）、wrong（仍然不一致的方块数）、components（恢复了保存状态的红石元件）、derived（按方块状态推算的红石元件）、unmatched（存档里有、世界里找不到对应的红石元件）、ticks、block_entities 和 without_entity。另外还有 altered，即改回来的格子按方块名统计；restless，即推算的元件里马上就会变的那些，按方块名统计，它们保存时正在运行，或者由区域外供电；以及 memory，表示快照的情况，取值是 "saved"、"none" 或 "unreadable"。

维度没准备好、有区块没加载、有不认识的方块、区域超过 2^20 格或超出高度限制，或者是在红石更新的过程中调用时，返回 false，原因写在日志里。只能在服务端线程调用。

- 调用形式：`api->edit_place(mod, what, ctx, sink)`
- 参数：
    - mod : `PierModHandle`
    - what : `PierPlacement const*`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 414 个槽位（从 0 数起）

### `region_hold` {#region_hold}

```c
uint64_t (*region_hold)(PierModHandle mod, int32_t dimension, int32_t min_x, int32_t min_y, int32_t min_z,
                        int32_t max_x, int32_t max_y, int32_t max_z);
```

停住一块区域里的一切，直到调用 region_release、模组卸载或世界关闭：邻居更新、计划刻和随机刻、方块实体、红石、实体、从外面来的液体、活塞和爆炸，以及旁边的漏斗。还没执行的计划刻保持彼此的间隔，解除之后再依次执行。

玩家仍然可以在里面建造和破坏，命令、脚本和模组也可以写入，但都不会引发更新。拉杆可以拨动，解除时才生效。玩家和玩家骑乘的东西照常移动。两个角都包含在内，每边最多 1024 格。

返回这次冻结的编号。维度没准备好、两个角的大小颠倒、某一边太长，或者这个版本装不上所需的钩子时返回 0。只能在服务端线程调用。

- 调用形式：`api->region_hold(mod, dimension, min_x, min_y, min_z, max_x, max_y, max_z)`
- 参数：
    - mod : `PierModHandle`
    - dimension : `int32_t`
    - min_x : `int32_t`
    - min_y : `int32_t`
    - min_z : `int32_t`
    - max_x : `int32_t`
    - max_y : `int32_t`
    - max_z : `int32_t`
- 返回值类型：`uint64_t`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 415 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.RegionHold`](../go/raw.md#Raw.RegionHold)

### `region_release` {#region_release}

```c
bool (*region_release)(PierModHandle mod, uint64_t hold);
```

解除一次冻结。会在接下来两刻中的某一刻生效，也就是和红石停住时同一拍的那一刻。编号不属于调用它的模组，或者正在解除时返回 false。线程安全。

- 调用形式：`api->region_release(mod, hold)`
- 参数：
    - mod : `PierModHandle`
    - hold : `uint64_t`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 416 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.RegionRelease`](../go/raw.md#Raw.RegionRelease)

## 类型 {#types}

### `PierCellData` {#PierCellData}

```c
typedef struct PierCellData
{
    uint32_t cell;
    PierStr snbt;
} PierCellData;
```

PierPlacement 中某一格的方块实体，SNBT 格式。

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

edit_place 要放下的内容：一块存下来的方块区域，放下后最低角在 x、y、z。格子的顺序和基岩版结构文件相同，从保存时的最低角算起，下标是 `(x * size_y + y) * size_z + z`。

- `struct_size`：调用方编译时的 sizeof(PierPlacement)。宿主把超出它的字段当作零，以后可以在末尾加新字段。
- `palette`：方块描述，写法和 edit_set_blocks 相同。
- `cells`：每格两个调色板下标，先是方块，再是和它同处一格的方块，例如水。-1 表示保留原来的内容；一格有自己的方块而旁边是 -1 时，原有的水会被清掉。
- `block_entities`：SNBT 里的坐标会换成这一格的坐标。里面若还有别的坐标，要填放下之后的位置。
- `redstone`：redstone_snapshot 对同样大小的区域返回的字节，也可以为空。
- `hold_ticks`：放下之后多久之内不允许任何改动，0 到 1200 游戏刻。
- `notify`：这段时间结束后，让区域表面内外两侧的方块互相通知一次。不设置时，区域旁边不会有任何更新。
- `rotation`：转几个 90 度，俯视顺时针，0 到 3。尺寸、格子和其余内容都按保存时的样子给，由宿主来转，方块的朝向也一起转，和游戏加载结构时一样。转奇数次时，区域的 x 和 z 互换。
