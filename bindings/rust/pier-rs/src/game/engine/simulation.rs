use super::*;
use std::time::Duration;

/// The two native push overloads. Actor IDs are valid for mobs as well as players.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum Push {
    /// A vector impulse applied to the owner.
    Vector {
        /// Actor receiving the impulse.
        owner: i64,
        /// Whether the owner is a player.
        player: bool,
        /// Applied x, y and z velocity.
        delta: [f32; 3],
    },
    /// A collision between two actors.
    Collision {
        /// Actor initiating the collision.
        owner: i64,
        /// Other actor in the collision.
        other: i64,
        /// Whether either actor is a player.
        involves_player: bool,
        /// Whether only the owner receives the push.
        self_only: bool,
    },
}
/// Filters both push overloads. Return true to run the engine implementation.
pub fn filter_pushes(f: impl Fn(Push) -> bool + Send + Sync + 'static) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_PUSH, move |p, out| unsafe {
        let q = &*p.cast::<sys::PierEnginePush>();
        let e = if q.vector_push {
            Push::Vector {
                owner: q.owner,
                player: q.owner_is_player,
                delta: vec3(q.delta),
            }
        } else {
            Push::Collision {
                owner: q.owner,
                other: q.other,
                involves_player: q.owner_is_player || q.other_is_player,
                self_only: q.self_only,
            }
        };
        *out.cast::<bool>() = f(e);
    })
}
/// Coordinates and bounds of one native exposure query.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Visibility {
    /// Dimension containing the block source.
    pub dimension: i32,
    /// Center of the exposure rays.
    pub center: [f32; 3],
    /// Minimum corner of the target bounds.
    pub min: [f32; 3],
    /// Maximum corner of the target bounds.
    pub max: [f32; 3],
}
/// Looks up a visibility fraction before ray tracing and records the answer on a miss.
/// Return None for native evaluation. Fractions outside zero through one are ignored.
pub fn visibility_cache(
    lookup: impl Fn(Visibility) -> Option<f32> + Send + Sync + 'static,
    record: impl Fn(Visibility, f32) + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_VISIBILITY, move |p, out| unsafe {
        let q = &*p.cast::<sys::PierVisibilityQuery>();
        let key = Visibility {
            dimension: q.dimension,
            center: vec3(q.center),
            min: vec3(q.min),
            max: vec3(q.max),
        };
        if q.result < 0.0 {
            if let Some(value) = lookup(key) {
                *out.cast::<f32>() = value;
            }
        } else {
            record(key, q.result);
        }
    })
}
/// An association visited for a pending circuit update.
#[derive(Clone, Copy, Debug)]
pub struct CircuitLink {
    /// Pending component position.
    pub source: [i32; 3],
    /// Associated component position.
    pub target: [i32; 3],
    /// Whether the target is registered in the graph.
    pub present: bool,
    /// Whether the target is about to be added.
    pub pending_add: bool,
}
/// Retains the circuit associations for which the callback returns true.
pub fn retain_circuit_links(
    f: impl Fn(CircuitLink) -> bool + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_CIRCUIT, move |p, out| unsafe {
        let q = &*p.cast::<sys::PierCircuitLink>();
        *out.cast::<bool>() = f(CircuitLink {
            source: cell(q.source),
            target: cell(q.target),
            present: q.present,
            pending_add: q.pending_add,
        });
    })
}
/// Returns true to defer a policy update to the end of the outer player network batch.
/// Each deferred policy runs once; calls outside the batch retain their original timing.
pub fn batch_network_updates(
    f: impl Fn(u64) -> bool + Send + Sync + 'static,
) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_NETWORKING, move |p, out| unsafe {
        *out.cast::<bool>() = f(*p.cast::<u64>());
    })
}
/// A boundary inside one server Minecraft update, including catch-up ticks.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum FramePhase {
    /// The server update has started.
    Begin,
    /// A world tick is about to run.
    TickBegin,
    /// A world tick has returned.
    TickEnd,
    /// All work inside the update is complete.
    End,
}
/// The identity, boundary and monotonic timestamp of a server update.
#[derive(Clone, Copy, Debug)]
pub struct FrameBoundary {
    /// Identifies one update, including nested ticks.
    pub frame: u64,
    /// Position inside the update.
    pub phase: FramePhase,
    /// Elapsed time since an unspecified monotonic clock origin.
    pub time: Duration,
}
/// Observes whole server frames, including work before, between and after world ticks.
pub fn on_frame(f: impl Fn(FrameBoundary) + Send + Sync + 'static) -> Result<EngineHook> {
    listen(sys::PIER_ENGINE_FRAME, move |p, _| unsafe {
        let q = &*p.cast::<sys::PierFrameBoundary>();
        let phase = match q.phase {
            0 => FramePhase::Begin,
            1 => FramePhase::TickBegin,
            2 => FramePhase::TickEnd,
            3 => FramePhase::End,
            _ => return,
        };
        f(FrameBoundary {
            frame: q.frame,
            phase,
            time: Duration::from_nanos(q.time_ns),
        });
    })
}
