# levilamina::game::world · 世界

世界 API：在关卡层读取和写入时间、天气、难度、游戏规则、生物群系及区块。

[`crate::runtime::host`](host.md) 与 [`crate::game::world`](world.md) 的边界在于它们描述的对象：服务器阶段、任务调度和执行命令属于宿主，在其他游戏中也成立；时间、天气和区块则属于世界。

关卡本身的开关在这里；改变世界内容的操作在 `edit`，组装命令的操作在 `commands`。

## 函数 {#functions}

### `game::world::split_box` {#fn.split_box}

```rust
pub fn split_box(from: PositionI32, to: PositionI32) -> Vec<Box3D>
```

把一个长方体沿 y 切成若干片，每一片都在 [`MAX_FILL_VOLUME`](world.md#MAX_FILL_VOLUME) 以内。

沿 y 切，不沿最长的边切：`/fill` 的开销主要在于跨了多少个区块，而同一个 y 列上的格子一定在同一个区块里。

- 参数：
    - from : `PositionI32`
    - to : `PositionI32`
- 返回值类型：`Vec<Box3D>`

### `game::world::is_valid_ticking_area_name` {#fn.is_valid_ticking_area_name}

```rust
pub fn is_valid_ticking_area_name(name: &str) -> bool
```

常加载区域的名字是否合法。

引擎只接受 `A-Z a-z 0-9 _`。名字里有空格或非 ASCII 字符时，`/tickingarea add` 会把名字解析成下一个参数，报出来的错误和名字毫无关系。

- 参数：
    - name : `&str`
- 返回值类型：`bool`

## `World` {#World}

```rust
pub struct World(/* private */);
```

当前服务端世界的零大小句柄。世界由宿主管理，句柄不会延长其生命周期。

- 实现的 trait：`Clone`、`Copy`、`Debug`

### `World::get` {#World.get}

```rust
pub fn get() -> World
```

返回当前服务端世界的句柄。

- 返回值类型：`World`

### `World::time` {#World.time}

```rust
pub fn time(&self) -> Result<i64>
```

以游戏刻返回当前世界时间。

- 返回值类型：`Result<i64>`

### `World::set_time` {#World.set_time}

```rust
pub fn set_time(&self, t: i64) -> Result<()>
```

按游戏刻设置世界时间。

- 参数：
    - t : `i64`
- 返回值类型：`Result<()>`

### `World::set_weather` {#World.set_weather}

```rust
pub fn set_weather(&self, weather: Weather) -> Result<()>
```

设置世界天气。

- 参数：
    - weather : `Weather`
- 返回值类型：`Result<()>`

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

分别设置降雨和闪电的强度，以及各自剩余的持续时间（单位刻）。

比只有三档的 [`World::set_weather`](world.md#World.set_weather) 更细，可以做到「下三分钟的小雨」。

- 参数：
    - rain_level : `f32`
    - rain_ticks : `i32`
    - lightning_level : `f32`
    - lightning_ticks : `i32`
- 返回值类型：`Result<()>`

### `World::difficulty` {#World.difficulty}

```rust
pub fn difficulty(&self) -> Result<Difficulty>
```

返回当前世界难度。

- 返回值类型：`Result<Difficulty>`

### `World::set_difficulty` {#World.set_difficulty}

```rust
pub fn set_difficulty(&self, d: Difficulty) -> Result<()>
```

设置世界难度。

- 参数：
    - d : `Difficulty`
- 返回值类型：`Result<()>`

### `World::seed` {#World.seed}

```rust
pub fn seed(&self) -> Result<i64>
```

返回世界种子。

- 返回值类型：`Result<i64>`

### `World::game_rule` {#World.game_rule}

```rust
pub fn game_rule(&self, name: &str) -> Result<GameRuleValue>
```

读取一条游戏规则。规则名认不出来时返回 `Err`，不会给某个默认值。

- 参数：
    - name : `&str`
- 返回值类型：`Result<GameRuleValue>`

### `World::set_game_rule` {#World.set_game_rule}

```rust
pub fn set_game_rule(&self, name: &str, value: &str) -> Result<()>
```

设置一条游戏规则，对服务器和所有客户端生效，规则名不分大小写。

值可以是 `true` 或 `false`、一个数字，或者规则给某个数字起的名字，例如 `playerWaypoints` 有 `off` 和 `everyone`；接受哪一种由规则决定。

- 参数：
    - name : `&str`
    - value : `&str`
- 返回值类型：`Result<()>`

### `World::default_spawn` {#World.default_spawn}

```rust
pub fn default_spawn(&self) -> Result<PositionI32>
```

返回世界默认出生点的方块坐标。

- 返回值类型：`Result<PositionI32>`

### `World::set_default_spawn` {#World.set_default_spawn}

```rust
pub fn set_default_spawn(&self, x: i32, y: i32, z: i32) -> Result<()>
```

设置世界默认出生点的方块坐标。

- 参数：
    - x : `i32`
    - y : `i32`
    - z : `i32`
- 返回值类型：`Result<()>`

### `World::save` {#World.save}

```rust
pub fn save(&self) -> Result<()>
```

立即保存到磁盘。

- 返回值类型：`Result<()>`

### `World::sleep_status` {#World.sleep_status}

```rust
pub fn sleep_status(&self) -> Result<SleepStatus>
```

返回世界判定能否跳过夜晚时使用的各项玩家人数。

- 返回值类型：`Result<SleepStatus>`

### `World::biome` {#World.biome}

```rust
pub fn biome(&self, dim: i32, x: i32, y: i32, z: i32) -> Result<String>
```

返回指定维度中一个方块坐标处的生物群系标识符。

- 参数：
    - dim : `i32`
    - x : `i32`
    - y : `i32`
    - z : `i32`
- 返回值类型：`Result<String>`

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

按列设置一片区域的生物群系。

不接收 y。`setBiome3d` 按 y 设置，而基岩版按列存储生物群系，接收 y 会让人以为可以分层设置。返回设置了多少列；返回 0 表示一列都没设置，原因是区块没加载或者生物群系名认不出来，不会出现设置了却没有变化的情况。

- 参数：
    - dim : `i32`
    - from : `(i32, i32)`
    - to : `(i32, i32)`
    - biome : `&str`
- 返回值类型：`Result<i32>`

### `World::try_villages` {#World.try_villages}

```rust
pub fn try_villages(&self, dim: i32) -> Result<Vec<VillageInfo>>
```

一个维度里的村庄；宿主没有 villages 槽位时返回 `Err`，空列表会把这一点掩盖掉。

- 参数：
    - dim : `i32`
- 返回值类型：`Result<Vec<VillageInfo>>`

### `World::villages` {#World.villages}

!!! warning "已弃用（自 26.51.2 起）"

    请用 `try_villages`：宿主没有 villages 槽位时，这个函数回答的是空列表

```rust
pub fn villages(&self, dim: i32) -> Vec<VillageInfo>
```

一个维度里的村庄；宿主列不出来时返回空列表。

- 参数：
    - dim : `i32`
- 返回值类型：`Vec<VillageInfo>`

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

一个半径内已加载区块里的硬编码生成区。

只检查已加载的区块，因为只读查询不应该强制加载区块。所以结果为空，可能是附近没有，也可能是附近的区块没加载；宿主没有这个槽位时返回 `Err`。

- 参数：
    - dim : `i32`
    - x : `i32`
    - y : `i32`
    - z : `i32`
    - radius : `i32`
- 返回值类型：`Result<Vec<StructureInfo>>`

### `World::structures_near` {#World.structures_near}

!!! warning "已弃用（自 26.51.2 起）"

    请用 `try_structures_near`：宿主没有 structures 槽位时，这个函数回答的是空列表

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

和 `Self::try_structures_near` 一样，但宿主答不上来时返回空列表。

- 参数：
    - dim : `i32`
    - x : `i32`
    - y : `i32`
    - z : `i32`
    - radius : `i32`
- 返回值类型：`Vec<StructureInfo>`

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

覆盖 `[min..max]` 的每个区块是否都在内存里。

删除存档键之前必须先问这个：已加载的区块在内存里有一份副本，卸载时会把刚删掉的键直接写回去，而删除本身显示成功，还报告了一个正数。

- 参数：
    - dim : `i32`
    - min_x : `i32`
    - min_z : `i32`
    - max_x : `i32`
    - max_z : `i32`
- 返回值类型：`Result<bool>`

### `World::delete_chunk_keys` {#World.delete_chunk_keys}

```rust
pub fn delete_chunk_keys(&self, dim: i32, chunk_x: i32, chunk_z: i32) -> Result<i32>
```

删除一个区块的所有存档键，下次加载时引擎会用生成器重新生成它。

区块必须先卸载；见 [`World::chunks_loaded`](world.md#World.chunks_loaded)。让区块卸载是调用方的事，因为谁在附近、什么时候能卸载，需要这一层不该有的领域知识。

返回删除了多少个键。返回 0 是正常结果，表示这个区块从来没有生成过。

- 参数：
    - dim : `i32`
    - chunk_x : `i32`
    - chunk_z : `i32`
- 返回值类型：`Result<i32>`

### `World::chunk_keys` {#World.chunk_keys}

```rust
pub fn chunk_keys(&self, dim: i32, chunk_x: i32, chunk_z: i32) -> Result<Vec<Vec<u8>>>
```

列出一个区块的所有存档键。

键是二进制的，里面有零字节，所以类型是 `Vec<u8>`，没有用 `String`：转成 UTF-8 会把它损坏成一个删不掉的键。

- 参数：
    - dim : `i32`
    - chunk_x : `i32`
    - chunk_z : `i32`
- 返回值类型：`Result<Vec<Vec<u8>>>`

### `World::delete_key` {#World.delete_key}

```rust
pub fn delete_key(&self, key: &[u8]) -> Result<()>
```

逐字节删除一个存档键。内容不会被解读，传进来什么就删除什么。

- 参数：
    - key : `&[u8]`
- 返回值类型：`Result<()>`

### `World::weather_value` {#World.weather_value}

```rust
pub fn weather_value(&self, dim: i32, prop: i32) -> crate::Result<f64>
```

按 `PIER_WPROP_*` 键读取一个维度的一项天气值。

- 参数：
    - dim : `i32`
    - prop : `i32`
- 返回值类型：`crate::Result<f64>`

### `World::rain_level` {#World.rain_level}

```rust
pub fn rain_level(&self, dim: i32) -> crate::Result<f64>
```

一个维度的降雨强度，0 表示无雨，1 表示满雨。

- 参数：
    - dim : `i32`
- 返回值类型：`crate::Result<f64>`

### `World::target_rain_level` {#World.target_rain_level}

```rust
pub fn target_rain_level(&self, dim: i32) -> crate::Result<f64>
```

返回指定维度的目标降雨强度。

- 参数：
    - dim : `i32`
- 返回值类型：`crate::Result<f64>`

### `World::lightning_level` {#World.lightning_level}

```rust
pub fn lightning_level(&self, dim: i32) -> crate::Result<f64>
```

一个维度的雷暴强度，0 表示无雷暴，1 表示雷暴。

- 参数：
    - dim : `i32`
- 返回值类型：`crate::Result<f64>`

### `World::target_lightning_level` {#World.target_lightning_level}

```rust
pub fn target_lightning_level(&self, dim: i32) -> crate::Result<f64>
```

返回指定维度的目标雷电强度。

- 参数：
    - dim : `i32`
- 返回值类型：`crate::Result<f64>`

### `World::fog_level` {#World.fog_level}

```rust
pub fn fog_level(&self, dim: i32) -> crate::Result<f64>
```

返回指定维度的当前雾强度。

- 参数：
    - dim : `i32`
- 返回值类型：`crate::Result<f64>`

### `World::sky_flash_time` {#World.sky_flash_time}

```rust
pub fn sky_flash_time(&self, dim: i32) -> crate::Result<i32>
```

返回指定维度中天空闪光的剩余时间。

- 参数：
    - dim : `i32`
- 返回值类型：`crate::Result<i32>`

### `World::fill_blocks` {#World.fill_blocks}

!!! warning "已弃用（自 3.1.0 起）"

    改用 fill_region：它一次处理整个区域，并返回写入了多少格

```rust
pub fn fill_blocks(
        &self,
        dim: i32,
        from: PositionI32,
        to: PositionI32,
        block: &str,
    ) -> Result<usize>
```

用一种方块填充区域，每一片最多 [`MAX_FILL_VOLUME`](world.md#MAX_FILL_VOLUME) 格，返回一共分了几片。

`block` 是方块名或 SNBT，与 [`World::fill_region`](world.md#World.fill_region) 相同。中途失败会停在那里并返回 `Err`，不会继续。

- 参数：
    - dim : `i32`
    - from : `PositionI32`
    - to : `PositionI32`
    - block : `&str`
- 返回值类型：`Result<usize>`

### `World::add_ticking_area` {#World.add_ticking_area}

!!! warning "已弃用（自 3.1.0 起）"

    它会执行 /tickingarea；改用 hold_chunks，它随模组结束，也不会存档

```rust
pub fn add_ticking_area(
        &self,
        dim: i32,
        from: (i32, i32),
        to: (i32, i32),
        name: &str,
    ) -> Result<()>
```

创建一个常加载区域。

常加载区域属于存档，重启后仍然存在，也不属于任何模组，所以模组卸载时不会自动移除，需要调用 [`World::remove_ticking_area`](world.md#World.remove_ticking_area)。

- 参数：
    - dim : `i32`
    - from : `(i32, i32)`
    - to : `(i32, i32)`
    - name : `&str`
- 返回值类型：`Result<()>`

### `World::remove_ticking_area` {#World.remove_ticking_area}

!!! warning "已弃用（自 3.1.0 起）"

    它会执行 /tickingarea；改用 hold_chunks，它随模组结束，也不会存档

```rust
pub fn remove_ticking_area(&self, dim: i32, name: &str) -> Result<()>
```

从 `dim` 移除指定名称的常加载区域。名称须非空，且只能包含 ASCII 字母、数字或下划线。

- 参数：
    - dim : `i32`
    - name : `&str`
- 返回值类型：`Result<()>`

### `World::list_ticking_areas` {#World.list_ticking_areas}

!!! warning "已弃用（自 3.1.0 起）"

    它会执行 /tickingarea；改用 hold_chunks，它随模组结束，也不会存档

```rust
pub fn list_ticking_areas(&self, dim: i32) -> Result<Vec<String>>
```

列出一个维度里的常加载区域名。

引擎的输出是写给人看的文字，这里按逗号和空白切分。格式随版本变化，所以切分失败时返回空表、不报错，原始输出会写进日志。

- 参数：
    - dim : `i32`
- 返回值类型：`Result<Vec<String>>`

### `World::is_chunk_saved` {#World.is_chunk_saved}

```rust
pub fn is_chunk_saved(&self, dim: i32, cx: i32, cz: i32) -> Result<bool>
```

查询区块存储中是否有已保存的记录，也可查询未加载区块。

- 参数：
    - dim : `i32`
    - cx : `i32`
    - cz : `i32`
- 返回值类型：`Result<bool>`

### `World::scan` {#World.scan}

```rust
pub fn scan(&self, dim: i32, bounds: Bounds) -> Result<Scan>
```

扫描一片区域，把每个方块和实体都收集到内存里。

大区域请改用 [`World::scan_with`](world.md#World.scan_with)，因为这个函数用的内存和格子数成正比。

- 参数：
    - dim : `i32`
    - bounds : `Bounds`
- 返回值类型：`Result<Scan>`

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

流式扫描：宿主每输出一项，回调就运行一次，什么都不积累。

两个回调都在这次调用期间同步运行，宿主传来的指针在调用返回的那一刻就失效了，所以回调收到的是已经复制好的 `String`（契约 §3）。

- 参数：
    - dim : `i32`
    - bounds : `Bounds`
    - on_block : `&mut dyn FnMut(BlockInfo)`
    - on_entity : `&mut dyn FnMut(EntityInfo)`
- 返回值类型：`Result<()>`

### `World::scan_indexed` {#World.scan_indexed}

```rust
pub fn scan_indexed(&self, dim: i32, bounds: Bounds) -> Result<IndexedScan>
```

把一片区域的方块扫描成调色板加格子。

宿主把每种不同的方块状态只序列化一次，每一格只报告一个索引，所以大区域只需要几个字符串，用不着每格两个；复制、保存和比较区域都用这种形式。不包括实体，实体请用 [`World::scan`](world.md#World.scan) 的实体那一半。同样有 2^24 格的上限。

- 参数：
    - dim : `i32`
    - bounds : `Bounds`
- 返回值类型：`Result<IndexedScan>`

### `World::scan_extras_indexed` {#World.scan_extras_indexed}

```rust
pub fn scan_extras_indexed(&self, dim: i32, bounds: Bounds) -> Result<IndexedScan>
```

只扫描第二层（例如含水方块中的水）非空气的格子。每项包含完整状态和版本，调色板独立于主层。

- 参数：
    - dim : `i32`
    - bounds : `Bounds`
- 返回值类型：`Result<IndexedScan>`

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

用一种方块填满一个长方体。`spec` 可以是 `minecraft:stone` 这样的方块名，也可以是完整的 SNBT，整个长方体只解析一次。`update_flags` 和 [`crate::Block::set_nbt`](block.md#Block.set_nbt) 的一样：`BlockUpdate::NONE` 最快，客户端要等下一次发送区块时才更新。返回写入的格子数。

一次调用就代替了对 `set_block` 的循环，后者每一格都要一次 FFI 调用、一次维度查找和一次描述解析。

- 参数：
    - dim : `i32`
    - bounds : `Bounds`
    - spec : `&str`
    - update : `BlockUpdate`
- 返回值类型：`Result<u64>`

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

一次调用写入很多格。`palette` 的每一项是一个只解析一次的方块描述，每一格用索引指定其中一项。返回写入的格子数；索引越界或者描述解析不出来的格子会被跳过，所以结果小于 `cells.len()` 就表示有格子被跳过了。

粘贴一个 [`IndexedScan`](world.md#IndexedScan) 就是 `set_blocks(dim, &scan.palette_specs(), &scan.cells, BlockUpdate::NONE)`。

- 参数：
    - dim : `i32`
    - palette : `&[&str]`
    - cells : `&[BlockCell]`
    - update : `BlockUpdate`
- 返回值类型：`Result<u64>`

### `World::keep_contacts` {#World.keep_contacts}

```rust
pub fn keep_contacts(&self, enabled: bool) -> Result<()>
```

让扎在方块里的弹射物（例如箭和三叉戟）在所在区块加载时留在存档时的位置。

引擎的第一次碰撞会把嵌在方块里的弹射物推出来，它随后就掉下去了。只有扎着的那个方块还在时才会放回去。默认关闭，只要有一个模组要求就生效；传 `false` 或卸载只结束本模组的要求。没有世界时也可以调用。

# 错误
钩子装不上，或者模组正在卸载时返回错误。

- 参数：
    - enabled : `bool`
- 返回值类型：`Result<()>`

### `World::spawn_mob` {#World.spawn_mob}

```rust
pub fn spawn_mob(&self, dim: i32, type_name: &str, x: f64, y: f64, z: f64) -> Result<Entity>
```

在 `dim` 的给定世界坐标生成一只类型为 `type_name` 的生物。

成功时返回新实体的句柄；失败时返回的错误会说明卡在哪里：维度、区块、没有启用的行为包定义这个类型，还是刷怪器本身。

- 参数：
    - dim : `i32`
    - type_name : `&str`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- 返回值类型：`Result<Entity>`

### `World::spawn_entity_nbt` {#World.spawn_entity_nbt}

```rust
pub fn spawn_entity_nbt(
        &self,
        dim: i32,
        snbt: &str,
        pos: Option<(f64, f64, f64)>,
    ) -> Result<Entity>
```

用完整的 NBT 生成一个实体，是 [`Entity::snapshot`](entity.md#Entity.snapshot) 的反向操作。

给了 `pos` 时会覆盖 NBT 里的 `Pos`。引擎会分配新的 UniqueID，不会沿用存档里的 id。

- 参数：
    - dim : `i32`
    - snbt : `&str`
    - pos : `Option<(f64, f64, f64)>`
- 返回值类型：`Result<Entity>`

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

引爆。`source` 为 `None` 表示没有来源实体。

- 参数：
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
- 返回值类型：`Result<()>`

### `World::spawn_particle` {#World.spawn_particle}

```rust
pub fn spawn_particle(&self, dim: i32, effect: &str, x: f64, y: f64, z: f64) -> Result<()>
```

向整个维度中的玩家显示粒子。只向某个玩家显示时使用 [`crate::game::player::Player::spawn_particle`](player.md#Player.spawn_particle)。

- 参数：
    - dim : `i32`
    - effect : `&str`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- 返回值类型：`Result<()>`

### `World::find_path` {#World.find_path}

```rust
pub fn find_path(&self, who: Entity, x: i32, y: i32, z: i32) -> Result<NbtValue>
```

预览前往目标方块的路径。`nodes` 包含沿途的方块坐标，未到达目标方块时 `reached` 为假。实体没有导航能力时返回错误。

- 参数：
    - who : `Entity`
    - x : `i32`
    - y : `i32`
    - z : `i32`
- 返回值类型：`Result<NbtValue>`

### `World::hold_chunks` {#World.hold_chunks}

```rust
pub fn hold_chunks(&self, dim: i32, from: (i32, i32), to: (i32, i32)) -> Result<ChunkHold>
```

让覆盖 `from` 到 `to`（都写作 `(x, z)`，两端都包含）这些方块列的区块保持加载并计算，不管附近有没有玩家。

区块在之后几刻内陆续加载，[`World::chunks_loaded`](world.md#World.chunks_loaded) 可以查询是否已经加载完。

# 错误
维度不存在，或者某一边超过 255 个区块时返回错误。

- 参数：
    - dim : `i32`
    - from : `(i32, i32)`
    - to : `(i32, i32)`
- 返回值类型：`Result<ChunkHold>`

### `World::hold_region` {#World.hold_region}

```rust
pub fn hold_region(&self, dim: i32, bounds: Bounds) -> Result<RegionHold>
```

停住 `bounds` 里的一切：邻居更新、计划刻和随机刻、方块实体、红石、实体、从外面来的液体、活塞和爆炸，以及旁边的漏斗。还没执行的计划刻保持彼此的间隔，解除之后再依次执行。

玩家仍然可以在里面建造和破坏，命令、脚本和模组也可以写入，但都不会引发更新。拉杆可以拨动，解除时才生效。玩家和玩家骑乘的东西照常移动。

# 错误
维度没准备好、某一边超过 1024 格，或者这个版本的游戏装不上所需的钩子时返回错误。只能在服务端线程调用。

- 参数：
    - dim : `i32`
    - bounds : `Bounds`
- 返回值类型：`Result<RegionHold>`

### `World::block_entities_in` {#World.block_entities_in}

```rust
pub fn block_entities_in(&self, dim: i32, bounds: Aabb) -> Result<Vec<PositionI32>>
```

按引擎顺序列出查到的活动方块实体坐标。结果可能包含同一区块内位于包围盒外的坐标；需要精确范围时请自行筛选。无匹配项时返回空列表，边界无效或维度未加载时返回错误。

- 参数：
    - dim : `i32`
    - bounds : `Aabb`
- 返回值类型：`Result<Vec<PositionI32>>`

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

读取下一批待处理刻的堆，不推进队列。展示时可按 `(due, priority)` 排序。

- 参数：
    - dim : `i32`
    - cx : `i32`
    - cz : `i32`
    - queue : `TickQueue`
- 返回值类型：`Result<Vec<BlockTick>>`

### `World::chunk_structures` {#World.chunk_structures}

```rust
pub fn chunk_structures(&self, dim: i32, cx: i32, cz: i32) -> Result<ChunkStructures>
```

读取区块内的硬编码刷怪点与结构片段包围盒，不触发区块加载。

- 参数：
    - dim : `i32`
    - cx : `i32`
    - cz : `i32`
- 返回值类型：`Result<ChunkStructures>`

### `World::chunk_circuits` {#World.chunk_circuits}

```rust
pub fn chunk_circuits(&self, dim: i32, cx: i32, cz: i32) -> Result<Vec<PositionI32>>
```

列出已加载区块中活动红石元件的位置。

- 参数：
    - dim : `i32`
    - cx : `i32`
    - cz : `i32`
- 返回值类型：`Result<Vec<PositionI32>>`

### `World::circuit_component` {#World.circuit_component}

```rust
pub fn circuit_component(
        &self,
        dim: i32,
        pos: PositionI32,
    ) -> Result<Option<CircuitComponent>>
```

读取元件及其连接。区块已加载但该位置没有元件时返回 `Ok(None)`。

- 参数：
    - dim : `i32`
    - pos : `PositionI32`
- 返回值类型：`Result<Option<CircuitComponent>>`

### `World::village_summaries` {#World.village_summaries}

```rust
pub fn village_summaries(&self, dim: i32) -> Result<Vec<VillageSummary>>
```

按引擎精度读取村庄中心与边界，也支持只提供原村庄槽位的宿主。

- 参数：
    - dim : `i32`
- 返回值类型：`Result<Vec<VillageSummary>>`

### `World::village_details` {#World.village_details}

```rust
pub fn village_details(&self, dim: i32, uuid: &str) -> Result<Option<VillageDetails>>
```

读取村民、兴趣点绑定和袭击边界。村庄已消失时返回 `Ok(None)`。

- 参数：
    - dim : `i32`
    - uuid : `&str`
- 返回值类型：`Result<Option<VillageDetails>>`

### `World::portal_records` {#World.portal_records}

```rust
pub fn portal_records(&self) -> Result<Vec<PortalRecord>>
```

列出传送门管理器中各维度的现有记录。

- 返回值类型：`Result<Vec<PortalRecord>>`

### `World::place` {#World.place}

```rust
pub fn place(&self, dim: i32, what: &Placement<'_>) -> Result<Placed>
```

把存下来的一块区域按保存时的样子放下，并在它稳定之前一直保持那个样子。

放置方块时会执行方块自己的代码，它可能改掉刚写进去的内容，例如红石粉放下去是灭的。宿主随后逐格改正，把红石的内部状态恢复成保存时的，并让客户端同时收到方块和它的方块实体数据。在 `hold_ticks` 期间，区域内的任何改动都会被拒绝，玩家的也一样，里面的实体保持不动。

# 错误
维度没准备好、有区块没加载、有不认识的方块，或者区域太大、超出高度限制时返回错误。原因写在日志里，此时什么都没有写入。

- 参数：
    - dim : `i32`
    - what : `&Placement<'_>`
- 返回值类型：`Result<Placed>`

### `World::redstone_snapshot` {#World.redstone_snapshot}

```rust
pub fn redstone_snapshot(&self, dim: i32, bounds: Bounds) -> Result<Vec<u8>>
```

读取一块区域里红石记着、而方块状态看不出来的内容：延迟队列、烧毁计数、脉冲、信号强度，以及还没执行的计划刻。

要和方块在同一刻读取。返回的字节原样保存，放置同一块区域的副本时交给 [`World::place`](world.md#World.place)，放在哪里都可以。

# 错误
维度没准备好、有区块没加载，或者区域超过 [`MAX_PLACE_CELLS`](world.md#MAX_PLACE_CELLS) 格时返回错误。

- 参数：
    - dim : `i32`
    - bounds : `Bounds`
- 返回值类型：`Result<Vec<u8>>`

### `World::set_global_spawn_cap` {#World.set_global_spawn_cap}

```rust
pub fn set_global_spawn_cap(&self, cap: Option<u32>) -> Result<()>
```

覆盖全局自然刷怪限额。传入 `None` 或卸载持有该设置的模组可恢复原版行为。

- 参数：
    - cap : `Option<u32>`
- 返回值类型：`Result<()>`

### `World::set_native_spawn_profile` {#World.set_native_spawn_profile}

```rust
pub fn set_native_spawn_profile(&self, dim: i32, profile_snbt: &str) -> Result<()>
```

为指定维度设置原生自然刷怪候选列表。配置只引用 Bedrock 群系刷怪表中已有的实体标识符：行为包里的生成规则仍由引擎执行。亮度、高度、流体、方块、距离、难度、世界年龄、放置、碰撞、密度、群体数量、上限和生成事件都不需要每次跨 Rust ABI。可选的 `rules` 对亮度、高度及地表或流体类别再加一层筛选。

传空字符串移除本插件的配置；传 `{entries:[]}` 会禁止此维度的自然候选。实体必须在行为包中有原生刷怪规则；这个接口不会在 Rust 中构造 `MobSpawnRules`。

- 参数：
    - dim : `i32`
    - profile_snbt : `&str`
- 返回值类型：`Result<()>`

### `World::spawn_natural_mob` {#World.spawn_natural_mob}

```rust
pub fn spawn_natural_mob(
        &self,
        dim: i32,
        type_name: &str,
        floor: PositionI32,
    ) -> Result<crate::game::entity::Entity>
```

在已加载的地面上方自然生成指定种类的一只生物。引擎按刷怪类别决定落点：陆生生物向方块中心偏移，水生类别位于块角。

- 参数：
    - dim : `i32`
    - type_name : `&str`
    - floor : `PositionI32`
- 返回值类型：`Result<crate::game::entity::Entity>`

### `World::spawn_cluster` {#World.spawn_cluster}

```rust
pub fn spawn_cluster(
        &self,
        dim: i32,
        pos: PositionI32,
        global_cap: u32,
    ) -> Result<Vec<String>>
```

在指定地面或空气方块下方尝试自然生成一群生物。空列表表示没有生物通过刷怪规则。`global_cap` 是调用方配置的种群上限，原版为 200。

- 参数：
    - dim : `i32`
    - pos : `PositionI32`
    - global_cap : `u32`
- 返回值类型：`Result<Vec<String>>`

### `World::spawn_density` {#World.spawn_density}

```rust
pub fn spawn_density(&self, dim: i32, cx: i32, cz: i32) -> Result<SpawnDensity>
```

刷新并读取已加载区块周围的地表、地下两个刷怪池。

- 参数：
    - dim : `i32`
    - cx : `i32`
    - cz : `i32`
- 返回值类型：`Result<SpawnDensity>`

### `World::spawn_conditions` {#World.spawn_conditions}

```rust
pub fn spawn_conditions(&self, dim: i32, pos: PositionI32) -> Result<Option<SpawnConditions>>
```

在地面方块评估自然刷怪规则。如果该位置不是刷怪地面，返回 `None`。

- 参数：
    - dim : `i32`
    - pos : `PositionI32`
- 返回值类型：`Result<Option<SpawnConditions>>`

### `World::override_spawn_caps` {#World.override_spawn_caps}

```rust
pub fn override_spawn_caps(
        &self,
        dim: i32,
        surface: bool,
        limits: [Option<f32>; 7],
    ) -> Result<()>
```

覆盖指定的刷怪分类上限，尚未初始化的维度同样生效。None 保留该分类原值；移除全部覆盖或卸载模组会还原该刷怪池。

- 参数：
    - dim : `i32`
    - surface : `bool`
    - limits : `[Option<f32>; 7]`
- 返回值类型：`Result<()>`

### `World::set_spawn_density_caps` {#World.set_spawn_density_caps}

```rust
pub fn set_spawn_density_caps(&self, dim: i32, surface: bool, caps: [f32; 7]) -> Result<()>
```

替换一个维度中某一刷怪池的七项分类上限。可先通过 `spawn_density` 读取原值。

- 参数：
    - dim : `i32`
    - surface : `bool`
    - caps : `[f32; 7]`
- 返回值类型：`Result<()>`

## `IndexedScan` {#IndexedScan}

```rust
pub struct IndexedScan {
    /// Each distinct block state present in the region, stored once.
    pub palette: Vec<PaletteEntry>,
    /// One entry per scanned cell, referring to `palette` by index.
    pub cells: Vec<BlockCell>,
}
```

一次 [`World::scan_indexed`](world.md#World.scan_indexed) 的结果：每种不同的方块状态一份，每个位置一个小格子。一百万格石头的区域，在这里只有一对 `String`，在 [`Scan`](world.md#Scan) 里则有两百万个。

- 实现的 trait：`Debug`、`Clone`、`Default`

### `IndexedScan::block_of` {#IndexedScan.block_of}

```rust
pub fn block_of(&self, cell: &BlockCell) -> Option<&PaletteEntry>
```

一个格子对应的调色板条目。

- 参数：
    - cell : `&BlockCell`
- 返回值类型：`Option<&PaletteEntry>`

### `IndexedScan::palette_specs` {#IndexedScan.palette_specs}

```rust
pub fn palette_specs(&self) -> Vec<&str>
```

把调色板转成方块描述，也就是 [`World::set_blocks`](world.md#World.set_blocks) 接收的形状。

- 返回值类型：`Vec<&str>`

### `IndexedScan::non_air_count` {#IndexedScan.non_air_count}

```rust
pub fn non_air_count(&self) -> usize
```

按方块调色板名称统计扫描范围内非空气方块的格数。

- 返回值类型：`usize`

## `Scan` {#Scan}

```rust
pub struct Scan {
    /// Blocks found in the scanned region.
    pub blocks: Vec<BlockInfo>,
    /// Actors found in the scanned region.
    pub entities: Vec<EntityInfo>,
}
```

一次扫描的结果。

- 实现的 trait：`Debug`、`Clone`、`Default`、`PartialEq`

### `Scan::block_map` {#Scan.block_map}

```rust
pub fn block_map(&self) -> std::collections::HashMap<PositionI32, &BlockInfo>
```

按坐标索引方块。

每次调用都会重建一张表，所以不该放在循环里，那样是 O(n^2)。要反复查询，就保存返回的值。ABI 不保证输出回调的遍历顺序，所以不能从下标推算位置。

- 返回值类型：`std::collections::HashMap<PositionI32, &BlockInfo>`

### `Scan::non_air_count` {#Scan.non_air_count}

```rust
pub fn non_air_count(&self) -> usize
```

统计扫描范围内非空气方块的数量。

- 返回值类型：`usize`

### `Scan::entity_count` {#Scan.entity_count}

```rust
pub fn entity_count(&self) -> usize
```

有多少实体落在这片区域里。

- 返回值类型：`usize`

## `DecorationWatch` {#DecorationWatch}

```rust
pub struct DecorationWatch(/* private */);
```

为当前模组持续收集区块装饰数据，直到句柄释放。请在服务器线程定期取走结果。

- 实现的 trait：`Drop`

### `DecorationWatch::start` {#DecorationWatch.start}

```rust
pub fn start() -> Result<Self>
```

开始独立收集。每个模组同一时间可持有一个收集流。

- 返回值类型：`Result<Self>`

### `DecorationWatch::start_lossless` {#DecorationWatch.start_lossless}

```rust
pub fn start_lossless() -> Result<Self>
```

保留所有已完成的装饰批次，包括集中生成的大量区块，直到调用 `Self::take` 或释放监听。可在服务端线程每刻取走一次，释放未读取批次占用的内存。

- 返回值类型：`Result<Self>`

### `DecorationWatch::take` {#DecorationWatch.take}

```rust
pub fn take(&self) -> Result<Vec<Decoration>>
```

取走上次读取以来已完成的装饰批次；处理结果时世界仍可继续生成。通过 `Self::start` 创建的监听积压超过 4096 个未读批次时会报错并重置窗口。`Self::start_lossless` 会保留全部批次。

- 返回值类型：`Result<Vec<Decoration>>`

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

扫描时落在区域里的一个实体。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`

## `PaletteEntry` {#PaletteEntry}

```rust
pub struct PaletteEntry {
    /// Namespaced block identifier for this palette entry.
    pub name: String,
    /// The full block serialization, name + states + version, as SNBT.
    pub snbt: String,
}
```

[`World::scan_indexed`](world.md#World.scan_indexed) 遇到的一种不同的方块状态。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`

## `BlockCell` {#BlockCell}

```rust
pub struct BlockCell {
    /// World block coordinate represented by this cell.
    pub pos: PositionI32,
    /// Index into the palette associated with this scan or write.
    pub index: u32,
}
```

[`World::scan_indexed`](world.md#World.scan_indexed) 或 [`World::set_blocks`](world.md#World.set_blocks) 的一格：一个位置，加上随它一起传递的调色板里的索引。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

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

一个村庄。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`From`

## `StructureInfo` {#StructureInfo}

```rust
pub struct StructureInfo {
    /// Namespaced structure kind, such as a stronghold or monument.
    pub kind: String,
    /// Bounding box occupied by the structure.
    pub bounds: Bounds,
}
```

一个硬编码生成区：要塞、女巫小屋、海底神殿或掠夺者前哨站。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`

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

一条游戏规则的值。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`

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

睡眠状态，取自 `level_get_sleep_status`。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`Default`、`PartialEq`、`Eq`

## `Box3D` {#Box3D}

```rust
pub type Box3D = (PositionI32, PositionI32);
```

以整格表示的长方体，写作 `(min, max)`。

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

一次装饰过程中按执行顺序记录的地物放置输入。

- 实现的 trait：`Debug`、`Clone`、`Deserialize`

## `OreSample` {#OreSample}

```rust
pub struct OreSample {
    /// Predicted block position in world coordinates.
    pub pos: PositionI32,
    /// Whether the position shifted by the origin-to-candidate chunk delta is solid inside the origin chunk.
    pub neighbor_test_solid: bool,
}
```

散布矿石地物随机游走访问的一个位置。

- 实现的 trait：`Debug`、`Clone`、`Deserialize`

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

一次已完成的生成器调用。同一区块可能有多批记录。

- 实现的 trait：`Debug`、`Clone`、`Deserialize`

## `ChunkHold` {#ChunkHold}

```rust
pub struct ChunkHold {
    // private fields
}
```

这个值存在期间，其中的区块一直保持加载并计算。

丢弃它，区块就按没有它时那样卸载；模组卸载时也一样。这件事不会随世界存档。只能在服务器线程使用，丢弃也一样。

- 实现的 trait：`Debug`、`Drop`

## `RegionHold` {#RegionHold}

```rust
pub struct RegionHold {
    // private fields
}
```

这个值存在期间，其中的方块区域不会有任何更新。

丢弃它之后，里面的一切从停住的地方继续；卸载模组或关闭世界也会解除。可以在任何线程上丢弃。

- 实现的 trait：`Debug`、`Drop`

## `TickQueue` {#TickQueue}

```rust
pub enum TickQueue {
        /// Block updates explicitly scheduled for a later tick.
        Scheduled,
        /// Updates stored in the chunk's random tick queue.
        Random,
}
```

每个已加载区块独立维护的两种方块刻队列。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`、`Eq`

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

一个待处理的条目。引擎已标记待移除的条目也会返回。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Deserialize`

## `ChunkStructures` {#ChunkStructures}

```rust
pub struct ChunkStructures {
    /// Individual hardcoded structure spawning positions.
    pub spawn_positions: Vec<PositionI32>,
    /// Structure-piece boxes from this chunk's component registry, with inclusive endpoints.
    pub pieces: Vec<Bounds>,
}
```

保存在已加载区块内的结构元数据。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Deserialize`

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

引擎红石电路图中指向此元件的一条连接。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Deserialize`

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

一个位置的实时红石元件状态，包括用于传播信号的连接。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Deserialize`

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

已加载村庄的摘要，保留引擎坐标的小数部分。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`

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

村庄四张角色表之一中的住民条目。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Deserialize`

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

已认领或未认领的兴趣点。由多个实体共享的兴趣点可能出现多次。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Deserialize`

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

按需读取的单个村庄详情。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Deserialize`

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

传送门管理器维护的一条记录。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Deserialize`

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

交给 [`World::place`](world.md#World.place) 的一块存下来的区域。

格子的顺序和基岩版结构文件相同：从保存时的最低角算起，下标是 `(x * size.1 + y) * size.2 + z`。

- 实现的 trait：`Clone`、`Copy`、`Debug`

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

[`World::place`](world.md#World.place) 做了什么。

- 实现的 trait：`Clone`、`Debug`、`Default`、`PartialEq`、`Eq`、`Deserialize`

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

地表或地下刷怪池的一组计数。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Deserialize`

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

针对一个已加载区块刷新的刷怪密度计数。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Deserialize`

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

一条通过环境检查的生物群系刷怪规则。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Deserialize`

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

在指定刷怪地面上评估的条件。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Deserialize`

## 常量 {#constants}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="MAX_FILL_VOLUME"></span>`MAX_FILL_VOLUME` | `32_768` | 一条 `/fill` 命令的体积上限，[`split_box`](world.md#fn.split_box) 按它切分。 超出时整条命令失败：不是少填几格，而是一格都不填。[`World::fill_region`](world.md#World.fill_region) 一次最多接受 2^24 格。 |
| <span id="MAX_PLACE_CELLS"></span>`MAX_PLACE_CELLS` | `1 << 20` | 一次 [`World::place`](world.md#World.place) 或 [`World::redstone_snapshot`](world.md#World.redstone_snapshot) 最多处理的格数。 |
| <span id="MAX_HOLD_TICKS"></span>`MAX_HOLD_TICKS` | `1200` | 放置之后最多能保持多久，单位是游戏刻。 |
