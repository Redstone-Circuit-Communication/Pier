# 核心：入口、日志与任务

??? note "abi.h 里的分节说明"

    **核心槽位，从 ABI v1 起就有（`the core slots, present since ABI v1`）**

    **末尾追加区，受 `struct_size` 约束（`Append tail, struct_size-gated.`）**

    结构体唯一的追加点。SDK 镜像无条件地声明每一个字段，不写 cfg 或 ifdef 分支，因为所有目标上的布局都一样。

    **按模组归属的调度。** 上面的 `schedule` / `schedule_after` 接收的是没有主人的裸回调。模组排了一个任务然后被卸载，执行器手里就留着一个指向已释放 dylib 的函数指针，任务一执行就是释放后使用。下面这些替代的槽位把每个任务记在某个模组名下，这个模组离开时，加载器可以丢掉它还没执行的任务；做法和表单回调已经在用的一样，用 `weak_ptr` 加票据。

    旧槽位仍然保留（ABI 只追加），也照样能用。加载器现在按回调所在的模块（由地址找到 DLL）给它们归属，卸载时丢掉还没执行的任务。模组仍然应当优先使用下面这些带归属的槽位，因为按地址归属看不到放在另一个模块里的回调。

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    世界快照。服务器线程。成功的调用向 sink 写入一个 UTF-8 JSON 值。
    返回 false 表示世界或区块不可用，或参数无效。
    区块查询从不加载区块。快照与之后的世界变化无关。

    **ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）**

    宿主的函数表如果在其中某个槽位之前就结束了，会拒绝照着它编译的 mod。

## PierApi：表头字段 {#PierApi-header}

### `PierApi.struct_size` {#PierApi.struct_size}

```c
uint32_t struct_size;
```

`sizeof(PierApi)`，由宿主按它编译时的表填入。mod 在加载时拿它和自己编译时的长度比较，表更短就拒绝：表尾之后的槽位并不存在。

### `PierApi.abi_version` {#PierApi.abi_version}

```c
uint32_t abi_version;
```

等于宿主的 `PIER_ABI_VERSION`。

### `PierApi.host_flags` {#PierApi.host_flags}

```c
uint32_t host_flags;
```

`PIER_FLAG_*` 的按位或。第 0 位表示客户端构建。

### `PierApi.layout` {#PierApi.layout}

```c
uint32_t layout;
```

宿主的 PIER_ABI_LAYOUT。mod 加载时拿它和自己的比较。

## 槽位 {#slots}

### `log` {#log}

```c
void (*log)(PierModHandle mod, int32_t level, PierStr msg);
```

通过模组自己的 LeviLamina 日志器写一条日志。`level`：-1=Off，0=Fatal，1=Error，2=Warn，3=Info，4=Debug，5=Trace（对应 `ll::io::LogLevel`）。线程安全。

- 调用形式：`api->log(mod, level, msg)`
- 参数：
    - mod : `PierModHandle`
    - level : `int32_t`
    - msg : `PierStr`
- 所在分节：核心槽位，从 ABI v1 起就有（`the core slots, present since ABI v1`）
- 表内序号：第 0 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ListPlayers`](../go/player.md#ListPlayers)、[`Logger.Error`](../go/core.md#Logger.Error)、[`Logger.Warn`](../go/core.md#Logger.Warn)、[`Logger.Info`](../go/core.md#Logger.Info)、[`Logger.Debug`](../go/core.md#Logger.Debug)、[`Raw.Log`](../go/raw.md#Raw.Log)
    - Zig：[`log`](../zig/core.md#log)、[`logf`](../zig/core.md#logf)、[`Context.info`](../zig/core.md#Context.info)、[`Context.warn`](../zig/core.md#Context.warn)、[`Context.err`](../zig/core.md#Context.err)、[`exportMod`](../zig/core.md#exportMod) 等，共 8 个

### `gaming_status` {#gaming_status}

```c
int32_t (*gaming_status)(void);
```

当前的运行状态：0=Default，1=Starting，2=Running，3=Stopping（对应 `ll::GamingStatus`）。线程安全。

- 调用形式：`api->gaming_status()`
- 返回值类型：`int32_t`
- 所在分节：核心槽位，从 ABI v1 起就有（`the core slots, present since ABI v1`）
- 表内序号：第 1 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Status`](../go/core.md#Status)、[`Raw.GamingStatus`](../go/raw.md#Raw.GamingStatus)
    - Zig：[`server.gamingStatus`](../zig/server.md#server.gamingStatus)

### `schedule` {#schedule}

```c
void (*schedule)(PierTaskCb cb, void* user);
```

把一个任务排到服务器线程上，尽快执行。线程安全。

- 调用形式：`api->schedule(cb, user)`
- 参数：
    - cb : `PierTaskCb`
    - user : `void*`
- 所在分节：核心槽位，从 ABI v1 起就有（`the core slots, present since ABI v1`）
- 表内序号：第 2 个槽位（从 0 数起）

### `schedule_after` {#schedule_after}

```c
void (*schedule_after)(PierTaskCb cb, void* user, uint64_t delay_ms);
```

把一个任务排到服务器线程上，`delay_ms` 毫秒后执行。线程安全。

- 调用形式：`api->schedule_after(cb, user, delay_ms)`
- 参数：
    - cb : `PierTaskCb`
    - user : `void*`
    - delay_ms : `uint64_t`
- 所在分节：核心槽位，从 ABI v1 起就有（`the core slots, present since ABI v1`）
- 表内序号：第 3 个槽位（从 0 数起）

### `schedule_for` {#schedule_for}

```c
uint64_t (*schedule_for)(PierModHandle mod, PierTaskCb cb, void* user, PierReleaseFn release);
```

在服务器（或客户端）线程上尽快运行 `cb(user)`，归属 `mod`。线程安全。返回任务 id（>0）；
 任务被拒绝时返回 0，此时两个函数都不会被调用，`user` 仍归调用方所有。
 被接受的任务会在 mod 仍然加载时、以 `user` 恰好调用 `cb` 或 `release` 之一一次：任务被取消、
 因 mod 已禁用而被静音、或在卸载时被丢弃时调用 `release`，都发生在动态库卸下之前。`release` 可以为 NULL。

- 调用形式：`api->schedule_for(mod, cb, user, release)`
- 参数：
    - mod : `PierModHandle`
    - cb : `PierTaskCb`
    - user : `void*`
    - release : `PierReleaseFn`
- 返回值类型：`uint64_t`
- 所在分节：末尾追加区，受 `struct_size` 约束（`Append tail, struct_size-gated.`）
- 表内序号：第 250 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Schedule`](../go/core.md#Schedule)
    - Zig：[`schedule`](../zig/core.md#schedule)

### `schedule_after_for` {#schedule_after_for}

```c
uint64_t (*schedule_after_for)(PierModHandle mod, PierTaskCb cb, void* user, uint64_t delay_ms,
                               PierReleaseFn release);
```

与上面相同，但延迟 `delay_ms`。线程安全。返回任务 id（>0），被拒绝时返回 0。

- 调用形式：`api->schedule_after_for(mod, cb, user, delay_ms, release)`
- 参数：
    - mod : `PierModHandle`
    - cb : `PierTaskCb`
    - user : `void*`
    - delay_ms : `uint64_t`
    - release : `PierReleaseFn`
- 返回值类型：`uint64_t`
- 所在分节：末尾追加区，受 `struct_size` 约束（`Append tail, struct_size-gated.`）
- 表内序号：第 251 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ScheduleAfter`](../go/core.md#ScheduleAfter)
    - Zig：[`scheduleAfter`](../zig/core.md#scheduleAfter)

### `schedule_cancel` {#schedule_cancel}

```c
bool (*schedule_cancel)(PierModHandle mod, uint64_t task_id);
```

丢弃本 mod 安排的、尚未运行的任务。确实丢弃了一个待运行任务时返回 true，
 并在返回之前调用它的 `release`。可以在任何线程、也可以在另一个任务内部调用。

- 调用形式：`api->schedule_cancel(mod, task_id)`
- 参数：
    - mod : `PierModHandle`
    - task_id : `uint64_t`
- 返回值类型：`bool`
- 所在分节：末尾追加区，受 `struct_size` 约束（`Append tail, struct_size-gated.`）
- 表内序号：第 252 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Cancel`](../go/core.md#Cancel)、[`Raw.ScheduleCancel`](../go/raw.md#Raw.ScheduleCancel)
    - Zig：[`cancel`](../zig/core.md#cancel)

### `schedule_pending_count` {#schedule_pending_count}

```c
uint32_t (*schedule_pending_count)(PierModHandle mod);
```

这个模组还有多少个待执行的任务。供模组在 `on_disable` / `on_unload` 里确认自己的工作已经清空，这是在清单里标记 `"reload_safe"` 的前提。

- 调用形式：`api->schedule_pending_count(mod)`
- 参数：
    - mod : `PierModHandle`
- 返回值类型：`uint32_t`
- 所在分节：末尾追加区，受 `struct_size` 约束（`Append tail, struct_size-gated.`）
- 表内序号：第 253 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`PendingTasks`](../go/core.md#PendingTasks)、[`Raw.SchedulePendingCount`](../go/raw.md#Raw.SchedulePendingCount)
    - Zig：[`pendingTasks`](../zig/core.md#pendingTasks)

### `schedule_on_server_for` {#schedule_on_server_for}

```c
uint64_t (*schedule_on_server_for)(PierModHandle mod, PierTaskCb cb, void* user,
                                   PierReleaseFn release);
```

将属于模组的任务排入当前专用服务器或集成服务器的线程。客户端或服务端游戏线程均可调用。没有本地服务器时返回零。可用 schedule_cancel 取消任务。任务仅在提交时的服务器实例上执行。

- 调用形式：`api->schedule_on_server_for(mod, cb, user, release)`
- 参数：
    - mod : `PierModHandle`
    - cb : `PierTaskCb`
    - user : `void*`
    - release : `PierReleaseFn`
- 返回值类型：`uint64_t`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 371 个槽位（从 0 数起）

### `table_layout` {#table_layout}

```c
uint32_t (*table_layout)(uint32_t table_size);
```

把这个宿主的 PierApi 截到前 `table_size` 个字节，按 `PIER_ABI_TABLE_LAYOUT` 的算法得到的指纹；如果那个位置既不是发布时的表尾，也不是后来追加的某个槽位的末尾，返回 0。照着追加过的槽位编译的 mod，在加载时先检查 `struct_size`，再用自己的 `sizeof(PierApi)` 来问，答案不是自己的 `PIER_ABI_TABLE_LAYOUT` 就拒绝这个宿主，然后才能调用追加的槽位。线程安全。

- 调用形式：`api->table_layout(table_size)`
- 参数：
    - table_size : `uint32_t`
- 返回值类型：`uint32_t`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 398 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.TableLayout`](../go/raw.md#Raw.TableLayout)

## 宏 {#macros}

### `PIER_ABI_VERSION` {#PIER_ABI_VERSION}

```c
#define PIER_ABI_VERSION 3u
```

见文件头的“修改本文件的规则”。mod 只能在版本完全相同的宿主上加载。

### `PIER_MAIN_SYMBOL` {#PIER_MAIN_SYMBOL}

```c
#define PIER_MAIN_SYMBOL "pier_main_v3"
```

模组唯一必须导出的入口符号。宿主只找这个名字，找不到就拒绝加载，并给出明确的错误；没有退路，也没有历史别名。

### `PIER_MAIN_LINKAGE / PIER_MAIN_EXPORT` {#PIER_MAIN_EXPORT}

```c
#ifdef __cplusplus
#define PIER_MAIN_LINKAGE extern "C"
#else
#define PIER_MAIN_LINKAGE
#endif
#if defined(_WIN32)
#define PIER_MAIN_EXPORT PIER_MAIN_LINKAGE __declspec(dllexport)
#else
#define PIER_MAIN_EXPORT PIER_MAIN_LINKAGE __attribute__((visibility("default")))
#endif
```

将 `PIER_MAIN_EXPORT` 放在 `pier_main_v3` 定义前，确保符号不仅被定义而且被导出。Windows DLL 默认不会导出普通函数。

### `PIER_FLAG_CLIENT` {#PIER_FLAG_CLIENT}

```c
#define PIER_FLAG_CLIENT 0x1u
```

`PierApi.host_flags` 和 `PierModVTable.mod_flags` 的位。第 0 位两边必须一致，否则宿主拒绝加载并说明原因：服务器宿主不能加载为客户端构建的模组，反过来也一样。其他位都是保留位，目前必须为 0。

## 类型 {#types}

### `PierModHandle` {#PierModHandle}

```c
typedef void* PierModHandle;
```

指向加载器管理的 `HostedMod` 实例的不透明句柄。

### `PierTaskCb` {#PierTaskCb}

```c
typedef void (*PierTaskCb)(void* user);
```

通用的「执行这个」回调。

### `PierReleaseFn` {#PierReleaseFn}

```c
typedef void (*PierReleaseFn)(void* user);
```

可空的清理函数；所有回调停止后调用一次。

### `PierModVTable` {#PierModVTable}

```c
typedef struct PierModVTable
{
    /** sizeof(PierModVTable), filled in by the mod from the definition it compiled. */
    uint32_t struct_size;
    /** Equals the PIER_ABI_VERSION the mod was compiled against. */
    uint32_t abi_version;
    /** Bitwise OR of PIER_FLAG_*. Bit 0 means built for a client target. */
    uint32_t mod_flags;
    /** PIER_ABI_TABLE_LAYOUT the mod was compiled against. The host refuses a mod whose
     *  value is not the fingerprint of the host's own table where the mod's ends. A mod
     *  built before slots were added has PIER_ABI_LAYOUT here, which is one. */
    uint32_t layout;
    void* instance;
    bool (*on_enable)(void* instance);
    bool (*on_disable)(void* instance);
    bool (*on_unload)(void* instance);
} PierModVTable;
```

模组在 `pier_main_v3` 返回前写入的生命周期函数表。宿主根据 `struct_size` 和 ABI 版本读取，而不是假定结构体与当前 SDK 等长。

### `PierMainFn` {#PierMainFn}

```c
typedef bool (*PierMainFn)(const PierApi* api, PierModHandle self, PierModVTable* out_vtable);
```

必须导出 `bool pier_main_v3(const PierApi*, PierModHandle, PierModVTable*)`。服务器线程加载时调用一次，返回 false 拒绝加载。入口和回调均不得让异常越过 ABI；耗时过长会触发宿主看门狗。

## `PIER_ABI_*` {#PIER_ABI_LAYOUT-group}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_ABI_LAYOUT"></span>`PIER_ABI_LAYOUT` | `0x6EDEE61Bu` |  |
| <span id="PIER_ABI_TABLE_LAYOUT"></span>`PIER_ABI_TABLE_LAYOUT` | `0xAA6401FCu` |  |
