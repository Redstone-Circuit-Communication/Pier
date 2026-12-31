# Go: Raw: one typed method per slot

## Variables {#variables}

### `Raw` {#Raw}

```go
var Raw RawAPI
```

Raw is the typed slot layer. Prefer the facades of this package where one exists.

## `RawAPI` {#RawAPI}

```go
type RawAPI struct{}
type RawAPI struct{}
```

RawAPI reaches every slot without a callback, typed in Go and gated: a slot the host lacks is a \*NotProvidedError. A result means what abi.h says it means; the rest of the package builds the interpreted API on top of it. Use it through Raw.

## Core: entry point, logging and tasks {#raw-core}

### `Raw.Log` {#Raw.Log}

```go
func (RawAPI) Log(level int32, msg string) error
```

Log calls the log slot.

Log a message through the mod's own LeviLamina logger. level: -1=Off, 0=Fatal, 1=Error, 2=Warn, 3=Info, 4=Debug, 5=Trace (mirrors `ll::io::LogLevel`). Thread-safe.

- Parameters:
    - level : `int32`
    - msg : `string`
- Return type: `error`
- Slots: [`log`](../cpp/core.md#log)

### `Raw.GamingStatus` {#Raw.GamingStatus}

```go
func (RawAPI) GamingStatus() (int32, error)
```

GamingStatus calls the `gaming_status` slot.

Current gaming status: 0=Default, 1=Starting, 2=Running, 3=Stopping (mirrors `ll::GamingStatus`). Thread-safe.

- Return type: `(int32, error)`
- Slots: [`gaming_status`](../cpp/core.md#gaming_status)

### `Raw.ScheduleCancel` {#Raw.ScheduleCancel}

```go
func (RawAPI) ScheduleCancel(taskId uint64) (bool, error)
```

ScheduleCancel calls the `schedule_cancel` slot.

Drop a task scheduled by this mod if it has not run yet. Returns true if a pending task was actually dropped, and its `release` is called before this returns. Safe to call from any thread and from inside another task.

- Parameters:
    - taskId : `uint64`
- Return type: `(bool, error)`
- Slots: [`schedule_cancel`](../cpp/core.md#schedule_cancel)

### `Raw.SchedulePendingCount` {#Raw.SchedulePendingCount}

```go
func (RawAPI) SchedulePendingCount() (uint32, error)
```

SchedulePendingCount calls the `schedule_pending_count` slot.

Number of tasks this mod still has pending. Intended for a mod to assert it has drained its own work in `on_disable` / `on_unload`, which is a precondition for being marked "`reload_safe`" in its manifest.

- Return type: `(uint32, error)`
- Slots: [`schedule_pending_count`](../cpp/core.md#schedule_pending_count)

### `Raw.TableLayout` {#Raw.TableLayout}

```go
func (RawAPI) TableLayout(tableSize uint32) (uint32, error)
```

TableLayout calls the `table_layout` slot.

The fingerprint of this host's PierApi cut to its first `table_size` bytes, computed as `PIER_ABI_TABLE_LAYOUT` is; 0 when that is not where the released table or a slot added to it ends. A mod that was built against added slots asks for its own sizeof(PierApi) at load, after `struct_size` and before it calls one of them, and refuses the host unless the answer is its `PIER_ABI_TABLE_LAYOUT`. Thread-safe.

- Parameters:
    - tableSize : `uint32`
- Return type: `(uint32, error)`
- Slots: [`table_layout`](../cpp/core.md#table_layout)

## Events {#raw-events}

### `Raw.UnsubscribeEvent` {#Raw.UnsubscribeEvent}

```go
func (RawAPI) UnsubscribeEvent(listener ListenerHandle) (bool, error)
```

UnsubscribeEvent calls the `unsubscribe_event` slot.

Remove a listener previously returned by `subscribe_event`. Server thread only.

- Parameters:
    - listener : `ListenerHandle`
- Return type: `(bool, error)`
- Slots: [`unsubscribe_event`](../cpp/events.md#unsubscribe_event)

### `Raw.ListEvents` {#Raw.ListEvents}

```go
func (RawAPI) ListEvents() ([]string, error)
```

ListEvents calls the `list_events` slot.

Enumerate all currently registered event ids. Server thread only.

- Return type: `([]string, error)`
- Slots: [`list_events`](../cpp/events.md#list_events)

### `Raw.ListEventsChecked` {#Raw.ListEventsChecked}

```go
func (RawAPI) ListEventsChecked() ([]string, bool, error)
```

ListEventsChecked calls the `list_events_checked` slot.

Enumerate event IDs on the server thread. False means enumeration did not finish; discard even IDs already delivered to the sink. An empty successful list is valid.

- Return type: `([]string, bool, error)`
- Slots: [`list_events_checked`](../cpp/events.md#list_events_checked)

## Commands {#raw-commands}

### `Raw.RegisterCommandEnum` {#Raw.RegisterCommandEnum}

```go
func (RawAPI) RegisterCommandEnum(name string, valuesSnbt string) (bool, error)
```

RegisterCommandEnum calls the `register_command_enum` slot.

`values_snbt` = {values:\[\["name",1L\],…\]}  → tryRegisterRuntimeEnum.

- Parameters:
    - name : `string`
    - valuesSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`register_command_enum`](../cpp/commands.md#register_command_enum)

### `Raw.RegisterCommandSoftEnum` {#Raw.RegisterCommandSoftEnum}

```go
func (RawAPI) RegisterCommandSoftEnum(name string, valuesSnbt string) (bool, error)
```

RegisterCommandSoftEnum calls the `register_command_soft_enum` slot.

`values_snbt` = {values:\["a","b"\]}         → tryRegisterSoftEnum.

- Parameters:
    - name : `string`
    - valuesSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`register_command_soft_enum`](../cpp/commands.md#register_command_soft_enum)

### `Raw.UpdateCommandSoftEnum` {#Raw.UpdateCommandSoftEnum}

```go
func (RawAPI) UpdateCommandSoftEnum(name string, op int32, valuesSnbt string) (bool, error)
```

UpdateCommandSoftEnum calls the `update_command_soft_enum` slot.

op: 0=set 1=add 2=remove.

- Parameters:
    - name : `string`
    - op : `int32`
    - valuesSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`update_command_soft_enum`](../cpp/commands.md#update_command_soft_enum)

## Server, ticks and system information {#raw-server}

### `Raw.GetCurrentTick` {#Raw.GetCurrentTick}

```go
func (RawAPI) GetCurrentTick() (uint64, error)
```

GetCurrentTick calls the `get_current_tick` slot.

Current server tick (the tickID from `Level::getCurrentTick()`). Returns 0 when the level is not ready. Server thread only.

- Return type: `(uint64, error)`
- Slots: [`get_current_tick`](../cpp/server.md#get_current_tick)

### `Raw.GetTickDeltaTime` {#Raw.GetTickDeltaTime}

```go
func (RawAPI) GetTickDeltaTime() (float64, error)
```

GetTickDeltaTime calls the `get_tick_delta_time` slot.

Wall-clock period of the last frame in seconds (mTickDeltaTime; 0.05 at 20 TPS). It includes the sleep the server inserts to hold 20 Hz, so it is not the time spent computing a tick and its reciprocal is not a tick rate: it is one noisy sample of the frame rate. For TPS and MSPT use `get_tps` and `get_mspt`. Returns -1.0 if unavailable. Server thread only.

- Return type: `(float64, error)`
- Slots: [`get_tick_delta_time`](../cpp/server.md#get_tick_delta_time)

### `Raw.GetPlayerCount` {#Raw.GetPlayerCount}

```go
func (RawAPI) GetPlayerCount() (int32, error)
```

GetPlayerCount calls the `get_player_count` slot.

Number of currently connected players (`Level::getActivePlayerCount()`). Server thread only.

- Return type: `(int32, error)`
- Slots: [`get_player_count`](../cpp/server.md#get_player_count)

### `Raw.GetSimPaused` {#Raw.GetSimPaused}

```go
func (RawAPI) GetSimPaused() (bool, error)
```

GetSimPaused calls the `get_sim_paused` slot.

Whether the simulation is currently paused (`Level::getSimPaused()`). Server thread only.

- Return type: `(bool, error)`
- Slots: [`get_sim_paused`](../cpp/server.md#get_sim_paused)

### `Raw.SysInfoStr` {#Raw.SysInfoStr}

```go
func (RawAPI) SysInfoStr(prop int32) ([]string, bool, error)
```

SysInfoStr calls the `sys_info_str` slot.

System info: THREAD-SAFE (plain OS calls).

- Parameters:
    - prop : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`sys_info_str`](../cpp/server.md#sys_info_str)

### `Raw.SysGetEnv` {#Raw.SysGetEnv}

```go
func (RawAPI) SysGetEnv(name string) ([]string, bool, error)
```

SysGetEnv calls the `sys_get_env` slot.

- Parameters:
    - name : `string`
- Return type: `([]string, bool, error)`
- Slots: [`sys_get_env`](../cpp/server.md#sys_get_env)

### `Raw.SysSetEnv` {#Raw.SysSetEnv}

```go
func (RawAPI) SysSetEnv(name string, value string) (bool, error)
```

SysSetEnv calls the `sys_set_env` slot.

- Parameters:
    - name : `string`
    - value : `string`
- Return type: `(bool, error)`
- Slots: [`sys_set_env`](../cpp/server.md#sys_set_env)

### `Raw.SysIsWine` {#Raw.SysIsWine}

```go
func (RawAPI) SysIsWine() (bool, error)
```

SysIsWine calls the `sys_is_wine` slot.

- Return type: `(bool, error)`
- Slots: [`sys_is_wine`](../cpp/server.md#sys_is_wine)

### `Raw.ServerInfoStr` {#Raw.ServerInfoStr}

```go
func (RawAPI) ServerInfoStr(prop int32) ([]string, bool, error)
```

ServerInfoStr calls the `server_info_str` slot.

- Parameters:
    - prop : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`server_info_str`](../cpp/server.md#server_info_str)

### `Raw.TickFreeze` {#Raw.TickFreeze}

```go
func (RawAPI) TickFreeze(on bool) (bool, error)
```

TickFreeze calls the `tick_freeze` slot.

Tick control (additive, gated by `struct_size`). Backed by a bridge-owned detour on `Level::tick`, installed lazily on the first control call and left in place (idle cost: one predictable branch per frame — a control call can arrive from a command handler that is executing INSIDE the tick, where unpatching would not be safe). Server thread only. While frozen, mobs/blocks/redstone/time stop; players can still move and chat (movement is client-authoritative, network runs outside the level tick).

- Parameters:
    - on : `bool`
- Return type: `(bool, error)`
- Slots: [`tick_freeze`](../cpp/server.md#tick_freeze)

### `Raw.TickStep` {#Raw.TickStep}

```go
func (RawAPI) TickStep(n uint32) (bool, error)
```

TickStep calls the `tick_step` slot.

Only while frozen: queue exactly n extra frames. False if not frozen or n == 0.

- Parameters:
    - n : `uint32`
- Return type: `(bool, error)`
- Slots: [`tick_step`](../cpp/server.md#tick_step)

### `Raw.TickWarp` {#Raw.TickWarp}

```go
func (RawAPI) TickWarp(factor float64) (bool, error)
```

TickWarp calls the `tick_warp` slot.

0 &lt; factor &lt;= 100. Fractional = slow motion (accumulator), 1.0 restores normal.

- Parameters:
    - factor : `float64`
- Return type: `(bool, error)`
- Slots: [`tick_warp`](../cpp/server.md#tick_warp)

### `Raw.ProfileBegin` {#Raw.ProfileBegin}

```go
func (RawAPI) ProfileBegin(ticks uint32) (bool, error)
```

ProfileBegin calls the `profile_begin` slot.

Arm a window of `ticks` level ticks (1..12000). False if 0, too big, or already sampling.

- Parameters:
    - ticks : `uint32`
- Return type: `(bool, error)`
- Slots: [`profile_begin`](../cpp/server.md#profile_begin)

### `Raw.ProfileTake` {#Raw.ProfileTake}

```go
func (RawAPI) ProfileTake() ([]string, bool, error)
```

ProfileTake calls the `profile_take` slot.

Poll for the finished report. False while sampling / nothing armed; true exactly once per window, sinking one SNBT report: {ticks:N, buckets:{`level_tick`:{us,calls}, `dimension_tick`:{…}, redstone:{…}, `chunk_blocks`:{…}, `block_entities`:{…}}}. Bucket times are INCLUSIVE (nested subsystems), report side by side, don't sum.

- Return type: `([]string, bool, error)`
- Slots: [`profile_take`](../cpp/server.md#profile_take)

### `Raw.GetTps` {#Raw.GetTps}

```go
func (RawAPI) GetTps(windowSeconds int32) (float64, error)
```

GetTps calls the `get_tps` slot.

Ticks per second over the last `window_seconds` (1..60, clipped) of wall clock: the number of `Level::tick` calls that really ran divided by elapsed time. Stays correct under the tick warp (reads above 20), the tick freeze (reads 0) and lag (reads below 20). Returns -1.0 before the first frame has been sampled. Server thread only.

- Parameters:
    - windowSeconds : `int32`
- Return type: `(float64, error)`
- Slots: [`get_tps`](../cpp/server.md#get_tps)

### `Raw.GetMspt` {#Raw.GetMspt}

```go
func (RawAPI) GetMspt(windowSeconds int32) (float64, error)
```

GetMspt calls the `get_mspt` slot.

Milliseconds spent inside `Level::tick` per tick, averaged over the last `window_seconds` (1..60, clipped). This is the time the server computes, excluding the idle sleep between frames; a healthy server reads a few milliseconds and only approaches 50 when saturated. Returns -1.0 when no tick ran in the window. Server thread only.

- Parameters:
    - windowSeconds : `int32`
- Return type: `(float64, error)`
- Slots: [`get_mspt`](../cpp/server.md#get_mspt)

### `Raw.GetModsRoot` {#Raw.GetModsRoot}

```go
func (RawAPI) GetModsRoot() ([]string, bool, error)
```

GetModsRoot calls the `get_mods_root` slot.

Returns the mods root directory path, such as "C:\\BDS\\mods" on Windows. This is the directory where LeviLamina loads mods from (`ll::mod::getModsRoot()`).

- Return type: `([]string, bool, error)`
- Slots: [`get_mods_root`](../cpp/server.md#get_mods_root)

### `Raw.ListLoadedMods` {#Raw.ListLoadedMods}

```go
func (RawAPI) ListLoadedMods() ([]string, bool, error)
```

ListLoadedMods calls the `list_loaded_mods` slot.

Enumerates all currently loaded pier mods. For each mod, calls sink with SNBT containing {name:"`mod_name`",version:"1.0.0",dir:"C:/BDS/mods/`mod_name`"}.

- Return type: `([]string, bool, error)`
- Slots: [`list_loaded_mods`](../cpp/server.md#list_loaded_mods)

### `Raw.SimulationSetScale` {#Raw.SimulationSetScale}

```go
func (RawAPI) SimulationSetScale(scale float32) (bool, error)
```

SimulationSetScale calls the `simulation_set_scale` slot.

Sets the engine simulation multiplier. Zero stops simulation time. The pause switch is independent.

- Parameters:
    - scale : `float32`
- Return type: `(bool, error)`
- Slots: [`simulation_set_scale`](../cpp/server.md#simulation_set_scale)

### `Raw.SimulationSetPaused` {#Raw.SimulationSetPaused}

```go
func (RawAPI) SimulationSetPaused(paused bool) (bool, error)
```

SimulationSetPaused calls the `simulation_set_paused` slot.

Sets the engine simulation pause switch.

- Parameters:
    - paused : `bool`
- Return type: `(bool, error)`
- Slots: [`simulation_set_paused`](../cpp/server.md#simulation_set_paused)

### `Raw.SimulationStep` {#Raw.SimulationStep}

```go
func (RawAPI) SimulationStep(ticks int32) (bool, error)
```

SimulationStep calls the `simulation_step` slot.

Replaces the simulation timer stepping count with a positive number of ticks.

- Parameters:
    - ticks : `int32`
- Return type: `(bool, error)`
- Slots: [`simulation_step`](../cpp/server.md#simulation_step)

### `Raw.ProfileBeginDetailed` {#Raw.ProfileBeginDetailed}

```go
func (RawAPI) ProfileBeginDetailed(ticks uint32) (bool, error)
```

ProfileBeginDetailed calls the `profile_begin_detailed` slot.

Starts a profile window with per-tick times, chunk and queue attribution, actor names and subsystem totals. Consumes the same report as `profile_take`.

- Parameters:
    - ticks : `uint32`
- Return type: `(bool, error)`
- Slots: [`profile_begin_detailed`](../cpp/server.md#profile_begin_detailed)

### `Raw.SetBlockTickLimit` {#Raw.SetBlockTickLimit}

```go
func (RawAPI) SetBlockTickLimit(limit int32) (bool, error)
```

SetBlockTickLimit calls the `set_block_tick_limit` slot.

Overrides the maximum entries drained per block queue call. A nonnegative limit has one owner. Pass -1 to restore vanilla or unload the owner.

- Parameters:
    - limit : `int32`
- Return type: `(bool, error)`
- Slots: [`set_block_tick_limit`](../cpp/server.md#set_block_tick_limit)

### `Raw.LastServerTickNs` {#Raw.LastServerTickNs}

```go
func (RawAPI) LastServerTickNs() (uint64, error)
```

LastServerTickNs calls the `last_server_tick_ns` slot.

Last server tick duration recorded by the engine profiler, in nanoseconds.

- Return type: `(uint64, error)`
- Slots: [`last_server_tick_ns`](../cpp/server.md#last_server_tick_ns)

### `Raw.ProfileBeginDetailedWith` {#Raw.ProfileBeginDetailedWith}

```go
func (RawAPI) ProfileBeginDetailedWith(ticks uint32, omitFirstChunkSpawn bool) (bool, error)
```

ProfileBeginDetailedWith calls the `profile_begin_detailed_with` slot.

Starts detailed sampling for 1 to 12000 server ticks. A busy sampler or an invalid window returns false. If `omit_first_chunk_spawn` is true, the first spawner call in each sampled chunk tick is skipped and block work is timed from that call to the next queue drain. Normal spawning resumes at the end of the window or on caller unload. A completed report includes `queue_peaks` with dim, x, z and entries for the first pending block. Read the result with `profile_take` on the server thread.

- Parameters:
    - ticks : `uint32`
    - omitFirstChunkSpawn : `bool`
- Return type: `(bool, error)`
- Slots: [`profile_begin_detailed_with`](../cpp/server.md#profile_begin_detailed_with)

### `Raw.EngineUnlisten` {#Raw.EngineUnlisten}

```go
func (RawAPI) EngineUnlisten(id uint64) (bool, error)
```

EngineUnlisten calls the `engine_unlisten` slot.

Releases an owned engine registration. In-flight callbacks may complete. Returns false for an unknown ID.

- Parameters:
    - id : `uint64`
- Return type: `(bool, error)`
- Slots: [`engine_unlisten`](../cpp/server.md#engine_unlisten)

### `Raw.ChunkCacheLimits` {#Raw.ChunkCacheLimits}

```go
func (RawAPI) ChunkCacheLimits() (uint32, uint32, bool, error)
```

ChunkCacheLimits calls the `chunk_cache_limits` slot.

Reads both native cache entry limits. Returns false when the host cannot identify both limits.

- Return type: `(uint32, uint32, bool, error)`
- Slots: [`chunk_cache_limits`](../cpp/server.md#chunk_cache_limits)

### `Raw.ChunkCacheOverride` {#Raw.ChunkCacheOverride}

```go
func (RawAPI) ChunkCacheOverride(blending uint32, existence uint32, restore bool) (bool, error)
```

ChunkCacheOverride calls the `chunk_cache_override` slot.

Overrides both limits together. Restore releases the owner and reinstates the previous limits. Returns false for unavailable limits, a conflicting owner or an invalid request.

- Parameters:
    - blending : `uint32`
    - existence : `uint32`
    - restore : `bool`
- Return type: `(bool, error)`
- Slots: [`chunk_cache_override`](../cpp/server.md#chunk_cache_override)

### `Raw.WorkerBacklogOverride` {#Raw.WorkerBacklogOverride}

```go
func (RawAPI) WorkerBacklogOverride(seconds float32, restore bool) (bool, error)
```

WorkerBacklogOverride calls the `worker_backlog_override` slot.

Sets a finite nonnegative backlog threshold or restores the owned override. Unload releases ownership. Returns false if the pool or ownership is unavailable.

- Parameters:
    - seconds : `float32`
    - restore : `bool`
- Return type: `(bool, error)`
- Slots: [`worker_backlog_override`](../cpp/server.md#worker_backlog_override)

### `Raw.MapEntityTrackers` {#Raw.MapEntityTrackers}

```go
func (RawAPI) MapEntityTrackers() ([]string, bool, error)
```

MapEntityTrackers calls the `map_entity_trackers` slot.

Lists entity tracker keys as JSON pairs of map ID and actor ID. Returns false without a server level or sink.

- Return type: `([]string, bool, error)`
- Slots: [`map_entity_trackers`](../cpp/server.md#map_entity_trackers)

### `Raw.MapRemoveEntityTrackers` {#Raw.MapRemoveEntityTrackers}

```go
func (RawAPI) MapRemoveEntityTrackers(actor ActorID, singleMap bool, mapId int64) (int64, error)
```

MapRemoveEntityTrackers calls the `map_remove_entity_trackers` slot.

Removes matching entity tracker keys through the map data manager. With `single_map` set, searches only `map_id`. Returns the count removed or -1 when the level is unavailable.

- Parameters:
    - actor : `ActorID`
    - singleMap : `bool`
    - mapId : `int64`
- Return type: `(int64, error)`
- Slots: [`map_remove_entity_trackers`](../cpp/server.md#map_remove_entity_trackers)

### `Raw.ModDir` {#Raw.ModDir}

```go
func (RawAPI) ModDir(which int32) ([]string, bool, error)
```

ModDir calls the `mod_dir` slot.

Sinks one directory of `mod`, a PIER\_DIR\_\* value, as LeviLamina keeps it for that mod: where its manifest is, and its data, config and lang directories under it. A mod finds its files here and never builds the path from a folder name, which LeviLamina has changed before. The directory may not exist yet; the mod creates it. False for an unknown `which` or a handle that is not a loaded mod.

- Parameters:
    - which : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`mod_dir`](../cpp/server.md#mod_dir)

## World {#raw-world}

### `Raw.SpawnParticle` {#Raw.SpawnParticle}

```go
func (RawAPI) SpawnParticle(dimension int32, effectName string, x float64, y float64, z float64) (bool, error)
```

SpawnParticle calls the `spawn_particle` slot.

Spawn a particle effect at a world coordinate. Used to outline a selection box edge-by-edge. Server thread only. Returns false if the level/dimension is not ready. dimension   : 0 = overworld, 1 = nether, 2 = the end. `effect_name` : e.g. "minecraft:`basic_flame_particle`" or "minecraft:`redstone_wire_dust_particle`".

- Parameters:
    - dimension : `int32`
    - effectName : `string`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `(bool, error)`
- Slots: [`spawn_particle`](../cpp/world.md#spawn_particle)

### `Raw.SetBlock` {#Raw.SetBlock}

```go
func (RawAPI) SetBlock(dim int32, x int32, y int32, z int32, blockSpec string) (bool, error)
```

SetBlock calls the `set_block` slot.

Place a block natively (`BlockSource::setBlock`, DEFAULT update flags). `block_spec` = "minecraft:stone" / "stone" (default state) or a full {name,states,...} SNBT. Unknown names fail instead of placing a placeholder.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - blockSpec : `string`
- Return type: `(bool, error)`
- Slots: [`set_block`](../cpp/world.md#set_block)

### `Raw.GetTime` {#Raw.GetTime}

```go
func (RawAPI) GetTime() (int64, bool, error)
```

GetTime calls the `get_time` slot.

World time (`Level::getTime`).

- Return type: `(int64, bool, error)`
- Slots: [`get_time`](../cpp/world.md#get_time)

### `Raw.SetTime` {#Raw.SetTime}

```go
func (RawAPI) SetTime(t int64) (bool, error)
```

SetTime calls the `set_time` slot.

Set world time natively (`Level::setTime`).

- Parameters:
    - t : `int64`
- Return type: `(bool, error)`
- Slots: [`set_time`](../cpp/world.md#set_time)

### `Raw.SetWeather` {#Raw.SetWeather}

```go
func (RawAPI) SetWeather(weather int32) (bool, error)
```

SetWeather calls the `set_weather` slot.

0=clear 1=rain 2=thunder, native (`Level::updateWeather`).

- Parameters:
    - weather : `int32`
- Return type: `(bool, error)`
- Slots: [`set_weather`](../cpp/world.md#set_weather)

### `Raw.Explode` {#Raw.Explode}

```go
func (RawAPI) Explode(dim int32, x float64, y float64, z float64, radius float32, maxResistance float32, source ActorID, fire bool, breaksBlocks bool, allowUnderwater bool) (bool, error)
```

Explode calls the explode slot.

`Level::explode`. source may be 0 (no source actor).

- Parameters:
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
    - radius : `float32`
    - maxResistance : `float32`
    - source : `ActorID`
    - fire : `bool`
    - breaksBlocks : `bool`
    - allowUnderwater : `bool`
- Return type: `(bool, error)`
- Slots: [`explode`](../cpp/world.md#explode)

### `Raw.GetDifficulty` {#Raw.GetDifficulty}

```go
func (RawAPI) GetDifficulty() (int32, bool, error)
```

GetDifficulty calls the `get_difficulty` slot.

Server / world-level settings.

- Return type: `(int32, bool, error)`
- Slots: [`get_difficulty`](../cpp/world.md#get_difficulty)

### `Raw.SetDifficulty` {#Raw.SetDifficulty}

```go
func (RawAPI) SetDifficulty(d int32) (bool, error)
```

SetDifficulty calls the `set_difficulty` slot.

- Parameters:
    - d : `int32`
- Return type: `(bool, error)`
- Slots: [`set_difficulty`](../cpp/world.md#set_difficulty)

### `Raw.GetSeed` {#Raw.GetSeed}

```go
func (RawAPI) GetSeed() (int64, bool, error)
```

GetSeed calls the `get_seed` slot.

- Return type: `(int64, bool, error)`
- Slots: [`get_seed`](../cpp/world.md#get_seed)

### `Raw.GameRuleGet` {#Raw.GameRuleGet}

```go
func (RawAPI) GameRuleGet(name string) ([]string, bool, error)
```

GameRuleGet calls the `game_rule_get` slot.

out sink receives SNBT {type:"bool"|"int"|"float", value:…}; false if unknown rule.

- Parameters:
    - name : `string`
- Return type: `([]string, bool, error)`
- Slots: [`game_rule_get`](../cpp/world.md#game_rule_get)

### `Raw.GameRuleSet` {#Raw.GameRuleSet}

```go
func (RawAPI) GameRuleSet(name string, value string) (bool, error)
```

GameRuleSet calls the `game_rule_set` slot.

Sets a game rule, named in any case, for the server and its clients. `value` is true or false, a number, or a word the rule has for one of its numbers, as playerWaypoints has off and everyone. False for an unknown rule and for a value the rule does not take.

- Parameters:
    - name : `string`
    - value : `string`
- Return type: `(bool, error)`
- Slots: [`game_rule_set`](../cpp/world.md#game_rule_set)

### `Raw.SpawnParticleFor` {#Raw.SpawnParticleFor}

```go
func (RawAPI) SpawnParticleFor(sel PlayerSel, dimension int32, effectName string, x float64, y float64, z float64) (bool, error)
```

SpawnParticleFor calls the `spawn_particle_for` slot.

Per-player particle packet (additive, gated by `struct_size`). Sends a SpawnParticleEffectPacket ONLY to the resolved player (`Player::sendNetworkPacket`) instead of `Level::spawnParticleEffect`'s dimension-wide broadcast — other clients never receive it. `dimension` is the vanilla dimension id carried in the packet; pass the dimension the coordinates refer to (normally the player's own — clients don't render particles for another dimension). False if the player is offline / can't be resolved.

- Parameters:
    - sel : `PlayerSel`
    - dimension : `int32`
    - effectName : `string`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `(bool, error)`
- Slots: [`spawn_particle_for`](../cpp/world.md#spawn_particle_for)

### `Raw.Villages` {#Raw.Villages}

```go
func (RawAPI) Villages(dimension int32) ([]string, error)
```

Villages calls the villages slot.

Enumerate villages in a dimension. Each: {uuid, center:\[x,y,z\], bounds:{min,max}, `poi_count`}.

- Parameters:
    - dimension : `int32`
- Return type: `([]string, error)`
- Slots: [`villages`](../cpp/world.md#villages)

### `Raw.StructuresNear` {#Raw.StructuresNear}

```go
func (RawAPI) StructuresNear(dimension int32, x int32, y int32, z int32, radius int32) ([]string, error)
```

StructuresNear calls the `structures_near` slot.

Hardcoded spawn areas (nether fortress / witch hut / ocean monument / pillager outpost) whose chunks intersect a radius around (x,y,z). Each: {type, bounds:{min,max}}. Only LOADED chunks are inspected — a read-only query never force-loads.

- Parameters:
    - dimension : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - radius : `int32`
- Return type: `([]string, error)`
- Slots: [`structures_near`](../cpp/world.md#structures_near)

### `Raw.LevelGetBiome` {#Raw.LevelGetBiome}

```go
func (RawAPI) LevelGetBiome(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

LevelGetBiome calls the `level_get_biome` slot.

Level: biome, spawn, save, weather, path, sleep (dedicated fns)

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`level_get_biome`](../cpp/world.md#level_get_biome)

### `Raw.LevelGetDefaultSpawn` {#Raw.LevelGetDefaultSpawn}

```go
func (RawAPI) LevelGetDefaultSpawn() (int32, int32, int32, bool, error)
```

LevelGetDefaultSpawn calls the `level_get_default_spawn` slot.

- Return type: `(int32, int32, int32, bool, error)`
- Slots: [`level_get_default_spawn`](../cpp/world.md#level_get_default_spawn)

### `Raw.LevelSetDefaultSpawn` {#Raw.LevelSetDefaultSpawn}

```go
func (RawAPI) LevelSetDefaultSpawn(x int32, y int32, z int32) (bool, error)
```

LevelSetDefaultSpawn calls the `level_set_default_spawn` slot.

- Parameters:
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `(bool, error)`
- Slots: [`level_set_default_spawn`](../cpp/world.md#level_set_default_spawn)

### `Raw.LevelSave` {#Raw.LevelSave}

```go
func (RawAPI) LevelSave() (bool, error)
```

LevelSave calls the `level_save` slot.

- Return type: `(bool, error)`
- Slots: [`level_save`](../cpp/world.md#level_save)

### `Raw.LevelGetSleepStatus` {#Raw.LevelGetSleepStatus}

```go
func (RawAPI) LevelGetSleepStatus() ([]string, bool, error)
```

LevelGetSleepStatus calls the `level_get_sleep_status` slot.

SNBT {sleeping, `total_players`, `active_sleeping`}

- Return type: `([]string, bool, error)`
- Slots: [`level_get_sleep_status`](../cpp/world.md#level_get_sleep_status)

### `Raw.LevelUpdateWeather` {#Raw.LevelUpdateWeather}

```go
func (RawAPI) LevelUpdateWeather(rainLevel float32, rainTime int32, lightningLevel float32, lightningTime int32) (bool, error)
```

LevelUpdateWeather calls the `level_update_weather` slot.

- Parameters:
    - rainLevel : `float32`
    - rainTime : `int32`
    - lightningLevel : `float32`
    - lightningTime : `int32`
- Return type: `(bool, error)`
- Slots: [`level_update_weather`](../cpp/world.md#level_update_weather)

### `Raw.LevelFindPath` {#Raw.LevelFindPath}

```go
func (RawAPI) LevelFindPath(id ActorID, x int32, y int32, z int32) ([]string, bool, error)
```

LevelFindPath calls the `level_find_path` slot.

Preview a route without moving the actor. SNBT {nodes:\[{x,y,z},…\], reached:1b/0b}; partial or empty routes report false in reached. The slot itself returns false for actors without navigation.

- Parameters:
    - id : `ActorID`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`level_find_path`](../cpp/world.md#level_find_path)

### `Raw.LevelDeleteChunkKeys` {#Raw.LevelDeleteChunkKeys}

```go
func (RawAPI) LevelDeleteChunkKeys(dim int32, chunkX int32, chunkZ int32) (int32, error)
```

LevelDeleteChunkKeys calls the `level_delete_chunk_keys` slot.

Delete the persisted keys of one unloaded chunk. Returns the number of deleted keys, zero for an absent chunk, or -1 if the chunk is loaded or storage is unavailable.

- Parameters:
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- Return type: `(int32, error)`
- Slots: [`level_delete_chunk_keys`](../cpp/world.md#level_delete_chunk_keys)

### `Raw.LevelChunksLoaded` {#Raw.LevelChunksLoaded}

```go
func (RawAPI) LevelChunksLoaded(dim int32, minX int32, minZ int32, maxX int32, maxZ int32) (int32, error)
```

LevelChunksLoaded calls the `level_chunks_loaded` slot.

Are the chunks covering \[min..max\] currently loaded in memory?

- Parameters:
    - dim : `int32`
    - minX : `int32`
    - minZ : `int32`
    - maxX : `int32`
    - maxZ : `int32`
- Return type: `(int32, error)`
- Slots: [`level_chunks_loaded`](../cpp/world.md#level_chunks_loaded)

### `Raw.LevelChunkKeys` {#Raw.LevelChunkKeys}

```go
func (RawAPI) LevelChunkKeys(dim int32, chunkX int32, chunkZ int32) ([]string, int32, error)
```

LevelChunkKeys calls the `level_chunk_keys` slot.

Report each full binary save key for one chunk and dimension. The view is borrowed for the duration of the sink call. Returns the number of keys reported, or -1 if the save layer is unavailable.

- Parameters:
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- Return type: `([]string, int32, error)`
- Slots: [`level_chunk_keys`](../cpp/world.md#level_chunk_keys)

### `Raw.LevelDeleteKey` {#Raw.LevelDeleteKey}

```go
func (RawAPI) LevelDeleteKey(key string) (bool, error)
```

LevelDeleteKey calls the `level_delete_key` slot.

Delete one chunk-category key, verbatim.

- Parameters:
    - key : `string`
- Return type: `(bool, error)`
- Slots: [`level_delete_key`](../cpp/world.md#level_delete_key)

### `Raw.LevelSetBiome` {#Raw.LevelSetBiome}

```go
func (RawAPI) LevelSetBiome(dim int32, minX int32, minZ int32, maxX int32, maxZ int32, biome string) (int32, error)
```

LevelSetBiome calls the `level_set_biome` slot.

Set the biome over an area.

- Parameters:
    - dim : `int32`
    - minX : `int32`
    - minZ : `int32`
    - maxX : `int32`
    - maxZ : `int32`
    - biome : `string`
- Return type: `(int32, error)`
- Slots: [`level_set_biome`](../cpp/world.md#level_set_biome)

### `Raw.GetExtraBlock` {#Raw.GetExtraBlock}

```go
func (RawAPI) GetExtraBlock(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

GetExtraBlock calls the `get_extra_block` slot.

Read the liquid layer. The sink receives a block name such as "minecraft:water"; an empty layer gives air.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`get_extra_block`](../cpp/world.md#get_extra_block)

### `Raw.SetExtraBlock` {#Raw.SetExtraBlock}

```go
func (RawAPI) SetExtraBlock(dim int32, x int32, y int32, z int32, blockSpec string, updateFlags int32) (bool, error)
```

SetExtraBlock calls the `set_extra_block` slot.

Write the liquid layer. `block_spec` takes a bare block name or full SNBT; write "minecraft:air" to clear it. `update_flags` is as in `edit_set_block_nbt`: bit 1 notifies neighbours, bit 2 syncs the client.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - blockSpec : `string`
    - updateFlags : `int32`
- Return type: `(bool, error)`
- Slots: [`set_extra_block`](../cpp/world.md#set_extra_block)

### `Raw.WorldGetNum` {#Raw.WorldGetNum}

```go
func (RawAPI) WorldGetNum(dim int32, prop int32) (float64, bool, error)
```

WorldGetNum calls the `world_get_num` slot.

Reads one PIER\_WPROP\_\* value of dimension `dim` into \*out. Returns false, leaving \*out alone, for an unknown key, a dimension that does not exist, or a level that is not ready. A custom dimension not built yet is built by this call, the same as a block read from it would build it.

- Parameters:
    - dim : `int32`
    - prop : `int32`
- Return type: `(float64, bool, error)`
- Slots: [`world_get_num`](../cpp/world.md#world_get_num)

### `Raw.ChunkTicks` {#Raw.ChunkTicks}

```go
func (RawAPI) ChunkTicks(dim int32, chunkX int32, chunkZ int32, random bool) ([]string, bool, error)
```

ChunkTicks calls the `chunk_ticks` slot.

The next scheduled or random block ticks in a loaded chunk, in heap order, including removed entries. Each JSON entry has pos, block, due, priority and removed.

- Parameters:
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
    - random : `bool`
- Return type: `([]string, bool, error)`
- Slots: [`chunk_ticks`](../cpp/world.md#chunk_ticks)

### `Raw.ChunkStructures` {#Raw.ChunkStructures}

```go
func (RawAPI) ChunkStructures(dim int32, chunkX int32, chunkZ int32) ([]string, bool, error)
```

ChunkStructures calls the `chunk_structures` slot.

Structure spawn positions and structure-piece boxes in one loaded chunk. The JSON fields are `spawn_positions` and pieces. Box corners are inclusive block coordinates.

- Parameters:
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`chunk_structures`](../cpp/world.md#chunk_structures)

### `Raw.CircuitComponent` {#Raw.CircuitComponent}

```go
func (RawAPI) CircuitComponent(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

CircuitComponent calls the `circuit_component` slot.

The live circuit component at a loaded block, or JSON null for no component. Includes its flags, upstream sources and associated positions.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`circuit_component`](../cpp/world.md#circuit_component)

### `Raw.ChunkCircuits` {#Raw.ChunkCircuits}

```go
func (RawAPI) ChunkCircuits(dim int32, chunkX int32, chunkZ int32) ([]string, bool, error)
```

ChunkCircuits calls the `chunk_circuits` slot.

Block positions of the active redstone components in one loaded chunk.

- Parameters:
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`chunk_circuits`](../cpp/world.md#chunk_circuits)

### `Raw.VillageDetails` {#Raw.VillageDetails}

```go
func (RawAPI) VillageDetails(dim int32, uuid string) ([]string, bool, error)
```

VillageDetails calls the `village_details` slot.

One village by UUID, or JSON null if it no longer exists. Contains `raid_bounds`, dwellers and `points_of_interest` including owner links.

- Parameters:
    - dim : `int32`
    - uuid : `string`
- Return type: `([]string, bool, error)`
- Slots: [`village_details`](../cpp/world.md#village_details)

### `Raw.PortalRecords` {#Raw.PortalRecords}

```go
func (RawAPI) PortalRecords() ([]string, bool, error)
```

PortalRecords calls the `portal_records` slot.

The portal manager records as an array of {dimension, pos, span, `x_step`, `z_step`}.

- Return type: `([]string, bool, error)`
- Slots: [`portal_records`](../cpp/world.md#portal_records)

### `Raw.SpawnDensity` {#Raw.SpawnDensity}

```go
func (RawAPI) SpawnDensity(dim int32, chunkX int32, chunkZ int32) ([]string, bool, error)
```

SpawnDensity calls the `spawn_density` slot.

Refreshes natural spawning counters for a loaded chunk and sinks one JSON snapshot with surface and underground counts and caps.

- Parameters:
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`spawn_density`](../cpp/world.md#spawn_density)

### `Raw.SpawnConditions` {#Raw.SpawnConditions}

```go
func (RawAPI) SpawnConditions(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

SpawnConditions calls the `spawn_conditions` slot.

Evaluates biome spawn rules at this ground block. Sinks JSON null for a column without a matching spawn floor.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`spawn_conditions`](../cpp/world.md#spawn_conditions)

### `Raw.DrawGeometry` {#Raw.DrawGeometry}

```go
func (RawAPI) DrawGeometry(dim int32, shapes string) (uint64, error)
```

DrawGeometry calls the `draw_geometry` slot.

Creates a group from a JSON array of line, box, arrow, cylinder or text primitives. Zero indicates failure. The calling mod owns the group.

- Parameters:
    - dim : `int32`
    - shapes : `string`
- Return type: `(uint64, error)`
- Slots: [`draw_geometry`](../cpp/world.md#draw_geometry)

### `Raw.RemoveGeometry` {#Raw.RemoveGeometry}

```go
func (RawAPI) RemoveGeometry(id uint64) (bool, error)
```

RemoveGeometry calls the `remove_geometry` slot.

Removes a geometry group owned by the caller and all of its primitives. Remaining groups are removed on mod unload.

- Parameters:
    - id : `uint64`
- Return type: `(bool, error)`
- Slots: [`remove_geometry`](../cpp/world.md#remove_geometry)

### `Raw.DecorationWatch` {#Raw.DecorationWatch}

```go
func (RawAPI) DecorationWatch(enable bool) (bool, error)
```

DecorationWatch calls the `decoration_watch` slot.

Starts or stops collecting completed Nether and End decoration passes for this mod. Worker threads only record owned data. Stopping discards unread passes.

- Parameters:
    - enable : `bool`
- Return type: `(bool, error)`
- Slots: [`decoration_watch`](../cpp/world.md#decoration_watch)

### `Raw.DecorationTake` {#Raw.DecorationTake}

```go
func (RawAPI) DecorationTake() ([]string, bool, error)
```

DecorationTake calls the `decoration_take` slot.

Drains completed decoration batches as one JSON array on the server thread. Each includes dimension, chunk, saved neighbors and feature placements in order. After 4096 unread passes, a failed read discards the incomplete window and collection resumes.

- Return type: `([]string, bool, error)`
- Slots: [`decoration_take`](../cpp/world.md#decoration_take)

### `Raw.ChunkSaved` {#Raw.ChunkSaved}

```go
func (RawAPI) ChunkSaved(dim int32, chunkX int32, chunkZ int32) (bool, bool, error)
```

ChunkSaved calls the `chunk_saved` slot.

Reads the storage-backed saved flag without loading or generating the chunk.

- Parameters:
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- Return type: `(bool, bool, error)`
- Slots: [`chunk_saved`](../cpp/world.md#chunk_saved)

### `Raw.SpawnCluster` {#Raw.SpawnCluster}

```go
func (RawAPI) SpawnCluster(dim int32, x int32, y int32, z int32, globalCap uint32) ([]string, bool, error)
```

SpawnCluster calls the `spawn_cluster` slot.

Attempts an explicit natural herd at or below a loaded block. Applies biome, herd and density rules without the natural player-distance exclusion. Returns the identifiers of spawned mobs.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - globalCap : `uint32`
- Return type: `([]string, bool, error)`
- Slots: [`spawn_cluster`](../cpp/world.md#spawn_cluster)

### `Raw.SpawnSetGlobalCap` {#Raw.SpawnSetGlobalCap}

```go
func (RawAPI) SpawnSetGlobalCap(capArg int32) (bool, error)
```

SpawnSetGlobalCap calls the `spawn_set_global_cap` slot.

Overrides the natural global spawning limit after each mob-count update. Pass -1 or unload the owner to restore the vanilla budget.

- Parameters:
    - capArg : `int32`
- Return type: `(bool, error)`
- Slots: [`spawn_set_global_cap`](../cpp/world.md#spawn_set_global_cap)

### `Raw.SpawnNaturalMob` {#Raw.SpawnNaturalMob}

```go
func (RawAPI) SpawnNaturalMob(dim int32, typeName string, x int32, y int32, z int32) (ActorID, bool, error)
```

SpawnNaturalMob calls the `spawn_natural_mob` slot.

Spawns one mob above a loaded floor position with the natural-spawn flag. The engine's aquatic spawn pools use the block corner. Other pools use a 0.49 offset on X and Z. Returns the new actor ID through out or false if the mob cannot be created.

- Parameters:
    - dim : `int32`
    - typeName : `string`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `(ActorID, bool, error)`
- Slots: [`spawn_natural_mob`](../cpp/world.md#spawn_natural_mob)

### `Raw.BlockEntitiesInBox` {#Raw.BlockEntitiesInBox}

```go
func (RawAPI) BlockEntitiesInBox(dim int32, minX float64, minY float64, minZ float64, maxX float64, maxY float64, maxZ float64) ([]string, bool, error)
```

BlockEntitiesInBox calls the `block_entities_in_box` slot.

Lists the \[x,y,z\] positions returned by the block source for a world-space search box. The engine can include positions outside the box from the same chunks. Its order is kept and preserved entities are excluded. The synchronous sink receives an array, empty for no matches. Returns false for an unloaded dimension, invalid bounds or an absent sink.

- Parameters:
    - dim : `int32`
    - minX : `float64`
    - minY : `float64`
    - minZ : `float64`
    - maxX : `float64`
    - maxY : `float64`
    - maxZ : `float64`
- Return type: `([]string, bool, error)`
- Slots: [`block_entities_in_box`](../cpp/world.md#block_entities_in_box)

### `Raw.DecorationWatchAll` {#Raw.DecorationWatchAll}

```go
func (RawAPI) DecorationWatchAll() (bool, error)
```

DecorationWatchAll calls the `decoration_watch_all` slot.

Collects every completed decoration pass for this mod until drained or stopped. Retained memory grows with pending passes. Read them with `decoration_take` and stop with `decoration_watch`(mod, false). Returns false if this mod already has a watch.

- Return type: `(bool, error)`
- Slots: [`decoration_watch_all`](../cpp/world.md#decoration_watch_all)

### `Raw.SpawnSetNativeProfile` {#Raw.SpawnSetNativeProfile}

```go
func (RawAPI) SpawnSetNativeProfile(dim int32, profileSnbt string) (bool, error)
```

SpawnSetNativeProfile calls the `spawn_set_native_profile` slot.

Installs or replaces a data-only native natural-spawn candidate profile for one dimension. The profile selects canonical entity identifiers already present in Bedrock's biome spawn tables; their behavior-pack MobSpawnRules remain native and continue to evaluate brightness, height, fluids, blocks, distance, difficulty, world age and entity-specific conditions. Bedrock then performs placement, space, collision, density, herd, cap and spawn-event processing. The optional rules object adds cheap profile gates for brightness, height and surface/fluid kind. An empty payload removes this mod-owned profile; {entries:\[\]} suppresses natural candidates in the dimension. Server thread only. Released automatically on mod unload.

- Parameters:
    - dim : `int32`
    - profileSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`spawn_set_native_profile`](../cpp/world.md#spawn_set_native_profile)

### `Raw.ChunkHold` {#Raw.ChunkHold}

```go
func (RawAPI) ChunkHold(dim int32, minX int32, minZ int32, maxX int32, maxZ int32) (uint64, error)
```

ChunkHold calls the `chunk_hold` slot.

Keeps the chunks that cover the block columns min to max of a dimension loaded and ticking, whether or not a player is near, until `chunk_release` or until the mod unloads. Nothing of it is saved with the world, so a server that stops in between leaves nothing behind, which an area of /tickingarea does. The chunks load over the next ticks and `level_chunks_loaded` says when they are there. Returns the hold, or 0 for a dimension that is not there, corners the wrong way round, or a side longer than 255 chunks. Server thread only.

- Parameters:
    - dim : `int32`
    - minX : `int32`
    - minZ : `int32`
    - maxX : `int32`
    - maxZ : `int32`
- Return type: `(uint64, error)`
- Slots: [`chunk_hold`](../cpp/world.md#chunk_hold)

### `Raw.ChunkRelease` {#Raw.ChunkRelease}

```go
func (RawAPI) ChunkRelease(hold uint64) (bool, error)
```

ChunkRelease calls the `chunk_release` slot.

Ends a hold; the chunks unload as they would have without it. False for one that is not the calling mod's or has ended. Server thread only.

- Parameters:
    - hold : `uint64`
- Return type: `(bool, error)`
- Slots: [`chunk_release`](../cpp/world.md#chunk_release)

## Bulk world editing {#raw-edit}

### `Raw.EditSetBlockNbt` {#Raw.EditSetBlockNbt}

```go
func (RawAPI) EditSetBlockNbt(dim int32, x int32, y int32, z int32, snbt string, updateFlags int32) (bool, error)
```

EditSetBlockNbt calls the `edit_set_block_nbt` slot.

Write a block from serialized NBT ({name,states,version}, i.e. the shape `get_block` produces).

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - snbt : `string`
    - updateFlags : `int32`
- Return type: `(bool, error)`
- Slots: [`edit_set_block_nbt`](../cpp/edit.md#edit_set_block_nbt)

### `Raw.EditSetBlockStates` {#Raw.EditSetBlockStates}

```go
func (RawAPI) EditSetBlockStates(dim int32, x int32, y int32, z int32, name string, statesSnbt string, updateFlags int32) (bool, error)
```

EditSetBlockStates calls the `edit_set_block_states` slot.

Write a block from a name + optional partial states. An empty `states_snbt` means all-default states; the version is taken from the default state on the loader side — the caller must not supply one.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - name : `string`
    - statesSnbt : `string`
    - updateFlags : `int32`
- Return type: `(bool, error)`
- Slots: [`edit_set_block_states`](../cpp/edit.md#edit_set_block_states)

### `Raw.EditSetBlockEntity` {#Raw.EditSetBlockEntity}

```go
func (RawAPI) EditSetBlockEntity(dim int32, x int32, y int32, z int32, snbt string) (bool, error)
```

EditSetBlockEntity calls the `edit_set_block_entity` slot.

Write a block entity's NBT back (`BlockActor::load`). The cell must already hold the matching block.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - snbt : `string`
- Return type: `(bool, error)`
- Slots: [`edit_set_block_entity`](../cpp/edit.md#edit_set_block_entity)

### `Raw.EditSpawnEntityNbt` {#Raw.EditSpawnEntityNbt}

```go
func (RawAPI) EditSpawnEntityNbt(dim int32, snbt string, usePos bool, x float64, y float64, z float64) (ActorID, bool, error)
```

EditSpawnEntityNbt calls the `edit_spawn_entity_nbt` slot.

Spawn an entity from full NBT (the inverse of `actor_snapshot`). When `use_pos` is true, (x,y,z) overrides the Pos tag; the UniqueID is reassigned by the engine and returned via out.

- Parameters:
    - dim : `int32`
    - snbt : `string`
    - usePos : `bool`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `(ActorID, bool, error)`
- Slots: [`edit_spawn_entity_nbt`](../cpp/edit.md#edit_spawn_entity_nbt)

### `Raw.EditTraceRay` {#Raw.EditTraceRay}

```go
func (RawAPI) EditTraceRay(id ActorID, maxDist float32, includeActors bool, includeBlocks bool) ([]string, bool, error)
```

EditTraceRay calls the `edit_trace_ray` slot.

Ray trace yielding the BLOCK coordinate and hit face: {type, block:\[x,y,z\], facing, pos:\[x,y,z\], entity}. Type is 0 for a block, 1 for an actor, 2 for an out-of-range actor, or 3 for a miss. On block hits, new hosts also supply `block_name`.

- Parameters:
    - id : `ActorID`
    - maxDist : `float32`
    - includeActors : `bool`
    - includeBlocks : `bool`
- Return type: `([]string, bool, error)`
- Slots: [`edit_trace_ray`](../cpp/edit.md#edit_trace_ray)

### `Raw.EditFillRegion` {#Raw.EditFillRegion}

```go
func (RawAPI) EditFillRegion(dimension int32, x1 int32, y1 int32, z1 int32, x2 int32, y2 int32, z2 int32, blockSpec string, updateFlags int32) (int64, error)
```

EditFillRegion calls the `edit_fill_region` slot.

Fills a box with one block. `block_spec` is a bare name such as "minecraft:stone" or full SNBT; it is resolved once for the whole box. `update_flags` is as in `edit_set_block_nbt`: bit 1 notifies neighbours, bit 2 syncs the client; 0 is the fastest and leaves the client to catch up on the next chunk send. Returns the number of cells written, or -1 if the dimension is not ready, the spec does not resolve, or the box exceeds 2^24 cells. Server thread only.

- Parameters:
    - dimension : `int32`
    - x1 : `int32`
    - y1 : `int32`
    - z1 : `int32`
    - x2 : `int32`
    - y2 : `int32`
    - z2 : `int32`
    - blockSpec : `string`
    - updateFlags : `int32`
- Return type: `(int64, error)`
- Slots: [`edit_fill_region`](../cpp/edit.md#edit_fill_region)

### `Raw.ReplaceBlockPreservingEntity` {#Raw.ReplaceBlockPreservingEntity}

```go
func (RawAPI) ReplaceBlockPreservingEntity(dim int32, x int32, y int32, z int32, block string, flags int32) (bool, error)
```

ReplaceBlockPreservingEntity calls the `replace_block_preserving_entity` slot.

Replaces the block at a loaded position and retains its compatible block actor. Refuses an incompatible replacement before changing the cell.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - block : `string`
    - flags : `int32`
- Return type: `(bool, error)`
- Slots: [`replace_block_preserving_entity`](../cpp/edit.md#replace_block_preserving_entity)

### `Raw.RegionHold` {#Raw.RegionHold}

```go
func (RawAPI) RegionHold(dimension int32, minX int32, minY int32, minZ int32, maxX int32, maxY int32, maxZ int32) (uint64, error)
```

RegionHold calls the `region_hold` slot.

Stops everything inside a box until `region_release`, or until the mod unloads or the world closes: neighbor updates, scheduled and random ticks, block entities, redstone, entities, liquids, pistons and explosions from outside, hoppers beside it. Pending ticks keep their distance and run out after the release. Players can still build and break inside, and commands, scripts and mods can write; no update follows from it. A lever can be turned and takes effect at the release. Players and what they ride move freely. Corners are inclusive, up to 1024 blocks a side. Returns the hold, or 0 for a dimension that is not ready, corners the wrong way round, a longer side, or hooks this version does not allow. Server thread only.

- Parameters:
    - dimension : `int32`
    - minX : `int32`
    - minY : `int32`
    - minZ : `int32`
    - maxX : `int32`
    - maxY : `int32`
    - maxZ : `int32`
- Return type: `(uint64, error)`
- Slots: [`region_hold`](../cpp/edit.md#region_hold)

### `Raw.RegionRelease` {#Raw.RegionRelease}

```go
func (RawAPI) RegionRelease(hold uint64) (bool, error)
```

RegionRelease calls the `region_release` slot.

Ends a hold with one of the next two ticks, the one on the beat redstone was stopped on. False for one that is not the calling mod's or is ending already. Thread-safe.

- Parameters:
    - hold : `uint64`
- Return type: `(bool, error)`
- Slots: [`region_release`](../cpp/edit.md#region_release)

## Players {#raw-player}

### `Raw.GetPlayerPosition` {#Raw.GetPlayerPosition}

```go
func (RawAPI) GetPlayerPosition(name string) (PlayerPos, error)
```

GetPlayerPosition calls the `get_player_position` slot.

Look up a connected player's feet position and dimension by name. Used to pick selection corners from where the player is standing. Server thread only.

- Parameters:
    - name : `string`
- Return type: `(PlayerPos, error)`
- Slots: [`get_player_position`](../cpp/player.md#get_player_position)

### `Raw.ListPlayers` {#Raw.ListPlayers}

```go
func (RawAPI) ListPlayers() ([]string, error)
```

ListPlayers calls the `list_players` slot.

One SNBT per online player: {name,xuid,uuid,dim,x,y,z}.

- Return type: `([]string, error)`
- Slots: [`list_players`](../cpp/player.md#list_players)

### `Raw.PlayerResolve` {#Raw.PlayerResolve}

```go
func (RawAPI) PlayerResolve(sel PlayerSel) (ActorID, bool, error)
```

PlayerResolve calls the `player_resolve` slot.

Resolve a player selector to their ActorUniqueID (bridges into the actor\_\* API).

- Parameters:
    - sel : `PlayerSel`
- Return type: `(ActorID, bool, error)`
- Slots: [`player_resolve`](../cpp/player.md#player_resolve)

### `Raw.PlayerSendMessage` {#Raw.PlayerSendMessage}

```go
func (RawAPI) PlayerSendMessage(sel PlayerSel, msg string) (bool, error)
```

PlayerSendMessage calls the `player_send_message` slot.

- Parameters:
    - sel : `PlayerSel`
    - msg : `string`
- Return type: `(bool, error)`
- Slots: [`player_send_message`](../cpp/player.md#player_send_message)

### `Raw.PlayerDisconnect` {#Raw.PlayerDisconnect}

```go
func (RawAPI) PlayerDisconnect(sel PlayerSel, reason string) (bool, error)
```

PlayerDisconnect calls the `player_disconnect` slot.

- Parameters:
    - sel : `PlayerSel`
    - reason : `string`
- Return type: `(bool, error)`
- Slots: [`player_disconnect`](../cpp/player.md#player_disconnect)

### `Raw.BroadcastMessage` {#Raw.BroadcastMessage}

```go
func (RawAPI) BroadcastMessage(msg string) error
```

BroadcastMessage calls the `broadcast_message` slot.

sendMessage to every online player.

- Parameters:
    - msg : `string`
- Return type: `error`
- Slots: [`broadcast_message`](../cpp/player.md#broadcast_message)

### `Raw.PlayerSetGamemode` {#Raw.PlayerSetGamemode}

```go
func (RawAPI) PlayerSetGamemode(sel PlayerSel, mode int32) (bool, error)
```

PlayerSetGamemode calls the `player_set_gamemode` slot.

0=survival 1=creative 2=adventure 6=spectator, native (`Player::setPlayerGameType`).

- Parameters:
    - sel : `PlayerSel`
    - mode : `int32`
- Return type: `(bool, error)`
- Slots: [`player_set_gamemode`](../cpp/player.md#player_set_gamemode)

### `Raw.PlayerTeleport` {#Raw.PlayerTeleport}

```go
func (RawAPI) PlayerTeleport(sel PlayerSel, dim int32, x float64, y float64, z float64) (bool, error)
```

PlayerTeleport calls the `player_teleport` slot.

Teleport natively (`Actor::teleport`). Custom dimensions (id &gt;= 3) are allowed; the dimension bridge must produce an engine instance whose id matches, or the call fails instead of sending the player into a mismatched dimension.

- Parameters:
    - sel : `PlayerSel`
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `(bool, error)`
- Slots: [`player_teleport`](../cpp/player.md#player_teleport)

### `Raw.PlayerGetNum` {#Raw.PlayerGetNum}

```go
func (RawAPI) PlayerGetNum(sel PlayerSel, prop int32) (float64, bool, error)
```

PlayerGetNum calls the `player_get_num` slot.

The four \*\_get\_num slots share one convention. The return is whether the host has an answer, and \*out is the answer; a false leaves \*out untouched.

- Parameters:
    - sel : `PlayerSel`
    - prop : `int32`
- Return type: `(float64, bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Raw.PlayerGetStr` {#Raw.PlayerGetStr}

```go
func (RawAPI) PlayerGetStr(sel PlayerSel, prop int32) ([]string, bool, error)
```

PlayerGetStr calls the `player_get_str` slot.

- Parameters:
    - sel : `PlayerSel`
    - prop : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Raw.PlayerSetNum` {#Raw.PlayerSetNum}

```go
func (RawAPI) PlayerSetNum(sel PlayerSel, prop int32, v float64) (bool, error)
```

PlayerSetNum calls the `player_set_num` slot.

- Parameters:
    - sel : `PlayerSel`
    - prop : `int32`
    - v : `float64`
- Return type: `(bool, error)`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Raw.PlayerSetAbility` {#Raw.PlayerSetAbility}

```go
func (RawAPI) PlayerSetAbility(sel PlayerSel, ability int32, value float64) (bool, error)
```

PlayerSetAbility calls the `player_set_ability` slot.

Sets ability `ability` (an AbilitiesIndex) to `value`: 0 or 1 for an on/off ability, the number for FlySpeed and the other values. The engine's `LayeredAbilities::setAbility` moves the player to the Custom permission level, which ships to the client with the ability layer, so the level is put back to what it was; `player_set_permission_level` changes the level. While the player is in a loading screen, at join or after a dimension change, the engine sets a server-only LoadingScreen layer that denies build, mine, doors, containers and both attacks; a value written for one of those is stored and applies once the engine removes the layer, and `player_can_use_ability` answers from the layer until then. A dedicated server writes at any time. The client build refuses a write until the player has finished joining (`Player::isPlayerInitialized`); simulated players are exempt.

- Parameters:
    - sel : `PlayerSel`
    - ability : `int32`
    - value : `float64`
- Return type: `(bool, error)`
- Slots: [`player_set_ability`](../cpp/player.md#player_set_ability)

### `Raw.PlayerCanUseAbility` {#Raw.PlayerCanUseAbility}

```go
func (RawAPI) PlayerCanUseAbility(sel PlayerSel, ability int32) ([]string, bool, error)
```

PlayerCanUseAbility calls the `player_can_use_ability` slot.

Writes "1" when the player may use ability `ability` (an AbilitiesIndex), else "0". `Player::canUseAbility`.

- Parameters:
    - sel : `PlayerSel`
    - ability : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`player_can_use_ability`](../cpp/player.md#player_can_use_ability)

### `Raw.PlayerSetSelectedSlot` {#Raw.PlayerSetSelectedSlot}

```go
func (RawAPI) PlayerSetSelectedSlot(sel PlayerSel, slot int32) (bool, error)
```

PlayerSetSelectedSlot calls the `player_set_selected_slot` slot.

Selects hotbar slot `slot`. `Player::setSelectedSlot`.

- Parameters:
    - sel : `PlayerSel`
    - slot : `int32`
- Return type: `(bool, error)`
- Slots: [`player_set_selected_slot`](../cpp/player.md#player_set_selected_slot)

### `Raw.PlayerSwapInventorySlots` {#Raw.PlayerSwapInventorySlots}

```go
func (RawAPI) PlayerSwapInventorySlots(sel PlayerSel, from int32, to int32) (bool, error)
```

PlayerSwapInventorySlots calls the `player_swap_inventory_slots` slot.

Exchanges main inventory slots `from` and `to` on the server; refresh the inventory to send the contents to its owner.

- Parameters:
    - sel : `PlayerSel`
    - from : `int32`
    - to : `int32`
- Return type: `(bool, error)`
- Slots: [`player_swap_inventory_slots`](../cpp/player.md#player_swap_inventory_slots)

### `Raw.PlayerRequestInventorySwap` {#Raw.PlayerRequestInventorySwap}

```go
func (RawAPI) PlayerRequestInventorySwap(sel PlayerSel, from int32, to int32) (bool, error)
```

PlayerRequestInventorySwap calls the `player_request_inventory_swap` slot.

On a client host, asks the server to exchange main inventory slots `from` and `to` of the local player through a normal inventory transaction. False without a local player, or when `sel` is another player.

- Parameters:
    - sel : `PlayerSel`
    - from : `int32`
    - to : `int32`
- Return type: `(bool, error)`
- Slots: [`player_request_inventory_swap`](../cpp/player.md#player_request_inventory_swap)

### `Raw.PlayerGiveItem` {#Raw.PlayerGiveItem}

```go
func (RawAPI) PlayerGiveItem(sel PlayerSel, itemSnbt string) (bool, error)
```

PlayerGiveItem calls the `player_give_item` slot.

Gives the item `item_snbt` to the player. `ItemStack::fromTag`, then `Player::addAndRefresh`.

- Parameters:
    - sel : `PlayerSel`
    - itemSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`player_give_item`](../cpp/player.md#player_give_item)

### `Raw.PlayerSetSpawnPoint` {#Raw.PlayerSetSpawnPoint}

```go
func (RawAPI) PlayerSetSpawnPoint(sel PlayerSel, dim int32, x int32, y int32, z int32) (bool, error)
```

PlayerSetSpawnPoint calls the `player_set_spawn_point` slot.

Sets the player's respawn point to x, y, z in dimension `dim`, any registered dimension. `Player::setRespawnPosition`.

- Parameters:
    - sel : `PlayerSel`
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `(bool, error)`
- Slots: [`player_set_spawn_point`](../cpp/player.md#player_set_spawn_point)

### `Raw.PlayerClearSpawnPoint` {#Raw.PlayerClearSpawnPoint}

```go
func (RawAPI) PlayerClearSpawnPoint(sel PlayerSel) (bool, error)
```

PlayerClearSpawnPoint calls the `player_clear_spawn_point` slot.

Clears the player's own respawn point (bed, anchor or command), so the world's spawn applies.

- Parameters:
    - sel : `PlayerSel`
- Return type: `(bool, error)`
- Slots: [`player_clear_spawn_point`](../cpp/player.md#player_clear_spawn_point)

### `Raw.PlayerSetPersonalSpawn` {#Raw.PlayerSetPersonalSpawn}

```go
func (RawAPI) PlayerSetPersonalSpawn(sel PlayerSel, spawnSnbt string) (bool, error)
```

PlayerSetPersonalSpawn calls the `player_set_personal_spawn` slot.

Restores an exact personal respawn point from `spawn_snbt`, `{dim,x,y,z,bx,by,bz}` as `PIER_PSTR_PERSONAL_SPAWN` reads it.

- Parameters:
    - sel : `PlayerSel`
    - spawnSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`player_set_personal_spawn`](../cpp/player.md#player_set_personal_spawn)

### `Raw.PlayerInventoryQuiescent` {#Raw.PlayerInventoryQuiescent}

```go
func (RawAPI) PlayerInventoryQuiescent(sel PlayerSel) (bool, error)
```

PlayerInventoryQuiescent calls the `player_inventory_quiescent` slot.

True when the player has no external container open and nothing in a temporary UI slot, such as the cursor. Changes nothing.

- Parameters:
    - sel : `PlayerSel`
- Return type: `(bool, error)`
- Slots: [`player_inventory_quiescent`](../cpp/player.md#player_inventory_quiescent)

### `Raw.PlayerCheckpointStable` {#Raw.PlayerCheckpointStable}

```go
func (RawAPI) PlayerCheckpointStable(sel PlayerSel) (bool, error)
```

PlayerCheckpointStable calls the `player_checkpoint_stable` slot.

True when the engine is not holding back this player's saves for a dimension transfer.

- Parameters:
    - sel : `PlayerSel`
- Return type: `(bool, error)`
- Slots: [`player_checkpoint_stable`](../cpp/player.md#player_checkpoint_stable)

### `Raw.PlayerCheckpointReady` {#Raw.PlayerCheckpointReady}

```go
func (RawAPI) PlayerCheckpointReady(sel PlayerSel) (bool, error)
```

PlayerCheckpointReady calls the `player_checkpoint_ready` slot.

True when `player_checkpoint` can run for this player now: an authenticated player on a server whose level storage is open. Changes nothing.

- Parameters:
    - sel : `PlayerSel`
- Return type: `(bool, error)`
- Slots: [`player_checkpoint_ready`](../cpp/player.md#player_checkpoint_ready)

### `Raw.PlayerCheckpoint` {#Raw.PlayerCheckpoint}

```go
func (RawAPI) PlayerCheckpoint(sel PlayerSel, tag string) (bool, error)
```

PlayerCheckpoint calls the `player_checkpoint` slot.

Saves this online player and confirms that the saved record carries the actor tag `tag`. Server thread only.

- Parameters:
    - sel : `PlayerSel`
    - tag : `string`
- Return type: `(bool, error)`
- Slots: [`player_checkpoint`](../cpp/player.md#player_checkpoint)

### `Raw.PlayerClearTitle` {#Raw.PlayerClearTitle}

```go
func (RawAPI) PlayerClearTitle(sel PlayerSel) (bool, error)
```

PlayerClearTitle calls the `player_clear_title` slot.

Clears the title on the player's screen with a SetTitlePacket.

- Parameters:
    - sel : `PlayerSel`
- Return type: `(bool, error)`
- Slots: [`player_clear_title`](../cpp/player.md#player_clear_title)

### `Raw.PlayerSetTitle` {#Raw.PlayerSetTitle}

```go
func (RawAPI) PlayerSetTitle(sel PlayerSel, text string, slot int32) (bool, error)
```

PlayerSetTitle calls the `player_set_title` slot.

Shows `text` in title slot `slot`: 0 title, 1 subtitle, 2 action bar. The text goes in a SetTitlePacket as written.

- Parameters:
    - sel : `PlayerSel`
    - text : `string`
    - slot : `int32`
- Return type: `(bool, error)`
- Slots: [`player_set_title`](../cpp/player.md#player_set_title)

### `Raw.PlayerAddExperience` {#Raw.PlayerAddExperience}

```go
func (RawAPI) PlayerAddExperience(sel PlayerSel, xp int32) (bool, error)
```

PlayerAddExperience calls the `player_add_experience` slot.

Adds `xp` experience points. `Player::addExperience`.

- Parameters:
    - sel : `PlayerSel`
    - xp : `int32`
- Return type: `(bool, error)`
- Slots: [`player_add_experience`](../cpp/player.md#player_add_experience)

### `Raw.PlayerAddLevels` {#Raw.PlayerAddLevels}

```go
func (RawAPI) PlayerAddLevels(sel PlayerSel, levels int32) (bool, error)
```

PlayerAddLevels calls the `player_add_levels` slot.

Adds `levels` experience levels; a negative value takes them away. `Player::addLevels`.

- Parameters:
    - sel : `PlayerSel`
    - levels : `int32`
- Return type: `(bool, error)`
- Slots: [`player_add_levels`](../cpp/player.md#player_add_levels)

### `Raw.PlayerStartRiding` {#Raw.PlayerStartRiding}

```go
func (RawAPI) PlayerStartRiding(sel PlayerSel, vehicle ActorID) (bool, error)
```

PlayerStartRiding calls the `player_start_riding` slot.

Mounts the player on actor `vehicle`. `Player::startRiding`.

- Parameters:
    - sel : `PlayerSel`
    - vehicle : `ActorID`
- Return type: `(bool, error)`
- Slots: [`player_start_riding`](../cpp/player.md#player_start_riding)

### `Raw.PlayerStopRiding` {#Raw.PlayerStopRiding}

```go
func (RawAPI) PlayerStopRiding(sel PlayerSel) (bool, error)
```

PlayerStopRiding calls the `player_stop_riding` slot.

Dismounts the player. `Player::stopRiding`.

- Parameters:
    - sel : `PlayerSel`
- Return type: `(bool, error)`
- Slots: [`player_stop_riding`](../cpp/player.md#player_stop_riding)

### `Raw.PlayerAttack` {#Raw.PlayerAttack}

```go
func (RawAPI) PlayerAttack(sel PlayerSel, target ActorID) (bool, error)
```

PlayerAttack calls the `player_attack` slot.

Makes the player attack actor `target`. `Player::attack`.

- Parameters:
    - sel : `PlayerSel`
    - target : `ActorID`
- Return type: `(bool, error)`
- Slots: [`player_attack`](../cpp/player.md#player_attack)

### `Raw.PlayerDrop` {#Raw.PlayerDrop}

```go
func (RawAPI) PlayerDrop(sel PlayerSel, itemSnbt string, randomly bool) (bool, error)
```

PlayerDrop calls the `player_drop` slot.

Drops the item `item_snbt` from the player, thrown in a random direction when `randomly`. `Player::drop`.

- Parameters:
    - sel : `PlayerSel`
    - itemSnbt : `string`
    - randomly : `bool`
- Return type: `(bool, error)`
- Slots: [`player_drop`](../cpp/player.md#player_drop)

### `Raw.PlayerInteract` {#Raw.PlayerInteract}

```go
func (RawAPI) PlayerInteract(sel PlayerSel, target ActorID) (bool, error)
```

PlayerInteract calls the `player_interact` slot.

Makes the player interact with actor `target`, as a right click does. `Player::interact`.

- Parameters:
    - sel : `PlayerSel`
    - target : `ActorID`
- Return type: `(bool, error)`
- Slots: [`player_interact`](../cpp/player.md#player_interact)

### `Raw.PlayerStartUsingItem` {#Raw.PlayerStartUsingItem}

```go
func (RawAPI) PlayerStartUsingItem(sel PlayerSel, itemSnbt string, duration int32) (bool, error)
```

PlayerStartUsingItem calls the `player_start_using_item` slot.

Starts using the item `item_snbt` for `duration` ticks. `Player::startUsingItem`.

- Parameters:
    - sel : `PlayerSel`
    - itemSnbt : `string`
    - duration : `int32`
- Return type: `(bool, error)`
- Slots: [`player_start_using_item`](../cpp/player.md#player_start_using_item)

### `Raw.PlayerStopUsingItem` {#Raw.PlayerStopUsingItem}

```go
func (RawAPI) PlayerStopUsingItem(sel PlayerSel) (bool, error)
```

PlayerStopUsingItem calls the `player_stop_using_item` slot.

Stops using the item in use. `Player::stopUsingItem`.

- Parameters:
    - sel : `PlayerSel`
- Return type: `(bool, error)`
- Slots: [`player_stop_using_item`](../cpp/player.md#player_stop_using_item)

### `Raw.PlayerSetChunkRadius` {#Raw.PlayerSetChunkRadius}

```go
func (RawAPI) PlayerSetChunkRadius(sel PlayerSel, radius int32) (bool, error)
```

PlayerSetChunkRadius calls the `player_set_chunk_radius` slot.

Sets the player's chunk view radius to `radius`. `Player::setChunkRadius`.

- Parameters:
    - sel : `PlayerSel`
    - radius : `int32`
- Return type: `(bool, error)`
- Slots: [`player_set_chunk_radius`](../cpp/player.md#player_set_chunk_radius)

### `Raw.PlayerSetEnchantmentSeed` {#Raw.PlayerSetEnchantmentSeed}

```go
func (RawAPI) PlayerSetEnchantmentSeed(sel PlayerSel, seed int32) (bool, error)
```

PlayerSetEnchantmentSeed calls the `player_set_enchantment_seed` slot.

Sets the seed of the player's enchanting table offers. `Player::setEnchantmentSeed`.

- Parameters:
    - sel : `PlayerSel`
    - seed : `int32`
- Return type: `(bool, error)`
- Slots: [`player_set_enchantment_seed`](../cpp/player.md#player_set_enchantment_seed)

### `Raw.PlayerRegisterTrackedBoss` {#Raw.PlayerRegisterTrackedBoss}

```go
func (RawAPI) PlayerRegisterTrackedBoss(sel PlayerSel, boss ActorID) (bool, error)
```

PlayerRegisterTrackedBoss calls the `player_register_tracked_boss` slot.

Shows the boss bar of actor `boss` to the player. `Player::registerTrackedBoss`.

- Parameters:
    - sel : `PlayerSel`
    - boss : `ActorID`
- Return type: `(bool, error)`
- Slots: [`player_register_tracked_boss`](../cpp/player.md#player_register_tracked_boss)

### `Raw.PlayerUnregisterTrackedBoss` {#Raw.PlayerUnregisterTrackedBoss}

```go
func (RawAPI) PlayerUnregisterTrackedBoss(sel PlayerSel, boss ActorID) (bool, error)
```

PlayerUnregisterTrackedBoss calls the `player_unregister_tracked_boss` slot.

Hides the boss bar of actor `boss` from the player. `Player::unRegisterTrackedBoss`.

- Parameters:
    - sel : `PlayerSel`
    - boss : `ActorID`
- Return type: `(bool, error)`
- Slots: [`player_unregister_tracked_boss`](../cpp/player.md#player_unregister_tracked_boss)

### `Raw.PlayerPlayEmote` {#Raw.PlayerPlayEmote}

```go
func (RawAPI) PlayerPlayEmote(sel PlayerSel, pieceId string) (bool, error)
```

PlayerPlayEmote calls the `player_play_emote` slot.

Plays the emote with piece id `piece_id`. `Player::playEmote`.

- Parameters:
    - sel : `PlayerSel`
    - pieceId : `string`
- Return type: `(bool, error)`
- Slots: [`player_play_emote`](../cpp/player.md#player_play_emote)

### `Raw.PlayerResendAllChunks` {#Raw.PlayerResendAllChunks}

```go
func (RawAPI) PlayerResendAllChunks(sel PlayerSel) (bool, error)
```

PlayerResendAllChunks calls the `player_resend_all_chunks` slot.

Sends every chunk around the player again. `Player::resendAllChunks`.

- Parameters:
    - sel : `PlayerSel`
- Return type: `(bool, error)`
- Slots: [`player_resend_all_chunks`](../cpp/player.md#player_resend_all_chunks)

### `Raw.PlayerOpenInventory` {#Raw.PlayerOpenInventory}

```go
func (RawAPI) PlayerOpenInventory(sel PlayerSel) (bool, error)
```

PlayerOpenInventory calls the `player_open_inventory` slot.

Opens the player's inventory screen. `Player::openInventory`.

- Parameters:
    - sel : `PlayerSel`
- Return type: `(bool, error)`
- Slots: [`player_open_inventory`](../cpp/player.md#player_open_inventory)

### `Raw.PlayerSidebarSet` {#Raw.PlayerSidebarSet}

```go
func (RawAPI) PlayerSidebarSet(sel PlayerSel, spec string) (bool, error)
```

PlayerSidebarSet calls the `player_sidebar_set` slot.

Shows a sidebar to this player alone. `spec` is the objective name, the title and then one line per row, separated by line breaks.

- Parameters:
    - sel : `PlayerSel`
    - spec : `string`
- Return type: `(bool, error)`
- Slots: [`player_sidebar_set`](../cpp/player.md#player_sidebar_set)

### `Raw.PlayerSidebarClear` {#Raw.PlayerSidebarClear}

```go
func (RawAPI) PlayerSidebarClear(sel PlayerSel, objective string) (bool, error)
```

PlayerSidebarClear calls the `player_sidebar_clear` slot.

Removes the sidebar objective `objective` that `player_sidebar_set` showed to this player.

- Parameters:
    - sel : `PlayerSel`
    - objective : `string`
- Return type: `(bool, error)`
- Slots: [`player_sidebar_clear`](../cpp/player.md#player_sidebar_clear)

### `Raw.PlayerStopSleeping` {#Raw.PlayerStopSleeping}

```go
func (RawAPI) PlayerStopSleeping(sel PlayerSel, forceful bool) (bool, error)
```

PlayerStopSleeping calls the `player_stop_sleeping` slot.

Wakes the player, forcefully when `forceful`; false when the player is not asleep. `Player::stopSleepInBed`.

- Parameters:
    - sel : `PlayerSel`
    - forceful : `bool`
- Return type: `(bool, error)`
- Slots: [`player_stop_sleeping`](../cpp/player.md#player_stop_sleeping)

### `Raw.PlayerCauseExhaustion` {#Raw.PlayerCauseExhaustion}

```go
func (RawAPI) PlayerCauseExhaustion(sel PlayerSel, amount float64) (bool, error)
```

PlayerCauseExhaustion calls the `player_cause_exhaustion` slot.

Adds `amount` food exhaustion; `amount` is positive. `Player::causeFoodExhaustion`.

- Parameters:
    - sel : `PlayerSel`
    - amount : `float64`
- Return type: `(bool, error)`
- Slots: [`player_cause_exhaustion`](../cpp/player.md#player_cause_exhaustion)

### `Raw.PlayerSyncAbilities` {#Raw.PlayerSyncAbilities}

```go
func (RawAPI) PlayerSyncAbilities(sel PlayerSel) (bool, error)
```

PlayerSyncAbilities calls the `player_sync_abilities` slot.

Sends the current ability layers and permissions to this player.

- Parameters:
    - sel : `PlayerSel`
- Return type: `(bool, error)`
- Slots: [`player_sync_abilities`](../cpp/player.md#player_sync_abilities)

### `Raw.PlayerEat` {#Raw.PlayerEat}

```go
func (RawAPI) PlayerEat(sel PlayerSel, itemSnbt string) (bool, error)
```

PlayerEat calls the `player_eat` slot.

Feeds the player the food value of the item `item_snbt`. `Player::eat`.

- Parameters:
    - sel : `PlayerSel`
    - itemSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`player_eat`](../cpp/player.md#player_eat)

### `Raw.PlayerSetPermissionLevel` {#Raw.PlayerSetPermissionLevel}

```go
func (RawAPI) PlayerSetPermissionLevel(sel PlayerSel, level int32) (bool, error)
```

PlayerSetPermissionLevel calls the `player_set_permission_level` slot.

Sets the permission level: 0 Visitor, 1 Member, 2 Operator, 3 Custom. `LayeredAbilities::setPlayerPermissions`, then an UpdateAbilitiesPacket; `PIER_PPROP_PERMISSION_LEVEL` reads it. Refused on the client build until the player has finished joining, like `player_set_ability`.

- Parameters:
    - sel : `PlayerSel`
    - level : `int32`
- Return type: `(bool, error)`
- Slots: [`player_set_permission_level`](../cpp/player.md#player_set_permission_level)

### `Raw.PlayerSendMessageTyped` {#Raw.PlayerSendMessageTyped}

```go
func (RawAPI) PlayerSendMessageTyped(sel PlayerSel, msg string, typeArg int32) (bool, error)
```

PlayerSendMessageTyped calls the `player_send_message_typed` slot.

Send a message of a specific TextPacketType to one player (additive, gated by `struct_size`). `type` is a TextPacketType value: 0 Raw · 1 Chat · 2 Translate · 3 Popup · 4 JukeboxPopup · 5 Tip · 6 SystemMessage · 7 Whisper · 8 Announcement · 9 TextObjectWhisper · 10 TextObject · 11 TextObjectAnnouncement. Out-of-range falls back to Raw. Single-string body (like LSE tell): the author/param kinds (Chat/Whisper/Translate) arrive as plain text. plain `player_send_message` remains the Raw/Chat convenience path.

- Parameters:
    - sel : `PlayerSel`
    - msg : `string`
    - typeArg : `int32`
- Return type: `(bool, error)`
- Slots: [`player_send_message_typed`](../cpp/player.md#player_send_message_typed)

### `Raw.PlayerGetCarriedItem` {#Raw.PlayerGetCarriedItem}

```go
func (RawAPI) PlayerGetCarriedItem(sel PlayerSel) ([]string, bool, error)
```

PlayerGetCarriedItem calls the `player_get_carried_item` slot.

Player: equipment, cooldown, network (dedicated fns)

- Parameters:
    - sel : `PlayerSel`
- Return type: `([]string, bool, error)`
- Slots: [`player_get_carried_item`](../cpp/player.md#player_get_carried_item)

### `Raw.PlayerGetItem` {#Raw.PlayerGetItem}

```go
func (RawAPI) PlayerGetItem(sel PlayerSel, slot int32) ([]string, bool, error)
```

PlayerGetItem calls the `player_get_item` slot.

- Parameters:
    - sel : `PlayerSel`
    - slot : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`player_get_item`](../cpp/player.md#player_get_item)

### `Raw.PlayerSetItem` {#Raw.PlayerSetItem}

```go
func (RawAPI) PlayerSetItem(sel PlayerSel, slot int32, itemSnbt string) (bool, error)
```

PlayerSetItem calls the `player_set_item` slot.

- Parameters:
    - sel : `PlayerSel`
    - slot : `int32`
    - itemSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`player_set_item`](../cpp/player.md#player_set_item)

### `Raw.PlayerGetEquipment` {#Raw.PlayerGetEquipment}

```go
func (RawAPI) PlayerGetEquipment(sel PlayerSel) ([]string, bool, error)
```

PlayerGetEquipment calls the `player_get_equipment` slot.

All equipment as SNBT: \[{slot, `item_snbt`},…\] slot: 0=mainhand 1=offhand 2-5=armor

- Parameters:
    - sel : `PlayerSel`
- Return type: `([]string, bool, error)`
- Slots: [`player_get_equipment`](../cpp/player.md#player_get_equipment)

### `Raw.PlayerGetCooldown` {#Raw.PlayerGetCooldown}

```go
func (RawAPI) PlayerGetCooldown(sel PlayerSel, itemName string) (int32, error)
```

PlayerGetCooldown calls the `player_get_cooldown` slot.

Ticks remaining for an item cooldown (-1 if not on cooldown / player offline).

- Parameters:
    - sel : `PlayerSel`
    - itemName : `string`
- Return type: `(int32, error)`
- Slots: [`player_get_cooldown`](../cpp/player.md#player_get_cooldown)

### `Raw.PlayerStartCooldown` {#Raw.PlayerStartCooldown}

```go
func (RawAPI) PlayerStartCooldown(sel PlayerSel, itemName string, ticks int32) (bool, error)
```

PlayerStartCooldown calls the `player_start_cooldown` slot.

- Parameters:
    - sel : `PlayerSel`
    - itemName : `string`
    - ticks : `int32`
- Return type: `(bool, error)`
- Slots: [`player_start_cooldown`](../cpp/player.md#player_start_cooldown)

### `Raw.PlayerGetNetworkStatus` {#Raw.PlayerGetNetworkStatus}

```go
func (RawAPI) PlayerGetNetworkStatus(sel PlayerSel) ([]string, bool, error)
```

PlayerGetNetworkStatus calls the `player_get_network_status` slot.

- Parameters:
    - sel : `PlayerSel`
- Return type: `([]string, bool, error)`
- Slots: [`player_get_network_status`](../cpp/player.md#player_get_network_status)

### `Raw.PlayerSendTitle` {#Raw.PlayerSendTitle}

```go
func (RawAPI) PlayerSendTitle(sel PlayerSel, typeArg int32, text string, fadeInTicks int32, stayTicks int32, fadeOutTicks int32) (bool, error)
```

PlayerSendTitle calls the `player_send_title` slot.

Titles The old title verb of the player reached the client by running the console command `title "<name>" title <text>`. Three things are wrong with that and none of them are theoretical: - the text is pasted into a command line unquoted, so a plot named `He said "hi"` truncates the command; - `title`'s text parameter is a `message`, which expands selectors — a plot named `@e` is a command injection, not a name; - `/title` has no way to set fade/stay for the same call, so timing is whatever the client last stored. This slot builds a real SetTitlePacket instead. No wire format crosses the FFI (the packet is constructed field-by-field on this side), so it survives protocol bumps the way `spawn_particle_for` does.

- Parameters:
    - sel : `PlayerSel`
    - typeArg : `int32`
    - text : `string`
    - fadeInTicks : `int32`
    - stayTicks : `int32`
    - fadeOutTicks : `int32`
- Return type: `(bool, error)`
- Slots: [`player_send_title`](../cpp/player.md#player_send_title)

### `Raw.PlayerConnId` {#Raw.PlayerConnId}

```go
func (RawAPI) PlayerConnId(who PlayerSel) (uint64, error)
```

PlayerConnId calls the `player_conn_id` slot.

This player's connection id — the same number packet interceptors see in the packet context.

- Parameters:
    - who : `PlayerSel`
- Return type: `(uint64, error)`
- Slots: [`player_conn_id`](../cpp/player.md#player_conn_id)

### `Raw.PlayerSendTimeScale` {#Raw.PlayerSendTimeScale}

```go
func (RawAPI) PlayerSendTimeScale(player PlayerSel, scale float32) (bool, error)
```

PlayerSendTimeScale calls the `player_send_time_scale` slot.

Sends one SimTimeScale level event to the selected player. The server timer and abilities are unchanged.

- Parameters:
    - player : `PlayerSel`
    - scale : `float32`
- Return type: `(bool, error)`
- Slots: [`player_send_time_scale`](../cpp/player.md#player_send_time_scale)

### `Raw.PlayerViewMode` {#Raw.PlayerViewMode}

```go
func (RawAPI) PlayerViewMode(player PlayerSel, mode int32) (bool, error)
```

PlayerViewMode calls the `player_view_mode` slot.

Sends a client-only game mode. Pass -1 to restore the authoritative mode and resynchronize abilities.

- Parameters:
    - player : `PlayerSel`
    - mode : `int32`
- Return type: `(bool, error)`
- Slots: [`player_view_mode`](../cpp/player.md#player_view_mode)

### `Raw.PlayerCreateReplica` {#Raw.PlayerCreateReplica}

```go
func (RawAPI) PlayerCreateReplica(viewer PlayerSel, source PlayerSel) (uint64, error)
```

PlayerCreateReplica calls the `player_create_replica` slot.

Shows a client-only replica of the source to the viewer with fresh identities, current appearance and skin. Returns a mod-owned handle, zero on failure.

- Parameters:
    - viewer : `PlayerSel`
    - source : `PlayerSel`
- Return type: `(uint64, error)`
- Slots: [`player_create_replica`](../cpp/player.md#player_create_replica)

### `Raw.PlayerRemoveReplica` {#Raw.PlayerRemoveReplica}

```go
func (RawAPI) PlayerRemoveReplica(id uint64) (bool, error)
```

PlayerRemoveReplica calls the `player_remove_replica` slot.

Removes a replica created by this mod. A disconnected viewer also releases the handle.

- Parameters:
    - id : `uint64`
- Return type: `(bool, error)`
- Slots: [`player_remove_replica`](../cpp/player.md#player_remove_replica)

### `Raw.PlayerShowBlock` {#Raw.PlayerShowBlock}

```go
func (RawAPI) PlayerShowBlock(sel PlayerSel, x int32, y int32, z int32, block string) (bool, error)
```

PlayerShowBlock calls the `player_show_block` slot.

Shows block `block` (an id such as "minecraft:barrier") at x y z of the player's dimension to this player alone; the world and every other player keep the real block. An empty `block` shows the real block again. The client keeps what it was shown until that block changes or its chunk is sent again, so a caller that moves a shown block restores the old place. False for a player offline, an unknown id, or a packet this version builds differently. Server thread only.

- Parameters:
    - sel : `PlayerSel`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - block : `string`
- Return type: `(bool, error)`
- Slots: [`player_show_block`](../cpp/player.md#player_show_block)

### `Raw.PlayerSetInputLock` {#Raw.PlayerSetInputLock}

```go
func (RawAPI) PlayerSetInputLock(sel PlayerSel, input int32, locked bool) (bool, error)
```

PlayerSetInputLock calls the `player_set_input_lock` slot.

Locks or frees one group of the player's own inputs, a PIER\_INPUT\_\* value, as /inputpermission does. The server keeps the lock and tells the client. An input that two locked groups share stays locked until both are free. `PIER_PPROP_INPUT_LOCKS` reads what is locked. False for a player offline or an unknown group. Server thread only.

- Parameters:
    - sel : `PlayerSel`
    - input : `int32`
    - locked : `bool`
- Return type: `(bool, error)`
- Slots: [`player_set_input_lock`](../cpp/player.md#player_set_input_lock)

## Actors {#raw-entity}

### `Raw.ActorSnapshot` {#Raw.ActorSnapshot}

```go
func (RawAPI) ActorSnapshot(id ActorID) ([]string, bool, error)
```

ActorSnapshot calls the `actor_snapshot` slot.

Full `Actor::save` NBT as SNBT.

- Parameters:
    - id : `ActorID`
- Return type: `([]string, bool, error)`
- Slots: [`actor_snapshot`](../cpp/entity.md#actor_snapshot)

### `Raw.ActorGetNum` {#Raw.ActorGetNum}

```go
func (RawAPI) ActorGetNum(id ActorID, prop int32) (float64, bool, error)
```

ActorGetNum calls the `actor_get_num` slot.

- Parameters:
    - id : `ActorID`
    - prop : `int32`
- Return type: `(float64, bool, error)`
- Slots: [`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Raw.ActorGetStr` {#Raw.ActorGetStr}

```go
func (RawAPI) ActorGetStr(id ActorID, prop int32) ([]string, bool, error)
```

ActorGetStr calls the `actor_get_str` slot.

- Parameters:
    - id : `ActorID`
    - prop : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Raw.ActorKill` {#Raw.ActorKill}

```go
func (RawAPI) ActorKill(id ActorID) (bool, error)
```

ActorKill calls the `actor_kill` slot.

Kills the actor. `Actor::kill`.

- Parameters:
    - id : `ActorID`
- Return type: `(bool, error)`
- Slots: [`actor_kill`](../cpp/entity.md#actor_kill)

### `Raw.ActorDespawn` {#Raw.ActorDespawn}

```go
func (RawAPI) ActorDespawn(id ActorID) (bool, error)
```

ActorDespawn calls the `actor_despawn` slot.

Removes the actor without killing it, so it drops nothing. `Actor::despawn`.

- Parameters:
    - id : `ActorID`
- Return type: `(bool, error)`
- Slots: [`actor_despawn`](../cpp/entity.md#actor_despawn)

### `Raw.ActorHeal` {#Raw.ActorHeal}

```go
func (RawAPI) ActorHeal(id ActorID, amount int32) (bool, error)
```

ActorHeal calls the `actor_heal` slot.

Heals the actor by `amount`. `Actor::heal`.

- Parameters:
    - id : `ActorID`
    - amount : `int32`
- Return type: `(bool, error)`
- Slots: [`actor_heal`](../cpp/entity.md#actor_heal)

### `Raw.ActorSetOnFire` {#Raw.ActorSetOnFire}

```go
func (RawAPI) ActorSetOnFire(id ActorID, seconds int32) (bool, error)
```

ActorSetOnFire calls the `actor_set_on_fire` slot.

Sets the actor on fire for `seconds` seconds. `Actor::setOnFire`.

- Parameters:
    - id : `ActorID`
    - seconds : `int32`
- Return type: `(bool, error)`
- Slots: [`actor_set_on_fire`](../cpp/entity.md#actor_set_on_fire)

### `Raw.ActorTeleport` {#Raw.ActorTeleport}

```go
func (RawAPI) ActorTeleport(id ActorID, dim int32, x float64, y float64, z float64) (bool, error)
```

ActorTeleport calls the `actor_teleport` slot.

Moves the actor to x, y, z in dimension `dim`, any registered dimension. `Actor::teleport`.

- Parameters:
    - id : `ActorID`
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `(bool, error)`
- Slots: [`actor_teleport`](../cpp/entity.md#actor_teleport)

### `Raw.ActorSetNameTag` {#Raw.ActorSetNameTag}

```go
func (RawAPI) ActorSetNameTag(id ActorID, name string) (bool, error)
```

ActorSetNameTag calls the `actor_set_name_tag` slot.

Sets the actor's name tag to `name`. `Actor::setNameTag`.

- Parameters:
    - id : `ActorID`
    - name : `string`
- Return type: `(bool, error)`
- Slots: [`actor_set_name_tag`](../cpp/entity.md#actor_set_name_tag)

### `Raw.ActorAddTag` {#Raw.ActorAddTag}

```go
func (RawAPI) ActorAddTag(id ActorID, tag string) ([]string, bool, error)
```

ActorAddTag calls the `actor_add_tag` slot.

Adds tag `tag`; writes "1" when the set of tags changed, else "0". `Actor::addTag`.

- Parameters:
    - id : `ActorID`
    - tag : `string`
- Return type: `([]string, bool, error)`
- Slots: [`actor_add_tag`](../cpp/entity.md#actor_add_tag)

### `Raw.ActorRemoveTag` {#Raw.ActorRemoveTag}

```go
func (RawAPI) ActorRemoveTag(id ActorID, tag string) ([]string, bool, error)
```

ActorRemoveTag calls the `actor_remove_tag` slot.

Removes tag `tag`; writes "1" when the set of tags changed, else "0". `Actor::removeTag`.

- Parameters:
    - id : `ActorID`
    - tag : `string`
- Return type: `([]string, bool, error)`
- Slots: [`actor_remove_tag`](../cpp/entity.md#actor_remove_tag)

### `Raw.ActorHasTag` {#Raw.ActorHasTag}

```go
func (RawAPI) ActorHasTag(id ActorID, tag string) ([]string, bool, error)
```

ActorHasTag calls the `actor_has_tag` slot.

Writes "1" when the actor has tag `tag`, else "0". `Actor::hasTag`.

- Parameters:
    - id : `ActorID`
    - tag : `string`
- Return type: `([]string, bool, error)`
- Slots: [`actor_has_tag`](../cpp/entity.md#actor_has_tag)

### `Raw.ActorAddEffect` {#Raw.ActorAddEffect}

```go
func (RawAPI) ActorAddEffect(id ActorID, effect string, ticks int32, amplifier int32, visible bool) (bool, error)
```

ActorAddEffect calls the `actor_add_effect` slot.

Gives the actor the effect named `effect` for `ticks` ticks at `amplifier`, with particles when `visible`. `MobEffect::getByName`, then `Actor::addEffect`.

- Parameters:
    - id : `ActorID`
    - effect : `string`
    - ticks : `int32`
    - amplifier : `int32`
    - visible : `bool`
- Return type: `(bool, error)`
- Slots: [`actor_add_effect`](../cpp/entity.md#actor_add_effect)

### `Raw.ActorRemoveEffect` {#Raw.ActorRemoveEffect}

```go
func (RawAPI) ActorRemoveEffect(id ActorID, effect string) (bool, error)
```

ActorRemoveEffect calls the `actor_remove_effect` slot.

Removes the effect named `effect`. `Actor::removeEffect`.

- Parameters:
    - id : `ActorID`
    - effect : `string`
- Return type: `(bool, error)`
- Slots: [`actor_remove_effect`](../cpp/entity.md#actor_remove_effect)

### `Raw.ActorClearEffects` {#Raw.ActorClearEffects}

```go
func (RawAPI) ActorClearEffects(id ActorID) (bool, error)
```

ActorClearEffects calls the `actor_clear_effects` slot.

Removes every effect. `Actor::removeAllEffects`.

- Parameters:
    - id : `ActorID`
- Return type: `(bool, error)`
- Slots: [`actor_clear_effects`](../cpp/entity.md#actor_clear_effects)

### `Raw.ActorHurt` {#Raw.ActorHurt}

```go
func (RawAPI) ActorHurt(id ActorID, damage float32) (bool, error)
```

ActorHurt calls the `actor_hurt` slot.

Deals `damage` to the actor from a generic damage source. `Actor::hurt`.

- Parameters:
    - id : `ActorID`
    - damage : `float32`
- Return type: `(bool, error)`
- Slots: [`actor_hurt`](../cpp/entity.md#actor_hurt)

### `Raw.ActorAttributeGet` {#Raw.ActorAttributeGet}

```go
func (RawAPI) ActorAttributeGet(id ActorID, name string) ([]string, bool, error)
```

ActorAttributeGet calls the `actor_attribute_get` slot.

Writes the current value of the attribute named `name`, such as "minecraft:health".

- Parameters:
    - id : `ActorID`
    - name : `string`
- Return type: `([]string, bool, error)`
- Slots: [`actor_attribute_get`](../cpp/entity.md#actor_attribute_get)

### `Raw.ActorAttributeInfo` {#Raw.ActorAttributeInfo}

```go
func (RawAPI) ActorAttributeInfo(id ActorID, name string) ([]string, bool, error)
```

ActorAttributeInfo calls the `actor_attribute_info` slot.

Writes the attribute named `name` as JSON `{current, min, max, default}`.

- Parameters:
    - id : `ActorID`
    - name : `string`
- Return type: `([]string, bool, error)`
- Slots: [`actor_attribute_info`](../cpp/entity.md#actor_attribute_info)

### `Raw.ActorSetVariant` {#Raw.ActorSetVariant}

```go
func (RawAPI) ActorSetVariant(id ActorID, variant float64) (bool, error)
```

ActorSetVariant calls the `actor_set_variant` slot.

Sets the actor's variant. `Actor::setVariant`.

- Parameters:
    - id : `ActorID`
    - variant : `float64`
- Return type: `(bool, error)`
- Slots: [`actor_set_variant`](../cpp/entity.md#actor_set_variant)

### `Raw.ActorSetMarkVariant` {#Raw.ActorSetMarkVariant}

```go
func (RawAPI) ActorSetMarkVariant(id ActorID, variant float64) (bool, error)
```

ActorSetMarkVariant calls the `actor_set_mark_variant` slot.

Sets the actor's mark variant. `Actor::setMarkVariant`.

- Parameters:
    - id : `ActorID`
    - variant : `float64`
- Return type: `(bool, error)`
- Slots: [`actor_set_mark_variant`](../cpp/entity.md#actor_set_mark_variant)

### `Raw.ActorSetPersistent` {#Raw.ActorSetPersistent}

```go
func (RawAPI) ActorSetPersistent(id ActorID) (bool, error)
```

ActorSetPersistent calls the `actor_set_persistent` slot.

Keeps the actor from despawning. `Actor::setPersistent`.

- Parameters:
    - id : `ActorID`
- Return type: `(bool, error)`
- Slots: [`actor_set_persistent`](../cpp/entity.md#actor_set_persistent)

### `Raw.ActorSetLeashHolder` {#Raw.ActorSetLeashHolder}

```go
func (RawAPI) ActorSetLeashHolder(id ActorID, holder ActorID) (bool, error)
```

ActorSetLeashHolder calls the `actor_set_leash_holder` slot.

Leashes the actor to actor `holder`. `Actor::setLeashHolder`.

- Parameters:
    - id : `ActorID`
    - holder : `ActorID`
- Return type: `(bool, error)`
- Slots: [`actor_set_leash_holder`](../cpp/entity.md#actor_set_leash_holder)

### `Raw.ActorSetInvisible` {#Raw.ActorSetInvisible}

```go
func (RawAPI) ActorSetInvisible(id ActorID, value bool) (bool, error)
```

ActorSetInvisible calls the `actor_set_invisible` slot.

Makes the actor invisible, or visible again. `Actor::setInvisible`.

- Parameters:
    - id : `ActorID`
    - value : `bool`
- Return type: `(bool, error)`
- Slots: [`actor_set_invisible`](../cpp/entity.md#actor_set_invisible)

### `Raw.ActorSetSneaking` {#Raw.ActorSetSneaking}

```go
func (RawAPI) ActorSetSneaking(id ActorID, value bool) (bool, error)
```

ActorSetSneaking calls the `actor_set_sneaking` slot.

Makes the actor sneak, or stand. `Actor::setSneaking`.

- Parameters:
    - id : `ActorID`
    - value : `bool`
- Return type: `(bool, error)`
- Slots: [`actor_set_sneaking`](../cpp/entity.md#actor_set_sneaking)

### `Raw.ActorSetNameTagVisible` {#Raw.ActorSetNameTagVisible}

```go
func (RawAPI) ActorSetNameTagVisible(id ActorID, value bool) (bool, error)
```

ActorSetNameTagVisible calls the `actor_set_name_tag_visible` slot.

Shows the actor's name tag, or hides it. `Actor::setNameTagVisible`.

- Parameters:
    - id : `ActorID`
    - value : `bool`
- Return type: `(bool, error)`
- Slots: [`actor_set_name_tag_visible`](../cpp/entity.md#actor_set_name_tag_visible)

### `Raw.ActorSetTarget` {#Raw.ActorSetTarget}

```go
func (RawAPI) ActorSetTarget(id ActorID, target ActorID) (bool, error)
```

ActorSetTarget calls the `actor_set_target` slot.

Sets the actor's target to actor `target`. `Actor::setTarget`.

- Parameters:
    - id : `ActorID`
    - target : `ActorID`
- Return type: `(bool, error)`
- Slots: [`actor_set_target`](../cpp/entity.md#actor_set_target)

### `Raw.ActorSetOwner` {#Raw.ActorSetOwner}

```go
func (RawAPI) ActorSetOwner(id ActorID, owner ActorID) (bool, error)
```

ActorSetOwner calls the `actor_set_owner` slot.

Sets the actor's owner to actor `owner`. `Actor::setOwner`.

- Parameters:
    - id : `ActorID`
    - owner : `ActorID`
- Return type: `(bool, error)`
- Slots: [`actor_set_owner`](../cpp/entity.md#actor_set_owner)

### `Raw.ActorBurn` {#Raw.ActorBurn}

```go
func (RawAPI) ActorBurn(id ActorID, damage int32) (bool, error)
```

ActorBurn calls the `actor_burn` slot.

Deals `damage` fire damage. `Actor::burn`.

- Parameters:
    - id : `ActorID`
    - damage : `int32`
- Return type: `(bool, error)`
- Slots: [`actor_burn`](../cpp/entity.md#actor_burn)

### `Raw.ActorStopFire` {#Raw.ActorStopFire}

```go
func (RawAPI) ActorStopFire(id ActorID) (bool, error)
```

ActorStopFire calls the `actor_stop_fire` slot.

Puts out the fire on the actor. `Actor::extinguishFire`.

- Parameters:
    - id : `ActorID`
- Return type: `(bool, error)`
- Slots: [`actor_stop_fire`](../cpp/entity.md#actor_stop_fire)

### `Raw.ActorSetVelocity` {#Raw.ActorSetVelocity}

```go
func (RawAPI) ActorSetVelocity(id ActorID, x float32, y float32, z float32) (bool, error)
```

ActorSetVelocity calls the `actor_set_velocity` slot.

Sets the velocity to x, y, z in blocks per tick. `Actor::setVelocity`.

- Parameters:
    - id : `ActorID`
    - x : `float32`
    - y : `float32`
    - z : `float32`
- Return type: `(bool, error)`
- Slots: [`actor_set_velocity`](../cpp/entity.md#actor_set_velocity)

### `Raw.ActorApplyImpulse` {#Raw.ActorApplyImpulse}

```go
func (RawAPI) ActorApplyImpulse(id ActorID, x float32, y float32, z float32) (bool, error)
```

ActorApplyImpulse calls the `actor_apply_impulse` slot.

Adds the impulse x, y, z to the velocity. `Actor::applyImpulse`.

- Parameters:
    - id : `ActorID`
    - x : `float32`
    - y : `float32`
    - z : `float32`
- Return type: `(bool, error)`
- Slots: [`actor_apply_impulse`](../cpp/entity.md#actor_apply_impulse)

### `Raw.ActorSetScoreTag` {#Raw.ActorSetScoreTag}

```go
func (RawAPI) ActorSetScoreTag(id ActorID, text string) (bool, error)
```

ActorSetScoreTag calls the `actor_set_score_tag` slot.

Sets the text shown under the actor's name; false when the actor has no score tag.

- Parameters:
    - id : `ActorID`
    - text : `string`
- Return type: `(bool, error)`
- Slots: [`actor_set_score_tag`](../cpp/entity.md#actor_set_score_tag)

### `Raw.ActorSetSkinId` {#Raw.ActorSetSkinId}

```go
func (RawAPI) ActorSetSkinId(id ActorID, skin int32) (bool, error)
```

ActorSetSkinId calls the `actor_set_skin_id` slot.

Sets the actor's skin id. `Actor::setSkinID`.

- Parameters:
    - id : `ActorID`
    - skin : `int32`
- Return type: `(bool, error)`
- Slots: [`actor_set_skin_id`](../cpp/entity.md#actor_set_skin_id)

### `Raw.ActorSetStrength` {#Raw.ActorSetStrength}

```go
func (RawAPI) ActorSetStrength(id ActorID, strength int32) (bool, error)
```

ActorSetStrength calls the `actor_set_strength` slot.

Sets the actor's strength. `Actor::setStrength`.

- Parameters:
    - id : `ActorID`
    - strength : `int32`
- Return type: `(bool, error)`
- Slots: [`actor_set_strength`](../cpp/entity.md#actor_set_strength)

### `Raw.ActorRemoveAllPassengers` {#Raw.ActorRemoveAllPassengers}

```go
func (RawAPI) ActorRemoveAllPassengers(id ActorID) (bool, error)
```

ActorRemoveAllPassengers calls the `actor_remove_all_passengers` slot.

Dismounts everything riding the actor. `Actor::removeAllPassengers`.

- Parameters:
    - id : `ActorID`
- Return type: `(bool, error)`
- Slots: [`actor_remove_all_passengers`](../cpp/entity.md#actor_remove_all_passengers)

### `Raw.ActorExecuteEvent` {#Raw.ActorExecuteEvent}

```go
func (RawAPI) ActorExecuteEvent(id ActorID, event string) (bool, error)
```

ActorExecuteEvent calls the `actor_execute_event` slot.

Fires the entity event named `event` on the actor. `Actor::executeEvent`.

- Parameters:
    - id : `ActorID`
    - event : `string`
- Return type: `(bool, error)`
- Slots: [`actor_execute_event`](../cpp/entity.md#actor_execute_event)

### `Raw.ActorSetSitting` {#Raw.ActorSetSitting}

```go
func (RawAPI) ActorSetSitting(id ActorID, value bool) (bool, error)
```

ActorSetSitting calls the `actor_set_sitting` slot.

Makes the actor sit, or stand. `Actor::setSitting`.

- Parameters:
    - id : `ActorID`
    - value : `bool`
- Return type: `(bool, error)`
- Slots: [`actor_set_sitting`](../cpp/entity.md#actor_set_sitting)

### `Raw.ActorStartRiding` {#Raw.ActorStartRiding}

```go
func (RawAPI) ActorStartRiding(id ActorID, vehicleId ActorID, force bool) (bool, error)
```

ActorStartRiding calls the `actor_start_riding` slot.

Mounts the actor on actor `vehicle_id`; with `force` it mounts even where the vehicle has no free seat. `Actor::startRiding`.

- Parameters:
    - id : `ActorID`
    - vehicleId : `ActorID`
    - force : `bool`
- Return type: `(bool, error)`
- Slots: [`actor_start_riding`](../cpp/entity.md#actor_start_riding)

### `Raw.ActorAttributeSet` {#Raw.ActorAttributeSet}

```go
func (RawAPI) ActorAttributeSet(id ActorID, name string, amount float32) (bool, error)
```

ActorAttributeSet calls the `actor_attribute_set` slot.

Sets the current value of the attribute named `name`. `BaseAttributeMap::setCurrentValue`.

- Parameters:
    - id : `ActorID`
    - name : `string`
    - amount : `float32`
- Return type: `(bool, error)`
- Slots: [`actor_attribute_set`](../cpp/entity.md#actor_attribute_set)

### `Raw.ActorAttributeSetMax` {#Raw.ActorAttributeSetMax}

```go
func (RawAPI) ActorAttributeSetMax(id ActorID, name string, amount float32) (bool, error)
```

ActorAttributeSetMax calls the `actor_attribute_set_max` slot.

Sets the maximum of the attribute named `name`. `BaseAttributeMap::setMaxValue`.

- Parameters:
    - id : `ActorID`
    - name : `string`
    - amount : `float32`
- Return type: `(bool, error)`
- Slots: [`actor_attribute_set_max`](../cpp/entity.md#actor_attribute_set_max)

### `Raw.ActorAttributeSetDefault` {#Raw.ActorAttributeSetDefault}

```go
func (RawAPI) ActorAttributeSetDefault(id ActorID, name string, amount float32) (bool, error)
```

ActorAttributeSetDefault calls the `actor_attribute_set_default` slot.

Sets the default value of the attribute named `name`. `BaseAttributeMap::setDefaultValue`.

- Parameters:
    - id : `ActorID`
    - name : `string`
    - amount : `float32`
- Return type: `(bool, error)`
- Slots: [`actor_attribute_set_default`](../cpp/entity.md#actor_attribute_set_default)

### `Raw.ActorAttributeList` {#Raw.ActorAttributeList}

```go
func (RawAPI) ActorAttributeList(id ActorID) ([]string, bool, error)
```

ActorAttributeList calls the `actor_attribute_list` slot.

Writes a JSON array of the names of the attributes this actor has, among the ones the attribute slots know.

- Parameters:
    - id : `ActorID`
- Return type: `([]string, bool, error)`
- Slots: [`actor_attribute_list`](../cpp/entity.md#actor_attribute_list)

### `Raw.ActorSetRotation` {#Raw.ActorSetRotation}

```go
func (RawAPI) ActorSetRotation(id ActorID, pitch float64, yaw float64) (bool, error)
```

ActorSetRotation calls the `actor_set_rotation` slot.

Sets the actor's rotation to `pitch` and `yaw` in degrees. `Actor::setRotationWrapped`.

- Parameters:
    - id : `ActorID`
    - pitch : `float64`
    - yaw : `float64`
- Return type: `(bool, error)`
- Slots: [`actor_set_rotation`](../cpp/entity.md#actor_set_rotation)

### `Raw.SpawnMob` {#Raw.SpawnMob}

```go
func (RawAPI) SpawnMob(dim int32, typeName string, x float64, y float64, z float64) (ActorID, bool, error)
```

SpawnMob calls the `spawn_mob` slot.

Spawn a mob (`Spawner::spawnMob`); on success \*out = its ActorUniqueID.

- Parameters:
    - dim : `int32`
    - typeName : `string`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `(ActorID, bool, error)`
- Slots: [`spawn_mob`](../cpp/entity.md#spawn_mob)

### `Raw.ActorGetVehicle` {#Raw.ActorGetVehicle}

```go
func (RawAPI) ActorGetVehicle(id ActorID) (ActorID, bool, error)
```

ActorGetVehicle calls the `actor_get_vehicle` slot.

Actor: relationships, equipment, effects, geometry (dedicated fns)

- Parameters:
    - id : `ActorID`
- Return type: `(ActorID, bool, error)`
- Slots: [`actor_get_vehicle`](../cpp/entity.md#actor_get_vehicle)

### `Raw.ActorGetFirstPassenger` {#Raw.ActorGetFirstPassenger}

```go
func (RawAPI) ActorGetFirstPassenger(id ActorID) (ActorID, bool, error)
```

ActorGetFirstPassenger calls the `actor_get_first_passenger` slot.

- Parameters:
    - id : `ActorID`
- Return type: `(ActorID, bool, error)`
- Slots: [`actor_get_first_passenger`](../cpp/entity.md#actor_get_first_passenger)

### `Raw.ActorGetOwner` {#Raw.ActorGetOwner}

```go
func (RawAPI) ActorGetOwner(id ActorID) (ActorID, bool, error)
```

ActorGetOwner calls the `actor_get_owner` slot.

- Parameters:
    - id : `ActorID`
- Return type: `(ActorID, bool, error)`
- Slots: [`actor_get_owner`](../cpp/entity.md#actor_get_owner)

### `Raw.ActorGetTarget` {#Raw.ActorGetTarget}

```go
func (RawAPI) ActorGetTarget(id ActorID) (ActorID, bool, error)
```

ActorGetTarget calls the `actor_get_target` slot.

- Parameters:
    - id : `ActorID`
- Return type: `(ActorID, bool, error)`
- Slots: [`actor_get_target`](../cpp/entity.md#actor_get_target)

### `Raw.ActorGetEquippedItem` {#Raw.ActorGetEquippedItem}

```go
func (RawAPI) ActorGetEquippedItem(id ActorID, slot int32) ([]string, bool, error)
```

ActorGetEquippedItem calls the `actor_get_equipped_item` slot.

slot: 0=mainhand 1=offhand 2=helmet 3=chestplate 4=leggings 5=boots

- Parameters:
    - id : `ActorID`
    - slot : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`actor_get_equipped_item`](../cpp/entity.md#actor_get_equipped_item)

### `Raw.ActorSetEquippedItem` {#Raw.ActorSetEquippedItem}

```go
func (RawAPI) ActorSetEquippedItem(id ActorID, slot int32, itemSnbt string) (bool, error)
```

ActorSetEquippedItem calls the `actor_set_equipped_item` slot.

- Parameters:
    - id : `ActorID`
    - slot : `int32`
    - itemSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`actor_set_equipped_item`](../cpp/entity.md#actor_set_equipped_item)

### `Raw.ActorGetEffects` {#Raw.ActorGetEffects}

```go
func (RawAPI) ActorGetEffects(id ActorID) ([]string, bool, error)
```

ActorGetEffects calls the `actor_get_effects` slot.

SNBT \[{id, ticks, amplifier, visible},…\]

- Parameters:
    - id : `ActorID`
- Return type: `([]string, bool, error)`
- Slots: [`actor_get_effects`](../cpp/entity.md#actor_get_effects)

### `Raw.ActorGetStatusFlag` {#Raw.ActorGetStatusFlag}

```go
func (RawAPI) ActorGetStatusFlag(id ActorID, flagIndex int32) (bool, error)
```

ActorGetStatusFlag calls the `actor_get_status_flag` slot.

`flag_index`: ActorFlags enum value (0-based).

- Parameters:
    - id : `ActorID`
    - flagIndex : `int32`
- Return type: `(bool, error)`
- Slots: [`actor_get_status_flag`](../cpp/entity.md#actor_get_status_flag)

### `Raw.ActorSetStatusFlag` {#Raw.ActorSetStatusFlag}

```go
func (RawAPI) ActorSetStatusFlag(id ActorID, flagIndex int32, value bool) (bool, error)
```

ActorSetStatusFlag calls the `actor_set_status_flag` slot.

- Parameters:
    - id : `ActorID`
    - flagIndex : `int32`
    - value : `bool`
- Return type: `(bool, error)`
- Slots: [`actor_set_status_flag`](../cpp/entity.md#actor_set_status_flag)

### `Raw.ActorTraceRay` {#Raw.ActorTraceRay}

```go
func (RawAPI) ActorTraceRay(id ActorID, maxDist float32, includeActors bool, includeBlocks bool) ([]string, bool, error)
```

ActorTraceRay calls the `actor_trace_ray` slot.

SNBT {type:"entity"|"block"|"none", pos:\[x,y,z\], `entity_id`?, `block_name`?}

- Parameters:
    - id : `ActorID`
    - maxDist : `float32`
    - includeActors : `bool`
    - includeBlocks : `bool`
- Return type: `([]string, bool, error)`
- Slots: [`actor_trace_ray`](../cpp/entity.md#actor_trace_ray)

### `Raw.ActorDistanceTo` {#Raw.ActorDistanceTo}

```go
func (RawAPI) ActorDistanceTo(id ActorID, other ActorID) (float64, bool, error)
```

ActorDistanceTo calls the `actor_distance_to` slot.

- Parameters:
    - id : `ActorID`
    - other : `ActorID`
- Return type: `(float64, bool, error)`
- Slots: [`actor_distance_to`](../cpp/entity.md#actor_distance_to)

### `Raw.ActorGetAabb` {#Raw.ActorGetAabb}

```go
func (RawAPI) ActorGetAabb(id ActorID) ([]string, bool, error)
```

ActorGetAabb calls the `actor_get_aabb` slot.

SNBT {min:\[x,y,z\], max:\[x,y,z\]}

- Parameters:
    - id : `ActorID`
- Return type: `([]string, bool, error)`
- Slots: [`actor_get_aabb`](../cpp/entity.md#actor_get_aabb)

### `Raw.ActorClone` {#Raw.ActorClone}

```go
func (RawAPI) ActorClone(id ActorID, dim int32, x float64, y float64, z float64) (ActorID, bool, error)
```

ActorClone calls the `actor_clone` slot.

- Parameters:
    - id : `ActorID`
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `(ActorID, bool, error)`
- Slots: [`actor_clone`](../cpp/entity.md#actor_clone)

### `Raw.ActorTraceWithoutLiquids` {#Raw.ActorTraceWithoutLiquids}

```go
func (RawAPI) ActorTraceWithoutLiquids(actor ActorID, maxDist float32, includeActors bool) ([]string, bool, error)
```

ActorTraceWithoutLiquids calls the `actor_trace_without_liquids` slot.

Traces the actor's line of sight against blocks whose material is not liquid. When `include_actors` is true, actors can be hit before the first matching block. Returns the same hit record as `edit_trace_ray`. A miss is a successful query. Server thread; returns false for a missing actor or sink, or an invalid distance.

- Parameters:
    - actor : `ActorID`
    - maxDist : `float32`
    - includeActors : `bool`
- Return type: `([]string, bool, error)`
- Slots: [`actor_trace_without_liquids`](../cpp/entity.md#actor_trace_without_liquids)

### `Raw.ActorKeepContacts` {#Raw.ActorKeepContacts}

```go
func (RawAPI) ActorKeepContacts(enabled bool) (bool, error)
```

ActorKeepContacts calls the `actor_keep_contacts` slot.

Keeps projectiles that rest in a block, such as arrows and tridents, where they were saved when their chunk loads. The engine's first collision pass pushes an embedded one out of its block, and it falls. Only one whose block is still there is put back. Off by default, and on while any mod asks for it. A mod's request ends with it or with `enabled` false. False if a hook could not be installed. Thread-safe.

- Parameters:
    - enabled : `bool`
- Return type: `(bool, error)`
- Slots: [`actor_keep_contacts`](../cpp/entity.md#actor_keep_contacts)

### `Raw.ActorRestInBlock` {#Raw.ActorRestInBlock}

```go
func (RawAPI) ActorRestInBlock(id ActorID, x float64, y float64, z float64, hitX float64, hitY float64, hitZ float64) (bool, error)
```

ActorRestInBlock calls the `actor_rest_in_block` slot.

Puts a projectile to rest in the block its StuckToBlockPos names, as an arrow or a trident rests that has hit it. One that `edit_spawn_entity_nbt` makes from a saved one is pushed out of its block by the engine's collision pass and falls; this call, in the same tick, puts it back. x, y, z is where it rests and hit\_\* the point it struck, both world coordinates within that block. Nothing of the hit happens again. False for an actor that is not a projectile or is moving, for points outside the block, and for a block that is air or not loaded. Server thread only.

- Parameters:
    - id : `ActorID`
    - x : `float64`
    - y : `float64`
    - z : `float64`
    - hitX : `float64`
    - hitY : `float64`
    - hitZ : `float64`
- Return type: `(bool, error)`
- Slots: [`actor_rest_in_block`](../cpp/entity.md#actor_rest_in_block)

## Blocks {#raw-block}

### `Raw.BlockGetNum` {#Raw.BlockGetNum}

```go
func (RawAPI) BlockGetNum(dim int32, x int32, y int32, z int32, prop int32) (float64, bool, error)
```

BlockGetNum calls the `block_get_num` slot.

§D blocks & block entities

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - prop : `int32`
- Return type: `(float64, bool, error)`
- Slots: [`block_get_num`](../cpp/block.md#block_get_num)

### `Raw.BlockGetStr` {#Raw.BlockGetStr}

```go
func (RawAPI) BlockGetStr(dim int32, x int32, y int32, z int32, prop int32) ([]string, bool, error)
```

BlockGetStr calls the `block_get_str` slot.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - prop : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`block_get_str`](../cpp/block.md#block_get_str)

### `Raw.BlockHasTag` {#Raw.BlockHasTag}

```go
func (RawAPI) BlockHasTag(dim int32, x int32, y int32, z int32, tag string) ([]string, bool, error)
```

BlockHasTag calls the `block_has_tag` slot.

Writes "1" when the block at x, y, z in `dim` has tag `tag`, else "0". `Block::hasTag`.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - tag : `string`
- Return type: `([]string, bool, error)`
- Slots: [`block_has_tag`](../cpp/block.md#block_has_tag)

### `Raw.BlockBreakWithDrops` {#Raw.BlockBreakWithDrops}

```go
func (RawAPI) BlockBreakWithDrops(dim int32, x int32, y int32, z int32) (bool, error)
```

BlockBreakWithDrops calls the `block_break_with_drops` slot.

Breaks the block at x, y, z in `dim` with its drops, as /setblock does in destroy mode; false when nothing was broken. `Level::destroyBlock`.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `(bool, error)`
- Slots: [`block_break_with_drops`](../cpp/block.md#block_break_with_drops)

### `Raw.BlockAsItem` {#Raw.BlockAsItem}

```go
func (RawAPI) BlockAsItem(dim int32, x int32, y int32, z int32, options string) ([]string, bool, error)
```

BlockAsItem calls the `block_as_item` slot.

Writes the block at x, y, z in `dim` as item SNBT. `options` "`without_data`" leaves out the data of its block actor.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - options : `string`
- Return type: `([]string, bool, error)`
- Slots: [`block_as_item`](../cpp/block.md#block_as_item)

### `Raw.BlockEntitySnbt` {#Raw.BlockEntitySnbt}

```go
func (RawAPI) BlockEntitySnbt(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

BlockEntitySnbt calls the `block_entity_snbt` slot.

`BlockActor::save` (with default SaveContext) as SNBT; false if none there.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`block_entity_snbt`](../cpp/block.md#block_entity_snbt)

### `Raw.BlockGetState` {#Raw.BlockGetState}

```go
func (RawAPI) BlockGetState(dim int32, x int32, y int32, z int32, stateName string) ([]string, bool, error)
```

BlockGetState calls the `block_get_state` slot.

Block: state get/set, collision shape (dedicated fns)

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - stateName : `string`
- Return type: `([]string, bool, error)`
- Slots: [`block_get_state`](../cpp/block.md#block_get_state)

### `Raw.BlockSetState` {#Raw.BlockSetState}

```go
func (RawAPI) BlockSetState(dim int32, x int32, y int32, z int32, stateName string, value string) (bool, error)
```

BlockSetState calls the `block_set_state` slot.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - stateName : `string`
    - value : `string`
- Return type: `(bool, error)`
- Slots: [`block_set_state`](../cpp/block.md#block_set_state)

### `Raw.BlockGetCollisionShape` {#Raw.BlockGetCollisionShape}

```go
func (RawAPI) BlockGetCollisionShape(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

BlockGetCollisionShape calls the `block_get_collision_shape` slot.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`block_get_collision_shape`](../cpp/block.md#block_get_collision_shape)

## Items and containers {#raw-item}

### `Raw.ItemGetNum` {#Raw.ItemGetNum}

```go
func (RawAPI) ItemGetNum(itemSnbt string, prop int32) (float64, bool, error)
```

ItemGetNum calls the `item_get_num` slot.

§E items (SNBT value objects) & containers

- Parameters:
    - itemSnbt : `string`
    - prop : `int32`
- Return type: `(float64, bool, error)`
- Slots: [`item_get_num`](../cpp/item.md#item_get_num)

### `Raw.ItemGetStr` {#Raw.ItemGetStr}

```go
func (RawAPI) ItemGetStr(itemSnbt string, prop int32) ([]string, bool, error)
```

ItemGetStr calls the `item_get_str` slot.

- Parameters:
    - itemSnbt : `string`
    - prop : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`item_get_str`](../cpp/item.md#item_get_str)

### `Raw.ItemSetCustomName` {#Raw.ItemSetCustomName}

```go
func (RawAPI) ItemSetCustomName(itemSnbt string, name string) ([]string, bool, error)
```

ItemSetCustomName calls the `item_set_custom_name` slot.

Writes `item_snbt` with the custom name `name`. `ItemStackBase::setCustomName`.

- Parameters:
    - itemSnbt : `string`
    - name : `string`
- Return type: `([]string, bool, error)`
- Slots: [`item_set_custom_name`](../cpp/item.md#item_set_custom_name)

### `Raw.ItemSetDamage` {#Raw.ItemSetDamage}

```go
func (RawAPI) ItemSetDamage(itemSnbt string, damage int32) ([]string, bool, error)
```

ItemSetDamage calls the `item_set_damage` slot.

Writes `item_snbt` with damage `damage`. `ItemStackBase::setDamageValue`.

- Parameters:
    - itemSnbt : `string`
    - damage : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`item_set_damage`](../cpp/item.md#item_set_damage)

### `Raw.ItemSetCount` {#Raw.ItemSetCount}

```go
func (RawAPI) ItemSetCount(itemSnbt string, count int32) ([]string, bool, error)
```

ItemSetCount calls the `item_set_count` slot.

Writes `item_snbt` with stack size `count`.

- Parameters:
    - itemSnbt : `string`
    - count : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`item_set_count`](../cpp/item.md#item_set_count)

### `Raw.ItemSetLore` {#Raw.ItemSetLore}

```go
func (RawAPI) ItemSetLore(itemSnbt string, loreSnbt string) ([]string, bool, error)
```

ItemSetLore calls the `item_set_lore` slot.

Writes `item_snbt` with the lore `lore_snbt`, an SNBT list of lines such as \["l1","l2"\]. `ItemStackBase::setCustomLore`.

- Parameters:
    - itemSnbt : `string`
    - loreSnbt : `string`
- Return type: `([]string, bool, error)`
- Slots: [`item_set_lore`](../cpp/item.md#item_set_lore)

### `Raw.ItemSetUnbreakable` {#Raw.ItemSetUnbreakable}

```go
func (RawAPI) ItemSetUnbreakable(itemSnbt string, unbreakable bool) ([]string, bool, error)
```

ItemSetUnbreakable calls the `item_set_unbreakable` slot.

Writes `item_snbt` made unbreakable, or breakable again. `ItemStackBase::setUnbreakable`.

- Parameters:
    - itemSnbt : `string`
    - unbreakable : `bool`
- Return type: `([]string, bool, error)`
- Slots: [`item_set_unbreakable`](../cpp/item.md#item_set_unbreakable)

### `Raw.ItemHurtAndBreak` {#Raw.ItemHurtAndBreak}

```go
func (RawAPI) ItemHurtAndBreak(itemSnbt string, damage int32) ([]string, bool, error)
```

ItemHurtAndBreak calls the `item_hurt_and_break` slot.

Writes `item_snbt` after `damage` points of wear. `ItemStackBase::hurtAndBreak`.

- Parameters:
    - itemSnbt : `string`
    - damage : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`item_hurt_and_break`](../cpp/item.md#item_hurt_and_break)

### `Raw.ItemSetRepairCost` {#Raw.ItemSetRepairCost}

```go
func (RawAPI) ItemSetRepairCost(itemSnbt string, cost int32) ([]string, bool, error)
```

ItemSetRepairCost calls the `item_set_repair_cost` slot.

Writes `item_snbt` with anvil repair cost `cost`. `ItemStackBase::setRepairCost`.

- Parameters:
    - itemSnbt : `string`
    - cost : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`item_set_repair_cost`](../cpp/item.md#item_set_repair_cost)

### `Raw.ItemAddEnchant` {#Raw.ItemAddEnchant}

```go
func (RawAPI) ItemAddEnchant(itemSnbt string, enchant string) ([]string, bool, error)
```

ItemAddEnchant calls the `item_add_enchant` slot.

Writes `item_snbt` with the enchantment `enchant`, written "name:level".

- Parameters:
    - itemSnbt : `string`
    - enchant : `string`
- Return type: `([]string, bool, error)`
- Slots: [`item_add_enchant`](../cpp/item.md#item_add_enchant)

### `Raw.ItemRemoveEnchants` {#Raw.ItemRemoveEnchants}

```go
func (RawAPI) ItemRemoveEnchants(itemSnbt string) ([]string, bool, error)
```

ItemRemoveEnchants calls the `item_remove_enchants` slot.

Writes `item_snbt` without its enchantments. `ItemStackBase::removeEnchants`.

- Parameters:
    - itemSnbt : `string`
- Return type: `([]string, bool, error)`
- Slots: [`item_remove_enchants`](../cpp/item.md#item_remove_enchants)

### `Raw.ItemClearLore` {#Raw.ItemClearLore}

```go
func (RawAPI) ItemClearLore(itemSnbt string) ([]string, bool, error)
```

ItemClearLore calls the `item_clear_lore` slot.

Writes `item_snbt` without its lore. `ItemStackBase::clearCustomLore`.

- Parameters:
    - itemSnbt : `string`
- Return type: `([]string, bool, error)`
- Slots: [`item_clear_lore`](../cpp/item.md#item_clear_lore)

### `Raw.ItemResetName` {#Raw.ItemResetName}

```go
func (RawAPI) ItemResetName(itemSnbt string) ([]string, bool, error)
```

ItemResetName calls the `item_reset_name` slot.

Writes `item_snbt` without its custom name. `ItemStackBase::resetHoverName`.

- Parameters:
    - itemSnbt : `string`
- Return type: `([]string, bool, error)`
- Slots: [`item_reset_name`](../cpp/item.md#item_reset_name)

### `Raw.ItemSetCanDestroy` {#Raw.ItemSetCanDestroy}

```go
func (RawAPI) ItemSetCanDestroy(itemSnbt string, blocksSnbt string) ([]string, bool, error)
```

ItemSetCanDestroy calls the `item_set_can_destroy` slot.

Writes `item_snbt` that may break only the blocks in `blocks_snbt`, an SNBT list of names. `ItemStackBase::setCanDestroy`.

- Parameters:
    - itemSnbt : `string`
    - blocksSnbt : `string`
- Return type: `([]string, bool, error)`
- Slots: [`item_set_can_destroy`](../cpp/item.md#item_set_can_destroy)

### `Raw.ItemSetCanPlaceOn` {#Raw.ItemSetCanPlaceOn}

```go
func (RawAPI) ItemSetCanPlaceOn(itemSnbt string, blocksSnbt string) ([]string, bool, error)
```

ItemSetCanPlaceOn calls the `item_set_can_place_on` slot.

Writes `item_snbt` that may be placed only on the blocks in `blocks_snbt`, an SNBT list of names. `ItemStackBase::setCanPlaceOn`.

- Parameters:
    - itemSnbt : `string`
    - blocksSnbt : `string`
- Return type: `([]string, bool, error)`
- Slots: [`item_set_can_place_on`](../cpp/item.md#item_set_can_place_on)

### `Raw.ContainerSize` {#Raw.ContainerSize}

```go
func (RawAPI) ContainerSize(ref ContainerRef) (int32, bool, error)
```

ContainerSize calls the `container_size` slot.

- Parameters:
    - ref : `ContainerRef`
- Return type: `(int32, bool, error)`
- Slots: [`container_size`](../cpp/item.md#container_size)

### `Raw.ContainerGetItem` {#Raw.ContainerGetItem}

```go
func (RawAPI) ContainerGetItem(ref ContainerRef, slot int32) ([]string, bool, error)
```

ContainerGetItem calls the `container_get_item` slot.

Slot content as item SNBT (empty slots yield the air item's SNBT).

- Parameters:
    - ref : `ContainerRef`
    - slot : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`container_get_item`](../cpp/item.md#container_get_item)

### `Raw.ContainerSetItem` {#Raw.ContainerSetItem}

```go
func (RawAPI) ContainerSetItem(ref ContainerRef, slot int32, itemSnbt string) (bool, error)
```

ContainerSetItem calls the `container_set_item` slot.

- Parameters:
    - ref : `ContainerRef`
    - slot : `int32`
    - itemSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`container_set_item`](../cpp/item.md#container_set_item)

### `Raw.ContainerAddItem` {#Raw.ContainerAddItem}

```go
func (RawAPI) ContainerAddItem(ref ContainerRef, itemSnbt string) (bool, error)
```

ContainerAddItem calls the `container_add_item` slot.

- Parameters:
    - ref : `ContainerRef`
    - itemSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`container_add_item`](../cpp/item.md#container_add_item)

### `Raw.ContainerRemoveItem` {#Raw.ContainerRemoveItem}

```go
func (RawAPI) ContainerRemoveItem(ref ContainerRef, slot int32, count int32) (bool, error)
```

ContainerRemoveItem calls the `container_remove_item` slot.

- Parameters:
    - ref : `ContainerRef`
    - slot : `int32`
    - count : `int32`
- Return type: `(bool, error)`
- Slots: [`container_remove_item`](../cpp/item.md#container_remove_item)

### `Raw.ContainerClear` {#Raw.ContainerClear}

```go
func (RawAPI) ContainerClear(ref ContainerRef) (bool, error)
```

ContainerClear calls the `container_clear` slot.

- Parameters:
    - ref : `ContainerRef`
- Return type: `(bool, error)`
- Slots: [`container_clear`](../cpp/item.md#container_clear)

### `Raw.ItemGetEnchants` {#Raw.ItemGetEnchants}

```go
func (RawAPI) ItemGetEnchants(itemSnbt string) ([]string, bool, error)
```

ItemGetEnchants calls the `item_get_enchants` slot.

SNBT \[{id, level},…\]

- Parameters:
    - itemSnbt : `string`
- Return type: `([]string, bool, error)`
- Slots: [`item_get_enchants`](../cpp/item.md#item_get_enchants)

### `Raw.ItemSetEnchants` {#Raw.ItemSetEnchants}

```go
func (RawAPI) ItemSetEnchants(itemSnbt string, enchantsSnbt string) ([]string, bool, error)
```

ItemSetEnchants calls the `item_set_enchants` slot.

Replace the enchantments on a snapshot. Input is \[{id,level},…\], with unique names or numeric IDs and positive vanilla levels. An empty list clears the set. On failure no output is emitted.

- Parameters:
    - itemSnbt : `string`
    - enchantsSnbt : `string`
- Return type: `([]string, bool, error)`
- Slots: [`item_set_enchants`](../cpp/item.md#item_set_enchants)

### `Raw.ItemMatches` {#Raw.ItemMatches}

```go
func (RawAPI) ItemMatches(a string, b string) (bool, error)
```

ItemMatches calls the `item_matches` slot.

Compares two item snapshots with Bedrock's matchesItem, ignoring stack count. Returns false for an unreadable snapshot or a mismatch. Server thread only.

- Parameters:
    - a : `string`
    - b : `string`
- Return type: `(bool, error)`
- Slots: [`item_matches`](../cpp/item.md#item_matches)

### `Raw.ItemGetUserData` {#Raw.ItemGetUserData}

```go
func (RawAPI) ItemGetUserData(itemSnbt string) ([]string, bool, error)
```

ItemGetUserData calls the `item_get_user_data` slot.

- Parameters:
    - itemSnbt : `string`
- Return type: `([]string, bool, error)`
- Slots: [`item_get_user_data`](../cpp/item.md#item_get_user_data)

### `Raw.ContainerRefresh` {#Raw.ContainerRefresh}

```go
func (RawAPI) ContainerRefresh(ref ContainerRef) (bool, error)
```

ContainerRefresh calls the `container_refresh` slot.

Resend a player-owned container (which 0..3) to its owner. Returns false for block containers (which == 4) — a chest has no single owner to resend to; its viewers are refreshed by the engine's own container transaction path.

- Parameters:
    - ref : `ContainerRef`
- Return type: `(bool, error)`
- Slots: [`container_refresh`](../cpp/item.md#container_refresh)

## Scoreboard {#raw-scoreboard}

### `Raw.ScoreboardAddObjective` {#Raw.ScoreboardAddObjective}

```go
func (RawAPI) ScoreboardAddObjective(objective string, display string) (bool, error)
```

ScoreboardAddObjective calls the `scoreboard_add_objective` slot.

Adds a dummy objective `objective` shown as `display`. `Scoreboard::addObjective`.

- Parameters:
    - objective : `string`
    - display : `string`
- Return type: `(bool, error)`
- Slots: [`scoreboard_add_objective`](../cpp/scoreboard.md#scoreboard_add_objective)

### `Raw.ScoreboardRemoveObjective` {#Raw.ScoreboardRemoveObjective}

```go
func (RawAPI) ScoreboardRemoveObjective(objective string) (bool, error)
```

ScoreboardRemoveObjective calls the `scoreboard_remove_objective` slot.

Removes objective `objective`. `Scoreboard::removeObjective`.

- Parameters:
    - objective : `string`
- Return type: `(bool, error)`
- Slots: [`scoreboard_remove_objective`](../cpp/scoreboard.md#scoreboard_remove_objective)

### `Raw.ScoreboardListObjectives` {#Raw.ScoreboardListObjectives}

```go
func (RawAPI) ScoreboardListObjectives() ([]string, bool, error)
```

ScoreboardListObjectives calls the `scoreboard_list_objectives` slot.

Writes the objectives as SNBT `[{name,display},…]`. `Scoreboard::getObjectives`.

- Return type: `([]string, bool, error)`
- Slots: [`scoreboard_list_objectives`](../cpp/scoreboard.md#scoreboard_list_objectives)

### `Raw.ScoreboardGetScore` {#Raw.ScoreboardGetScore}

```go
func (RawAPI) ScoreboardGetScore(objective string, name string) ([]string, bool, error)
```

ScoreboardGetScore calls the `scoreboard_get_score` slot.

Writes the score of `name`, a player or fake player name, in `objective`. `Objective::getPlayerScore`.

- Parameters:
    - objective : `string`
    - name : `string`
- Return type: `([]string, bool, error)`
- Slots: [`scoreboard_get_score`](../cpp/scoreboard.md#scoreboard_get_score)

### `Raw.ScoreboardSetScore` {#Raw.ScoreboardSetScore}

```go
func (RawAPI) ScoreboardSetScore(objective string, name string, value int64) ([]string, bool, error)
```

ScoreboardSetScore calls the `scoreboard_set_score` slot.

Sets the score of `name` in `objective` to `value` and writes the new score.

- Parameters:
    - objective : `string`
    - name : `string`
    - value : `int64`
- Return type: `([]string, bool, error)`
- Slots: [`scoreboard_set_score`](../cpp/scoreboard.md#scoreboard_set_score)

### `Raw.ScoreboardAddScore` {#Raw.ScoreboardAddScore}

```go
func (RawAPI) ScoreboardAddScore(objective string, name string, value int64) ([]string, bool, error)
```

ScoreboardAddScore calls the `scoreboard_add_score` slot.

Adds `value` to the score of `name` in `objective` and writes the new score.

- Parameters:
    - objective : `string`
    - name : `string`
    - value : `int64`
- Return type: `([]string, bool, error)`
- Slots: [`scoreboard_add_score`](../cpp/scoreboard.md#scoreboard_add_score)

### `Raw.ScoreboardReduceScore` {#Raw.ScoreboardReduceScore}

```go
func (RawAPI) ScoreboardReduceScore(objective string, name string, value int64) ([]string, bool, error)
```

ScoreboardReduceScore calls the `scoreboard_reduce_score` slot.

Takes `value` from the score of `name` in `objective` and writes the new score.

- Parameters:
    - objective : `string`
    - name : `string`
    - value : `int64`
- Return type: `([]string, bool, error)`
- Slots: [`scoreboard_reduce_score`](../cpp/scoreboard.md#scoreboard_reduce_score)

### `Raw.ScoreboardResetScore` {#Raw.ScoreboardResetScore}

```go
func (RawAPI) ScoreboardResetScore(objective string, name string) (bool, error)
```

ScoreboardResetScore calls the `scoreboard_reset_score` slot.

Removes the score of `name` from `objective`. `Scoreboard::resetPlayerScore`.

- Parameters:
    - objective : `string`
    - name : `string`
- Return type: `(bool, error)`
- Slots: [`scoreboard_reset_score`](../cpp/scoreboard.md#scoreboard_reset_score)

### `Raw.ScoreboardSetDisplay` {#Raw.ScoreboardSetDisplay}

```go
func (RawAPI) ScoreboardSetDisplay(slot string, objective string) (bool, error)
```

ScoreboardSetDisplay calls the `scoreboard_set_display` slot.

Shows `objective` in display slot `slot`: "sidebar", "list" or "belowname".

- Parameters:
    - slot : `string`
    - objective : `string`
- Return type: `(bool, error)`
- Slots: [`scoreboard_set_display`](../cpp/scoreboard.md#scoreboard_set_display)

### `Raw.ScoreboardClearDisplay` {#Raw.ScoreboardClearDisplay}

```go
func (RawAPI) ScoreboardClearDisplay(slot string) (bool, error)
```

ScoreboardClearDisplay calls the `scoreboard_clear_display` slot.

Clears display slot `slot`.

- Parameters:
    - slot : `string`
- Return type: `(bool, error)`
- Slots: [`scoreboard_clear_display`](../cpp/scoreboard.md#scoreboard_clear_display)

## NBT and the key-value database {#raw-data}

### `Raw.NbtBinaryToSnbt` {#Raw.NbtBinaryToSnbt}

```go
func (RawAPI) NbtBinaryToSnbt(data []byte, fmt int32) ([]string, bool, error)
```

NbtBinaryToSnbt calls the `nbt_binary_to_snbt` slot.

- Parameters:
    - data : `[]byte`
    - fmt : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`nbt_binary_to_snbt`](../cpp/data.md#nbt_binary_to_snbt)

### `Raw.KvdbOpen` {#Raw.KvdbOpen}

```go
func (RawAPI) KvdbOpen(path string, createIfMissing bool) (KvDbHandle, error)
```

KvdbOpen calls the `kvdb_open` slot.

KvDb: THREAD-SAFE (internal mutex). Paths are confined to the mod's own data directory; ".." and absolute paths are rejected. Handles are owned by the loader and force-closed (with a warning) at mod unload.

- Parameters:
    - path : `string`
    - createIfMissing : `bool`
- Return type: `(KvDbHandle, error)`
- Slots: [`kvdb_open`](../cpp/data.md#kvdb_open)

### `Raw.KvdbClose` {#Raw.KvdbClose}

```go
func (RawAPI) KvdbClose(hArg KvDbHandle) error
```

KvdbClose calls the `kvdb_close` slot.

- Parameters:
    - hArg : `KvDbHandle`
- Return type: `error`
- Slots: [`kvdb_close`](../cpp/data.md#kvdb_close)

### `Raw.KvdbGet` {#Raw.KvdbGet}

```go
func (RawAPI) KvdbGet(hArg KvDbHandle, key string) ([]string, bool, error)
```

KvdbGet calls the `kvdb_get` slot.

- Parameters:
    - hArg : `KvDbHandle`
    - key : `string`
- Return type: `([]string, bool, error)`
- Slots: [`kvdb_get`](../cpp/data.md#kvdb_get)

### `Raw.KvdbSet` {#Raw.KvdbSet}

```go
func (RawAPI) KvdbSet(hArg KvDbHandle, key string, value string) (bool, error)
```

KvdbSet calls the `kvdb_set` slot.

- Parameters:
    - hArg : `KvDbHandle`
    - key : `string`
    - value : `string`
- Return type: `(bool, error)`
- Slots: [`kvdb_set`](../cpp/data.md#kvdb_set)

### `Raw.KvdbDel` {#Raw.KvdbDel}

```go
func (RawAPI) KvdbDel(hArg KvDbHandle, key string) (bool, error)
```

KvdbDel calls the `kvdb_del` slot.

- Parameters:
    - hArg : `KvDbHandle`
    - key : `string`
- Return type: `(bool, error)`
- Slots: [`kvdb_del`](../cpp/data.md#kvdb_del)

### `Raw.KvdbHas` {#Raw.KvdbHas}

```go
func (RawAPI) KvdbHas(hArg KvDbHandle, key string) (bool, error)
```

KvdbHas calls the `kvdb_has` slot.

- Parameters:
    - hArg : `KvDbHandle`
    - key : `string`
- Return type: `(bool, error)`
- Slots: [`kvdb_has`](../cpp/data.md#kvdb_has)

### `Raw.KvdbIsEmpty` {#Raw.KvdbIsEmpty}

```go
func (RawAPI) KvdbIsEmpty(hArg KvDbHandle) (bool, error)
```

KvdbIsEmpty calls the `kvdb_is_empty` slot.

- Parameters:
    - hArg : `KvDbHandle`
- Return type: `(bool, error)`
- Slots: [`kvdb_is_empty`](../cpp/data.md#kvdb_is_empty)

### `Raw.KvdbOpenWorld` {#Raw.KvdbOpenWorld}

```go
func (RawAPI) KvdbOpenWorld(path string, createIfMissing bool) (KvDbHandle, error)
```

KvdbOpenWorld calls the `kvdb_open_world` slot.

Opens a database under this mod's data directory for the current world. Returns NULL without an active local world or when the relative path cannot be opened. The caller closes the handle with `kvdb_close`. Call from the server thread.

- Parameters:
    - path : `string`
    - createIfMissing : `bool`
- Return type: `(KvDbHandle, error)`
- Slots: [`kvdb_open_world`](../cpp/data.md#kvdb_open_world)

### `Raw.NbtDisplay` {#Raw.NbtDisplay}

```go
func (RawAPI) NbtDisplay(source int32, actor ActorID, dim int32, x int32, y int32, z int32, path string) ([]string, bool, error)
```

NbtDisplay calls the `nbt_display` slot.

Formats a live tag for display in chat, with engine colors and indentation. Server thread. source 0 reads block serialization, 1 reads its block entity at (dim,x,y,z), 2 saves actor, and 3 saves that player's selected item. Only block sources use the coordinates. path is a JSON array of compound keys (strings) and list indices (unsigned integers); \[\] selects the whole tag. The synchronous sink receives the text once. Returns false for an unavailable source, a missing or invalid path, or a failed save.

- Parameters:
    - source : `int32`
    - actor : `ActorID`
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - path : `string`
- Return type: `([]string, bool, error)`
- Slots: [`nbt_display`](../cpp/data.md#nbt_display)

## Economy {#raw-money}

### `Raw.GetMoney` {#Raw.GetMoney}

```go
func (RawAPI) GetMoney(xuid string) (int64, error)
```

GetMoney calls the `get_money` slot.

Balance. Returns -1 on failure (empty xuid, database error, or absent backend); a real balance is never negative, so &lt; 0 means "cannot say". Note that it opens an account at the configured default for an unseen xuid, so this is not a side-effect-free read.

- Parameters:
    - xuid : `string`
- Return type: `(int64, error)`
- Slots: [`get_money`](../cpp/money.md#get_money)

### `Raw.SetMoney` {#Raw.SetMoney}

```go
func (RawAPI) SetMoney(xuid string, money int64) (bool, error)
```

SetMoney calls the `set_money` slot.

Set to money, which is a target balance rather than a delta.

- Parameters:
    - xuid : `string`
    - money : `int64`
- Return type: `(bool, error)`
- Slots: [`set_money`](../cpp/money.md#set_money)

### `Raw.AddMoney` {#Raw.AddMoney}

```go
func (RawAPI) AddMoney(xuid string, money int64) (bool, error)
```

AddMoney calls the `add_money` slot.

- Parameters:
    - xuid : `string`
    - money : `int64`
- Return type: `(bool, error)`
- Slots: [`add_money`](../cpp/money.md#add_money)

### `Raw.ReduceMoney` {#Raw.ReduceMoney}

```go
func (RawAPI) ReduceMoney(xuid string, money int64) (bool, error)
```

ReduceMoney calls the `reduce_money` slot.

- Parameters:
    - xuid : `string`
    - money : `int64`
- Return type: `(bool, error)`
- Slots: [`reduce_money`](../cpp/money.md#reduce_money)

### `Raw.TransMoney` {#Raw.TransMoney}

```go
func (RawAPI) TransMoney(from string, to string, val int64, note string) (bool, error)
```

TransMoney calls the `trans_money` slot.

An empty from or to means created from or destroyed into nothing. What the payee receives is reduced by `pay_tax` (see above). from == to fails.

- Parameters:
    - from : `string`
    - to : `string`
    - val : `int64`
    - note : `string`
- Return type: `(bool, error)`
- Slots: [`trans_money`](../cpp/money.md#trans_money)

### `Raw.MoneyGetHist` {#Raw.MoneyGetHist}

```go
func (RawAPI) MoneyGetHist(xuid string, timediff int32) ([]string, error)
```

MoneyGetHist calls the `money_get_hist` slot.

- Parameters:
    - xuid : `string`
    - timediff : `int32`
- Return type: `([]string, error)`
- Slots: [`money_get_hist`](../cpp/money.md#money_get_hist)

### `Raw.MoneyClearHist` {#Raw.MoneyClearHist}

```go
func (RawAPI) MoneyClearHist(difftime int32) error
```

MoneyClearHist calls the `money_clear_hist` slot.

- Parameters:
    - difftime : `int32`
- Return type: `error`
- Slots: [`money_clear_hist`](../cpp/money.md#money_clear_hist)

### `Raw.MoneyRanking` {#Raw.MoneyRanking}

```go
func (RawAPI) MoneyRanking(num uint16) ([]string, error)
```

MoneyRanking calls the `money_ranking` slot.

- Parameters:
    - num : `uint16`
- Return type: `([]string, error)`
- Slots: [`money_ranking`](../cpp/money.md#money_ranking)

## Packets {#raw-packet}

### `Raw.SendPacket` {#Raw.SendPacket}

```go
func (RawAPI) SendPacket(sel PlayerSel, packetId int32, body []byte) (bool, error)
```

SendPacket calls the `send_packet` slot.

Raw per-connection packet send (additive, gated by `struct_size`) — the generic primitive `spawn_particle_for` derives from. `packet_id` is a MinecraftPacketIds value; `body`/`body_len` is the packet's wire-format body for the CURRENT game version. The bridge deserializes it into a real packet object (`MinecraftPackets::createPacket` + `Packet::read`) and delivers it to the resolved player's connection only. False if: player offline, unknown/unconstructible id, body fails to parse, or bytes are left over after parsing (wrong shape for this version). ESCAPE HATCH: the wire format is version-specific and is the caller's responsibility; prefer typed entries when one exists.

- Parameters:
    - sel : `PlayerSel`
    - packetId : `int32`
    - body : `[]byte`
- Return type: `(bool, error)`
- Slots: [`send_packet`](../cpp/packet.md#send_packet)

### `Raw.PacketHookUnregister` {#Raw.PacketHookUnregister}

```go
func (RawAPI) PacketHookUnregister(handleArg PacketHookHandle) (bool, error)
```

PacketHookUnregister calls the `packet_hook_unregister` slot.

Unregister. Safe to call from inside the callback.

- Parameters:
    - handleArg : `PacketHookHandle`
- Return type: `(bool, error)`
- Slots: [`packet_hook_unregister`](../cpp/packet.md#packet_hook_unregister)

### `Raw.PacketConnHookUnregister` {#Raw.PacketConnHookUnregister}

```go
func (RawAPI) PacketConnHookUnregister(handleArg PacketHookHandle) (bool, error)
```

PacketConnHookUnregister calls the `packet_conn_hook_unregister` slot.

Unregister. Safe to call from inside the callback.

- Parameters:
    - handleArg : `PacketHookHandle`
- Return type: `(bool, error)`
- Slots: [`packet_conn_hook_unregister`](../cpp/packet.md#packet_conn_hook_unregister)

## Simulated players {#raw-sim}

### `Raw.SimSpawn` {#Raw.SimSpawn}

```go
func (RawAPI) SimSpawn(name string, dimension int32, x float64, y float64, z float64) (bool, error)
```

SimSpawn calls the `sim_spawn` slot.

Simulated ("fake") players (additive, gated by `struct_size`). `sim_spawn` creates a real ServerPlayer with that name — every existing per-player entry (teleport, health, inventory, kick,…) works on it via the usual name selector. `sim_do` multiplexes the simulate\* verb family: the action vocabulary grows bridge-side without new table slots (verbs: despawn stop jump attack interact `use_item` drop respawn `move_to` `navigate_to` `look_at` `destroy_block` `destroy_look` `stop_destroy` `interact_block` sneak fly chat — args as SNBT, see docs). Gated on isSimulatedPlayer(): a real player can never be puppeted. False on unknown verb, malformed args, offline/non-sim target.

- Parameters:
    - name : `string`
    - dimension : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `(bool, error)`
- Slots: [`sim_spawn`](../cpp/sim.md#sim_spawn)

### `Raw.SimDo` {#Raw.SimDo}

```go
func (RawAPI) SimDo(sel PlayerSel, action string, argsSnbt string) (bool, error)
```

SimDo calls the `sim_do` slot.

- Parameters:
    - sel : `PlayerSel`
    - action : `string`
    - argsSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`sim_do`](../cpp/sim.md#sim_do)

### `Raw.SimIs` {#Raw.SimIs}

```go
func (RawAPI) SimIs(sel PlayerSel) (bool, error)
```

SimIs calls the `sim_is` slot.

True if the selector resolves to a live simulated player. Lets a mod re-validate a bot after a restart (the SimulatedPlayer persists in the world, but in-memory handles don't).

- Parameters:
    - sel : `PlayerSel`
- Return type: `(bool, error)`
- Slots: [`sim_is`](../cpp/sim.md#sim_is)

### `Raw.SimList` {#Raw.SimList}

```go
func (RawAPI) SimList() ([]string, error)
```

SimList calls the `sim_list` slot.

Enumerate the names of all live simulated players (sink receives each name). Rebuild a handle from a name to drive a bot that outlived the session that spawned it.

- Return type: `([]string, error)`
- Slots: [`sim_list`](../cpp/sim.md#sim_list)

## Client {#raw-client}

### `Raw.ClientGetLocalPlayer` {#Raw.ClientGetLocalPlayer}

```go
func (RawAPI) ClientGetLocalPlayer() ([]string, bool, error)
```

ClientGetLocalPlayer calls the `client_get_local_player` slot.

Local player's name via `ll::service::getClientInstance()`-&gt;getLocalPlayer(). sink receives the name, or the call returns false if not in a level.

- Return type: `([]string, bool, error)`
- Slots: [`client_get_local_player`](../cpp/client.md#client_get_local_player)

### `Raw.ClientIsInLevel` {#Raw.ClientIsInLevel}

```go
func (RawAPI) ClientIsInLevel() (bool, error)
```

ClientIsInLevel calls the `client_is_in_level` slot.

True when the client is inside a level (a world is loaded).

- Return type: `(bool, error)`
- Slots: [`client_is_in_level`](../cpp/client.md#client_is_in_level)

### `Raw.ClientGetScreenName` {#Raw.ClientGetScreenName}

```go
func (RawAPI) ClientGetScreenName() ([]string, bool, error)
```

ClientGetScreenName calls the `client_get_screen_name` slot.

Current screen name through `IClientInstance::getScreenName`, such as "`hud_screen`" or "`pause_screen`". Returns false, sinking nothing, before the client has an instance. `PIER_CSTR_TOP_SCREEN_NAME` of `client_get_str` reads the topmost screen of the stack instead.

- Return type: `([]string, bool, error)`
- Slots: [`client_get_screen_name`](../cpp/client.md#client_get_screen_name)

### `Raw.ClientUnregisterKey` {#Raw.ClientUnregisterKey}

```go
func (RawAPI) ClientUnregisterKey(handleArg KeyHandle) (bool, error)
```

ClientUnregisterKey calls the `client_unregister_key` slot.

Unregister a key binding: this mod's handler stops firing and the handle is freed. The `ll::input::KeyHandle` itself is not destroyed, since the key registry keeps one key per name and offers no removal; registering the same name again reuses that key.

- Parameters:
    - handleArg : `KeyHandle`
- Return type: `(bool, error)`
- Slots: [`client_unregister_key`](../cpp/client.md#client_unregister_key)

### `Raw.ClientGetKeyCodes` {#Raw.ClientGetKeyCodes}

```go
func (RawAPI) ClientGetKeyCodes(handleArg KeyHandle) ([]string, bool, error)
```

ClientGetKeyCodes calls the `client_get_key_codes` slot.

Currently assigned key codes (may differ from defaults if remapped). sink receives a JSON-style array string "\[1,2,3\]".

- Parameters:
    - handleArg : `KeyHandle`
- Return type: `([]string, bool, error)`
- Slots: [`client_get_key_codes`](../cpp/client.md#client_get_key_codes)

### `Raw.ClientGetNum` {#Raw.ClientGetNum}

```go
func (RawAPI) ClientGetNum(prop int32) (float64, bool, error)
```

ClientGetNum calls the `client_get_num` slot.

Reads one PIER\_CPROP\_\* value into \*out. Returns false, leaving \*out alone, for an unknown key, a client that has no instance yet, or a key about the local player while the client is not in a world. A flag reads 1 or 0.

- Parameters:
    - prop : `int32`
- Return type: `(float64, bool, error)`
- Slots: [`client_get_num`](../cpp/client.md#client_get_num)

### `Raw.ClientGetStr` {#Raw.ClientGetStr}

```go
func (RawAPI) ClientGetStr(prop int32) ([]string, bool, error)
```

ClientGetStr calls the `client_get_str` slot.

Reads one PIER\_CSTR\_\* value through `sink`, called once. Returns false, sinking nothing, for an unknown key or a client that has no instance yet.

- Parameters:
    - prop : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`client_get_str`](../cpp/client.md#client_get_str)

### `Raw.ClientShowMessage` {#Raw.ClientShowMessage}

```go
func (RawAPI) ClientShowMessage(message string) (bool, error)
```

ClientShowMessage calls the `client_show_message` slot.

Shows `message` in the chat of the local player. `GuiData::displayClientMessage`.

- Parameters:
    - message : `string`
- Return type: `(bool, error)`
- Slots: [`client_show_message`](../cpp/client.md#client_show_message)

### `Raw.ClientSetActionBar` {#Raw.ClientSetActionBar}

```go
func (RawAPI) ClientSetActionBar(message string) (bool, error)
```

ClientSetActionBar calls the `client_set_action_bar` slot.

Shows `message` above the hotbar. `GuiData::setActionBarMessage`.

- Parameters:
    - message : `string`
- Return type: `(bool, error)`
- Slots: [`client_set_action_bar`](../cpp/client.md#client_set_action_bar)

### `Raw.ClientSendCommand` {#Raw.ClientSendCommand}

```go
func (RawAPI) ClientSendCommand(command string) (bool, error)
```

ClientSendCommand calls the `client_send_command` slot.

Runs `command` as the local player typed it.

- Parameters:
    - command : `string`
- Return type: `(bool, error)`
- Slots: [`client_send_command`](../cpp/client.md#client_send_command)

### `Raw.ClientPlayUiSound` {#Raw.ClientPlayUiSound}

```go
func (RawAPI) ClientPlayUiSound(sound string, volume float32, pitch float32) (bool, error)
```

ClientPlayUiSound calls the `client_play_ui_sound` slot.

Plays the interface sound named `sound` at `volume` and `pitch`. `IClientInstance::playUI`.

- Parameters:
    - sound : `string`
    - volume : `float32`
    - pitch : `float32`
- Return type: `(bool, error)`
- Slots: [`client_play_ui_sound`](../cpp/client.md#client_play_ui_sound)

### `Raw.ClientGrabMouse` {#Raw.ClientGrabMouse}

```go
func (RawAPI) ClientGrabMouse() (bool, error)
```

ClientGrabMouse calls the `client_grab_mouse` slot.

Captures the mouse for the game. `IClientInstance::grabMouse`.

- Return type: `(bool, error)`
- Slots: [`client_grab_mouse`](../cpp/client.md#client_grab_mouse)

### `Raw.ClientReleaseMouse` {#Raw.ClientReleaseMouse}

```go
func (RawAPI) ClientReleaseMouse() (bool, error)
```

ClientReleaseMouse calls the `client_release_mouse` slot.

Releases the mouse to the screen. `IClientInstance::releaseMouse`.

- Return type: `(bool, error)`
- Slots: [`client_release_mouse`](../cpp/client.md#client_release_mouse)

### `Raw.ClientSetInputDisabled` {#Raw.ClientSetInputDisabled}

```go
func (RawAPI) ClientSetInputDisabled(value bool) (bool, error)
```

ClientSetInputDisabled calls the `client_set_input_disabled` slot.

Disables game input, or enables it again. `IClientInstance::setDisableInput`.

- Parameters:
    - value : `bool`
- Return type: `(bool, error)`
- Slots: [`client_set_input_disabled`](../cpp/client.md#client_set_input_disabled)

### `Raw.ClientLeaveLevel` {#Raw.ClientLeaveLevel}

```go
func (RawAPI) ClientLeaveLevel() (bool, error)
```

ClientLeaveLevel calls the `client_leave_level` slot.

Leaves the world for the menus, asynchronously. `IClientInstance::requestLeaveGame`.

- Return type: `(bool, error)`
- Slots: [`client_leave_level`](../cpp/client.md#client_leave_level)

### `Raw.ClientSetSuspendInput` {#Raw.ClientSetSuspendInput}

```go
func (RawAPI) ClientSetSuspendInput(value bool) (bool, error)
```

ClientSetSuspendInput calls the `client_set_suspend_input` slot.

Suspends input, or resumes it. `IClientInstance::setSuspendInput`.

- Parameters:
    - value : `bool`
- Return type: `(bool, error)`
- Slots: [`client_set_suspend_input`](../cpp/client.md#client_set_suspend_input)

### `Raw.ClientSetSuspendDirectionalInput` {#Raw.ClientSetSuspendDirectionalInput}

```go
func (RawAPI) ClientSetSuspendDirectionalInput(value bool) (bool, error)
```

ClientSetSuspendDirectionalInput calls the `client_set_suspend_directional_input` slot.

Suspends movement input, or resumes it. `IClientInstance::setSuspendDirectionalInput`.

- Parameters:
    - value : `bool`
- Return type: `(bool, error)`
- Slots: [`client_set_suspend_directional_input`](../cpp/client.md#client_set_suspend_directional_input)

### `Raw.ClientSetGameInputEnabled` {#Raw.ClientSetGameInputEnabled}

```go
func (RawAPI) ClientSetGameInputEnabled(value bool) (bool, error)
```

ClientSetGameInputEnabled calls the `client_set_game_input_enabled` slot.

Enables in-game input, or disables it. `IClientInstance::setInGameInputEnabled`.

- Parameters:
    - value : `bool`
- Return type: `(bool, error)`
- Slots: [`client_set_game_input_enabled`](../cpp/client.md#client_set_game_input_enabled)

### `Raw.ClientRefocusMouse` {#Raw.ClientRefocusMouse}

```go
func (RawAPI) ClientRefocusMouse(value bool) (bool, error)
```

ClientRefocusMouse calls the `client_refocus_mouse` slot.

Refocuses the mouse; `value` says whether focus was lost. `IClientInstance::refocusMouse`.

- Parameters:
    - value : `bool`
- Return type: `(bool, error)`
- Slots: [`client_refocus_mouse`](../cpp/client.md#client_refocus_mouse)

### `Raw.ClientMuteAudio` {#Raw.ClientMuteAudio}

```go
func (RawAPI) ClientMuteAudio() (bool, error)
```

ClientMuteAudio calls the `client_mute_audio` slot.

Mutes the game's audio. `IClientInstance::muteAudio`.

- Return type: `(bool, error)`
- Slots: [`client_mute_audio`](../cpp/client.md#client_mute_audio)

### `Raw.ClientUnmuteAudio` {#Raw.ClientUnmuteAudio}

```go
func (RawAPI) ClientUnmuteAudio() (bool, error)
```

ClientUnmuteAudio calls the `client_unmute_audio` slot.

Unmutes the game's audio. `IClientInstance::unMuteAudio`.

- Return type: `(bool, error)`
- Slots: [`client_unmute_audio`](../cpp/client.md#client_unmute_audio)

### `Raw.ClientFadeOutMusic` {#Raw.ClientFadeOutMusic}

```go
func (RawAPI) ClientFadeOutMusic() (bool, error)
```

ClientFadeOutMusic calls the `client_fade_out_music` slot.

Fades the music out. `IClientInstance::fadeOutMusic`.

- Return type: `(bool, error)`
- Slots: [`client_fade_out_music`](../cpp/client.md#client_fade_out_music)

### `Raw.ClientSetGuiScaleOffset` {#Raw.ClientSetGuiScaleOffset}

```go
func (RawAPI) ClientSetGuiScaleOffset(offset int32) (bool, error)
```

ClientSetGuiScaleOffset calls the `client_set_gui_scale_offset` slot.

Sets the interface scale offset. `IClientInstance::setGuiScaleOffset`.

- Parameters:
    - offset : `int32`
- Return type: `(bool, error)`
- Slots: [`client_set_gui_scale_offset`](../cpp/client.md#client_set_gui_scale_offset)

### `Raw.ClientResetPlayerMovement` {#Raw.ClientResetPlayerMovement}

```go
func (RawAPI) ClientResetPlayerMovement() (bool, error)
```

ClientResetPlayerMovement calls the `client_reset_player_movement` slot.

Resets the local player's movement input. `IClientInstance::resetPlayerMovement`.

- Return type: `(bool, error)`
- Slots: [`client_reset_player_movement`](../cpp/client.md#client_reset_player_movement)

### `Raw.ClientPushLeaveGameScreen` {#Raw.ClientPushLeaveGameScreen}

```go
func (RawAPI) ClientPushLeaveGameScreen() (bool, error)
```

ClientPushLeaveGameScreen calls the `client_push_leave_game_screen` slot.

Opens the leave-game screen. `IClientInstance::tryPushLeaveGameScreen`.

- Return type: `(bool, error)`
- Slots: [`client_push_leave_game_screen`](../cpp/client.md#client_push_leave_game_screen)

### `Raw.ClientOpenContentLogHistory` {#Raw.ClientOpenContentLogHistory}

```go
func (RawAPI) ClientOpenContentLogHistory() (bool, error)
```

ClientOpenContentLogHistory calls the `client_open_content_log_history` slot.

Opens the content log history. `IClientInstance::openContentLogHistory`.

- Return type: `(bool, error)`
- Slots: [`client_open_content_log_history`](../cpp/client.md#client_open_content_log_history)

### `Raw.ClientNavigateHowToPlay` {#Raw.ClientNavigateHowToPlay}

```go
func (RawAPI) ClientNavigateHowToPlay(topic string) (bool, error)
```

ClientNavigateHowToPlay calls the `client_navigate_how_to_play` slot.

Opens the How to Play screen at `topic`, or at its start when `topic` is empty. `IClientInstance::navigateToHowToPlayScreen`.

- Parameters:
    - topic : `string`
- Return type: `(bool, error)`
- Slots: [`client_navigate_how_to_play`](../cpp/client.md#client_navigate_how_to_play)

### `Raw.ClientSetClipboard` {#Raw.ClientSetClipboard}

```go
func (RawAPI) ClientSetClipboard(message string) (bool, error)
```

ClientSetClipboard calls the `client_set_clipboard` slot.

Puts `message` on the clipboard; an empty message empties it. `AppPlatform::setClipboard`.

- Parameters:
    - message : `string`
- Return type: `(bool, error)`
- Slots: [`client_set_clipboard`](../cpp/client.md#client_set_clipboard)

### `Raw.ClientListKeys` {#Raw.ClientListKeys}

```go
func (RawAPI) ClientListKeys() ([]string, bool, error)
```

ClientListKeys calls the `client_list_keys` slot.

Feeds the name of every binding `ll::input::KeyRegistry` holds to `sink`, one call each, whichever mod registered it.

- Return type: `([]string, bool, error)`
- Slots: [`client_list_keys`](../cpp/client.md#client_list_keys)

### `Raw.ClientOptionGet` {#Raw.ClientOptionGet}

```go
func (RawAPI) ClientOptionGet(key string) ([]string, bool, error)
```

ClientOptionGet calls the `client_option_get` slot.

Reads one option by its options.txt key through `sink`, called once. Returns false, sinking nothing, for an unknown key or a client that has no instance yet.

- Parameters:
    - key : `string`
- Return type: `([]string, bool, error)`
- Slots: [`client_option_get`](../cpp/client.md#client_option_get)

### `Raw.ClientOptionSet` {#Raw.ClientOptionSet}

```go
func (RawAPI) ClientOptionSet(key string, value string) (bool, error)
```

ClientOptionSet calls the `client_option_set` slot.

Writes the option that stores `key`, passing `value` to `Option::load`, the parser options.txt is read with. Returns false for an unknown key or a client that has no instance yet. `Option::canModify` has no client export, so the setter cannot check whether an option is locked. The engine keeps what it can parse and reports nothing, so a caller that needs to know reads the key back. The host does not write options.txt.

- Parameters:
    - key : `string`
    - value : `string`
- Return type: `(bool, error)`
- Slots: [`client_option_set`](../cpp/client.md#client_option_set)

### `Raw.ClientRegisterCommandEnum` {#Raw.ClientRegisterCommandEnum}

```go
func (RawAPI) ClientRegisterCommandEnum(name string, valuesSnbt string) (bool, error)
```

ClientRegisterCommandEnum calls the `client_register_command_enum` slot.

Uses the local client registry with the arguments and return value of `register_command_enum`. Client thread.

- Parameters:
    - name : `string`
    - valuesSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`client_register_command_enum`](../cpp/client.md#client_register_command_enum)

### `Raw.ClientRegisterCommandSoftEnum` {#Raw.ClientRegisterCommandSoftEnum}

```go
func (RawAPI) ClientRegisterCommandSoftEnum(name string, valuesSnbt string) (bool, error)
```

ClientRegisterCommandSoftEnum calls the `client_register_command_soft_enum` slot.

Uses the local client registry with the arguments and return value of `register_command_soft_enum`. Client thread.

- Parameters:
    - name : `string`
    - valuesSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`client_register_command_soft_enum`](../cpp/client.md#client_register_command_soft_enum)

### `Raw.ClientUpdateCommandSoftEnum` {#Raw.ClientUpdateCommandSoftEnum}

```go
func (RawAPI) ClientUpdateCommandSoftEnum(name string, op int32, valuesSnbt string) (bool, error)
```

ClientUpdateCommandSoftEnum calls the `client_update_command_soft_enum` slot.

Uses the local client registry with the arguments and return value of `update_command_soft_enum`. Client thread.

- Parameters:
    - name : `string`
    - op : `int32`
    - valuesSnbt : `string`
- Return type: `(bool, error)`
- Slots: [`client_update_command_soft_enum`](../cpp/client.md#client_update_command_soft_enum)

### `Raw.ClientSurfaceDestroy` {#Raw.ClientSurfaceDestroy}

```go
func (RawAPI) ClientSurfaceDestroy(surface uint64) (bool, error)
```

ClientSurfaceDestroy calls the `client_surface_destroy` slot.

Invalidates the handle immediately. The client reclaims the texture on a render pass. False for a stale or foreign surface. Unloading a mod also removes all its surfaces.

- Parameters:
    - surface : `uint64`
- Return type: `(bool, error)`
- Slots: [`client_surface_destroy`](../cpp/client.md#client_surface_destroy)

### `Raw.ClientScreenOpen` {#Raw.ClientScreenOpen}

```go
func (RawAPI) ClientScreenOpen() (bool, error)
```

ClientScreenOpen calls the `client_screen_open` slot.

Opens an empty game screen named "`pier_screen`" over the current one, for the surfaces a mod creates on that name. The game frees the mouse, stops the player's input and draws the world behind, as it does for screens of its own; a surface over `hud_screen` with the mouse released by hand has the game take it back every frame. While it is the top screen, `client_get_screen_name` reads "`pier_screen`". Escape closes it unless the mod cancels the key, and so does leaving the world. False if another mod has it open or the client has no screen yet. Client thread.

- Return type: `(bool, error)`
- Slots: [`client_screen_open`](../cpp/client.md#client_screen_open)

### `Raw.ClientScreenClose` {#Raw.ClientScreenClose}

```go
func (RawAPI) ClientScreenClose() (bool, error)
```

ClientScreenClose calls the `client_screen_close` slot.

Closes it. False if the calling mod does not have it open. Client thread.

- Return type: `(bool, error)`
- Slots: [`client_screen_close`](../cpp/client.md#client_screen_close)

## Native escape hatch {#raw-native}

### `Raw.NativeResolveSymbol` {#Raw.NativeResolveSymbol}

```go
func (RawAPI) NativeResolveSymbol(symbol string) (unsafe.Pointer, int32, error)
```

NativeResolveSymbol calls the `native_resolve_symbol` slot.

The address of an engine function by its decorated symbol name.

- Parameters:
    - symbol : `string`
- Return type: `(unsafe.Pointer, int32, error)`
- Slots: [`native_resolve_symbol`](../cpp/native.md#native_resolve_symbol)

### `Raw.NativeResolveSignature` {#Raw.NativeResolveSignature}

```go
func (RawAPI) NativeResolveSignature(pattern string) (unsafe.Pointer, int32, error)
```

NativeResolveSignature calls the `native_resolve_signature` slot.

The first match of a byte pattern in the engine executable.

- Parameters:
    - pattern : `string`
- Return type: `(unsafe.Pointer, int32, error)`
- Slots: [`native_resolve_signature`](../cpp/native.md#native_resolve_signature)

### `Raw.NativeModuleExport` {#Raw.NativeModuleExport}

```go
func (RawAPI) NativeModuleExport(module, name string) (unsafe.Pointer, int32, error)
```

NativeModuleExport calls the `native_module_export` slot.

An export of a module already loaded into the process.

- Parameters:
    - module : `string`
    - name : `string`
- Return type: `(unsafe.Pointer, int32, error)`
- Slots: [`native_module_export`](../cpp/native.md#native_module_export)

### `Raw.NativeObject` {#Raw.NativeObject}

```go
func (RawAPI) NativeObject(kind int32) (unsafe.Pointer, int32, error)
```

NativeObject calls the `native_object` slot.

The address of one engine service object.

- Parameters:
    - kind : `int32`
- Return type: `(unsafe.Pointer, int32, error)`
- Slots: [`native_object`](../cpp/native.md#native_object)

### `Raw.NativePlayer` {#Raw.NativePlayer}

```go
func (RawAPI) NativePlayer(p Player) (unsafe.Pointer, int32, error)
```

NativePlayer calls the `native_player` slot.

The Player object of an online player.

- Parameters:
    - p : `Player`
- Return type: `(unsafe.Pointer, int32, error)`
- Slots: [`native_player`](../cpp/native.md#native_player)

### `Raw.NativeActor` {#Raw.NativeActor}

```go
func (RawAPI) NativeActor(id ActorID) (unsafe.Pointer, int32, error)
```

NativeActor calls the `native_actor` slot.

The Actor object of a loaded actor.

- Parameters:
    - id : `ActorID`
- Return type: `(unsafe.Pointer, int32, error)`
- Slots: [`native_actor`](../cpp/native.md#native_actor)

### `Raw.NativeDimension` {#Raw.NativeDimension}

```go
func (RawAPI) NativeDimension(dim int32) (unsafe.Pointer, int32, error)
```

NativeDimension calls the `native_dimension` slot.

The Dimension object of a dimension id.

- Parameters:
    - dim : `int32`
- Return type: `(unsafe.Pointer, int32, error)`
- Slots: [`native_dimension`](../cpp/native.md#native_dimension)

### `Raw.NativeBlockSource` {#Raw.NativeBlockSource}

```go
func (RawAPI) NativeBlockSource(dim int32) (unsafe.Pointer, int32, error)
```

NativeBlockSource calls the `native_block_source` slot.

The BlockSource of a dimension id.

- Parameters:
    - dim : `int32`
- Return type: `(unsafe.Pointer, int32, error)`
- Slots: [`native_block_source`](../cpp/native.md#native_block_source)

### `Raw.NativeHookInstall` {#Raw.NativeHookInstall}

```go
func (RawAPI) NativeHookInstall(target, detour unsafe.Pointer, priority int32) (unsafe.Pointer, uint64, int32, error)
```

NativeHookInstall calls the `native_hook_install` slot.

Installs a native detour on target through `ll::memory::hook`.

- Parameters:
    - target : `unsafe.Pointer`
    - detour : `unsafe.Pointer`
    - priority : `int32`
- Return type: `(unsafe.Pointer, uint64, int32, error)`
- Slots: [`native_hook_install`](../cpp/native.md#native_hook_install)

### `Raw.NativeEnabled` {#Raw.NativeEnabled}

```go
func (RawAPI) NativeEnabled() (bool, error)
```

NativeEnabled calls the `native_enabled` slot.

Whether `native_detour` is on, so the other native\_\* slots can answer. Logs nothing.

- Return type: `(bool, error)`
- Slots: [`native_enabled`](../cpp/native.md#native_enabled)

### `Raw.NativeHookRemove` {#Raw.NativeHookRemove}

```go
func (RawAPI) NativeHookRemove(id uint64) (int32, error)
```

NativeHookRemove calls the `native_hook_remove` slot.

Removes a detour this mod installed. `PIER_NATIVE_NOT_FOUND` for an id this mod does not hold, one already removed included. `PIER_NATIVE_FAILED` when the engine-side removal fails; the detour then stays recorded and is tried again at unload.

- Parameters:
    - id : `uint64`
- Return type: `(int32, error)`
- Slots: [`native_hook_remove`](../cpp/native.md#native_hook_remove)

## Custom dimensions {#raw-dimensions}

### `Raw.MdIsAvailable` {#Raw.MdIsAvailable}

```go
func (RawAPI) MdIsAvailable() (bool, error)
```

MdIsAvailable calls the `md_is_available` slot.

Whether this host can register custom dimensions. NULL when pier-dimensions was not built in. Filled in, it answers from a probe of the engine's dimension definition table, so it can be false on an engine whose layout this build does not match; the answer is cached after the first call that can make it.

- Return type: `(bool, error)`
- Slots: [`md_is_available`](../cpp/dimensions.md#md_is_available)

### `Raw.MdSetDimensionRule` {#Raw.MdSetDimensionRule}

```go
func (RawAPI) MdSetDimensionRule(dimension int32, rule int32, allow bool) error
```

MdSetDimensionRule calls the `md_set_dimension_rule` slot.

Per-dimension rules, consulted by the loader's own hooks.

- Parameters:
    - dimension : `int32`
    - rule : `int32`
    - allow : `bool`
- Return type: `error`
- Slots: [`md_set_dimension_rule`](../cpp/dimensions.md#md_set_dimension_rule)

### `Raw.MdGetDimensionRule` {#Raw.MdGetDimensionRule}

```go
func (RawAPI) MdGetDimensionRule(dimension int32, rule int32) (bool, bool, error)
```

MdGetDimensionRule calls the `md_get_dimension_rule` slot.

Read back a rule. `outAllow` is only written when the dimension has an explicit entry for that rule; returns false otherwise. A rule number this host does not know is answered false as well, and `md_set_dimension_rule` ignores one, so a binding newer than the host cannot tell "not set" from "not supported" here.

- Parameters:
    - dimension : `int32`
    - rule : `int32`
- Return type: `(bool, bool, error)`
- Slots: [`md_get_dimension_rule`](../cpp/dimensions.md#md_get_dimension_rule)

### `Raw.MdClearDimensionRules` {#Raw.MdClearDimensionRules}

```go
func (RawAPI) MdClearDimensionRules(dimension int32) error
```

MdClearDimensionRules calls the `md_clear_dimension_rules` slot.

Drop every rule for a dimension (used when a world is deleted).

- Parameters:
    - dimension : `int32`
- Return type: `error`
- Slots: [`md_clear_dimension_rules`](../cpp/dimensions.md#md_clear_dimension_rules)

### `Raw.MdGetDimensionId` {#Raw.MdGetDimensionId}

```go
func (RawAPI) MdGetDimensionId(name string) (int32, error)
```

MdGetDimensionId calls the `md_get_dimension_id` slot.

Resolve a dimension name to its id. Returns -1 if not found.

- Parameters:
    - name : `string`
- Return type: `(int32, error)`
- Slots: [`md_get_dimension_id`](../cpp/dimensions.md#md_get_dimension_id)

### `Raw.MdSetPlotMerges` {#Raw.MdSetPlotMerges}

```go
func (RawAPI) MdSetPlotMerges(dimension int32, entries []int32) error
```

MdSetPlotMerges calls the `md_set_plot_merges` slot.

Replace a dimension's merge markers wholesale. `entries` is `count` triples `(x, z, mask)`, i.e. `count * 3` int32s; `mask` is a bitset of 1=north, 2=east, 4=south, 8=west matching the plugin's `merged[]` indices. Only plots that actually carry a marker need to be sent.

- Parameters:
    - dimension : `int32`
    - entries : `[]int32`
- Return type: `error`
- Slots: [`md_set_plot_merges`](../cpp/dimensions.md#md_set_plot_merges)

### `Raw.MdListDimensions` {#Raw.MdListDimensions}

```go
func (RawAPI) MdListDimensions() ([]string, error)
```

MdListDimensions calls the `md_list_dimensions` slot.

List every registered custom dimension as a JSON array: \[{"name":"`plot_world`","dim":1000,"snbt":"{…}"}\].

- Return type: `([]string, error)`
- Slots: [`md_list_dimensions`](../cpp/dimensions.md#md_list_dimensions)

### `Raw.MdAddDimension` {#Raw.MdAddDimension}

```go
func (RawAPI) MdAddDimension(name string, specSnbt string) (int32, error)
```

MdAddDimension calls the `md_add_dimension` slot.

Add a custom dimension with a native terrain from one declarative spec.

- Parameters:
    - name : `string`
    - specSnbt : `string`
- Return type: `(int32, error)`
- Slots: [`md_add_dimension`](../cpp/dimensions.md#md_add_dimension)

### `Raw.MdRetireDimension` {#Raw.MdRetireDimension}

```go
func (RawAPI) MdRetireDimension(name string) (int32, error)
```

MdRetireDimension calls the `md_retire_dimension` slot.

Retire a custom dimension: drop it from `dimension_config`.json, from the host's own tables and from the dimension factory, so nothing registers it on the next boot and it stops appearing in `md_list_dimensions`.

- Parameters:
    - name : `string`
- Return type: `(int32, error)`
- Slots: [`md_retire_dimension`](../cpp/dimensions.md#md_retire_dimension)

### `Raw.MdSetDimensionCells` {#Raw.MdSetDimensionCells}

```go
func (RawAPI) MdSetDimensionCells(dimId int32, cell int32, gap int32) (bool, error)
```

MdSetDimensionCells calls the `md_set_dimension_cells` slot.

Give a generated dimension the cell geometry its confinement rules use.

- Parameters:
    - dimId : `int32`
    - cell : `int32`
    - gap : `int32`
- Return type: `(bool, error)`
- Slots: [`md_set_dimension_cells`](../cpp/dimensions.md#md_set_dimension_cells)

### `Raw.MdSetDimensionSuspended` {#Raw.MdSetDimensionSuspended}

```go
func (RawAPI) MdSetDimensionSuspended(dim int32, suspended bool) (bool, error)
```

MdSetDimensionSuspended calls the `md_set_dimension_suspended` slot.

Suspends or resumes a custom dimension. A suspended dimension is not ticked: `Dimension::tick` and `Dimension::tickRedstone` return before the engine runs them, so nothing in it moves, grows, spawns or computes a circuit, and the chunks nobody holds go to the chunk garbage collector. The dimension object, its saved data and its id stay, and resuming clears the flag. A player inside stands in a frozen world: keeping players out, and resuming before one enters, is the caller's job. A suspension belongs to the mod that set it, another mod cannot lift it, and it is lifted when that mod unloads. Returns false when dim is not a custom dimension of this host, when another mod holds the suspension, or when the hooks cannot be installed. Server thread only.

- Parameters:
    - dim : `int32`
    - suspended : `bool`
- Return type: `(bool, error)`
- Slots: [`md_set_dimension_suspended`](../cpp/dimensions.md#md_set_dimension_suspended)

### `Raw.MdDimensionSuspended` {#Raw.MdDimensionSuspended}

```go
func (RawAPI) MdDimensionSuspended(dim int32) (int32, error)
```

MdDimensionSuspended calls the `md_dimension_suspended` slot.

1 when the custom dimension is suspended, 0 when it runs, -1 when dim is not a custom dimension of this host.

- Parameters:
    - dim : `int32`
- Return type: `(int32, error)`
- Slots: [`md_dimension_suspended`](../cpp/dimensions.md#md_dimension_suspended)

## Cross-mod: bus, services and lanes {#raw-crossmod}

### `Raw.BusUnsubscribe` {#Raw.BusUnsubscribe}

```go
func (RawAPI) BusUnsubscribe(subId uint64) (bool, error)
```

BusUnsubscribe calls the `bus_unsubscribe` slot.

Drop one of this mod's subscriptions. Scoped to the caller — a mod cannot unsubscribe another mod. Returns true if one was removed. Safe to call from inside a callback (including one's own).

- Parameters:
    - subId : `uint64`
- Return type: `(bool, error)`
- Slots: [`bus_unsubscribe`](../cpp/crossmod.md#bus_unsubscribe)

### `Raw.BusPublish` {#Raw.BusPublish}

```go
func (RawAPI) BusPublish(topic string, payload string) (uint32, error)
```

BusPublish calls the `bus_publish` slot.

Deliver `payload` to every \*other\* mod subscribed to `topic`. Returns how many subscribers actually ran (0 is normal — nobody is listening). Return values from subscribers are ignored.

- Parameters:
    - topic : `string`
    - payload : `string`
- Return type: `(uint32, error)`
- Slots: [`bus_publish`](../cpp/crossmod.md#bus_publish)

### `Raw.BusPublishVetoable` {#Raw.BusPublishVetoable}

```go
func (RawAPI) BusPublishVetoable(topic string, payload string) (uint32, bool, error)
```

BusPublishVetoable calls the `bus_publish_vetoable` slot.

As above, but collects the veto bit: returns true when any subscriber returned true. Every subscriber still runs — no short-circuit — so observers see a consistent stream whether or not an earlier one refused. `out_delivered` may be NULL.

- Parameters:
    - topic : `string`
    - payload : `string`
- Return type: `(uint32, bool, error)`
- Slots: [`bus_publish_vetoable`](../cpp/crossmod.md#bus_publish_vetoable)

### `Raw.BusSubscriberCount` {#Raw.BusSubscriberCount}

```go
func (RawAPI) BusSubscriberCount(topic string) (uint32, error)
```

BusSubscriberCount calls the `bus_subscriber_count` slot.

How many subscribers a topic has right now, across all mods. Intended for skipping the cost of building a payload nobody will read.

- Parameters:
    - topic : `string`
- Return type: `(uint32, error)`
- Slots: [`bus_subscriber_count`](../cpp/crossmod.md#bus_subscriber_count)

### `Raw.ServiceUnregister` {#Raw.ServiceUnregister}

```go
func (RawAPI) ServiceUnregister(regId uint64) (bool, error)
```

ServiceUnregister calls the `service_unregister` slot.

Drop one of this mod's registrations. Scoped to the caller — a mod cannot unregister another mod's service.

- Parameters:
    - regId : `uint64`
- Return type: `(bool, error)`
- Slots: [`service_unregister`](../cpp/crossmod.md#service_unregister)

### `Raw.ServiceCall` {#Raw.ServiceCall}

```go
func (RawAPI) ServiceCall(name string, request string) ([]string, int32, error)
```

ServiceCall calls the `service_call` slot.

Call `name` with `request`; the provider's answer arrives through `reply`. Returns one of PIER\_SERVICE\_\*. A mod cannot call its own service (it has a direct function call, and self-calls are the least legible loop shape).

- Parameters:
    - name : `string`
    - request : `string`
- Return type: `([]string, int32, error)`
- Slots: [`service_call`](../cpp/crossmod.md#service_call)

### `Raw.ServiceList` {#Raw.ServiceList}

```go
func (RawAPI) ServiceList() ([]string, error)
```

ServiceList calls the `service_list` slot.

Every registered service as a JSON array of `{"name":…,"mod":…}`. For diagnostics and for a caller deciding whether to build a request nobody can answer.

- Return type: `([]string, error)`
- Slots: [`service_list`](../cpp/crossmod.md#service_list)

### `Raw.LaneUnpublish` {#Raw.LaneUnpublish}

```go
func (RawAPI) LaneUnpublish(pubId uint64) (bool, error)
```

LaneUnpublish calls the `lane_unpublish` slot.

Withdraw a lane owned by this mod. Calls release for every outstanding lease and clears the liveness flag, so a consumer's next check sees the lane gone instead of jumping through a dead pointer.

- Parameters:
    - pubId : `uint64`
- Return type: `(bool, error)`
- Slots: [`lane_unpublish`](../cpp/crossmod.md#lane_unpublish)

### `Raw.LaneRelease` {#Raw.LaneRelease}

```go
func (RawAPI) LaneRelease(lease uint64) (bool, error)
```

LaneRelease calls the `lane_release` slot.

Return a lease. Only a lease held by this mod. Returns false when the provider is already gone, since the loader has called release for it by then and calling again would be a double free. Callable from any thread, like `lane_acquire`.

- Parameters:
    - lease : `uint64`
- Return type: `(bool, error)`
- Slots: [`lane_release`](../cpp/crossmod.md#lane_release)

### `Raw.LaneList` {#Raw.LaneList}

```go
func (RawAPI) LaneList() ([]string, error)
```

LaneList calls the `lane_list` slot.

Every lane, as a JSON array: \[{"name":…,"mod":…,"fingerprint":"0x…","protocol":1,"leases":N,"alive":true}\]

- Return type: `([]string, error)`
- Slots: [`lane_list`](../cpp/crossmod.md#lane_list)

### `Raw.ServiceCaller` {#Raw.ServiceCaller}

```go
func (RawAPI) ServiceCaller() ([]string, error)
```

ServiceCaller calls the `service_caller` slot.

Who is calling the service callback that is running right now.

- Return type: `([]string, error)`
- Slots: [`service_caller`](../cpp/crossmod.md#service_caller)

### `Raw.ServiceCallBound` {#Raw.ServiceCallBound}

```go
func (RawAPI) ServiceCallBound(name string, owner string, registration uint64, request string) ([]string, int32, error)
```

ServiceCallBound calls the `service_call_bound` slot.

As `service_call`, but resolves name and checks the provider's manifest name and registration ID under the same lock. A stale or mismatched endpoint is `NOT_FOUND`.

- Parameters:
    - name : `string`
    - owner : `string`
    - registration : `uint64`
    - request : `string`
- Return type: `([]string, int32, error)`
- Slots: [`service_call_bound`](../cpp/crossmod.md#service_call_bound)

### `Raw.ScriptEventSend` {#Raw.ScriptEventSend}

```go
func (RawAPI) ScriptEventSend(id string, message string) (int32, error)
```

ScriptEventSend calls the `script_event_send` slot.

Raises the script event `id` with the text `message` as the server: the scripts of every behavior pack hear it in system.afterEvents.scriptEventReceive, with the source type Server. `id` carries a namespace, as in "mypack:hello". `message` arrives as it was given; /scriptevent, which raises the same event, expands selectors in it and is refused while cheats are off. Returns how many of the engine's listeners for script events were given it, and -1 without a server level or for an id without a namespace. The script engine is one such listener for all scripts together, so the number does not say that any script subscribed: a mod that has to know has its pack answer. Server thread only.

- Parameters:
    - id : `string`
    - message : `string`
- Return type: `(int32, error)`
- Slots: [`script_event_send`](../cpp/crossmod.md#script_event_send)

## Registries {#raw-registry}

### `Raw.RegistryList` {#Raw.RegistryList}

```go
func (RawAPI) RegistryList(kind int32) ([]string, bool, error)
```

RegistryList calls the `registry_list` slot.

Lists one of the engine's registries through `sink`, one JSON object per entry, in no particular order. `kind` is a PIER\_REGISTRY\_\* value.

- Parameters:
    - kind : `int32`
- Return type: `([]string, bool, error)`
- Slots: [`registry_list`](../cpp/registry.md#registry_list)
