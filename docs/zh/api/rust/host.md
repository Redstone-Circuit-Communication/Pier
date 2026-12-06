# levilamina::runtime::Host · 宿主与任务

宿主和系统本身：不涉及任何游戏概念的能力。

放在这里的标准，是它说的是宿主还是世界。运行状态、把任务交回服务器线程、执行命令、问操作系统叫什么名字，换一个游戏也都成立；玩家、方块和物品就不行。

## `Host` {#Host}

```rust
pub struct Host(/* private */);
```

宿主门面。零大小，可以随意 `Copy`。

- 实现的 trait：`Clone`、`Copy`、`Debug`

### `Host::get` {#Host.get}

```rust
pub fn get() -> Host
```

返回当前宿主的句柄。

- 返回值类型：`Host`

### `Host::gaming_status` {#Host.gaming_status}

```rust
pub fn gaming_status(&self) -> GamingStatus
```

服务器处在哪个阶段。ABI 把它标为线程安全，所以任何线程都可以问。

- 返回值类型：`GamingStatus`
- 对应槽位：[`gaming_status`](../cpp/core.md#gaming_status)

### `Host::schedule` {#Host.schedule}

```rust
pub fn schedule(&self, f: impl FnOnce() + Send + 'static) -> Result<TaskId>
```

在宿主的默认游戏线程运行闭包。客户端宿主使用客户端线程。可以把返回的任务编号传给 [`Host::cancel`](host.md#Host.cancel) 取消任务。

- 参数：
    - f : `impl FnOnce() + Send + 'static`
- 返回值类型：`Result<TaskId>`
- 对应槽位：[`schedule_for`](../cpp/core.md#schedule_for)

### `Host::schedule_on_server` {#Host.schedule_on_server}

```rust
pub fn schedule_on_server(&self, f: impl FnOnce() + Send + 'static) -> Result<TaskId>
```

在当前专用服务器或本地集成服务器的线程上运行闭包。客户端按键回调可以通过它取得服务端的玩家对象，并以该玩家的身份执行命令。只连接远程服务器时返回错误。任务仅在提交时的服务器会话中有效。

- 参数：
    - f : `impl FnOnce() + Send + 'static`
- 返回值类型：`Result<TaskId>`
- 对应槽位：[`schedule_on_server_for`](../cpp/core.md#schedule_on_server_for)

### `Host::schedule_after` {#Host.schedule_after}

```rust
pub fn schedule_after(
        &self,
        delay: std::time::Duration,
        f: impl FnOnce() + Send + 'static,
    ) -> Result<TaskId>
```

同上，但在 `delay` 之后运行。线程安全。

它接收 `Duration`，不接收裸的毫秒数：`schedule_after(5, ...)` 里的 5 是五毫秒还是五秒，只有参数名能回答，而参数名在调用处看不见。把单位放进类型里，调用处自己就带着答案。

ABI 那一侧用毫秒，所以这里换算一次。超过 `u64` 毫秒的时长会被截断到最大值，不会回绕成一个小数字，否则「一年后运行」就成了「立刻运行」。

- 参数：
    - delay : `std::time::Duration`
    - f : `impl FnOnce() + Send + 'static`
- 返回值类型：`Result<TaskId>`
- 对应槽位：[`schedule_after_for`](../cpp/core.md#schedule_after_for)

### `Host::cancel` {#Host.cancel}

```rust
pub fn cancel(&self, task: TaskId) -> bool
```

取消一个还没运行的任务。已经运行过、已经取消过，或者不属于这个模组的票据返回 `false`。

注意取消只是作废票据。闭包本身既不会被调用，也不会在宿主拆除时被释放，要等进程结束才回收。想避免泄漏，就不要在热路径上大量地排任务再取消。

- 参数：
    - task : `TaskId`
- 返回值类型：`bool`
- 对应槽位：[`schedule_cancel`](../cpp/core.md#schedule_cancel)

### `Host::try_pending_tasks` {#Host.try_pending_tasks}

```rust
pub fn try_pending_tasks(&self) -> Result<u32>
```

这个模组名下还有多少任务没运行。适合在 `on_unload` 里断言它为 0：宿主数不出来时返回 `Err`，断言拿到的是一个错误，没有拿到 0。

- 返回值类型：`Result<u32>`
- 对应槽位：[`schedule_pending_count`](../cpp/core.md#schedule_pending_count)

### `Host::pending_tasks` {#Host.pending_tasks}

!!! warning "已弃用（自 26.51.2 起）"

    请用 `try_pending_tasks`：宿主数不出来时，这个函数回答 0，正好能通过它本该把关的那个断言

```rust
pub fn pending_tasks(&self) -> u32
```

这个模组名下还有多少任务没运行；宿主数不出来时返回 0。

- 返回值类型：`u32`
- 对应槽位：[`schedule_pending_count`](../cpp/core.md#schedule_pending_count)

### `Host::execute_command` {#Host.execute_command}

```rust
pub fn execute_command(&self, cmd: &str) -> Result<String>
```

以控制台的身份执行一条命令，返回它的输出。

两种 `Err` 是分开的：缺少槽位，意思是宿主太旧；命令本身执行失败，这时 `success == false`，输出里是错误信息。

- 参数：
    - cmd : `&str`
- 返回值类型：`Result<String>`
- 对应槽位：[`execute_command`](../cpp/commands.md#execute_command)

### `Host::list_events` {#Host.list_events}

```rust
pub fn list_events(&self) -> Vec<String>
```

列出宿主当前能解析的所有事件 id。

订阅失败时打印这份列表，比光秃秃的一句「订阅失败」有用得多（契约 §5.3：日志要回答该怎么办）。

- 返回值类型：`Vec<String>`
- 对应槽位：[`list_events`](../cpp/events.md#list_events)

### `Host::sys_info` {#Host.sys_info}

```rust
pub fn sys_info(&self, prop: i32) -> Result<String>
```

操作系统层面的信息。`prop` 取自 `sys::PIER_SYS_*`。

- 参数：
    - prop : `i32`
- 返回值类型：`Result<String>`
- 对应槽位：[`sys_info_str`](../cpp/server.md#sys_info_str)

### `Host::server_info` {#Host.server_info}

```rust
pub fn server_info(&self, prop: i32) -> Result<String>
```

服务器层面的信息。`prop` 取自 `sys::PIER_SRV_*`。

- 参数：
    - prop : `i32`
- 返回值类型：`Result<String>`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Host::mods_root` {#Host.mods_root}

```rust
pub fn mods_root(&self) -> Result<String>
```

返回 LeviLamina 加载模组所使用的 mods 根目录路径。

 Windows 通常为 `C:\BDS\mods`，Linux 通常为 `/path/to/server/mods`。模组可据此动态拼出自己的目录，避免硬编码 `plugins/` 或 `mods/`。

- 返回值类型：`Result<String>`
- 对应槽位：[`get_mods_root`](../cpp/server.md#get_mods_root)

### `Host::loaded_mods` {#Host.loaded_mods}

```rust
pub fn loaded_mods(&self) -> Result<Vec<LoadedMod>>
```

列出当前已加载的所有 Pier 模组及其名称、版本和目录。

 返回由 `LoadedMod` 结构体组成的向量，供模组在运行时查询其他已加载模组及其位置。

- 返回值类型：`Result<Vec<LoadedMod>>`
- 对应槽位：[`list_loaded_mods`](../cpp/server.md#list_loaded_mods)

### `Host::protocol_version` {#Host.protocol_version}

```rust
pub fn protocol_version(&self) -> Result<u32>
```

返回当前加载器报告的网络协议号。存档记录的协议号见 `Self::level_protocol_version`。

- 返回值类型：`Result<u32>`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Host::level_protocol_version` {#Host.level_protocol_version}

```rust
pub fn level_protocol_version(&self) -> Result<u32>
```

**关卡**最后一次被写入时所用的协议（`LevelData::mNetworkVersion`）。

它说明存档有多旧，和服务器使用的协议无关；把它当成服务器的协议，正是拆出这一对访问函数要防止的错误。

- 返回值类型：`Result<u32>`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Host::game_sem_version` {#Host.game_sem_version}

```rust
pub fn game_sem_version(&self) -> Result<String>
```

以 `major.minor.patch` 格式返回当前游戏版本。

- 返回值类型：`Result<String>`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Host::loader_version` {#Host.loader_version}

```rust
pub fn loader_version(&self) -> Result<String>
```

这个服务端运行的 LeviLamina 的版本。

- 返回值类型：`Result<String>`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Host::process_id` {#Host.process_id}

```rust
pub fn process_id(&self) -> Result<u32>
```

服务端进程的 id。

- 返回值类型：`Result<u32>`
- 对应槽位：[`sys_info_str`](../cpp/server.md#sys_info_str)

### `Host::level_name` {#Host.level_name}

```rust
pub fn level_name(&self) -> Result<String>
```

已加载世界的名字。

- 返回值类型：`Result<String>`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Host::server_tick` {#Host.server_tick}

```rust
pub fn server_tick(&self) -> Result<u64>
```

读取服务端用于玩家交互和 HUD 更新的权威刻编号。

- 返回值类型：`Result<u64>`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Host::is_hardcore` {#Host.is_hardcore}

```rust
pub fn is_hardcore(&self) -> Result<bool>
```

判断当前世界是否启用极限模式规则。

- 返回值类型：`Result<bool>`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Host::world_start_count` {#Host.world_start_count}

```rust
pub fn world_start_count(&self) -> Result<u32>
```

这个世界被打开过的次数。

- 返回值类型：`Result<u32>`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Host::education_features_enabled` {#Host.education_features_enabled}

```rust
pub fn education_features_enabled(&self) -> Result<bool>
```

判断是否启用了教育版功能。

- 返回值类型：`Result<bool>`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Host::bds_version` {#Host.bds_version}

```rust
pub fn bds_version(&self) -> Result<String>
```

BDS 的版本字符串，取自 `Common::getGameVersionString`。

- 返回值类型：`Result<String>`
- 对应槽位：[`server_info_str`](../cpp/server.md#server_info_str)

### `Host::packets` {#Host.packets}

```rust
pub fn packets(&self) -> crate::plugin::packet::Packets
```

返回此宿主的数据包钩子注册表。

- 返回值类型：`crate::plugin::packet::Packets`

### `Host::current_tick` {#Host.current_tick}

```rust
pub fn current_tick(&self) -> Option<u64>
```

宿主支持报告时返回当前服务器刻数。

- 返回值类型：`Option<u64>`
- 对应槽位：[`get_current_tick`](../cpp/server.md#get_current_tick)

### `Host::player_count` {#Host.player_count}

```rust
pub fn player_count(&self) -> Option<i32>
```

宿主支持报告时返回在线玩家数。

- 返回值类型：`Option<i32>`
- 对应槽位：[`get_player_count`](../cpp/server.md#get_player_count)

### `Host::env` {#Host.env}

```rust
pub fn env(&self, name: &str) -> Result<String>
```

读取一个环境变量。

读取失败和读到空字符串，在这里都是同一个空字符串：这个槽位在 ABI 上的失败位只表示宿主没能执行读取，而进程环境里一个存在但为空的变量，和不存在是一样的。

- 参数：
    - name : `&str`
- 返回值类型：`Result<String>`
- 对应槽位：[`sys_get_env`](../cpp/server.md#sys_get_env)

### `Host::set_env` {#Host.set_env}

```rust
pub fn set_env(&self, name: &str, value: &str) -> Result<()>
```

设置一个环境变量。只影响这个进程。

- 参数：
    - name : `&str`
    - value : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`sys_set_env`](../cpp/server.md#sys_set_env)

### `Host::try_is_wine` {#Host.try_is_wine}

```rust
pub fn try_is_wine(&self) -> Result<bool>
```

这个宿主是否运行在 Wine 下；宿主分辨不出来时返回 `Err`。

这个问题值得单独问：有些 Windows API 在 Wine 下的行为和真正的 Windows 不同，症状通常出现在离原因很远的地方。

- 返回值类型：`Result<bool>`
- 对应槽位：[`sys_is_wine`](../cpp/server.md#sys_is_wine)

### `Host::is_wine` {#Host.is_wine}

!!! warning "已弃用（自 26.51.2 起）"

    请用 `try_is_wine`：宿主分辨不出来时，这个函数回答 false

```rust
pub fn is_wine(&self) -> bool
```

这个宿主是否运行在 Wine 下；宿主分辨不出来时返回 `false`。

- 返回值类型：`bool`
- 对应槽位：[`sys_is_wine`](../cpp/server.md#sys_is_wine)

### `Host::os_name` {#Host.os_name}

```rust
pub fn os_name(&self) -> Result<String>
```

返回宿主报告的操作系统名称。

- 返回值类型：`Result<String>`
- 对应槽位：[`sys_info_str`](../cpp/server.md#sys_info_str)

### `Host::os_version` {#Host.os_version}

```rust
pub fn os_version(&self) -> Result<String>
```

操作系统的版本字符串。

- 返回值类型：`Result<String>`
- 对应槽位：[`sys_info_str`](../cpp/server.md#sys_info_str)

### `Host::locale` {#Host.locale}

```rust
pub fn locale(&self) -> Result<String>
```

可用时返回服务端的语言区域标识符。

- 返回值类型：`Result<String>`
- 对应槽位：[`sys_info_str`](../cpp/server.md#sys_info_str)

### `Host::local_time` {#Host.local_time}

```rust
pub fn local_time(&self) -> Result<crate::data::types::LocalTime>
```

返回宿主本地的日期和时间。

- 返回值类型：`Result<crate::data::types::LocalTime>`
- 对应槽位：[`sys_info_str`](../cpp/server.md#sys_info_str)

### `Host::world` {#Host.world}

```rust
pub fn world(&self) -> crate::World
```

世界门面。

这个访问函数和 `Host` 之间不构成循环：`world` 确实需要用 `Host::execute_command` 拼出 `/fill`，但两边的入口都只是零大小门面的 `get()`，不共享任何状态。分层检查明确声明了这条边。

- 返回值类型：`crate::World`

### `Host::server` {#Host.server}

```rust
pub fn server(&self) -> crate::Server
```

服务器运行时的控制：冻结刻、加速刻，以及性能采样。

- 返回值类型：`crate::Server`

## `GamingStatus` {#GamingStatus}

```rust
pub enum GamingStatus {
        /// The host has not entered a more specific gameplay state.
        Default,
        /// The world is starting.
        Starting,
        /// The world is running.
        Running,
        /// The world is stopping.
        Stopping,
        /// The host reported a value this side does not recognize. This is not an error, since
        /// the host may be newer than the mod (contract §2.2). `Unknown(i32)` is used rather than
        /// a panic or a silent collapse into Default, because unrecognized and Default are two
        /// different things (contract §5.2).
        Unknown(i32),
}
```

服务器的运行阶段，对应 `ll::GamingStatus`。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`、`From`

## `LoadedMod` {#LoadedMod}

```rust
pub struct LoadedMod {
    /// The mod's name from its manifest.
    pub name: String,
    /// The mod's version string.
    pub version: String,
    /// The mod's installation directory (e.g., "C:\BDS\mods\mod_name").
    pub dir: String,
}
```

已加载的 Pier 模组信息。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`
