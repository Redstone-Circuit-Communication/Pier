# levilamina · crate root

Rust bindings for LeviLamina mods. Import `prelude` and use [`register_mod!`](runtime.md#macro.register_mod) to expose a mod.

[`game`](game.md) provides players, entities, items and worlds. [`plugin`](plugin.md) registers event listeners,
commands and interfaces. [`runtime`](runtime.md) provides lifecycle, host access, logging and scheduling.
[`integrations`](integrations.md) connects mods and optional backends. [`data`](data.md) contains value types and NBT.
The raw ABI is available through `sys`.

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

One `use levilamina::prelude::*;` brings in what writing a mod needs most.
