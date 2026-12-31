# Rust API

The `pier-rs` package exports the `levilamina` crate. Its public API is grouped by responsibility into `runtime`, `game`, `plugin`, `integrations` and `data`; each group has an overview followed by pages for its submodules.

`levilamina::sys` mirrors `abi.h` cell for cell (the `pier-sys-rs` package); its slots, constants and structs are on the [C++ pages](../cpp/index.md).

**[Event reference](../events.md)** · Look up subscription IDs, SNBT fields, cancellation and edits. Includes Go, Zig, C++ and Rust examples.

| Page | Functions and methods | Types | Constants |
|---|---|---|---|
| [crate root](root.md) | 0 | 0 | 0 |
| [data](data.md) | 0 | 0 | 0 |
| [game](game.md) | 0 | 0 | 0 |
| [game::engine](engine.md) | 42 | 25 | 0 |
| [integrations](integrations.md) | 0 | 0 | 0 |
| [plugin](plugin.md) | 0 | 0 | 0 |
| [runtime](runtime.md) | 23 | 7 | 0 |
| [game::player](player.md) | 152 | 5 | 0 |
| [game::entity](entity.md) | 120 | 4 | 0 |
| [game::world](world.md) | 79 | 33 | 3 |
| [game::block](block.md) | 74 | 2 | 0 |
| [game::item](item.md) | 76 | 2 | 0 |
| [game::container](container.md) | 14 | 2 | 0 |
| [plugin::event](event.md) | 46 | 9 | 0 |
| [plugin::event::names](event-names.md) | 3 | 0 | 140 |
| [plugin::command](command.md) | 32 | 8 | 0 |
| [plugin::gui](gui.md) | 31 | 5 | 0 |
| [game::scoreboard](scoreboard.md) | 12 | 3 | 0 |
| [plugin::packet](packet.md) | 16 | 7 | 0 |
| [runtime::server](server.md) | 21 | 7 | 0 |
| [runtime::Host](host.md) | 39 | 4 | 0 |
| [integrations::bus](bus.md) | 7 | 2 | 0 |
| [integrations::service](service.md) | 14 | 4 | 0 |
| [integrations::lane](lane.md) | 18 | 9 | 0 |
| [integrations::script](script.md) | 1 | 0 | 0 |
| [integrations::kvdb](kvdb.md) | 11 | 1 | 0 |
| [integrations::money](money.md) | 19 | 2 | 0 |
| [integrations::geometry](geometry.md) | 2 | 4 | 0 |
| [integrations::ila](ila.md) | 3 | 1 | 0 |
| [data::nbt](nbt.md) | 49 | 6 | 0 |
| [game::simulation](sim.md) | 28 | 1 | 0 |
| [game::dimensions](dimensions.md) | 37 | 16 | 0 |
| [plugin::client](client.md) | 145 | 12 | 1 |
| [integrations::native](native.md) | 11 | 2 | 5 |
| [game::registry](registry.md) | 8 | 4 | 7 |
| [data::types](types.md) | 26 | 18 | 0 |
