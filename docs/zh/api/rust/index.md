# Rust 接口

`pier-rs` 包导出的 crate 名是 `levilamina`。公开 API 按职责分为 `runtime`、`game`、`plugin`、`integrations` 和 `data` 五组；每组先给出总览，再按子模块列出具体接口。

`levilamina::sys` 是 `abi.h` 的逐格镜像（`pier-sys-rs` 包），其中的槽位、常量和结构体见 [C++ 接口](../cpp/index.md)。

**[事件速查表](../events.md)** · 按触发时机查订阅 ID、SNBT 字段、取消与写回规则，含 Go、Zig、C++ 和 Rust 示例。

| 页面 | 函数和方法 | 类型 | 常量 |
|---|---|---|---|
| [crate 根](root.md) | 0 | 0 | 0 |
| [共享数据](data.md) | 0 | 0 | 0 |
| [游戏世界](game.md) | 0 | 0 | 0 |
| [game::engine · 引擎介入点](engine.md) | 42 | 25 | 0 |
| [模组集成](integrations.md) | 0 | 0 | 0 |
| [插件功能](plugin.md) | 0 | 0 | 0 |
| [生命周期与宿主](runtime.md) | 23 | 7 | 0 |
| [game::player · 玩家](player.md) | 152 | 5 | 0 |
| [game::entity · 实体](entity.md) | 120 | 4 | 0 |
| [game::world · 世界](world.md) | 79 | 33 | 3 |
| [game::block · 方块](block.md) | 74 | 2 | 0 |
| [game::item · 物品](item.md) | 76 | 2 | 0 |
| [game::container · 容器](container.md) | 14 | 2 | 0 |
| [plugin::event · 事件](event.md) | 46 | 9 | 0 |
| [plugin::event::names · 事件名](event-names.md) | 3 | 0 | 140 |
| [plugin::command · 命令](command.md) | 32 | 8 | 0 |
| [plugin::gui · 表单](gui.md) | 31 | 5 | 0 |
| [game::scoreboard · 计分板](scoreboard.md) | 12 | 3 | 0 |
| [plugin::packet · 数据包](packet.md) | 16 | 7 | 0 |
| [runtime::server · 服务器](server.md) | 21 | 7 | 0 |
| [runtime::Host · 宿主与任务](host.md) | 39 | 4 | 0 |
| [integrations::bus · 事件总线](bus.md) | 7 | 2 | 0 |
| [integrations::service · 服务](service.md) | 14 | 4 | 0 |
| [integrations::lane · 快速通道](lane.md) | 18 | 9 | 0 |
| [integrations::script · 脚本事件](script.md) | 1 | 0 | 0 |
| [integrations::kvdb · 键值数据库](kvdb.md) | 11 | 1 | 0 |
| [integrations::money · 经济](money.md) | 19 | 2 | 0 |
| [integrations::geometry · 绘图](geometry.md) | 2 | 4 | 0 |
| [integrations::ila · ILA 事件](ila.md) | 3 | 1 | 0 |
| [data::nbt · NBT](nbt.md) | 49 | 6 | 0 |
| [game::simulation · 模拟玩家](sim.md) | 28 | 1 | 0 |
| [game::dimensions · 自定义维度](dimensions.md) | 37 | 16 | 0 |
| [plugin::client · 客户端](client.md) | 145 | 12 | 1 |
| [integrations::native · 原生逃生口](native.md) | 11 | 2 | 5 |
| [game::registry · 注册表](registry.md) | 8 | 4 | 7 |
| [data::types · 通用类型](types.md) | 26 | 18 | 0 |
