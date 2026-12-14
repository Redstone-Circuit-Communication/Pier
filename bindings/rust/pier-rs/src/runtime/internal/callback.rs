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
use std::sync::{Arc, LazyLock, Mutex, OnceLock};

use super::error::{Error, Result};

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

type CommandKey = (bool, String);
static COMMANDS: LazyLock<Mutex<HashMap<CommandKey, Token>>> = LazyLock::new(Mutex::default);

/// Replaces a command cookie only after the host accepts the new declaration.
pub(crate) fn bind_command<T: Any + Send + Sync>(
    client: bool,
    name: &str,
    handler: T,
    register: impl FnOnce(*mut c_void) -> bool,
) -> Result<bool> {
    let key = (client, name.to_owned());
    let token =
        insert(handler).ok_or_else(|| Error("no command callback cookies remain".into()))?;
    // Serialize host registration with cookie replacement. Registration does not execute commands.
    let mut commands = COMMANDS.lock().unwrap_or_else(|e| e.into_inner());
    let ok = register(token.as_user());
    let unused = if ok {
        commands.insert(key, token)
    } else {
        Some(token)
    };
    drop(commands);
    if let Some(old) = unused {
        retire(old);
    }
    Ok(ok)
}

pub(crate) fn clear_commands() {
    let old = std::mem::take(&mut *COMMANDS.lock().unwrap_or_else(|e| e.into_inner()));
    for token in old.into_values() {
        retire(token);
    }
}

/// Drops every callback state, at unload: the host has stopped dispatching to this mod and its
/// teardown removes every registration, so no cookie can be called again. Without this, a mod
/// reloaded in the same image keeps the states of its earlier run alive next to the new ones.
pub(crate) fn clear_all() {
    clear_commands();
    let old = std::mem::take(&mut *lock_callbacks());
    drop(old);
}

#[cfg(test)]
mod tests {
    use super::{bind_command, clear_commands, get, insert, retire};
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
    fn command_rebind_retains_only_the_accepted_handler_in_each_registry() {
        let name = "cookie_test";
        let bind = |client, value: u32, accept| {
            let mut user = std::ptr::null_mut();
            assert_eq!(
                bind_command(client, name, value, |p| {
                    user = p;
                    accept
                })
                .unwrap(),
                accept
            );
            user
        };
        let server = bind(false, 1, true);
        let client = bind(true, 2, true);
        let active = get::<u32>(client).unwrap();
        let refused = bind(true, 3, false);
        assert!(get::<u32>(refused).is_none());
        assert_eq!(*get::<u32>(client).unwrap(), 2);
        let replacement = bind(true, 4, true);
        assert!(get::<u32>(client).is_none());
        assert_eq!(*active, 2);
        assert_eq!(*get::<u32>(server).unwrap(), 1);
        assert_eq!(*get::<u32>(replacement).unwrap(), 4);
        clear_commands();
        assert!(get::<u32>(server).is_none() && get::<u32>(replacement).is_none());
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
