//! The mod-side handshake and the lifecycle fence.
//!
//! # The handshake: the one compatibility check
//!
//! It matches the host side in `pier-host/src/ModHost.cpp`: the host is of this crate's ABI
//! version, its table begins with this crate's and has no NULL slot, and bit 0 of
//! `host_flags` and of `mod_flags` agree (contract §2.2). After it no call tests a slot.
//!
//! All three lifecycle callbacks sit inside a `catch_unwind`: a panic crossing
//! `extern "C"` is undefined behavior, so it is caught into a `false` plus a log line and
//! the host takes its normal rollback path.

use std::panic::{catch_unwind, AssertUnwindSafe};
use std::sync::Mutex;

use crate::rt::error::{Error, Result};
use crate::rt::logger::Logger;
use crate::rt::trace;
use crate::runtime::context::ModContext;
use crate::sys;

/// One Pier mod.
///
/// `Send` is what makes `ModSlot<T>`, a `Mutex<Option<T>>`, genuinely `Sync`: a lifecycle
/// callback may be entered on a different thread, since the host allows `unload` and a
/// cross-mod service call to come from another thread.
pub trait LeviMod: Sized + Send + 'static {
    /// Load. An `Err` makes the host treat loading as failed and roll back, with the teardown
    /// steps running as usual.
    fn on_load(ctx: &ModContext) -> Result<Self>;

    /// Called when the host enables the mod. The default implementation does nothing.
    /// Returning `Err` reports the lifecycle callback as failed to the host.
    fn on_enable(&mut self, _ctx: &ModContext) -> Result<()> {
        Ok(())
    }
    /// Called when the host disables the mod. The default implementation does nothing.
    /// Returning `Err` reports the lifecycle callback as failed to the host.
    fn on_disable(&mut self, _ctx: &ModContext) -> Result<()> {
        Ok(())
    }
    /// Called before the mod instance is dropped. The default implementation does nothing.
    /// Returning `Err` reports the lifecycle callback as failed to the host.
    fn on_unload(&mut self, _ctx: &ModContext) -> Result<()> {
        Ok(())
    }
}

#[doc(hidden)]
pub struct ModSlot<T: LeviMod>(pub Mutex<Option<T>>);

/// The handshake. It returns true on success and only false on failure, never panicking.
///
/// A failure logs as clearly as it can, but note that logging itself goes through
/// `api.log` while this is precisely where whether that api can be trusted is being
/// decided. It is therefore used only after the length check has passed, and an earlier
/// failure can only be reported by the host, which prints that the vtable of the mod
/// declares an insufficient length.
///
/// # Safety
/// The `pier_main_v3` call `register_mod!` expands to, where `api` comes from the host.
#[doc(hidden)]
pub unsafe fn __init_runtime(api: *const sys::PierApi, handle: sys::PierModHandle) -> bool {
    if api.is_null() {
        return false;
    }
    let host_size = std::ptr::addr_of!((*api).struct_size).read() as usize;
    let version = std::ptr::addr_of!((*api).abi_version).read();

    // The whole compatibility check, once. Within one ABI version the table only grows, at its
    // end (contract §2.2), so the host is of this version with a table at least as long as the
    // one this crate was built against, or the mod does not load. After this, no call tests a
    // slot.
    let own_size = core::mem::size_of::<sys::PierApi>();
    if version != sys::PIER_ABI_VERSION || host_size < own_size {
        return false;
    }
    // Every host of the version has the table it was released with, and this is its fingerprint.
    if std::ptr::addr_of!((*api).layout).read() != sys::PIER_ABI_LAYOUT {
        return false;
    }

    // The host fills every slot (contract §2.1). A NULL one would be a host bug, and a NULL
    // function pointer in the typed table below would be undefined behaviour, so the raw words
    // are looked at before the table is read as `PierApi`.
    let header = core::mem::offset_of!(sys::PierApi, log);
    let words = (own_size - header) / core::mem::size_of::<usize>();
    let first = api.cast::<u8>().add(header).cast::<usize>();
    if (0..words).any(|i| first.add(i).read_unaligned() == 0) {
        return false;
    }

    // The target flags are checked here and by the host. Here lets the mod say so in its own
    // log; the host's check is the authoritative one, since a mod may skip its own.
    if (std::ptr::addr_of!((*api).host_flags).read() & sys::PIER_FLAG_CLIENT)
        != mod_flags() & sys::PIER_FLAG_CLIENT
    {
        return false;
    }

    // As long is not yet the same: another build can have added other slots to the version. The
    // host says what its table is where this crate's ends.
    let table = api.read();
    if (table.table_layout)(own_size as u32) != sys::PIER_ABI_TABLE_LAYOUT {
        return false;
    }

    crate::rt::runtime::set_runtime(table, handle)
}

/// The `mod_flags` of this build.
///
/// This is the only effect the `client` feature has in v1: it adds and removes no API
/// (contract §2.1, the layout is identical on every target).
#[doc(hidden)]
pub const fn mod_flags() -> u32 {
    #[cfg(feature = "client")]
    {
        sys::PIER_FLAG_CLIENT
    }
    #[cfg(not(feature = "client"))]
    {
        0
    }
}

#[doc(hidden)]
pub fn __lifecycle<T: LeviMod>(slot: &'static ModSlot<T>, stage: u8) -> bool {
    let ctx = ModContext::new();
    let run = || -> Result<()> {
        let mut guard = slot.0.lock().map_err(|_| {
            Error("the mod state is poisoned, because a previous callback panicked".into())
        })?;
        let Some(instance) = guard.as_mut() else {
            return Err(Error(
                "there is no mod instance; is this a repeated unload?".into(),
            ));
        };
        match stage {
            1 => instance.on_enable(&ctx),
            2 => instance.on_disable(&ctx),
            3 => {
                instance.on_unload(&ctx)?;
                // on_unload runs before the instance is dropped. The other order would leave the
                // cleanup a user does with &mut self inside on_unload nowhere to happen.
                *guard = None;
                Ok(())
            }
            _ => Ok(()),
        }
    };
    let name = match stage {
        1 => "enable",
        2 => "disable",
        3 => "unload",
        _ => "unknown",
    };
    let run = || trace::span(trace::Kind::Lifecycle, name, run);
    let ok = match catch_unwind(AssertUnwindSafe(run)) {
        Ok(Ok(())) => true,
        Ok(Err(e)) => {
            Logger::get().error(&format!(
                "the lifecycle callback at stage {stage} failed: {e}"
            ));
            false
        }
        Err(_) => {
            Logger::get().error(&format!(
                "the lifecycle callback at stage {stage} panicked. It was caught here, since a \
                 panic crossing an extern \"C\" boundary is undefined behavior."
            ));
            false
        }
    };
    if ok && stage == 1 {
        trace::enabled();
    }
    if ok && stage == 3 {
        super::callback::clear_all();
    }
    ok
}

#[doc(hidden)]
pub fn __load<T: LeviMod>(slot: &'static ModSlot<T>) -> bool {
    let ctx = ModContext::new();
    let ok = match catch_unwind(AssertUnwindSafe(|| T::on_load(&ctx))) {
        Ok(Ok(instance)) => {
            // `lock()` cannot be poisoned here, since this is the first touch of that lock.
            match slot.0.lock() {
                Ok(mut g) => {
                    *g = Some(instance);
                    true
                }
                Err(_) => {
                    Logger::get().error("the mod state slot was already poisoned at load time, so loading is treated as failed");
                    false
                }
            }
        }
        Ok(Err(e)) => {
            Logger::get().error(&format!("on_load failed: {e}"));
            false
        }
        Err(_) => {
            Logger::get().error("on_load panicked. It was caught here.");
            false
        }
    };
    if !ok {
        super::callback::clear_commands();
    }
    ok
}

/// Generates the `pier_main_v3` entry point. Written once per mod.
///
/// ```ignore
/// struct MyMod;
/// impl LeviMod for MyMod { /* ... */ }
/// levilamina::register_mod!(MyMod);
/// ```
#[macro_export]
macro_rules! register_mod {
    ($ty:ty) => {
        #[doc(hidden)]
        static __PIER_SLOT: $crate::ModSlot<$ty> = $crate::ModSlot(::std::sync::Mutex::new(None));

        /// The host looks for this symbol alone and refuses to load explicitly when it is absent
        /// (contract §2.4).
        #[no_mangle]
        pub unsafe extern "C" fn pier_main_v3(
            api: *const $crate::sys::PierApi,
            handle: $crate::sys::PierModHandle,
            out: *mut $crate::sys::PierModVTable,
        ) -> bool {
            if out.is_null() {
                return false;
            }
            // The header first, callbacks empty: a mod that refuses the host's table below has
            // still said which table it was built against, and the host tells the operator.
            (*out) = $crate::sys::PierModVTable {
                struct_size: ::core::mem::size_of::<$crate::sys::PierModVTable>() as u32,
                abi_version: $crate::sys::PIER_ABI_VERSION,
                mod_flags: $crate::__rt::mod_flags(),
                layout: $crate::sys::PIER_ABI_TABLE_LAYOUT,
                instance: ::core::ptr::null_mut(),
                on_enable: None,
                on_disable: None,
                on_unload: None,
            };
            if !$crate::__init_runtime(api, handle) {
                return false;
            }
            if !$crate::__load::<$ty>(&__PIER_SLOT) {
                return false;
            }
            unsafe extern "C" fn on_enable(_: *mut ::core::ffi::c_void) -> bool {
                $crate::__lifecycle::<$ty>(&__PIER_SLOT, 1)
            }
            unsafe extern "C" fn on_disable(_: *mut ::core::ffi::c_void) -> bool {
                $crate::__lifecycle::<$ty>(&__PIER_SLOT, 2)
            }
            unsafe extern "C" fn on_unload(_: *mut ::core::ffi::c_void) -> bool {
                $crate::__lifecycle::<$ty>(&__PIER_SLOT, 3)
            }
            // `struct_size` is filled by the mod with the length it compiled, and the host reads
            // only the fields within it, so the vtable can also gain callbacks without an ABI
            // version bump.
            (*out) = $crate::sys::PierModVTable {
                struct_size: ::core::mem::size_of::<$crate::sys::PierModVTable>() as u32,
                abi_version: $crate::sys::PIER_ABI_VERSION,
                mod_flags: $crate::__rt::mod_flags(),
                layout: $crate::sys::PIER_ABI_TABLE_LAYOUT,
                instance: ::core::ptr::null_mut(),
                on_enable: Some(on_enable),
                on_disable: Some(on_disable),
                on_unload: Some(on_unload),
            };
            true
        }
    };
}

#[cfg(test)]
mod handshake_tests {
    use super::*;

    /// The host's `table_layout` for a table that begins with this crate's.
    unsafe extern "C" fn own_table(size: u32) -> u32 {
        if size as usize == std::mem::size_of::<sys::PierApi>() {
            sys::PIER_ABI_TABLE_LAYOUT
        } else {
            0
        }
    }

    /// The same for one that is as long and grew by other slots.
    unsafe extern "C" fn other_table(_size: u32) -> u32 {
        sys::PIER_ABI_TABLE_LAYOUT ^ 1
    }

    /// A table that says it is `len` bytes long, from a host of `version`, with `layout_at` as
    /// its `table_layout` and every other slot pointing somewhere.
    fn table(version: u32, len: usize, layout_at: unsafe extern "C" fn(u32) -> u32) -> Vec<usize> {
        // A later host's table is longer than this crate's.
        let words = std::mem::size_of::<sys::PierApi>() / std::mem::size_of::<usize>() + 4;
        let mut t = vec![accepted as *const () as usize; words];
        let api = t.as_mut_ptr().cast::<sys::PierApi>();
        unsafe {
            std::ptr::addr_of_mut!((*api).struct_size).write(len as u32);
            std::ptr::addr_of_mut!((*api).abi_version).write(version);
            std::ptr::addr_of_mut!((*api).host_flags).write(mod_flags() & sys::PIER_FLAG_CLIENT);
            std::ptr::addr_of_mut!((*api).layout).write(sys::PIER_ABI_LAYOUT);
            std::ptr::addr_of_mut!((*api).table_layout).write(layout_at);
        }
        t
    }

    fn accepted(t: &[usize]) -> bool {
        unsafe { __init_runtime(t.as_ptr().cast(), std::ptr::null_mut()) }
    }

    const V: u32 = sys::PIER_ABI_VERSION;
    const FULL: usize = std::mem::size_of::<sys::PierApi>();

    #[test]
    fn a_host_whose_table_begins_with_this_one_is_taken() {
        assert!(accepted(&table(V, FULL, own_table)));
        assert!(
            accepted(&table(V, FULL + 32, own_table)),
            "a later Pier of the version, with slots added"
        );
    }

    #[test]
    fn another_version_a_shorter_table_and_a_hole_are_refused() {
        assert!(!accepted(&table(V + 1, FULL, own_table)), "another version");
        assert!(!accepted(&table(V, FULL - 8, own_table)), "a shorter table");
        let mut hole = table(V, FULL, own_table);
        hole[FULL / std::mem::size_of::<usize>() - 1] = 0;
        assert!(!accepted(&hole), "a NULL slot");
        let mut other_release = table(V, FULL, own_table);
        unsafe {
            std::ptr::addr_of_mut!((*other_release.as_mut_ptr().cast::<sys::PierApi>()).layout)
                .write(sys::PIER_ABI_LAYOUT ^ 1);
        }
        assert!(!accepted(&other_release), "the version was released twice");
    }

    #[test]
    fn a_table_as_long_that_grew_by_other_slots_is_refused() {
        assert!(!accepted(&table(V, FULL, other_table)));
        assert!(!accepted(&table(V, FULL + 32, other_table)));
    }
}
