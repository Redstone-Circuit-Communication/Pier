# Go：Raw：每个槽位一个带类型的方法

## 变量 {#variables}

### `Raw` {#Raw}

```go
var Raw RawAPI
```

带类型的槽位层。这个包里有对应的门面函数时，优先用门面函数。

## `RawAPI` {#RawAPI}

```go
type RawAPI struct{}
type RawAPI struct{}
```

`RawAPI` 用 Go 的类型、经过关卡，取到每一个不带回调的槽位：宿主缺少的槽位返回 `*NotProvidedError`。结果的含义就是 abi.h 写的含义；这个包的其余部分在它之上构建解释过的接口。通过 `Raw` 使用它。

## 核心：入口、日志与任务 {#raw-core}

### `Raw.Log` {#Raw.Log}

```go
func (RawAPI) Log(level int32, msg string) error
```

调用 `log` 槽位。

通过模组自己的 LeviLamina 日志器写一条日志。`level`：-1=Off，0=Fatal，1=Error，2=Warn，3=Info，4=Debug，5=Trace（对应 `ll::io::LogLevel`）。线程安全。

- 参数：
    - level : `int32`
    - msg : `string`
- 返回值类型：`error`
- 对应槽位：[`log`](../cpp/core.md#log)

### `Raw.GamingStatus` {#Raw.GamingStatus}

```go
func (RawAPI) GamingStatus() (int32, error)
```

调用 `gaming_status` 槽位。

当前的运行状态：0=Default，1=Starting，2=Running，3=Stopping（对应 `ll::GamingStatus`）。线程安全。

- 返回值类型：`(int32, error)`
- 对应槽位：[`gaming_status`](../cpp/core.md#gaming_status)

### `Raw.ScheduleCancel` {#Raw.ScheduleCancel}

```go
func (RawAPI) ScheduleCancel(taskId uint64) (bool, error)
```

调用 `schedule_cancel` 槽位。

丢弃本 mod 安排的、尚未运行的任务。确实丢弃了一个待运行任务时返回 true，
 并在返回之前调用它的 `release`。可以在任何线程、也可以在另一个任务内部调用。

- 参数：
    - taskId : `uint64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`schedule_cancel`](../cpp/core.md#schedule_cancel)

### `Raw.SchedulePendingCount` {#Raw.SchedulePendingCount}

```go
func (RawAPI) SchedulePendingCount() (uint32, error)
```

调用 `schedule_pending_count` 槽位。

这个模组还有多少个待执行的任务。供模组在 `on_disable` / `on_unload` 里确认自己的工作已经清空，这是在清单里标记 `"reload_safe"` 的前提。

- 返回值类型：`(uint32, error)`
- 对应槽位：[`schedule_pending_count`](../cpp/core.md#schedule_pending_count)

### `Raw.TableLayout` {#Raw.TableLayout}

```go
func (RawAPI) TableLayout(tableSize uint32) (uint32, error)
```

调用 `table_layout` 槽位。

把这个宿主的 PierApi 截到前 `table_size` 个字节，按 `PIER_ABI_TABLE_LAYOUT` 的算法得到的指纹；如果那个位置既不是发布时的表尾，也不是后来追加的某个槽位的末尾，返回 0。照着追加过的槽位编译的 mod，在加载时先检查 `struct_size`，再用自己的 `sizeof(PierApi)` 来问，答案不是自己的 `PIER_ABI_TABLE_LAYOUT` 就拒绝这个宿主，然后才能调用追加的槽位。线程安全。

- 参数：
    - tableSize : `uint32`
- 返回值类型：`(uint32, error)`
- 对应槽位：[`table_layout`](../cpp/core.md#table_layout)

## 事件 {#raw-events}

### `Raw.UnsubscribeEvent` {#Raw.UnsubscribeEvent}

```go
func (RawAPI) UnsubscribeEvent(listener ListenerHandle) (bool, error)
```

调用 `unsubscribe_event` 槽位。

移除之前由 `subscribe_event` 返回的监听器。只能在服务器线程调用。

- 参数：
    - listener : `ListenerHandle`
- 返回值类型：`(bool, error)`
- 对应槽位：[`unsubscribe_event`](../cpp/events.md#unsubscribe_event)

### `Raw.ListEvents` {#Raw.ListEvents}

```go
func (RawAPI) ListEvents() ([]string, error)
```

调用 `list_events` 槽位。

列出当前已注册的所有事件 id。只能在服务器线程调用。

- 返回值类型：`([]string, error)`
- 对应槽位：[`list_events`](../cpp/events.md#list_events)

### `Raw.ListEventsChecked` {#Raw.ListEventsChecked}

```go
func (RawAPI) ListEventsChecked() ([]string, bool, error)
```

调用 `list_events_checked` 槽位。

在服务器线程上枚举事件 ID。返回 false 表示枚举没有完成，即使已经交给 sink 的 ID 也要丢弃。
成功返回的空列表是有效的。

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`list_events_checked`](../cpp/events.md#list_events_checked)

## 命令 {#raw-commands}

### `Raw.RegisterCommandEnum` {#Raw.RegisterCommandEnum}

```go
func (RawAPI) RegisterCommandEnum(name string, valuesSnbt string) (bool, error)
```

调用 `register_command_enum` 槽位。

`values_snbt` 形如 `{values:[["name",1L],…]}`，交给 `tryRegisterRuntimeEnum`。

- 参数：
    - name : `string`
    - valuesSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`register_command_enum`](../cpp/commands.md#register_command_enum)

### `Raw.RegisterCommandSoftEnum` {#Raw.RegisterCommandSoftEnum}

```go
func (RawAPI) RegisterCommandSoftEnum(name string, valuesSnbt string) (bool, error)
```

调用 `register_command_soft_enum` 槽位。

`values_snbt` 形如 `{values:["a","b"]}`，交给 `tryRegisterSoftEnum`。

- 参数：
    - name : `string`
    - valuesSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`register_command_soft_enum`](../cpp/commands.md#register_command_soft_enum)

### `Raw.UpdateCommandSoftEnum` {#Raw.UpdateCommandSoftEnum}

```go
func (RawAPI) UpdateCommandSoftEnum(name string, op int32, valuesSnbt string) (bool, error)
```

调用 `update_command_soft_enum` 槽位。

`op`：0=设置，1=添加，2=移除。

- 参数：
    - name : `string`
    - op : `int32`
    - valuesSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`update_command_soft_enum`](../cpp/commands.md#update_command_soft_enum)

## 服务器、刻与系统信息 {#raw-server}

### `Raw.GetCurrentTick` {#Raw.GetCurrentTick}

```go
func (RawAPI) GetCurrentTick() (uint64, error)
```

调用 `get_current_tick` 槽位。

当前的服务器刻（`Level::getCurrentTick()` 里的 tickID）。世界还没就绪时返回 0。只能在服务器线程调用。

- 返回值类型：`(uint64, error)`
- 对应槽位：[`get_current_tick`](../cpp/server.md#get_current_tick)

### `Raw.GetTickDeltaTime` {#Raw.GetTickDeltaTime}

```go
func (RawAPI) GetTickDeltaTime() (float64, error)
```

调用 `get_tick_delta_time` 槽位。

上一帧实际经过的时间，单位秒（`mTickDeltaTime`；20 TPS 时是 0.05）。它包含服务器为维持 20 Hz 插入的休眠，所以它和计算一刻所花的时间是两回事，它的倒数也不能当刻率用：它只是帧率的一个带噪声的样本。要 TPS 和 MSPT，请用 `get_tps` 和 `get_mspt`。取不到时返回 -1.0。只能在服务器线程调用。

- 返回值类型：`(float64, error)`
- 对应槽位：[`get_tick_delta_time`](../cpp/server.md#get_tick_delta_time)

### `Raw.GetPlayerCount` {#Raw.GetPlayerCount}

```go
func (RawAPI) GetPlayerCount() (int32, error)
```

调用 `get_player_count` 槽位。

当前连接的玩家数（`Level::getActivePlayerCount()`）。只能在服务器线程调用。

- 返回值类型：`(int32, error)`
- 对应槽位：[`get_player_count`](../cpp/server.md#get_player_count)

### `Raw.GetSimPaused` {#Raw.GetSimPaused}

```go
func (RawAPI) GetSimPaused() (bool, error)
```

调用 `get_sim_paused` 槽位。

模拟当前是否暂停（`Level::getSimPaused()`）。只能在服务器线程调用。

- 返回值类型：`(bool, error)`
- 对应槽位：[`get_sim_paused`](../cpp/server.md#get_sim_paused)

### `Raw.SysInfoStr` {#Raw.SysInfoStr}

```go
func (RawAPI) SysInfoStr(prop int32) ([]string, bool, error)
```

调用 `sys_info_str` 槽位。

系统信息：线程安全（只是普通的操作系统调用）。

- 参数：
    - prop : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`sys_info_str`](../cpp/server.md#sys_info_str)

### `Raw.SysGetEnv` {#Raw.SysGetEnv}

```go
func (RawAPI) SysGetEnv(name string) ([]string, bool, error)
```

调用 `sys_get_env` 槽位。

- 参数：
    - name : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`sys_get_env`](../cpp/server.md#sys_get_env)

### `Raw.SysSetEnv` {#Raw.SysSetEnv}

```go
func (RawAPI) SysSetEnv(name string, value string) (bool, error)
```

调用 `sys_set_env` 槽位。

- 参数：
    - name : `string`
    - value : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`sys_set_env`](../cpp/server.md#sys_set_env)

### `Raw.SysIsWine` {#Raw.SysIsWine}

```go
func (RawAPI) SysIsWine() (bool, error)
```

调用 `sys_is_wine` 槽位。

- 返回值类型：`(bool, error)`
- 对应槽位：[`sys_is_wine`](../cpp/server.md#sys_is_wine)

### `Raw.ServerInfoStr` {#Raw.ServerInfoStr}

```go
func (RawAPI) ServerInfoStr(prop int32) ([]string, bool, error)
```

调用 `server_info_str` 槽位。

- 参数：
    - prop : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Raw.TickFreeze` {#Raw.TickFreeze}

```go
func (RawAPI) TickFreeze(on bool) (bool, error)
```

调用 `tick_freeze` 槽位。

控制刻的推进（追加的槽位，受 `struct_size` 约束）。实现方式是 bridge 在 `Level::tick` 上挂一个钩子：第一次调用控制接口时才安装，装上以后一直留着，空闲时每帧多一次可以预测的分支。一直留着的原因是，控制调用可能来自正在刻**内部**执行的命令处理函数，在那里卸下钩子并不安全。只能在服务器线程调用。

冻结期间，生物、方块、红石和时间都停下；玩家仍然可以移动和聊天，因为移动由客户端决定，网络在关卡的刻之外运行。

- 参数：
    - on : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`tick_freeze`](../cpp/server.md#tick_freeze)

### `Raw.TickStep` {#Raw.TickStep}

```go
func (RawAPI) TickStep(n uint32) (bool, error)
```

调用 `tick_step` 槽位。

只在冻结时有效：额外排入正好 n 帧。没有冻结或 n == 0 时返回 false。

- 参数：
    - n : `uint32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`tick_step`](../cpp/server.md#tick_step)

### `Raw.TickWarp` {#Raw.TickWarp}

```go
func (RawAPI) TickWarp(factor float64) (bool, error)
```

调用 `tick_warp` 槽位。

0 < factor <= 100。小数表示慢动作（用累加器实现），1.0 恢复正常。

- 参数：
    - factor : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`tick_warp`](../cpp/server.md#tick_warp)

### `Raw.ProfileBegin` {#Raw.ProfileBegin}

```go
func (RawAPI) ProfileBegin(ticks uint32) (bool, error)
```

调用 `profile_begin` 槽位。

开启一个长度为 `ticks` 个关卡刻（1 到 12000）的采样窗口。为 0、太大，或者已经在采样时返回 false。

- 参数：
    - ticks : `uint32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`profile_begin`](../cpp/server.md#profile_begin)

### `Raw.ProfileTake` {#Raw.ProfileTake}

```go
func (RawAPI) ProfileTake() ([]string, bool, error)
```

调用 `profile_take` 槽位。

取回已经完成的报告。还在采样或者没有开启窗口时返回 false；每个窗口正好返回一次 true，并通过输出回调给出一份 SNBT 报告：`{ticks:N, buckets:{level_tick:{us,calls}, dimension_tick:{…}, redstone:{…}, chunk_blocks:{…}, block_entities:{…}}}`。各个桶的时间是**包含**关系（子系统之间有嵌套），请并排对照着看，不要相加。

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`profile_take`](../cpp/server.md#profile_take)

### `Raw.GetTps` {#Raw.GetTps}

```go
func (RawAPI) GetTps(windowSeconds int32) (float64, error)
```

调用 `get_tps` 槽位。

最近 `window_seconds` 秒（1 到 60，超出会被截断）的实际时间里，每秒运行的刻数：真正运行过的 `Level::tick` 次数除以经过的时间。刻加速时（读数高于 20）、刻冻结时（读数为 0）和卡顿时（读数低于 20）都是准确的。第一帧还没采样时返回 -1.0。只能在服务器线程调用。

- 参数：
    - windowSeconds : `int32`
- 返回值类型：`(float64, error)`
- 对应槽位：[`get_tps`](../cpp/server.md#get_tps)

### `Raw.GetMspt` {#Raw.GetMspt}

```go
func (RawAPI) GetMspt(windowSeconds int32) (float64, error)
```

调用 `get_mspt` 槽位。

最近 `window_seconds` 秒（1 到 60，超出范围会被截断）里，每一刻在 `Level::tick` 内花费的毫秒数的平均值。这是服务器计算所用的时间，不含帧与帧之间空闲的休眠；健康的服务器读数是几毫秒，只有满负荷时才接近 50。窗口内一刻都没有运行时返回 -1.0。只能在服务器线程调用。

- 参数：
    - windowSeconds : `int32`
- 返回值类型：`(float64, error)`
- 对应槽位：[`get_mspt`](../cpp/server.md#get_mspt)

### `Raw.GetModsRoot` {#Raw.GetModsRoot}

```go
func (RawAPI) GetModsRoot() ([]string, bool, error)
```

调用 `get_mods_root` 槽位。

返回 mods 根目录的路径，例如 Windows 上的 "C:\BDS\mods"。
 LeviLamina 就是从这个目录加载 mod 的（ll::mod::getModsRoot()）。

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`get_mods_root`](../cpp/server.md#get_mods_root)

### `Raw.ListLoadedMods` {#Raw.ListLoadedMods}

```go
func (RawAPI) ListLoadedMods() ([]string, bool, error)
```

调用 `list_loaded_mods` 槽位。

枚举当前已加载的所有 pier mod。对每个 mod，用 SNBT
 {name:"mod_name",version:"1.0.0",dir:"C:/BDS/mods/mod_name"} 调用一次 sink。

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`list_loaded_mods`](../cpp/server.md#list_loaded_mods)

### `Raw.SimulationSetScale` {#Raw.SimulationSetScale}

```go
func (RawAPI) SimulationSetScale(scale float32) (bool, error)
```

调用 `simulation_set_scale` 槽位。

设置引擎模拟倍率。零表示停止模拟时间推进，暂停开关独立生效。

- 参数：
    - scale : `float32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`simulation_set_scale`](../cpp/server.md#simulation_set_scale)

### `Raw.SimulationSetPaused` {#Raw.SimulationSetPaused}

```go
func (RawAPI) SimulationSetPaused(paused bool) (bool, error)
```

调用 `simulation_set_paused` 槽位。

设置引擎模拟的暂停开关。

- 参数：
    - paused : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`simulation_set_paused`](../cpp/server.md#simulation_set_paused)

### `Raw.SimulationStep` {#Raw.SimulationStep}

```go
func (RawAPI) SimulationStep(ticks int32) (bool, error)
```

调用 `simulation_step` 槽位。

将模拟计时器的剩余步数设置为指定的正整数刻数。

- 参数：
    - ticks : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`simulation_step`](../cpp/server.md#simulation_step)

### `Raw.ProfileBeginDetailed` {#Raw.ProfileBeginDetailed}

```go
func (RawAPI) ProfileBeginDetailed(ticks uint32) (bool, error)
```

调用 `profile_begin_detailed` 槽位。

开始采样每刻时长、区块及队列耗时、实体名称与子系统总耗时。通过同一个 profile_take 槽读取结果。

- 参数：
    - ticks : `uint32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`profile_begin_detailed`](../cpp/server.md#profile_begin_detailed)

### `Raw.SetBlockTickLimit` {#Raw.SetBlockTickLimit}

```go
func (RawAPI) SetBlockTickLimit(limit int32) (bool, error)
```

调用 `set_block_tick_limit` 槽位。

覆盖每次排空方块队列的最大条目数。非负上限只允许一个模组持有；传入 -1 或卸载持有者可恢复原版设置。

- 参数：
    - limit : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`set_block_tick_limit`](../cpp/server.md#set_block_tick_limit)

### `Raw.LastServerTickNs` {#Raw.LastServerTickNs}

```go
func (RawAPI) LastServerTickNs() (uint64, error)
```

调用 `last_server_tick_ns` 槽位。

引擎性能分析器记录的上一次服务器刻时长，单位为纳秒。

- 返回值类型：`(uint64, error)`
- 对应槽位：[`last_server_tick_ns`](../cpp/server.md#last_server_tick_ns)

### `Raw.ProfileBeginDetailedWith` {#Raw.ProfileBeginDetailedWith}

```go
func (RawAPI) ProfileBeginDetailedWith(ticks uint32, omitFirstChunkSpawn bool) (bool, error)
```

调用 `profile_begin_detailed_with` 槽位。

在服务端采样 1 到 12000 个游戏刻。采样器繁忙或窗口长度无效时返回 false。omit_first_chunk_spawn 为 true 时，每个采样区块每刻跳过第一次刷怪调用，并从此处计时到下一次队列处理。窗口结束或调用方卸载后恢复正常刷怪。报告中的 queue_peaks 按队首方块所在维度和区块给出 dim、x、z 和峰值 entries。在服务端线程调用 profile_take 读取结果。

- 参数：
    - ticks : `uint32`
    - omitFirstChunkSpawn : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`profile_begin_detailed_with`](../cpp/server.md#profile_begin_detailed_with)

### `Raw.EngineUnlisten` {#Raw.EngineUnlisten}

```go
func (RawAPI) EngineUnlisten(id uint64) (bool, error)
```

调用 `engine_unlisten` 槽位。

释放调用方持有的引擎注册。已开始的回调可以完成；未知 ID 返回 false。

- 参数：
    - id : `uint64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`engine_unlisten`](../cpp/server.md#engine_unlisten)

### `Raw.ChunkCacheLimits` {#Raw.ChunkCacheLimits}

```go
func (RawAPI) ChunkCacheLimits() (uint32, uint32, bool, error)
```

调用 `chunk_cache_limits` 槽位。

读取两种原生缓存的条目上限。宿主无法识别任一阈值时返回 false。

- 返回值类型：`(uint32, uint32, bool, error)`
- 对应槽位：[`chunk_cache_limits`](../cpp/server.md#chunk_cache_limits)

### `Raw.ChunkCacheOverride` {#Raw.ChunkCacheOverride}

```go
func (RawAPI) ChunkCacheOverride(blending uint32, existence uint32, restore bool) (bool, error)
```

调用 `chunk_cache_override` 槽位。

同时覆盖两种缓存容量。恢复时释放所有权并写回原值。阈值不可用、所有权冲突或参数无效时返回 false。

- 参数：
    - blending : `uint32`
    - existence : `uint32`
    - restore : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`chunk_cache_override`](../cpp/server.md#chunk_cache_override)

### `Raw.WorkerBacklogOverride` {#Raw.WorkerBacklogOverride}

```go
func (RawAPI) WorkerBacklogOverride(seconds float32, restore bool) (bool, error)
```

调用 `worker_backlog_override` 槽位。

设置有限的非负积压阈值，或恢复调用方持有的覆盖。卸载会释放所有权。工作池或所有权不可用时返回 false。

- 参数：
    - seconds : `float32`
    - restore : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`worker_backlog_override`](../cpp/server.md#worker_backlog_override)

### `Raw.MapEntityTrackers` {#Raw.MapEntityTrackers}

```go
func (RawAPI) MapEntityTrackers() ([]string, bool, error)
```

调用 `map_entity_trackers` 槽位。

以 JSON 数组列出实体追踪键，每项为地图 ID 和实体 ID。没有服务端世界或接收回调时返回 false。

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`map_entity_trackers`](../cpp/server.md#map_entity_trackers)

### `Raw.MapRemoveEntityTrackers` {#Raw.MapRemoveEntityTrackers}

```go
func (RawAPI) MapRemoveEntityTrackers(actor ActorID, singleMap bool, mapId int64) (int64, error)
```

调用 `map_remove_entity_trackers` 槽位。

通过地图管理器移除匹配的实体追踪键。single_map 为真时只检查 map_id。返回移除数，世界不可用时返回 -1。

- 参数：
    - actor : `ActorID`
    - singleMap : `bool`
    - mapId : `int64`
- 返回值类型：`(int64, error)`
- 对应槽位：[`map_remove_entity_trackers`](../cpp/server.md#map_remove_entity_trackers)

### `Raw.ModDir` {#Raw.ModDir}

```go
func (RawAPI) ModDir(which int32) ([]string, bool, error)
```

调用 `mod_dir` 槽位。

输出 `mod` 的某个目录（一个 PIER_DIR_* 值），按 LeviLamina 为这个 mod 保存的位置：清单所在的目录，
 以及其下的 data、config、lang 目录。mod 在这里找自己的文件，从不按文件夹名拼路径——LeviLamina 改过这个名字。
 目录可能还不存在，由 mod 自己创建。`which` 未知或句柄不是已加载的 mod 时返回 false。

- 参数：
    - which : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`mod_dir`](../cpp/server.md#mod_dir)

## 世界 {#raw-world}

### `Raw.SpawnParticle` {#Raw.SpawnParticle}

```go
func (RawAPI) SpawnParticle(dimension int32, effectName string, x float64, y float64, z float64) (bool, error)
```

调用 `spawn_particle` 槽位。

在一个世界坐标上生成粒子效果，可以用来逐条边地勾出选区的轮廓。只能在服务器线程调用。世界或维度还没就绪时返回 false。

- `dimension`：0 为主世界，1 为下界，2 为末地。
- `effect_name`：例如 `"minecraft:basic_flame_particle"` 或 `"minecraft:redstone_wire_dust_particle"`。

- 参数：
    - dimension : `int32`
    - effectName : `string`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`spawn_particle`](../cpp/world.md#spawn_particle)

### `Raw.SetBlock` {#Raw.SetBlock}

```go
func (RawAPI) SetBlock(dim int32, x int32, y int32, z int32, blockSpec string) (bool, error)
```

调用 `set_block` 槽位。

原生放置方块（`BlockSource::setBlock`，默认的更新标志）。`block_spec` 可以是 `"minecraft:stone"` 或 `"stone"`（使用默认状态），也可以是完整的 `{name,states,...}` SNBT。名字认不出来时调用失败，不会放一个占位方块。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - blockSpec : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`set_block`](../cpp/world.md#set_block)

### `Raw.GetTime` {#Raw.GetTime}

```go
func (RawAPI) GetTime() (int64, bool, error)
```

调用 `get_time` 槽位。

世界时间（`Level::getTime`）。

- 返回值类型：`(int64, bool, error)`
- 对应槽位：[`get_time`](../cpp/world.md#get_time)

### `Raw.SetTime` {#Raw.SetTime}

```go
func (RawAPI) SetTime(t int64) (bool, error)
```

调用 `set_time` 槽位。

原生设置世界时间（`Level::setTime`）。

- 参数：
    - t : `int64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`set_time`](../cpp/world.md#set_time)

### `Raw.SetWeather` {#Raw.SetWeather}

```go
func (RawAPI) SetWeather(weather int32) (bool, error)
```

调用 `set_weather` 槽位。

0=晴，1=雨，2=雷雨，原生调用（`Level::updateWeather`）。

- 参数：
    - weather : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`set_weather`](../cpp/world.md#set_weather)

### `Raw.Explode` {#Raw.Explode}

```go
func (RawAPI) Explode(dim int32, x float64, y float64, z float64, radius float32, maxResistance float32, source ActorID, fire bool, breaksBlocks bool, allowUnderwater bool) (bool, error)
```

调用 `explode` 槽位。

调用 `Level::explode`。`source` 可以为 0，表示没有来源实体。

- 参数：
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
- 返回值类型：`(bool, error)`
- 对应槽位：[`explode`](../cpp/world.md#explode)

### `Raw.GetDifficulty` {#Raw.GetDifficulty}

```go
func (RawAPI) GetDifficulty() (int32, bool, error)
```

调用 `get_difficulty` 槽位。

服务器和世界级别的设置。

- 返回值类型：`(int32, bool, error)`
- 对应槽位：[`get_difficulty`](../cpp/world.md#get_difficulty)

### `Raw.SetDifficulty` {#Raw.SetDifficulty}

```go
func (RawAPI) SetDifficulty(d int32) (bool, error)
```

调用 `set_difficulty` 槽位。

- 参数：
    - d : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`set_difficulty`](../cpp/world.md#set_difficulty)

### `Raw.GetSeed` {#Raw.GetSeed}

```go
func (RawAPI) GetSeed() (int64, bool, error)
```

调用 `get_seed` 槽位。

- 返回值类型：`(int64, bool, error)`
- 对应槽位：[`get_seed`](../cpp/world.md#get_seed)

### `Raw.GameRuleGet` {#Raw.GameRuleGet}

```go
func (RawAPI) GameRuleGet(name string) ([]string, bool, error)
```

调用 `game_rule_get` 槽位。

输出回调收到 SNBT `{type:"bool"|"int"|"float", value:…}`；规则不存在时返回 false。

- 参数：
    - name : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`game_rule_get`](../cpp/world.md#game_rule_get)

### `Raw.GameRuleSet` {#Raw.GameRuleSet}

```go
func (RawAPI) GameRuleSet(name string, value string) (bool, error)
```

调用 `game_rule_set` 槽位。

设置一条游戏规则，对服务器和所有客户端生效，规则名不分大小写。`value` 可以是 true 或 false、一个数字，或者规则给某个数字起的名字，例如 playerWaypoints 有 off 和 everyone。规则不存在，或者规则不接受这个值时返回 false。

- 参数：
    - name : `string`
    - value : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`game_rule_set`](../cpp/world.md#game_rule_set)

### `Raw.SpawnParticleFor` {#Raw.SpawnParticleFor}

```go
func (RawAPI) SpawnParticleFor(sel PlayerSel, dimension int32, effectName string, x float64, y float64, z float64) (bool, error)
```

调用 `spawn_particle_for` 槽位。

只给一名玩家发送粒子包（追加的槽位，受 `struct_size` 约束）。`SpawnParticleEffectPacket` **只**发给解析出来的那名玩家（`Player::sendNetworkPacket`）；`Level::spawnParticleEffect` 会向整个维度广播，这里其他客户端收不到这个包。`dimension` 是包里带的原版维度 id，传坐标所在的维度，通常就是这名玩家所在的维度，因为客户端不渲染别的维度的粒子。玩家不在线或解析不到时返回 false。

- 参数：
    - sel : `PlayerSel`
    - dimension : `int32`
    - effectName : `string`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`spawn_particle_for`](../cpp/world.md#spawn_particle_for)

### `Raw.Villages` {#Raw.Villages}

```go
func (RawAPI) Villages(dimension int32) ([]string, error)
```

调用 `villages` 槽位。

列出一个维度里的村庄。每一项是 `{uuid, center:[x,y,z], bounds:{min,max}, poi_count}`。

- 参数：
    - dimension : `int32`
- 返回值类型：`([]string, error)`
- 对应槽位：[`villages`](../cpp/world.md#villages)

### `Raw.StructuresNear` {#Raw.StructuresNear}

```go
func (RawAPI) StructuresNear(dimension int32, x int32, y int32, z int32, radius int32) ([]string, error)
```

调用 `structures_near` 槽位。

以 (x,y,z) 为中心的一个半径内，所在区块与之相交的硬编码生成区：下界要塞、女巫小屋、海底神殿、掠夺者前哨站。每一项是 `{type, bounds:{min,max}}`。只检查**已加载**的区块，这个只读查询从不强制加载区块。

- 参数：
    - dimension : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - radius : `int32`
- 返回值类型：`([]string, error)`
- 对应槽位：[`structures_near`](../cpp/world.md#structures_near)

### `Raw.LevelGetBiome` {#Raw.LevelGetBiome}

```go
func (RawAPI) LevelGetBiome(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

调用 `level_get_biome` 槽位。

关卡：生物群系、出生点、保存、天气、寻路、睡眠（专用函数）

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`level_get_biome`](../cpp/world.md#level_get_biome)

### `Raw.LevelGetDefaultSpawn` {#Raw.LevelGetDefaultSpawn}

```go
func (RawAPI) LevelGetDefaultSpawn() (int32, int32, int32, bool, error)
```

调用 `level_get_default_spawn` 槽位。

- 返回值类型：`(int32, int32, int32, bool, error)`
- 对应槽位：[`level_get_default_spawn`](../cpp/world.md#level_get_default_spawn)

### `Raw.LevelSetDefaultSpawn` {#Raw.LevelSetDefaultSpawn}

```go
func (RawAPI) LevelSetDefaultSpawn(x int32, y int32, z int32) (bool, error)
```

调用 `level_set_default_spawn` 槽位。

- 参数：
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`level_set_default_spawn`](../cpp/world.md#level_set_default_spawn)

### `Raw.LevelSave` {#Raw.LevelSave}

```go
func (RawAPI) LevelSave() (bool, error)
```

调用 `level_save` 槽位。

- 返回值类型：`(bool, error)`
- 对应槽位：[`level_save`](../cpp/world.md#level_save)

### `Raw.LevelGetSleepStatus` {#Raw.LevelGetSleepStatus}

```go
func (RawAPI) LevelGetSleepStatus() ([]string, bool, error)
```

调用 `level_get_sleep_status` 槽位。

SNBT `{sleeping, total_players, active_sleeping}`

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`level_get_sleep_status`](../cpp/world.md#level_get_sleep_status)

### `Raw.LevelUpdateWeather` {#Raw.LevelUpdateWeather}

```go
func (RawAPI) LevelUpdateWeather(rainLevel float32, rainTime int32, lightningLevel float32, lightningTime int32) (bool, error)
```

调用 `level_update_weather` 槽位。

- 参数：
    - rainLevel : `float32`
    - rainTime : `int32`
    - lightningLevel : `float32`
    - lightningTime : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`level_update_weather`](../cpp/world.md#level_update_weather)

### `Raw.LevelFindPath` {#Raw.LevelFindPath}

```go
func (RawAPI) LevelFindPath(id ActorID, x int32, y int32, z int32) ([]string, bool, error)
```

调用 `level_find_path` 槽位。

预览路径，实体保持原位。返回的 SNBT 形如 `{nodes:[{x,y,z},…],reached:1b/0b}`。路径为空或未到达目标时 `reached` 为假。实体没有导航能力时，槽位返回 `false`。

- 参数：
    - id : `ActorID`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`level_find_path`](../cpp/world.md#level_find_path)

### `Raw.LevelDeleteChunkKeys` {#Raw.LevelDeleteChunkKeys}

```go
func (RawAPI) LevelDeleteChunkKeys(dim int32, chunkX int32, chunkZ int32) (int32, error)
```

调用 `level_delete_chunk_keys` 槽位。

删除指定维度中一个已卸载区块的存档键，返回删除的键数。区块没有存档键时返回 `0`，区块仍在内存中或存储不可用时返回 `-1`。

- 参数：
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- 返回值类型：`(int32, error)`
- 对应槽位：[`level_delete_chunk_keys`](../cpp/world.md#level_delete_chunk_keys)

### `Raw.LevelChunksLoaded` {#Raw.LevelChunksLoaded}

```go
func (RawAPI) LevelChunksLoaded(dim int32, minX int32, minZ int32, maxX int32, maxZ int32) (int32, error)
```

调用 `level_chunks_loaded` 槽位。

覆盖 [min..max] 的区块当前是否都已加载到内存里。

- 参数：
    - dim : `int32`
    - minX : `int32`
    - minZ : `int32`
    - maxX : `int32`
    - maxZ : `int32`
- 返回值类型：`(int32, error)`
- 对应槽位：[`level_chunks_loaded`](../cpp/world.md#level_chunks_loaded)

### `Raw.LevelChunkKeys` {#Raw.LevelChunkKeys}

```go
func (RawAPI) LevelChunkKeys(dim int32, chunkX int32, chunkZ int32) ([]string, int32, error)
```

调用 `level_chunk_keys` 槽位。

逐项返回指定维度和区块的完整二进制存档键。键的数据只在当次回调中有效。返回已报告的键数，存储不可用时返回 `-1`。

- 参数：
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- 返回值类型：`([]string, int32, error)`
- 对应槽位：[`level_chunk_keys`](../cpp/world.md#level_chunk_keys)

### `Raw.LevelDeleteKey` {#Raw.LevelDeleteKey}

```go
func (RawAPI) LevelDeleteKey(key string) (bool, error)
```

调用 `level_delete_key` 槽位。

原样删除一个区块类的键。

- 参数：
    - key : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`level_delete_key`](../cpp/world.md#level_delete_key)

### `Raw.LevelSetBiome` {#Raw.LevelSetBiome}

```go
func (RawAPI) LevelSetBiome(dim int32, minX int32, minZ int32, maxX int32, maxZ int32, biome string) (int32, error)
```

调用 `level_set_biome` 槽位。

设置一片区域的生物群系。

- 参数：
    - dim : `int32`
    - minX : `int32`
    - minZ : `int32`
    - maxX : `int32`
    - maxZ : `int32`
    - biome : `string`
- 返回值类型：`(int32, error)`
- 对应槽位：[`level_set_biome`](../cpp/world.md#level_set_biome)

### `Raw.GetExtraBlock` {#Raw.GetExtraBlock}

```go
func (RawAPI) GetExtraBlock(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

调用 `get_extra_block` 槽位。

读取液体层。输出回调收到一个方块名，例如 `"minecraft:water"`；这一层为空时给出空气。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`get_extra_block`](../cpp/world.md#get_extra_block)

### `Raw.SetExtraBlock` {#Raw.SetExtraBlock}

```go
func (RawAPI) SetExtraBlock(dim int32, x int32, y int32, z int32, blockSpec string, updateFlags int32) (bool, error)
```

调用 `set_extra_block` 槽位。

写入液体层。`block_spec` 可以是单纯的方块名，也可以是完整的 SNBT；写入 `"minecraft:air"` 就是清空。`update_flags` 的含义和 `edit_set_block_nbt` 一样：第 1 位通知相邻方块，第 2 位同步给客户端。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - blockSpec : `string`
    - updateFlags : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`set_extra_block`](../cpp/world.md#set_extra_block)

### `Raw.WorldGetNum` {#Raw.WorldGetNum}

```go
func (RawAPI) WorldGetNum(dim int32, prop int32) (float64, bool, error)
```

调用 `world_get_num` 槽位。

把维度 `dim` 的一个 PIER_WPROP_* 值读进 *out。键未知、维度不存在或关卡尚未就绪时返回 false，
 *out 不变。还没构建的自定义维度会被这次调用构建，和从中读取一个方块时一样。

- 参数：
    - dim : `int32`
    - prop : `int32`
- 返回值类型：`(float64, bool, error)`
- 对应槽位：[`world_get_num`](../cpp/world.md#world_get_num)

### `Raw.ChunkTicks` {#Raw.ChunkTicks}

```go
func (RawAPI) ChunkTicks(dim int32, chunkX int32, chunkZ int32, random bool) ([]string, bool, error)
```

调用 `chunk_ticks` 槽位。

按堆中顺序读取已加载区块的计划刻或随机刻，包括待移除条目。每个 JSON 条目包含 pos、block、due、priority 和 removed。

- 参数：
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
    - random : `bool`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`chunk_ticks`](../cpp/world.md#chunk_ticks)

### `Raw.ChunkStructures` {#Raw.ChunkStructures}

```go
func (RawAPI) ChunkStructures(dim int32, chunkX int32, chunkZ int32) ([]string, bool, error)
```

调用 `chunk_structures` 槽位。

读取已加载区块中的结构刷怪点和结构片段包围盒。JSON 字段为 spawn_positions 和 pieces；包围盒两端坐标均包含在内。

- 参数：
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`chunk_structures`](../cpp/world.md#chunk_structures)

### `Raw.CircuitComponent` {#Raw.CircuitComponent}

```go
func (RawAPI) CircuitComponent(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

调用 `circuit_component` 槽位。

读取已加载方块的红石元件、标志、上游信号源和关联位置。没有元件时返回 JSON null。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`circuit_component`](../cpp/world.md#circuit_component)

### `Raw.ChunkCircuits` {#Raw.ChunkCircuits}

```go
func (RawAPI) ChunkCircuits(dim int32, chunkX int32, chunkZ int32) ([]string, bool, error)
```

调用 `chunk_circuits` 槽位。

已加载区块内活动红石元件的方块坐标。

- 参数：
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`chunk_circuits`](../cpp/world.md#chunk_circuits)

### `Raw.VillageDetails` {#Raw.VillageDetails}

```go
func (RawAPI) VillageDetails(dim int32, uuid string) ([]string, bool, error)
```

调用 `village_details` 槽位。

按 UUID 查询村庄；村庄已消失时返回 JSON null。结果含 raid_bounds、dwellers 及带认领者信息的 points_of_interest。

- 参数：
    - dim : `int32`
    - uuid : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`village_details`](../cpp/world.md#village_details)

### `Raw.PortalRecords` {#Raw.PortalRecords}

```go
func (RawAPI) PortalRecords() ([]string, bool, error)
```

调用 `portal_records` 槽位。

传送门管理器记录的数组，各项含 dimension、pos、span、x_step 和 z_step。

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`portal_records`](../cpp/world.md#portal_records)

### `Raw.SpawnDensity` {#Raw.SpawnDensity}

```go
func (RawAPI) SpawnDensity(dim int32, chunkX int32, chunkZ int32) ([]string, bool, error)
```

调用 `spawn_density` 槽位。

刷新已加载区块周边的自然刷怪计数，回调一次返回含地表和地下计数及上限的 JSON 快照。

- 参数：
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`spawn_density`](../cpp/world.md#spawn_density)

### `Raw.SpawnConditions` {#Raw.SpawnConditions}

```go
func (RawAPI) SpawnConditions(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

调用 `spawn_conditions` 槽位。

在指定地面评估生物群系刷怪规则。该列没有匹配的刷怪地面时向回调传入 JSON null。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`spawn_conditions`](../cpp/world.md#spawn_conditions)

### `Raw.DrawGeometry` {#Raw.DrawGeometry}

```go
func (RawAPI) DrawGeometry(dim int32, shapes string) (uint64, error)
```

调用 `draw_geometry` 槽位。

用线、盒、箭头、圆柱或文字图元的 JSON 数组建组。零表示失败。图组归调用模组所有。

- 参数：
    - dim : `int32`
    - shapes : `string`
- 返回值类型：`(uint64, error)`
- 对应槽位：[`draw_geometry`](../cpp/world.md#draw_geometry)

### `Raw.RemoveGeometry` {#Raw.RemoveGeometry}

```go
func (RawAPI) RemoveGeometry(id uint64) (bool, error)
```

调用 `remove_geometry` 槽位。

移除调用方持有的图组及全部图元。卸载模组时会清理剩余图组。

- 参数：
    - id : `uint64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`remove_geometry`](../cpp/world.md#remove_geometry)

### `Raw.DecorationWatch` {#Raw.DecorationWatch}

```go
func (RawAPI) DecorationWatch(enable bool) (bool, error)
```

调用 `decoration_watch` 槽位。

为当前模组开始或停止收集下界与末地的装饰批次。工作线程仅记录拥有独立生命周期的数据。停止时丢弃未读批次。

- 参数：
    - enable : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`decoration_watch`](../cpp/world.md#decoration_watch)

### `Raw.DecorationTake` {#Raw.DecorationTake}

```go
func (RawAPI) DecorationTake() ([]string, bool, error)
```

调用 `decoration_take` 槽位。

在服务器线程一次取走已完成的装饰批次，返回一个 JSON 数组。每项含维度、区块、邻区块保存状态和按序记录的地物。积压超过 4096 批时读取失败，丢弃不完整窗口后继续收集。

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`decoration_take`](../cpp/world.md#decoration_take)

### `Raw.ChunkSaved` {#Raw.ChunkSaved}

```go
func (RawAPI) ChunkSaved(dim int32, chunkX int32, chunkZ int32) (bool, bool, error)
```

调用 `chunk_saved` 槽位。

读取存储中的区块保存状态，不加载或生成区块。

- 参数：
    - dim : `int32`
    - chunkX : `int32`
    - chunkZ : `int32`
- 返回值类型：`(bool, bool, error)`
- 对应槽位：[`chunk_saved`](../cpp/world.md#chunk_saved)

### `Raw.SpawnCluster` {#Raw.SpawnCluster}

```go
func (RawAPI) SpawnCluster(dim int32, x int32, y int32, z int32, globalCap uint32) ([]string, bool, error)
```

调用 `spawn_cluster` 槽位。

在指定的已加载方块或其下方尝试自然刷群。应用生物群系、群组和密度规则，不检查自然刷怪的玩家距离限制。返回实际生成的生物标识列表。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - globalCap : `uint32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`spawn_cluster`](../cpp/world.md#spawn_cluster)

### `Raw.SpawnSetGlobalCap` {#Raw.SpawnSetGlobalCap}

```go
func (RawAPI) SpawnSetGlobalCap(capArg int32) (bool, error)
```

调用 `spawn_set_global_cap` 槽位。

在每次生物计数更新后覆盖全局自然刷怪上限。传入 -1 或卸载持有者可恢复原版限额。

- 参数：
    - capArg : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`spawn_set_global_cap`](../cpp/world.md#spawn_set_global_cap)

### `Raw.SpawnNaturalMob` {#Raw.SpawnNaturalMob}

```go
func (RawAPI) SpawnNaturalMob(dim int32, typeName string, x int32, y int32, z int32) (ActorID, bool, error)
```

调用 `spawn_natural_mob` 槽位。

在已加载的地面上方以自然生成标志生成一只生物。引擎的水生刷怪池使用方块角坐标，其他刷怪池在 X 和 Z 上各偏移 0.49。成功时向 out 写入新实体 ID，无法生成时返回假。

- 参数：
    - dim : `int32`
    - typeName : `string`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`(ActorID, bool, error)`
- 对应槽位：[`spawn_natural_mob`](../cpp/world.md#spawn_natural_mob)

### `Raw.BlockEntitiesInBox` {#Raw.BlockEntitiesInBox}

```go
func (RawAPI) BlockEntitiesInBox(dim int32, minX float64, minY float64, minZ float64, maxX float64, maxY float64, maxZ float64) ([]string, bool, error)
```

调用 `block_entities_in_box` 槽位。

列出方块源按世界坐标包围盒查到的 [x,y,z] 坐标。结果保留引擎顺序，可能包含同一区块内位于盒外的坐标，不含保留的方块实体。同步回调收到一个数组，无匹配项时数组为空。维度未加载、边界无效或缺少回调时返回 false。

- 参数：
    - dim : `int32`
    - minX : `float64`
    - minY : `float64`
    - minZ : `float64`
    - maxX : `float64`
    - maxY : `float64`
    - maxZ : `float64`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`block_entities_in_box`](../cpp/world.md#block_entities_in_box)

### `Raw.DecorationWatchAll` {#Raw.DecorationWatchAll}

```go
func (RawAPI) DecorationWatchAll() (bool, error)
```

调用 `decoration_watch_all` 槽位。

为当前模组保留每个已完成的装饰批次，直到读取或停止监听。内存随未读批次增长。用 decoration_take 读取，调用 decoration_watch(mod, false) 停止。模组已有监听时返回 false。

- 返回值类型：`(bool, error)`
- 对应槽位：[`decoration_watch_all`](../cpp/world.md#decoration_watch_all)

### `Raw.SpawnSetNativeProfile` {#Raw.SpawnSetNativeProfile}

```go
func (RawAPI) SpawnSetNativeProfile(dim int32, profileSnbt string) (bool, error)
```

调用 `spawn_set_native_profile` 槽位。

为一个维度安装或替换纯数据的原生自然刷怪候选配置。只能选择 Bedrock 群系刷怪表中已有的实体标识符；行为包的 `MobSpawnRules` 仍由引擎检查亮度、高度、流体、方块、距离、难度、世界年龄及实体特有条件。随后的放置、空间、碰撞、密度、成群数量、上限和生成事件也由 Bedrock 处理。可选的 `rules` 对亮度、高度及地表或流体类别再加一层筛选。空字符串移除本插件的配置；`{entries:[]}` 禁止此维度的自然候选。仅限服务端线程；插件卸载时自动释放。

- 参数：
    - dim : `int32`
    - profileSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`spawn_set_native_profile`](../cpp/world.md#spawn_set_native_profile)

### `Raw.ChunkHold` {#Raw.ChunkHold}

```go
func (RawAPI) ChunkHold(dim int32, minX int32, minZ int32, maxX int32, maxZ int32) (uint64, error)
```

调用 `chunk_hold` 槽位。

让覆盖 min 到 max 这些方块列的区块保持加载并计算，不管附近有没有玩家，直到调用 chunk_release 或者模组卸载。这件事不会随世界存档，所以服务器中途停止也不会留下什么，而 `/tickingarea` 的常加载区域会留下。区块在之后几刻内陆续加载，用 level_chunks_loaded 查询是否已经加载完。返回这次保持的编号；维度不存在、两个角的顺序颠倒，或者某一边超过 255 个区块时返回 0。只能在服务器线程调用。

- 参数：
    - dim : `int32`
    - minX : `int32`
    - minZ : `int32`
    - maxX : `int32`
    - maxZ : `int32`
- 返回值类型：`(uint64, error)`
- 对应槽位：[`chunk_hold`](../cpp/world.md#chunk_hold)

### `Raw.ChunkRelease` {#Raw.ChunkRelease}

```go
func (RawAPI) ChunkRelease(hold uint64) (bool, error)
```

调用 `chunk_release` 槽位。

结束一次保持，区块按没有它时那样卸载。编号不属于调用方，或者已经结束时返回 false。只能在服务器线程调用。

- 参数：
    - hold : `uint64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`chunk_release`](../cpp/world.md#chunk_release)

## 批量编辑世界 {#raw-edit}

### `Raw.EditSetBlockNbt` {#Raw.EditSetBlockNbt}

```go
func (RawAPI) EditSetBlockNbt(dim int32, x int32, y int32, z int32, snbt string, updateFlags int32) (bool, error)
```

调用 `edit_set_block_nbt` 槽位。

用序列化的 NBT 写入一个方块，格式是 `{name,states,version}`，也就是 `get_block` 给出的形状。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - snbt : `string`
    - updateFlags : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`edit_set_block_nbt`](../cpp/edit.md#edit_set_block_nbt)

### `Raw.EditSetBlockStates` {#Raw.EditSetBlockStates}

```go
func (RawAPI) EditSetBlockStates(dim int32, x int32, y int32, z int32, name string, statesSnbt string, updateFlags int32) (bool, error)
```

调用 `edit_set_block_states` 槽位。

用方块名加上可选的部分状态写入一个方块。`states_snbt` 为空表示全部用默认状态；版本号取自加载器一侧的默认状态，调用方不能自己提供。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - name : `string`
    - statesSnbt : `string`
    - updateFlags : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`edit_set_block_states`](../cpp/edit.md#edit_set_block_states)

### `Raw.EditSetBlockEntity` {#Raw.EditSetBlockEntity}

```go
func (RawAPI) EditSetBlockEntity(dim int32, x int32, y int32, z int32, snbt string) (bool, error)
```

调用 `edit_set_block_entity` 槽位。

把一个方块实体的 NBT 写回去（`BlockActor::load`）。这一格里必须已经是对应的方块。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - snbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`edit_set_block_entity`](../cpp/edit.md#edit_set_block_entity)

### `Raw.EditSpawnEntityNbt` {#Raw.EditSpawnEntityNbt}

```go
func (RawAPI) EditSpawnEntityNbt(dim int32, snbt string, usePos bool, x float64, y float64, z float64) (ActorID, bool, error)
```

调用 `edit_spawn_entity_nbt` 槽位。

用完整 NBT 生成实体，与 `actor_snapshot` 配套使用。`use_pos` 为真时，`(x,y,z)` 覆盖 `Pos`。引擎为新实体分配唯一 ID，并通过 `out` 返回。

- 参数：
    - dim : `int32`
    - snbt : `string`
    - usePos : `bool`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`(ActorID, bool, error)`
- 对应槽位：[`edit_spawn_entity_nbt`](../cpp/edit.md#edit_spawn_entity_nbt)

### `Raw.EditTraceRay` {#Raw.EditTraceRay}

```go
func (RawAPI) EditTraceRay(id ActorID, maxDist float32, includeActors bool, includeBlocks bool) ([]string, bool, error)
```

调用 `edit_trace_ray` 槽位。

返回命中方块格和面的射线检测：{type, block:[x,y,z], facing, pos:[x,y,z], entity}。type 为 0 表示方块，1 表示实体，2 表示实体超出范围，3 表示未命中。新宿主在命中方块时还会返回 block_name。

- 参数：
    - id : `ActorID`
    - maxDist : `float32`
    - includeActors : `bool`
    - includeBlocks : `bool`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`edit_trace_ray`](../cpp/edit.md#edit_trace_ray)

### `Raw.EditFillRegion` {#Raw.EditFillRegion}

```go
func (RawAPI) EditFillRegion(dimension int32, x1 int32, y1 int32, z1 int32, x2 int32, y2 int32, z2 int32, blockSpec string, updateFlags int32) (int64, error)
```

调用 `edit_fill_region` 槽位。

用同一种方块填满一个长方体。`block_spec` 可以是 `"minecraft:stone"` 这样的方块名，也可以是完整的 SNBT，整个长方体只解析一次。`update_flags` 的含义和 `edit_set_block_nbt` 一样：第 1 位通知相邻方块，第 2 位同步给客户端；传 0 最快，客户端要等下一次发送区块时才看到变化。返回写入的格子数；维度没有准备好、`block_spec` 解析不出来，或者长方体超过 2^24 个格子时返回 -1。只能在服务器线程调用。

- 参数：
    - dimension : `int32`
    - x1 : `int32`
    - y1 : `int32`
    - z1 : `int32`
    - x2 : `int32`
    - y2 : `int32`
    - z2 : `int32`
    - blockSpec : `string`
    - updateFlags : `int32`
- 返回值类型：`(int64, error)`
- 对应槽位：[`edit_fill_region`](../cpp/edit.md#edit_fill_region)

### `Raw.ReplaceBlockPreservingEntity` {#Raw.ReplaceBlockPreservingEntity}

```go
func (RawAPI) ReplaceBlockPreservingEntity(dim int32, x int32, y int32, z int32, block string, flags int32) (bool, error)
```

调用 `replace_block_preserving_entity` 槽位。

替换已加载位置的方块并保留兼容的方块实体。不兼容时会在修改原方块前拒绝操作。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - block : `string`
    - flags : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`replace_block_preserving_entity`](../cpp/edit.md#replace_block_preserving_entity)

### `Raw.RegionHold` {#Raw.RegionHold}

```go
func (RawAPI) RegionHold(dimension int32, minX int32, minY int32, minZ int32, maxX int32, maxY int32, maxZ int32) (uint64, error)
```

调用 `region_hold` 槽位。

停住一块区域里的一切，直到调用 region_release、模组卸载或世界关闭：邻居更新、计划刻和随机刻、方块实体、红石、实体、从外面来的液体、活塞和爆炸，以及旁边的漏斗。还没执行的计划刻保持彼此的间隔，解除之后再依次执行。

玩家仍然可以在里面建造和破坏，命令、脚本和模组也可以写入，但都不会引发更新。拉杆可以拨动，解除时才生效。玩家和玩家骑乘的东西照常移动。两个角都包含在内，每边最多 1024 格。

返回这次冻结的编号。维度没准备好、两个角的大小颠倒、某一边太长，或者这个版本装不上所需的钩子时返回 0。只能在服务端线程调用。

- 参数：
    - dimension : `int32`
    - minX : `int32`
    - minY : `int32`
    - minZ : `int32`
    - maxX : `int32`
    - maxY : `int32`
    - maxZ : `int32`
- 返回值类型：`(uint64, error)`
- 对应槽位：[`region_hold`](../cpp/edit.md#region_hold)

### `Raw.RegionRelease` {#Raw.RegionRelease}

```go
func (RawAPI) RegionRelease(hold uint64) (bool, error)
```

调用 `region_release` 槽位。

解除一次冻结。会在接下来两刻中的某一刻生效，也就是和红石停住时同一拍的那一刻。编号不属于调用它的模组，或者正在解除时返回 false。线程安全。

- 参数：
    - hold : `uint64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`region_release`](../cpp/edit.md#region_release)

## 玩家 {#raw-player}

### `Raw.GetPlayerPosition` {#Raw.GetPlayerPosition}

```go
func (RawAPI) GetPlayerPosition(name string) (PlayerPos, error)
```

调用 `get_player_position` 槽位。

按名字查找一名已连接玩家的脚下位置和所在维度。用于根据玩家站的位置选取选区的角。只能在服务器线程调用。

- 参数：
    - name : `string`
- 返回值类型：`(PlayerPos, error)`
- 对应槽位：[`get_player_position`](../cpp/player.md#get_player_position)

### `Raw.ListPlayers` {#Raw.ListPlayers}

```go
func (RawAPI) ListPlayers() ([]string, error)
```

调用 `list_players` 槽位。

每个在线玩家一段 SNBT：`{name,xuid,uuid,dim,x,y,z}`。

- 返回值类型：`([]string, error)`
- 对应槽位：[`list_players`](../cpp/player.md#list_players)

### `Raw.PlayerResolve` {#Raw.PlayerResolve}

```go
func (RawAPI) PlayerResolve(sel PlayerSel) (ActorID, bool, error)
```

调用 `player_resolve` 槽位。

把玩家选择器解析成这名玩家的 `ActorUniqueID`，由此接到 `actor_*` 这组接口上。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(ActorID, bool, error)`
- 对应槽位：[`player_resolve`](../cpp/player.md#player_resolve)

### `Raw.PlayerSendMessage` {#Raw.PlayerSendMessage}

```go
func (RawAPI) PlayerSendMessage(sel PlayerSel, msg string) (bool, error)
```

调用 `player_send_message` 槽位。

- 参数：
    - sel : `PlayerSel`
    - msg : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_send_message`](../cpp/player.md#player_send_message)

### `Raw.PlayerDisconnect` {#Raw.PlayerDisconnect}

```go
func (RawAPI) PlayerDisconnect(sel PlayerSel, reason string) (bool, error)
```

调用 `player_disconnect` 槽位。

- 参数：
    - sel : `PlayerSel`
    - reason : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_disconnect`](../cpp/player.md#player_disconnect)

### `Raw.BroadcastMessage` {#Raw.BroadcastMessage}

```go
func (RawAPI) BroadcastMessage(msg string) error
```

调用 `broadcast_message` 槽位。

对每个在线玩家调用 `sendMessage`。

- 参数：
    - msg : `string`
- 返回值类型：`error`
- 对应槽位：[`broadcast_message`](../cpp/player.md#broadcast_message)

### `Raw.PlayerSetGamemode` {#Raw.PlayerSetGamemode}

```go
func (RawAPI) PlayerSetGamemode(sel PlayerSel, mode int32) (bool, error)
```

调用 `player_set_gamemode` 槽位。

0=生存，1=创造，2=冒险，6=旁观，原生调用（`Player::setPlayerGameType`）。

- 参数：
    - sel : `PlayerSel`
    - mode : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_gamemode`](../cpp/player.md#player_set_gamemode)

### `Raw.PlayerTeleport` {#Raw.PlayerTeleport}

```go
func (RawAPI) PlayerTeleport(sel PlayerSel, dim int32, x float64, y float64, z float64) (bool, error)
```

调用 `player_teleport` 槽位。

原生传送（`Actor::teleport`）。可以传送到自定义维度（id >= 3），但维度桥接必须产出 id 一致的引擎实例；对不上时调用失败，不会把玩家送进一个对不上的维度。

- 参数：
    - sel : `PlayerSel`
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_teleport`](../cpp/player.md#player_teleport)

### `Raw.PlayerGetNum` {#Raw.PlayerGetNum}

```go
func (RawAPI) PlayerGetNum(sel PlayerSel, prop int32) (float64, bool, error)
```

调用 `player_get_num` 槽位。

四个 `*_get_num` 槽位遵守同一个约定。返回值表示宿主有没有答案，`*out` 是答案；返回 false 时 `*out` 不会被改动。

- 参数：
    - sel : `PlayerSel`
    - prop : `int32`
- 返回值类型：`(float64, bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Raw.PlayerGetStr` {#Raw.PlayerGetStr}

```go
func (RawAPI) PlayerGetStr(sel PlayerSel, prop int32) ([]string, bool, error)
```

调用 `player_get_str` 槽位。

- 参数：
    - sel : `PlayerSel`
    - prop : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Raw.PlayerSetNum` {#Raw.PlayerSetNum}

```go
func (RawAPI) PlayerSetNum(sel PlayerSel, prop int32, v float64) (bool, error)
```

调用 `player_set_num` 槽位。

- 参数：
    - sel : `PlayerSel`
    - prop : `int32`
    - v : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Raw.PlayerSetAbility` {#Raw.PlayerSetAbility}

```go
func (RawAPI) PlayerSetAbility(sel PlayerSel, ability int32, value float64) (bool, error)
```

调用 `player_set_ability` 槽位。

把能力 `ability`（一个 AbilitiesIndex）设为 `value`：开关类能力写 0 或 1，FlySpeed 等数值类写数值。引擎的 LayeredAbilities::setAbility 会把玩家切到 Custom 权限等级，这个等级随能力层一起发给客户端，所以写完会把等级放回原来的值；改等级用 player_set_permission_level。玩家处在加载画面时（进服或换维度之后），引擎会在服务端挂一个只在服务端生效的 LoadingScreen 层，禁止建造、挖掘、门和开关、容器以及两种攻击；这时写这几位会先存下，等引擎撤掉这一层后生效，在那之前 player_can_use_ability 按这一层回答。专用服务器任何时候都可以写。客户端构建在玩家完成进入（Player::isPlayerInitialized）之前拒绝写入；模拟玩家不受限制。

- 参数：
    - sel : `PlayerSel`
    - ability : `int32`
    - value : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_ability`](../cpp/player.md#player_set_ability)

### `Raw.PlayerCanUseAbility` {#Raw.PlayerCanUseAbility}

```go
func (RawAPI) PlayerCanUseAbility(sel PlayerSel, ability int32) ([]string, bool, error)
```

调用 `player_can_use_ability` 槽位。

玩家可以使用能力 `ability`（一个 AbilitiesIndex）时写入 "1"，否则写入 "0"。Player::canUseAbility。

- 参数：
    - sel : `PlayerSel`
    - ability : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`player_can_use_ability`](../cpp/player.md#player_can_use_ability)

### `Raw.PlayerSetSelectedSlot` {#Raw.PlayerSetSelectedSlot}

```go
func (RawAPI) PlayerSetSelectedSlot(sel PlayerSel, slot int32) (bool, error)
```

调用 `player_set_selected_slot` 槽位。

选中快捷栏槽位 `slot`。Player::setSelectedSlot。

- 参数：
    - sel : `PlayerSel`
    - slot : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_selected_slot`](../cpp/player.md#player_set_selected_slot)

### `Raw.PlayerSwapInventorySlots` {#Raw.PlayerSwapInventorySlots}

```go
func (RawAPI) PlayerSwapInventorySlots(sel PlayerSel, from int32, to int32) (bool, error)
```

调用 `player_swap_inventory_slots` 槽位。

在服务器上交换主物品栏的槽位 `from` 和 `to`；刷新物品栏才会把内容发给玩家。

- 参数：
    - sel : `PlayerSel`
    - from : `int32`
    - to : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_swap_inventory_slots`](../cpp/player.md#player_swap_inventory_slots)

### `Raw.PlayerRequestInventorySwap` {#Raw.PlayerRequestInventorySwap}

```go
func (RawAPI) PlayerRequestInventorySwap(sel PlayerSel, from int32, to int32) (bool, error)
```

调用 `player_request_inventory_swap` 槽位。

在客户端宿主上，通过一次正常的物品栏事务，请求服务器交换本地玩家主物品栏的槽位 `from` 和 `to`。
 没有本地玩家，或 `sel` 是其他玩家时返回 false。

- 参数：
    - sel : `PlayerSel`
    - from : `int32`
    - to : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_request_inventory_swap`](../cpp/player.md#player_request_inventory_swap)

### `Raw.PlayerGiveItem` {#Raw.PlayerGiveItem}

```go
func (RawAPI) PlayerGiveItem(sel PlayerSel, itemSnbt string) (bool, error)
```

调用 `player_give_item` 槽位。

把物品 `item_snbt` 给玩家。先 ItemStack::fromTag，再 Player::addAndRefresh。

- 参数：
    - sel : `PlayerSel`
    - itemSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_give_item`](../cpp/player.md#player_give_item)

### `Raw.PlayerSetSpawnPoint` {#Raw.PlayerSetSpawnPoint}

```go
func (RawAPI) PlayerSetSpawnPoint(sel PlayerSel, dim int32, x int32, y int32, z int32) (bool, error)
```

调用 `player_set_spawn_point` 槽位。

把玩家的重生点设为维度 `dim`（任何已注册维度）中的 x, y, z。Player::setRespawnPosition。

- 参数：
    - sel : `PlayerSel`
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_spawn_point`](../cpp/player.md#player_set_spawn_point)

### `Raw.PlayerClearSpawnPoint` {#Raw.PlayerClearSpawnPoint}

```go
func (RawAPI) PlayerClearSpawnPoint(sel PlayerSel) (bool, error)
```

调用 `player_clear_spawn_point` 槽位。

清除玩家自己的重生点（床、重生锚或命令设置的），改用世界的出生点。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_clear_spawn_point`](../cpp/player.md#player_clear_spawn_point)

### `Raw.PlayerSetPersonalSpawn` {#Raw.PlayerSetPersonalSpawn}

```go
func (RawAPI) PlayerSetPersonalSpawn(sel PlayerSel, spawnSnbt string) (bool, error)
```

调用 `player_set_personal_spawn` 槽位。

从 `spawn_snbt` 恢复精确的个人重生点，格式为 PIER_PSTR_PERSONAL_SPAWN 读出的 `{dim,x,y,z,bx,by,bz}`。

- 参数：
    - sel : `PlayerSel`
    - spawnSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_personal_spawn`](../cpp/player.md#player_set_personal_spawn)

### `Raw.PlayerInventoryQuiescent` {#Raw.PlayerInventoryQuiescent}

```go
func (RawAPI) PlayerInventoryQuiescent(sel PlayerSel) (bool, error)
```

调用 `player_inventory_quiescent` 槽位。

玩家没有打开外部容器、临时 UI 槽位（例如光标）里也没有物品时为 true。不做任何改动。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_inventory_quiescent`](../cpp/player.md#player_inventory_quiescent)

### `Raw.PlayerCheckpointStable` {#Raw.PlayerCheckpointStable}

```go
func (RawAPI) PlayerCheckpointStable(sel PlayerSel) (bool, error)
```

调用 `player_checkpoint_stable` 槽位。

引擎没有因为维度转移而暂缓保存这名玩家时为 true。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_checkpoint_stable`](../cpp/player.md#player_checkpoint_stable)

### `Raw.PlayerCheckpointReady` {#Raw.PlayerCheckpointReady}

```go
func (RawAPI) PlayerCheckpointReady(sel PlayerSel) (bool, error)
```

调用 `player_checkpoint_ready` 槽位。

player_checkpoint 现在能为这名玩家执行时为 true：已认证的玩家，且服务器的关卡存储已打开。
 不做任何改动。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_checkpoint_ready`](../cpp/player.md#player_checkpoint_ready)

### `Raw.PlayerCheckpoint` {#Raw.PlayerCheckpoint}

```go
func (RawAPI) PlayerCheckpoint(sel PlayerSel, tag string) (bool, error)
```

调用 `player_checkpoint` 槽位。

保存这名在线玩家，并确认保存的记录带有实体标签 `tag`。只能在服务器线程调用。

- 参数：
    - sel : `PlayerSel`
    - tag : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_checkpoint`](../cpp/player.md#player_checkpoint)

### `Raw.PlayerClearTitle` {#Raw.PlayerClearTitle}

```go
func (RawAPI) PlayerClearTitle(sel PlayerSel) (bool, error)
```

调用 `player_clear_title` 槽位。

用 SetTitlePacket 清除玩家屏幕上的标题。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_clear_title`](../cpp/player.md#player_clear_title)

### `Raw.PlayerSetTitle` {#Raw.PlayerSetTitle}

```go
func (RawAPI) PlayerSetTitle(sel PlayerSel, text string, slot int32) (bool, error)
```

调用 `player_set_title` 槽位。

在标题槽位 `slot` 显示 `text`：0 标题，1 副标题，2 动作栏。文本原样放进 SetTitlePacket。

- 参数：
    - sel : `PlayerSel`
    - text : `string`
    - slot : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_title`](../cpp/player.md#player_set_title)

### `Raw.PlayerAddExperience` {#Raw.PlayerAddExperience}

```go
func (RawAPI) PlayerAddExperience(sel PlayerSel, xp int32) (bool, error)
```

调用 `player_add_experience` 槽位。

增加 `xp` 点经验。Player::addExperience。

- 参数：
    - sel : `PlayerSel`
    - xp : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_add_experience`](../cpp/player.md#player_add_experience)

### `Raw.PlayerAddLevels` {#Raw.PlayerAddLevels}

```go
func (RawAPI) PlayerAddLevels(sel PlayerSel, levels int32) (bool, error)
```

调用 `player_add_levels` 槽位。

增加 `levels` 级经验等级；负数则扣除。Player::addLevels。

- 参数：
    - sel : `PlayerSel`
    - levels : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_add_levels`](../cpp/player.md#player_add_levels)

### `Raw.PlayerStartRiding` {#Raw.PlayerStartRiding}

```go
func (RawAPI) PlayerStartRiding(sel PlayerSel, vehicle ActorID) (bool, error)
```

调用 `player_start_riding` 槽位。

让玩家骑上实体 `vehicle`。Player::startRiding。

- 参数：
    - sel : `PlayerSel`
    - vehicle : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_start_riding`](../cpp/player.md#player_start_riding)

### `Raw.PlayerStopRiding` {#Raw.PlayerStopRiding}

```go
func (RawAPI) PlayerStopRiding(sel PlayerSel) (bool, error)
```

调用 `player_stop_riding` 槽位。

让玩家下坐骑。Player::stopRiding。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_stop_riding`](../cpp/player.md#player_stop_riding)

### `Raw.PlayerAttack` {#Raw.PlayerAttack}

```go
func (RawAPI) PlayerAttack(sel PlayerSel, target ActorID) (bool, error)
```

调用 `player_attack` 槽位。

让玩家攻击实体 `target`。Player::attack。

- 参数：
    - sel : `PlayerSel`
    - target : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_attack`](../cpp/player.md#player_attack)

### `Raw.PlayerDrop` {#Raw.PlayerDrop}

```go
func (RawAPI) PlayerDrop(sel PlayerSel, itemSnbt string, randomly bool) (bool, error)
```

调用 `player_drop` 槽位。

让玩家丢出物品 `item_snbt`，`randomly` 时朝随机方向抛出。Player::drop。

- 参数：
    - sel : `PlayerSel`
    - itemSnbt : `string`
    - randomly : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_drop`](../cpp/player.md#player_drop)

### `Raw.PlayerInteract` {#Raw.PlayerInteract}

```go
func (RawAPI) PlayerInteract(sel PlayerSel, target ActorID) (bool, error)
```

调用 `player_interact` 槽位。

让玩家与实体 `target` 交互，相当于右键。Player::interact。

- 参数：
    - sel : `PlayerSel`
    - target : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_interact`](../cpp/player.md#player_interact)

### `Raw.PlayerStartUsingItem` {#Raw.PlayerStartUsingItem}

```go
func (RawAPI) PlayerStartUsingItem(sel PlayerSel, itemSnbt string, duration int32) (bool, error)
```

调用 `player_start_using_item` 槽位。

开始使用物品 `item_snbt`，持续 `duration` tick。Player::startUsingItem。

- 参数：
    - sel : `PlayerSel`
    - itemSnbt : `string`
    - duration : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_start_using_item`](../cpp/player.md#player_start_using_item)

### `Raw.PlayerStopUsingItem` {#Raw.PlayerStopUsingItem}

```go
func (RawAPI) PlayerStopUsingItem(sel PlayerSel) (bool, error)
```

调用 `player_stop_using_item` 槽位。

停止使用正在使用的物品。Player::stopUsingItem。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_stop_using_item`](../cpp/player.md#player_stop_using_item)

### `Raw.PlayerSetChunkRadius` {#Raw.PlayerSetChunkRadius}

```go
func (RawAPI) PlayerSetChunkRadius(sel PlayerSel, radius int32) (bool, error)
```

调用 `player_set_chunk_radius` 槽位。

把玩家的区块视距设为 `radius`。Player::setChunkRadius。

- 参数：
    - sel : `PlayerSel`
    - radius : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_chunk_radius`](../cpp/player.md#player_set_chunk_radius)

### `Raw.PlayerSetEnchantmentSeed` {#Raw.PlayerSetEnchantmentSeed}

```go
func (RawAPI) PlayerSetEnchantmentSeed(sel PlayerSel, seed int32) (bool, error)
```

调用 `player_set_enchantment_seed` 槽位。

设置玩家附魔台选项的种子。Player::setEnchantmentSeed。

- 参数：
    - sel : `PlayerSel`
    - seed : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_enchantment_seed`](../cpp/player.md#player_set_enchantment_seed)

### `Raw.PlayerRegisterTrackedBoss` {#Raw.PlayerRegisterTrackedBoss}

```go
func (RawAPI) PlayerRegisterTrackedBoss(sel PlayerSel, boss ActorID) (bool, error)
```

调用 `player_register_tracked_boss` 槽位。

向玩家显示实体 `boss` 的 Boss 血条。Player::registerTrackedBoss。

- 参数：
    - sel : `PlayerSel`
    - boss : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_register_tracked_boss`](../cpp/player.md#player_register_tracked_boss)

### `Raw.PlayerUnregisterTrackedBoss` {#Raw.PlayerUnregisterTrackedBoss}

```go
func (RawAPI) PlayerUnregisterTrackedBoss(sel PlayerSel, boss ActorID) (bool, error)
```

调用 `player_unregister_tracked_boss` 槽位。

对玩家隐藏实体 `boss` 的 Boss 血条。Player::unRegisterTrackedBoss。

- 参数：
    - sel : `PlayerSel`
    - boss : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_unregister_tracked_boss`](../cpp/player.md#player_unregister_tracked_boss)

### `Raw.PlayerPlayEmote` {#Raw.PlayerPlayEmote}

```go
func (RawAPI) PlayerPlayEmote(sel PlayerSel, pieceId string) (bool, error)
```

调用 `player_play_emote` 槽位。

播放部件 id 为 `piece_id` 的表情。Player::playEmote。

- 参数：
    - sel : `PlayerSel`
    - pieceId : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_play_emote`](../cpp/player.md#player_play_emote)

### `Raw.PlayerResendAllChunks` {#Raw.PlayerResendAllChunks}

```go
func (RawAPI) PlayerResendAllChunks(sel PlayerSel) (bool, error)
```

调用 `player_resend_all_chunks` 槽位。

把玩家周围的所有区块重新发送一遍。Player::resendAllChunks。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_resend_all_chunks`](../cpp/player.md#player_resend_all_chunks)

### `Raw.PlayerOpenInventory` {#Raw.PlayerOpenInventory}

```go
func (RawAPI) PlayerOpenInventory(sel PlayerSel) (bool, error)
```

调用 `player_open_inventory` 槽位。

打开玩家的物品栏界面。Player::openInventory。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_open_inventory`](../cpp/player.md#player_open_inventory)

### `Raw.PlayerSidebarSet` {#Raw.PlayerSidebarSet}

```go
func (RawAPI) PlayerSidebarSet(sel PlayerSel, spec string) (bool, error)
```

调用 `player_sidebar_set` 槽位。

只向这名玩家显示一个侧边栏。`spec` 依次是计分项名、标题，然后每行一条，用换行分隔。

- 参数：
    - sel : `PlayerSel`
    - spec : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_sidebar_set`](../cpp/player.md#player_sidebar_set)

### `Raw.PlayerSidebarClear` {#Raw.PlayerSidebarClear}

```go
func (RawAPI) PlayerSidebarClear(sel PlayerSel, objective string) (bool, error)
```

调用 `player_sidebar_clear` 槽位。

移除 player_sidebar_set 向这名玩家显示的侧边栏计分项 `objective`。

- 参数：
    - sel : `PlayerSel`
    - objective : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_sidebar_clear`](../cpp/player.md#player_sidebar_clear)

### `Raw.PlayerStopSleeping` {#Raw.PlayerStopSleeping}

```go
func (RawAPI) PlayerStopSleeping(sel PlayerSel, forceful bool) (bool, error)
```

调用 `player_stop_sleeping` 槽位。

叫醒玩家，`forceful` 时强制叫醒；玩家没在睡觉时返回 false。Player::stopSleepInBed。

- 参数：
    - sel : `PlayerSel`
    - forceful : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_stop_sleeping`](../cpp/player.md#player_stop_sleeping)

### `Raw.PlayerCauseExhaustion` {#Raw.PlayerCauseExhaustion}

```go
func (RawAPI) PlayerCauseExhaustion(sel PlayerSel, amount float64) (bool, error)
```

调用 `player_cause_exhaustion` 槽位。

增加 `amount` 点饥饿消耗，`amount` 为正数。Player::causeFoodExhaustion。

- 参数：
    - sel : `PlayerSel`
    - amount : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_cause_exhaustion`](../cpp/player.md#player_cause_exhaustion)

### `Raw.PlayerSyncAbilities` {#Raw.PlayerSyncAbilities}

```go
func (RawAPI) PlayerSyncAbilities(sel PlayerSel) (bool, error)
```

调用 `player_sync_abilities` 槽位。

向此玩家同步当前的能力层和权限。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_sync_abilities`](../cpp/player.md#player_sync_abilities)

### `Raw.PlayerEat` {#Raw.PlayerEat}

```go
func (RawAPI) PlayerEat(sel PlayerSel, itemSnbt string) (bool, error)
```

调用 `player_eat` 槽位。

让玩家获得物品 `item_snbt` 的食物值。Player::eat。

- 参数：
    - sel : `PlayerSel`
    - itemSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_eat`](../cpp/player.md#player_eat)

### `Raw.PlayerSetPermissionLevel` {#Raw.PlayerSetPermissionLevel}

```go
func (RawAPI) PlayerSetPermissionLevel(sel PlayerSel, level int32) (bool, error)
```

调用 `player_set_permission_level` 槽位。

设置权限等级：0 Visitor、1 Member、2 Operator、3 Custom。先 LayeredAbilities::setPlayerPermissions，再发一个 UpdateAbilitiesPacket；PIER_PPROP_PERMISSION_LEVEL 读取它。客户端构建在玩家完成进入之前拒绝，和 player_set_ability 一样。

- 参数：
    - sel : `PlayerSel`
    - level : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_permission_level`](../cpp/player.md#player_set_permission_level)

### `Raw.PlayerSendMessageTyped` {#Raw.PlayerSendMessageTyped}

```go
func (RawAPI) PlayerSendMessageTyped(sel PlayerSel, msg string, typeArg int32) (bool, error)
```

调用 `player_send_message_typed` 槽位。

给一名玩家发送指定 `TextPacketType` 的消息（追加的槽位，受 `struct_size` 约束）。`type` 是 `TextPacketType` 的值：0 Raw · 1 Chat · 2 Translate · 3 Popup · 4 JukeboxPopup · 5 Tip · 6 SystemMessage · 7 Whisper · 8 Announcement · 9 TextObjectWhisper · 10 TextObject · 11 TextObjectAnnouncement。超出范围时按 Raw 处理。消息体只有一个字符串（和 LSE 的 tell 一样）：需要作者或参数的类型（Chat、Whisper、Translate）收到的是纯文本。普通的 `player_send_message` 仍然是发 Raw 或 Chat 消息的便捷路径。

- 参数：
    - sel : `PlayerSel`
    - msg : `string`
    - typeArg : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_send_message_typed`](../cpp/player.md#player_send_message_typed)

### `Raw.PlayerGetCarriedItem` {#Raw.PlayerGetCarriedItem}

```go
func (RawAPI) PlayerGetCarriedItem(sel PlayerSel) ([]string, bool, error)
```

调用 `player_get_carried_item` 槽位。

玩家：装备、冷却、网络（专用函数）

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`player_get_carried_item`](../cpp/player.md#player_get_carried_item)

### `Raw.PlayerGetItem` {#Raw.PlayerGetItem}

```go
func (RawAPI) PlayerGetItem(sel PlayerSel, slot int32) ([]string, bool, error)
```

调用 `player_get_item` 槽位。

- 参数：
    - sel : `PlayerSel`
    - slot : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`player_get_item`](../cpp/player.md#player_get_item)

### `Raw.PlayerSetItem` {#Raw.PlayerSetItem}

```go
func (RawAPI) PlayerSetItem(sel PlayerSel, slot int32, itemSnbt string) (bool, error)
```

调用 `player_set_item` 槽位。

- 参数：
    - sel : `PlayerSel`
    - slot : `int32`
    - itemSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_item`](../cpp/player.md#player_set_item)

### `Raw.PlayerGetEquipment` {#Raw.PlayerGetEquipment}

```go
func (RawAPI) PlayerGetEquipment(sel PlayerSel) ([]string, bool, error)
```

调用 `player_get_equipment` 槽位。

全部装备，以 SNBT `[{slot, item_snbt},…]` 给出。`slot`：0 为主手，1 为副手，2 到 5 为盔甲。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`player_get_equipment`](../cpp/player.md#player_get_equipment)

### `Raw.PlayerGetCooldown` {#Raw.PlayerGetCooldown}

```go
func (RawAPI) PlayerGetCooldown(sel PlayerSel, itemName string) (int32, error)
```

调用 `player_get_cooldown` 槽位。

一个物品的冷却还剩多少刻（不在冷却中或者玩家不在线时为 -1）。

- 参数：
    - sel : `PlayerSel`
    - itemName : `string`
- 返回值类型：`(int32, error)`
- 对应槽位：[`player_get_cooldown`](../cpp/player.md#player_get_cooldown)

### `Raw.PlayerStartCooldown` {#Raw.PlayerStartCooldown}

```go
func (RawAPI) PlayerStartCooldown(sel PlayerSel, itemName string, ticks int32) (bool, error)
```

调用 `player_start_cooldown` 槽位。

- 参数：
    - sel : `PlayerSel`
    - itemName : `string`
    - ticks : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_start_cooldown`](../cpp/player.md#player_start_cooldown)

### `Raw.PlayerGetNetworkStatus` {#Raw.PlayerGetNetworkStatus}

```go
func (RawAPI) PlayerGetNetworkStatus(sel PlayerSel) ([]string, bool, error)
```

调用 `player_get_network_status` 槽位。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`player_get_network_status`](../cpp/player.md#player_get_network_status)

### `Raw.PlayerSendTitle` {#Raw.PlayerSendTitle}

```go
func (RawAPI) PlayerSendTitle(sel PlayerSel, typeArg int32, text string, fadeInTicks int32, stayTicks int32, fadeOutTicks int32) (bool, error)
```

调用 `player_send_title` 槽位。

标题

旧版玩家标题通过控制台命令 `title "<name>" title <text>` 送到客户端的。这样做有三个问题，三个都会真的发生：

- 文本不加引号就拼进命令行，名叫 `He said "hi"` 的地皮会把命令截断；
- `title` 的文本参数类型是 `message`，会展开选择器，名叫 `@e` 的地皮就成了一次命令注入；
- `/title` 没法在同一次调用里设置淡入和停留时间，计时用的是客户端上一次存下的值。

这个槽位改为构造一个真正的 `SetTitlePacket`。没有任何线上格式跨过 FFI（数据包在这一侧逐个字段构造），所以它和 `spawn_particle_for` 一样，协议升级以后照样能用。

- 参数：
    - sel : `PlayerSel`
    - typeArg : `int32`
    - text : `string`
    - fadeInTicks : `int32`
    - stayTicks : `int32`
    - fadeOutTicks : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_send_title`](../cpp/player.md#player_send_title)

### `Raw.PlayerConnId` {#Raw.PlayerConnId}

```go
func (RawAPI) PlayerConnId(who PlayerSel) (uint64, error)
```

调用 `player_conn_id` 槽位。

这名玩家的连接 id，和数据包拦截器在数据包上下文里看到的是同一个数。

- 参数：
    - who : `PlayerSel`
- 返回值类型：`(uint64, error)`
- 对应槽位：[`player_conn_id`](../cpp/player.md#player_conn_id)

### `Raw.PlayerSendTimeScale` {#Raw.PlayerSendTimeScale}

```go
func (RawAPI) PlayerSendTimeScale(player PlayerSel, scale float32) (bool, error)
```

调用 `player_send_time_scale` 槽位。

向选中玩家发送一次 SimTimeScale 世界事件，不改变服务器计时器或玩家能力。

- 参数：
    - player : `PlayerSel`
    - scale : `float32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_send_time_scale`](../cpp/player.md#player_send_time_scale)

### `Raw.PlayerViewMode` {#Raw.PlayerViewMode}

```go
func (RawAPI) PlayerViewMode(player PlayerSel, mode int32) (bool, error)
```

调用 `player_view_mode` 槽位。

仅改变客户端显示的游戏模式。传入 -1 恢复服务端模式并重新同步玩家能力。

- 参数：
    - player : `PlayerSel`
    - mode : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_view_mode`](../cpp/player.md#player_view_mode)

### `Raw.PlayerCreateReplica` {#Raw.PlayerCreateReplica}

```go
func (RawAPI) PlayerCreateReplica(viewer PlayerSel, source PlayerSel) (uint64, error)
```

调用 `player_create_replica` 槽位。

向观察者显示仅存在于其客户端的玩家替身。替身使用新的身份标识，并带有来源玩家的外观和皮肤。返回归模组所有的句柄，失败返回零。

- 参数：
    - viewer : `PlayerSel`
    - source : `PlayerSel`
- 返回值类型：`(uint64, error)`
- 对应槽位：[`player_create_replica`](../cpp/player.md#player_create_replica)

### `Raw.PlayerRemoveReplica` {#Raw.PlayerRemoveReplica}

```go
func (RawAPI) PlayerRemoveReplica(id uint64) (bool, error)
```

调用 `player_remove_replica` 槽位。

移除由当前模组创建的替身。观察者离线时也会释放其句柄。

- 参数：
    - id : `uint64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_remove_replica`](../cpp/player.md#player_remove_replica)

### `Raw.PlayerShowBlock` {#Raw.PlayerShowBlock}

```go
func (RawAPI) PlayerShowBlock(sel PlayerSel, x int32, y int32, z int32, block string) (bool, error)
```

调用 `player_show_block` 槽位。

只对这个玩家，在他所在维度的 x y z 处显示方块 `block`（如 "minecraft:barrier" 这样的 id）；世界本身和其他玩家
 看到的仍是真实方块。`block` 为空时重新显示真实方块。客户端会一直显示收到的方块，直到那个方块变化或所在区块
 被重新发送，所以挪动显示位置的调用方要把旧位置恢复回来。玩家不在线、id 未知、或本版本构造的数据包格式不同时
 返回 false。仅限服务器线程。

- 参数：
    - sel : `PlayerSel`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - block : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_show_block`](../cpp/player.md#player_show_block)

### `Raw.PlayerSetInputLock` {#Raw.PlayerSetInputLock}

```go
func (RawAPI) PlayerSetInputLock(sel PlayerSel, input int32, locked bool) (bool, error)
```

调用 `player_set_input_lock` 槽位。

锁住或放开玩家自己的一组输入（PIER_INPUT_* 的值），效果与 /inputpermission 相同。锁由服务器保管，并告知客户端。两组输入都包含的动作，要等两组都放开才会放开。用 PIER_PPROP_INPUT_LOCKS 读取哪些被锁住。玩家不在线或者分组未知时返回 false。只能在服务器线程调用。

- 参数：
    - sel : `PlayerSel`
    - input : `int32`
    - locked : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`player_set_input_lock`](../cpp/player.md#player_set_input_lock)

## 实体 {#raw-entity}

### `Raw.ActorSnapshot` {#Raw.ActorSnapshot}

```go
func (RawAPI) ActorSnapshot(id ActorID) ([]string, bool, error)
```

调用 `actor_snapshot` 槽位。

完整的 `Actor::save` NBT，以 SNBT 给出。

- 参数：
    - id : `ActorID`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_snapshot`](../cpp/entity.md#actor_snapshot)

### `Raw.ActorGetNum` {#Raw.ActorGetNum}

```go
func (RawAPI) ActorGetNum(id ActorID, prop int32) (float64, bool, error)
```

调用 `actor_get_num` 槽位。

- 参数：
    - id : `ActorID`
    - prop : `int32`
- 返回值类型：`(float64, bool, error)`
- 对应槽位：[`actor_get_num`](../cpp/entity.md#actor_get_num)

### `Raw.ActorGetStr` {#Raw.ActorGetStr}

```go
func (RawAPI) ActorGetStr(id ActorID, prop int32) ([]string, bool, error)
```

调用 `actor_get_str` 槽位。

- 参数：
    - id : `ActorID`
    - prop : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_get_str`](../cpp/entity.md#actor_get_str)

### `Raw.ActorKill` {#Raw.ActorKill}

```go
func (RawAPI) ActorKill(id ActorID) (bool, error)
```

调用 `actor_kill` 槽位。

杀死实体。Actor::kill。

- 参数：
    - id : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_kill`](../cpp/entity.md#actor_kill)

### `Raw.ActorDespawn` {#Raw.ActorDespawn}

```go
func (RawAPI) ActorDespawn(id ActorID) (bool, error)
```

调用 `actor_despawn` 槽位。

移除实体而不杀死它，所以不会掉落任何东西。Actor::despawn。

- 参数：
    - id : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_despawn`](../cpp/entity.md#actor_despawn)

### `Raw.ActorHeal` {#Raw.ActorHeal}

```go
func (RawAPI) ActorHeal(id ActorID, amount int32) (bool, error)
```

调用 `actor_heal` 槽位。

为实体恢复 `amount` 点生命。Actor::heal。

- 参数：
    - id : `ActorID`
    - amount : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_heal`](../cpp/entity.md#actor_heal)

### `Raw.ActorSetOnFire` {#Raw.ActorSetOnFire}

```go
func (RawAPI) ActorSetOnFire(id ActorID, seconds int32) (bool, error)
```

调用 `actor_set_on_fire` 槽位。

让实体着火 `seconds` 秒。Actor::setOnFire。

- 参数：
    - id : `ActorID`
    - seconds : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_on_fire`](../cpp/entity.md#actor_set_on_fire)

### `Raw.ActorTeleport` {#Raw.ActorTeleport}

```go
func (RawAPI) ActorTeleport(id ActorID, dim int32, x float64, y float64, z float64) (bool, error)
```

调用 `actor_teleport` 槽位。

把实体移到维度 `dim`（任何已注册维度）中的 x, y, z。Actor::teleport。

- 参数：
    - id : `ActorID`
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_teleport`](../cpp/entity.md#actor_teleport)

### `Raw.ActorSetNameTag` {#Raw.ActorSetNameTag}

```go
func (RawAPI) ActorSetNameTag(id ActorID, name string) (bool, error)
```

调用 `actor_set_name_tag` 槽位。

把实体的名牌设为 `name`。Actor::setNameTag。

- 参数：
    - id : `ActorID`
    - name : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_name_tag`](../cpp/entity.md#actor_set_name_tag)

### `Raw.ActorAddTag` {#Raw.ActorAddTag}

```go
func (RawAPI) ActorAddTag(id ActorID, tag string) ([]string, bool, error)
```

调用 `actor_add_tag` 槽位。

添加标签 `tag`；标签集合有变化时写入 "1"，否则写入 "0"。Actor::addTag。

- 参数：
    - id : `ActorID`
    - tag : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_add_tag`](../cpp/entity.md#actor_add_tag)

### `Raw.ActorRemoveTag` {#Raw.ActorRemoveTag}

```go
func (RawAPI) ActorRemoveTag(id ActorID, tag string) ([]string, bool, error)
```

调用 `actor_remove_tag` 槽位。

移除标签 `tag`；标签集合有变化时写入 "1"，否则写入 "0"。Actor::removeTag。

- 参数：
    - id : `ActorID`
    - tag : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_remove_tag`](../cpp/entity.md#actor_remove_tag)

### `Raw.ActorHasTag` {#Raw.ActorHasTag}

```go
func (RawAPI) ActorHasTag(id ActorID, tag string) ([]string, bool, error)
```

调用 `actor_has_tag` 槽位。

实体带有标签 `tag` 时写入 "1"，否则写入 "0"。Actor::hasTag。

- 参数：
    - id : `ActorID`
    - tag : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_has_tag`](../cpp/entity.md#actor_has_tag)

### `Raw.ActorAddEffect` {#Raw.ActorAddEffect}

```go
func (RawAPI) ActorAddEffect(id ActorID, effect string, ticks int32, amplifier int32, visible bool) (bool, error)
```

调用 `actor_add_effect` 槽位。

给实体施加名为 `effect` 的效果，持续 `ticks` tick，等级为 `amplifier`，`visible` 时显示粒子。
 先 MobEffect::getByName，再 Actor::addEffect。

- 参数：
    - id : `ActorID`
    - effect : `string`
    - ticks : `int32`
    - amplifier : `int32`
    - visible : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_add_effect`](../cpp/entity.md#actor_add_effect)

### `Raw.ActorRemoveEffect` {#Raw.ActorRemoveEffect}

```go
func (RawAPI) ActorRemoveEffect(id ActorID, effect string) (bool, error)
```

调用 `actor_remove_effect` 槽位。

移除名为 `effect` 的效果。Actor::removeEffect。

- 参数：
    - id : `ActorID`
    - effect : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_remove_effect`](../cpp/entity.md#actor_remove_effect)

### `Raw.ActorClearEffects` {#Raw.ActorClearEffects}

```go
func (RawAPI) ActorClearEffects(id ActorID) (bool, error)
```

调用 `actor_clear_effects` 槽位。

移除所有效果。Actor::removeAllEffects。

- 参数：
    - id : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_clear_effects`](../cpp/entity.md#actor_clear_effects)

### `Raw.ActorHurt` {#Raw.ActorHurt}

```go
func (RawAPI) ActorHurt(id ActorID, damage float32) (bool, error)
```

调用 `actor_hurt` 槽位。

以通用伤害来源对实体造成 `damage` 点伤害。Actor::hurt。

- 参数：
    - id : `ActorID`
    - damage : `float32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_hurt`](../cpp/entity.md#actor_hurt)

### `Raw.ActorAttributeGet` {#Raw.ActorAttributeGet}

```go
func (RawAPI) ActorAttributeGet(id ActorID, name string) ([]string, bool, error)
```

调用 `actor_attribute_get` 槽位。

写入名为 `name` 的属性（例如 "minecraft:health"）的当前值。

- 参数：
    - id : `ActorID`
    - name : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_attribute_get`](../cpp/entity.md#actor_attribute_get)

### `Raw.ActorAttributeInfo` {#Raw.ActorAttributeInfo}

```go
func (RawAPI) ActorAttributeInfo(id ActorID, name string) ([]string, bool, error)
```

调用 `actor_attribute_info` 槽位。

把名为 `name` 的属性写成 JSON `{current, min, max, default}`。

- 参数：
    - id : `ActorID`
    - name : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_attribute_info`](../cpp/entity.md#actor_attribute_info)

### `Raw.ActorSetVariant` {#Raw.ActorSetVariant}

```go
func (RawAPI) ActorSetVariant(id ActorID, variant float64) (bool, error)
```

调用 `actor_set_variant` 槽位。

设置实体的变种。Actor::setVariant。

- 参数：
    - id : `ActorID`
    - variant : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_variant`](../cpp/entity.md#actor_set_variant)

### `Raw.ActorSetMarkVariant` {#Raw.ActorSetMarkVariant}

```go
func (RawAPI) ActorSetMarkVariant(id ActorID, variant float64) (bool, error)
```

调用 `actor_set_mark_variant` 槽位。

设置实体的标记变种。Actor::setMarkVariant。

- 参数：
    - id : `ActorID`
    - variant : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_mark_variant`](../cpp/entity.md#actor_set_mark_variant)

### `Raw.ActorSetPersistent` {#Raw.ActorSetPersistent}

```go
func (RawAPI) ActorSetPersistent(id ActorID) (bool, error)
```

调用 `actor_set_persistent` 槽位。

让实体不会自然消失。Actor::setPersistent。

- 参数：
    - id : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_persistent`](../cpp/entity.md#actor_set_persistent)

### `Raw.ActorSetLeashHolder` {#Raw.ActorSetLeashHolder}

```go
func (RawAPI) ActorSetLeashHolder(id ActorID, holder ActorID) (bool, error)
```

调用 `actor_set_leash_holder` 槽位。

用拴绳把实体拴到实体 `holder` 上。Actor::setLeashHolder。

- 参数：
    - id : `ActorID`
    - holder : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_leash_holder`](../cpp/entity.md#actor_set_leash_holder)

### `Raw.ActorSetInvisible` {#Raw.ActorSetInvisible}

```go
func (RawAPI) ActorSetInvisible(id ActorID, value bool) (bool, error)
```

调用 `actor_set_invisible` 槽位。

让实体隐身，或恢复可见。Actor::setInvisible。

- 参数：
    - id : `ActorID`
    - value : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_invisible`](../cpp/entity.md#actor_set_invisible)

### `Raw.ActorSetSneaking` {#Raw.ActorSetSneaking}

```go
func (RawAPI) ActorSetSneaking(id ActorID, value bool) (bool, error)
```

调用 `actor_set_sneaking` 槽位。

让实体潜行，或站起。Actor::setSneaking。

- 参数：
    - id : `ActorID`
    - value : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_sneaking`](../cpp/entity.md#actor_set_sneaking)

### `Raw.ActorSetNameTagVisible` {#Raw.ActorSetNameTagVisible}

```go
func (RawAPI) ActorSetNameTagVisible(id ActorID, value bool) (bool, error)
```

调用 `actor_set_name_tag_visible` 槽位。

显示或隐藏实体的名牌。Actor::setNameTagVisible。

- 参数：
    - id : `ActorID`
    - value : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_name_tag_visible`](../cpp/entity.md#actor_set_name_tag_visible)

### `Raw.ActorSetTarget` {#Raw.ActorSetTarget}

```go
func (RawAPI) ActorSetTarget(id ActorID, target ActorID) (bool, error)
```

调用 `actor_set_target` 槽位。

把实体的目标设为实体 `target`。Actor::setTarget。

- 参数：
    - id : `ActorID`
    - target : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_target`](../cpp/entity.md#actor_set_target)

### `Raw.ActorSetOwner` {#Raw.ActorSetOwner}

```go
func (RawAPI) ActorSetOwner(id ActorID, owner ActorID) (bool, error)
```

调用 `actor_set_owner` 槽位。

把实体的主人设为实体 `owner`。Actor::setOwner。

- 参数：
    - id : `ActorID`
    - owner : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_owner`](../cpp/entity.md#actor_set_owner)

### `Raw.ActorBurn` {#Raw.ActorBurn}

```go
func (RawAPI) ActorBurn(id ActorID, damage int32) (bool, error)
```

调用 `actor_burn` 槽位。

造成 `damage` 点火焰伤害。Actor::burn。

- 参数：
    - id : `ActorID`
    - damage : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_burn`](../cpp/entity.md#actor_burn)

### `Raw.ActorStopFire` {#Raw.ActorStopFire}

```go
func (RawAPI) ActorStopFire(id ActorID) (bool, error)
```

调用 `actor_stop_fire` 槽位。

扑灭实体身上的火。Actor::extinguishFire。

- 参数：
    - id : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_stop_fire`](../cpp/entity.md#actor_stop_fire)

### `Raw.ActorSetVelocity` {#Raw.ActorSetVelocity}

```go
func (RawAPI) ActorSetVelocity(id ActorID, x float32, y float32, z float32) (bool, error)
```

调用 `actor_set_velocity` 槽位。

把速度设为 x, y, z（每 tick 的方块数）。Actor::setVelocity。

- 参数：
    - id : `ActorID`
    - x : `float32`
    - y : `float32`
    - z : `float32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_velocity`](../cpp/entity.md#actor_set_velocity)

### `Raw.ActorApplyImpulse` {#Raw.ActorApplyImpulse}

```go
func (RawAPI) ActorApplyImpulse(id ActorID, x float32, y float32, z float32) (bool, error)
```

调用 `actor_apply_impulse` 槽位。

把冲量 x, y, z 加到速度上。Actor::applyImpulse。

- 参数：
    - id : `ActorID`
    - x : `float32`
    - y : `float32`
    - z : `float32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_apply_impulse`](../cpp/entity.md#actor_apply_impulse)

### `Raw.ActorSetScoreTag` {#Raw.ActorSetScoreTag}

```go
func (RawAPI) ActorSetScoreTag(id ActorID, text string) (bool, error)
```

调用 `actor_set_score_tag` 槽位。

设置显示在实体名字下方的文本；实体没有分数标签时返回 false。

- 参数：
    - id : `ActorID`
    - text : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_score_tag`](../cpp/entity.md#actor_set_score_tag)

### `Raw.ActorSetSkinId` {#Raw.ActorSetSkinId}

```go
func (RawAPI) ActorSetSkinId(id ActorID, skin int32) (bool, error)
```

调用 `actor_set_skin_id` 槽位。

设置实体的皮肤 id。Actor::setSkinID。

- 参数：
    - id : `ActorID`
    - skin : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_skin_id`](../cpp/entity.md#actor_set_skin_id)

### `Raw.ActorSetStrength` {#Raw.ActorSetStrength}

```go
func (RawAPI) ActorSetStrength(id ActorID, strength int32) (bool, error)
```

调用 `actor_set_strength` 槽位。

设置实体的强度。Actor::setStrength。

- 参数：
    - id : `ActorID`
    - strength : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_strength`](../cpp/entity.md#actor_set_strength)

### `Raw.ActorRemoveAllPassengers` {#Raw.ActorRemoveAllPassengers}

```go
func (RawAPI) ActorRemoveAllPassengers(id ActorID) (bool, error)
```

调用 `actor_remove_all_passengers` 槽位。

让骑在实体上的所有东西下来。Actor::removeAllPassengers。

- 参数：
    - id : `ActorID`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_remove_all_passengers`](../cpp/entity.md#actor_remove_all_passengers)

### `Raw.ActorExecuteEvent` {#Raw.ActorExecuteEvent}

```go
func (RawAPI) ActorExecuteEvent(id ActorID, event string) (bool, error)
```

调用 `actor_execute_event` 槽位。

在实体上触发名为 `event` 的实体事件。Actor::executeEvent。

- 参数：
    - id : `ActorID`
    - event : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_execute_event`](../cpp/entity.md#actor_execute_event)

### `Raw.ActorSetSitting` {#Raw.ActorSetSitting}

```go
func (RawAPI) ActorSetSitting(id ActorID, value bool) (bool, error)
```

调用 `actor_set_sitting` 槽位。

让实体坐下，或站起。Actor::setSitting。

- 参数：
    - id : `ActorID`
    - value : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_sitting`](../cpp/entity.md#actor_set_sitting)

### `Raw.ActorStartRiding` {#Raw.ActorStartRiding}

```go
func (RawAPI) ActorStartRiding(id ActorID, vehicleId ActorID, force bool) (bool, error)
```

调用 `actor_start_riding` 槽位。

让实体骑上实体 `vehicle_id`；有 `force` 时即使坐骑没有空位也会骑上。Actor::startRiding。

- 参数：
    - id : `ActorID`
    - vehicleId : `ActorID`
    - force : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_start_riding`](../cpp/entity.md#actor_start_riding)

### `Raw.ActorAttributeSet` {#Raw.ActorAttributeSet}

```go
func (RawAPI) ActorAttributeSet(id ActorID, name string, amount float32) (bool, error)
```

调用 `actor_attribute_set` 槽位。

设置名为 `name` 的属性的当前值。BaseAttributeMap::setCurrentValue。

- 参数：
    - id : `ActorID`
    - name : `string`
    - amount : `float32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_attribute_set`](../cpp/entity.md#actor_attribute_set)

### `Raw.ActorAttributeSetMax` {#Raw.ActorAttributeSetMax}

```go
func (RawAPI) ActorAttributeSetMax(id ActorID, name string, amount float32) (bool, error)
```

调用 `actor_attribute_set_max` 槽位。

设置名为 `name` 的属性的最大值。BaseAttributeMap::setMaxValue。

- 参数：
    - id : `ActorID`
    - name : `string`
    - amount : `float32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_attribute_set_max`](../cpp/entity.md#actor_attribute_set_max)

### `Raw.ActorAttributeSetDefault` {#Raw.ActorAttributeSetDefault}

```go
func (RawAPI) ActorAttributeSetDefault(id ActorID, name string, amount float32) (bool, error)
```

调用 `actor_attribute_set_default` 槽位。

设置名为 `name` 的属性的默认值。BaseAttributeMap::setDefaultValue。

- 参数：
    - id : `ActorID`
    - name : `string`
    - amount : `float32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_attribute_set_default`](../cpp/entity.md#actor_attribute_set_default)

### `Raw.ActorAttributeList` {#Raw.ActorAttributeList}

```go
func (RawAPI) ActorAttributeList(id ActorID) ([]string, bool, error)
```

调用 `actor_attribute_list` 槽位。

写入一个 JSON 数组，列出这个实体拥有的、属性槽位认识的那些属性的名字。

- 参数：
    - id : `ActorID`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_attribute_list`](../cpp/entity.md#actor_attribute_list)

### `Raw.ActorSetRotation` {#Raw.ActorSetRotation}

```go
func (RawAPI) ActorSetRotation(id ActorID, pitch float64, yaw float64) (bool, error)
```

调用 `actor_set_rotation` 槽位。

把实体的朝向设为俯仰角 `pitch` 和偏航角 `yaw`（单位为度）。Actor::setRotationWrapped。

- 参数：
    - id : `ActorID`
    - pitch : `float64`
    - yaw : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_rotation`](../cpp/entity.md#actor_set_rotation)

### `Raw.SpawnMob` {#Raw.SpawnMob}

```go
func (RawAPI) SpawnMob(dim int32, typeName string, x float64, y float64, z float64) (ActorID, bool, error)
```

调用 `spawn_mob` 槽位。

生成一个生物（`Spawner::spawnMob`）；成功时 `*out` 是它的 `ActorUniqueID`。

- 参数：
    - dim : `int32`
    - typeName : `string`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`(ActorID, bool, error)`
- 对应槽位：[`spawn_mob`](../cpp/entity.md#spawn_mob)

### `Raw.ActorGetVehicle` {#Raw.ActorGetVehicle}

```go
func (RawAPI) ActorGetVehicle(id ActorID) (ActorID, bool, error)
```

调用 `actor_get_vehicle` 槽位。

实体：关系、装备、效果、几何（专用函数）

- 参数：
    - id : `ActorID`
- 返回值类型：`(ActorID, bool, error)`
- 对应槽位：[`actor_get_vehicle`](../cpp/entity.md#actor_get_vehicle)

### `Raw.ActorGetFirstPassenger` {#Raw.ActorGetFirstPassenger}

```go
func (RawAPI) ActorGetFirstPassenger(id ActorID) (ActorID, bool, error)
```

调用 `actor_get_first_passenger` 槽位。

- 参数：
    - id : `ActorID`
- 返回值类型：`(ActorID, bool, error)`
- 对应槽位：[`actor_get_first_passenger`](../cpp/entity.md#actor_get_first_passenger)

### `Raw.ActorGetOwner` {#Raw.ActorGetOwner}

```go
func (RawAPI) ActorGetOwner(id ActorID) (ActorID, bool, error)
```

调用 `actor_get_owner` 槽位。

- 参数：
    - id : `ActorID`
- 返回值类型：`(ActorID, bool, error)`
- 对应槽位：[`actor_get_owner`](../cpp/entity.md#actor_get_owner)

### `Raw.ActorGetTarget` {#Raw.ActorGetTarget}

```go
func (RawAPI) ActorGetTarget(id ActorID) (ActorID, bool, error)
```

调用 `actor_get_target` 槽位。

- 参数：
    - id : `ActorID`
- 返回值类型：`(ActorID, bool, error)`
- 对应槽位：[`actor_get_target`](../cpp/entity.md#actor_get_target)

### `Raw.ActorGetEquippedItem` {#Raw.ActorGetEquippedItem}

```go
func (RawAPI) ActorGetEquippedItem(id ActorID, slot int32) ([]string, bool, error)
```

调用 `actor_get_equipped_item` 槽位。

`slot`：0=主手，1=副手，2=头盔，3=胸甲，4=护腿，5=靴子

- 参数：
    - id : `ActorID`
    - slot : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_get_equipped_item`](../cpp/entity.md#actor_get_equipped_item)

### `Raw.ActorSetEquippedItem` {#Raw.ActorSetEquippedItem}

```go
func (RawAPI) ActorSetEquippedItem(id ActorID, slot int32, itemSnbt string) (bool, error)
```

调用 `actor_set_equipped_item` 槽位。

- 参数：
    - id : `ActorID`
    - slot : `int32`
    - itemSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_equipped_item`](../cpp/entity.md#actor_set_equipped_item)

### `Raw.ActorGetEffects` {#Raw.ActorGetEffects}

```go
func (RawAPI) ActorGetEffects(id ActorID) ([]string, bool, error)
```

调用 `actor_get_effects` 槽位。

SNBT `[{id, ticks, amplifier, visible},…]`

- 参数：
    - id : `ActorID`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_get_effects`](../cpp/entity.md#actor_get_effects)

### `Raw.ActorGetStatusFlag` {#Raw.ActorGetStatusFlag}

```go
func (RawAPI) ActorGetStatusFlag(id ActorID, flagIndex int32) (bool, error)
```

调用 `actor_get_status_flag` 槽位。

`flag_index`：`ActorFlags` 枚举的值（从 0 开始）。

- 参数：
    - id : `ActorID`
    - flagIndex : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_get_status_flag`](../cpp/entity.md#actor_get_status_flag)

### `Raw.ActorSetStatusFlag` {#Raw.ActorSetStatusFlag}

```go
func (RawAPI) ActorSetStatusFlag(id ActorID, flagIndex int32, value bool) (bool, error)
```

调用 `actor_set_status_flag` 槽位。

- 参数：
    - id : `ActorID`
    - flagIndex : `int32`
    - value : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_set_status_flag`](../cpp/entity.md#actor_set_status_flag)

### `Raw.ActorTraceRay` {#Raw.ActorTraceRay}

```go
func (RawAPI) ActorTraceRay(id ActorID, maxDist float32, includeActors bool, includeBlocks bool) ([]string, bool, error)
```

调用 `actor_trace_ray` 槽位。

SNBT `{type:"entity"|"block"|"none", pos:[x,y,z], entity_id?, block_name?}`

- 参数：
    - id : `ActorID`
    - maxDist : `float32`
    - includeActors : `bool`
    - includeBlocks : `bool`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_trace_ray`](../cpp/entity.md#actor_trace_ray)

### `Raw.ActorDistanceTo` {#Raw.ActorDistanceTo}

```go
func (RawAPI) ActorDistanceTo(id ActorID, other ActorID) (float64, bool, error)
```

调用 `actor_distance_to` 槽位。

- 参数：
    - id : `ActorID`
    - other : `ActorID`
- 返回值类型：`(float64, bool, error)`
- 对应槽位：[`actor_distance_to`](../cpp/entity.md#actor_distance_to)

### `Raw.ActorGetAabb` {#Raw.ActorGetAabb}

```go
func (RawAPI) ActorGetAabb(id ActorID) ([]string, bool, error)
```

调用 `actor_get_aabb` 槽位。

SNBT `{min:[x,y,z], max:[x,y,z]}`

- 参数：
    - id : `ActorID`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_get_aabb`](../cpp/entity.md#actor_get_aabb)

### `Raw.ActorClone` {#Raw.ActorClone}

```go
func (RawAPI) ActorClone(id ActorID, dim int32, x float64, y float64, z float64) (ActorID, bool, error)
```

调用 `actor_clone` 槽位。

- 参数：
    - id : `ActorID`
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`(ActorID, bool, error)`
- 对应槽位：[`actor_clone`](../cpp/entity.md#actor_clone)

### `Raw.ActorTraceWithoutLiquids` {#Raw.ActorTraceWithoutLiquids}

```go
func (RawAPI) ActorTraceWithoutLiquids(actor ActorID, maxDist float32, includeActors bool) ([]string, bool, error)
```

调用 `actor_trace_without_liquids` 槽位。

沿实体视线检测非液体材质的方块。include_actors 为真时也可先命中前方的实体。返回结构与 edit_trace_ray 相同；未命中仍是成功的查询。在服务端线程调用。实体或回调不存在或距离无效时返回 false。

- 参数：
    - actor : `ActorID`
    - maxDist : `float32`
    - includeActors : `bool`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`actor_trace_without_liquids`](../cpp/entity.md#actor_trace_without_liquids)

### `Raw.ActorKeepContacts` {#Raw.ActorKeepContacts}

```go
func (RawAPI) ActorKeepContacts(enabled bool) (bool, error)
```

调用 `actor_keep_contacts` 槽位。

让扎在方块里的弹射物（例如箭和三叉戟）在所在区块加载时留在存档时的位置。引擎的第一次碰撞会把嵌在方块里的弹射物推出来，它随后就掉下去了。只有扎着的那个方块还在时才会放回去。

默认关闭，只要有一个模组要求就生效。模组卸载，或者把 `enabled` 设为 false，本模组的要求就结束。钩子装不上时返回 false。线程安全。

- 参数：
    - enabled : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_keep_contacts`](../cpp/entity.md#actor_keep_contacts)

### `Raw.ActorRestInBlock` {#Raw.ActorRestInBlock}

```go
func (RawAPI) ActorRestInBlock(id ActorID, x float64, y float64, z float64, hitX float64, hitY float64, hitZ float64) (bool, error)
```

调用 `actor_rest_in_block` 槽位。

让弹射物停在它的 StuckToBlockPos 所指的方块上，就像箭或三叉戟射中之后停在那里一样。edit_spawn_entity_nbt 由存档数据生成的弹射物，会被引擎的碰撞处理挤出方块，然后掉落；在同一刻调用它，就能放回去。x、y、z 是它停的位置，hit_* 是它击中的点，都是世界坐标，都要在那个方块之内。击中时发生的事不会再发生一次。实体不是弹射物或者正在运动、有一个点在方块之外、方块是空气或没有加载时返回 false。只能在服务端线程调用。

- 参数：
    - id : `ActorID`
    - x : `float64`
    - y : `float64`
    - z : `float64`
    - hitX : `float64`
    - hitY : `float64`
    - hitZ : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`actor_rest_in_block`](../cpp/entity.md#actor_rest_in_block)

## 方块 {#raw-block}

### `Raw.BlockGetNum` {#Raw.BlockGetNum}

```go
func (RawAPI) BlockGetNum(dim int32, x int32, y int32, z int32, prop int32) (float64, bool, error)
```

调用 `block_get_num` 槽位。

§D 方块与方块实体

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - prop : `int32`
- 返回值类型：`(float64, bool, error)`
- 对应槽位：[`block_get_num`](../cpp/block.md#block_get_num)

### `Raw.BlockGetStr` {#Raw.BlockGetStr}

```go
func (RawAPI) BlockGetStr(dim int32, x int32, y int32, z int32, prop int32) ([]string, bool, error)
```

调用 `block_get_str` 槽位。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - prop : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`block_get_str`](../cpp/block.md#block_get_str)

### `Raw.BlockHasTag` {#Raw.BlockHasTag}

```go
func (RawAPI) BlockHasTag(dim int32, x int32, y int32, z int32, tag string) ([]string, bool, error)
```

调用 `block_has_tag` 槽位。

维度 `dim` 中 x, y, z 处的方块带有标签 `tag` 时写入 "1"，否则写入 "0"。Block::hasTag。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - tag : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`block_has_tag`](../cpp/block.md#block_has_tag)

### `Raw.BlockBreakWithDrops` {#Raw.BlockBreakWithDrops}

```go
func (RawAPI) BlockBreakWithDrops(dim int32, x int32, y int32, z int32) (bool, error)
```

调用 `block_break_with_drops` 槽位。

连同掉落物破坏维度 `dim` 中 x, y, z 处的方块，和 /setblock 的 destroy 模式一样；没有破坏任何东西时
 返回 false。Level::destroyBlock。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`block_break_with_drops`](../cpp/block.md#block_break_with_drops)

### `Raw.BlockAsItem` {#Raw.BlockAsItem}

```go
func (RawAPI) BlockAsItem(dim int32, x int32, y int32, z int32, options string) ([]string, bool, error)
```

调用 `block_as_item` 槽位。

把维度 `dim` 中 x, y, z 处的方块写成物品 SNBT。`options` 为 "without_data" 时不包含其方块实体的数据。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - options : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`block_as_item`](../cpp/block.md#block_as_item)

### `Raw.BlockEntitySnbt` {#Raw.BlockEntitySnbt}

```go
func (RawAPI) BlockEntitySnbt(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

调用 `block_entity_snbt` 槽位。

`BlockActor::save`（使用默认的 `SaveContext`）的结果，以 SNBT 给出；那个位置没有方块实体时返回 false。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`block_entity_snbt`](../cpp/block.md#block_entity_snbt)

### `Raw.BlockGetState` {#Raw.BlockGetState}

```go
func (RawAPI) BlockGetState(dim int32, x int32, y int32, z int32, stateName string) ([]string, bool, error)
```

调用 `block_get_state` 槽位。

方块：读写状态、碰撞形状（专用函数）

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - stateName : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`block_get_state`](../cpp/block.md#block_get_state)

### `Raw.BlockSetState` {#Raw.BlockSetState}

```go
func (RawAPI) BlockSetState(dim int32, x int32, y int32, z int32, stateName string, value string) (bool, error)
```

调用 `block_set_state` 槽位。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - stateName : `string`
    - value : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`block_set_state`](../cpp/block.md#block_set_state)

### `Raw.BlockGetCollisionShape` {#Raw.BlockGetCollisionShape}

```go
func (RawAPI) BlockGetCollisionShape(dim int32, x int32, y int32, z int32) ([]string, bool, error)
```

调用 `block_get_collision_shape` 槽位。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`block_get_collision_shape`](../cpp/block.md#block_get_collision_shape)

## 物品与容器 {#raw-item}

### `Raw.ItemGetNum` {#Raw.ItemGetNum}

```go
func (RawAPI) ItemGetNum(itemSnbt string, prop int32) (float64, bool, error)
```

调用 `item_get_num` 槽位。

§E 物品（SNBT 值对象）与容器

- 参数：
    - itemSnbt : `string`
    - prop : `int32`
- 返回值类型：`(float64, bool, error)`
- 对应槽位：[`item_get_num`](../cpp/item.md#item_get_num)

### `Raw.ItemGetStr` {#Raw.ItemGetStr}

```go
func (RawAPI) ItemGetStr(itemSnbt string, prop int32) ([]string, bool, error)
```

调用 `item_get_str` 槽位。

- 参数：
    - itemSnbt : `string`
    - prop : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_get_str`](../cpp/item.md#item_get_str)

### `Raw.ItemSetCustomName` {#Raw.ItemSetCustomName}

```go
func (RawAPI) ItemSetCustomName(itemSnbt string, name string) ([]string, bool, error)
```

调用 `item_set_custom_name` 槽位。

写出改成自定义名称 `name` 的 `item_snbt`。ItemStackBase::setCustomName。

- 参数：
    - itemSnbt : `string`
    - name : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_set_custom_name`](../cpp/item.md#item_set_custom_name)

### `Raw.ItemSetDamage` {#Raw.ItemSetDamage}

```go
func (RawAPI) ItemSetDamage(itemSnbt string, damage int32) ([]string, bool, error)
```

调用 `item_set_damage` 槽位。

写出损耗值改为 `damage` 的 `item_snbt`。ItemStackBase::setDamageValue。

- 参数：
    - itemSnbt : `string`
    - damage : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_set_damage`](../cpp/item.md#item_set_damage)

### `Raw.ItemSetCount` {#Raw.ItemSetCount}

```go
func (RawAPI) ItemSetCount(itemSnbt string, count int32) ([]string, bool, error)
```

调用 `item_set_count` 槽位。

写出堆叠数量改为 `count` 的 `item_snbt`。

- 参数：
    - itemSnbt : `string`
    - count : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_set_count`](../cpp/item.md#item_set_count)

### `Raw.ItemSetLore` {#Raw.ItemSetLore}

```go
func (RawAPI) ItemSetLore(itemSnbt string, loreSnbt string) ([]string, bool, error)
```

调用 `item_set_lore` 槽位。

写出说明文字改为 `lore_snbt` 的 `item_snbt`；`lore_snbt` 是由各行组成的 SNBT 列表，例如
 ["l1","l2"]。ItemStackBase::setCustomLore。

- 参数：
    - itemSnbt : `string`
    - loreSnbt : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_set_lore`](../cpp/item.md#item_set_lore)

### `Raw.ItemSetUnbreakable` {#Raw.ItemSetUnbreakable}

```go
func (RawAPI) ItemSetUnbreakable(itemSnbt string, unbreakable bool) ([]string, bool, error)
```

调用 `item_set_unbreakable` 槽位。

写出设为不可破坏（或恢复可破坏）的 `item_snbt`。ItemStackBase::setUnbreakable。

- 参数：
    - itemSnbt : `string`
    - unbreakable : `bool`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_set_unbreakable`](../cpp/item.md#item_set_unbreakable)

### `Raw.ItemHurtAndBreak` {#Raw.ItemHurtAndBreak}

```go
func (RawAPI) ItemHurtAndBreak(itemSnbt string, damage int32) ([]string, bool, error)
```

调用 `item_hurt_and_break` 槽位。

写出承受 `damage` 点磨损之后的 `item_snbt`。ItemStackBase::hurtAndBreak。

- 参数：
    - itemSnbt : `string`
    - damage : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_hurt_and_break`](../cpp/item.md#item_hurt_and_break)

### `Raw.ItemSetRepairCost` {#Raw.ItemSetRepairCost}

```go
func (RawAPI) ItemSetRepairCost(itemSnbt string, cost int32) ([]string, bool, error)
```

调用 `item_set_repair_cost` 槽位。

写出铁砧修复花费改为 `cost` 的 `item_snbt`。ItemStackBase::setRepairCost。

- 参数：
    - itemSnbt : `string`
    - cost : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_set_repair_cost`](../cpp/item.md#item_set_repair_cost)

### `Raw.ItemAddEnchant` {#Raw.ItemAddEnchant}

```go
func (RawAPI) ItemAddEnchant(itemSnbt string, enchant string) ([]string, bool, error)
```

调用 `item_add_enchant` 槽位。

写出加上附魔 `enchant`（写作 "name:level"）的 `item_snbt`。

- 参数：
    - itemSnbt : `string`
    - enchant : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_add_enchant`](../cpp/item.md#item_add_enchant)

### `Raw.ItemRemoveEnchants` {#Raw.ItemRemoveEnchants}

```go
func (RawAPI) ItemRemoveEnchants(itemSnbt string) ([]string, bool, error)
```

调用 `item_remove_enchants` 槽位。

写出去掉所有附魔的 `item_snbt`。ItemStackBase::removeEnchants。

- 参数：
    - itemSnbt : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_remove_enchants`](../cpp/item.md#item_remove_enchants)

### `Raw.ItemClearLore` {#Raw.ItemClearLore}

```go
func (RawAPI) ItemClearLore(itemSnbt string) ([]string, bool, error)
```

调用 `item_clear_lore` 槽位。

写出去掉说明文字的 `item_snbt`。ItemStackBase::clearCustomLore。

- 参数：
    - itemSnbt : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_clear_lore`](../cpp/item.md#item_clear_lore)

### `Raw.ItemResetName` {#Raw.ItemResetName}

```go
func (RawAPI) ItemResetName(itemSnbt string) ([]string, bool, error)
```

调用 `item_reset_name` 槽位。

写出去掉自定义名称的 `item_snbt`。ItemStackBase::resetHoverName。

- 参数：
    - itemSnbt : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_reset_name`](../cpp/item.md#item_reset_name)

### `Raw.ItemSetCanDestroy` {#Raw.ItemSetCanDestroy}

```go
func (RawAPI) ItemSetCanDestroy(itemSnbt string, blocksSnbt string) ([]string, bool, error)
```

调用 `item_set_can_destroy` 槽位。

写出只能破坏 `blocks_snbt` 中方块的 `item_snbt`；`blocks_snbt` 是方块名的 SNBT 列表。
 ItemStackBase::setCanDestroy。

- 参数：
    - itemSnbt : `string`
    - blocksSnbt : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_set_can_destroy`](../cpp/item.md#item_set_can_destroy)

### `Raw.ItemSetCanPlaceOn` {#Raw.ItemSetCanPlaceOn}

```go
func (RawAPI) ItemSetCanPlaceOn(itemSnbt string, blocksSnbt string) ([]string, bool, error)
```

调用 `item_set_can_place_on` 槽位。

写出只能放在 `blocks_snbt` 中方块上的 `item_snbt`；`blocks_snbt` 是方块名的 SNBT 列表。
 ItemStackBase::setCanPlaceOn。

- 参数：
    - itemSnbt : `string`
    - blocksSnbt : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_set_can_place_on`](../cpp/item.md#item_set_can_place_on)

### `Raw.ContainerSize` {#Raw.ContainerSize}

```go
func (RawAPI) ContainerSize(ref ContainerRef) (int32, bool, error)
```

调用 `container_size` 槽位。

- 参数：
    - ref : `ContainerRef`
- 返回值类型：`(int32, bool, error)`
- 对应槽位：[`container_size`](../cpp/item.md#container_size)

### `Raw.ContainerGetItem` {#Raw.ContainerGetItem}

```go
func (RawAPI) ContainerGetItem(ref ContainerRef, slot int32) ([]string, bool, error)
```

调用 `container_get_item` 槽位。

这一格的内容，以物品 SNBT 给出（空格子给出空气物品的 SNBT）。

- 参数：
    - ref : `ContainerRef`
    - slot : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`container_get_item`](../cpp/item.md#container_get_item)

### `Raw.ContainerSetItem` {#Raw.ContainerSetItem}

```go
func (RawAPI) ContainerSetItem(ref ContainerRef, slot int32, itemSnbt string) (bool, error)
```

调用 `container_set_item` 槽位。

- 参数：
    - ref : `ContainerRef`
    - slot : `int32`
    - itemSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`container_set_item`](../cpp/item.md#container_set_item)

### `Raw.ContainerAddItem` {#Raw.ContainerAddItem}

```go
func (RawAPI) ContainerAddItem(ref ContainerRef, itemSnbt string) (bool, error)
```

调用 `container_add_item` 槽位。

- 参数：
    - ref : `ContainerRef`
    - itemSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`container_add_item`](../cpp/item.md#container_add_item)

### `Raw.ContainerRemoveItem` {#Raw.ContainerRemoveItem}

```go
func (RawAPI) ContainerRemoveItem(ref ContainerRef, slot int32, count int32) (bool, error)
```

调用 `container_remove_item` 槽位。

- 参数：
    - ref : `ContainerRef`
    - slot : `int32`
    - count : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`container_remove_item`](../cpp/item.md#container_remove_item)

### `Raw.ContainerClear` {#Raw.ContainerClear}

```go
func (RawAPI) ContainerClear(ref ContainerRef) (bool, error)
```

调用 `container_clear` 槽位。

- 参数：
    - ref : `ContainerRef`
- 返回值类型：`(bool, error)`
- 对应槽位：[`container_clear`](../cpp/item.md#container_clear)

### `Raw.ItemGetEnchants` {#Raw.ItemGetEnchants}

```go
func (RawAPI) ItemGetEnchants(itemSnbt string) ([]string, bool, error)
```

调用 `item_get_enchants` 槽位。

SNBT `[{id, level},…]`

- 参数：
    - itemSnbt : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_get_enchants`](../cpp/item.md#item_get_enchants)

### `Raw.ItemSetEnchants` {#Raw.ItemSetEnchants}

```go
func (RawAPI) ItemSetEnchants(itemSnbt string, enchantsSnbt string) ([]string, bool, error)
```

调用 `item_set_enchants` 槽位。

替换物品快照上的全部附魔。输入为 `[{id,level},…]`，可使用名称或数字 ID。每种附魔只能出现一次，等级须为原版支持的正整数。传入空列表会清空附魔，失败时不产生输出。

- 参数：
    - itemSnbt : `string`
    - enchantsSnbt : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_set_enchants`](../cpp/item.md#item_set_enchants)

### `Raw.ItemMatches` {#Raw.ItemMatches}

```go
func (RawAPI) ItemMatches(a string, b string) (bool, error)
```

调用 `item_matches` 槽位。

调用 Bedrock 的 `matchesItem` 比较两份物品快照，忽略堆叠数量。快照不可读或两者不匹配时返回 false。仅可在服务端线程调用。

- 参数：
    - a : `string`
    - b : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`item_matches`](../cpp/item.md#item_matches)

### `Raw.ItemGetUserData` {#Raw.ItemGetUserData}

```go
func (RawAPI) ItemGetUserData(itemSnbt string) ([]string, bool, error)
```

调用 `item_get_user_data` 槽位。

- 参数：
    - itemSnbt : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`item_get_user_data`](../cpp/item.md#item_get_user_data)

### `Raw.ContainerRefresh` {#Raw.ContainerRefresh}

```go
func (RawAPI) ContainerRefresh(ref ContainerRef) (bool, error)
```

调用 `container_refresh` 槽位。

把玩家自己的容器（`which` 为 0 到 3）重新发给它的主人。方块容器（`which == 4`）返回 false：箱子没有唯一的主人可以重发，正在看它的玩家由引擎自己的容器事务流程刷新。

- 参数：
    - ref : `ContainerRef`
- 返回值类型：`(bool, error)`
- 对应槽位：[`container_refresh`](../cpp/item.md#container_refresh)

## 计分板 {#raw-scoreboard}

### `Raw.ScoreboardAddObjective` {#Raw.ScoreboardAddObjective}

```go
func (RawAPI) ScoreboardAddObjective(objective string, display string) (bool, error)
```

调用 `scoreboard_add_objective` 槽位。

新增一个 dummy 类型的计分项 `objective`，显示名为 `display`。Scoreboard::addObjective。

- 参数：
    - objective : `string`
    - display : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`scoreboard_add_objective`](../cpp/scoreboard.md#scoreboard_add_objective)

### `Raw.ScoreboardRemoveObjective` {#Raw.ScoreboardRemoveObjective}

```go
func (RawAPI) ScoreboardRemoveObjective(objective string) (bool, error)
```

调用 `scoreboard_remove_objective` 槽位。

移除计分项 `objective`。Scoreboard::removeObjective。

- 参数：
    - objective : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`scoreboard_remove_objective`](../cpp/scoreboard.md#scoreboard_remove_objective)

### `Raw.ScoreboardListObjectives` {#Raw.ScoreboardListObjectives}

```go
func (RawAPI) ScoreboardListObjectives() ([]string, bool, error)
```

调用 `scoreboard_list_objectives` 槽位。

把所有计分项写成 SNBT `[{name,display},…]`。Scoreboard::getObjectives。

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`scoreboard_list_objectives`](../cpp/scoreboard.md#scoreboard_list_objectives)

### `Raw.ScoreboardGetScore` {#Raw.ScoreboardGetScore}

```go
func (RawAPI) ScoreboardGetScore(objective string, name string) ([]string, bool, error)
```

调用 `scoreboard_get_score` 槽位。

写入 `name`（玩家名或虚拟玩家名）在 `objective` 中的分数。Objective::getPlayerScore。

- 参数：
    - objective : `string`
    - name : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`scoreboard_get_score`](../cpp/scoreboard.md#scoreboard_get_score)

### `Raw.ScoreboardSetScore` {#Raw.ScoreboardSetScore}

```go
func (RawAPI) ScoreboardSetScore(objective string, name string, value int64) ([]string, bool, error)
```

调用 `scoreboard_set_score` 槽位。

把 `name` 在 `objective` 中的分数设为 `value`，并写入新分数。

- 参数：
    - objective : `string`
    - name : `string`
    - value : `int64`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`scoreboard_set_score`](../cpp/scoreboard.md#scoreboard_set_score)

### `Raw.ScoreboardAddScore` {#Raw.ScoreboardAddScore}

```go
func (RawAPI) ScoreboardAddScore(objective string, name string, value int64) ([]string, bool, error)
```

调用 `scoreboard_add_score` 槽位。

给 `name` 在 `objective` 中的分数加上 `value`，并写入新分数。

- 参数：
    - objective : `string`
    - name : `string`
    - value : `int64`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`scoreboard_add_score`](../cpp/scoreboard.md#scoreboard_add_score)

### `Raw.ScoreboardReduceScore` {#Raw.ScoreboardReduceScore}

```go
func (RawAPI) ScoreboardReduceScore(objective string, name string, value int64) ([]string, bool, error)
```

调用 `scoreboard_reduce_score` 槽位。

从 `name` 在 `objective` 中的分数里减去 `value`，并写入新分数。

- 参数：
    - objective : `string`
    - name : `string`
    - value : `int64`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`scoreboard_reduce_score`](../cpp/scoreboard.md#scoreboard_reduce_score)

### `Raw.ScoreboardResetScore` {#Raw.ScoreboardResetScore}

```go
func (RawAPI) ScoreboardResetScore(objective string, name string) (bool, error)
```

调用 `scoreboard_reset_score` 槽位。

从 `objective` 中删除 `name` 的分数。Scoreboard::resetPlayerScore。

- 参数：
    - objective : `string`
    - name : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`scoreboard_reset_score`](../cpp/scoreboard.md#scoreboard_reset_score)

### `Raw.ScoreboardSetDisplay` {#Raw.ScoreboardSetDisplay}

```go
func (RawAPI) ScoreboardSetDisplay(slot string, objective string) (bool, error)
```

调用 `scoreboard_set_display` 槽位。

在显示位置 `slot`（"sidebar"、"list" 或 "belowname"）显示 `objective`。

- 参数：
    - slot : `string`
    - objective : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`scoreboard_set_display`](../cpp/scoreboard.md#scoreboard_set_display)

### `Raw.ScoreboardClearDisplay` {#Raw.ScoreboardClearDisplay}

```go
func (RawAPI) ScoreboardClearDisplay(slot string) (bool, error)
```

调用 `scoreboard_clear_display` 槽位。

清空显示位置 `slot`。

- 参数：
    - slot : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`scoreboard_clear_display`](../cpp/scoreboard.md#scoreboard_clear_display)

## NBT 与键值数据库 {#raw-data}

### `Raw.NbtBinaryToSnbt` {#Raw.NbtBinaryToSnbt}

```go
func (RawAPI) NbtBinaryToSnbt(data []byte, fmt int32) ([]string, bool, error)
```

调用 `nbt_binary_to_snbt` 槽位。

- 参数：
    - data : `[]byte`
    - fmt : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`nbt_binary_to_snbt`](../cpp/data.md#nbt_binary_to_snbt)

### `Raw.KvdbOpen` {#Raw.KvdbOpen}

```go
func (RawAPI) KvdbOpen(path string, createIfMissing bool) (KvDbHandle, error)
```

调用 `kvdb_open` 槽位。

KvDb：线程安全（内部有互斥锁）。路径限定在模组自己的数据目录里，带 `..` 的路径和绝对路径会被拒绝。句柄归加载器所有，模组卸载时会被强制关闭，并记一条警告。

- 参数：
    - path : `string`
    - createIfMissing : `bool`
- 返回值类型：`(KvDbHandle, error)`
- 对应槽位：[`kvdb_open`](../cpp/data.md#kvdb_open)

### `Raw.KvdbClose` {#Raw.KvdbClose}

```go
func (RawAPI) KvdbClose(hArg KvDbHandle) error
```

调用 `kvdb_close` 槽位。

- 参数：
    - hArg : `KvDbHandle`
- 返回值类型：`error`
- 对应槽位：[`kvdb_close`](../cpp/data.md#kvdb_close)

### `Raw.KvdbGet` {#Raw.KvdbGet}

```go
func (RawAPI) KvdbGet(hArg KvDbHandle, key string) ([]string, bool, error)
```

调用 `kvdb_get` 槽位。

- 参数：
    - hArg : `KvDbHandle`
    - key : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`kvdb_get`](../cpp/data.md#kvdb_get)

### `Raw.KvdbSet` {#Raw.KvdbSet}

```go
func (RawAPI) KvdbSet(hArg KvDbHandle, key string, value string) (bool, error)
```

调用 `kvdb_set` 槽位。

- 参数：
    - hArg : `KvDbHandle`
    - key : `string`
    - value : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`kvdb_set`](../cpp/data.md#kvdb_set)

### `Raw.KvdbDel` {#Raw.KvdbDel}

```go
func (RawAPI) KvdbDel(hArg KvDbHandle, key string) (bool, error)
```

调用 `kvdb_del` 槽位。

- 参数：
    - hArg : `KvDbHandle`
    - key : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`kvdb_del`](../cpp/data.md#kvdb_del)

### `Raw.KvdbHas` {#Raw.KvdbHas}

```go
func (RawAPI) KvdbHas(hArg KvDbHandle, key string) (bool, error)
```

调用 `kvdb_has` 槽位。

- 参数：
    - hArg : `KvDbHandle`
    - key : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`kvdb_has`](../cpp/data.md#kvdb_has)

### `Raw.KvdbIsEmpty` {#Raw.KvdbIsEmpty}

```go
func (RawAPI) KvdbIsEmpty(hArg KvDbHandle) (bool, error)
```

调用 `kvdb_is_empty` 槽位。

- 参数：
    - hArg : `KvDbHandle`
- 返回值类型：`(bool, error)`
- 对应槽位：[`kvdb_is_empty`](../cpp/data.md#kvdb_is_empty)

### `Raw.KvdbOpenWorld` {#Raw.KvdbOpenWorld}

```go
func (RawAPI) KvdbOpenWorld(path string, createIfMissing bool) (KvDbHandle, error)
```

调用 `kvdb_open_world` 槽位。

在当前世界分配给此模组的数据目录中打开数据库。没有本地世界或无法打开指定的相对路径时返回 NULL。请在服务端线程调用，用 kvdb_close 关闭句柄。

- 参数：
    - path : `string`
    - createIfMissing : `bool`
- 返回值类型：`(KvDbHandle, error)`
- 对应槽位：[`kvdb_open_world`](../cpp/data.md#kvdb_open_world)

### `Raw.NbtDisplay` {#Raw.NbtDisplay}

```go
func (RawAPI) NbtDisplay(source int32, actor ActorID, dim int32, x int32, y int32, z int32, path string) ([]string, bool, error)
```

调用 `nbt_display` 槽位。

把一个实时的标签格式化成可在聊天里显示的文本，带引擎的颜色和缩进。服务器线程。source 为 0 读方块的
 序列化，1 读 (dim,x,y,z) 处的方块实体，2 保存实体，3 保存那名玩家选中的物品。只有方块来源使用坐标。
 path 是由复合键（字符串）和列表下标（无符号整数）组成的 JSON 数组；[] 表示整个标签。同步的 sink
 只收到一次文本。来源不可用、路径缺失或无效、保存失败时返回 false。

- 参数：
    - source : `int32`
    - actor : `ActorID`
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
    - path : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`nbt_display`](../cpp/data.md#nbt_display)

## 经济 {#raw-money}

### `Raw.GetMoney` {#Raw.GetMoney}

```go
func (RawAPI) GetMoney(xuid string) (int64, error)
```

调用 `get_money` 槽位。

余额。失败时返回 -1（xuid 为空、数据库出错，或者后端不在）；真实的余额不会是负数，所以小于 0 表示「说不出来」。注意：遇到没见过的 xuid，它会按配置的默认值开一个账户，所以这次读取是有副作用的。

- 参数：
    - xuid : `string`
- 返回值类型：`(int64, error)`
- 对应槽位：[`get_money`](../cpp/money.md#get_money)

### `Raw.SetMoney` {#Raw.SetMoney}

```go
func (RawAPI) SetMoney(xuid string, money int64) (bool, error)
```

调用 `set_money` 槽位。

把余额设为 `money`。它是目标余额，不是差额。

- 参数：
    - xuid : `string`
    - money : `int64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`set_money`](../cpp/money.md#set_money)

### `Raw.AddMoney` {#Raw.AddMoney}

```go
func (RawAPI) AddMoney(xuid string, money int64) (bool, error)
```

调用 `add_money` 槽位。

- 参数：
    - xuid : `string`
    - money : `int64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`add_money`](../cpp/money.md#add_money)

### `Raw.ReduceMoney` {#Raw.ReduceMoney}

```go
func (RawAPI) ReduceMoney(xuid string, money int64) (bool, error)
```

调用 `reduce_money` 槽位。

- 参数：
    - xuid : `string`
    - money : `int64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`reduce_money`](../cpp/money.md#reduce_money)

### `Raw.TransMoney` {#Raw.TransMoney}

```go
func (RawAPI) TransMoney(from string, to string, val int64, note string) (bool, error)
```

调用 `trans_money` 槽位。

`from` 或 `to` 为空，表示钱是凭空生出的，或者转出后就消失了。收款方收到的金额会按 `pay_tax` 扣减（见上面的说明）。`from == to` 会失败。

- 参数：
    - from : `string`
    - to : `string`
    - val : `int64`
    - note : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`trans_money`](../cpp/money.md#trans_money)

### `Raw.MoneyGetHist` {#Raw.MoneyGetHist}

```go
func (RawAPI) MoneyGetHist(xuid string, timediff int32) ([]string, error)
```

调用 `money_get_hist` 槽位。

- 参数：
    - xuid : `string`
    - timediff : `int32`
- 返回值类型：`([]string, error)`
- 对应槽位：[`money_get_hist`](../cpp/money.md#money_get_hist)

### `Raw.MoneyClearHist` {#Raw.MoneyClearHist}

```go
func (RawAPI) MoneyClearHist(difftime int32) error
```

调用 `money_clear_hist` 槽位。

- 参数：
    - difftime : `int32`
- 返回值类型：`error`
- 对应槽位：[`money_clear_hist`](../cpp/money.md#money_clear_hist)

### `Raw.MoneyRanking` {#Raw.MoneyRanking}

```go
func (RawAPI) MoneyRanking(num uint16) ([]string, error)
```

调用 `money_ranking` 槽位。

- 参数：
    - num : `uint16`
- 返回值类型：`([]string, error)`
- 对应槽位：[`money_ranking`](../cpp/money.md#money_ranking)

## 数据包 {#raw-packet}

### `Raw.SendPacket` {#Raw.SendPacket}

```go
func (RawAPI) SendPacket(sel PlayerSel, packetId int32, body []byte) (bool, error)
```

调用 `send_packet` 槽位。

按连接发送原始数据包（追加的槽位，受 `struct_size` 约束），`spawn_particle_for` 就是在它之上实现的。`packet_id` 是 `MinecraftPacketIds` 的值；`body`/`body_len` 是这个数据包在**当前**游戏版本下的线上格式。bridge 把它反序列化成真正的数据包对象（`MinecraftPackets::createPacket` 加 `Packet::read`），只发给解析出来的那名玩家的连接。

以下情况返回 false：玩家不在线；id 不认识或构造不出来；包体解析失败；解析完以后还剩字节（形状不符合这个版本）。这是一个**逃生口**：线上格式随版本变化，正确与否由调用方负责；有带类型的接口时请优先用那些。

- 参数：
    - sel : `PlayerSel`
    - packetId : `int32`
    - body : `[]byte`
- 返回值类型：`(bool, error)`
- 对应槽位：[`send_packet`](../cpp/packet.md#send_packet)

### `Raw.PacketHookUnregister` {#Raw.PacketHookUnregister}

```go
func (RawAPI) PacketHookUnregister(handleArg PacketHookHandle) (bool, error)
```

调用 `packet_hook_unregister` 槽位。

注销。在回调内部调用也是安全的。

- 参数：
    - handleArg : `PacketHookHandle`
- 返回值类型：`(bool, error)`
- 对应槽位：[`packet_hook_unregister`](../cpp/packet.md#packet_hook_unregister)

### `Raw.PacketConnHookUnregister` {#Raw.PacketConnHookUnregister}

```go
func (RawAPI) PacketConnHookUnregister(handleArg PacketHookHandle) (bool, error)
```

调用 `packet_conn_hook_unregister` 槽位。

注销。在回调内部调用也是安全的。

- 参数：
    - handleArg : `PacketHookHandle`
- 返回值类型：`(bool, error)`
- 对应槽位：[`packet_conn_hook_unregister`](../cpp/packet.md#packet_conn_hook_unregister)

## 模拟玩家 {#raw-sim}

### `Raw.SimSpawn` {#Raw.SimSpawn}

```go
func (RawAPI) SimSpawn(name string, dimension int32, x float64, y float64, z float64) (bool, error)
```

调用 `sim_spawn` 槽位。

模拟（「假」）玩家（追加的槽位，受 `struct_size` 约束）。`sim_spawn` 用那个名字创建一个真正的 `ServerPlayer`，现有的每一个按玩家操作的接口（传送、生命值、物品栏、踢出……）都能通过普通的名字选择器作用在它身上。`sim_do` 复用 `simulate*` 这一族动作：动作的种类在 bridge 一侧增加，不需要新的表槽位（动作有 `despawn stop jump attack interact use_item drop respawn move_to navigate_to look_at destroy_block destroy_look stop_destroy interact_block sneak fly chat`，参数用 SNBT，见文档）。以 `isSimulatedPlayer()` 把关：真实玩家永远不会被操纵。动作不认识、参数格式不对、目标不在线或者不是模拟玩家时返回 false。

- 参数：
    - name : `string`
    - dimension : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`sim_spawn`](../cpp/sim.md#sim_spawn)

### `Raw.SimDo` {#Raw.SimDo}

```go
func (RawAPI) SimDo(sel PlayerSel, action string, argsSnbt string) (bool, error)
```

调用 `sim_do` 槽位。

- 参数：
    - sel : `PlayerSel`
    - action : `string`
    - argsSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`sim_do`](../cpp/sim.md#sim_do)

### `Raw.SimIs` {#Raw.SimIs}

```go
func (RawAPI) SimIs(sel PlayerSel) (bool, error)
```

调用 `sim_is` 槽位。

选择器能解析到一个活着的模拟玩家时返回 true。模组可以借此在重启后重新确认一个机器人：`SimulatedPlayer` 会保存在世界里，内存里的句柄不会。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`(bool, error)`
- 对应槽位：[`sim_is`](../cpp/sim.md#sim_is)

### `Raw.SimList` {#Raw.SimList}

```go
func (RawAPI) SimList() ([]string, error)
```

调用 `sim_list` 槽位。

列出所有活着的模拟玩家的名字（输出回调逐个收到名字）。用名字重建句柄，就能操纵一个比生成它的那次会话活得更久的机器人。

- 返回值类型：`([]string, error)`
- 对应槽位：[`sim_list`](../cpp/sim.md#sim_list)

## 客户端 {#raw-client}

### `Raw.ClientGetLocalPlayer` {#Raw.ClientGetLocalPlayer}

```go
func (RawAPI) ClientGetLocalPlayer() ([]string, bool, error)
```

调用 `client_get_local_player` 槽位。

通过 `ll::service::getClientInstance()->getLocalPlayer()` 取本地玩家的名字。输出回调收到名字；不在世界里时调用返回 false。

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`client_get_local_player`](../cpp/client.md#client_get_local_player)

### `Raw.ClientIsInLevel` {#Raw.ClientIsInLevel}

```go
func (RawAPI) ClientIsInLevel() (bool, error)
```

调用 `client_is_in_level` 槽位。

客户端在世界里（已经加载了一个世界）时为 true。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_is_in_level`](../cpp/client.md#client_is_in_level)

### `Raw.ClientGetScreenName` {#Raw.ClientGetScreenName}

```go
func (RawAPI) ClientGetScreenName() ([]string, bool, error)
```

调用 `client_get_screen_name` 槽位。

通过 IClientInstance::getScreenName 读取当前界面名，例如 "hud_screen" 或 "pause_screen"。客户端还没有实例时返回 false，sink 不会被调用。client_get_str 的 PIER_CSTR_TOP_SCREEN_NAME 读取的则是界面栈最顶层的界面。

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`client_get_screen_name`](../cpp/client.md#client_get_screen_name)

### `Raw.ClientUnregisterKey` {#Raw.ClientUnregisterKey}

```go
func (RawAPI) ClientUnregisterKey(handleArg KeyHandle) (bool, error)
```

调用 `client_unregister_key` 槽位。

取消一个按键绑定：这个模组的处理函数不再触发，句柄被释放。`ll::input::KeyHandle` 本身不会被销毁，因为按键注册表每个名字只保留一个按键，也没有提供删除的办法；用同一个名字再注册时会复用那个按键。

- 参数：
    - handleArg : `KeyHandle`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_unregister_key`](../cpp/client.md#client_unregister_key)

### `Raw.ClientGetKeyCodes` {#Raw.ClientGetKeyCodes}

```go
func (RawAPI) ClientGetKeyCodes(handleArg KeyHandle) ([]string, bool, error)
```

调用 `client_get_key_codes` 槽位。

当前分配的按键码（被玩家重新映射过时可能和默认值不同）。输出回调收到一个 JSON 风格的数组字符串 `"[1,2,3]"`。

- 参数：
    - handleArg : `KeyHandle`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`client_get_key_codes`](../cpp/client.md#client_get_key_codes)

### `Raw.ClientGetNum` {#Raw.ClientGetNum}

```go
func (RawAPI) ClientGetNum(prop int32) (float64, bool, error)
```

调用 `client_get_num` 槽位。

把一个 PIER_CPROP_* 值读进 *out。键未知、客户端还没有实例，或者询问本地玩家相关的键而客户端不在世界里
 时，返回 false，*out 不变。标志读为 1 或 0。

- 参数：
    - prop : `int32`
- 返回值类型：`(float64, bool, error)`
- 对应槽位：[`client_get_num`](../cpp/client.md#client_get_num)

### `Raw.ClientGetStr` {#Raw.ClientGetStr}

```go
func (RawAPI) ClientGetStr(prop int32) ([]string, bool, error)
```

调用 `client_get_str` 槽位。

通过 `sink` 读出一个 PIER_CSTR_* 值，sink 只调用一次。键未知或客户端还没有实例时返回 false，
 不写入任何内容。

- 参数：
    - prop : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`client_get_str`](../cpp/client.md#client_get_str)

### `Raw.ClientShowMessage` {#Raw.ClientShowMessage}

```go
func (RawAPI) ClientShowMessage(message string) (bool, error)
```

调用 `client_show_message` 槽位。

在本地玩家的聊天中显示 `message`。GuiData::displayClientMessage。

- 参数：
    - message : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_show_message`](../cpp/client.md#client_show_message)

### `Raw.ClientSetActionBar` {#Raw.ClientSetActionBar}

```go
func (RawAPI) ClientSetActionBar(message string) (bool, error)
```

调用 `client_set_action_bar` 槽位。

在快捷栏上方显示 `message`。GuiData::setActionBarMessage。

- 参数：
    - message : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_set_action_bar`](../cpp/client.md#client_set_action_bar)

### `Raw.ClientSendCommand` {#Raw.ClientSendCommand}

```go
func (RawAPI) ClientSendCommand(command string) (bool, error)
```

调用 `client_send_command` 槽位。

像本地玩家亲手输入一样执行 `command`。

- 参数：
    - command : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_send_command`](../cpp/client.md#client_send_command)

### `Raw.ClientPlayUiSound` {#Raw.ClientPlayUiSound}

```go
func (RawAPI) ClientPlayUiSound(sound string, volume float32, pitch float32) (bool, error)
```

调用 `client_play_ui_sound` 槽位。

以 `volume` 和 `pitch` 播放名为 `sound` 的界面音效。IClientInstance::playUI。

- 参数：
    - sound : `string`
    - volume : `float32`
    - pitch : `float32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_play_ui_sound`](../cpp/client.md#client_play_ui_sound)

### `Raw.ClientGrabMouse` {#Raw.ClientGrabMouse}

```go
func (RawAPI) ClientGrabMouse() (bool, error)
```

调用 `client_grab_mouse` 槽位。

让游戏捕获鼠标。IClientInstance::grabMouse。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_grab_mouse`](../cpp/client.md#client_grab_mouse)

### `Raw.ClientReleaseMouse` {#Raw.ClientReleaseMouse}

```go
func (RawAPI) ClientReleaseMouse() (bool, error)
```

调用 `client_release_mouse` 槽位。

把鼠标释放给界面。IClientInstance::releaseMouse。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_release_mouse`](../cpp/client.md#client_release_mouse)

### `Raw.ClientSetInputDisabled` {#Raw.ClientSetInputDisabled}

```go
func (RawAPI) ClientSetInputDisabled(value bool) (bool, error)
```

调用 `client_set_input_disabled` 槽位。

禁用游戏输入，或重新启用。IClientInstance::setDisableInput。

- 参数：
    - value : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_set_input_disabled`](../cpp/client.md#client_set_input_disabled)

### `Raw.ClientLeaveLevel` {#Raw.ClientLeaveLevel}

```go
func (RawAPI) ClientLeaveLevel() (bool, error)
```

调用 `client_leave_level` 槽位。

离开世界回到菜单，异步进行。IClientInstance::requestLeaveGame。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_leave_level`](../cpp/client.md#client_leave_level)

### `Raw.ClientSetSuspendInput` {#Raw.ClientSetSuspendInput}

```go
func (RawAPI) ClientSetSuspendInput(value bool) (bool, error)
```

调用 `client_set_suspend_input` 槽位。

暂停输入，或恢复。IClientInstance::setSuspendInput。

- 参数：
    - value : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_set_suspend_input`](../cpp/client.md#client_set_suspend_input)

### `Raw.ClientSetSuspendDirectionalInput` {#Raw.ClientSetSuspendDirectionalInput}

```go
func (RawAPI) ClientSetSuspendDirectionalInput(value bool) (bool, error)
```

调用 `client_set_suspend_directional_input` 槽位。

暂停移动输入，或恢复。IClientInstance::setSuspendDirectionalInput。

- 参数：
    - value : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_set_suspend_directional_input`](../cpp/client.md#client_set_suspend_directional_input)

### `Raw.ClientSetGameInputEnabled` {#Raw.ClientSetGameInputEnabled}

```go
func (RawAPI) ClientSetGameInputEnabled(value bool) (bool, error)
```

调用 `client_set_game_input_enabled` 槽位。

启用游戏内输入，或禁用。IClientInstance::setInGameInputEnabled。

- 参数：
    - value : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_set_game_input_enabled`](../cpp/client.md#client_set_game_input_enabled)

### `Raw.ClientRefocusMouse` {#Raw.ClientRefocusMouse}

```go
func (RawAPI) ClientRefocusMouse(value bool) (bool, error)
```

调用 `client_refocus_mouse` 槽位。

重新聚焦鼠标；`value` 表示焦点是否曾丢失。IClientInstance::refocusMouse。

- 参数：
    - value : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_refocus_mouse`](../cpp/client.md#client_refocus_mouse)

### `Raw.ClientMuteAudio` {#Raw.ClientMuteAudio}

```go
func (RawAPI) ClientMuteAudio() (bool, error)
```

调用 `client_mute_audio` 槽位。

把游戏音频静音。IClientInstance::muteAudio。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_mute_audio`](../cpp/client.md#client_mute_audio)

### `Raw.ClientUnmuteAudio` {#Raw.ClientUnmuteAudio}

```go
func (RawAPI) ClientUnmuteAudio() (bool, error)
```

调用 `client_unmute_audio` 槽位。

取消游戏音频静音。IClientInstance::unMuteAudio。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_unmute_audio`](../cpp/client.md#client_unmute_audio)

### `Raw.ClientFadeOutMusic` {#Raw.ClientFadeOutMusic}

```go
func (RawAPI) ClientFadeOutMusic() (bool, error)
```

调用 `client_fade_out_music` 槽位。

让音乐淡出。IClientInstance::fadeOutMusic。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_fade_out_music`](../cpp/client.md#client_fade_out_music)

### `Raw.ClientSetGuiScaleOffset` {#Raw.ClientSetGuiScaleOffset}

```go
func (RawAPI) ClientSetGuiScaleOffset(offset int32) (bool, error)
```

调用 `client_set_gui_scale_offset` 槽位。

设置界面缩放偏移。IClientInstance::setGuiScaleOffset。

- 参数：
    - offset : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_set_gui_scale_offset`](../cpp/client.md#client_set_gui_scale_offset)

### `Raw.ClientResetPlayerMovement` {#Raw.ClientResetPlayerMovement}

```go
func (RawAPI) ClientResetPlayerMovement() (bool, error)
```

调用 `client_reset_player_movement` 槽位。

重置本地玩家的移动输入。IClientInstance::resetPlayerMovement。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_reset_player_movement`](../cpp/client.md#client_reset_player_movement)

### `Raw.ClientPushLeaveGameScreen` {#Raw.ClientPushLeaveGameScreen}

```go
func (RawAPI) ClientPushLeaveGameScreen() (bool, error)
```

调用 `client_push_leave_game_screen` 槽位。

打开离开游戏的界面。IClientInstance::tryPushLeaveGameScreen。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_push_leave_game_screen`](../cpp/client.md#client_push_leave_game_screen)

### `Raw.ClientOpenContentLogHistory` {#Raw.ClientOpenContentLogHistory}

```go
func (RawAPI) ClientOpenContentLogHistory() (bool, error)
```

调用 `client_open_content_log_history` 槽位。

打开内容日志历史。IClientInstance::openContentLogHistory。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_open_content_log_history`](../cpp/client.md#client_open_content_log_history)

### `Raw.ClientNavigateHowToPlay` {#Raw.ClientNavigateHowToPlay}

```go
func (RawAPI) ClientNavigateHowToPlay(topic string) (bool, error)
```

调用 `client_navigate_how_to_play` 槽位。

打开“游戏指南”界面并定位到 `topic`；`topic` 为空时定位到开头。
 IClientInstance::navigateToHowToPlayScreen。

- 参数：
    - topic : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_navigate_how_to_play`](../cpp/client.md#client_navigate_how_to_play)

### `Raw.ClientSetClipboard` {#Raw.ClientSetClipboard}

```go
func (RawAPI) ClientSetClipboard(message string) (bool, error)
```

调用 `client_set_clipboard` 槽位。

把 `message` 放进剪贴板；空消息会清空剪贴板。AppPlatform::setClipboard。

- 参数：
    - message : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_set_clipboard`](../cpp/client.md#client_set_clipboard)

### `Raw.ClientListKeys` {#Raw.ClientListKeys}

```go
func (RawAPI) ClientListKeys() ([]string, bool, error)
```

调用 `client_list_keys` 槽位。

把 ll::input::KeyRegistry 中每个按键绑定的名字交给 `sink`，每个一次，不管是哪个 mod 注册的。

- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`client_list_keys`](../cpp/client.md#client_list_keys)

### `Raw.ClientOptionGet` {#Raw.ClientOptionGet}

```go
func (RawAPI) ClientOptionGet(key string) ([]string, bool, error)
```

调用 `client_option_get` 槽位。

通过 `sink` 读出 options.txt 中某个键的选项值，sink 只调用一次。键未知或客户端还没有实例时
 返回 false，不写入任何内容。

- 参数：
    - key : `string`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`client_option_get`](../cpp/client.md#client_option_get)

### `Raw.ClientOptionSet` {#Raw.ClientOptionSet}

```go
func (RawAPI) ClientOptionSet(key string, value string) (bool, error)
```

调用 `client_option_set` 槽位。

写入保存着 key 的选项，把 value 交给 Option::load，也就是读取 options.txt 时使用的解析器。键不存在或客户端尚未初始化时返回 false。当前客户端目标未导出 Option::canModify，因此无法检查选项是否被锁定。引擎会保留能解析的内容但不报告结果；需要确认时请再读取该键。宿主不会自行写入 options.txt。

- 参数：
    - key : `string`
    - value : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_option_set`](../cpp/client.md#client_option_set)

### `Raw.ClientRegisterCommandEnum` {#Raw.ClientRegisterCommandEnum}

```go
func (RawAPI) ClientRegisterCommandEnum(name string, valuesSnbt string) (bool, error)
```

调用 `client_register_command_enum` 槽位。

使用本地客户端注册器，参数和返回值与 register_command_enum 相同。在客户端线程调用。

- 参数：
    - name : `string`
    - valuesSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_register_command_enum`](../cpp/client.md#client_register_command_enum)

### `Raw.ClientRegisterCommandSoftEnum` {#Raw.ClientRegisterCommandSoftEnum}

```go
func (RawAPI) ClientRegisterCommandSoftEnum(name string, valuesSnbt string) (bool, error)
```

调用 `client_register_command_soft_enum` 槽位。

使用本地客户端注册器，参数和返回值与 register_command_soft_enum 相同。在客户端线程调用。

- 参数：
    - name : `string`
    - valuesSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_register_command_soft_enum`](../cpp/client.md#client_register_command_soft_enum)

### `Raw.ClientUpdateCommandSoftEnum` {#Raw.ClientUpdateCommandSoftEnum}

```go
func (RawAPI) ClientUpdateCommandSoftEnum(name string, op int32, valuesSnbt string) (bool, error)
```

调用 `client_update_command_soft_enum` 槽位。

使用本地客户端注册器，参数和返回值与 update_command_soft_enum 相同。在客户端线程调用。

- 参数：
    - name : `string`
    - op : `int32`
    - valuesSnbt : `string`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_update_command_soft_enum`](../cpp/client.md#client_update_command_soft_enum)

### `Raw.ClientSurfaceDestroy` {#Raw.ClientSurfaceDestroy}

```go
func (RawAPI) ClientSurfaceDestroy(surface uint64) (bool, error)
```

调用 `client_surface_destroy` 槽位。

句柄立即失效，客户端在渲染时回收纹理。句柄已失效或不属于调用方时返回 false。卸载模组时也会移除它的所有画面。

- 参数：
    - surface : `uint64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`client_surface_destroy`](../cpp/client.md#client_surface_destroy)

### `Raw.ClientScreenOpen` {#Raw.ClientScreenOpen}

```go
func (RawAPI) ClientScreenOpen() (bool, error)
```

调用 `client_screen_open` 槽位。

在当前界面上打开一个名为 "pier_screen" 的空白游戏界面，用来承载模组在这个名字上创建的浮层。游戏会像对待自己的界面那样放开鼠标、停止接收玩家的操作，并在后面画出世界。如果只是在 hud_screen 上放一个浮层再手动放开鼠标，游戏每一帧都会把鼠标抓回去。

它位于最上层时，client_get_screen_name 读到的是 "pier_screen"。按 Esc 会关闭它，除非模组拦下了这个键；离开世界也会关闭它。

别的模组已经打开了它，或者客户端还没有界面时返回 false。在客户端线程调用。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_screen_open`](../cpp/client.md#client_screen_open)

### `Raw.ClientScreenClose` {#Raw.ClientScreenClose}

```go
func (RawAPI) ClientScreenClose() (bool, error)
```

调用 `client_screen_close` 槽位。

关闭它。调用的模组没有打开它时返回 false。在客户端线程调用。

- 返回值类型：`(bool, error)`
- 对应槽位：[`client_screen_close`](../cpp/client.md#client_screen_close)

## 原生逃生口 {#raw-native}

### `Raw.NativeResolveSymbol` {#Raw.NativeResolveSymbol}

```go
func (RawAPI) NativeResolveSymbol(symbol string) (unsafe.Pointer, int32, error)
```

调用 `native_resolve_symbol` 槽位。

按修饰后的符号名得到一个引擎函数的地址。

- 参数：
    - symbol : `string`
- 返回值类型：`(unsafe.Pointer, int32, error)`
- 对应槽位：[`native_resolve_symbol`](../cpp/native.md#native_resolve_symbol)

### `Raw.NativeResolveSignature` {#Raw.NativeResolveSignature}

```go
func (RawAPI) NativeResolveSignature(pattern string) (unsafe.Pointer, int32, error)
```

调用 `native_resolve_signature` 槽位。

字节特征码在引擎可执行文件中的第一个匹配。

- 参数：
    - pattern : `string`
- 返回值类型：`(unsafe.Pointer, int32, error)`
- 对应槽位：[`native_resolve_signature`](../cpp/native.md#native_resolve_signature)

### `Raw.NativeModuleExport` {#Raw.NativeModuleExport}

```go
func (RawAPI) NativeModuleExport(module, name string) (unsafe.Pointer, int32, error)
```

调用 `native_module_export` 槽位。

进程中已加载模块的一个导出。

- 参数：
    - module : `string`
    - name : `string`
- 返回值类型：`(unsafe.Pointer, int32, error)`
- 对应槽位：[`native_module_export`](../cpp/native.md#native_module_export)

### `Raw.NativeObject` {#Raw.NativeObject}

```go
func (RawAPI) NativeObject(kind int32) (unsafe.Pointer, int32, error)
```

调用 `native_object` 槽位。

一个引擎服务对象的地址。

- 参数：
    - kind : `int32`
- 返回值类型：`(unsafe.Pointer, int32, error)`
- 对应槽位：[`native_object`](../cpp/native.md#native_object)

### `Raw.NativePlayer` {#Raw.NativePlayer}

```go
func (RawAPI) NativePlayer(p Player) (unsafe.Pointer, int32, error)
```

调用 `native_player` 槽位。

在线玩家的 Player 对象。

- 参数：
    - p : `Player`
- 返回值类型：`(unsafe.Pointer, int32, error)`
- 对应槽位：[`native_player`](../cpp/native.md#native_player)

### `Raw.NativeActor` {#Raw.NativeActor}

```go
func (RawAPI) NativeActor(id ActorID) (unsafe.Pointer, int32, error)
```

调用 `native_actor` 槽位。

已加载实体的 Actor 对象。

- 参数：
    - id : `ActorID`
- 返回值类型：`(unsafe.Pointer, int32, error)`
- 对应槽位：[`native_actor`](../cpp/native.md#native_actor)

### `Raw.NativeDimension` {#Raw.NativeDimension}

```go
func (RawAPI) NativeDimension(dim int32) (unsafe.Pointer, int32, error)
```

调用 `native_dimension` 槽位。

维度 id 对应的 Dimension 对象。

- 参数：
    - dim : `int32`
- 返回值类型：`(unsafe.Pointer, int32, error)`
- 对应槽位：[`native_dimension`](../cpp/native.md#native_dimension)

### `Raw.NativeBlockSource` {#Raw.NativeBlockSource}

```go
func (RawAPI) NativeBlockSource(dim int32) (unsafe.Pointer, int32, error)
```

调用 `native_block_source` 槽位。

维度 id 对应的 BlockSource。

- 参数：
    - dim : `int32`
- 返回值类型：`(unsafe.Pointer, int32, error)`
- 对应槽位：[`native_block_source`](../cpp/native.md#native_block_source)

### `Raw.NativeHookInstall` {#Raw.NativeHookInstall}

```go
func (RawAPI) NativeHookInstall(target, detour unsafe.Pointer, priority int32) (unsafe.Pointer, uint64, int32, error)
```

调用 `native_hook_install` 槽位。

通过 ll::memory::hook 在 target 上安装一个原生 detour。

- 参数：
    - target : `unsafe.Pointer`
    - detour : `unsafe.Pointer`
    - priority : `int32`
- 返回值类型：`(unsafe.Pointer, uint64, int32, error)`
- 对应槽位：[`native_hook_install`](../cpp/native.md#native_hook_install)

### `Raw.NativeEnabled` {#Raw.NativeEnabled}

```go
func (RawAPI) NativeEnabled() (bool, error)
```

调用 `native_enabled` 槽位。

native_detour 是否打开，即其他 native_* 槽位能否响应。不写日志。

- 返回值类型：`(bool, error)`
- 对应槽位：[`native_enabled`](../cpp/native.md#native_enabled)

### `Raw.NativeHookRemove` {#Raw.NativeHookRemove}

```go
func (RawAPI) NativeHookRemove(id uint64) (int32, error)
```

调用 `native_hook_remove` 槽位。

移除这个模组安装的一个 detour。id 不属于这个模组（包括已经移除过的）时返回 PIER_NATIVE_NOT_FOUND。引擎侧移除失败时返回 PIER_NATIVE_FAILED，这个 detour 仍保留在记录中，卸载时会再试一次。

- 参数：
    - id : `uint64`
- 返回值类型：`(int32, error)`
- 对应槽位：[`native_hook_remove`](../cpp/native.md#native_hook_remove)

## 自定义维度 {#raw-dimensions}

### `Raw.MdIsAvailable` {#Raw.MdIsAvailable}

```go
func (RawAPI) MdIsAvailable() (bool, error)
```

调用 `md_is_available` 槽位。

这个宿主能不能注册自定义维度。没有编入 pier-dimensions 时这个槽位是 NULL。有这个槽位时，它的回答来自对引擎维度定义表的一次探测，所以在内存布局和这次构建对不上的引擎上可能回答 false；第一次能给出回答之后，结果会被缓存。

- 返回值类型：`(bool, error)`
- 对应槽位：[`md_is_available`](../cpp/dimensions.md#md_is_available)

### `Raw.MdSetDimensionRule` {#Raw.MdSetDimensionRule}

```go
func (RawAPI) MdSetDimensionRule(dimension int32, rule int32, allow bool) error
```

调用 `md_set_dimension_rule` 槽位。

按维度设置的规则，由加载器自己的钩子查询。

- 参数：
    - dimension : `int32`
    - rule : `int32`
    - allow : `bool`
- 返回值类型：`error`
- 对应槽位：[`md_set_dimension_rule`](../cpp/dimensions.md#md_set_dimension_rule)

### `Raw.MdGetDimensionRule` {#Raw.MdGetDimensionRule}

```go
func (RawAPI) MdGetDimensionRule(dimension int32, rule int32) (bool, bool, error)
```

调用 `md_get_dimension_rule` 槽位。

读回一条规则。只有这个维度对这条规则有显式设置时才写入 `outAllow`，否则返回 false。宿主不认识的规则编号也回答 false，而 `md_set_dimension_rule` 会忽略这样的编号，所以比宿主新的绑定在这里分不清「没有设置」和「不支持」。

- 参数：
    - dimension : `int32`
    - rule : `int32`
- 返回值类型：`(bool, bool, error)`
- 对应槽位：[`md_get_dimension_rule`](../cpp/dimensions.md#md_get_dimension_rule)

### `Raw.MdClearDimensionRules` {#Raw.MdClearDimensionRules}

```go
func (RawAPI) MdClearDimensionRules(dimension int32) error
```

调用 `md_clear_dimension_rules` 槽位。

删除一个维度的所有规则（删除世界时使用）。

- 参数：
    - dimension : `int32`
- 返回值类型：`error`
- 对应槽位：[`md_clear_dimension_rules`](../cpp/dimensions.md#md_clear_dimension_rules)

### `Raw.MdGetDimensionId` {#Raw.MdGetDimensionId}

```go
func (RawAPI) MdGetDimensionId(name string) (int32, error)
```

调用 `md_get_dimension_id` 槽位。

把维度名解析成维度 id。找不到时返回 -1。

- 参数：
    - name : `string`
- 返回值类型：`(int32, error)`
- 对应槽位：[`md_get_dimension_id`](../cpp/dimensions.md#md_get_dimension_id)

### `Raw.MdSetPlotMerges` {#Raw.MdSetPlotMerges}

```go
func (RawAPI) MdSetPlotMerges(dimension int32, entries []int32) error
```

调用 `md_set_plot_merges` 槽位。

整体替换一个维度的合并标记。`entries` 是 `count` 个三元组 `(x, z, mask)`，也就是 `count * 3` 个 int32；`mask` 是位集合，1=北，2=东，4=南，8=西，和插件的 `merged[]` 下标对应。只需要发送确实带有标记的地皮。

- 参数：
    - dimension : `int32`
    - entries : `[]int32`
- 返回值类型：`error`
- 对应槽位：[`md_set_plot_merges`](../cpp/dimensions.md#md_set_plot_merges)

### `Raw.MdListDimensions` {#Raw.MdListDimensions}

```go
func (RawAPI) MdListDimensions() ([]string, error)
```

调用 `md_list_dimensions` 槽位。

以 JSON 数组列出所有已注册的自定义维度：`[{"name":"plot_world","dim":1000,"snbt":"{…}"}]`。

- 返回值类型：`([]string, error)`
- 对应槽位：[`md_list_dimensions`](../cpp/dimensions.md#md_list_dimensions)

### `Raw.MdAddDimension` {#Raw.MdAddDimension}

```go
func (RawAPI) MdAddDimension(name string, specSnbt string) (int32, error)
```

调用 `md_add_dimension` 槽位。

用一份声明式的描述，添加一个使用原生地形的自定义维度。

- 参数：
    - name : `string`
    - specSnbt : `string`
- 返回值类型：`(int32, error)`
- 对应槽位：[`md_add_dimension`](../cpp/dimensions.md#md_add_dimension)

### `Raw.MdRetireDimension` {#Raw.MdRetireDimension}

```go
func (RawAPI) MdRetireDimension(name string) (int32, error)
```

调用 `md_retire_dimension` 槽位。

让一个自定义维度退役：把它从 dimension_config.json、宿主自己的表和维度工厂里去掉，下次启动时没有任何东西会注册它，它也不再出现在 `md_list_dimensions` 里。

- 参数：
    - name : `string`
- 返回值类型：`(int32, error)`
- 对应槽位：[`md_retire_dimension`](../cpp/dimensions.md#md_retire_dimension)

### `Raw.MdSetDimensionCells` {#Raw.MdSetDimensionCells}

```go
func (RawAPI) MdSetDimensionCells(dimId int32, cell int32, gap int32) (bool, error)
```

调用 `md_set_dimension_cells` 槽位。

给一个生成式维度设置约束规则所用的单元几何。

- 参数：
    - dimId : `int32`
    - cell : `int32`
    - gap : `int32`
- 返回值类型：`(bool, error)`
- 对应槽位：[`md_set_dimension_cells`](../cpp/dimensions.md#md_set_dimension_cells)

### `Raw.MdSetDimensionSuspended` {#Raw.MdSetDimensionSuspended}

```go
func (RawAPI) MdSetDimensionSuspended(dim int32, suspended bool) (bool, error)
```

调用 `md_set_dimension_suspended` 槽位。

暂停或恢复一个自定义维度。暂停的维度不会被 tick：Dimension::tick 和 Dimension::tickRedstone 在引擎
 执行前就返回，所以里面什么都不动、不生长、不刷怪、不计算红石电路，没人持有的区块交给区块垃圾回收。
 维度对象、它的存档数据和 id 都保留，恢复时清除标志。里面的玩家会站在一个冻结的世界里：把玩家挡在
 外面、在有人进入之前恢复，是调用方的责任。暂停属于设置它的 mod，其他 mod 不能解除，该 mod 卸载时
 自动解除。dim 不是此宿主的自定义维度、另一个 mod 持有暂停，或钩子无法安装时返回 false。
 只能在服务器线程调用。

- 参数：
    - dim : `int32`
    - suspended : `bool`
- 返回值类型：`(bool, error)`
- 对应槽位：[`md_set_dimension_suspended`](../cpp/dimensions.md#md_set_dimension_suspended)

### `Raw.MdDimensionSuspended` {#Raw.MdDimensionSuspended}

```go
func (RawAPI) MdDimensionSuspended(dim int32) (int32, error)
```

调用 `md_dimension_suspended` 槽位。

自定义维度处于暂停时为 1，运行时为 0，dim 不是此宿主的自定义维度时为 -1。

- 参数：
    - dim : `int32`
- 返回值类型：`(int32, error)`
- 对应槽位：[`md_dimension_suspended`](../cpp/dimensions.md#md_dimension_suspended)

## 跨模组：总线、服务与快速通道 {#raw-crossmod}

### `Raw.BusUnsubscribe` {#Raw.BusUnsubscribe}

```go
func (RawAPI) BusUnsubscribe(subId uint64) (bool, error)
```

调用 `bus_unsubscribe` 槽位。

删除这个模组的一个订阅。只作用于调用方自己，一个模组不能取消另一个模组的订阅。真的删除了一个订阅时返回 true。在回调内部（包括自己的回调里）调用也是安全的。

- 参数：
    - subId : `uint64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`bus_unsubscribe`](../cpp/crossmod.md#bus_unsubscribe)

### `Raw.BusPublish` {#Raw.BusPublish}

```go
func (RawAPI) BusPublish(topic string, payload string) (uint32, error)
```

调用 `bus_publish` 槽位。

把 `payload` 投递给订阅了 `topic` 的每一个**其他**模组。返回实际运行了多少个订阅者（0 是正常的，表示没有人在听）。订阅者的返回值被忽略。

- 参数：
    - topic : `string`
    - payload : `string`
- 返回值类型：`(uint32, error)`
- 对应槽位：[`bus_publish`](../cpp/crossmod.md#bus_publish)

### `Raw.BusPublishVetoable` {#Raw.BusPublishVetoable}

```go
func (RawAPI) BusPublishVetoable(topic string, payload string) (uint32, bool, error)
```

调用 `bus_publish_vetoable` 槽位。

同上，但会收集否决位：任何一个订阅者返回 true，就返回 true。每个订阅者照样都会运行，不会提前结束，所以无论前面有没有订阅者拒绝，观察者看到的都是一样完整的消息流。`out_delivered` 可以为 NULL。

- 参数：
    - topic : `string`
    - payload : `string`
- 返回值类型：`(uint32, bool, error)`
- 对应槽位：[`bus_publish_vetoable`](../cpp/crossmod.md#bus_publish_vetoable)

### `Raw.BusSubscriberCount` {#Raw.BusSubscriberCount}

```go
func (RawAPI) BusSubscriberCount(topic string) (uint32, error)
```

调用 `bus_subscriber_count` 槽位。

一个主题当前有多少订阅者，所有模组加在一起。用来在没人会读的时候，省掉构造载荷的开销。

- 参数：
    - topic : `string`
- 返回值类型：`(uint32, error)`
- 对应槽位：[`bus_subscriber_count`](../cpp/crossmod.md#bus_subscriber_count)

### `Raw.ServiceUnregister` {#Raw.ServiceUnregister}

```go
func (RawAPI) ServiceUnregister(regId uint64) (bool, error)
```

调用 `service_unregister` 槽位。

删除这个模组的一项注册。只作用于调用方自己，一个模组不能注销另一个模组的服务。

- 参数：
    - regId : `uint64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`service_unregister`](../cpp/crossmod.md#service_unregister)

### `Raw.ServiceCall` {#Raw.ServiceCall}

```go
func (RawAPI) ServiceCall(name string, request string) ([]string, int32, error)
```

调用 `service_call` 槽位。

用 `request` 调用名为 `name` 的服务，提供方的回答通过 `reply` 送回。返回某个 `PIER_SERVICE_*`。模组不能调用自己的服务：它可以直接调用自己的函数，而自己调用自己是最难看清的一种循环。

- 参数：
    - name : `string`
    - request : `string`
- 返回值类型：`([]string, int32, error)`
- 对应槽位：[`service_call`](../cpp/crossmod.md#service_call)

### `Raw.ServiceList` {#Raw.ServiceList}

```go
func (RawAPI) ServiceList() ([]string, error)
```

调用 `service_list` 槽位。

所有已注册的服务，以 JSON 数组给出，每一项是 `{"name":…,"mod":…}`。用于诊断，也方便调用方在构造请求之前先确认有没有人能回答。

- 返回值类型：`([]string, error)`
- 对应槽位：[`service_list`](../cpp/crossmod.md#service_list)

### `Raw.LaneUnpublish` {#Raw.LaneUnpublish}

```go
func (RawAPI) LaneUnpublish(pubId uint64) (bool, error)
```

调用 `lane_unpublish` 槽位。

撤回这个模组拥有的一个快速通道。对每一个还没归还的租约调用 `release`，并清除存活标记，这样使用方下一次检查就会发现通道已经没了，不会再通过一个失效的指针跳转。

- 参数：
    - pubId : `uint64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`lane_unpublish`](../cpp/crossmod.md#lane_unpublish)

### `Raw.LaneRelease` {#Raw.LaneRelease}

```go
func (RawAPI) LaneRelease(lease uint64) (bool, error)
```

调用 `lane_release` 槽位。

归还一份租约。只能归还本 mod 持有的租约。提供方已经不在时返回 false：那时加载器已经替它调用过
 release，再调用一次就是重复释放。和 lane_acquire 一样，任何线程都可以调用。

- 参数：
    - lease : `uint64`
- 返回值类型：`(bool, error)`
- 对应槽位：[`lane_release`](../cpp/crossmod.md#lane_release)

### `Raw.LaneList` {#Raw.LaneList}

```go
func (RawAPI) LaneList() ([]string, error)
```

调用 `lane_list` 槽位。

所有快速通道，以 JSON 数组给出：`[{"name":…,"mod":…,"fingerprint":"0x…","protocol":1,"leases":N,"alive":true}]`

- 返回值类型：`([]string, error)`
- 对应槽位：[`lane_list`](../cpp/crossmod.md#lane_list)

### `Raw.ServiceCaller` {#Raw.ServiceCaller}

```go
func (RawAPI) ServiceCaller() ([]string, error)
```

调用 `service_caller` 槽位。

正在运行的这个服务回调，是谁调用的。

- 返回值类型：`([]string, error)`
- 对应槽位：[`service_caller`](../cpp/crossmod.md#service_caller)

### `Raw.ServiceCallBound` {#Raw.ServiceCallBound}

```go
func (RawAPI) ServiceCallBound(name string, owner string, registration uint64, request string) ([]string, int32, error)
```

调用 `service_call_bound` 槽位。

与 service_call 相同，但在同一把锁内解析名字，并核对提供方的清单名和注册 ID。端点过期或不匹配时
 返回 NOT_FOUND。

- 参数：
    - name : `string`
    - owner : `string`
    - registration : `uint64`
    - request : `string`
- 返回值类型：`([]string, int32, error)`
- 对应槽位：[`service_call_bound`](../cpp/crossmod.md#service_call_bound)

### `Raw.ScriptEventSend` {#Raw.ScriptEventSend}

```go
func (RawAPI) ScriptEventSend(id string, message string) (int32, error)
```

调用 `script_event_send` 槽位。

以服务器的身份触发脚本事件 `id`，附带文字 `message`：所有行为包的脚本都能在 system.afterEvents.scriptEventReceive 里听到，来源类型是 Server。`id` 要带命名空间，例如 "mypack:hello"。`message` 原样送达；/scriptevent 触发的是同一个事件，但会展开文字里的选择器，而且没有开启作弊时会被拒绝。
返回引擎里有多少个脚本事件监听者收到了它；没有服务端存档，或者 id 没有命名空间时是 -1。脚本引擎整个只算一个监听者，所有脚本共用，所以这个数不代表有脚本订阅了：需要确认的 mod，让自己的行为包回一句。只能在服务器线程调用。

- 参数：
    - id : `string`
    - message : `string`
- 返回值类型：`(int32, error)`
- 对应槽位：[`script_event_send`](../cpp/crossmod.md#script_event_send)

## 注册表 {#raw-registry}

### `Raw.RegistryList` {#Raw.RegistryList}

```go
func (RawAPI) RegistryList(kind int32) ([]string, bool, error)
```

调用 `registry_list` 槽位。

通过 `sink` 列出引擎的某一个注册表，每一项一个 JSON 对象，顺序不定。`kind` 是某个 `PIER_REGISTRY_*` 值。

- 参数：
    - kind : `int32`
- 返回值类型：`([]string, bool, error)`
- 对应槽位：[`registry_list`](../cpp/registry.md#registry_list)
