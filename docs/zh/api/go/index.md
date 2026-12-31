# Go 接口

模块 `github.com/Redstone-Circuit-Communication/pier/bindings/go`，包 `levilamina`。页面按主题分，文件名和 C++ 页一一对应：方法在它接收者类型所在的页，函数在它调用的第一个槽位所属的主题页。

`levilamina.Raw` 给每个不带回调的槽位各提供一个带类型的方法，全部列在 [Raw](raw.md) 页。带回调的槽位由 `Subscribe`、`RegisterCommand`、`BusSubscribe` 这类手写函数提供。

**[事件速查表](../events.md)** · 按触发时机查订阅 ID、SNBT 字段、取消与写回规则，含 Go、Zig、C++ 和 Rust 示例。

| 页面 | 函数和方法 | 类型 | 常量 |
|---|---|---|---|
| [核心](core.md) | 13 | 9 | 4 |
| [事件](events.md) | 11 | 4 | 5 |
| [命令](commands.md) | 23 | 10 | 28 |
| [服务器、刻与系统信息](server.md) | 31 | 0 | 15 |
| [世界](world.md) | 33 | 7 | 0 |
| [批量编辑世界](edit.md) | 3 | 0 | 0 |
| [玩家](player.md) | 134 | 6 | 60 |
| [实体](entity.md) | 123 | 7 | 74 |
| [方块](block.md) | 65 | 2 | 47 |
| [物品与容器](item.md) | 69 | 5 | 57 |
| [计分板](scoreboard.md) | 1 | 0 | 0 |
| [表单](form.md) | 1 | 0 | 0 |
| [NBT 与键值数据库](data.md) | 12 | 3 | 0 |
| [经济](money.md) | 10 | 2 | 4 |
| [数据包](packet.md) | 8 | 5 | 3 |
| [模拟玩家](sim.md) | 4 | 0 | 0 |
| [客户端](client.md) | 117 | 2 | 82 |
| [原生逃生口](native.md) | 13 | 3 | 14 |
| [自定义维度](dimensions.md) | 13 | 3 | 0 |
| [跨模组](crossmod.md) | 26 | 11 | 4 |
| [注册表](registry.md) | 1 | 0 | 0 |
| [SNBT](nbt.md) | 14 | 2 | 12 |
| [Raw](raw.md) | 371 | 1 | 0 |
