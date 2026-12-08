# 世界

??? note "abi.h 里的分节说明"

    **追加（`Appended`）**

    **§A 世界的读写与时钟（`§A world read/write & clock`）**

    **§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）**

    **§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）**

    **关卡：生物群系、出生点、保存、天气、寻路、睡眠（专用函数）（`Level: biome, spawn, save, weather, path, sleep (dedicated fns)`）**

    **同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）**

    追加了五个槽位，没有改动 `PIER_ABI_VERSION`：单纯的追加不算版本变化，`struct_size` 才是准确的关卡。

    两个方向都成立。新加载器运行旧模组：旧表是新表逐字节相同的前缀，模组够不着这五个槽位，照常工作。新模组配旧加载器：SDK 运行时初始化时比较 `struct_size`，发现加载器的表比它编译时用的短，于是拒绝加载。这是正确的结果，因为在没有 `lane_publish` 的加载器上读那个单元会越界。

    简单地说：版本号记录「语义变了」，`struct_size` 记录「表变长了」。这次改动只属于后者。

    见上面 `PierLaneDesc` 处的长注释。一句话概括：服务是跨语言的 (名字, JSON) -> JSON 通道；快速通道直接调用函数表，只在两边由同一个工具链构建时成立；指纹对不上时一个指针都不交出，使用方退回到服务通道。

    只能在服务器线程调用。

    **追加的槽位。只加在末尾，由 `struct_size` 把关（`Appended slots. Added at the tail only, guarded by struct_size.`）**

    移除实体和治疗实体已经由 `actor_action` 的 `AACT_DESPAWN` 和 `AACT_HEAL` 提供。再单独加一个槽位就是同一件事做两遍，两份实现时间一长就会出现差异。

    列出实体已经有 `list_actors`（一个维度里的全部实体，带类型名）；配合 `actor_get_num` 读取坐标，就能筛出一个长方体里的实体。再加一个 `actors_in_box` 槽位也是同一件事做两遍，两份实现时间一长就会出现差异。

    **追加：液体层（含水方块）（`Appended: the liquid layer (waterlogged blocks).`）**

    基岩版的含水用的是同一格里的第二个方块，没有对应的方块状态：主层放楼梯、栅栏或珊瑚，液体层放水。`get_block` 和 `set_block` 只看得到主层，所以复制、粘贴含水楼梯会丢掉所有的水：主层完全正确，另一层没了。

    这两个槽位用来读写液体层。空的液体层读出来是 `"minecraft:air"`。

    **追加：批量读写方块（`Appended: bulk block reads and writes`）**

    **世界状态读取。只能在服务端线程调用。（`World state readers. Server thread only.`）**

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    在服务器线程读取世界快照。成功时回调一次，返回一个 UTF-8 JSON 值；世界或区块不可用、参数无效或回调为空时返回假。区块查询不会触发加载，快照独立于后续世界变化。

## 槽位 {#slots}

### `spawn_particle` {#spawn_particle}

```c
bool (*spawn_particle)(int32_t dimension, PierStr effect_name, double x, double y, double z);
```

在一个世界坐标上生成粒子效果，可以用来逐条边地勾出选区的轮廓。只能在服务器线程调用。世界或维度还没就绪时返回 false。

- `dimension`：0 为主世界，1 为下界，2 为末地。
- `effect_name`：例如 `"minecraft:basic_flame_particle"` 或 `"minecraft:redstone_wire_dust_particle"`。

- 调用形式：`api->spawn_particle(dimension, effect_name, x, y, z)`
- 参数：
    - dimension : `int32_t`
    - effect_name : `PierStr`
    - x : `double`
    - y : `double`
    - z : `double`
- 返回值类型：`bool`
- 所在分节：追加（`Appended`）
- 表内序号：第 13 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::spawn_particle`](../rust/world.md#World.spawn_particle)
    - Go：[`SpawnParticle`](../go/world.md#SpawnParticle)、[`Raw.SpawnParticle`](../go/raw.md#Raw.SpawnParticle)
    - Zig：[`world.spawnParticle`](../zig/world.md#world.spawnParticle)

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

扫描一个长方体区域，两个角都包含在内，顺序不限。长方体里的每一格调用一次 `blocks_sink`，传入方块名和完整的 SNBT；位置落在长方体里的每个实体调用一次 `entities_sink`，传入它所在的格子和它的 SNBT。两个回调都在这次调用里同步执行，调用结束后什么都不保留。只能在服务器线程调用。世界或维度还没就绪时返回 false。

- 调用形式：`api->scan_region(dimension, x1, y1, z1, x2, y2, z2, ctx, blocks_sink, entities_sink)`
- 参数：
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
- 返回值类型：`bool`
- 所在分节：追加（`Appended`）
- 表内序号：第 15 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::scan`](../rust/world.md#World.scan)、[`World::scan_with`](../rust/world.md#World.scan_with)
    - Go：[`ScanRegion`](../go/world.md#ScanRegion)
    - Zig：[`world.scan`](../zig/world.md#world.scan)

### `get_block` {#get_block}

```c
bool (*get_block)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierBlockSink sink);
```

读取一个方块：输出回调被调用一次，传入 (x,y,z, 类型名, 完整的 SNBT)。

- 调用形式：`api->get_block(dim, x, y, z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierBlockSink`
- 返回值类型：`bool`
- 所在分节：§A 世界的读写与时钟（`§A world read/write & clock`）
- 表内序号：第 16 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Block::read`](../rust/block.md#Block.read)
    - Go：[`GetBlock`](../go/world.md#GetBlock)、[`BlockAt.Info`](../go/block.md#BlockAt.Info)
    - Zig：[`world.getBlock`](../zig/world.md#world.getBlock)

### `set_block` {#set_block}

```c
bool (*set_block)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr block_spec);
```

原生放置方块（`BlockSource::setBlock`，默认的更新标志）。`block_spec` 可以是 `"minecraft:stone"` 或 `"stone"`（使用默认状态），也可以是完整的 `{name,states,...}` SNBT。名字认不出来时调用失败，不会放一个占位方块。

- 调用形式：`api->set_block(dim, x, y, z, block_spec)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - block_spec : `PierStr`
- 返回值类型：`bool`
- 所在分节：§A 世界的读写与时钟（`§A world read/write & clock`）
- 表内序号：第 17 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Block::set`](../rust/block.md#Block.set)
    - Go：[`BlockAt.Set`](../go/block.md#BlockAt.Set)、[`Raw.SetBlock`](../go/raw.md#Raw.SetBlock)
    - Zig：[`world.setBlock`](../zig/world.md#world.setBlock)

### `get_time` {#get_time}

```c
bool (*get_time)(int64_t* out);
```

世界时间（`Level::getTime`）。

- 调用形式：`api->get_time(out)`
- 参数：
    - out : `int64_t*`
- 返回值类型：`bool`
- 所在分节：§A 世界的读写与时钟（`§A world read/write & clock`）
- 表内序号：第 18 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::time`](../rust/world.md#World.time)
    - Go：[`Time`](../go/world.md#Time)、[`Raw.GetTime`](../go/raw.md#Raw.GetTime)
    - Zig：[`world.time`](../zig/world.md#world.time)

### `set_time` {#set_time}

```c
bool (*set_time)(int64_t t);
```

原生设置世界时间（`Level::setTime`）。

- 调用形式：`api->set_time(t)`
- 参数：
    - t : `int64_t`
- 返回值类型：`bool`
- 所在分节：§A 世界的读写与时钟（`§A world read/write & clock`）
- 表内序号：第 19 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::set_time`](../rust/world.md#World.set_time)
    - Go：[`SetTime`](../go/world.md#SetTime)、[`Raw.SetTime`](../go/raw.md#Raw.SetTime)
    - Zig：[`world.setTime`](../zig/world.md#world.setTime)

### `set_weather` {#set_weather}

```c
bool (*set_weather)(int32_t weather);
```

0=晴，1=雨，2=雷雨，原生调用（`Level::updateWeather`）。

- 调用形式：`api->set_weather(weather)`
- 参数：
    - weather : `int32_t`
- 返回值类型：`bool`
- 所在分节：§A 世界的读写与时钟（`§A world read/write & clock`）
- 表内序号：第 20 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::set_weather`](../rust/world.md#World.set_weather)
    - Go：[`SetWeather`](../go/world.md#SetWeather)、[`Raw.SetWeather`](../go/raw.md#Raw.SetWeather)
    - Zig：[`world.setWeather`](../zig/world.md#world.setWeather)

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

调用 `Level::explode`。`source` 可以为 0，表示没有来源实体。

- 调用形式：`api->explode(dim, x, y, z, radius, max_resistance, source, fire, breaks_blocks, allow_underwater)`
- 参数：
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
- 返回值类型：`bool`
- 所在分节：§C 实体（玩家也可以经 `player_resolve` 解析到这里）（`§C actors (players resolve here too, via player_resolve)`）
- 表内序号：第 38 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::explode`](../rust/world.md#World.explode)
    - Go：[`Explode`](../go/world.md#Explode)、[`Raw.Explode`](../go/raw.md#Raw.Explode)
    - Zig：[`world.explode`](../zig/world.md#world.explode)

### `get_difficulty` {#get_difficulty}

```c
bool (*get_difficulty)(int32_t* out);
```

!!! note "分组说明"

    服务器和世界级别的设置。

取自 `Level::getDifficulty`

- 调用形式：`api->get_difficulty(out)`
- 参数：
    - out : `int32_t*`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 72 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::difficulty`](../rust/world.md#World.difficulty)
    - Go：[`Difficulty`](../go/world.md#Difficulty)、[`Raw.GetDifficulty`](../go/raw.md#Raw.GetDifficulty)
    - Zig：[`world.difficulty`](../zig/world.md#world.difficulty)

### `set_difficulty` {#set_difficulty}

```c
bool (*set_difficulty)(int32_t d);
```

!!! note "分组说明"

    服务器和世界级别的设置。

原生调用 `Level::setDifficulty`

- 调用形式：`api->set_difficulty(d)`
- 参数：
    - d : `int32_t`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 73 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::set_difficulty`](../rust/world.md#World.set_difficulty)
    - Go：[`SetDifficulty`](../go/world.md#SetDifficulty)、[`Raw.SetDifficulty`](../go/raw.md#Raw.SetDifficulty)
    - Zig：[`world.setDifficulty`](../zig/world.md#world.setDifficulty)

### `get_seed` {#get_seed}

```c
bool (*get_seed)(int64_t* out);
```

!!! note "分组说明"

    服务器和世界级别的设置。

取自 `Level::getLevelSeed64`

- 调用形式：`api->get_seed(out)`
- 参数：
    - out : `int64_t*`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 74 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::seed`](../rust/world.md#World.seed)
    - Go：[`Seed`](../go/world.md#Seed)、[`Raw.GetSeed`](../go/raw.md#Raw.GetSeed)
    - Zig：[`world.seed`](../zig/world.md#world.seed)

### `game_rule_get` {#game_rule_get}

```c
bool (*game_rule_get)(PierStr name, void* ctx, PierStrSink sink);
```

!!! note "分组说明"

    服务器和世界级别的设置。

输出回调收到 SNBT `{type:"bool"|"int"|"float", value:…}`；规则不存在时返回 false。

- 调用形式：`api->game_rule_get(name, ctx, sink)`
- 参数：
    - name : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 75 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::game_rule`](../rust/world.md#World.game_rule)
    - Go：[`GameRule`](../go/world.md#GameRule)、[`Raw.GameRuleGet`](../go/raw.md#Raw.GameRuleGet)
    - Zig：[`world.gameRule`](../zig/world.md#world.gameRule)

### `game_rule_set` {#game_rule_set}

```c
bool (*game_rule_set)(PierStr name, PierStr value);
```

!!! note "分组说明"

    服务器和世界级别的设置。

等同于 `/gamerule`

- 调用形式：`api->game_rule_set(name, value)`
- 参数：
    - name : `PierStr`
    - value : `PierStr`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 76 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::set_game_rule`](../rust/world.md#World.set_game_rule)
    - Go：[`SetGameRule`](../go/world.md#SetGameRule)、[`Raw.GameRuleSet`](../go/raw.md#Raw.GameRuleSet)
    - Zig：[`world.setGameRule`](../zig/world.md#world.setGameRule)

### `spawn_particle_for` {#spawn_particle_for}

```c
bool (*spawn_particle_for)(
    PierPlayerSel sel, int32_t dimension, PierStr effect_name, double x, double y, double z);
```

!!! note "分组说明"

    只给一名玩家发送粒子包（追加的槽位，受 `struct_size` 约束）。`SpawnParticleEffectPacket` **只**发给解析出来的那名玩家（`Player::sendNetworkPacket`）；`Level::spawnParticleEffect` 会向整个维度广播，这里其他客户端收不到这个包。`dimension` 是包里带的原版维度 id，传坐标所在的维度，通常就是这名玩家所在的维度，因为客户端不渲染别的维度的粒子。玩家不在线或解析不到时返回 false。

- 调用形式：`api->spawn_particle_for(sel, dimension, effect_name, x, y, z)`
- 参数：
    - sel : `PierPlayerSel`
    - dimension : `int32_t`
    - effect_name : `PierStr`
    - x : `double`
    - y : `double`
    - z : `double`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 78 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Player::spawn_particle`](../rust/player.md#Player.spawn_particle)
    - Go：[`Player.ShowParticle`](../go/player.md#Player.ShowParticle)、[`Raw.SpawnParticleFor`](../go/raw.md#Raw.SpawnParticleFor)
    - Zig：[`world.spawnParticleFor`](../zig/world.md#world.spawnParticleFor)

### `villages` {#villages}

```c
void (*villages)(int32_t dimension, void* ctx, PierStrSink snbt_sink);
```

!!! note "分组说明"

    只读的世界数据查询（追加的槽位，受 `struct_size` 约束）。两个槽位都通过输出回调逐个给出结果，每个结果一个 SNBT 对象；只观察，不做修改。只能在服务器线程调用。

列出一个维度里的村庄。每一项是 `{uuid, center:[x,y,z], bounds:{min,max}, poi_count}`。

- 调用形式：`api->villages(dimension, ctx, snbt_sink)`
- 参数：
    - dimension : `int32_t`
    - ctx : `void*`
    - snbt_sink : `PierStrSink`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 89 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::try_villages`](../rust/world.md#World.try_villages)、[`World::villages`](../rust/world.md#World.villages)、[`World::village_summaries`](../rust/world.md#World.village_summaries)
    - Go：[`Villages`](../go/world.md#Villages)、[`Raw.Villages`](../go/raw.md#Raw.Villages)
    - Zig：[`world.villages`](../zig/world.md#world.villages)

### `structures_near` {#structures_near}

```c
void (*structures_near)(
    int32_t dimension, int32_t x, int32_t y, int32_t z, int32_t radius, void* ctx,
    PierStrSink snbt_sink);
```

!!! note "分组说明"

    只读的世界数据查询（追加的槽位，受 `struct_size` 约束）。两个槽位都通过输出回调逐个给出结果，每个结果一个 SNBT 对象；只观察，不做修改。只能在服务器线程调用。

以 (x,y,z) 为中心的一个半径内，所在区块与之相交的硬编码生成区：下界要塞、女巫小屋、海底神殿、掠夺者前哨站。每一项是 `{type, bounds:{min,max}}`。只检查**已加载**的区块，这个只读查询从不强制加载区块。

- 调用形式：`api->structures_near(dimension, x, y, z, radius, ctx, snbt_sink)`
- 参数：
    - dimension : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - radius : `int32_t`
    - ctx : `void*`
    - snbt_sink : `PierStrSink`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 90 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::try_structures_near`](../rust/world.md#World.try_structures_near)、[`World::structures_near`](../rust/world.md#World.structures_near)
    - Go：[`StructuresNear`](../go/world.md#StructuresNear)、[`Raw.StructuresNear`](../go/raw.md#Raw.StructuresNear)
    - Zig：[`world.structuresNear`](../zig/world.md#world.structuresNear)

### `level_get_biome` {#level_get_biome}

```c
bool (*level_get_biome)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

- 调用形式：`api->level_get_biome(dim, x, y, z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：关卡：生物群系、出生点、保存、天气、寻路、睡眠（专用函数）（`Level: biome, spawn, save, weather, path, sleep (dedicated fns)`）
- 表内序号：第 129 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::biome`](../rust/world.md#World.biome)
    - Go：[`BlockAt.Biome`](../go/block.md#BlockAt.Biome)、[`Raw.LevelGetBiome`](../go/raw.md#Raw.LevelGetBiome)
    - Zig：[`world.biome`](../zig/world.md#world.biome)

### `level_get_default_spawn` {#level_get_default_spawn}

```c
bool (*level_get_default_spawn)(int32_t* x, int32_t* y, int32_t* z);
```

- 调用形式：`api->level_get_default_spawn(x, y, z)`
- 参数：
    - x : `int32_t*`
    - y : `int32_t*`
    - z : `int32_t*`
- 返回值类型：`bool`
- 所在分节：关卡：生物群系、出生点、保存、天气、寻路、睡眠（专用函数）（`Level: biome, spawn, save, weather, path, sleep (dedicated fns)`）
- 表内序号：第 130 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::default_spawn`](../rust/world.md#World.default_spawn)
    - Go：[`DefaultSpawn`](../go/world.md#DefaultSpawn)、[`Raw.LevelGetDefaultSpawn`](../go/raw.md#Raw.LevelGetDefaultSpawn)
    - Zig：[`world.defaultSpawn`](../zig/world.md#world.defaultSpawn)

### `level_set_default_spawn` {#level_set_default_spawn}

```c
bool (*level_set_default_spawn)(int32_t x, int32_t y, int32_t z);
```

- 调用形式：`api->level_set_default_spawn(x, y, z)`
- 参数：
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
- 返回值类型：`bool`
- 所在分节：关卡：生物群系、出生点、保存、天气、寻路、睡眠（专用函数）（`Level: biome, spawn, save, weather, path, sleep (dedicated fns)`）
- 表内序号：第 131 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::set_default_spawn`](../rust/world.md#World.set_default_spawn)
    - Go：[`SetDefaultSpawn`](../go/world.md#SetDefaultSpawn)、[`Raw.LevelSetDefaultSpawn`](../go/raw.md#Raw.LevelSetDefaultSpawn)
    - Zig：[`world.setDefaultSpawn`](../zig/world.md#world.setDefaultSpawn)

### `level_save` {#level_save}

```c
bool (*level_save)(void);
```

- 调用形式：`api->level_save()`
- 返回值类型：`bool`
- 所在分节：关卡：生物群系、出生点、保存、天气、寻路、睡眠（专用函数）（`Level: biome, spawn, save, weather, path, sleep (dedicated fns)`）
- 表内序号：第 132 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::save`](../rust/world.md#World.save)
    - Go：[`SaveLevel`](../go/world.md#SaveLevel)、[`Raw.LevelSave`](../go/raw.md#Raw.LevelSave)
    - Zig：[`world.save`](../zig/world.md#world.save)

### `level_get_sleep_status` {#level_get_sleep_status}

```c
bool (*level_get_sleep_status)(void* ctx, PierStrSink sink);
```

SNBT `{sleeping, total_players, active_sleeping}`

- 调用形式：`api->level_get_sleep_status(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：关卡：生物群系、出生点、保存、天气、寻路、睡眠（专用函数）（`Level: biome, spawn, save, weather, path, sleep (dedicated fns)`）
- 表内序号：第 133 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::sleep_status`](../rust/world.md#World.sleep_status)
    - Go：[`LevelSleepStatus`](../go/world.md#LevelSleepStatus)、[`Raw.LevelGetSleepStatus`](../go/raw.md#Raw.LevelGetSleepStatus)
    - Zig：[`world.sleepStatus`](../zig/world.md#world.sleepStatus)

### `level_update_weather` {#level_update_weather}

```c
bool (*level_update_weather)(float rain_level, int32_t rain_time, float lightning_level, int32_t lightning_time);
```

- 调用形式：`api->level_update_weather(rain_level, rain_time, lightning_level, lightning_time)`
- 参数：
    - rain_level : `float`
    - rain_time : `int32_t`
    - lightning_level : `float`
    - lightning_time : `int32_t`
- 返回值类型：`bool`
- 所在分节：关卡：生物群系、出生点、保存、天气、寻路、睡眠（专用函数）（`Level: biome, spawn, save, weather, path, sleep (dedicated fns)`）
- 表内序号：第 134 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::update_weather`](../rust/world.md#World.update_weather)
    - Go：[`UpdateWeather`](../go/world.md#UpdateWeather)、[`Raw.LevelUpdateWeather`](../go/raw.md#Raw.LevelUpdateWeather)
    - Zig：[`world.updateWeather`](../zig/world.md#world.updateWeather)

### `level_find_path` {#level_find_path}

```c
bool (*level_find_path)(PierActorId id, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

预览路径，实体保持原位。返回的 SNBT 形如 `{nodes:[{x,y,z},…],reached:1b/0b}`。路径为空或未到达目标时 `reached` 为假。实体没有导航能力时，槽位返回 `false`。

- 调用形式：`api->level_find_path(id, x, y, z, ctx, sink)`
- 参数：
    - id : `PierActorId`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：关卡：生物群系、出生点、保存、天气、寻路、睡眠（专用函数）（`Level: biome, spawn, save, weather, path, sleep (dedicated fns)`）
- 表内序号：第 135 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::find_path`](../rust/world.md#World.find_path)
    - Go：[`FindPath`](../go/world.md#FindPath)、[`Raw.LevelFindPath`](../go/raw.md#Raw.LevelFindPath)
    - Zig：[`world.findPath`](../zig/world.md#world.findPath)

### `level_delete_chunk_keys` {#level_delete_chunk_keys}

```c
int32_t (*level_delete_chunk_keys)(int32_t dim, int32_t chunk_x, int32_t chunk_z);
```

删除指定维度中一个已卸载区块的存档键，返回删除的键数。区块没有存档键时返回 `0`，区块仍在内存中或存储不可用时返回 `-1`。

- 调用形式：`api->level_delete_chunk_keys(dim, chunk_x, chunk_z)`
- 参数：
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
- 返回值类型：`int32_t`
- 所在分节：同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）
- 表内序号：第 178 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::delete_chunk_keys`](../rust/world.md#World.delete_chunk_keys)
    - Go：[`DeleteChunkKeys`](../go/world.md#DeleteChunkKeys)、[`Raw.LevelDeleteChunkKeys`](../go/raw.md#Raw.LevelDeleteChunkKeys)
    - Zig：[`world.deleteChunkKeys`](../zig/world.md#world.deleteChunkKeys)

### `level_chunks_loaded` {#level_chunks_loaded}

```c
int32_t (*level_chunks_loaded)(int32_t dim, int32_t min_x, int32_t min_z, int32_t max_x, int32_t max_z);
```

覆盖 [min..max] 的区块当前是否都已加载到内存里。

这是 `level_delete_chunk_keys` 的配套槽位：删除存档键只对未加载的区块有效。已加载的区块活在内存里，卸载时会把删掉的键原样写回，而删除本身显示「成功」，还报告了一个正数的键数。没有这个槽位，调用方只能凭「附近没人」去猜，猜错了也不会有任何提示。

返回 1 表示全部已加载，0 表示至少有一个没加载，维度不可用时返回 -1。

纯追加：`PIER_ABI_VERSION` 不变，由 `struct_size` 把关。

- 调用形式：`api->level_chunks_loaded(dim, min_x, min_z, max_x, max_z)`
- 参数：
    - dim : `int32_t`
    - min_x : `int32_t`
    - min_z : `int32_t`
    - max_x : `int32_t`
    - max_z : `int32_t`
- 返回值类型：`int32_t`
- 所在分节：同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）
- 表内序号：第 179 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::chunks_loaded`](../rust/world.md#World.chunks_loaded)
    - Go：[`ChunksLoaded`](../go/world.md#ChunksLoaded)、[`Raw.LevelChunksLoaded`](../go/raw.md#Raw.LevelChunksLoaded)
    - Zig：[`world.chunksLoaded`](../zig/world.md#world.chunksLoaded)

### `level_chunk_keys` {#level_chunk_keys}

```c
int32_t (*level_chunk_keys)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);
```

逐项返回指定维度和区块的完整二进制存档键。键的数据只在当次回调中有效。返回已报告的键数，存储不可用时返回 `-1`。

- 调用形式：`api->level_chunk_keys(dim, chunk_x, chunk_z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`int32_t`
- 所在分节：同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）
- 表内序号：第 181 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::chunk_keys`](../rust/world.md#World.chunk_keys)
    - Go：[`ChunkKeys`](../go/world.md#ChunkKeys)、[`Raw.LevelChunkKeys`](../go/raw.md#Raw.LevelChunkKeys)
    - Zig：[`world.chunkKeys`](../zig/world.md#world.chunkKeys)

### `level_delete_key` {#level_delete_key}

```c
bool (*level_delete_key)(PierStr key);
```

原样删除一个区块类的键。

这是 `level_chunk_keys` 的配套槽位。键的内容不会被解读：传进来什么就删除什么。它安全也正是因为这一点，它不需要理解子区块的格式。

- 调用形式：`api->level_delete_key(key)`
- 参数：
    - key : `PierStr`
- 返回值类型：`bool`
- 所在分节：同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）
- 表内序号：第 182 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::delete_key`](../rust/world.md#World.delete_key)
    - Go：[`DeleteSaveKey`](../go/world.md#DeleteSaveKey)、[`Raw.LevelDeleteKey`](../go/raw.md#Raw.LevelDeleteKey)
    - Zig：[`world.deleteKey`](../zig/world.md#world.deleteKey)

### `level_set_biome` {#level_set_biome}

```c
int32_t (*level_set_biome)(int32_t dim,
                           int32_t minX, int32_t minZ,
                           int32_t maxX, int32_t maxZ,
                           PierStr biome);
```

设置一片区域的生物群系。

按整列设置，所以不接收 y：`setBiome3d` 按 y 设置，但基岩版按列存储生物群系。`biome` 是生物群系名，例如 `"minecraft:plains"`。

返回设置了多少列。返回 0 表示一列都没设置，原因可能是区块没有加载，也可能是名字认不出来。

- 调用形式：`api->level_set_biome(dim, minX, minZ, maxX, maxZ, biome)`
- 参数：
    - dim : `int32_t`
    - minX : `int32_t`
    - minZ : `int32_t`
    - maxX : `int32_t`
    - maxZ : `int32_t`
    - biome : `PierStr`
- 返回值类型：`int32_t`
- 所在分节：追加的槽位。只加在末尾，由 `struct_size` 把关（`Appended slots. Added at the tail only, guarded by struct_size.`）
- 表内序号：第 183 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::set_biome`](../rust/world.md#World.set_biome)
    - Go：[`SetBiome`](../go/world.md#SetBiome)、[`Raw.LevelSetBiome`](../go/raw.md#Raw.LevelSetBiome)
    - Zig：[`world.setBiome`](../zig/world.md#world.setBiome)

### `get_extra_block` {#get_extra_block}

```c
bool (*get_extra_block)(int32_t dim, int32_t x, int32_t y, int32_t z,
                        void* ctx, PierStrSink sink);
```

读取液体层。输出回调收到一个方块名，例如 `"minecraft:water"`；这一层为空时给出空气。

- 调用形式：`api->get_extra_block(dim, x, y, z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：追加：液体层（含水方块）（`Appended: the liquid layer (waterlogged blocks).`）
- 表内序号：第 184 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Block::extra`](../rust/block.md#Block.extra)
    - Go：[`BlockAt.ExtraBlock`](../go/block.md#BlockAt.ExtraBlock)、[`Raw.GetExtraBlock`](../go/raw.md#Raw.GetExtraBlock)
    - Zig：[`world.getExtraBlock`](../zig/world.md#world.getExtraBlock)

### `set_extra_block` {#set_extra_block}

```c
bool (*set_extra_block)(int32_t dim, int32_t x, int32_t y, int32_t z,
                        PierStr block_spec, int32_t update_flags);
```

写入液体层。`block_spec` 可以是单纯的方块名，也可以是完整的 SNBT；写入 `"minecraft:air"` 就是清空。`update_flags` 的含义和 `edit_set_block_nbt` 一样：第 1 位通知相邻方块，第 2 位同步给客户端。

- 调用形式：`api->set_extra_block(dim, x, y, z, block_spec, update_flags)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - block_spec : `PierStr`
    - update_flags : `int32_t`
- 返回值类型：`bool`
- 所在分节：追加：液体层（含水方块）（`Appended: the liquid layer (waterlogged blocks).`）
- 表内序号：第 185 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Block::set_extra`](../rust/block.md#Block.set_extra)
    - Go：[`BlockAt.SetExtraBlock`](../go/block.md#BlockAt.SetExtraBlock)、[`Raw.SetExtraBlock`](../go/raw.md#Raw.SetExtraBlock)
    - Zig：[`world.setExtraBlock`](../zig/world.md#world.setExtraBlock)

### `scan_region_indexed` {#scan_region_indexed}

```c
bool (*scan_region_indexed)(int32_t dimension, int32_t x1, int32_t y1, int32_t z1,
                            int32_t x2, int32_t y2, int32_t z2, void* ctx,
                            PierPaletteSink palette, PierCellSink cells);
```

和 `scan_region` 扫描方块的部分一样，但每种不同的方块状态只通过调色板回调序列化一次，每一格只报告一个索引。一百万格石头的区域只需要序列化一次 SNBT，不用一百万次。不包括实体；要实体请用 `scan_region`，方块回调传空。同样有 2^24 格的上限。只能在服务器线程调用。维度没有就绪或者区域太大时返回 false。

- 调用形式：`api->scan_region_indexed(dimension, x1, y1, z1, x2, y2, z2, ctx, palette, cells)`
- 参数：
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
- 返回值类型：`bool`
- 所在分节：追加：批量读写方块（`Appended: bulk block reads and writes`）
- 表内序号：第 189 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::scan_indexed`](../rust/world.md#World.scan_indexed)
    - Go：[`ScanRegionIndexed`](../go/world.md#ScanRegionIndexed)
    - Zig：[`world.scanIndexed`](../zig/world.md#world.scanIndexed)

### `world_get_num` {#world_get_num}

```c
bool (*world_get_num)(int32_t dim, int32_t prop, double* out);
```

把维度 `dim` 的一个 PIER_WPROP_* 值读入 *out。键未知、`out` 为空、维度不存在、或者 level 尚未就绪时返回 false，*out 保持不变。尚未构建的自定义维度会由这个调用构建，就像从它读取一个方块时会构建它一样。

- 调用形式：`api->world_get_num(dim, prop, out)`
- 参数：
    - dim : `int32_t`
    - prop : `int32_t`
    - out : `double*`
- 返回值类型：`bool`
- 所在分节：世界状态读取。只能在服务端线程调用。（`World state readers. Server thread only.`）
- 表内序号：第 218 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::weather_value`](../rust/world.md#World.weather_value)、[`World::rain_level`](../rust/world.md#World.rain_level)、[`World::target_rain_level`](../rust/world.md#World.target_rain_level)、[`World::lightning_level`](../rust/world.md#World.lightning_level)、[`World::target_lightning_level`](../rust/world.md#World.target_lightning_level)、[`World::fog_level`](../rust/world.md#World.fog_level) 等，共 7 个
    - Go：[`Raw.WorldGetNum`](../go/raw.md#Raw.WorldGetNum)
    - Zig：[`world.weatherValue`](../zig/world.md#world.weatherValue)、[`world.rainLevel`](../zig/world.md#world.rainLevel)、[`world.targetRainLevel`](../zig/world.md#world.targetRainLevel)、[`world.lightningLevel`](../zig/world.md#world.lightningLevel)、[`world.targetLightningLevel`](../zig/world.md#world.targetLightningLevel)、[`world.fogLevel`](../zig/world.md#world.fogLevel) 等，共 7 个

### `chunk_ticks` {#chunk_ticks}

```c
bool (*chunk_ticks)(int32_t dim, int32_t chunk_x, int32_t chunk_z, bool random, void* ctx, PierStrSink sink);
```

按堆中顺序读取已加载区块的计划刻或随机刻，包括待移除条目。每个 JSON 条目包含 pos、block、due、priority 和 removed。

- 调用形式：`api->chunk_ticks(dim, chunk_x, chunk_z, random, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - random : `bool`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 221 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::chunk_ticks`](../rust/world.md#World.chunk_ticks)
    - Go：[`Raw.ChunkTicks`](../go/raw.md#Raw.ChunkTicks)

### `chunk_structures` {#chunk_structures}

```c
bool (*chunk_structures)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);
```

读取已加载区块中的结构刷怪点和结构片段包围盒。JSON 字段为 spawn_positions 和 pieces；包围盒两端坐标均包含在内。

- 调用形式：`api->chunk_structures(dim, chunk_x, chunk_z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 222 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::chunk_structures`](../rust/world.md#World.chunk_structures)
    - Go：[`Raw.ChunkStructures`](../go/raw.md#Raw.ChunkStructures)

### `circuit_component` {#circuit_component}

```c
bool (*circuit_component)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

读取已加载方块的红石元件、标志、上游信号源和关联位置。没有元件时返回 JSON null。

- 调用形式：`api->circuit_component(dim, x, y, z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 223 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::circuit_component`](../rust/world.md#World.circuit_component)
    - Go：[`Raw.CircuitComponent`](../go/raw.md#Raw.CircuitComponent)

### `chunk_circuits` {#chunk_circuits}

```c
bool (*chunk_circuits)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);
```

已加载区块内活动红石元件的方块坐标。

- 调用形式：`api->chunk_circuits(dim, chunk_x, chunk_z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 224 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::chunk_circuits`](../rust/world.md#World.chunk_circuits)
    - Go：[`Raw.ChunkCircuits`](../go/raw.md#Raw.ChunkCircuits)

### `village_details` {#village_details}

```c
bool (*village_details)(int32_t dim, PierStr uuid, void* ctx, PierStrSink sink);
```

按 UUID 查询村庄；村庄已消失时返回 JSON null。结果含 raid_bounds、dwellers 及带认领者信息的 points_of_interest。

- 调用形式：`api->village_details(dim, uuid, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - uuid : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 225 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::village_details`](../rust/world.md#World.village_details)
    - Go：[`Raw.VillageDetails`](../go/raw.md#Raw.VillageDetails)

### `portal_records` {#portal_records}

```c
bool (*portal_records)(void* ctx, PierStrSink sink);
```

传送门管理器记录的数组，各项含 dimension、pos、span、x_step 和 z_step。

- 调用形式：`api->portal_records(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 226 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::portal_records`](../rust/world.md#World.portal_records)
    - Go：[`Raw.PortalRecords`](../go/raw.md#Raw.PortalRecords)

### `spawn_density` {#spawn_density}

```c
bool (*spawn_density)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);
```

刷新已加载区块周边的自然刷怪计数，回调一次返回含地表和地下计数及上限的 JSON 快照。

- 调用形式：`api->spawn_density(dim, chunk_x, chunk_z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 232 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::spawn_density`](../rust/world.md#World.spawn_density)
    - Go：[`Raw.SpawnDensity`](../go/raw.md#Raw.SpawnDensity)

### `spawn_conditions` {#spawn_conditions}

```c
bool (*spawn_conditions)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

在指定地面评估生物群系刷怪规则。该列没有匹配的刷怪地面时向回调传入 JSON null。

- 调用形式：`api->spawn_conditions(dim, x, y, z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 233 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::spawn_conditions`](../rust/world.md#World.spawn_conditions)
    - Go：[`Raw.SpawnConditions`](../go/raw.md#Raw.SpawnConditions)

### `spawn_set_density_caps` {#spawn_set_density_caps}

```c
bool (*spawn_set_density_caps)(int32_t dim, bool surface, const float* caps, size_t count);
```

替换一个维度中某一刷怪池的七项自然刷怪上限，保留浮点精度。若有模组持有该池的覆盖设置，拒绝写入。

- 调用形式：`api->spawn_set_density_caps(dim, surface, caps, count)`
- 参数：
    - dim : `int32_t`
    - surface : `bool`
    - caps : `const float*`
    - count : `size_t`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 234 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::set_spawn_density_caps`](../rust/world.md#World.set_spawn_density_caps)

### `draw_geometry` {#draw_geometry}

```c
uint64_t (*draw_geometry)(PierModHandle mod, int32_t dim, PierStr shapes);
```

用线、盒、箭头、圆柱或文字图元的 JSON 数组建组。零表示失败。图组归调用模组所有。

- 调用形式：`api->draw_geometry(mod, dim, shapes)`
- 参数：
    - mod : `PierModHandle`
    - dim : `int32_t`
    - shapes : `PierStr`
- 返回值类型：`uint64_t`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 235 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Drawing::new`](../rust/geometry.md#Drawing.new)
    - Go：[`Raw.DrawGeometry`](../go/raw.md#Raw.DrawGeometry)

### `remove_geometry` {#remove_geometry}

```c
bool (*remove_geometry)(PierModHandle mod, uint64_t id);
```

移除调用方持有的图组及全部图元。卸载模组时会清理剩余图组。

- 调用形式：`api->remove_geometry(mod, id)`
- 参数：
    - mod : `PierModHandle`
    - id : `uint64_t`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 236 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Drawing::remove`](../rust/geometry.md#Drawing.remove)
    - Go：[`Raw.RemoveGeometry`](../go/raw.md#Raw.RemoveGeometry)

### `decoration_watch` {#decoration_watch}

```c
bool (*decoration_watch)(PierModHandle mod, bool enable);
```

为当前模组开始或停止收集下界与末地的装饰批次。工作线程仅记录拥有独立生命周期的数据。停止时丢弃未读批次。

- 调用形式：`api->decoration_watch(mod, enable)`
- 参数：
    - mod : `PierModHandle`
    - enable : `bool`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 239 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`DecorationWatch::start`](../rust/world.md#DecorationWatch.start)
    - Go：[`Raw.DecorationWatch`](../go/raw.md#Raw.DecorationWatch)

### `decoration_take` {#decoration_take}

```c
bool (*decoration_take)(PierModHandle mod, void* ctx, PierStrSink sink);
```

在服务器线程一次取走已完成的装饰批次，返回一个 JSON 数组。每项含维度、区块、邻区块保存状态和按序记录的地物。积压超过 4096 批时读取失败，丢弃不完整窗口后继续收集。

- 调用形式：`api->decoration_take(mod, ctx, sink)`
- 参数：
    - mod : `PierModHandle`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 240 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`DecorationWatch::take`](../rust/world.md#DecorationWatch.take)
    - Go：[`Raw.DecorationTake`](../go/raw.md#Raw.DecorationTake)

### `chunk_saved` {#chunk_saved}

```c
bool (*chunk_saved)(int32_t dim, int32_t chunk_x, int32_t chunk_z, bool* saved);
```

读取存储中的区块保存状态，不加载或生成区块。

- 调用形式：`api->chunk_saved(dim, chunk_x, chunk_z, saved)`
- 参数：
    - dim : `int32_t`
    - chunk_x : `int32_t`
    - chunk_z : `int32_t`
    - saved : `bool*`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 241 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::is_chunk_saved`](../rust/world.md#World.is_chunk_saved)
    - Go：[`Raw.ChunkSaved`](../go/raw.md#Raw.ChunkSaved)

### `spawn_cluster` {#spawn_cluster}

```c
bool (*spawn_cluster)(int32_t dim, int32_t x, int32_t y, int32_t z, uint32_t global_cap, void* ctx, PierStrSink sink);
```

在指定的已加载方块或其下方尝试自然刷群。应用生物群系、群组和密度规则，不检查自然刷怪的玩家距离限制。返回实际生成的生物标识列表。

- 调用形式：`api->spawn_cluster(dim, x, y, z, global_cap, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - global_cap : `uint32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 246 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::spawn_cluster`](../rust/world.md#World.spawn_cluster)
    - Go：[`Raw.SpawnCluster`](../go/raw.md#Raw.SpawnCluster)

### `spawn_set_global_cap` {#spawn_set_global_cap}

```c
bool (*spawn_set_global_cap)(PierModHandle mod, int32_t cap);
```

在每次生物计数更新后覆盖全局自然刷怪上限。传入 -1 或卸载持有者可恢复原版限额。

- 调用形式：`api->spawn_set_global_cap(mod, cap)`
- 参数：
    - mod : `PierModHandle`
    - cap : `int32_t`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 247 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::set_global_spawn_cap`](../rust/world.md#World.set_global_spawn_cap)
    - Go：[`Raw.SpawnSetGlobalCap`](../go/raw.md#Raw.SpawnSetGlobalCap)

### `spawn_natural_mob` {#spawn_natural_mob}

```c
bool (*spawn_natural_mob)(int32_t dim, PierStr type_name, int32_t x, int32_t y, int32_t z, PierActorId* out);
```

在已加载的地面上方以自然生成标志生成一只生物。引擎的水生刷怪池使用方块角坐标，其他刷怪池在 X 和 Z 上各偏移 0.49。成功时向 out 写入新实体 ID，无法生成时返回假。

- 调用形式：`api->spawn_natural_mob(dim, type_name, x, y, z, out)`
- 参数：
    - dim : `int32_t`
    - type_name : `PierStr`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - out : `PierActorId*`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 250 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::spawn_natural_mob`](../rust/world.md#World.spawn_natural_mob)
    - Go：[`Raw.SpawnNaturalMob`](../go/raw.md#Raw.SpawnNaturalMob)

### `spawn_override_caps` {#spawn_override_caps}

```c
bool (*spawn_override_caps)(PierModHandle mod, int32_t dim, bool surface, uint32_t mask, float const* caps);
```

指定七项浮点刷怪上限中的部分项目，在维度初始化时应用；维度已加载时立即生效。掩码每一位选择一个类别。零掩码或卸载持有模组会恢复原值，其他模组不能接管。

- 调用形式：`api->spawn_override_caps(mod, dim, surface, mask, caps)`
- 参数：
    - mod : `PierModHandle`
    - dim : `int32_t`
    - surface : `bool`
    - mask : `uint32_t`
    - caps : `float const*`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 251 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::override_spawn_caps`](../rust/world.md#World.override_spawn_caps)

### `block_entities_in_box` {#block_entities_in_box}

```c
bool (*block_entities_in_box)(int32_t dim, double min_x, double min_y, double min_z, double max_x, double max_y, double max_z, void* ctx, PierStrSink sink);
```

列出方块源按世界坐标包围盒查到的 [x,y,z] 坐标。结果保留引擎顺序，可能包含同一区块内位于盒外的坐标，不含保留的方块实体。同步回调收到一个数组，无匹配项时数组为空。维度未加载、边界无效或缺少回调时返回 false。

- 调用形式：`api->block_entities_in_box(dim, min_x, min_y, min_z, max_x, max_y, max_z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - min_x : `double`
    - min_y : `double`
    - min_z : `double`
    - max_x : `double`
    - max_y : `double`
    - max_z : `double`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 255 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::block_entities_in`](../rust/world.md#World.block_entities_in)
    - Go：[`Raw.BlockEntitiesInBox`](../go/raw.md#Raw.BlockEntitiesInBox)

### `decoration_watch_all` {#decoration_watch_all}

```c
bool (*decoration_watch_all)(PierModHandle mod);
```

为当前模组保留每个已完成的装饰批次，直到读取或停止监听。内存随未读批次增长。用 decoration_take 读取，调用 decoration_watch(mod, false) 停止。模组已有监听时返回 false。

- 调用形式：`api->decoration_watch_all(mod)`
- 参数：
    - mod : `PierModHandle`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 258 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`DecorationWatch::start_lossless`](../rust/world.md#DecorationWatch.start_lossless)
    - Go：[`Raw.DecorationWatchAll`](../go/raw.md#Raw.DecorationWatchAll)

### `spawn_set_native_profile` {#spawn_set_native_profile}

```c
bool (*spawn_set_native_profile)(PierModHandle mod, int32_t dim, PierStr profile_snbt);
```

为一个维度安装或替换纯数据的原生自然刷怪候选配置。只能选择 Bedrock 群系刷怪表中已有的实体标识符；行为包的 `MobSpawnRules` 仍由引擎检查亮度、高度、流体、方块、距离、难度、世界年龄及实体特有条件。随后的放置、空间、碰撞、密度、成群数量、上限和生成事件也由 Bedrock 处理。可选的 `rules` 对亮度、高度及地表或流体类别再加一层筛选。空字符串移除本插件的配置；`{entries:[]}` 禁止此维度的自然候选。仅限服务端线程；插件卸载时自动释放。

- 调用形式：`api->spawn_set_native_profile(mod, dim, profile_snbt)`
- 参数：
    - mod : `PierModHandle`
    - dim : `int32_t`
    - profile_snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 272 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`World::set_native_spawn_profile`](../rust/world.md#World.set_native_spawn_profile)
    - Go：[`Raw.SpawnSetNativeProfile`](../go/raw.md#Raw.SpawnSetNativeProfile)

## `PierWorldNumProp` {#PierWorldNumProp}

world_get_num 的键，读自一个维度的 Weather 对象。只能追加。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_WPROP_RAIN_LEVEL"></span>`PIER_WPROP_RAIN_LEVEL` | `0` | `Weather::mRainLevel`，0 表示无雨，1 表示满雨 |
| <span id="PIER_WPROP_TARGET_RAIN_LEVEL"></span>`PIER_WPROP_TARGET_RAIN_LEVEL` | `1` | `Weather::mTargetRainLevel`，降雨正在趋向的强度 |
| <span id="PIER_WPROP_LIGHTNING_LEVEL"></span>`PIER_WPROP_LIGHTNING_LEVEL` | `2` | `Weather::mLightningLevel`，0 表示无雷暴，1 表示雷暴 |
| <span id="PIER_WPROP_TARGET_LIGHTNING_LEVEL"></span>`PIER_WPROP_TARGET_LIGHTNING_LEVEL` | `3` | `Weather::mTargetLightningLevel` |
| <span id="PIER_WPROP_FOG_LEVEL"></span>`PIER_WPROP_FOG_LEVEL` | `4` | `Weather::mFogLevel` |
| <span id="PIER_WPROP_SKY_FLASH_TIME"></span>`PIER_WPROP_SKY_FLASH_TIME` | `5` | `Weather::mSkyFlashTime`，闪电闪光剩余的刻数 |
| <span id="PIER_WPROP_WEATHER_TICK"></span>`PIER_WPROP_WEATHER_TICK` | `6` | `Weather::mTick` |
