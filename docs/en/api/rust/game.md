# levilamina::game

Game-facing APIs for blocks, entities, items, players, dimensions, and the world.

These modules describe game state and operations. Host lifecycle and cross-mod services live
under [`crate::runtime`](runtime.md) and [`crate::integrations`](integrations.md).

## Modules {#modules}

```rust
pub mod block;
pub mod container;
pub mod dimensions;
pub mod engine;
pub mod entity;
pub mod item;
pub mod player;
pub mod registry;
pub mod scoreboard;
pub mod selector;
pub mod simulation;
pub mod world;
```
