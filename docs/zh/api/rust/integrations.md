# levilamina::integrations · 模组集成

与其他模组通信，以及使用宿主可选能力的接口。

请求与答复式的契约用 `service`，通知用 `bus`，带版本的高吞吐交换用 `lane`。`script` 向行为包的脚本说话。其余子模块提供由宿主支持的持久化、经济和原生互操作。

## Modules {#modules}

```rust
pub mod bus;
#[cfg(feature = "bsci")]
pub mod geometry;
#[cfg(feature = "ila")]
pub mod ila;
pub mod kvdb;
pub mod lane;
#[cfg(feature = "llmoney")]
pub mod money;
pub mod native;
pub mod script;
pub mod service;
```
