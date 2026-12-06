# levilamina::game · 游戏世界

面向游戏状态的 API，涵盖方块、实体、物品、玩家、维度和世界。

这些模块描述游戏状态及其操作。宿主生命周期和跨模组服务分别位于 [`crate::runtime`](runtime.md) 与 [`crate::integrations`](integrations.md)。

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
