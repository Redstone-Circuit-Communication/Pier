# levilamina::runtime

Mod lifecycle and host services that are independent of game state.

[`context::ModContext`](runtime.md#ModContext) is supplied to a mod during loading; [`host::Host`](host.md#Host) and
[`server::Server`](server.md#Server) provide access to process and server state. Logging, errors, registration,
and task identifiers are re-exported here from the private runtime implementation.

## Modules {#modules}

```rust
pub mod context;
pub mod host;
pub mod server;
pub use crate::rt::error::{Error, Result};
pub use crate::rt::logger::{LogLevel, Logger};
pub use crate::rt::registration::{__init_runtime, __lifecycle, __load, LeviMod, ModSlot};
pub use crate::rt::runtime::TaskId;
```

## `Logger` {#Logger}

```rust
pub struct Logger(/* private */);
```

A lightweight handle to this mod's host logger.

- Implements: `Clone`, `Copy`, `Debug`

### `Logger::get` {#Logger.get}

```rust
pub fn get() -> Logger
```

Returns a logger handle for this mod.

- Return type: `Logger`

### `Logger::log` {#Logger.log}

```rust
pub fn log(&self, level: LogLevel, msg: &str)
```

Sends `msg` to the host logger at `level`.

- Parameters:
    - level : `LogLevel`
    - msg : `&str`

### `Logger::fatal` {#Logger.fatal}

```rust
pub fn fatal(&self, msg: &str)
```

Logs `msg` at `LogLevel::Fatal`.

- Parameters:
    - msg : `&str`

### `Logger::error` {#Logger.error}

```rust
pub fn error(&self, msg: &str)
```

Logs `msg` at [`LogLevel::Error`](runtime.md#Error).

- Parameters:
    - msg : `&str`

### `Logger::warn` {#Logger.warn}

```rust
pub fn warn(&self, msg: &str)
```

Logs `msg` at `LogLevel::Warn`.

- Parameters:
    - msg : `&str`

### `Logger::info` {#Logger.info}

```rust
pub fn info(&self, msg: &str)
```

Logs `msg` at `LogLevel::Info`.

- Parameters:
    - msg : `&str`

### `Logger::debug` {#Logger.debug}

```rust
pub fn debug(&self, msg: &str)
```

Logs `msg` at `LogLevel::Debug`.

- Parameters:
    - msg : `&str`

### `Logger::trace` {#Logger.trace}

```rust
pub fn trace(&self, msg: &str)
```

Logs `msg` at `LogLevel::Trace`.

- Parameters:
    - msg : `&str`

## `ModContext` {#ModContext}

```rust
pub struct ModContext(/* private */);
```

The context handed to a mod's lifecycle callbacks.

It carries no state of its own, since the real state lives in `RUNTIME`. It exists to
give the facades one common entry point, and to make a signature such as
`on_load(ctx)` read sensibly.

- Implements: `Debug`

### `ModContext::logger` {#ModContext.logger}

```rust
pub fn logger(&self) -> crate::Logger
```

Returns the logger associated with this mod.

- Return type: `crate::Logger`

### `ModContext::host` {#ModContext.host}

```rust
pub fn host(&self) -> crate::Host
```

Capabilities at the host and system level: the run stage, scheduling, executing
commands and the protocol version.

- Return type: `crate::Host`

### `ModContext::packets` {#ModContext.packets}

```rust
pub fn packets(&self) -> crate::Packets
```

The packet facade.

- Return type: `crate::Packets`

### `ModContext::world` {#ModContext.world}

```rust
pub fn world(&self) -> crate::World
```

The world facade.

- Return type: `crate::World`

### `ModContext::server` {#ModContext.server}

```rust
pub fn server(&self) -> crate::Server
```

Server runtime control: freezing and warping ticks, and performance sampling.

- Return type: `crate::Server`

### `ModContext::host_is_client` {#ModContext.host_is_client}

```rust
pub fn host_is_client(&self) -> bool
```

Whether the host was built for the client target.

Rarely needed, since a mod loaded onto the wrong target is refused by the host during
the handshake. It exists so that one source can make a small behavioral distinction
between the two targets without a compile-time feature.

- Return type: `bool`

### `ModContext::host_abi` {#ModContext.host_abi}

```rust
pub fn host_abi(&self) -> (u32, usize)
```

The ABI version and table length of the host. For diagnostics: reporting that a pier is
too old for a feature only tells someone how far to upgrade when these two numbers come
with it.

- Return type: `(u32, usize)`

## `LeviMod` {#LeviMod}

```rust
pub trait LeviMod: Sized + Send + 'static { /* ... */ }
```

One Pier mod.

`Send` is what makes `ModSlot<T>`, a `Mutex<Option<T>>`, genuinely `Sync`: a lifecycle
callback may be entered on a different thread, since the host allows `unload` and a
cross-mod service call to come from another thread.

### `LeviMod::on_load` {#LeviMod.on_load}

```rust
fn on_load(ctx: &ModContext) -> Result<Self>
```

Load. An `Err` makes the host treat loading as failed and roll back, with the teardown
steps running as usual.

- Parameters:
    - ctx : `&ModContext`
- Return type: `Result<Self>`

### `LeviMod::on_enable` {#LeviMod.on_enable}

```rust
fn on_enable(&mut self, _ctx: &ModContext) -> Result<()>
```

Called when the host enables the mod. The default implementation does nothing.
Returning `Err` reports the lifecycle callback as failed to the host.

- Parameters:
    - _ctx : `&ModContext`
- Return type: `Result<()>`

### `LeviMod::on_disable` {#LeviMod.on_disable}

```rust
fn on_disable(&mut self, _ctx: &ModContext) -> Result<()>
```

Called when the host disables the mod. The default implementation does nothing.
Returning `Err` reports the lifecycle callback as failed to the host.

- Parameters:
    - _ctx : `&ModContext`
- Return type: `Result<()>`

### `LeviMod::on_unload` {#LeviMod.on_unload}

```rust
fn on_unload(&mut self, _ctx: &ModContext) -> Result<()>
```

Called before the mod instance is dropped. The default implementation does nothing.
Returning `Err` reports the lifecycle callback as failed to the host.

- Parameters:
    - _ctx : `&ModContext`
- Return type: `Result<()>`

## `TaskId` {#TaskId}

```rust
pub struct TaskId(pub(crate) u64);
```

The ticket of a scheduled task.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`, `Hash`

### `TaskId::is_valid` {#TaskId.is_valid}

```rust
pub fn is_valid(self) -> bool
```

Returns whether this ID refers to a scheduled task rather than `TaskId::NONE`.

- Return type: `bool`

### `TaskId::raw` {#TaskId.raw}

```rust
pub fn raw(self) -> u64
```

Returns the underlying host task ID.

- Return type: `u64`

## `Error` {#Error}

```rust
pub struct Error(pub String);
```

Why one ABI call failed. The message is meant for a human and can go straight into a
log.

- Implements: `Debug`, `Display`, `Error`, `From`

### `Error::new` {#Error.new}

```rust
pub fn new(msg: impl core::fmt::Display) -> Self
```

Creates an error by formatting `msg` into its human-readable message.

- Parameters:
    - msg : `impl core::fmt::Display`
- Return type: `Self`

## `Result` {#Result}

```rust
pub type Result<T> = core::result::Result<T, Error>;
```

The crate-wide result type, using [`Error`](runtime.md#Error) for failures.

## `LogLevel` {#LogLevel}

```rust
pub enum LogLevel {
        /// A fatal error that prevents normal operation.
        Fatal = 0,
        /// An error that prevented an operation from succeeding.
        Error = 1,
        /// A warning about an unexpected or recoverable condition.
        Warn = 2,
        /// An informational message about normal operation.
        Info = 3,
        /// A diagnostic message intended for development.
        Debug = 4,
        /// A detailed trace message for fine-grained diagnostics.
        Trace = 5,
}
```

Mirrors `ll::io::LogLevel`. The values are part of the ABI.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

## Macros {#macros}

### `register_mod!` {#macro.register_mod}

```rust
register_mod! ($ty:ty)
```

Generates the `pier_main_v3` entry point. Written once per mod.

```rust
struct MyMod;
impl LeviMod for MyMod { /* ... */ }
levilamina::register_mod!(MyMod);
```

### `require_slot!` {#macro.require_slot}

```rust
require_slot! ($field:ident, $what:expr)
require_slot! (f)
```

Both gates. Missing either returns an `Err` that says what is missing.

Usage: at the top of a function body,
`require_slot!(md_add_dimension, "creating a dimension");`

The message carries no historical product name (contract §7). An earlier one read
"...Update levilamina-rust-loader" while no mod of that name exists any more, so anyone
following it finds nothing, which is exactly the shape §5.3 opposes when it says a log
line has to answer what to do about it.

### `has_slot!` {#macro.has_slot}

```rust
has_slot! ($field:ident)
```

Only asks whether it exists and returns no `Err`. For code that uses it when present
and degrades otherwise.

Both gates again: long enough and non-null counts as present.
