# levilamina::runtime::server

Server runtime control: freezing, stepping and warping ticks, plus performance sampling broken
down by subsystem.
These do not live in [`crate::runtime::host`](host.md): that layer speaks about the host itself, meaning
scheduling, executing commands and the operating system, and holds for another game, while a
tick is the rhythm of the world simulation and is a game concept.

**A hook is installed and never removed**

The detour installs lazily on the first call and stays. The reason is that a control call may
come from a command handler executing inside the tick, where removing a hook is unsafe. The idle
cost is one predictable branch per frame.

**Players still move while frozen**

Freezing stops mobs, blocks, redstone and time. Movement is client authoritative and the network
runs outside the level tick, so players keep walking and chatting.

## `Server` {#Server}

```rust
pub struct Server(/* private */);
```

The server runtime facade. Zero sized.

- Implements: `Clone`, `Copy`, `Debug`

### `Server::get` {#Server.get}

```rust
pub fn get() -> Server
```

Returns the zero-sized server control facade.

- Return type: `Server`

### `Server::set_tick_freeze` {#Server.set_tick_freeze}

```rust
pub fn set_tick_freeze(&self, on: bool) -> Result<()>
```

Freezes or unfreezes the world.

- Parameters:
    - on : `bool`
- Return type: `Result<()>`
- Slots: [`tick_freeze`](../cpp/server.md#tick_freeze)

### `Server::step_ticks` {#Server.step_ticks}

```rust
pub fn step_ticks(&self, n: u32) -> Result<()>
```

Valid only while frozen: lets `n` more frames through.

- Parameters:
    - n : `u32`
- Return type: `Result<()>`
- Slots: [`tick_step`](../cpp/server.md#tick_step)

### `Server::set_tick_warp` {#Server.set_tick_warp}

```rust
pub fn set_tick_warp(&self, factor: f64) -> Result<()>
```

The time warp. `0 < factor <= 100`, below 1 is slow motion and 1.0 is normal.

- Parameters:
    - factor : `f64`
- Return type: `Result<()>`
- Slots: [`tick_warp`](../cpp/server.md#tick_warp)

### `Server::begin_profile` {#Server.begin_profile}

```rust
pub fn begin_profile(&self, ticks: u32) -> Result<()>
```

Opens a sampling window of `ticks` frames, from 1 to 12000. Only one window at a time.

- Parameters:
    - ticks : `u32`
- Return type: `Result<()>`
- Slots: [`profile_begin`](../cpp/server.md#profile_begin)

### `Server::begin_detailed_profile` {#Server.begin_detailed_profile}

```rust
pub fn begin_detailed_profile(&self, ticks: u32) -> Result<()>
```

Starts a detailed window of 1 to 12000 level ticks. The legacy and detailed windows share one sampler.

- Parameters:
    - ticks : `u32`
- Return type: `Result<()>`
- Slots: [`profile_begin_detailed`](../cpp/server.md#profile_begin_detailed)

### `Server::profile_without_chunk_spawning` {#Server.profile_without_chunk_spawning}

```rust
pub fn profile_without_chunk_spawning(&self, ticks: u32) -> Result<()>
```

Starts detailed sampling and skips the first spawner call in each sampled chunk tick.
Natural chunk spawning resumes after `ticks` world ticks or on mod unload. The report includes block work
between the skipped call and the next queue drain. Use `Self::take_detailed_profile` to read it.

- Parameters:
    - ticks : `u32`
- Return type: `Result<()>`
- Slots: [`profile_begin_detailed_with`](../cpp/server.md#profile_begin_detailed_with)

### `Server::take_detailed_profile` {#Server.take_detailed_profile}

```rust
pub fn take_detailed_profile(&self) -> Result<Option<DetailedProfile>>
```

Takes a completed detailed window once. Returns `None` while collecting samples.
A legacy window can be consumed using `Self::take_profile`.

- Return type: `Result<Option<DetailedProfile>>`
- Slots: [`profile_take`](../cpp/server.md#profile_take)

### `Server::set_block_tick_limit` {#Server.set_block_tick_limit}

```rust
pub fn set_block_tick_limit(&self, limit: Option<u32>) -> Result<()>
```

Overrides the maximum number of block ticks processed by each queue drain. `None` restores the engine limit.
One mod can own the override at a time. Unloading that mod restores the engine limit.

- Parameters:
    - limit : `Option<u32>`
- Return type: `Result<()>`
- Slots: [`set_block_tick_limit`](../cpp/server.md#set_block_tick_limit)

### `Server::take_profile` {#Server.take_profile}

```rust
pub fn take_profile(&self) -> Result<Option<NbtValue>>
```

Takes the sampling report.

Sampling still running gives `Ok(None)`, and one window succeeds exactly once.

The per-item times are inclusive of nesting, so they are read side by side and not
summed.

- Return type: `Result<Option<NbtValue>>`
- Slots: [`profile_take`](../cpp/server.md#profile_take)

### `Server::simulation_clock` {#Server.simulation_clock}

```rust
pub fn simulation_clock(&self) -> Result<SimulationClock>
```

Reads the engine simulation timer on the server thread.

- Return type: `Result<SimulationClock>`
- Slots: [`simulation_clock`](../cpp/server.md#simulation_clock)

### `Server::set_simulation_scale` {#Server.set_simulation_scale}

```rust
pub fn set_simulation_scale(&self, scale: f32) -> Result<()>
```

Sets the engine timer multiplier. A scale of 1.0 gives normal speed, and zero stops elapsed simulation time.

- Parameters:
    - scale : `f32`
- Return type: `Result<()>`
- Slots: [`simulation_set_scale`](../cpp/server.md#simulation_set_scale)

### `Server::set_simulation_paused` {#Server.set_simulation_paused}

```rust
pub fn set_simulation_paused(&self, paused: bool) -> Result<()>
```

Pauses or resumes the engine simulation timer.

- Parameters:
    - paused : `bool`
- Return type: `Result<()>`
- Slots: [`simulation_set_paused`](../cpp/server.md#simulation_set_paused)

### `Server::step_simulation` {#Server.step_simulation}

```rust
pub fn step_simulation(&self, ticks: i32) -> Result<()>
```

Sets the remaining simulation timer steps. Read these back with `Self::simulation_clock`.

- Parameters:
    - ticks : `i32`
- Return type: `Result<()>`
- Slots: [`simulation_step`](../cpp/server.md#simulation_step)

### `Server::is_sim_paused` {#Server.is_sim_paused}

```rust
pub fn is_sim_paused(&self) -> Result<bool>
```

Whether the simulation is paused.

- Return type: `Result<bool>`
- Slots: [`get_sim_paused`](../cpp/server.md#get_sim_paused)

### `Server::tick_delta_time` {#Server.tick_delta_time}

```rust
pub fn tick_delta_time(&self) -> Result<f64>
```

The wall-clock period of the last frame in seconds. At 20 TPS it is 0.05.

This is the frame period, sleep included, and not the time the server spent computing
the tick: on an idle server it reads 0.05 all the same. It is kept for callers that want
the raw engine value; [`Server::tps`](server.md#Server.tps) and [`Server::mspt`](server.md#Server.mspt) are the numbers a monitor
wants.

The host returns -1.0 when it cannot read it, translated here into an `Err`: a negative
frame duration would have a caller compute a negative TPS without noticing.

- Return type: `Result<f64>`
- Slots: [`get_tick_delta_time`](../cpp/server.md#get_tick_delta_time)

### `Server::tps` {#Server.tps}

```rust
pub fn tps(&self) -> Result<f64>
```

Ticks per second over the last 5 seconds of wall clock.

Measured by counting the `Level::tick` calls that really run and dividing by elapsed
time, so it stays right under the tick warp (reads above 20), the tick freeze (reads
0) and lag (reads below 20). The reciprocal of one frame period is not this number:
it reads above 20 on about half the frames of an idle server and reads 20 while the
world is frozen.

`Err` until the host has sampled its first frame, which takes two ticks after start.

- Return type: `Result<f64>`
- Slots: [`get_tps`](../cpp/server.md#get_tps)

### `Server::tps_over` {#Server.tps_over}

```rust
pub fn tps_over(&self, window_seconds: u32) -> Result<f64>
```

As [`Server::tps`](server.md#Server.tps), over a window of `window_seconds` (1..=60, clipped by the host).

- Parameters:
    - window_seconds : `u32`
- Return type: `Result<f64>`
- Slots: [`get_tps`](../cpp/server.md#get_tps)

### `Server::last_tick_duration` {#Server.last_tick_duration}

```rust
pub fn last_tick_duration(&self) -> Result<std::time::Duration>
```

Duration of the last server tick recorded by the engine profiler.

- Return type: `Result<std::time::Duration>`
- Slots: [`last_server_tick_ns`](../cpp/server.md#last_server_tick_ns)

### `Server::mspt` {#Server.mspt}

```rust
pub fn mspt(&self) -> Result<f64>
```

Milliseconds spent computing each tick, averaged over the last 5 seconds.

This excludes the idle sleep between frames: a healthy server reads a few
milliseconds and only approaches 50 when it is saturated. `tick_delta_time() * 1000`
is not this number, it is the frame period and reads about 50 on an idle server.

- Return type: `Result<f64>`
- Slots: [`get_mspt`](../cpp/server.md#get_mspt)

### `Server::mspt_over` {#Server.mspt_over}

```rust
pub fn mspt_over(&self, window_seconds: u32) -> Result<f64>
```

As [`Server::mspt`](server.md#Server.mspt), over a window of `window_seconds` (1..=60, clipped by the host).

- Parameters:
    - window_seconds : `u32`
- Return type: `Result<f64>`
- Slots: [`get_mspt`](../cpp/server.md#get_mspt)

## `Timing` {#Timing}

```rust
pub struct Timing {
    /// Total elapsed nanoseconds.
    pub ns: u64,
    /// Number of completed calls.
    pub calls: u64,
}
```

Inclusive time and call count for one engine operation.

- Implements: `Debug`, `Clone`, `serde::Deserialize`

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

Timing attributed to a chunk during the sampling window.

- Implements: `Debug`, `Clone`, `serde::Deserialize`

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

Largest queue seen at a drain, grouped by the position of its first pending entry.

- Implements: `Debug`, `Clone`, `serde::Deserialize`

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

Actor ticks grouped by dimension, entity identifier and name tag.

- Implements: `Debug`, `Clone`, `serde::Deserialize`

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

Attribution collected by [`Server::begin_detailed_profile`](server.md#Server.begin_detailed_profile). Times include nested calls.

- Implements: `Debug`, `Clone`, `serde::Deserialize`

## `SimulationClock` {#SimulationClock}

```rust
pub struct SimulationClock {
    /// Time multiplier, where 1.0 is normal speed.
    pub scale: f32,
    /// Remaining engine step count at the instant of the read.
    pub stepping_ticks: f32,
}
```

Snapshot of the engine timer used to advance the simulation.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`
