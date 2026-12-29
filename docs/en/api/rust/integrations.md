# levilamina::integrations

APIs for communicating with other mods and optional host capabilities.

Use `service` for request/reply contracts, `bus` for notifications, and `lane` for
versioned high-throughput exchanges. `script` speaks to the scripts of behavior packs. The
remaining modules expose host-backed persistence, economy, and native interop.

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
