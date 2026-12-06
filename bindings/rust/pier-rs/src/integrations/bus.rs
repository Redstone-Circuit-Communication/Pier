//! The cross-mod event bus: broadcast, with no return value.
//!
//! Complementary to [`crate::integrations::service`]: the bus is one to many, returns nothing and guarantees no
//! order, while a service is one to one, returns a value and holds its name exclusively.
//!
//! # A mod does not receive its own publish
//!
//! A mod does not receive its own publish. Notifying yourself is a direct function call, and
//! publishing to yourself is the one cycle no depth limit can tell apart. A cross-mod cycle, A to B
//! to A, is caught by the depth cap, and hitting it discards the innermost publish with a log line.
//!
//! # The whole family is thread safe and a callback runs on the publisher's thread
//!
//! A callback therefore must not touch world state; touching it means `Host::schedule` back onto
//! the server thread. One handler may run concurrently on several publisher threads, so its
//! callback type is `Fn + Send + Sync`; use interior mutability for captured state.

use core::ffi::c_void;

use crate::rt::callback::{self, Token};
use crate::rt::error::{Error, Result};
use crate::rt::ffi::{r, s};
use crate::rt::logger::Logger;
use crate::rt::runtime::rt;
use crate::sys;

/// One subscription. Dropping it unsubscribes.
///
/// [`Subscription::forget`] keeps it alive until the mod unloads, when the host clears it.
#[must_use = "dropping it unsubscribes; keep it, or call forget() to keep it until the mod unloads"]
pub struct Subscription {
    id: u64,
    topic: String,
    /// The callback remains in the process registry until host unregistration succeeds.
    callback: Token,
}

impl Subscription {
    /// Returns the host-assigned identifier for this subscription.
    pub fn id(&self) -> u64 {
        self.id
    }

    /// Returns the topic this subscription listens to.
    pub fn topic(&self) -> &str {
        &self.topic
    }

    /// Keeps the subscription active until the host unloads this mod.
    ///
    /// Unlike dropping the value, this does not ask the host to unsubscribe.
    pub fn forget(mut self) {
        self.id = 0;
        // The process registry deliberately keeps the callback; the host will clear this
        // subscription when the mod unloads.
    }
}

impl Drop for Subscription {
    fn drop(&mut self) {
        if self.id == 0 {
            return;
        }
        let token = self.callback;
        if !crate::has_slot!(bus_unsubscribe) {
            Logger::get().warn(&format!(
                "host cannot unsubscribe from topic `{}`; its callback is retained to keep the host's cookie valid until process exit.",
                self.topic
            ));
            return;
        }
        let Some(f) = crate::__rt::api().bus_unsubscribe else {
            Logger::get().warn(&format!(
                "host has no bus_unsubscribe function for topic `{}`; its callback is retained to keep the host's cookie valid until process exit.",
                self.topic
            ));
            return;
        };
        if unsafe { f(rt().handle(), self.id) } {
            callback::retire(token);
        } else {
            // The host may still hold this cookie, so leave its callback registered.
            Logger::get().error(&format!(
                "unsubscribing from topic `{}` failed; its callback remains retained because the host may still call it.",
                self.topic
            ));
        }
    }
}

type Handler = dyn Fn(&str, &str) -> bool + Send + Sync + 'static;

/// Subscribes to a topic.
///
/// A `true` from the callback is a veto, which only [`publish_vetoable`] reads; an
/// ordinary [`publish`] ignores the return value.
pub fn subscribe(
    topic: &str,
    handler: impl Fn(&str, &str) -> bool + Send + Sync + 'static,
) -> Result<Subscription> {
    let f = crate::require_slot!(bus_subscribe, "subscribing to a bus topic");
    let token = callback::insert(Box::new(handler) as Box<Handler>).ok_or_else(|| {
        Error("registering the bus callback failed: callback cookie space is exhausted".to_owned())
    })?;
    let id = unsafe { f(rt().handle(), s(topic), trampoline, token.as_user()) };
    if id == 0 {
        callback::retire(token);
        return Err(Error(format!(
            "subscribing to topic `{topic}` failed: the topic is empty or too long, or the mod is not adopted yet"
        )));
    }
    Ok(Subscription {
        id,
        topic: topic.to_owned(),
        callback: token,
    })
}

/// Broadcasts. It returns how many subscribers really ran, and 0 is a normal result
/// meaning nobody is listening.
pub fn publish(topic: &str, payload: &str) -> Result<u32> {
    let f = crate::require_slot!(bus_publish, "publishing a bus message");
    Ok(unsafe { f(rt().handle(), s(topic), s(payload)) })
}

/// The result of one vetoable broadcast.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct Vetoable {
    /// A subscriber cast a veto.
    pub vetoed: bool,
    /// How many subscribers really ran. There is no short circuit: even after a veto the
    /// later observers still receive it, so they see a consistent stream.
    pub delivered: u32,
}

/// Broadcasts and collects the veto bit.
pub fn publish_vetoable(topic: &str, payload: &str) -> Result<Vetoable> {
    let f = crate::require_slot!(bus_publish_vetoable, "publishing a vetoable bus message");
    let mut delivered: u32 = 0;
    let vetoed = unsafe { f(rt().handle(), s(topic), s(payload), &mut delivered) };
    Ok(Vetoable { vetoed, delivered })
}

/// How many subscribers this topic currently has, across every mod.
///
/// For skipping the cost of assembling a payload nobody will read.
pub fn subscriber_count(topic: &str) -> u32 {
    if !crate::has_slot!(bus_subscriber_count) {
        return 0;
    }
    match crate::__rt::api().bus_subscriber_count {
        Some(f) => unsafe { f(s(topic)) },
        None => 0,
    }
}

/// # Safety
/// `user` must be a callback cookie created by `subscribe`; it is resolved without dereferencing it.
unsafe extern "C" fn trampoline(
    user: *mut c_void,
    topic: sys::PierStr,
    payload: sys::PierStr,
) -> bool {
    let Some(f) = callback::get::<Box<Handler>>(user) else {
        return false;
    };
    let t = r(topic);
    let p = r(payload);
    match std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| f(t, p))) {
        Ok(v) => v,
        Err(_) => {
            // A veto is the stronger action and should not be triggered by a bug. Treated as no
            // veto.
            Logger::get().error(&format!(
                "a subscription callback for topic `{t}` panicked. It was caught here and this one is treated as no veto."
            ));
            false
        }
    }
}

impl core::fmt::Debug for Subscription {
    fn fmt(&self, f: &mut core::fmt::Formatter<'_>) -> core::fmt::Result {
        f.debug_struct("Subscription")
            .field("id", &self.id)
            .field("topic", &self.topic)
            .finish_non_exhaustive()
    }
}
