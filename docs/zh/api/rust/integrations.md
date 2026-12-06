# levilamina::integrations · 模组集成

用于和其他模组通信及访问可选宿主能力的 API。

请求/响应契约使用 `service`，单向通知使用 `bus`，同工具链高性能交换使用 `lane`。其余模块提供宿主持有的持久化、经济和原生互操作能力。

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
pub mod service;
```
