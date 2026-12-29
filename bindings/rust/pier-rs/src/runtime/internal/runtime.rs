//! The single runtime state in the process: the host's function table and this mod's handle.
//!
//! A slot is called without a test. The handshake in `registration.rs` took the table only
//! when the host is of this crate's ABI version, its table begins with this crate's and no slot is NULL;
//! a capability the host was built without is a stub that answers the zero value of its return
//! type, and is asked through its own query slot (contract §2.2).

use std::sync::atomic::{AtomicPtr, Ordering};

use crate::rt::handle::Handle;
use crate::sys;

pub(crate) struct Runtime {
    pub(crate) api: sys::PierApi,
    handle: Handle,
}

/// A `OnceLock` can be set once only. `/pier reload` does not unload the image and runs
/// `pier_main_v3` again, so a second `set` necessarily fails, a pier-rs mod cannot reload at
/// all, and the SDK prints not one log line on failure. Every `pier_main_v3` receives a new
/// `PierModHandle`, since the old HostedMod is destroyed and the old handle dangles.
///
/// A reload of the same image hands over the same host table, so the `Runtime` already there
/// is kept and only its handle changes: nothing is allocated again. A table that differs, which
/// takes another host in the same process, gets a new `Runtime`, and the old one is not freed,
/// since a callback still running may hold a `&'static` into it.
static RUNTIME: AtomicPtr<Runtime> = AtomicPtr::new(core::ptr::null_mut());

fn same_table(a: &sys::PierApi, b: &sys::PierApi) -> bool {
    let size = std::mem::size_of::<sys::PierApi>();
    // SAFETY: both are whole `PierApi` values, read as their bytes.
    unsafe {
        std::slice::from_raw_parts((a as *const sys::PierApi).cast::<u8>(), size)
            == std::slice::from_raw_parts((b as *const sys::PierApi).cast::<u8>(), size)
    }
}

pub(crate) fn set_runtime(api: sys::PierApi, handle: sys::PierModHandle) -> bool {
    let held = RUNTIME.load(Ordering::Acquire);
    // SAFETY: a non-null pointer comes from Box::into_raw below and is never freed.
    if let Some(held) = unsafe { held.as_ref() } {
        if same_table(&held.api, &api) {
            held.handle.set(handle);
            return true;
        }
    }
    let fresh = Box::into_raw(Box::new(Runtime {
        api,
        handle: Handle::new(handle),
    }));
    RUNTIME.store(fresh, Ordering::Release);
    true
}

impl Runtime {
    pub(crate) fn handle(&self) -> sys::PierModHandle {
        self.handle.get()
    }
}

/// The host function table. `slot!` uses it after expansion, so it is public.
#[inline]
pub fn api() -> &'static sys::PierApi {
    &rt().api
}

/// For diagnostics: the ABI version and table length of the host.
#[inline]
pub fn host_abi() -> (u32, usize) {
    let r = rt();
    (r.api.abi_version, r.api.struct_size as usize)
}

pub(crate) fn rt() -> &'static Runtime {
    let p = RUNTIME.load(Ordering::Acquire);
    if p.is_null() {
        panic!("the Pier runtime is not initialized yet; is register_mod! missing?");
    }
    // SAFETY: the pointer comes from Box::into_raw and is never freed; see the comment on
    // RUNTIME.
    unsafe { &*p }
}

/// The ticket of a scheduled task.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub struct TaskId(pub(crate) u64);

impl TaskId {
    /// The sentinel returned when a scheduling request could not be created.
    pub const NONE: TaskId = TaskId(0);

    /// Returns whether this ID refers to a scheduled task rather than [`TaskId::NONE`].
    pub fn is_valid(self) -> bool {
        self.0 != 0
    }

    /// Returns the underlying host task ID.
    pub fn raw(self) -> u64 {
        self.0
    }
}

/// The host function behind a slot, called without a test.
///
/// Every slot is filled (contract §2.1) and stays where it is within an ABI version (§2.2); the
/// handshake checked both once, at load. Usage: `crate::slot!(md_add_dimension)(args)`.
#[macro_export]
#[doc(hidden)]
macro_rules! slot {
    ($field:ident) => {
        $crate::__rt::api().$field
    };
}
