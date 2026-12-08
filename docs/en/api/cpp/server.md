# Server, ticks and system information

??? note "Section notes in abi.h"

    **the core slots, present since ABI v1**

    **§I NBT binary, KvDb (thread-safe), system & server info**

    **Appended: tick statistics**

    **Host information. Thread-safe.**

    World snapshots. Server thread. A successful call sinks one UTF-8 JSON value. False indicates an unavailable world or chunk, invalid arguments, or a null sink. Chunk queries never load a chunk. The snapshot is independent of later world changes.

## Slots {#slots}

### `get_current_tick` {#get_current_tick}

```c
uint64_t (*get_current_tick)(void);
```

Current server tick (the tickID from `Level::getCurrentTick()`). Returns 0 when the level is not ready. Server thread only.

- Call: `api->get_current_tick()`
- Return type: `uint64_t`
- Section of abi.h: the core slots, present since ABI v1
- Position in the table: slot 9, counting from 0
- Callers in each binding:
    - Rust: [`Host::current_tick`](../rust/host.md#Host.current_tick)
    - Go: [`CurrentTick`](../go/server.md#CurrentTick), [`Raw.GetCurrentTick`](../go/raw.md#Raw.GetCurrentTick)
    - Zig: [`server.currentTick`](../zig/server.md#server.currentTick)

### `get_tick_delta_time` {#get_tick_delta_time}

```c
double (*get_tick_delta_time)(void);
```

Wall-clock period of the last frame in seconds (mTickDeltaTime; 0.05 at 20 TPS). It includes the sleep the server inserts to hold 20 Hz, so it is not the time spent computing a tick and its reciprocal is not a tick rate: it is one noisy sample of the frame rate. For TPS and MSPT use `get_tps` and `get_mspt`. Returns -1.0 if unavailable. Server thread only.

- Call: `api->get_tick_delta_time()`
- Return type: `double`
- Section of abi.h: the core slots, present since ABI v1
- Position in the table: slot 10, counting from 0
- Callers in each binding:
    - Rust: [`Server::tick_delta_time`](../rust/server.md#Server.tick_delta_time)
    - Go: [`TickDeltaTime`](../go/server.md#TickDeltaTime), [`Raw.GetTickDeltaTime`](../go/raw.md#Raw.GetTickDeltaTime)
    - Zig: [`server.tickDeltaTime`](../zig/server.md#server.tickDeltaTime)

### `get_player_count` {#get_player_count}

```c
int32_t (*get_player_count)(void);
```

Number of currently connected players (`Level::getActivePlayerCount()`). Server thread only.

- Call: `api->get_player_count()`
- Return type: `int32_t`
- Section of abi.h: the core slots, present since ABI v1
- Position in the table: slot 11, counting from 0
- Callers in each binding:
    - Rust: [`Host::player_count`](../rust/host.md#Host.player_count)
    - Go: [`PlayerCount`](../go/server.md#PlayerCount), [`Raw.GetPlayerCount`](../go/raw.md#Raw.GetPlayerCount)
    - Zig: [`server.playerCount`](../zig/server.md#server.playerCount)

### `get_sim_paused` {#get_sim_paused}

```c
bool (*get_sim_paused)(void);
```

Whether the simulation is currently paused (`Level::getSimPaused()`). Server thread only.

- Call: `api->get_sim_paused()`
- Return type: `bool`
- Section of abi.h: the core slots, present since ABI v1
- Position in the table: slot 12, counting from 0
- Callers in each binding:
    - Rust: [`Server::is_sim_paused`](../rust/server.md#Server.is_sim_paused)
    - Go: [`SimPaused`](../go/server.md#SimPaused), [`Raw.GetSimPaused`](../go/raw.md#Raw.GetSimPaused)
    - Zig: [`server.isSimPaused`](../zig/server.md#server.isSimPaused)

### `sys_info_str` {#sys_info_str}

```c
bool (*sys_info_str)(int32_t prop, void* ctx, PierStrSink sink);
```

!!! note "Group note"

    System info: THREAD-SAFE (plain OS calls).

- Call: `api->sys_info_str(prop, ctx, sink)`
- Parameters:
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 68, counting from 0
- Callers in each binding:
    - Rust: [`Host::sys_info`](../rust/host.md#Host.sys_info), [`Host::process_id`](../rust/host.md#Host.process_id), [`Host::os_name`](../rust/host.md#Host.os_name), [`Host::os_version`](../rust/host.md#Host.os_version), [`Host::locale`](../rust/host.md#Host.locale), [`Host::local_time`](../rust/host.md#Host.local_time)
    - Go: [`SystemOsName`](../go/server.md#SystemOsName), [`SystemOsVersion`](../go/server.md#SystemOsVersion), [`SystemLocale`](../go/server.md#SystemLocale), [`SystemLocalTime`](../go/server.md#SystemLocalTime), [`SystemProcessId`](../go/server.md#SystemProcessId), [`Raw.SysInfoStr`](../go/raw.md#Raw.SysInfoStr)
    - Zig: [`props.sysOsName`](../zig/server.md#props.sysOsName), [`props.sysOsVersion`](../zig/server.md#props.sysOsVersion), [`props.sysLocale`](../zig/server.md#props.sysLocale), [`props.sysLocalTime`](../zig/server.md#props.sysLocalTime), [`props.sysProcessId`](../zig/server.md#props.sysProcessId)

### `sys_get_env` {#sys_get_env}

```c
bool (*sys_get_env)(PierStr name, void* ctx, PierStrSink sink);
```

!!! note "Group note"

    System info: THREAD-SAFE (plain OS calls).

- Call: `api->sys_get_env(name, ctx, sink)`
- Parameters:
    - name : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 69, counting from 0
- Callers in each binding:
    - Rust: [`Host::env`](../rust/host.md#Host.env)
    - Go: [`Env`](../go/server.md#Env), [`Raw.SysGetEnv`](../go/raw.md#Raw.SysGetEnv)
    - Zig: [`server.env`](../zig/server.md#server.env)

### `sys_set_env` {#sys_set_env}

```c
bool (*sys_set_env)(PierStr name, PierStr value);
```

!!! note "Group note"

    System info: THREAD-SAFE (plain OS calls).

- Call: `api->sys_set_env(name, value)`
- Parameters:
    - name : `PierStr`
    - value : `PierStr`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 70, counting from 0
- Callers in each binding:
    - Rust: [`Host::set_env`](../rust/host.md#Host.set_env)
    - Go: [`SetEnv`](../go/server.md#SetEnv), [`Raw.SysSetEnv`](../go/raw.md#Raw.SysSetEnv)
    - Zig: [`server.setEnv`](../zig/server.md#server.setEnv)

### `sys_is_wine` {#sys_is_wine}

```c
bool (*sys_is_wine)(void);
```

!!! note "Group note"

    System info: THREAD-SAFE (plain OS calls).

- Call: `api->sys_is_wine()`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 71, counting from 0
- Callers in each binding:
    - Rust: [`Host::try_is_wine`](../rust/host.md#Host.try_is_wine), [`Host::is_wine`](../rust/host.md#Host.is_wine)
    - Go: [`IsWine`](../go/server.md#IsWine), [`Raw.SysIsWine`](../go/raw.md#Raw.SysIsWine)
    - Zig: [`server.isWine`](../zig/server.md#server.isWine)

### `server_info_str` {#server_info_str}

```c
bool (*server_info_str)(int32_t prop, void* ctx, PierStrSink sink);
```

!!! note "Group note"

    Server / world-level settings.

- Call: `api->server_info_str(prop, ctx, sink)`
- Parameters:
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 77, counting from 0
- Callers in each binding:
    - Rust: [`Host::server_info`](../rust/host.md#Host.server_info), [`Host::protocol_version`](../rust/host.md#Host.protocol_version), [`Host::level_protocol_version`](../rust/host.md#Host.level_protocol_version), [`Host::game_sem_version`](../rust/host.md#Host.game_sem_version), [`Host::loader_version`](../rust/host.md#Host.loader_version), [`Host::level_name`](../rust/host.md#Host.level_name) and more, 11 in all
    - Go: [`ServerBdsVersion`](../go/server.md#ServerBdsVersion), [`ServerProtocolVersion`](../go/server.md#ServerProtocolVersion), [`ServerLevelProtocolVersion`](../go/server.md#ServerLevelProtocolVersion), [`ServerGameSemVersion`](../go/server.md#ServerGameSemVersion), [`ServerLoaderVersion`](../go/server.md#ServerLoaderVersion), [`ServerLevelName`](../go/server.md#ServerLevelName) and more, 11 in all
    - Zig: [`props.srvBdsVersion`](../zig/server.md#props.srvBdsVersion), [`props.srvProtocolVersion`](../zig/server.md#props.srvProtocolVersion), [`props.srvLevelProtocolVersion`](../zig/server.md#props.srvLevelProtocolVersion), [`props.srvGameSemVersion`](../zig/server.md#props.srvGameSemVersion), [`props.srvLoaderVersion`](../zig/server.md#props.srvLoaderVersion), [`props.srvLevelName`](../zig/server.md#props.srvLevelName) and more, 10 in all

### `tick_freeze` {#tick_freeze}

```c
bool (*tick_freeze)(bool on);
```

!!! note "Group note"

    Tick control (additive, gated by `struct_size`). Backed by a bridge-owned detour on `Level::tick`, installed lazily on the first control call and left in place (idle cost: one predictable branch per frame — a control call can arrive from a command handler that is executing INSIDE the tick, where unpatching would not be safe). Server thread only. While frozen, mobs/blocks/redstone/time stop; players can still move and chat (movement is client-authoritative, network runs outside the level tick).

- Call: `api->tick_freeze(on)`
- Parameters:
    - on : `bool`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 80, counting from 0
- Callers in each binding:
    - Rust: [`Server::set_tick_freeze`](../rust/server.md#Server.set_tick_freeze)
    - Go: [`SetTickFreeze`](../go/server.md#SetTickFreeze), [`Raw.TickFreeze`](../go/raw.md#Raw.TickFreeze)
    - Zig: [`server.setTickFreeze`](../zig/server.md#server.setTickFreeze)

### `tick_step` {#tick_step}

```c
bool (*tick_step)(uint32_t n);
```

!!! note "Group note"

    Tick control (additive, gated by `struct_size`). Backed by a bridge-owned detour on `Level::tick`, installed lazily on the first control call and left in place (idle cost: one predictable branch per frame — a control call can arrive from a command handler that is executing INSIDE the tick, where unpatching would not be safe). Server thread only. While frozen, mobs/blocks/redstone/time stop; players can still move and chat (movement is client-authoritative, network runs outside the level tick).

Only while frozen: queue exactly n extra frames. False if not frozen or n == 0.

- Call: `api->tick_step(n)`
- Parameters:
    - n : `uint32_t`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 81, counting from 0
- Callers in each binding:
    - Rust: [`Server::step_ticks`](../rust/server.md#Server.step_ticks)
    - Go: [`StepTicks`](../go/server.md#StepTicks), [`Raw.TickStep`](../go/raw.md#Raw.TickStep)
    - Zig: [`server.stepTicks`](../zig/server.md#server.stepTicks)

### `tick_warp` {#tick_warp}

```c
bool (*tick_warp)(double factor);
```

!!! note "Group note"

    Tick control (additive, gated by `struct_size`). Backed by a bridge-owned detour on `Level::tick`, installed lazily on the first control call and left in place (idle cost: one predictable branch per frame — a control call can arrive from a command handler that is executing INSIDE the tick, where unpatching would not be safe). Server thread only. While frozen, mobs/blocks/redstone/time stop; players can still move and chat (movement is client-authoritative, network runs outside the level tick).

0 &lt; factor &lt;= 100. Fractional = slow motion (accumulator), 1.0 restores normal.

- Call: `api->tick_warp(factor)`
- Parameters:
    - factor : `double`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 82, counting from 0
- Callers in each binding:
    - Rust: [`Server::set_tick_warp`](../rust/server.md#Server.set_tick_warp)
    - Go: [`SetTickWarp`](../go/server.md#SetTickWarp), [`Raw.TickWarp`](../go/raw.md#Raw.TickWarp)
    - Zig: [`server.setTickWarp`](../zig/server.md#server.setTickWarp)

### `profile_begin` {#profile_begin}

```c
bool (*profile_begin)(uint32_t ticks);
```

!!! note "Group note"

    Per-subsystem MSPT profiler (additive, gated by `struct_size`). Backed by five timing detours (Level/Dimension tick, redstone, chunk block ticks, block entities), installed lazily on the first `profile_begin` and left in place. One sampling window at a time. Server thread only.

Arm a window of `ticks` level ticks (1..12000). False if 0, too big, or already sampling.

- Call: `api->profile_begin(ticks)`
- Parameters:
    - ticks : `uint32_t`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 83, counting from 0
- Callers in each binding:
    - Rust: [`Server::begin_profile`](../rust/server.md#Server.begin_profile)
    - Go: [`BeginProfile`](../go/server.md#BeginProfile), [`Raw.ProfileBegin`](../go/raw.md#Raw.ProfileBegin)
    - Zig: [`server.beginProfile`](../zig/server.md#server.beginProfile)

### `profile_take` {#profile_take}

```c
bool (*profile_take)(void* ctx, PierStrSink sink);
```

!!! note "Group note"

    Per-subsystem MSPT profiler (additive, gated by `struct_size`). Backed by five timing detours (Level/Dimension tick, redstone, chunk block ticks, block entities), installed lazily on the first `profile_begin` and left in place. One sampling window at a time. Server thread only.

Poll for the finished report. False while sampling / nothing armed; true exactly once per window, sinking one SNBT report: {ticks:N, buckets:{`level_tick`:{us,calls}, `dimension_tick`:{…}, redstone:{…}, `chunk_blocks`:{…}, `block_entities`:{…}}}. Bucket times are INCLUSIVE (nested subsystems), report side by side, don't sum.

`chunk_blocks` is the drain of a chunk's pending block-tick queues, both the scheduled and the random one, summed over every chunk. Work a chunk does around that drain is outside the bucket, so the number is a floor on block ticking and not the whole of it. calls counts queue drains, of which a ticking chunk contributes two, not one.

- Call: `api->profile_take(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 84, counting from 0
- Callers in each binding:
    - Rust: [`Server::take_detailed_profile`](../rust/server.md#Server.take_detailed_profile), [`Server::take_profile`](../rust/server.md#Server.take_profile)
    - Go: [`TakeProfile`](../go/server.md#TakeProfile), [`Raw.ProfileTake`](../go/raw.md#Raw.ProfileTake)
    - Zig: [`server.takeProfile`](../zig/server.md#server.takeProfile)

### `get_tps` {#get_tps}

```c
double (*get_tps)(int32_t window_seconds);
```

Ticks per second over the last `window_seconds` (1..60, clipped) of wall clock: the number of `Level::tick` calls that really ran divided by elapsed time. Stays correct under the tick warp (reads above 20), the tick freeze (reads 0) and lag (reads below 20). Returns -1.0 before the first frame has been sampled. Server thread only.

- Call: `api->get_tps(window_seconds)`
- Parameters:
    - window_seconds : `int32_t`
- Return type: `double`
- Section of abi.h: Appended: tick statistics
- Position in the table: slot 186, counting from 0
- Callers in each binding:
    - Rust: [`Server::tps`](../rust/server.md#Server.tps), [`Server::tps_over`](../rust/server.md#Server.tps_over)
    - Go: [`Tps`](../go/server.md#Tps), [`Raw.GetTps`](../go/raw.md#Raw.GetTps)
    - Zig: [`server.tps`](../zig/server.md#server.tps), [`server.tpsOver`](../zig/server.md#server.tpsOver)

### `get_mspt` {#get_mspt}

```c
double (*get_mspt)(int32_t window_seconds);
```

Milliseconds spent inside `Level::tick` per tick, averaged over the last `window_seconds` (1..60, clipped). This is the time the server computes, excluding the idle sleep between frames; a healthy server reads a few milliseconds and only approaches 50 when saturated. Returns -1.0 when no tick ran in the window. Server thread only.

- Call: `api->get_mspt(window_seconds)`
- Parameters:
    - window_seconds : `int32_t`
- Return type: `double`
- Section of abi.h: Appended: tick statistics
- Position in the table: slot 187, counting from 0
- Callers in each binding:
    - Rust: [`Server::mspt`](../rust/server.md#Server.mspt), [`Server::mspt_over`](../rust/server.md#Server.mspt_over)
    - Go: [`Mspt`](../go/server.md#Mspt), [`Raw.GetMspt`](../go/raw.md#Raw.GetMspt)
    - Zig: [`server.mspt`](../zig/server.md#server.mspt), [`server.msptOver`](../zig/server.md#server.msptOver)

### `get_mods_root` {#get_mods_root}

```c
bool (*get_mods_root)(void* ctx, PierStrSink sink);
```

Returns the mods root directory path, such as "C:\\BDS\\mods" on Windows. This is the directory where LeviLamina loads mods from (`ll::mod::getModsRoot()`). Returns false for a null sink.

- Call: `api->get_mods_root(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 219, counting from 0
- Callers in each binding:
    - Rust: [`Host::mods_root`](../rust/host.md#Host.mods_root)
    - Go: [`ModsRoot`](../go/server.md#ModsRoot), [`Raw.GetModsRoot`](../go/raw.md#Raw.GetModsRoot)

### `list_loaded_mods` {#list_loaded_mods}

```c
bool (*list_loaded_mods)(void* ctx, PierStrSink sink);
```

Enumerates all currently loaded pier mods. For each mod, calls sink with SNBT containing {name:"`mod_name`",version:"1.0.0",dir:"C:/BDS/mods/`mod_name`"}. Returns false for a null sink.

- Call: `api->list_loaded_mods(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 220, counting from 0
- Callers in each binding:
    - Rust: [`Host::loaded_mods`](../rust/host.md#Host.loaded_mods)
    - Go: [`LoadedMods`](../go/server.md#LoadedMods), [`Raw.ListLoadedMods`](../go/raw.md#Raw.ListLoadedMods)

### `simulation_clock` {#simulation_clock}

```c
bool (*simulation_clock)(float* scale, float* stepping);
```

Reads the engine simulation timer scale and remaining stepping ticks on the server thread.

- Call: `api->simulation_clock(scale, stepping)`
- Parameters:
    - scale : `float*`
    - stepping : `float*`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 227, counting from 0
- Callers in each binding:
    - Rust: [`Server::simulation_clock`](../rust/server.md#Server.simulation_clock)

### `simulation_set_scale` {#simulation_set_scale}

```c
bool (*simulation_set_scale)(float scale);
```

Sets the engine simulation multiplier. Zero stops simulation time. The pause switch is independent.

- Call: `api->simulation_set_scale(scale)`
- Parameters:
    - scale : `float`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 228, counting from 0
- Callers in each binding:
    - Rust: [`Server::set_simulation_scale`](../rust/server.md#Server.set_simulation_scale)
    - Go: [`Raw.SimulationSetScale`](../go/raw.md#Raw.SimulationSetScale)

### `simulation_set_paused` {#simulation_set_paused}

```c
bool (*simulation_set_paused)(bool paused);
```

Sets the engine simulation pause switch.

- Call: `api->simulation_set_paused(paused)`
- Parameters:
    - paused : `bool`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 229, counting from 0
- Callers in each binding:
    - Rust: [`Server::set_simulation_paused`](../rust/server.md#Server.set_simulation_paused)
    - Go: [`Raw.SimulationSetPaused`](../go/raw.md#Raw.SimulationSetPaused)

### `simulation_step` {#simulation_step}

```c
bool (*simulation_step)(int32_t ticks);
```

Replaces the simulation timer stepping count with a positive number of ticks.

- Call: `api->simulation_step(ticks)`
- Parameters:
    - ticks : `int32_t`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 230, counting from 0
- Callers in each binding:
    - Rust: [`Server::step_simulation`](../rust/server.md#Server.step_simulation)
    - Go: [`Raw.SimulationStep`](../go/raw.md#Raw.SimulationStep)

### `profile_begin_detailed` {#profile_begin_detailed}

```c
bool (*profile_begin_detailed)(uint32_t ticks);
```

Starts a profile window with per-tick times, chunk and queue attribution, actor names and subsystem totals. Consumes the same report as `profile_take`.

- Call: `api->profile_begin_detailed(ticks)`
- Parameters:
    - ticks : `uint32_t`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 237, counting from 0
- Callers in each binding:
    - Rust: [`Server::begin_detailed_profile`](../rust/server.md#Server.begin_detailed_profile)
    - Go: [`Raw.ProfileBeginDetailed`](../go/raw.md#Raw.ProfileBeginDetailed)

### `set_block_tick_limit` {#set_block_tick_limit}

```c
bool (*set_block_tick_limit)(PierModHandle mod, int32_t limit);
```

Overrides the maximum entries drained per block queue call. A nonnegative limit has one owner. Pass -1 to restore vanilla or unload the owner.

- Call: `api->set_block_tick_limit(mod, limit)`
- Parameters:
    - mod : `PierModHandle`
    - limit : `int32_t`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 238, counting from 0
- Callers in each binding:
    - Rust: [`Server::set_block_tick_limit`](../rust/server.md#Server.set_block_tick_limit)
    - Go: [`Raw.SetBlockTickLimit`](../go/raw.md#Raw.SetBlockTickLimit)

### `last_server_tick_ns` {#last_server_tick_ns}

```c
uint64_t (*last_server_tick_ns)(void);
```

Last server tick duration recorded by the engine profiler, in nanoseconds.

- Call: `api->last_server_tick_ns()`
- Return type: `uint64_t`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 249, counting from 0
- Callers in each binding:
    - Rust: [`Server::last_tick_duration`](../rust/server.md#Server.last_tick_duration)
    - Go: [`Raw.LastServerTickNs`](../go/raw.md#Raw.LastServerTickNs)

### `profile_begin_detailed_with` {#profile_begin_detailed_with}

```c
bool (*profile_begin_detailed_with)(PierModHandle mod, uint32_t ticks, bool omit_first_chunk_spawn);
```

Starts detailed sampling for 1 to 12000 server ticks. A busy sampler or an invalid window returns false. If `omit_first_chunk_spawn` is true, the first spawner call in each sampled chunk tick is skipped and block work is timed from that call to the next queue drain. Normal spawning resumes at the end of the window or on caller unload. A completed report includes `queue_peaks` with dim, x, z and entries for the first pending block. Read the result with `profile_take` on the server thread.

- Call: `api->profile_begin_detailed_with(mod, ticks, omit_first_chunk_spawn)`
- Parameters:
    - mod : `PierModHandle`
    - ticks : `uint32_t`
    - omit_first_chunk_spawn : `bool`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 254, counting from 0
- Callers in each binding:
    - Rust: [`Server::profile_without_chunk_spawning`](../rust/server.md#Server.profile_without_chunk_spawning)
    - Go: [`Raw.ProfileBeginDetailedWith`](../go/raw.md#Raw.ProfileBeginDetailedWith)

### `engine_listen` {#engine_listen}

```c
uint64_t (*engine_listen)(PierModHandle mod, int32_t point, PierEngineCb callback, void* user);
```

Claims one engine interception point until unlisten or unload. Zero means unavailable or busy. Each point has one owner. Unhandled calls use the engine. Point, input and decision types are 1 push (PierEnginePush, bool allow), 2 visibility (PierVisibilityQuery, float override), 3 circuit (PierCircuitLink, bool keep), 4 recipients (PierPacketRecipient, bool include), 5 networking (`uint64_t` policy identity, bool defer within this batch), 6 player iteration (PierPlayerIteration, bool use validated snapshot), 7 chunk choice (PierChunkChoice, PierChunkSelection), 8 random tick (PierRandomTickAccess, no decision), 9 publication (PierPublishedChunk, bool park), 10 waypoint group (PierWaypointGroup, bool run), 11 waypoint style (PierWaypointView, PierWaypointStyle), 12 locator (PierLocatorPair, bool skip), and 13 frame (PierFrameBoundary, no decision). Native engine threads may invoke callbacks concurrently. Use only the borrowed operations off the server thread.

- Call: `api->engine_listen(mod, point, callback, user)`
- Parameters:
    - mod : `PierModHandle`
    - point : `int32_t`
    - callback : `PierEngineCb`
    - user : `void*`
- Return type: `uint64_t`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 264, counting from 0

### `engine_unlisten` {#engine_unlisten}

```c
bool (*engine_unlisten)(PierModHandle mod, uint64_t id);
```

Releases an owned engine registration. In-flight callbacks may complete. Returns false for an unknown ID.

- Call: `api->engine_unlisten(mod, id)`
- Parameters:
    - mod : `PierModHandle`
    - id : `uint64_t`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 265, counting from 0
- Callers in each binding:
    - Rust: [`EngineHook::close`](../rust/engine.md#EngineHook.close)
    - Go: [`Raw.EngineUnlisten`](../go/raw.md#Raw.EngineUnlisten)

### `chunk_cache_limits` {#chunk_cache_limits}

```c
bool (*chunk_cache_limits)(uint32_t* blending, uint32_t* existence);
```

Reads both native cache entry limits. Returns false when the host cannot identify both limits.

- Call: `api->chunk_cache_limits(blending, existence)`
- Parameters:
    - blending : `uint32_t*`
    - existence : `uint32_t*`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 266, counting from 0
- Callers in each binding:
    - Rust: [`game::engine::chunk_cache_limits`](../rust/engine.md#fn.chunk_cache_limits)
    - Go: [`Raw.ChunkCacheLimits`](../go/raw.md#Raw.ChunkCacheLimits)

### `chunk_cache_override` {#chunk_cache_override}

```c
bool (*chunk_cache_override)(PierModHandle mod, uint32_t blending, uint32_t existence, bool restore);
```

Overrides both limits together. Restore releases the owner and reinstates the previous limits. Returns false for unavailable limits, a conflicting owner or an invalid request.

- Call: `api->chunk_cache_override(mod, blending, existence, restore)`
- Parameters:
    - mod : `PierModHandle`
    - blending : `uint32_t`
    - existence : `uint32_t`
    - restore : `bool`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 267, counting from 0
- Callers in each binding:
    - Rust: [`SettingOverride::restore`](../rust/engine.md#SettingOverride.restore), [`game::engine::override_chunk_cache_limits`](../rust/engine.md#fn.override_chunk_cache_limits)
    - Go: [`Raw.ChunkCacheOverride`](../go/raw.md#Raw.ChunkCacheOverride)

### `worker_backlog` {#worker_backlog}

```c
bool (*worker_backlog)(float* seconds);
```

Reads the async worker pool backlog threshold in seconds. Returns false without a live pool.

- Call: `api->worker_backlog(seconds)`
- Parameters:
    - seconds : `float*`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 268, counting from 0
- Callers in each binding:
    - Rust: [`game::engine::worker_backlog`](../rust/engine.md#fn.worker_backlog)

### `worker_backlog_override` {#worker_backlog_override}

```c
bool (*worker_backlog_override)(PierModHandle mod, float seconds, bool restore);
```

Sets a finite nonnegative backlog threshold or restores the owned override. Unload releases ownership. Returns false if the pool or ownership is unavailable.

- Call: `api->worker_backlog_override(mod, seconds, restore)`
- Parameters:
    - mod : `PierModHandle`
    - seconds : `float`
    - restore : `bool`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 269, counting from 0
- Callers in each binding:
    - Rust: [`SettingOverride::restore`](../rust/engine.md#SettingOverride.restore), [`game::engine::override_worker_backlog`](../rust/engine.md#fn.override_worker_backlog)
    - Go: [`Raw.WorkerBacklogOverride`](../go/raw.md#Raw.WorkerBacklogOverride)

### `map_entity_trackers` {#map_entity_trackers}

```c
bool (*map_entity_trackers)(void* ctx, PierStrSink sink);
```

Lists entity tracker keys as JSON pairs of map ID and actor ID. Returns false without a server level or sink.

- Call: `api->map_entity_trackers(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 270, counting from 0
- Callers in each binding:
    - Rust: [`game::engine::map_trackers`](../rust/engine.md#fn.map_trackers)
    - Go: [`Raw.MapEntityTrackers`](../go/raw.md#Raw.MapEntityTrackers)

### `map_remove_entity_trackers` {#map_remove_entity_trackers}

```c
int64_t (*map_remove_entity_trackers)(PierActorId actor, bool single_map, int64_t map_id);
```

Removes matching entity tracker keys through the map data manager. With `single_map` set, searches only `map_id`. Returns the count removed or -1 when the level is unavailable.

- Call: `api->map_remove_entity_trackers(actor, single_map, map_id)`
- Parameters:
    - actor : `PierActorId`
    - single_map : `bool`
    - map_id : `int64_t`
- Return type: `int64_t`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 271, counting from 0
- Callers in each binding:
    - Rust: [`game::engine::remove_map_trackers`](../rust/engine.md#fn.remove_map_trackers)
    - Go: [`Raw.MapRemoveEntityTrackers`](../go/raw.md#Raw.MapRemoveEntityTrackers)

## Types {#types}

### `PierEngineVec3` {#PierEngineVec3}

```c
typedef struct PierEngineVec3
{
    float x, y, z;
} PierEngineVec3;
```

World-space coordinates carried by engine callbacks.

### `PierChunkPos` {#PierChunkPos}

```c
typedef struct PierChunkPos
{
    int32_t x, z;
} PierChunkPos;
```

Horizontal chunk coordinates.

### `PierEngineCell` {#PierEngineCell}

```c
typedef struct PierEngineCell
{
    int32_t x, y, z;
} PierEngineCell;
```

Integer block coordinates.

### `PierEnginePush` {#PierEnginePush}

```c
typedef struct PierEnginePush
{
    PierActorId owner, other;
    PierEngineVec3 delta;
    bool vector_push, owner_is_player, other_is_player, self_only;
} PierEnginePush;
```

An entity push. With `vector_push` set, delta is the applied impulse. Otherwise other is valid.

### `PierVisibilityQuery` {#PierVisibilityQuery}

```c
typedef struct PierVisibilityQuery
{
    int32_t dimension;
    PierEngineVec3 center, min, max;
    float result;
} PierVisibilityQuery;
```

A visibility query. result is negative before lookup and holds the native answer afterward.

### `PierCircuitLink` {#PierCircuitLink}

```c
typedef struct PierCircuitLink
{
    PierEngineCell source, target;
    bool present, pending_add;
} PierCircuitLink;
```

A pending circuit update and an associated component at target.

### `PierPacketRecipient` {#PierPacketRecipient}

```c
typedef struct PierPacketRecipient
{
    PierActorId actor, player;
    int32_t dimension, packet_id;
    uint32_t subclient;
    bool is_actor, tracking;
} PierPacketRecipient;
```

A potential packet recipient. Excluded players are omitted before this callback.

### `PierPlayerIteration` {#PierPlayerIteration}

```c
typedef struct PierPlayerIteration
{
    int32_t dimension;
    bool counting;
} PierPlayerIteration;
```

One player iteration or count. dimension is used only during iteration.

### `PierChunkChoice` {#PierChunkChoice}

```c
typedef struct PierChunkChoice
{
    uint64_t source, count;
    void* context;
    size_t (*copy_keys)(void* context, PierChunkPos* output, size_t capacity);
    uint64_t (*next_index)(void* context);
} PierChunkChoice;
```

A chunk choice. Source identifies a live source and may be reused after world shutdown. `copy_keys` writes up to capacity positions and returns the live map size. `next_index` draws from the native generator. Call either function only within this callback on its thread.

### `PierChunkSelection` {#PierChunkSelection}

```c
typedef struct PierChunkSelection
{
    int32_t action;
    PierChunkPos position;
} PierChunkSelection;
```

action 0 retains engine selection, 1 returns an empty result, 2 resolves a loaded chunk.

### `PierTickLocation` {#PierTickLocation}

```c
typedef struct PierTickLocation
{
    uint32_t subchunk;
    uint16_t index;
} PierTickLocation;
```

One local block index to prefetch. index packs x, z and y in three four-bit fields.

### `PierRandomTickAccess` {#PierRandomTickAccess}

```c
typedef struct PierRandomTickAccess
{
    uint32_t seed, layers, speed;
    void* context;
    void (*prefetch)(void* context, const PierTickLocation* locations, size_t count);
} PierRandomTickAccess;
```

A chunk after its spawn callback. The seed is sampled without advancing it. prefetch reads the supplied local indices in stages. Both the context and function expire on return.

### `PierPublishedChunk` {#PierPublishedChunk}

```c
typedef struct PierPublishedChunk
{
    PierActorId player;
    PierChunkPos center, position;
    int32_t dimension, chunk_dimension, state;
    uint32_t radius;
    bool parked, view_changed, biome_override;
} PierPublishedChunk;
```

A publisher's live or parked chunk. state 0 is outside the view, 1 loading, 2 sendable.

### `PierWaypointGroup` {#PierWaypointGroup}

```c
typedef struct PierWaypointGroup
{
    PierActorId viewer;
    bool unchanged, missing_player;
} PierWaypointGroup;
```

The manager's current locator bar and whether a live player still needs a waypoint.

### `PierWaypointTexture` {#PierWaypointTexture}

```c
typedef struct PierWaypointTexture
{
    int32_t lower, upper;
    bool bounded;
    float width, height;
} PierWaypointTexture;
```

One distance band and its native icon size. A missing upper bound leaves the band open.

### `PierWaypointView` {#PierWaypointView}

```c
typedef struct PierWaypointView
{
    PierActorId viewer;
    float distance;
    bool visible;
    const PierWaypointTexture* textures;
    size_t count;
} PierWaypointView;
```

A waypoint update for one viewer. Textures are borrowed during the callback.

### `PierWaypointStyle` {#PierWaypointStyle}

```c
typedef struct PierWaypointStyle
{
    int32_t action;
    size_t index;
    bool visible;
} PierWaypointStyle;
```

action 0 preserves native behavior, 1 clears the texture, 2 selects index. When handled, visibility is applied and the selected texture supplies the icon size.

### `PierSentLocation` {#PierSentLocation}

```c
typedef struct PierSentLocation
{
    int32_t kind;
    PierEngineVec3 position;
} PierSentLocation;
```

kind 0 has no entry, 1 is a hidden entry, 2 contains a position.

### `PierLocatorPair` {#PierLocatorPair}

```c
typedef struct PierLocatorPair
{
    int32_t phase, viewer_dimension, observed_dimension;
    uint64_t sender;
    PierActorId viewer, observed;
    bool has_data, spectator, has_position;
    void* context;
    bool (*should_send)(void* context, const PierSentLocation* previous);
    bool (*run)(void* context, const PierSentLocation* previous, PierSentLocation* result);
} PierLocatorPair;
```

Locator phases are 0 check, 1 hide, 2 hide complete and 3 gameplay user removed. The last two carry no callable context. For a pair, `should_send` runs the native movement test and run calls the native action once with an isolated sent-position entry. It restores the original sent map before returning the new entry. All pointers expire on return.

### `PierFrameBoundary` {#PierFrameBoundary}

```c
typedef struct PierFrameBoundary
{
    uint64_t frame, time_ns;
    uint32_t phase;
} PierFrameBoundary;
```

Frame boundaries use a monotonic clock. phase 0 starts an update, 1 starts a world tick, 2 completes it and 3 ends the update. A frame with zero ticks has only phases 0 and 3.

### `PierEngineCb` {#PierEngineCb}

```c
typedef void (*PierEngineCb)(void* user, const void* input, void* decision);
```

Synchronous engine callback. Input and decision types are selected by `engine_listen`. All objects and nested functions are borrowed for the dynamic extent of this call.

## `PierSysInfoProp` {#PierSysInfoProp}

| Name | Value | Description |
|---|---|---|
| <span id="PIER_SYS_OS_NAME"></span>`PIER_SYS_OS_NAME` | `0` | `sys_utils::getSystemName` |
| <span id="PIER_SYS_OS_VERSION"></span>`PIER_SYS_OS_VERSION` | `1` | `sys_utils::getSystemVersion` → string |
| <span id="PIER_SYS_LOCALE"></span>`PIER_SYS_LOCALE` | `2` | `sys_utils::getSystemLocaleCode` |
| <span id="PIER_SYS_LOCAL_TIME"></span>`PIER_SYS_LOCAL_TIME` | `3` | `sys_utils::getLocalTime` → SNBT {year,month,day,hour,minute,second,ms} |
| <span id="PIER_SYS_PROCESS_ID"></span>`PIER_SYS_PROCESS_ID` | `4` | the id of the server process |

## `PierServerInfoProp` {#PierServerInfoProp}

`server_info_str` keys.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_SRV_BDS_VERSION"></span>`PIER_SRV_BDS_VERSION` | `0` | Version string of the running game. |
| <span id="PIER_SRV_PROTOCOL_VERSION"></span>`PIER_SRV_PROTOCOL_VERSION` | `1` | Network protocol of the running host, independent of the save. |
| <span id="PIER_SRV_LEVEL_PROTOCOL_VERSION"></span>`PIER_SRV_LEVEL_PROTOCOL_VERSION` | `2` | Network protocol last written to the save. |
| <span id="PIER_SRV_GAME_SEM_VERSION"></span>`PIER_SRV_GAME_SEM_VERSION` | `3` | Game version of the running host as major.minor.patch. |
| <span id="PIER_SRV_LOADER_VERSION"></span>`PIER_SRV_LOADER_VERSION` | `4` | `ll::getLoaderVersion`, the running LeviLamina |
| <span id="PIER_SRV_LEVEL_NAME"></span>`PIER_SRV_LEVEL_NAME` | `5` | `LevelData::mLevelName`, the world name |
| <span id="PIER_SRV_IS_HARDCORE"></span>`PIER_SRV_IS_HARDCORE` | `6` | `LevelData::mIsHardcore`, "1" or "0" |
| <span id="PIER_SRV_WORLD_START_COUNT"></span>`PIER_SRV_WORLD_START_COUNT` | `7` | `LevelData::mWorldStartCount`, how many times the world was opened |
| <span id="PIER_SRV_EDUCATION_FEATURES"></span>`PIER_SRV_EDUCATION_FEATURES` | `8` | `LevelData::mEducationFeaturesEnabled`, "1" or "0" |
| <span id="PIER_SRV_CURRENT_SERVER_TICK"></span>`PIER_SRV_CURRENT_SERVER_TICK` | `9` | Decimal tick ID from the authoritative `Level::getCurrentServerTick`. |

## `PIER_ENGINE_*` {#PIER_ENGINE_PUSH-group}

| Name | Value | Description |
|---|---|---|
| <span id="PIER_ENGINE_PUSH"></span>`PIER_ENGINE_PUSH` | `1` |  |
| <span id="PIER_ENGINE_VISIBILITY"></span>`PIER_ENGINE_VISIBILITY` | `2` |  |
| <span id="PIER_ENGINE_CIRCUIT"></span>`PIER_ENGINE_CIRCUIT` | `3` |  |
| <span id="PIER_ENGINE_RECIPIENTS"></span>`PIER_ENGINE_RECIPIENTS` | `4` |  |
| <span id="PIER_ENGINE_NETWORKING"></span>`PIER_ENGINE_NETWORKING` | `5` |  |
| <span id="PIER_ENGINE_PLAYERS"></span>`PIER_ENGINE_PLAYERS` | `6` |  |
| <span id="PIER_ENGINE_CHUNK_CHOICE"></span>`PIER_ENGINE_CHUNK_CHOICE` | `7` |  |
| <span id="PIER_ENGINE_RANDOM_TICKS"></span>`PIER_ENGINE_RANDOM_TICKS` | `8` |  |
| <span id="PIER_ENGINE_PUBLISHER"></span>`PIER_ENGINE_PUBLISHER` | `9` |  |
| <span id="PIER_ENGINE_WAYPOINT_GROUP"></span>`PIER_ENGINE_WAYPOINT_GROUP` | `10` |  |
| <span id="PIER_ENGINE_WAYPOINT_STYLE"></span>`PIER_ENGINE_WAYPOINT_STYLE` | `11` |  |
| <span id="PIER_ENGINE_LOCATOR"></span>`PIER_ENGINE_LOCATOR` | `12` |  |
| <span id="PIER_ENGINE_FRAME"></span>`PIER_ENGINE_FRAME` | `13` |  |
