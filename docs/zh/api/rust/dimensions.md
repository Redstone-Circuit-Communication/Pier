# levilamina::game::dimensions · 自定义维度

自定义维度是服务端可选能力，先用 `is_available` 查询。同名同配方可在下次启动时注册并取得持久化 ID。地形文件和生成算法属于插件，不属于 Pier。

## 函数 {#functions}

### `game::dimensions::is_available` {#fn.is_available}

```rust
pub fn is_available() -> bool
```

这个宿主是否编入了自定义维度这项能力。

- 返回值类型：`bool`
- 对应槽位：[`md_is_available`](../cpp/dimensions.md#md_is_available)、[`md_is_available`](../cpp/dimensions.md#md_is_available)

### `game::dimensions::dimension_id` {#fn.dimension_id}

```rust
pub fn dimension_id(name: &str) -> Option<i32>
```

按名字查维度 id。

只对真正注册过的名字给出 id，否则返回 `None`，不会给出那个数值在运行时会变、看起来却像有效 id 的未定义维度。

很少需要用到；见模块文档里关于无条件注册的说明。

- 参数：
    - name : `&str`
- 返回值类型：`Option<i32>`
- 对应槽位：[`md_get_dimension_id`](../cpp/dimensions.md#md_get_dimension_id)、[`md_get_dimension_id`](../cpp/dimensions.md#md_get_dimension_id)

### `game::dimensions::list` {#fn.list}

```rust
pub fn list() -> Vec<ExistingDimension>
```

所有已注册的自定义维度。

接管一个现有存档的世界管理器必须先问这个：以前的插件创建的维度活在存档里，玩家能传送进去，管理器的表里却没有它们。后果比少几行严重：这些维度不受任何规则约束，新建的世界还可能分到一个和它们冲突的维度 id。

- 返回值类型：`Vec<ExistingDimension>`
- 对应槽位：[`md_list_dimensions`](../cpp/dimensions.md#md_list_dimensions)、[`md_list_dimensions`](../cpp/dimensions.md#md_list_dimensions)

### `game::dimensions::set_rule` {#fn.set_rule}

```rust
pub fn set_rule(dimension: i32, rule: DimensionRule, allow: bool) -> Result<()>
```

设置一条按维度生效的规则。

- 参数：
    - dimension : `i32`
    - rule : `DimensionRule`
    - allow : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`md_set_dimension_rule`](../cpp/dimensions.md#md_set_dimension_rule)

### `game::dimensions::rule` {#fn.rule}

```rust
pub fn rule(dimension: i32, rule: DimensionRule) -> Result<Option<bool>>
```

读取一条规则。这个维度对这条规则没有显式登记时返回 `Ok(None)`，表示它沿用原版行为，这和登记为 false 不一样。比这个 SDK 旧、不认识 `rule` 的宿主也回答 `Ok(None)`；ABI 没有办法区分这两种情况。

- 参数：
    - dimension : `i32`
    - rule : `DimensionRule`
- 返回值类型：`Result<Option<bool>>`
- 对应槽位：[`md_get_dimension_rule`](../cpp/dimensions.md#md_get_dimension_rule)

### `game::dimensions::clear_rules` {#fn.clear_rules}

```rust
pub fn clear_rules(dimension: i32) -> Result<()>
```

清除一个维度的所有规则，用于世界被删除的时候。

- 参数：
    - dimension : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`md_clear_dimension_rules`](../cpp/dimensions.md#md_clear_dimension_rules)

### `game::dimensions::set_plot_merges` {#fn.set_plot_merges}

```rust
pub fn set_plot_merges(dimension: i32, merges: &[PlotMerge]) -> Result<()>
```

整体替换维度的地块合并标记，而非逐条修改，以免两端在局部更新失败后失去同步。先设置网格几何，再提交标记。

- 参数：
    - dimension : `i32`
    - merges : `&[PlotMerge]`
- 返回值类型：`Result<()>`
- 对应槽位：[`md_set_plot_merges`](../cpp/dimensions.md#md_set_plot_merges)

### `game::dimensions::add_dimension` {#fn.add_dimension}

```rust
pub fn add_dimension(name: &str, spec_snbt: &str) -> Result<i32>
```

用原版生成器注册自定义维度。SNBT 由宿主解释；需要插件回调时请使用 `add_dimension_generated`。

- 参数：
    - name : `&str`
    - spec_snbt : `&str`
- 返回值类型：`Result<i32>`
- 对应槽位：[`md_add_dimension`](../cpp/dimensions.md#md_add_dimension)

### `game::dimensions::retire_dimension` {#fn.retire_dimension}

```rust
pub fn retire_dimension(name: &str) -> Result<bool>
```

让一个自定义维度退役；见 `abi.h` 里的 `md_retire_dimension`。

宿主把这个名字从 `dimension_config.json`、自己的表和维度工厂里去掉，下次启动时不会再注册它。正在运行的引擎里什么都不会撤销：这次会话里构造的维度仍然在，里面的玩家也不会被移走。

区块留在存档里，id 也不会再分出去。之后用同一个名字注册的是一个新维度，有新的 id，旧的地形不会被它继承，只是留在磁盘上。

宿主没有这个名字的维度时返回 `Ok(false)`，第二次调用的回答也是这个。

- 参数：
    - name : `&str`
- 返回值类型：`Result<bool>`
- 对应槽位：[`md_retire_dimension`](../cpp/dimensions.md#md_retire_dimension)

### `game::dimensions::add_dimension_with_structures` {#fn.add_dimension_with_structures}

```rust
pub fn add_dimension_with_structures(
    name: &str,
    spec_snbt: &str,
    terrain: Terrain,
    structures: Vec<NativeStructure>,
) -> Result<i32>
```

在生成区块前一起注册插件地形及其原生结构。Bedrock 管理结构起点和蓝图，在结构后处理阶段放置各个模板块。模板不需要行为包，也不会写入维度配方。模板无效，或宿主不认识显式的 `terrain.kind = "supplied"` 时，注册失败。

- 参数：
    - name : `&str`
    - spec_snbt : `&str`
    - terrain : `Terrain`
    - structures : `Vec<NativeStructure>`
- 返回值类型：`Result<i32>`
- 对应槽位：[`md_add_dimension_generated`](../cpp/dimensions.md#md_add_dimension_generated)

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

注册带原生战利品箱的结构。模板箱子写 `LootTable`，不写 `LootTableSeed`；宿主用 `base_seed`、维度名称、表路径和箱子的世界坐标派生种子。传 `World::get().seed()?` 可在同种子的存档中复现奖励。表必须在注册前加载，使用派生种子的箱子不能预填物品。

- 参数：
    - name : `&str`
    - spec_snbt : `&str`
    - terrain : `Terrain`
    - structures : `Vec<NativeStructure>`
    - base_seed : `i64`
- 返回值类型：`Result<i32>`
- 对应槽位：[`md_add_dimension_generated`](../cpp/dimensions.md#md_add_dimension_generated)

### `game::dimensions::add_dimension_generated` {#fn.add_dimension_generated}

```rust
pub fn add_dimension_generated(name: &str, spec_snbt: &str, terrain: Terrain) -> Result<i32>
```

注册插件生成的维度。省略 `terrain` 即从空白生成；设置 `terrain:{kind:"native",generator:"nether",post_process:1b,structures:0b}` 即在原版地狱装饰完成后修改本区块。后处理保留未改动的方块，群系修改写入 `biomes_3d`。只有注册成功才转移生成器所有权；替换、退役或卸载时，最后一次回调结束后才释放。

- 参数：
    - name : `&str`
    - spec_snbt : `&str`
    - terrain : `Terrain`
- 返回值类型：`Result<i32>`
- 对应槽位：[`md_add_dimension_generated`](../cpp/dimensions.md#md_add_dimension_generated)

### `game::dimensions::set_dimension_cells` {#fn.set_dimension_cells}

```rust
pub fn set_dimension_cells(dim_id: i32, cell: i32, gap: i32) -> Result<()>
```

给一个维度设置约束规则所用的单元几何；见 `md_set_dimension_cells`。

`cell` 是单元的边长，`gap` 是单元之间的间隔，单位都是方块。`cell` 为 0 会移除几何，之后两条 `PIER_DIMRULE_*_CROSS_CELL` 规则就没有依据可以回答了。

- 参数：
    - dim_id : `i32`
    - cell : `i32`
    - gap : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`md_set_dimension_cells`](../cpp/dimensions.md#md_set_dimension_cells)

## `StructureBuilder` {#StructureBuilder}

```rust
pub struct StructureBuilder {
    // private fields
}
```

用相对结构起始区块和基准 Y 的方块坐标构建原生结构。未写入的位置保留原地形，需要挖空时显式放置 `minecraft:air`。

### `StructureBuilder::set_block` {#StructureBuilder.set_block}

```rust
pub fn set_block(&mut self, pos: PositionI32, block: &str) -> Result<()>
```

用注册名或方块状态 SNBT 放置主层方块。需要指定朝向或变体时，传入带 `name` 和 `states` 的复合标签。替换主层会移除该位置原先设置的方块实体，并保留副层。

- 参数：
    - pos : `PositionI32`
    - block : `&str`
- 返回值类型：`Result<()>`

### `StructureBuilder::set_extra` {#StructureBuilder.set_extra}

```rust
pub fn set_extra(&mut self, pos: PositionI32, block: &str) -> Result<()>
```

写入水等副层方块，保留当前位置的主层方块及其方块实体。

- 参数：
    - pos : `PositionI32`
    - block : `&str`
- 返回值类型：`Result<()>`

### `StructureBuilder::set_block_entity` {#StructureBuilder.set_block_entity}

```rust
pub fn set_block_entity(
        &mut self,
        pos: PositionI32,
        block: &str,
        data: NbtValue,
    ) -> Result<()>
```

同时放置主层方块和它的方块实体。传入带字符串 `id` 的复合标签。构建器在编码模板时填入分片内的 `x`、`y`、`z`。

- 参数：
    - pos : `PositionI32`
    - block : `&str`
    - data : `NbtValue`
- 返回值类型：`Result<()>`

### `StructureBuilder::set_loot_chest` {#StructureBuilder.set_loot_chest}

```rust
pub fn set_loot_chest(&mut self, pos: PositionI32, table: &str) -> Result<()>
```

放置一个朝北的箱子，并引用原生战利品表。在 `GenerationMode::Structures` 中设置 `chest_loot_seed`，即可按箱子的世界坐标确定奖励种子。可用 `set_block_entity` 指定其他朝向或显式指定奖励种子。

- 参数：
    - pos : `PositionI32`
    - table : `&str`
- 返回值类型：`Result<()>`

### `StructureBuilder::build` {#StructureBuilder.build}

```rust
pub fn build(self) -> Result<NativeStructure>
```

按边长 16 的区段生成 Bedrock 模板分片，每个分片裁到实际写入的范围。空结构返回错误。注册时宿主解析方块状态，并校验结构标识、生成间距和维度高度。

- 返回值类型：`Result<NativeStructure>`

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

`terrain:{kind:"native"}` 描述里的原版生成器。

取值是引擎的 `GeneratorType`，从 1 开始，不从 0 开始：从 0 编号的话，超平坦会生成一个下界。描述本身用 [`GeneratorType::spec_name`](dimensions.md#GeneratorType.spec_name) 给出的小写字符串来指定生成器；数字之所以保留，是因为 `md_list_dimensions` 和旧存档里都带着它们。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `GeneratorType::from_i32` {#GeneratorType.from_i32}

```rust
pub fn from_i32(v: i32) -> Option<GeneratorType>
```

将宿主生成器值转换为已知的生成器类型。无法识别时返回 `None`。

- 参数：
    - v : `i32`
- 返回值类型：`Option<GeneratorType>`

### `GeneratorType::as_i32` {#GeneratorType.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主使用的数值生成器标记。

- 返回值类型：`i32`

### `GeneratorType::spec_name` {#GeneratorType.spec_name}

```rust
pub fn spec_name(self) -> &'static str
```

在描述里，`terrain.generator` 和 `sky.client` 的写法。

- 返回值类型：`&'static str`

### `GeneratorType::engine_name` {#GeneratorType.engine_name}

```rust
pub fn engine_name(self) -> &'static str
```

引擎自己对这个生成器的叫法。

和 [`GeneratorType::spec_name`](dimensions.md#GeneratorType.spec_name) 是两个不同的字符串：这个出现在生成参数和旧存档里。给引擎拼装东西时用它，不要用 `{:?}`。

- 返回值类型：`&'static str`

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

仅在生成回调期间借用的区块缓冲区。X、Z 为区块内坐标，Y 为世界坐标；不要在工作线程调用实时世界接口。

### `ChunkBuffer::original` {#ChunkBuffer.original}

```rust
pub fn original(&self, x: u8, y: i32, z: u8, kind: OriginalCell) -> Option<String>
```

复制原版区块中的值，不要求该值出现在调色板中。从空白生成、越界或没有该数据时返回 `None`。

- 参数：
    - x : `u8`
    - y : `i32`
    - z : `u8`
    - kind : `OriginalCell`
- 返回值类型：`Option<String>`

### `ChunkBuffer::put_block_entity` {#ChunkBuffer.put_block_entity}

```rust
pub fn put_block_entity(&mut self, x: u8, y: i32, z: u8, snbt: &str) -> bool
```

暂存本区块内的方块实体 SNBT，例如奖励箱的物品或战利品表。先写对应方块；宿主在提交前检查最终方块类型。X/Z 为局部坐标，Y 为世界高度。同一坐标以最后一次写入为准。

- 参数：
    - x : `u8`
    - y : `i32`
    - z : `u8`
    - snbt : `&str`
- 返回值类型：`bool`

### `ChunkBuffer::index` {#ChunkBuffer.index}

```rust
pub fn index(&self, x: u8, world_y: i32, z: u8) -> Option<usize>
```

取得方块、副层或三维群系的缓冲索引；超出当前区块返回 `None`。

- 参数：
    - x : `u8`
    - world_y : `i32`
    - z : `u8`
- 返回值类型：`Option<usize>`

### `ChunkBuffer::columns_mut` {#ChunkBuffer.columns_mut}

```rust
pub fn columns_mut(&mut self) -> impl ExactSizeIterator<Item = ChunkColumn<'_>>
```

按区块内 X、Z 顺序借用各列。遍历直接使用宿主缓冲区，不分配内存，也不初始化任何层。

- 返回值类型：`impl ExactSizeIterator<Item = ChunkColumn<'_>>`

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

一块地皮的合并标记。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `PlotMerge::is_empty` {#PlotMerge.is_empty}

```rust
pub fn is_empty(&self) -> bool
```

判断是否未启用任何相邻地块的合并方向。

- 返回值类型：`bool`

### `PlotMerge::from_dirs` {#PlotMerge.from_dirs}

```rust
pub fn from_dirs(x: i32, z: i32, dirs: [bool; 4]) -> PlotMerge
```

按北、东、南、西的顺序，用四个方向组装一个掩码。

这个顺序就是位的顺序，`NORTH` 是第 0 位。手写 `1 | 4` 会让读的人倒过来查表，弄反了的表现是地皮朝错误的方向合并。

- 参数：
    - x : `i32`
    - z : `i32`
    - dirs : `[bool; 4]`
- 返回值类型：`PlotMerge`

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

按维度生效的规则。取值对应 `PIER_DIMRULE_*`。

为什么不用游戏规则：基岩版的游戏规则对整个服务器生效，所以为了创造模式的地皮世界关掉 `doMobSpawning`，生存世界也会一起关掉。这些标志在真正的调用处检查，比如 `Spawner::spawnMob`、`Level::explode`，所以真正是按维度生效的。

从来没有登记过规则的维度完全不受影响：钩子直接落到原版实现上，调用方不需要专门放行原版维度。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `DimensionRule::as_i32` {#DimensionRule.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主使用的数值规则标记。

- 返回值类型：`i32`

## `ChunkSource` {#ChunkSource}

```rust
pub trait ChunkSource: Send + Sync + 'static { /* ... */ }
```

地形由模组自己填充的维度。

实现会被交给区块工作线程，所以它是 `Send + Sync`，并且注册以后不能再改变。这就是 `abi.h` 里 `PierGenerateChunkFn` 的约定：宿主并发地调用它，同样的坐标必须永远给出同样的结果，回调不能调用宿主的任何其他槽位。

只读取自己挂载的数据的生成器，三条都满足；查询世界当前状态的生成器，一条都不满足。

### `ChunkSource::fill` {#ChunkSource.fill}

```rust
fn fill(&self, chunk: &mut ChunkBuffer<'_>) -> bool
```

确定性地生成一个区块。返回 false 会丢弃本次插件输出。

- 参数：
    - chunk : `&mut ChunkBuffer<'_>`
- 返回值类型：`bool`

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

注册时交给宿主的东西，连同它的两个调色板。

- 实现的 trait：`Debug`

### `Terrain::new` {#Terrain.new}

```rust
pub fn new(
        source: impl ChunkSource,
        materials: impl IntoIterator<Item = impl AsRef<str>>,
        biomes: impl IntoIterator<Item = impl AsRef<str>>,
    ) -> Self
```

接收区块生成器或生成函数，按迭代顺序复制材质和群系调色板。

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

- 参数：
    - source : `impl ChunkSource`
    - materials : `impl IntoIterator<Item = impl AsRef<str>>`
    - biomes : `impl IntoIterator<Item = impl AsRef<str>>`
- 返回值类型：`Self`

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

插件生成维度里的一个原生 Bedrock 结构。对任意整数 `i`、`j`，区块 `(i * spacing, j * spacing)` 都是一个结构起点。

- 实现的 trait：`Debug`

### `NativeStructure::builder` {#NativeStructure.builder}

```rust
pub fn builder(id: impl Into<String>, spacing: i32, y: i32) -> StructureBuilder
```

创建原生结构。结构起点在 X、Z 两轴上每隔 `spacing` 个区块出现一次，基准高度为世界坐标 `y`。

```rust
use levilamina::game::dimensions::NativeStructure;
let mut ruin = NativeStructure::builder("demo:ruin", 8, 56);
for x in -2..=18 { ruin.set_block((x, 0, 0), "minecraft:stone_bricks")?; }
ruin.set_loot_chest((18, 1, 0), "loot_tables/demo/reward.json")?;
let ruin = ruin.build()?;
assert_eq!(ruin.tiles.len(), 3);
```

- 参数：
    - id : `impl Into<String>`
    - spacing : `i32`
    - y : `i32`
- 返回值类型：`StructureBuilder`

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

一列地形中各层的可变视图。切片下标零对应世界高度 `min_y`。

### `ChunkColumn::blocks_mut` {#ChunkColumn.blocks_mut}

```rust
pub fn blocks_mut(&mut self) -> impl Iterator<Item = (i32, &mut u16)>
```

从列底向上返回每个主层方块的世界 Y 和可变引用。

- 返回值类型：`impl Iterator<Item = (i32, &mut u16)>`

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

插件生成维度的注册设置。默认从空白区块开始生成，使用宿主的默认群系、高度和主世界天空。

- 实现的 trait：`Debug`、`Default`

### `GeneratedDimension::register` {#GeneratedDimension.register}

```rust
pub fn register(self, name: &str, terrain: Terrain) -> Result<i32>
```

注册维度配方，成功后由宿主持有地形生成器。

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

- 参数：
    - name : `&str`
    - terrain : `Terrain`
- 返回值类型：`Result<i32>`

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

一个已经注册的自定义维度。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`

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

原版后处理期间可查询的原始数据种类。方块状态和方块实体以 SNBT 返回。

- 实现的 trait：`Clone`、`Copy`、`Debug`

## `StructureTile` {#StructureTile}

```rust
pub struct StructureTile {
    /// Relative X, Y and Z of the template's minimum corner.
    pub offset: (i32, i32, i32),
    /// Bedrock template data, including both block layers and optional block entities.
    pub template: crate::NbtValue,
}
```

原生结构中完整落在单个区块内的一块 Bedrock 模板。偏移量以方块为单位，水平相对于起点区块西北角，垂直相对于结构基准高度。`template` 是 `.mcstructure` 的根复合标签，不是路径，也不是 Java 版模板。

- 实现的 trait：`Debug`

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

选择客户端显示的天空，或选择允许插件在生成后修改区块的原版地形生成器。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`Default`、`PartialEq`、`Eq`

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

选择 Bedrock 调用地形回调的时机，以及结构的放置方式。

- 实现的 trait：`Debug`、`Default`

## 宏 {#macros}

### `terrain_palette!` {#macro.terrain_palette}

```rust
terrain_palette! ($(#[doc = $doc:literal])* $vis:vis enum $name:ident { $($variant:ident = $id:literal),+ $(,)? })
```

用同一份声明生成调色板索引及其对应的注册名。材质调色板第一项必须是空气，此宏也可声明群系调色板。

```rust
use levilamina::terrain_palette;
terrain_palette! { enum Ground { Air = "minecraft:air", Gold = "minecraft:gold_block" } }
assert_eq!(Ground::Gold as u16, 1);
assert_eq!(Ground::NAMES[Ground::Air as usize], "minecraft:air");
```
