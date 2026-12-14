//! The mod-side handshake and the lifecycle fence.
//!
//! # The handshake: the one compatibility check
//!
//! It matches the host side in `pier-host/src/ModHost.cpp`: the host is of this crate's ABI
//! version, its table is at least as long as this crate's and has no NULL slot, and bit 0 of
//! `host_flags` and of `mod_flags` agree (contract §2.2). After it no call tests a slot.
//!
//! All three lifecycle callbacks sit inside a `catch_unwind`: a panic crossing
//! `extern "C"` is undefined behavior, so it is caught into a `false` plus a log line and
//! the host takes its normal rollback path.

use std::panic::{catch_unwind, AssertUnwindSafe};
use std::sync::Mutex;

use crate::rt::error::{Error, Result};
use crate::rt::logger::Logger;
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

    // The whole compatibility check, once. Within one ABI version the table never changes
    // (contract §2.2), so the host is of this version with a table at least as long as the one
    // this crate was built against, or the mod does not load. After this, no call tests a slot.
    if version != sys::PIER_ABI_VERSION || host_size < core::mem::size_of::<sys::PierApi>() {
        return false;
    }
    // Same version, same table: an unreleased version's table can still change, and the
    // fingerprint is what tells a host built from another one.
    if std::ptr::addr_of!((*api).layout).read() != sys::PIER_ABI_LAYOUT {
        return false;
    }

    // The host fills every slot (contract §2.1). A NULL one would be a host bug, and a NULL
    // function pointer in the typed table below would be undefined behaviour, so the raw words
    // are looked at before the table is read as `PierApi`.
    let header = core::mem::offset_of!(sys::PierApi, log);
    let words = (core::mem::size_of::<sys::PierApi>() - header) / core::mem::size_of::<usize>();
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

    crate::rt::runtime::set_runtime(api.read(), handle)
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
                layout: $crate::sys::PIER_ABI_LAYOUT,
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
                layout: $crate::sys::PIER_ABI_LAYOUT,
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

    /// A table of `len` bytes from a host of `version`, every slot pointing at `target`.
    fn table(version: u32, len: usize, target: usize) -> Vec<usize> {
        let words = std::mem::size_of::<sys::PierApi>() / std::mem::size_of::<usize>();
        let mut t = vec![target; words];
        let p = t.as_mut_ptr().cast::<u32>();
        unsafe {
            p.write(len as u32);
            p.add(1).write(version);
            p.add(2).write(mod_flags() & sys::PIER_FLAG_CLIENT);
            p.add(3).write(sys::PIER_ABI_LAYOUT);
        }
        t
    }

    fn accepted(t: &[usize]) -> bool {
        unsafe { __init_runtime(t.as_ptr().cast(), std::ptr::null_mut()) }
    }

    #[test]
    fn only_a_complete_table_of_this_abi_version_is_taken() {
        let full = std::mem::size_of::<sys::PierApi>();
        let target = accepted as *const () as usize;
        assert!(
            !accepted(&table(sys::PIER_ABI_VERSION + 1, full, target)),
            "another version"
        );
        assert!(
            !accepted(&table(sys::PIER_ABI_VERSION, full - 8, target)),
            "a shorter table"
        );
        let mut wrong_layout = table(sys::PIER_ABI_VERSION, full, target);
        unsafe {
            std::ptr::addr_of_mut!((*wrong_layout.as_mut_ptr().cast::<sys::PierApi>()).layout)
                .write(sys::PIER_ABI_LAYOUT ^ 1);
        }
        assert!(!accepted(&wrong_layout), "another layout");
        let mut hole = table(sys::PIER_ABI_VERSION, full, target);
        let last = hole.len() - 1;
        hole[last] = 0;
        assert!(!accepted(&hole), "a NULL slot");
        assert!(accepted(&table(sys::PIER_ABI_VERSION, full, target)));
    }
}
