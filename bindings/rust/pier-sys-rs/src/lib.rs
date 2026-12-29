//! `levilamina_sys`: the raw FFI declarations of Pier ABI v3.
//! This crate is a cell-for-cell mirror of `packages/pier-abi/include/sdk/abi.h` and the reference
//! implementation of the four steps contract §10 gives for adding a language:
//! 1. read `sdk/abi.h` only;
//! 2. declare the `PierApi` mirror, declaring every field unconditionally, with no
//!    target branch anywhere;
//! 3. export `pier_main_v3` and fill the vtable with `struct_size`, `abi_version`,
//!    `mod_flags`, `layout` and the three lifecycle callbacks;
//! 4. at load, refuse a host of another ABI version and one whose table does not begin with
//!    this one, and call the slots without a test after that.
//!    Another language follows those four steps rather than copying this crate: the
//!    contract is that header.
//!
//! This layer offers no safety. Every call is `unsafe` and string lifetimes rest on the caller. The
//! safe wrapper is `pier-rs`, whose crate name is `levilamina`, and `types.rs` gives the reason for
//! the split.

#![no_std]
#![allow(non_camel_case_types)]

pub mod api;
pub mod consts;
mod table;
pub mod types;
pub mod vtable;

pub use api::PierApi;
pub use consts::*;
pub use types::*;
pub use vtable::{PierMainFn, PierModVTable};

/// The ABI version this crate is compiled against. Goes into `PierModVTable::abi_version`.
pub const PIER_ABI_VERSION: u32 = 3;
/// The fingerprint of the two tables as this ABI version was released, the value of every host
/// of the version; see `PIER_ABI_LAYOUT` in abi.h.
pub const PIER_ABI_LAYOUT: u32 = 0x6EDEE61B;
/// The fingerprint of the table this crate mirrors, the slots added since included. Goes into
/// `PierModVTable::layout`.
pub const PIER_ABI_TABLE_LAYOUT: u32 = 0xAA6401FC;

/// The entry symbol name a mod must export.
pub const PIER_MAIN_SYMBOL: &str = "pier_main_v3";

/// Bit 0 of `host_flags` and `mod_flags`: this side is a client build.
///
/// Bit 0 must be equal on both sides, otherwise the host refuses to load and says why.
/// The remaining bits are reserved and must be 0.
pub const PIER_FLAG_CLIENT: u32 = 0x1;

// Result codes for a cross-mod service call.
//
// Note that `OK` is 0. That has a practical consequence for error handling: a fallback
// returning zero on error reports a failure as a success, which is exactly the shape
// contract §5.1 forbids. `PIER_API_GUARD_END_VAL` on the C++ side therefore has to give
// an explicit failure value for this family of entry points.

pub const PIER_SERVICE_OK: i32 = 0;
/// Nobody provides this name, because the mod is not installed, or is disabled, or has
/// been unloaded.
pub const PIER_SERVICE_NOT_FOUND: i32 = 1;
/// The provider ran and returned a failure, and `reply` holds its error message.
pub const PIER_SERVICE_ERROR: i32 = 2;
/// The name is invalid, the call is to itself, or the call depth is exceeded.
pub const PIER_SERVICE_REFUSED: i32 = 3;

// The same-toolchain fast lane.

/// The lane protocol version. `PierLaneDesc::protocol` must equal it or publishing is refused.
pub const PIER_LANE_PROTOCOL: u32 = 1;

pub const PIER_LANE_OK: i32 = 0;
/// Nobody publishes this name, because the mod is not installed.
pub const PIER_LANE_NOT_FOUND: i32 = 1;
/// It is published with a different fingerprint. Fall back to `service_call` and pass no
/// pointer.
pub const PIER_LANE_FINGERPRINT: i32 = 2;
/// The name is invalid, the lane is its own, the provider is disabled, or the protocol
/// does not match.
pub const PIER_LANE_REFUSED: i32 = 3;

// Packet direction and disposition.

pub const PIER_PKT_INBOUND: i32 = 0;
pub const PIER_PKT_OUTBOUND: i32 = 1;
pub const PIER_PKT_MASK_INBOUND: i32 = 1 << PIER_PKT_INBOUND;
pub const PIER_PKT_MASK_OUTBOUND: i32 = 1 << PIER_PKT_OUTBOUND;

/// Forward unchanged; the output of `replace` is ignored.
pub const PIER_PKT_PASS: i32 = 0;
/// Forward the body handed to `replace`.
pub const PIER_PKT_REPLACE: i32 = 1;
/// Consume the packet entirely.
pub const PIER_PKT_DROP: i32 = 2;

/// `registry_list`: every block type.
pub const PIER_REGISTRY_BLOCKS: i32 = 0;
/// `registry_list`: every item.
pub const PIER_REGISTRY_ITEMS: i32 = 1;
/// `registry_list`: every actor the level knows.
pub const PIER_REGISTRY_ENTITIES: i32 = 2;
/// `registry_list`: every command the engine's registry holds.
pub const PIER_REGISTRY_COMMANDS: i32 = 3;

// `mod_dir`: which directory of the mod.

/// The directory its manifest and dll are in.
pub const PIER_DIR_MOD: i32 = 0;
/// What the mod writes and keeps.
pub const PIER_DIR_DATA: i32 = 1;
/// What the operator edits.
pub const PIER_DIR_CONFIG: i32 = 2;
/// Its wording files.
pub const PIER_DIR_LANG: i32 = 3;

// `md_retire_dimension`. Every answer but OK changed nothing on the host.

/// Retired: dropped from the config, the tables and the factory.
pub const PIER_RETIRE_OK: i32 = 0;
/// The host has no dimension of this name; also the answer to a second call.
pub const PIER_RETIRE_NOT_FOUND: i32 = 1;
/// Its id could not be confirmed against the config.
pub const PIER_RETIRE_UNVERIFIED: i32 = 2;
/// `dimension_config.json` could not be written.
pub const PIER_RETIRE_SAVE_FAILED: i32 = 3;
/// This host was built without the dimension capability.
pub const PIER_RETIRE_UNAVAILABLE: i32 = 4;

// The native escape hatch. Every `native_*` slot but `native_enabled` answers one of these.

/// Done; the outputs are written.
pub const PIER_NATIVE_OK: i32 = 0;
/// `config.json` of the host does not set `native_detour` to true.
pub const PIER_NATIVE_DISABLED: i32 = 1;
/// No such symbol, pattern match, export, object or actor right now.
pub const PIER_NATIVE_NOT_FOUND: i32 = 2;
/// A null or malformed argument, an unknown kind, or an id this mod does not hold.
pub const PIER_NATIVE_REFUSED: i32 = 3;
/// The engine-side call failed, such as a detour that did not install.
pub const PIER_NATIVE_FAILED: i32 = 4;
