# levilamina::data · 共享数据

供所有 API 模块共用的数据类型和结构化值。

`types` 集中放置通用的游戏及宿主值类型；[`nbt`](nbt.md#macro.nbt) 负责 SNBT 解析、写入，以及经宿主转换二进制 NBT。

## Modules {#modules}

```rust
pub mod nbt;
pub mod types;
```
