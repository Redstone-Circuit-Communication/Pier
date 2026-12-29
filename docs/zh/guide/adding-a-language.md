# 加一门语言

一份文件就够了：`packages/pier-abi/include/sdk/abi.h`。它能被 C11 解析，FFI 工具直接吃。
这个仓库里没有别的东西是绑定的依赖。

参考实现是 `bindings/rust/pier-sys-rs`，也就是第一个官方绑定。先读这四步，再读那个 crate；
**不要照抄它**，因为契约是那份头文件，不是任何一个绑定。

## 四步

### 一、只读 `sdk/abi.h`

头文件就是产品。仓库里其余的一切都只是它的一个实现。

### 二、无条件镜像 `PierApi`

**每一个字段都要声明**，不带任何目标分支。布局在所有构建目标下完全相同，
即使缺少某个能力包，表的布局也不变。

这是四条里违反后果最严重的一条。当年有一份带条件的字段集，让表尾的偏移按目标漂移，
分岔点之后的每一个槽都打到了错的函数指针上，而两边都编得过。别把它带回来。

### 三、导出 `pier_main_v3`

```c
bool pier_main_v3(const PierApi* api, PierModHandle self, PierModVTable* out);
```

往 `out` 里填入 `struct_size`、`abi_version`、`mod_flags`、`layout` 和生命周期回调。
C 或 C++ 使用 `PIER_MAIN_EXPORT` 导出入口。

### 四、加载时校验宿主

先把 `out->layout` 设为 `PIER_ABI_TABLE_LAYOUT`，再检查宿主。先确认 `api->struct_size >= sizeof(PierApi)`，
再核对 `abi_version` 等于 `PIER_ABI_VERSION`、`layout` 等于 `PIER_ABI_LAYOUT`，以及两端的 `PIER_FLAG_CLIENT` 位相同。
最后，`api->table_layout(sizeof(PierApi))` 返回的不是 `PIER_ABI_TABLE_LAYOUT` 就拒绝这个宿主。
如果函数表不完整，在加载时就要拒绝，不能先调用宿主。

## 三条不可商量的规矩

**跨边界的缓冲区，由产出方分配、产出方释放。** 接收方只在回调期间读，要留就拷贝。
ABI 上永远不会返回一个需要对方释放的指针，因为那需要跨边界的分配器契约，
而两边的分配器不是同一个。所有输出都走 sink。

**除非头文件另有说明，每个槽都只能在服务器线程上调。** 例外逐槽注明。

**panic 或异常不许跨回来。** 无论你的语言把栈展开叫什么，在边界上把它拦住。

**ABI 版本不变，绑定的公开接口就一样都不删。** 要去掉的东西先标为弃用：用这门语言自己的机制，
没有机制就写成文档说明，并指出替代品。等 ABI 版本变化的那个版本再删，那时所有模组本来就要重新编译。
唯一的例外是声明本身就不安全的接口：立刻修正，但在语言允许的范围内保持旧写法仍能编译。完整规则见契约 §2.5。

## 查询可选功能

服务端和客户端共用同一张表。未编入某个能力包时，Pier 用返回零值或不执行操作的桩函数填充对应槽位。
指针非空不代表功能可用。请按需查询 `md_is_available()`、`native_enabled()` 或 `host_flags` 的客户端标志位，
并按每个接口的约定处理返回值。

## 绑定放在哪

`bindings/<语言>/`，不进主仓库的必编列表。Pier 维护的是契约。

[`CONTRACT.md`](https://github.com/Redstone-Circuit-Communication/pier/blob/main/CONTRACT.md) 第十节是本页的
权威版本。
