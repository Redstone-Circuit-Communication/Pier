# levilamina::runtime::server · 服务器

服务器运行时控制：冻结、单步或快进刻，并按子系统采样性能。
这些 API 不属于 [`crate::runtime::host`](host.md)：后者描述宿主自身，提供任务调度、执行命令和操作系统信息，在其他游戏中也适用；而刻是世界模拟的节拍，属于游戏概念。

# hook 安装后不会移除

第一次调用时才安装 detour，并保持安装状态。控制调用可能发生在 tick 内执行的命令处理器中，此时移除 hook 并不安全。闲置时每帧只多一次可预测的分支。

# 冻结时玩家仍可移动

冻结会停止生物、方块、红石和时间。玩家移动由客户端权威处理，网络也运行在关卡 tick 之外，因此玩家仍能走动和聊天。

## `Server` {#Server}

```rust
pub struct Server(/* private */);
```

服务器运行时的门面。零大小。

- 实现的 trait：`Clone`、`Copy`、`Debug`

### `Server::get` {#Server.get}

```rust
pub fn get() -> Server
```

返回零大小的服务器控制句柄。

- 返回值类型：`Server`

### `Server::set_tick_freeze` {#Server.set_tick_freeze}

```rust
pub fn set_tick_freeze(&self, on: bool) -> Result<()>
```

冻结或解冻世界。

- 参数：
    - on : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`tick_freeze`](../cpp/server.md#tick_freeze)

### `Server::step_ticks` {#Server.step_ticks}

```rust
pub fn step_ticks(&self, n: u32) -> Result<()>
```

只在冻结时有效：再放过 `n` 帧。

- 参数：
    - n : `u32`
- 返回值类型：`Result<()>`
- 对应槽位：[`tick_step`](../cpp/server.md#tick_step)

### `Server::set_tick_warp` {#Server.set_tick_warp}

```rust
pub fn set_tick_warp(&self, factor: f64) -> Result<()>
```

时间加速。`0 < factor <= 100`，小于 1 是慢动作，1.0 是正常速度。

- 参数：
    - factor : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`tick_warp`](../cpp/server.md#tick_warp)

### `Server::begin_profile` {#Server.begin_profile}

```rust
pub fn begin_profile(&self, ticks: u32) -> Result<()>
```

开启一个 `ticks` 帧的采样窗口，1 到 12000。同一时间只有一个窗口。

- 参数：
    - ticks : `u32`
- 返回值类型：`Result<()>`
- 对应槽位：[`profile_begin`](../cpp/server.md#profile_begin)

### `Server::begin_detailed_profile` {#Server.begin_detailed_profile}

```rust
pub fn begin_detailed_profile(&self, ticks: u32) -> Result<()>
```

启动 1 至 12000 个世界刻的详细采样。基础窗口与详细窗口共用一个采样器。

- 参数：
    - ticks : `u32`
- 返回值类型：`Result<()>`
- 对应槽位：[`profile_begin_detailed`](../cpp/server.md#profile_begin_detailed)

### `Server::profile_without_chunk_spawning` {#Server.profile_without_chunk_spawning}

```rust
pub fn profile_without_chunk_spawning(&self, ticks: u32) -> Result<()>
```

开始详细采样，每个采样区块每刻跳过第一次刷怪调用，从该处计时到下一次刻队列处理。经过 `ticks` 个世界刻或模组卸载后，恢复正常刷怪。调用 `Self::take_detailed_profile` 读取报告。

- 参数：
    - ticks : `u32`
- 返回值类型：`Result<()>`
- 对应槽位：[`profile_begin_detailed_with`](../cpp/server.md#profile_begin_detailed_with)

### `Server::take_detailed_profile` {#Server.take_detailed_profile}

```rust
pub fn take_detailed_profile(&self) -> Result<Option<DetailedProfile>>
```

取走已完成的详细报告，同一窗口只能取一次；尚在采样时返回 None。基础窗口可用 take_profile 读取。

- 返回值类型：`Result<Option<DetailedProfile>>`
- 对应槽位：[`profile_take`](../cpp/server.md#profile_take)

### `Server::set_block_tick_limit` {#Server.set_block_tick_limit}

```rust
pub fn set_block_tick_limit(&self, limit: Option<u32>) -> Result<()>
```

设置每次排空方块刻队列时最多处理的条目数。只允许一个模组持有该设置；传入 None 或卸载模组将恢复引擎限制。

- 参数：
    - limit : `Option<u32>`
- 返回值类型：`Result<()>`
- 对应槽位：[`set_block_tick_limit`](../cpp/server.md#set_block_tick_limit)

### `Server::take_profile` {#Server.take_profile}

```rust
pub fn take_profile(&self) -> Result<Option<NbtValue>>
```

取回采样报告。

还在采样时返回 `Ok(None)`，一个窗口只会成功一次。

各项时间包含了嵌套的部分，所以要并排对照着看，不要相加。

- 返回值类型：`Result<Option<NbtValue>>`
- 对应槽位：[`profile_take`](../cpp/server.md#profile_take)

### `Server::simulation_clock` {#Server.simulation_clock}

```rust
pub fn simulation_clock(&self) -> Result<SimulationClock>
```

在服务器线程读取引擎模拟计时器。

- 返回值类型：`Result<SimulationClock>`
- 对应槽位：[`simulation_clock`](../cpp/server.md#simulation_clock)

### `Server::set_simulation_scale` {#Server.set_simulation_scale}

```rust
pub fn set_simulation_scale(&self, scale: f32) -> Result<()>
```

设置引擎计时器倍率。1.0 表示正常速度，零停止累计模拟时间。

- 参数：
    - scale : `f32`
- 返回值类型：`Result<()>`
- 对应槽位：[`simulation_set_scale`](../cpp/server.md#simulation_set_scale)

### `Server::set_simulation_paused` {#Server.set_simulation_paused}

```rust
pub fn set_simulation_paused(&self, paused: bool) -> Result<()>
```

暂停或恢复引擎模拟计时器。

- 参数：
    - paused : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`simulation_set_paused`](../cpp/server.md#simulation_set_paused)

### `Server::step_simulation` {#Server.step_simulation}

```rust
pub fn step_simulation(&self, ticks: i32) -> Result<()>
```

设置剩余的模拟步数。可通过 simulation_clock 读回。

- 参数：
    - ticks : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`simulation_step`](../cpp/server.md#simulation_step)

### `Server::is_sim_paused` {#Server.is_sim_paused}

```rust
pub fn is_sim_paused(&self) -> Result<bool>
```

模拟是否暂停。

- 返回值类型：`Result<bool>`
- 对应槽位：[`get_sim_paused`](../cpp/server.md#get_sim_paused)

### `Server::tick_delta_time` {#Server.tick_delta_time}

```rust
pub fn tick_delta_time(&self) -> Result<f64>
```

上一帧实际经过的时间，单位秒。20 TPS 时是 0.05。

这是帧的周期，包含休眠，和服务器计算这一刻所花的时间是两回事：空闲的服务器上它一样读到 0.05。保留它，是给想要引擎原始值的调用方用的；监控要的数字是 [`Server::tps`](server.md#Server.tps) 和 [`Server::mspt`](server.md#Server.mspt)。

宿主读不出来时返回 -1.0，这里转成 `Err`：负的帧时长会让调用方在不知不觉中算出负的 TPS。

- 返回值类型：`Result<f64>`
- 对应槽位：[`get_tick_delta_time`](../cpp/server.md#get_tick_delta_time)

### `Server::tps` {#Server.tps}

```rust
pub fn tps(&self) -> Result<f64>
```

最近 5 秒实际时间里每秒运行的刻数。

测量方法是数真正运行过的 `Level::tick` 调用次数，再除以经过的时间，所以在刻加速（读数高于 20）、刻冻结（读数为 0）和卡顿（读数低于 20）时都准确。一帧周期的倒数和这个数是两回事：空闲的服务器上，大约一半的帧算出来高于 20，世界冻结时它仍然是 20。

宿主采样到第一帧之前返回 `Err`，启动后要等两刻。

- 返回值类型：`Result<f64>`
- 对应槽位：[`get_tps`](../cpp/server.md#get_tps)

### `Server::tps_over` {#Server.tps_over}

```rust
pub fn tps_over(&self, window_seconds: u32) -> Result<f64>
```

和 [`Server::tps`](server.md#Server.tps) 一样，但窗口是 `window_seconds` 秒（1 到 60，超出由宿主截断）。

- 参数：
    - window_seconds : `u32`
- 返回值类型：`Result<f64>`
- 对应槽位：[`get_tps`](../cpp/server.md#get_tps)

### `Server::last_tick_duration` {#Server.last_tick_duration}

```rust
pub fn last_tick_duration(&self) -> Result<std::time::Duration>
```

引擎性能分析器记录的上一次服务器刻时长。

- 返回值类型：`Result<std::time::Duration>`
- 对应槽位：[`last_server_tick_ns`](../cpp/server.md#last_server_tick_ns)

### `Server::mspt` {#Server.mspt}

```rust
pub fn mspt(&self) -> Result<f64>
```

最近 5 秒里，每一刻计算所花的毫秒数的平均值。

它不包括帧与帧之间空闲的休眠：健康的服务器读数是几毫秒，只有满负荷时才接近 50。`tick_delta_time() * 1000` 和这个数是两回事，那是帧的周期，空闲的服务器上大约是 50。

- 返回值类型：`Result<f64>`
- 对应槽位：[`get_mspt`](../cpp/server.md#get_mspt)

### `Server::mspt_over` {#Server.mspt_over}

```rust
pub fn mspt_over(&self, window_seconds: u32) -> Result<f64>
```

和 [`Server::mspt`](server.md#Server.mspt) 一样，但窗口是 `window_seconds` 秒（1 到 60，超出由宿主截断）。

- 参数：
    - window_seconds : `u32`
- 返回值类型：`Result<f64>`
- 对应槽位：[`get_mspt`](../cpp/server.md#get_mspt)

## `Timing` {#Timing}

```rust
pub struct Timing {
    /// Total elapsed nanoseconds.
    pub ns: u64,
    /// Number of completed calls.
    pub calls: u64,
}
```

某项引擎操作的累计耗时（含嵌套调用）与调用次数。

- 实现的 trait：`Debug`、`Clone`、`serde::Deserialize`

## `ChunkTiming` {#ChunkTiming}

```rust
pub struct ChunkTiming {
    /// Dimension identifier.
    pub dim: i32,
    /// Chunk x coordinate.
    pub x: i32,
    /// Chunk z coordinate.
    pub z: i32,
    /// Inclusive chunk tick time.
    pub tick: Timing,
    /// Time draining the scheduled queue.
    pub scheduled: Timing,
    /// Time draining the random queue.
    pub random: Timing,
    /// Largest scheduled queue at entry to a drain.
    pub peak_scheduled: usize,
    /// Largest random queue at entry to a drain.
    pub peak_random: usize,
}
```

采样窗口内归属于一个区块的耗时。

- 实现的 trait：`Debug`、`Clone`、`serde::Deserialize`

## `QueuePeak` {#QueuePeak}

```rust
pub struct QueuePeak {
    /// Dimension where the queue was drained.
    pub dim: i32,
    /// Chunk x coordinate of the first block in the queue.
    pub x: i32,
    /// Chunk z coordinate of the first block in the queue.
    pub z: i32,
    /// Maximum entry count across scheduled and random queue drains for this chunk.
    pub entries: usize,
}
```

按队首待处理方块的位置，记录开始处理时见到的最大队列长度。

- 实现的 trait：`Debug`、`Clone`、`serde::Deserialize`

## `ActorTiming` {#ActorTiming}

```rust
pub struct ActorTiming {
    /// Dimension identifier.
    pub dim: i32,
    /// Canonical entity identifier.
    pub type_name: String,
    /// Display name tag after the tick.
    pub name: String,
    /// Inclusive time spent ticking this group of actors.
    pub tick: Timing,
}
```

按维度、实体标识和名称标签分组的实体刻。

- 实现的 trait：`Debug`、`Clone`、`serde::Deserialize`

## `DetailedProfile` {#DetailedProfile}

```rust
pub struct DetailedProfile {
    /// Engine profiler duration for each sampled tick, in nanoseconds and in sample order.
    pub tick_ns: Vec<u64>,
    /// Timed chunks in all sampled dimensions.
    pub chunks: Vec<ChunkTiming>,
    /// Queue peaks by first pending entry. Older hosts omit this measurement.
    pub queue_peaks: Option<Vec<QueuePeak>>,
    /// Timed entity types and names.
    pub actors: Vec<ActorTiming>,
    /// Inclusive time inside dimension ticks.
    pub dimensions: Timing,
    /// Time updating redstone signals across dimensions.
    pub redstone: Timing,
    /// Time spent ticking block entities.
    pub block_entities: Timing,
    /// Time from the first chunk spawner returning or being skipped until the next queue drain.
    pub block_work: Timing,
    /// Time inside the chunk spawner.
    pub spawning: Timing,
    /// Time inside the level entity systems.
    pub entity_systems: Timing,
    /// Time updating the redstone scene graph.
    pub circuit_update: Timing,
}
```

由 begin_detailed_profile 收集的耗时明细，包括嵌套调用。

- 实现的 trait：`Debug`、`Clone`、`serde::Deserialize`

## `SimulationClock` {#SimulationClock}

```rust
pub struct SimulationClock {
    /// Time multiplier, where 1.0 is normal speed.
    pub scale: f32,
    /// Remaining engine step count at the instant of the read.
    pub stepping_ticks: f32,
}
```

推进模拟的引擎计时器快照。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`
