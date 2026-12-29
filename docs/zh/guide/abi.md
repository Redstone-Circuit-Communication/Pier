# ABI

契约就是一份文件：
[`packages/pier-abi/include/sdk/abi.h`](https://github.com/Redstone-Circuit-Communication/pier/blob/main/packages/pier-abi/include/sdk/abi.h)。

它能被 C11 和 C++20 各解析一遍，CI 每次推送都两种都编。它同时也是参考文档：
每个槽位都写着参数含义、失败时返回什么、对线程有什么要求。任何语言的绑定作者
除了它没有别的可读——这正是那份头文件不受仓库其余部分注释预算约束的原因。

本页讲形状。槽位本身请读头文件。

## 形状

```c
typedef struct PierApi {
    uint32_t struct_size;     /* 这个宿主编出来的长度 */
    uint32_t abi_version;
    uint32_t host_flags;      /* bit 0: PIER_FLAG_CLIENT */
    uint32_t layout;          /* PIER_ABI_LAYOUT */

    /* ... */
} PierApi;
```

服务端和客户端共用同一张表。未编入某个能力包时，Pier 用返回零值或不执行操作的桩函数填充对应槽位。
指针非空不代表功能可用。请按需查询 `md_is_available()`、`native_enabled()` 或 `host_flags` 的客户端标志位，
并按每个接口的约定处理返回值。

## 加载时检查

先把 `out->layout` 设为 `PIER_ABI_TABLE_LAYOUT`，再检查宿主。先确认 `api->struct_size >= sizeof(PierApi)`，
再核对 `abi_version` 等于 `PIER_ABI_VERSION`、`layout` 等于 `PIER_ABI_LAYOUT`，以及两端的 `PIER_FLAG_CLIENT` 位相同。
最后，`api->table_layout(sizeof(PierApi))` 必须返回 `PIER_ABI_TABLE_LAYOUT`：宿主的表可以比你的长，
这一步确认它的开头就是你的那张表。如果函数表不完整，在加载时就要拒绝，不能先调用宿主。

宿主从自己这边做同样的检查。照着同一版本较早的表编译的模组可以装载；照着更长的表或别的表编译的，会被拒绝。

## 所有权

任何跨边界的缓冲区，由产出方分配、产出方释放，接收方在回调期间读、要留就拷。

| 形状 | 谁分配 | 接收方能做什么 |
|---|---|---|
| `PierStr`（指针 + 长度） | 调用方 | 返回前读完，要留自己拷 |
| Sink 回调 | 宿主 | 在 sink 内拷走，返回后指针失效 |
| 车道的 `data` / `vtable` | 提供方 | 只在存活标志为真时调用 |

ABI 上永远不会返回一个需要对方释放的指针。那需要跨边界的分配器契约，而两边的
分配器不是同一个。所有输出都走 sink。

## 结构化数据是 SNBT

事件载荷、表单、物品、方块状态、实体快照、
命令参数、服务请求，全都是 SNBT 字符串。

Rust SDK 用 `NbtValue` 替你解析。别的语言的绑定，要么自己写一个 SNBT 解析器，
要么走 `nbt_snbt_to_binary` 再用现成的 NBT 库。

## 线程

默认每个槽都只能在服务器线程上调，例外逐槽注明。标了线程安全的是
`schedule_for`、`log` 和 `kvdb_*` 这一族。

数据包拦截回调是反方向的例外：它根本不在服务器线程上跑。

## 演进

同一个 ABI 版本之内，函数表只在末尾变长。在末尾新增槽位不需要新版本，之前编译的模组照常装载。
删除、重排已发布的槽位或修改签名，才需要升级 ABI 版本。
CI 会校验 `tools/abi-v3.slots`、`tools/abi-v3.values` 和两个指纹。升级至 v3 的步骤见[兼容性说明](compatibility.md)。

新增槽位时，在 `abi.h` 里最后一个槽位之后声明它，再运行 `tools/checks/abi_additive.py --bless`
和 `tools/run-checks.py` 提示的生成脚本。

## 在真实宿主上看一眼

`tools/pier-probe` 是一个走完整张表的 mod，逐个槽位报告宿主有没有、答什么。
它只读，所以有玩家在线也能跑。

它同时也在证明本页的说法：这个 mod 只包含 `sdk/abi.h`，不链任何库，也不需要构建系统，
`build-msvc.bat` 就是一条 `cl` 命令。哪天这条不再成立，说明 ABI 长出了一个它没承认的依赖。

入口点要写 `PIER_MAIN_EXPORT`，这个宏由头文件提供。**给符号起名不等于把它导出**：
Windows 的 DLL 不主动要求就什么都不导出，光声明能编过、加载时才被拒。
ELF 构建默认全导出，所以这一条值得写出来，而不是留给读者自己踩。

`ABSENT` 表示表不完整，而不是某个可选包没编入。`REFUSED` 表示调用报告失败，`THREW` 表示异常跨越了 ABI 边界。
