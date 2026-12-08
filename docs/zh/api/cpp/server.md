# 服务器、刻与系统信息

??? note "abi.h 里的分节说明"

    **核心槽位，从 ABI v1 起就有（`the core slots, present since ABI v1`）**

    **§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）**

    **追加：刻的统计（`Appended: tick statistics`）**

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    在服务器线程读取世界快照。成功时回调一次，返回一个 UTF-8 JSON 值；世界或区块不可用、参数无效或回调为空时返回假。区块查询不会触发加载，快照独立于后续世界变化。

## 槽位 {#slots}

### `get_current_tick` {#get_current_tick}

```c
uint64_t (*get_current_tick)(void);
```

当前的服务器刻（`Level::getCurrentTick()` 里的 tickID）。世界还没就绪时返回 0。只能在服务器线程调用。

- 调用形式：`api->get_current_tick()`
- 返回值类型：`uint64_t`
- 所在分节：核心槽位，从 ABI v1 起就有（`the core slots, present since ABI v1`）
- 表内序号：第 9 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Host::current_tick`](../rust/host.md#Host.current_tick)
    - Go：[`CurrentTick`](../go/server.md#CurrentTick)、[`Raw.GetCurrentTick`](../go/raw.md#Raw.GetCurrentTick)
    - Zig：[`server.currentTick`](../zig/server.md#server.currentTick)

### `get_tick_delta_time` {#get_tick_delta_time}

```c
double (*get_tick_delta_time)(void);
```

上一帧实际经过的时间，单位秒（`mTickDeltaTime`；20 TPS 时是 0.05）。它包含服务器为维持 20 Hz 插入的休眠，所以它和计算一刻所花的时间是两回事，它的倒数也不能当刻率用：它只是帧率的一个带噪声的样本。要 TPS 和 MSPT，请用 `get_tps` 和 `get_mspt`。取不到时返回 -1.0。只能在服务器线程调用。

- 调用形式：`api->get_tick_delta_time()`
- 返回值类型：`double`
- 所在分节：核心槽位，从 ABI v1 起就有（`the core slots, present since ABI v1`）
- 表内序号：第 10 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::tick_delta_time`](../rust/server.md#Server.tick_delta_time)
    - Go：[`TickDeltaTime`](../go/server.md#TickDeltaTime)、[`Raw.GetTickDeltaTime`](../go/raw.md#Raw.GetTickDeltaTime)
    - Zig：[`server.tickDeltaTime`](../zig/server.md#server.tickDeltaTime)

### `get_player_count` {#get_player_count}

```c
int32_t (*get_player_count)(void);
```

当前连接的玩家数（`Level::getActivePlayerCount()`）。只能在服务器线程调用。

- 调用形式：`api->get_player_count()`
- 返回值类型：`int32_t`
- 所在分节：核心槽位，从 ABI v1 起就有（`the core slots, present since ABI v1`）
- 表内序号：第 11 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Host::player_count`](../rust/host.md#Host.player_count)
    - Go：[`PlayerCount`](../go/server.md#PlayerCount)、[`Raw.GetPlayerCount`](../go/raw.md#Raw.GetPlayerCount)
    - Zig：[`server.playerCount`](../zig/server.md#server.playerCount)

### `get_sim_paused` {#get_sim_paused}

```c
bool (*get_sim_paused)(void);
```

模拟当前是否暂停（`Level::getSimPaused()`）。只能在服务器线程调用。

- 调用形式：`api->get_sim_paused()`
- 返回值类型：`bool`
- 所在分节：核心槽位，从 ABI v1 起就有（`the core slots, present since ABI v1`）
- 表内序号：第 12 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::is_sim_paused`](../rust/server.md#Server.is_sim_paused)
    - Go：[`SimPaused`](../go/server.md#SimPaused)、[`Raw.GetSimPaused`](../go/raw.md#Raw.GetSimPaused)
    - Zig：[`server.isSimPaused`](../zig/server.md#server.isSimPaused)

### `sys_info_str` {#sys_info_str}

```c
bool (*sys_info_str)(int32_t prop, void* ctx, PierStrSink sink);
```

!!! note "分组说明"

    系统信息：线程安全（只是普通的操作系统调用）。

- 调用形式：`api->sys_info_str(prop, ctx, sink)`
- 参数：
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 68 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Host::sys_info`](../rust/host.md#Host.sys_info)、[`Host::process_id`](../rust/host.md#Host.process_id)、[`Host::os_name`](../rust/host.md#Host.os_name)、[`Host::os_version`](../rust/host.md#Host.os_version)、[`Host::locale`](../rust/host.md#Host.locale)、[`Host::local_time`](../rust/host.md#Host.local_time)
    - Go：[`SystemOsName`](../go/server.md#SystemOsName)、[`SystemOsVersion`](../go/server.md#SystemOsVersion)、[`SystemLocale`](../go/server.md#SystemLocale)、[`SystemLocalTime`](../go/server.md#SystemLocalTime)、[`SystemProcessId`](../go/server.md#SystemProcessId)、[`Raw.SysInfoStr`](../go/raw.md#Raw.SysInfoStr)
    - Zig：[`props.sysOsName`](../zig/server.md#props.sysOsName)、[`props.sysOsVersion`](../zig/server.md#props.sysOsVersion)、[`props.sysLocale`](../zig/server.md#props.sysLocale)、[`props.sysLocalTime`](../zig/server.md#props.sysLocalTime)、[`props.sysProcessId`](../zig/server.md#props.sysProcessId)

### `sys_get_env` {#sys_get_env}

```c
bool (*sys_get_env)(PierStr name, void* ctx, PierStrSink sink);
```

!!! note "分组说明"

    系统信息：线程安全（只是普通的操作系统调用）。

- 调用形式：`api->sys_get_env(name, ctx, sink)`
- 参数：
    - name : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 69 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Host::env`](../rust/host.md#Host.env)
    - Go：[`Env`](../go/server.md#Env)、[`Raw.SysGetEnv`](../go/raw.md#Raw.SysGetEnv)
    - Zig：[`server.env`](../zig/server.md#server.env)

### `sys_set_env` {#sys_set_env}

```c
bool (*sys_set_env)(PierStr name, PierStr value);
```

!!! note "分组说明"

    系统信息：线程安全（只是普通的操作系统调用）。

- 调用形式：`api->sys_set_env(name, value)`
- 参数：
    - name : `PierStr`
    - value : `PierStr`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 70 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Host::set_env`](../rust/host.md#Host.set_env)
    - Go：[`SetEnv`](../go/server.md#SetEnv)、[`Raw.SysSetEnv`](../go/raw.md#Raw.SysSetEnv)
    - Zig：[`server.setEnv`](../zig/server.md#server.setEnv)

### `sys_is_wine` {#sys_is_wine}

```c
bool (*sys_is_wine)(void);
```

!!! note "分组说明"

    系统信息：线程安全（只是普通的操作系统调用）。

- 调用形式：`api->sys_is_wine()`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 71 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Host::try_is_wine`](../rust/host.md#Host.try_is_wine)、[`Host::is_wine`](../rust/host.md#Host.is_wine)
    - Go：[`IsWine`](../go/server.md#IsWine)、[`Raw.SysIsWine`](../go/raw.md#Raw.SysIsWine)
    - Zig：[`server.isWine`](../zig/server.md#server.isWine)

### `server_info_str` {#server_info_str}

```c
bool (*server_info_str)(int32_t prop, void* ctx, PierStrSink sink);
```

!!! note "分组说明"

    服务器和世界级别的设置。

- 调用形式：`api->server_info_str(prop, ctx, sink)`
- 参数：
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 77 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Host::server_info`](../rust/host.md#Host.server_info)、[`Host::protocol_version`](../rust/host.md#Host.protocol_version)、[`Host::level_protocol_version`](../rust/host.md#Host.level_protocol_version)、[`Host::game_sem_version`](../rust/host.md#Host.game_sem_version)、[`Host::loader_version`](../rust/host.md#Host.loader_version)、[`Host::level_name`](../rust/host.md#Host.level_name) 等，共 11 个
    - Go：[`ServerBdsVersion`](../go/server.md#ServerBdsVersion)、[`ServerProtocolVersion`](../go/server.md#ServerProtocolVersion)、[`ServerLevelProtocolVersion`](../go/server.md#ServerLevelProtocolVersion)、[`ServerGameSemVersion`](../go/server.md#ServerGameSemVersion)、[`ServerLoaderVersion`](../go/server.md#ServerLoaderVersion)、[`ServerLevelName`](../go/server.md#ServerLevelName) 等，共 11 个
    - Zig：[`props.srvBdsVersion`](../zig/server.md#props.srvBdsVersion)、[`props.srvProtocolVersion`](../zig/server.md#props.srvProtocolVersion)、[`props.srvLevelProtocolVersion`](../zig/server.md#props.srvLevelProtocolVersion)、[`props.srvGameSemVersion`](../zig/server.md#props.srvGameSemVersion)、[`props.srvLoaderVersion`](../zig/server.md#props.srvLoaderVersion)、[`props.srvLevelName`](../zig/server.md#props.srvLevelName) 等，共 10 个

### `tick_freeze` {#tick_freeze}

```c
bool (*tick_freeze)(bool on);
```

!!! note "分组说明"

    控制刻的推进（追加的槽位，受 `struct_size` 约束）。实现方式是 bridge 在 `Level::tick` 上挂一个钩子：第一次调用控制接口时才安装，装上以后一直留着，空闲时每帧多一次可以预测的分支。一直留着的原因是，控制调用可能来自正在刻**内部**执行的命令处理函数，在那里卸下钩子并不安全。只能在服务器线程调用。

    冻结期间，生物、方块、红石和时间都停下；玩家仍然可以移动和聊天，因为移动由客户端决定，网络在关卡的刻之外运行。

- 调用形式：`api->tick_freeze(on)`
- 参数：
    - on : `bool`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 80 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::set_tick_freeze`](../rust/server.md#Server.set_tick_freeze)
    - Go：[`SetTickFreeze`](../go/server.md#SetTickFreeze)、[`Raw.TickFreeze`](../go/raw.md#Raw.TickFreeze)
    - Zig：[`server.setTickFreeze`](../zig/server.md#server.setTickFreeze)

### `tick_step` {#tick_step}

```c
bool (*tick_step)(uint32_t n);
```

!!! note "分组说明"

    控制刻的推进（追加的槽位，受 `struct_size` 约束）。实现方式是 bridge 在 `Level::tick` 上挂一个钩子：第一次调用控制接口时才安装，装上以后一直留着，空闲时每帧多一次可以预测的分支。一直留着的原因是，控制调用可能来自正在刻**内部**执行的命令处理函数，在那里卸下钩子并不安全。只能在服务器线程调用。

    冻结期间，生物、方块、红石和时间都停下；玩家仍然可以移动和聊天，因为移动由客户端决定，网络在关卡的刻之外运行。

只在冻结时有效：额外排入正好 n 帧。没有冻结或 n == 0 时返回 false。

- 调用形式：`api->tick_step(n)`
- 参数：
    - n : `uint32_t`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 81 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::step_ticks`](../rust/server.md#Server.step_ticks)
    - Go：[`StepTicks`](../go/server.md#StepTicks)、[`Raw.TickStep`](../go/raw.md#Raw.TickStep)
    - Zig：[`server.stepTicks`](../zig/server.md#server.stepTicks)

### `tick_warp` {#tick_warp}

```c
bool (*tick_warp)(double factor);
```

!!! note "分组说明"

    控制刻的推进（追加的槽位，受 `struct_size` 约束）。实现方式是 bridge 在 `Level::tick` 上挂一个钩子：第一次调用控制接口时才安装，装上以后一直留着，空闲时每帧多一次可以预测的分支。一直留着的原因是，控制调用可能来自正在刻**内部**执行的命令处理函数，在那里卸下钩子并不安全。只能在服务器线程调用。

    冻结期间，生物、方块、红石和时间都停下；玩家仍然可以移动和聊天，因为移动由客户端决定，网络在关卡的刻之外运行。

0 < factor <= 100。小数表示慢动作（用累加器实现），1.0 恢复正常。

- 调用形式：`api->tick_warp(factor)`
- 参数：
    - factor : `double`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 82 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::set_tick_warp`](../rust/server.md#Server.set_tick_warp)
    - Go：[`SetTickWarp`](../go/server.md#SetTickWarp)、[`Raw.TickWarp`](../go/raw.md#Raw.TickWarp)
    - Zig：[`server.setTickWarp`](../zig/server.md#server.setTickWarp)

### `profile_begin` {#profile_begin}

```c
bool (*profile_begin)(uint32_t ticks);
```

!!! note "分组说明"

    按子系统统计 MSPT 的分析器（追加的槽位，受 `struct_size` 约束）。实现是五个计时钩子（Level 和 Dimension 的刻、红石、区块的方块刻、方块实体），第一次调用 `profile_begin` 时才安装，之后一直留着。同一时间只有一个采样窗口。只能在服务器线程调用。

开启一个长度为 `ticks` 个关卡刻（1 到 12000）的采样窗口。为 0、太大，或者已经在采样时返回 false。

- 调用形式：`api->profile_begin(ticks)`
- 参数：
    - ticks : `uint32_t`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 83 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::begin_profile`](../rust/server.md#Server.begin_profile)
    - Go：[`BeginProfile`](../go/server.md#BeginProfile)、[`Raw.ProfileBegin`](../go/raw.md#Raw.ProfileBegin)
    - Zig：[`server.beginProfile`](../zig/server.md#server.beginProfile)

### `profile_take` {#profile_take}

```c
bool (*profile_take)(void* ctx, PierStrSink sink);
```

!!! note "分组说明"

    按子系统统计 MSPT 的分析器（追加的槽位，受 `struct_size` 约束）。实现是五个计时钩子（Level 和 Dimension 的刻、红石、区块的方块刻、方块实体），第一次调用 `profile_begin` 时才安装，之后一直留着。同一时间只有一个采样窗口。只能在服务器线程调用。

取回已经完成的报告。还在采样或者没有开启窗口时返回 false；每个窗口正好返回一次 true，并通过输出回调给出一份 SNBT 报告：

```text
{ticks:N, buckets:{level_tick:{us,calls}, dimension_tick:{…}, redstone:{…},
 chunk_blocks:{…}, block_entities:{…}}}
```

各个桶的时间是**包含**关系（子系统之间有嵌套），请并排对照着看，不要相加。

`chunk_blocks` 统计的是清空区块待处理方块刻队列的时间，计划刻和随机刻两个队列都算，所有区块加在一起。区块在清空队列前后做的其他工作不在这个桶里，所以这个数是方块刻耗时的下限，并非全部。`calls` 统计的是清空队列的次数，一个正在运行刻的区块贡献两次。

- 调用形式：`api->profile_take(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 84 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::take_detailed_profile`](../rust/server.md#Server.take_detailed_profile)、[`Server::take_profile`](../rust/server.md#Server.take_profile)
    - Go：[`TakeProfile`](../go/server.md#TakeProfile)、[`Raw.ProfileTake`](../go/raw.md#Raw.ProfileTake)
    - Zig：[`server.takeProfile`](../zig/server.md#server.takeProfile)

### `get_tps` {#get_tps}

```c
double (*get_tps)(int32_t window_seconds);
```

最近 `window_seconds` 秒（1 到 60，超出会被截断）的实际时间里，每秒运行的刻数：真正运行过的 `Level::tick` 次数除以经过的时间。刻加速时（读数高于 20）、刻冻结时（读数为 0）和卡顿时（读数低于 20）都是准确的。第一帧还没采样时返回 -1.0。只能在服务器线程调用。

- 调用形式：`api->get_tps(window_seconds)`
- 参数：
    - window_seconds : `int32_t`
- 返回值类型：`double`
- 所在分节：追加：刻的统计（`Appended: tick statistics`）
- 表内序号：第 186 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::tps`](../rust/server.md#Server.tps)、[`Server::tps_over`](../rust/server.md#Server.tps_over)
    - Go：[`Tps`](../go/server.md#Tps)、[`Raw.GetTps`](../go/raw.md#Raw.GetTps)
    - Zig：[`server.tps`](../zig/server.md#server.tps)、[`server.tpsOver`](../zig/server.md#server.tpsOver)

### `get_mspt` {#get_mspt}

```c
double (*get_mspt)(int32_t window_seconds);
```

最近 `window_seconds` 秒（1 到 60，超出范围会被截断）里，每一刻在 `Level::tick` 内花费的毫秒数的平均值。这是服务器计算所用的时间，不含帧与帧之间空闲的休眠；健康的服务器读数是几毫秒，只有满负荷时才接近 50。窗口内一刻都没有运行时返回 -1.0。只能在服务器线程调用。

- 调用形式：`api->get_mspt(window_seconds)`
- 参数：
    - window_seconds : `int32_t`
- 返回值类型：`double`
- 所在分节：追加：刻的统计（`Appended: tick statistics`）
- 表内序号：第 187 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::mspt`](../rust/server.md#Server.mspt)、[`Server::mspt_over`](../rust/server.md#Server.mspt_over)
    - Go：[`Mspt`](../go/server.md#Mspt)、[`Raw.GetMspt`](../go/raw.md#Raw.GetMspt)
    - Zig：[`server.mspt`](../zig/server.md#server.mspt)、[`server.msptOver`](../zig/server.md#server.msptOver)

### `get_mods_root` {#get_mods_root}

```c
bool (*get_mods_root)(void* ctx, PierStrSink sink);
```

返回模组根目录路径，如 Windows 上的 "C:\BDS\mods"。这是 LeviLamina 加载模组的目录（ll::mod::getModsRoot()）。回调为空时返回 false。

- 调用形式：`api->get_mods_root(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 219 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Host::mods_root`](../rust/host.md#Host.mods_root)
    - Go：[`ModsRoot`](../go/server.md#ModsRoot)、[`Raw.GetModsRoot`](../go/raw.md#Raw.GetModsRoot)

### `list_loaded_mods` {#list_loaded_mods}

```c
bool (*list_loaded_mods)(void* ctx, PierStrSink sink);
```

枚举当前所有已加载的 Pier 子模组。对每个模组调用回调，传入 SNBT 格式的信息：{name:"mod_name",version:"1.0.0",dir:"C:/BDS/mods/mod_name"}。回调为空时返回 false。

- 调用形式：`api->list_loaded_mods(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 220 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Host::loaded_mods`](../rust/host.md#Host.loaded_mods)
    - Go：[`LoadedMods`](../go/server.md#LoadedMods)、[`Raw.ListLoadedMods`](../go/raw.md#Raw.ListLoadedMods)

### `simulation_clock` {#simulation_clock}

```c
bool (*simulation_clock)(float* scale, float* stepping);
```

在服务器线程读取引擎模拟计时器的倍率和剩余步数。

- 调用形式：`api->simulation_clock(scale, stepping)`
- 参数：
    - scale : `float*`
    - stepping : `float*`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 227 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::simulation_clock`](../rust/server.md#Server.simulation_clock)

### `simulation_set_scale` {#simulation_set_scale}

```c
bool (*simulation_set_scale)(float scale);
```

设置引擎模拟倍率。零表示停止模拟时间推进，暂停开关独立生效。

- 调用形式：`api->simulation_set_scale(scale)`
- 参数：
    - scale : `float`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 228 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::set_simulation_scale`](../rust/server.md#Server.set_simulation_scale)
    - Go：[`Raw.SimulationSetScale`](../go/raw.md#Raw.SimulationSetScale)

### `simulation_set_paused` {#simulation_set_paused}

```c
bool (*simulation_set_paused)(bool paused);
```

设置引擎模拟的暂停开关。

- 调用形式：`api->simulation_set_paused(paused)`
- 参数：
    - paused : `bool`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 229 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::set_simulation_paused`](../rust/server.md#Server.set_simulation_paused)
    - Go：[`Raw.SimulationSetPaused`](../go/raw.md#Raw.SimulationSetPaused)

### `simulation_step` {#simulation_step}

```c
bool (*simulation_step)(int32_t ticks);
```

将模拟计时器的剩余步数设置为指定的正整数刻数。

- 调用形式：`api->simulation_step(ticks)`
- 参数：
    - ticks : `int32_t`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 230 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::step_simulation`](../rust/server.md#Server.step_simulation)
    - Go：[`Raw.SimulationStep`](../go/raw.md#Raw.SimulationStep)

### `profile_begin_detailed` {#profile_begin_detailed}

```c
bool (*profile_begin_detailed)(uint32_t ticks);
```

开始采样每刻时长、区块及队列耗时、实体名称与子系统总耗时。通过同一个 profile_take 槽读取结果。

- 调用形式：`api->profile_begin_detailed(ticks)`
- 参数：
    - ticks : `uint32_t`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 237 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::begin_detailed_profile`](../rust/server.md#Server.begin_detailed_profile)
    - Go：[`Raw.ProfileBeginDetailed`](../go/raw.md#Raw.ProfileBeginDetailed)

### `set_block_tick_limit` {#set_block_tick_limit}

```c
bool (*set_block_tick_limit)(PierModHandle mod, int32_t limit);
```

覆盖每次排空方块队列的最大条目数。非负上限只允许一个模组持有；传入 -1 或卸载持有者可恢复原版设置。

- 调用形式：`api->set_block_tick_limit(mod, limit)`
- 参数：
    - mod : `PierModHandle`
    - limit : `int32_t`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 238 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::set_block_tick_limit`](../rust/server.md#Server.set_block_tick_limit)
    - Go：[`Raw.SetBlockTickLimit`](../go/raw.md#Raw.SetBlockTickLimit)

### `last_server_tick_ns` {#last_server_tick_ns}

```c
uint64_t (*last_server_tick_ns)(void);
```

引擎性能分析器记录的上一次服务器刻时长，单位为纳秒。

- 调用形式：`api->last_server_tick_ns()`
- 返回值类型：`uint64_t`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 249 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::last_tick_duration`](../rust/server.md#Server.last_tick_duration)
    - Go：[`Raw.LastServerTickNs`](../go/raw.md#Raw.LastServerTickNs)

### `profile_begin_detailed_with` {#profile_begin_detailed_with}

```c
bool (*profile_begin_detailed_with)(PierModHandle mod, uint32_t ticks, bool omit_first_chunk_spawn);
```

在服务端采样 1 到 12000 个游戏刻。采样器繁忙或窗口长度无效时返回 false。omit_first_chunk_spawn 为 true 时，每个采样区块每刻跳过第一次刷怪调用，并从此处计时到下一次队列处理。窗口结束或调用方卸载后恢复正常刷怪。报告中的 queue_peaks 按队首方块所在维度和区块给出 dim、x、z 和峰值 entries。在服务端线程调用 profile_take 读取结果。

- 调用形式：`api->profile_begin_detailed_with(mod, ticks, omit_first_chunk_spawn)`
- 参数：
    - mod : `PierModHandle`
    - ticks : `uint32_t`
    - omit_first_chunk_spawn : `bool`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 254 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`Server::profile_without_chunk_spawning`](../rust/server.md#Server.profile_without_chunk_spawning)
    - Go：[`Raw.ProfileBeginDetailedWith`](../go/raw.md#Raw.ProfileBeginDetailedWith)

### `engine_listen` {#engine_listen}

```c
uint64_t (*engine_listen)(PierModHandle mod, int32_t point, PierEngineCb callback, void* user);
```

独占注册一个引擎介入点，直到释放或模组卸载。零表示忙碌或不可用，未处理的调用使用原版行为。点位 1 为推挤（输入 PierEnginePush，返回是否放行），2 为可见度（PierVisibilityQuery，浮点覆盖值），3 为电路（PierCircuitLink，是否保留），4 为广播收件人（PierPacketRecipient，是否纳入），5 为网络更新（uint64_t 策略标识，是否延迟），6 为玩家迭代（PierPlayerIteration，是否采用快照），7 为区块选择（PierChunkChoice，输出 PierChunkSelection），8 为随机刻（PierRandomTickAccess，无输出），9 为区块发布（PierPublishedChunk，是否暂存），10 为路标组（PierWaypointGroup，是否运行），11 为路标样式（PierWaypointView，输出 PierWaypointStyle），12 为定位配对（PierLocatorPair，是否跳过），13 为帧边界（PierFrameBoundary，无输出）。多个引擎线程可能同时调用。服务端线程之外只使用回调借用的操作。

- 调用形式：`api->engine_listen(mod, point, callback, user)`
- 参数：
    - mod : `PierModHandle`
    - point : `int32_t`
    - callback : `PierEngineCb`
    - user : `void*`
- 返回值类型：`uint64_t`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 264 个槽位（从 0 数起）

### `engine_unlisten` {#engine_unlisten}

```c
bool (*engine_unlisten)(PierModHandle mod, uint64_t id);
```

释放调用方持有的引擎注册。已开始的回调可以完成；未知 ID 返回 false。

- 调用形式：`api->engine_unlisten(mod, id)`
- 参数：
    - mod : `PierModHandle`
    - id : `uint64_t`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 265 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`EngineHook::close`](../rust/engine.md#EngineHook.close)
    - Go：[`Raw.EngineUnlisten`](../go/raw.md#Raw.EngineUnlisten)

### `chunk_cache_limits` {#chunk_cache_limits}

```c
bool (*chunk_cache_limits)(uint32_t* blending, uint32_t* existence);
```

读取两种原生缓存的条目上限。宿主无法识别任一阈值时返回 false。

- 调用形式：`api->chunk_cache_limits(blending, existence)`
- 参数：
    - blending : `uint32_t*`
    - existence : `uint32_t*`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 266 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`game::engine::chunk_cache_limits`](../rust/engine.md#fn.chunk_cache_limits)
    - Go：[`Raw.ChunkCacheLimits`](../go/raw.md#Raw.ChunkCacheLimits)

### `chunk_cache_override` {#chunk_cache_override}

```c
bool (*chunk_cache_override)(PierModHandle mod, uint32_t blending, uint32_t existence, bool restore);
```

同时覆盖两种缓存容量。恢复时释放所有权并写回原值。阈值不可用、所有权冲突或参数无效时返回 false。

- 调用形式：`api->chunk_cache_override(mod, blending, existence, restore)`
- 参数：
    - mod : `PierModHandle`
    - blending : `uint32_t`
    - existence : `uint32_t`
    - restore : `bool`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 267 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`SettingOverride::restore`](../rust/engine.md#SettingOverride.restore)、[`game::engine::override_chunk_cache_limits`](../rust/engine.md#fn.override_chunk_cache_limits)
    - Go：[`Raw.ChunkCacheOverride`](../go/raw.md#Raw.ChunkCacheOverride)

### `worker_backlog` {#worker_backlog}

```c
bool (*worker_backlog)(float* seconds);
```

读取异步工作池的积压等待阈值，单位为秒。工作池不可用时返回 false。

- 调用形式：`api->worker_backlog(seconds)`
- 参数：
    - seconds : `float*`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 268 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`game::engine::worker_backlog`](../rust/engine.md#fn.worker_backlog)

### `worker_backlog_override` {#worker_backlog_override}

```c
bool (*worker_backlog_override)(PierModHandle mod, float seconds, bool restore);
```

设置有限的非负积压阈值，或恢复调用方持有的覆盖。卸载会释放所有权。工作池或所有权不可用时返回 false。

- 调用形式：`api->worker_backlog_override(mod, seconds, restore)`
- 参数：
    - mod : `PierModHandle`
    - seconds : `float`
    - restore : `bool`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 269 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`SettingOverride::restore`](../rust/engine.md#SettingOverride.restore)、[`game::engine::override_worker_backlog`](../rust/engine.md#fn.override_worker_backlog)
    - Go：[`Raw.WorkerBacklogOverride`](../go/raw.md#Raw.WorkerBacklogOverride)

### `map_entity_trackers` {#map_entity_trackers}

```c
bool (*map_entity_trackers)(void* ctx, PierStrSink sink);
```

以 JSON 数组列出实体追踪键，每项为地图 ID 和实体 ID。没有服务端世界或接收回调时返回 false。

- 调用形式：`api->map_entity_trackers(ctx, sink)`
- 参数：
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 270 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`game::engine::map_trackers`](../rust/engine.md#fn.map_trackers)
    - Go：[`Raw.MapEntityTrackers`](../go/raw.md#Raw.MapEntityTrackers)

### `map_remove_entity_trackers` {#map_remove_entity_trackers}

```c
int64_t (*map_remove_entity_trackers)(PierActorId actor, bool single_map, int64_t map_id);
```

通过地图管理器移除匹配的实体追踪键。single_map 为真时只检查 map_id。返回移除数，世界不可用时返回 -1。

- 调用形式：`api->map_remove_entity_trackers(actor, single_map, map_id)`
- 参数：
    - actor : `PierActorId`
    - single_map : `bool`
    - map_id : `int64_t`
- 返回值类型：`int64_t`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 271 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Rust：[`game::engine::remove_map_trackers`](../rust/engine.md#fn.remove_map_trackers)
    - Go：[`Raw.MapRemoveEntityTrackers`](../go/raw.md#Raw.MapRemoveEntityTrackers)

## 类型 {#types}

### `PierEngineVec3` {#PierEngineVec3}

```c
typedef struct PierEngineVec3
{
    float x, y, z;
} PierEngineVec3;
```

引擎回调中的世界坐标。

### `PierChunkPos` {#PierChunkPos}

```c
typedef struct PierChunkPos
{
    int32_t x, z;
} PierChunkPos;
```

水平方向的区块坐标。

### `PierEngineCell` {#PierEngineCell}

```c
typedef struct PierEngineCell
{
    int32_t x, y, z;
} PierEngineCell;
```

整数方块坐标。

### `PierEnginePush` {#PierEnginePush}

```c
typedef struct PierEnginePush
{
    PierActorId owner, other;
    PierEngineVec3 delta;
    bool vector_push, owner_is_player, other_is_player, self_only;
} PierEnginePush;
```

一次实体推挤。vector_push 为真时 delta 是冲量，否则 other 标识另一个实体。

### `PierVisibilityQuery` {#PierVisibilityQuery}

```c
typedef struct PierVisibilityQuery
{
    int32_t dimension;
    PierEngineVec3 center, min, max;
    float result;
} PierVisibilityQuery;
```

可见度查询。查询前 result 为负数，原版计算完成后为计算结果。

### `PierCircuitLink` {#PierCircuitLink}

```c
typedef struct PierCircuitLink
{
    PierEngineCell source, target;
    bool present, pending_add;
} PierCircuitLink;
```

一个待更新电路以及位于 target 的关联组件。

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

一个候选数据包收件人。回调前已排除原调用指定的玩家。

### `PierPlayerIteration` {#PierPlayerIteration}

```c
typedef struct PierPlayerIteration
{
    int32_t dimension;
    bool counting;
} PierPlayerIteration;
```

玩家遍历或计数请求。仅遍历时使用 dimension。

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

一次区块选择。source 标识存活的区块源，世界关闭后标识可能被复用。copy_keys 最多写入 capacity 个坐标，返回当前映射大小。next_index 从原生生成器取数。两者只可在本次回调的线程上使用。

### `PierChunkSelection` {#PierChunkSelection}

```c
typedef struct PierChunkSelection
{
    int32_t action;
    PierChunkPos position;
} PierChunkSelection;
```

action 为 0 时使用原版选择，为 1 时返回空结果，为 2 时按坐标查找已加载区块。

### `PierTickLocation` {#PierTickLocation}

```c
typedef struct PierTickLocation
{
    uint32_t subchunk;
    uint16_t index;
} PierTickLocation;
```

一个预取目标。index 用三个四位字段依次编码 x、z 和 y。

### `PierRandomTickAccess` {#PierRandomTickAccess}

```c
typedef struct PierRandomTickAccess
{
    uint32_t seed, layers, speed;
    void* context;
    void (*prefetch)(void* context, const PierTickLocation* locations, size_t count);
} PierRandomTickAccess;
```

刷怪回调完成后的区块。读取种子不会推进生成器。prefetch 分阶段读取指定的局部索引；上下文和函数仅在本次回调内有效。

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

发布器中的活动或暂存区块。state 为 0 表示不在视图内，1 表示正在加载，2 表示可以发送。

### `PierWaypointGroup` {#PierWaypointGroup}

```c
typedef struct PierWaypointGroup
{
    PierActorId viewer;
    bool unchanged, missing_player;
} PierWaypointGroup;
```

管理器当前的定位栏状态，以及是否有存活玩家尚无路标。

### `PierWaypointTexture` {#PierWaypointTexture}

```c
typedef struct PierWaypointTexture
{
    int32_t lower, upper;
    bool bounded;
    float width, height;
} PierWaypointTexture;
```

一个距离区间及其原生图标尺寸。没有上界时区间向上开放。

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

针对一个观察者的路标更新。纹理列表只在回调期间有效。

### `PierWaypointStyle` {#PierWaypointStyle}

```c
typedef struct PierWaypointStyle
{
    int32_t action;
    size_t index;
    bool visible;
} PierWaypointStyle;
```

action 为 0 时使用原版更新，为 1 时清除纹理，为 2 时选择 index 对应的纹理。接管更新后写入可见性，图标尺寸来自所选纹理。

### `PierSentLocation` {#PierSentLocation}

```c
typedef struct PierSentLocation
{
    int32_t kind;
    PierEngineVec3 position;
} PierSentLocation;
```

kind 为 0 表示无记录，1 表示已隐藏，2 表示包含位置。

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

定位阶段 0 为检查，1 为隐藏，2 为全部隐藏完毕，3 为游戏用户离开。后两个阶段没有可调用的上下文。配对期间，should_send 执行原版移动判断，run 在隔离的已发送位置窗口中执行一次原版操作并返回新记录，随后恢复原映射。所有指针只在回调期间有效。

### `PierFrameBoundary` {#PierFrameBoundary}

```c
typedef struct PierFrameBoundary
{
    uint64_t frame, time_ns;
    uint32_t phase;
} PierFrameBoundary;
```

帧边界使用单调时钟。phase 为 0 时开始更新，1 时开始世界刻，2 时完成世界刻，3 时结束更新。没有世界刻的帧只产生 0 和 3。

### `PierEngineCb` {#PierEngineCb}

```c
typedef void (*PierEngineCb)(void* user, const void* input, void* decision);
```

同步引擎回调。engine_listen 的点位决定输入和输出类型。所有对象和嵌套操作只在本次回调期间有效。

## `PierSysInfoProp` {#PierSysInfoProp}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_SYS_OS_NAME"></span>`PIER_SYS_OS_NAME` | `0` | 取自 `sys_utils::getSystemName` |
| <span id="PIER_SYS_OS_VERSION"></span>`PIER_SYS_OS_VERSION` | `1` | 取自 `sys_utils::getSystemVersion`，返回字符串 |
| <span id="PIER_SYS_LOCALE"></span>`PIER_SYS_LOCALE` | `2` | 取自 `sys_utils::getSystemLocaleCode` |
| <span id="PIER_SYS_LOCAL_TIME"></span>`PIER_SYS_LOCAL_TIME` | `3` | 取自 `sys_utils::getLocalTime`，返回 SNBT `{year,month,day,hour,minute,second,ms}` |
| <span id="PIER_SYS_PROCESS_ID"></span>`PIER_SYS_PROCESS_ID` | `4` | 服务端进程的 id |

## `PierServerInfoProp` {#PierServerInfoProp}

`server_info_str` 的键。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_SRV_BDS_VERSION"></span>`PIER_SRV_BDS_VERSION` | `0` | 正在运行的游戏版本字符串。 |
| <span id="PIER_SRV_PROTOCOL_VERSION"></span>`PIER_SRV_PROTOCOL_VERSION` | `1` | 正在运行的宿主所用的网络协议号。 |
| <span id="PIER_SRV_LEVEL_PROTOCOL_VERSION"></span>`PIER_SRV_LEVEL_PROTOCOL_VERSION` | `2` | 上次写入存档的网络协议号。 |
| <span id="PIER_SRV_GAME_SEM_VERSION"></span>`PIER_SRV_GAME_SEM_VERSION` | `3` | 正在运行的游戏版本，格式为 `major.minor.patch`。 |
| <span id="PIER_SRV_LOADER_VERSION"></span>`PIER_SRV_LOADER_VERSION` | `4` | `ll::getLoaderVersion`，正在运行的 LeviLamina 版本 |
| <span id="PIER_SRV_LEVEL_NAME"></span>`PIER_SRV_LEVEL_NAME` | `5` | `LevelData::mLevelName`，世界名 |
| <span id="PIER_SRV_IS_HARDCORE"></span>`PIER_SRV_IS_HARDCORE` | `6` | `LevelData::mIsHardcore`，"1" 或 "0" |
| <span id="PIER_SRV_WORLD_START_COUNT"></span>`PIER_SRV_WORLD_START_COUNT` | `7` | `LevelData::mWorldStartCount`，世界被打开过的次数 |
| <span id="PIER_SRV_EDUCATION_FEATURES"></span>`PIER_SRV_EDUCATION_FEATURES` | `8` | `LevelData::mEducationFeaturesEnabled`，"1" 或 "0" |
| <span id="PIER_SRV_CURRENT_SERVER_TICK"></span>`PIER_SRV_CURRENT_SERVER_TICK` | `9` | 权威世界的 Level::getCurrentServerTick 返回的十进制刻编号。 |

## `PIER_ENGINE_*` {#PIER_ENGINE_PUSH-group}

| 名称 | 值 | 说明 |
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
