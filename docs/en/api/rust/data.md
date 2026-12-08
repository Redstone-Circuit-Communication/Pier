# levilamina::data

Shared data types and structured values used throughout the binding.

`types` contains the common game and host value types; [`nbt`](nbt.md#macro.nbt) owns SNBT parsing, writing,
and the host-backed binary conversion.

## Modules {#modules}

```rust
pub mod nbt;
pub mod types;
```
