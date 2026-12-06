//! Synchronous engine decisions, frame timing, and reversible server settings.
//! Install listeners on the server thread. A callback runs on the engine thread that made the
//! call: use its borrowed operations and thread-safe state, and schedule other game work.

mod chunks;
mod players;
mod settings;
mod simulation;
pub use chunks::{
    on_random_ticks, park_chunks, select_random_chunk, ChunkChoice, ChunkPosition, ChunkReadiness,
    ChunkSelection, PublishedChunk, RandomTickAccess,
};
pub use players::{
    filter_waypoint_groups, on_locator, select_packet_recipients, style_waypoints,
    use_player_snapshots, LocatorEvent, LocatorPair, PacketRecipient, PlayerIteration,
    SentLocation, TextureBand, WaypointGroup, WaypointStyle, WaypointView,
};
pub use settings::{
    chunk_cache_limits, map_trackers, override_chunk_cache_limits, override_worker_backlog,
    remove_map_trackers, worker_backlog, ChunkCacheLimits, MapTracker, SettingOverride,
};
pub use simulation::{
    batch_network_updates, filter_pushes, on_frame, retain_circuit_links, visibility_cache,
    CircuitLink, FrameBoundary, FramePhase, Push, Visibility,
};

use crate::rt::{
    callback,
    error::{Error, Result},
    runtime::rt,
};
use crate::sys;
use std::ffi::c_void;

type Handler = Box<dyn Fn(*const c_void, *mut c_void) + Send + Sync>;

/// Owns one interception point. Release it to resume native behavior.
#[must_use = "dropping the hook releases the interception point"]
pub struct EngineHook {
    id: u64,
    token: Option<callback::Token>,
}
impl EngineHook {
    /// Releases the registration. A callback already in progress may finish.
    pub fn close(mut self) -> Result<()> {
        self.release()
    }
    fn release(&mut self) -> Result<()> {
        let Some(token) = self.token.take() else {
            return Ok(());
        };
        let release = crate::require_slot!(engine_unlisten, "releasing an engine hook");
        let ok = unsafe { release(rt().handle(), self.id) };
        callback::retire(token);
        if ok {
            Ok(())
        } else {
            Err(Error("engine hook was not owned by this mod".into()))
        }
    }
}
impl Drop for EngineHook {
    fn drop(&mut self) {
        if let Err(error) = self.release() {
            crate::rt::logger::Logger::get().warn(&error.to_string());
        }
    }
}
unsafe extern "C" fn trampoline(user: *mut c_void, input: *const c_void, decision: *mut c_void) {
    let Some(f) = callback::get::<Handler>(user) else {
        return;
    };
    if std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| f(input, decision))).is_err() {
        crate::rt::logger::Logger::get()
            .error("engine callback panicked; retaining the native decision");
    }
}
fn listen(
    point: i32,
    handler: impl Fn(*const c_void, *mut c_void) + Send + Sync + 'static,
) -> Result<EngineHook> {
    let register = crate::require_slot!(engine_listen, "installing an engine hook");
    let _ = crate::require_slot!(engine_unlisten, "releasing an engine hook");
    let token = callback::insert(Box::new(handler) as Handler)
        .ok_or_else(|| Error("no engine callback cookies remain".into()))?;
    let id = unsafe { register(rt().handle(), point, trampoline, token.as_user()) };
    if id == 0 {
        callback::retire(token);
        return Err(Error(format!(
            "engine point {point} is unavailable or already owned"
        )));
    }
    Ok(EngineHook {
        id,
        token: Some(token),
    })
}
fn vec3(v: sys::PierEngineVec3) -> [f32; 3] {
    [v.x, v.y, v.z]
}
fn cell(v: sys::PierEngineCell) -> [i32; 3] {
    [v.x, v.y, v.z]
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::sync::{
        atomic::{AtomicBool, Ordering},
        Arc,
    };

    #[test]
    fn retiring_a_callback_during_dispatch_suppresses_the_next_call() {
        let count = Arc::new(AtomicBool::new(false));
        let token = Arc::new(std::sync::OnceLock::new());
        let copy = token.clone();
        let seen = count.clone();
        let h: Handler = Box::new(move |_, out| {
            assert!(!seen.swap(true, Ordering::Relaxed));
            callback::retire(*copy.get().unwrap());
            unsafe {
                *out.cast::<bool>() = false;
            }
        });
        let id = callback::insert(h).unwrap();
        token.set(id).unwrap();
        let mut allow = true;
        unsafe {
            trampoline(id.as_user(), std::ptr::null(), (&raw mut allow).cast());
        }
        assert!(!allow && count.load(Ordering::Relaxed));
        allow = true;
        unsafe {
            trampoline(id.as_user(), std::ptr::null(), (&raw mut allow).cast());
        }
        assert!(allow);
    }
}
