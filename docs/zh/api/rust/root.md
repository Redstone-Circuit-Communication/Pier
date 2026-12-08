# levilamina · crate 根

为 LeviLamina 模组提供 Rust 绑定。导入 `prelude`，使用 [`register_mod!`](runtime.md#macro.register_mod) 导出模组入口。

[`game`](game.md) 提供玩家、实体、物品和世界接口。[`plugin`](plugin.md) 用于注册事件监听器、命令和界面。[`runtime`](runtime.md) 提供生命周期、宿主、日志和调度接口。[`integrations`](integrations.md) 用于连接其他模组和可选后端。[`data`](data.md) 提供值类型和 NBT。原始 ABI 位于 `sys`。

## `prelude` {#prelude}

```rust
pub mod prelude {
    pub use crate::integrations::service;
    #[cfg(feature = "macros")]
    pub use crate::plugin::command::{Command, CommandEnum, CommandValue, SoftEnum};
    pub use crate::plugin::event::names;
    pub use crate::{
        nbt, register_mod, Block, ConnectionState, Container, Direction, Directions, Entity, Error,
        Event, EventRef, GameMode, GamingStatus, Host, ItemStack, LeviMod, Listener, LogLevel,
        Logger, ModContext, NbtValue, Packet, PacketHook, Packets, Player, PlayerIdentity,
        PlayerSel, Priority, Result, Server, TaskId, Verdict, Wiring, World,
    };
}
```

一句 `use levilamina::prelude::*;` 就能引入写模组最常用的东西。
