//! Mod lifecycle and host services that are independent of game state.
//!
//! [`context::ModContext`] is supplied to a mod during loading; [`host::Host`] and
//! [`server::Server`] provide access to process and server state. Logging, errors, registration,
//! and task identifiers are re-exported here from the private runtime implementation.

pub mod context;
pub mod host;
pub mod server;

pub use crate::rt::error::{Error, Result};
pub use crate::rt::logger::{LogLevel, Logger};
pub use crate::rt::registration::{LeviMod, ModSlot, __init_runtime, __lifecycle, __load};
pub use crate::rt::runtime::TaskId;
pub use crate::rt::trace;
