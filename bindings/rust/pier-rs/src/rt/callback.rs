//! Stable opaque cookies for callbacks handed to the host.
//!
//! The host may snapshot a callback before unregistering it, then enter the trampoline
//! after unregister returns. The `user` value must therefore not point at an allocation
//! that unregister can free. It is an integer cookie only; it is never dereferenced.
//!
//! A trampoline resolves the cookie under the registry lock and clones an `Arc` before
//! releasing that lock. Successful unregister removes the registry's reference. A callback
//! that already resolved the cookie keeps its own reference until it returns; one that has
//! not resolved it yet observes the missing entry and safely does nothing.

use std::any::Any;
use std::collections::HashMap;
use std::ffi::c_void;
use std::num::NonZeroUsize;
use std::sync::atomic::{AtomicUsize, Ordering};
use std::sync::{Arc, Mutex, OnceLock};

type Entry = Arc<dyn Any + Send + Sync>;

static NEXT_COOKIE: AtomicUsize = AtomicUsize::new(1);
static CALLBACKS: OnceLock<Mutex<HashMap<usize, Entry>>> = OnceLock::new();

/// A process-unique callback cookie. It is opaque to the host and is never dereferenced.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub(crate) struct Token(NonZeroUsize);

impl Token {
    pub(crate) fn as_user(self) -> *mut c_void {
        std::ptr::with_exposed_provenance_mut(self.0.get())
    }
}

fn callbacks() -> &'static Mutex<HashMap<usize, Entry>> {
    CALLBACKS.get_or_init(|| Mutex::new(HashMap::new()))
}

fn lock_callbacks() -> std::sync::MutexGuard<'static, HashMap<usize, Entry>> {
    callbacks()
        .lock()
        .unwrap_or_else(|poisoned| poisoned.into_inner())
}

/// Store one callback state and return the opaque value to pass as ABI `user`.
///
/// `None` means the cookie space was exhausted, which is practically unreachable but must
/// not wrap and alias a still-live callback.
pub(crate) fn insert<T>(value: T) -> Option<Token>
where
    T: Any + Send + Sync + 'static,
{
    let raw = NEXT_COOKIE
        .fetch_update(Ordering::Relaxed, Ordering::Relaxed, |next| {
            next.checked_add(1)
        })
        .ok()?;
    let id = NonZeroUsize::new(raw)?;
    lock_callbacks().insert(id.get(), Arc::new(value));
    Some(Token(id))
}

/// Resolve a cookie and acquire a strong reference before returning to the caller.
pub(crate) fn get<T>(user: *mut c_void) -> Option<Arc<T>>
where
    T: Any + Send + Sync + 'static,
{
    let id = user.expose_provenance();
    if id == 0 {
        return None;
    }
    let entry = lock_callbacks().get(&id)?.clone();
    Arc::downcast(entry).ok()
}

/// Retire a callback after the host has confirmed its registration was removed.
///
/// Drop the removed entry after releasing the registry lock: user-captured values may have
/// destructors that call back into this module.
pub(crate) fn retire(token: Token) {
    let removed = { lock_callbacks().remove(&token.0.get()) };
    drop(removed);
}

#[cfg(test)]
mod tests {
    use super::{get, insert, retire};
    use std::ffi::c_void;
    use std::sync::atomic::{AtomicUsize, Ordering};
    use std::sync::{Arc, Barrier};

    struct DropProbe(Arc<AtomicUsize>);

    impl Drop for DropProbe {
        fn drop(&mut self) {
            self.0.fetch_add(1, Ordering::SeqCst);
        }
    }

    #[test]
    fn retirement_keeps_an_in_flight_callback_alive() {
        let drops = Arc::new(AtomicUsize::new(0));
        let token = insert(DropProbe(drops.clone())).expect("cookie allocated");
        let in_flight = get::<DropProbe>(token.as_user()).expect("callback resolved");

        retire(token);

        assert!(get::<DropProbe>(token.as_user()).is_none());
        assert_eq!(drops.load(Ordering::SeqCst), 0);
        drop(in_flight);
        assert_eq!(drops.load(Ordering::SeqCst), 1);
    }

    #[test]
    fn unregister_racing_with_a_resolved_callback_is_safe() {
        let drops = Arc::new(AtomicUsize::new(0));
        let token = insert(DropProbe(drops.clone())).expect("cookie allocated");
        let user = token.as_user() as usize;
        let resolved = Arc::new(Barrier::new(2));
        let resume = Arc::new(Barrier::new(2));

        let worker_resolved = resolved.clone();
        let worker_resume = resume.clone();
        let worker = std::thread::spawn(move || {
            let user = user as *mut c_void;
            let callback = get::<DropProbe>(user).expect("callback resolved");
            worker_resolved.wait();
            worker_resume.wait();
            assert_eq!(callback.0.load(Ordering::SeqCst), 0);
        });

        resolved.wait();
        retire(token);
        assert_eq!(drops.load(Ordering::SeqCst), 0);
        resume.wait();
        worker.join().expect("callback worker completed");
        assert_eq!(drops.load(Ordering::SeqCst), 1);
    }
}
