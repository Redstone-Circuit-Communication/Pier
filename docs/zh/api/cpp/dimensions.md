# 自定义维度

??? note "abi.h 里的分节说明"

    **能力组：自定义维度（`md_*`），宿主没有编入 pier-dimensions 时全部为 NULL（`Capability group: custom dimensions (md_*). All NULL when pier-dimensions`）**

    宿主没有编入 pier-dimensions 时，这一组槽位全部为 NULL。

    **地皮边界的约束（`Plot-boundary confinement`）**

    为 `PIER_DIMRULE_PISTON_CROSS_CELL` 和 `PIER_DIMRULE_ENTITY_CROSS_CELL` 提供数据。这两条规则要回答「这两列在不在同一块地皮里」，答案需要网格的几何形状，再加上合并标记。这个问题是在 `PistonBlockActor::_checkAttachedBlocks` 和 `Actor::move` 里提出的，都在引擎的刻路径上，每秒几百次调用，所以数据一次推送到这里，在原生代码里读取，不跨 FFI 回头查询。

    加载器一侧实现的归属规则和插件自己的 `owning_plot` 一致：两块已合并的地皮之间的接缝算地皮；交叉口只有四周的边都合并了才算地皮。两边规则不一致时，表现出来的不会是「某一列判断错了」：地皮主人能在自己合并后的地皮上手动放方块，活塞却拒绝推到那里。只能在服务器线程调用。

    **同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）**

    追加了五个槽位，没有改动 `PIER_ABI_VERSION`：单纯的追加不算版本变化，`struct_size` 才是准确的关卡。

    两个方向都成立。新加载器运行旧模组：旧表是新表逐字节相同的前缀，模组够不着这五个槽位，照常工作。新模组配旧加载器：SDK 运行时初始化时比较 `struct_size`，发现加载器的表比它编译时用的短，于是拒绝加载。这是正确的结果，因为在没有 `lane_publish` 的加载器上读那个单元会越界。

    简单地说：版本号记录「语义变了」，`struct_size` 记录「表变长了」。这次改动只属于后者。

    见上面 `PierLaneDesc` 处的长注释。一句话概括：服务是跨语言的 (名字, JSON) -> JSON 通道；快速通道直接调用函数表，只在两边由同一个工具链构建时成立；指纹对不上时一个指针都不交出，使用方退回到服务通道。

    只能在服务器线程调用。

    **追加：批量读写方块（`Appended: bulk block reads and writes`）**

    **地形归模组所有的维度（`Dimensions whose terrain belongs to the mod`）**

    三种原版生成器和虚空是引擎自己的，宿主提供它们，是因为提供它们几乎没有代价。除此之外的一切，比如层叠的地层、地皮网格、噪声场、二进制的地形格式和读取它的代码，都属于模组，宿主不想知道它们的形状。这两个槽位就是宿主需要知道的全部。

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    世界快照。服务器线程。成功的调用向 sink 写入一个 UTF-8 JSON 值。
    返回 false 表示世界或区块不可用，或参数无效。
    区块查询从不加载区块。快照与之后的世界变化无关。

## 槽位 {#slots}

### `md_is_available` {#md_is_available}

```c
bool (*md_is_available)(void);
```

这个宿主能不能注册自定义维度。没有编入 pier-dimensions 时这个槽位是 NULL。有这个槽位时，它的回答来自对引擎维度定义表的一次探测，所以在内存布局和这次构建对不上的引擎上可能回答 false；第一次能给出回答之后，结果会被缓存。

- 调用形式：`api->md_is_available()`
- 返回值类型：`bool`
- 所在分节：能力组：自定义维度（`md_*`），宿主没有编入 pier-dimensions 时全部为 NULL（`Capability group: custom dimensions (md_*). All NULL when pier-dimensions`）
- 表内序号：第 245 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`DimensionsAvailable`](../go/dimensions.md#DimensionsAvailable)、[`Raw.MdIsAvailable`](../go/raw.md#Raw.MdIsAvailable)
    - Zig：[`dimensions.isAvailable`](../zig/dimensions.md#dimensions.isAvailable)

### `md_set_dimension_rule` {#md_set_dimension_rule}

```c
void (*md_set_dimension_rule)(int32_t dimension, int32_t rule, bool allow);
```

按维度设置的规则，由加载器自己的钩子查询。

为什么不用游戏规则：基岩版的游戏规则对整个服务器生效。为了让创造模式的地皮世界安静一点而设置 `doMobSpawning=false`，生存世界也会停止生成生物。这些标志在实际调用处的钩子里检查（`Spawner::spawnMob`、`Level::explode` 等），所以真正是按维度生效的。

`rule` 是 `PierDimRule` 中的一个。给加载器不知道的维度设置规则没有坏处：规则表按原始的维度 id 索引，只在钩子里出现那个 id 时才查。

没有设置任何规则的维度完全不受影响：钩子直接调用 `origin()`，原版维度保持原版行为，调用方不需要专门排除它们。

- 调用形式：`api->md_set_dimension_rule(dimension, rule, allow)`
- 参数：
    - dimension : `int32_t`
    - rule : `int32_t`
    - allow : `bool`
- 所在分节：能力组：自定义维度（`md_*`），宿主没有编入 pier-dimensions 时全部为 NULL（`Capability group: custom dimensions (md_*). All NULL when pier-dimensions`）
- 表内序号：第 246 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`SetDimensionRule`](../go/dimensions.md#SetDimensionRule)、[`Raw.MdSetDimensionRule`](../go/raw.md#Raw.MdSetDimensionRule)
    - Zig：[`dimensions.setRule`](../zig/dimensions.md#dimensions.setRule)

### `md_get_dimension_rule` {#md_get_dimension_rule}

```c
bool (*md_get_dimension_rule)(int32_t dimension, int32_t rule, bool* outAllow);
```

读回一条规则。只有这个维度对这条规则有显式设置时才写入 `outAllow`，否则返回 false。宿主不认识的规则编号也回答 false，而 `md_set_dimension_rule` 会忽略这样的编号，所以比宿主新的绑定在这里分不清「没有设置」和「不支持」。

- 调用形式：`api->md_get_dimension_rule(dimension, rule, outAllow)`
- 参数：
    - dimension : `int32_t`
    - rule : `int32_t`
    - outAllow : `bool*`
- 返回值类型：`bool`
- 所在分节：能力组：自定义维度（`md_*`），宿主没有编入 pier-dimensions 时全部为 NULL（`Capability group: custom dimensions (md_*). All NULL when pier-dimensions`）
- 表内序号：第 247 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`DimensionRule`](../go/dimensions.md#DimensionRule)、[`Raw.MdGetDimensionRule`](../go/raw.md#Raw.MdGetDimensionRule)
    - Zig：[`dimensions.rule`](../zig/dimensions.md#dimensions.rule)

### `md_clear_dimension_rules` {#md_clear_dimension_rules}

```c
void (*md_clear_dimension_rules)(int32_t dimension);
```

删除一个维度的所有规则（删除世界时使用）。

- 调用形式：`api->md_clear_dimension_rules(dimension)`
- 参数：
    - dimension : `int32_t`
- 所在分节：能力组：自定义维度（`md_*`），宿主没有编入 pier-dimensions 时全部为 NULL（`Capability group: custom dimensions (md_*). All NULL when pier-dimensions`）
- 表内序号：第 248 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ClearDimensionRules`](../go/dimensions.md#ClearDimensionRules)、[`Raw.MdClearDimensionRules`](../go/raw.md#Raw.MdClearDimensionRules)
    - Zig：[`dimensions.clearRules`](../zig/dimensions.md#dimensions.clearRules)

### `md_get_dimension_id` {#md_get_dimension_id}

```c
int32_t (*md_get_dimension_id)(PierStr name);
```

解析实际注册的维度 ID，未找到返回 -1。通常直接在启动时注册同名同配方即可，不必先查询。

- 调用形式：`api->md_get_dimension_id(name)`
- 参数：
    - name : `PierStr`
- 返回值类型：`int32_t`
- 所在分节：能力组：自定义维度（`md_*`），宿主没有编入 pier-dimensions 时全部为 NULL（`Capability group: custom dimensions (md_*). All NULL when pier-dimensions`）
- 表内序号：第 249 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`DimensionID`](../go/dimensions.md#DimensionID)、[`Raw.MdGetDimensionId`](../go/raw.md#Raw.MdGetDimensionId)
    - Zig：[`dimensions.dimensionId`](../zig/dimensions.md#dimensions.dimensionId)

### `md_set_plot_merges` {#md_set_plot_merges}

```c
void (*md_set_plot_merges)(int32_t dimension, int32_t const* entries, int32_t count);
```

整体替换合并标记。输入是 `count` 组三元组 `(x,z,mask)`；先用 `md_set_dimension_cells` 设置网格。周期为 cell+gap；两个坐标对周期取非负余数均小于 cell 才在地块内。

- 调用形式：`api->md_set_plot_merges(dimension, entries, count)`
- 参数：
    - dimension : `int32_t`
    - entries : `int32_t const*`
    - count : `int32_t`
- 所在分节：地皮边界的约束（`Plot-boundary confinement`）
- 表内序号：第 261 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`SetPlotMerges`](../go/dimensions.md#SetPlotMerges)、[`Raw.MdSetPlotMerges`](../go/raw.md#Raw.MdSetPlotMerges)
    - Zig：[`dimensions.setPlotMerges`](../zig/dimensions.md#dimensions.setPlotMerges)

### `md_list_dimensions` {#md_list_dimensions}

```c
void (*md_list_dimensions)(void* ctx, PierStrSink sink);
```

以 JSON 数组列出所有已注册的自定义维度：`[{"name":"plot_world","dim":1000,"snbt":"{…}"}]`。

没有这个槽位，`md_*` 这一组只能按名字查询（`md_get_dimension_id`），调用方必须事先知道名字。接管一个现有存档的世界管理器，就看不到以前的插件创建的维度：它们写在 dimension_config.json 里，在引擎里活着，玩家能传送进去，管理器的表里却没有它们。后果比列表少几行严重：这些维度不受任何规则约束，新建的世界还可能分到一个和它们冲突的编号，两个世界共用一个维度 id。

`name` 来自配置文件的键，`dim` 是引擎分配并持久化的编号，`snbt` 是原样的生成参数（地皮世界给出 `{layout:{…},seed:N}`，简单世界给出 `{generatorType:Flat,seed:N}`），由调用方解读。

输出回调**每个维度调用一次**，每次一个 JSON 对象，并不是调用一次给一个数组。对比上面的 `lane_list`，它交出的是一个 JSON 数组。这张表里两种形状都有，每个槽位都会写明是哪一种。

`md_is_available()` 为 false 时，回调一次都不会被调用。

- 调用形式：`api->md_list_dimensions(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 所在分节：同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）
- 表内序号：第 276 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ListDimensions`](../go/dimensions.md#ListDimensions)、[`ExistingDimensions`](../go/dimensions.md#ExistingDimensions)、[`Raw.MdListDimensions`](../go/raw.md#Raw.MdListDimensions)
    - Zig：[`dimensions.list`](../zig/dimensions.md#dimensions.list)

### `md_add_dimension` {#md_add_dimension}

```c
int32_t (*md_add_dimension)(PierStr name, PierStr spec_snbt);
```

注册原版地形。SNBT 描述 seed、子区块对齐的高度、天空和 `terrain:{kind:"native",generator:"overworld"|"nether"|"end"|"flat"|"void"}`；天空可独立于生成器。成功返回维度 ID，失败返回 -1。需要回调时使用 `md_add_dimension_generated`。

- 调用形式：`api->md_add_dimension(name, spec_snbt)`
- 参数：
    - name : `PierStr`
    - spec_snbt : `PierStr`
- 返回值类型：`int32_t`
- 所在分节：追加：批量读写方块（`Appended: bulk block reads and writes`）
- 表内序号：第 292 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`AddDimension`](../go/dimensions.md#AddDimension)、[`Raw.MdAddDimension`](../go/raw.md#Raw.MdAddDimension)
    - Zig：[`dimensions.addDimension`](../zig/dimensions.md#dimensions.addDimension)

### `md_retire_dimension` {#md_retire_dimension}

```c
int32_t (*md_retire_dimension)(PierStr name);
```

注销一个自定义维度：把它从 dimension_config.json、宿主自己的表和维度工厂中去掉，下次启动不会再注册，
 md_list_dimensions 里也不再出现。

 这不是删除。维度写下的区块仍在存档里，引擎仍持有本次会话分给它的 id，站在里面的玩家也不会被移走。
 结束的只是宿主按自己的配置再次注册这个名字的意愿。

 id 不会归还。注销后再次注册的名字是一个新维度，拿到新的 id，旧区块因此留在磁盘上成为孤儿、占用空间。
 反过来把编号还回去，会让新维度指向旧维度的地形，而那是无法挽回的，所以这里选择代价更小的错误。

 返回 PIER_RETIRE_* 之一。只有 PIER_RETIRE_OK 改动了东西；其他结果都让配置、表和工厂保持原样，
 拥有该维度数据的调用方应当保留这些数据。

- 调用形式：`api->md_retire_dimension(name)`
- 参数：
    - name : `PierStr`
- 返回值类型：`int32_t`
- 所在分节：追加：批量读写方块（`Appended: bulk block reads and writes`）
- 表内序号：第 293 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`RetireDimension`](../go/dimensions.md#RetireDimension)、[`Raw.MdRetireDimension`](../go/raw.md#Raw.MdRetireDimension)
    - Zig：[`dimensions.retireDimension`](../zig/dimensions.md#dimensions.retireDimension)

### `md_add_dimension_generated` {#md_add_dimension_generated}

```c
int32_t (*md_add_dimension_generated)(PierModHandle mod, PierStr name, PierStr spec_snbt,
                                      PierStr material_palette, PierStr biome_palette,
                                      PierGenerateChunkFn fn, void* user, PierReleaseFn release);
```

注册由调用插件生成的维度。

`spec_snbt` 采用 `md_add_dimension` 的配方格式，未指定 `terrain` 时由插件生成地形：

    {seed:<u32>,
     height:{min:<int>,max:<int>},
     sky:{client:"overworld"|"nether"|"end", skylight:<bool>, weather:<bool>,
          time:<可选，0..23999>}}

高度须为 16 的整数倍且在世界高度范围内。原生结构使用 `terrain:{kind:"supplied",structures:[{id,spacing,y,tiles:[{x,y,z,template}]}]}`。`spacing` 为 1 到 1024 个区块，两个区块坐标均为其整数倍的位置是起点。模板偏移量以方块为单位，相对起点区块西北角及基准高度 `y`。每个 Bedrock 模板的水平方向须完全落在一个区块内，垂直方向不得超出维度高度，其所在区块的水平偏移在两个方向上都不得超过 32 个区块。支持方块和方块实体，不支持随模板放置生物。模板在注册时编译，不写入维度配置；正在使用的生成器不能热替换结构，须重启服务器。

`terrain.chest_loot_seed` 是可选的 64 位长整型。模板的 `Chest` 包含 `LootTable` 而未指定 `LootTableSeed` 时，奖励表须在注册时能解析为原生奖池，`Items` 必须不存在或为空。放置时，宿主把基础种子、维度名称、奖励表路径和箱子的世界坐标合成该箱子的种子。显式的整型 `LootTableSeed` 保留原生语义；已有箱子不会重新设种。

也可以用 `terrain:{kind:"native",generator:"nether",post_process:1b,structures:0b}` 在原版装饰后调用回调，适用于主世界、下界和末地。`structures` 默认为真；叠加模式保留未修改的方块。

`material_palette` 和 `biome_palette` 都是以换行分隔的名称列表。方块索引 0 必须是空气，未写入的列保持空气。名称在注册时按方块或群系注册表一次性解析；任何未知名称都会让注册失败。方块可以写带命名空间的名称或单行方块状态 SNBT。

`fn` 在区块工作线程执行，约束见 `PierGenerateChunkFn`。`user` 原样回传，宿主不会读取。维度、ID 和配方按 `md_add_dimension` 的规则持久化；下次启动后需要提供方重新注册才能继续生成地形。生成不会请求相邻区块。

成功后，回调被替换、维度退役或 DLL 卸载前，宿主等正在进行的生成结束，再调用可选的 `release(user)` 一次。失败时 `user` 仍归调用方。`release` 不得抛异常或调用宿主槽位。

按名称幂等；返回维度 ID（至少为 3），失败返回 -1。

- 调用形式：`api->md_add_dimension_generated(mod, name, spec_snbt, material_palette, biome_palette, fn, user, release)`
- 参数：
    - mod : `PierModHandle`
    - name : `PierStr`
    - spec_snbt : `PierStr`
    - material_palette : `PierStr`
    - biome_palette : `PierStr`
    - fn : `PierGenerateChunkFn`
    - user : `void*`
    - release : `PierReleaseFn`
- 返回值类型：`int32_t`
- 所在分节：地形归模组所有的维度（`Dimensions whose terrain belongs to the mod`）
- 表内序号：第 295 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`AddGeneratedDimension`](../go/dimensions.md#AddGeneratedDimension)
    - Zig：[`dimensions.addDimensionGenerated`](../zig/dimensions.md#dimensions.addDimensionGenerated)

### `md_set_dimension_cells` {#md_set_dimension_cells}

```c
bool (*md_set_dimension_cells)(int32_t dim_id, int32_t cell, int32_t gap);
```

给一个生成式维度设置约束规则所用的单元几何。

`PIER_DIMRULE_PISTON_CROSS_CELL` 和 `PIER_DIMRULE_ENTITY_CROSS_CELL` 要判断两个位置是否在同一个单元里，这需要网格。几何属于模组生成的东西，所以由模组来声明；钩子留在宿主这边，因为它们是引擎钩子。`cell` 和 `gap` 以方块为单位，`cell` 为正数；`gap` 为 0 表示单元彼此相接。`cell` 传 0 会移除几何，这两条规则也就不再给出任何回答。

id 不是这个宿主注册的维度时返回 false。

- 调用形式：`api->md_set_dimension_cells(dim_id, cell, gap)`
- 参数：
    - dim_id : `int32_t`
    - cell : `int32_t`
    - gap : `int32_t`
- 返回值类型：`bool`
- 所在分节：地形归模组所有的维度（`Dimensions whose terrain belongs to the mod`）
- 表内序号：第 296 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`SetDimensionCells`](../go/dimensions.md#SetDimensionCells)、[`Raw.MdSetDimensionCells`](../go/raw.md#Raw.MdSetDimensionCells)
    - Zig：[`dimensions.setDimensionCells`](../zig/dimensions.md#dimensions.setDimensionCells)

### `md_set_dimension_suspended` {#md_set_dimension_suspended}

```c
bool (*md_set_dimension_suspended)(PierModHandle mod, int32_t dim, bool suspended);
```

暂停或恢复一个自定义维度。暂停的维度不会被 tick：Dimension::tick 和 Dimension::tickRedstone 在引擎
 执行前就返回，所以里面什么都不动、不生长、不刷怪、不计算红石电路，没人持有的区块交给区块垃圾回收。
 维度对象、它的存档数据和 id 都保留，恢复时清除标志。里面的玩家会站在一个冻结的世界里：把玩家挡在
 外面、在有人进入之前恢复，是调用方的责任。暂停属于设置它的 mod，其他 mod 不能解除，该 mod 卸载时
 自动解除。dim 不是此宿主的自定义维度、另一个 mod 持有暂停，或钩子无法安装时返回 false。
 只能在服务器线程调用。

- 调用形式：`api->md_set_dimension_suspended(mod, dim, suspended)`
- 参数：
    - mod : `PierModHandle`
    - dim : `int32_t`
    - suspended : `bool`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 394 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.MdSetDimensionSuspended`](../go/raw.md#Raw.MdSetDimensionSuspended)

### `md_dimension_suspended` {#md_dimension_suspended}

```c
int32_t (*md_dimension_suspended)(int32_t dim);
```

自定义维度处于暂停时为 1，运行时为 0，dim 不是此宿主的自定义维度时为 -1。

- 调用形式：`api->md_dimension_suspended(dim)`
- 参数：
    - dim : `int32_t`
- 返回值类型：`int32_t`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 395 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.MdDimensionSuspended`](../go/raw.md#Raw.MdDimensionSuspended)

## 类型 {#types}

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

向自己提供地形的模组请求的一个区块。

`out_materials` 有 `256 * height` 项，下标是 `(x * 16 + z) * height + y`，y 从 `min_y` 往上数。`out_biomes` 有 256 项，每列一项。两者存的都是注册时给出的调色板里的索引；材料调色板的索引 0 是空气。两个缓冲区归宿主所有，会被重复使用，所以回调只写入，什么都不保留。

宿主在注册时把索引一次性解析成方块和生物群系。地形从不以方块名的形式跨过这条边界，原因就在这里：一个区块要查 9.8 万次，每个区块都这样查一遍，生成器就成了卡顿的来源。

### `PierGenerateChunkFn` {#PierGenerateChunkFn}

```c
typedef int32_t (*PierGenerateChunkFn)(void* user, const PierChunkRequest* request);
```

并发生成一个区块。返回非零表示完成；返回 0 时丢弃插件输出：由插件供给地形的区块这次留空、不存盘，下次加载时重新生成；叠加在原版地形上的区块保持原样。相同维度、区块坐标与种子必须给出相同结果。只允许用当前请求的借用操作，不得访问其他宿主槽位，也不得让异常越过 ABI。

### `PierPaletteSink` {#PierPaletteSink}

```c
typedef void (*PierPaletteSink)(void* ctx, uint32_t index, PierStr name, PierStr snbt);
```

`scan_region_indexed` 的调色板回调：区域里遇到的每一种不同的方块状态调用一次，在第一个用到它的格子之前调用。索引按第一次出现的顺序从 0 开始计数，只在那一次调用内有效。

- `name`：方块类型名，例如 `"minecraft:stone"`。
- `snbt`：完整的方块序列化（名字、状态和版本），以 SNBT 表示。

### `PierCellSink` {#PierCellSink}

```c
typedef void (*PierCellSink)(void* ctx, int32_t x, int32_t y, int32_t z, uint32_t index);
```

`scan_region_indexed` 的格子回调：每一格调用一次，传入它的调色板索引。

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

`edit_set_blocks` 的一格：一个位置，加上同一次调用传入的调色板里的索引。

## `PierDimRule` {#PierDimRule}

`md_set_dimension_rule` 用的按维度行为规则。

它们有意**不**对应任何引擎枚举：它们命名的是加载器自己拦截的东西。取值属于 ABI，只能追加，不能重新编号。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_DIMRULE_SPAWN_MONSTER"></span>`PIER_DIMRULE_SPAWN_MONSTER` | `0` | 敌对生物的自然生成 |
| <span id="PIER_DIMRULE_SPAWN_ANIMAL"></span>`PIER_DIMRULE_SPAWN_ANIMAL` | `1` | 友好生物的自然生成 |
| <span id="PIER_DIMRULE_SPAWN_SPAWNER"></span>`PIER_DIMRULE_SPAWN_SPAWNER` | `2` | 刷怪笼的生成 |
| <span id="PIER_DIMRULE_EXPLODE_BLOCKS"></span>`PIER_DIMRULE_EXPLODE_BLOCKS` | `3` | 爆炸破坏地形 |
| <span id="PIER_DIMRULE_FIRE_SPREAD"></span>`PIER_DIMRULE_FIRE_SPREAD` | `4` | 火焰向相邻方块蔓延 |
| <span id="PIER_DIMRULE_MOB_GRIEFING"></span>`PIER_DIMRULE_MOB_GRIEFING` | `5` | 生物改变方块 |
| <span id="PIER_DIMRULE_PROJECTILE"></span>`PIER_DIMRULE_PROJECTILE` | `6` | 生成弹射物 |
| <span id="PIER_DIMRULE_PISTON_PUSH"></span>`PIER_DIMRULE_PISTON_PUSH` | `7` | 活塞推动方块 |
| <span id="PIER_DIMRULE_LIQUID_FLOW"></span>`PIER_DIMRULE_LIQUID_FLOW` | `8` | 水和岩浆的流动扩散 |
| <span id="PIER_DIMRULE_FARMLAND_DECAY"></span>`PIER_DIMRULE_FARMLAND_DECAY` | `9` | 耕地被踩回泥土 |
| <span id="PIER_DIMRULE_RIDE"></span>`PIER_DIMRULE_RIDE` | `10` | 骑上船、矿车或动物 |
| <span id="PIER_DIMRULE_PISTON_CROSS_CELL"></span>`PIER_DIMRULE_PISTON_CROSS_CELL` | `11` | 同一个值，用的是地皮世界的叫法。两个名字都是永久的：删掉其中一个就是一次删除，按 §2.2 要同时提升两个版本号。 |
| <span id="PIER_DIMRULE_PISTON_CROSS_PLOT"></span>`PIER_DIMRULE_PISTON_CROSS_PLOT` | `11` | 从 26.20.3 起退役，请用 `PIER_DIMRULE_PISTON_CROSS_CELL` |
| <span id="PIER_DIMRULE_ENTITY_CROSS_CELL"></span>`PIER_DIMRULE_ENTITY_CROSS_CELL` | `12` |  |
| <span id="PIER_DIMRULE_ENTITY_CROSS_PLOT"></span>`PIER_DIMRULE_ENTITY_CROSS_PLOT` | `12` | 从 26.20.3 起退役，请用 `PIER_DIMRULE_ENTITY_CROSS_CELL` |

## `PIER_RETIRE_*` {#PIER_RETIRE_OK-group}

native_* 的返回码。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_RETIRE_OK"></span>`PIER_RETIRE_OK` | `0` | 已注销：已从配置、表和工厂中去掉 |
| <span id="PIER_RETIRE_NOT_FOUND"></span>`PIER_RETIRE_NOT_FOUND` | `1` | 宿主没有这个名字的维度；第二次调用也是这个结果 |
| <span id="PIER_RETIRE_UNVERIFIED"></span>`PIER_RETIRE_UNVERIFIED` | `2` | 无法对照配置确认它的 id |
| <span id="PIER_RETIRE_SAVE_FAILED"></span>`PIER_RETIRE_SAVE_FAILED` | `3` | 无法写入 dimension_config.json |
| <span id="PIER_RETIRE_UNAVAILABLE"></span>`PIER_RETIRE_UNAVAILABLE` | `4` | 这个宿主构建时没有维度能力 |
