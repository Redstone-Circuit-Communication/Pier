//! Server runtime control: freezing, stepping and warping ticks, plus performance sampling broken
//! down by subsystem.
//! These do not live in [`crate::runtime::host`]: that layer speaks about the host itself, meaning
//! scheduling, executing commands and the operating system, and holds for another game, while a
//! tick is the rhythm of the world simulation and is a game concept.
//!
//! # A hook is installed and never removed
//!
//! The detour installs lazily on the first call and stays. The reason is that a control call may
//! come from a command handler executing inside the tick, where removing a hook is unsafe. The idle
//! cost is one predictable branch per frame.
//!
//! # Players still move while frozen
//!
//! Freezing stops mobs, blocks, redstone and time. Movement is client authoritative and the network
//! runs outside the level tick, so players keep walking and chatting.

use crate::data::nbt::NbtValue;
use crate::rt::error::{Error, Result};
use crate::rt::ffi::call_out_str;

/// Inclusive time and call count for one engine operation.
#[derive(Debug, Clone, serde::Deserialize)]
pub struct Timing {
    /// Total elapsed nanoseconds.
    pub ns: u64,
    /// Number of completed calls.
    pub calls: u64,
}
/// Timing attributed to a chunk during the sampling window.
#[derive(Debug, Clone, serde::Deserialize)]
pub struct ChunkTiming {
    /// Dimension identifier.
    pub dim: i32,
    /// Chunk x coordinate.
    pub x: i32,
    /// Chunk z coordinate.
    pub z: i32,
    /// Inclusive chunk tick time.
    pub tick: Timing,
    /// Time draining the scheduled queue.
    pub scheduled: Timing,
    /// Time draining the random queue.
    pub random: Timing,
    /// Largest scheduled queue at entry to a drain.
    pub peak_scheduled: usize,
    /// Largest random queue at entry to a drain.
    pub peak_random: usize,
}
/// Largest queue seen at a drain, grouped by the position of its first pending entry.
#[derive(Debug, Clone, serde::Deserialize)]
pub struct QueuePeak {
    /// Dimension where the queue was drained.
    pub dim: i32,
    /// Chunk x coordinate of the first block in the queue.
    pub x: i32,
    /// Chunk z coordinate of the first block in the queue.
    pub z: i32,
    /// Maximum entry count across scheduled and random queue drains for this chunk.
    pub entries: usize,
}
/// Actor ticks grouped by dimension, entity identifier and name tag.
#[derive(Debug, Clone, serde::Deserialize)]
pub struct ActorTiming {
    /// Dimension identifier.
    pub dim: i32,
    /// Canonical entity identifier.
    pub type_name: String,
    /// Display name tag after the tick.
    pub name: String,
    /// Inclusive time spent ticking this group of actors.
    pub tick: Timing,
}
/// Attribution collected by [`Server::begin_detailed_profile`]. Times include nested calls.
#[derive(Debug, Clone, serde::Deserialize)]
pub struct DetailedProfile {
    /// Engine profiler duration for each sampled tick, in nanoseconds and in sample order.
    pub tick_ns: Vec<u64>,
    /// Timed chunks in all sampled dimensions.
    pub chunks: Vec<ChunkTiming>,
    /// Queue peaks by first pending entry. Older hosts omit this measurement.
    pub queue_peaks: Option<Vec<QueuePeak>>,
    /// Timed entity types and names.
    pub actors: Vec<ActorTiming>,
    /// Inclusive time inside dimension ticks.
    pub dimensions: Timing,
    /// Time updating redstone signals across dimensions.
    pub redstone: Timing,
    /// Time spent ticking block entities.
    pub block_entities: Timing,
    /// Time from the first chunk spawner returning or being skipped until the next queue drain.
    pub block_work: Timing,
    /// Time inside the chunk spawner.
    pub spawning: Timing,
    /// Time inside the level entity systems.
    pub entity_systems: Timing,
    /// Time updating the redstone scene graph.
    pub circuit_update: Timing,
}

/// Snapshot of the engine timer used to advance the simulation.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct SimulationClock {
    /// Time multiplier, where 1.0 is normal speed.
    pub scale: f32,
    /// Remaining engine step count at the instant of the read.
    pub stepping_ticks: f32,
}

/// The server runtime facade. Zero sized.
#[derive(Clone, Copy)]
pub struct Server(());

impl Server {
    /// Returns the zero-sized server control facade.
    pub fn get() -> Server {
        Server(())
    }

    /// Freezes or unfreezes the world.
    pub fn set_tick_freeze(&self, on: bool) -> Result<()> {
        let f = crate::require_slot!(tick_freeze, "freezing the world tick");
        if unsafe { f(on) } {
            Ok(())
        } else {
            Err(Error(
                "the tick freeze could not be set: the level is not ready".to_owned(),
            ))
        }
    }

    /// Valid only while frozen: lets `n` more frames through.
    pub fn step_ticks(&self, n: u32) -> Result<()> {
        let f = crate::require_slot!(tick_step, "stepping the tick");
        if unsafe { f(n) } {
            Ok(())
        } else {
            Err(Error(format!(
                "stepping {n} frames failed: nothing is frozen right now, or n is 0"
            )))
        }
    }

    /// The time warp. `0 < factor <= 100`, below 1 is slow motion and 1.0 is normal.
    pub fn set_tick_warp(&self, factor: f64) -> Result<()> {
        let f = crate::require_slot!(tick_warp, "setting the tick warp");
        if unsafe { f(factor) } {
            Ok(())
        } else {
            Err(Error(format!(
                "the tick warp {factor} could not be set: the value has to lie between 0 and 100"
            )))
        }
    }

    /// Opens a sampling window of `ticks` frames, from 1 to 12000. Only one window at a time.
    pub fn begin_profile(&self, ticks: u32) -> Result<()> {
        let f = crate::require_slot!(profile_begin, "beginning performance sampling");
        if unsafe { f(ticks) } {
            Ok(())
        } else {
            Err(Error(format!(
                "a sampling window of {ticks} frames could not be opened: the count is 0 or above 12000, or sampling is already running"
            )))
        }
    }

    /// Starts a detailed window of 1 to 12000 level ticks. The legacy and detailed windows share one sampler.
    pub fn begin_detailed_profile(&self, ticks: u32) -> Result<()> {
        let f = crate::require_slot!(profile_begin_detailed, "starting detailed sampling");
        if unsafe { f(ticks) } {
            Ok(())
        } else {
            Err(Error(
                "detailed profile unavailable, busy or invalid window".into(),
            ))
        }
    }

    /// Starts detailed sampling and skips the first spawner call in each sampled chunk tick.
    /// Natural chunk spawning resumes after `ticks` world ticks or on mod unload. The report includes block work
    /// between the skipped call and the next queue drain. Use [`Self::take_detailed_profile`] to read it.
    pub fn profile_without_chunk_spawning(&self, ticks: u32) -> Result<()> {
        let start = crate::require_slot!(
            profile_begin_detailed_with,
            "sampling without chunk spawning"
        );
        if unsafe { start(crate::rt::runtime::rt().handle(), ticks, true) } {
            Ok(())
        } else {
            Err(Error(
                "detailed profile unavailable, busy or invalid window".into(),
            ))
        }
    }

    /// Takes a completed detailed window once. Returns `None` while collecting samples.
    /// A legacy window can be consumed using [`Self::take_profile`].
    pub fn take_detailed_profile(&self) -> Result<Option<DetailedProfile>> {
        let f = crate::require_slot!(profile_take, "reading detailed sampling");
        let Some(text) = call_out_str(|ctx, sink| unsafe { f(ctx, sink) }) else {
            return Ok(None);
        };
        #[derive(serde::Deserialize)]
        struct Report {
            detail: DetailedProfile,
        }
        serde_json::from_str::<Report>(&text)
            .map(|report| Some(report.detail))
            .map_err(Error::new)
    }

    /// Overrides the maximum number of block ticks processed by each queue drain. `None` restores the engine limit.
    /// One mod can own the override at a time. Unloading that mod restores the engine limit.
    pub fn set_block_tick_limit(&self, limit: Option<u32>) -> Result<()> {
        let f = crate::require_slot!(set_block_tick_limit, "setting the block tick budget");
        let n = limit
            .map(i32::try_from)
            .transpose()
            .map_err(Error::new)?
            .unwrap_or(-1);
        if unsafe { f(crate::rt::runtime::rt().handle(), n) } {
            Ok(())
        } else {
            Err(Error(
                "block tick budget unavailable or already owned".into(),
            ))
        }
    }

    /// Takes the sampling report.
    ///
    /// Sampling still running gives `Ok(None)`, and one window succeeds exactly once.
    ///
    /// The per-item times are inclusive of nesting, so they are read side by side and not
    /// summed.
    pub fn take_profile(&self) -> Result<Option<NbtValue>> {
        let f = crate::require_slot!(profile_take, "taking the performance sampling report");
        let Some(text) = call_out_str(|ctx, sink| unsafe { f(ctx, sink) }) else {
            return Ok(None);
        };
        let v = NbtValue::parse(&text)
            .map_err(|e| Error(format!("parsing the sampling report SNBT failed: {e}")))?;
        Ok(Some(v))
    }

    /// Reads the engine simulation timer on the server thread.
    pub fn simulation_clock(&self) -> Result<SimulationClock> {
        let read = crate::require_slot!(simulation_clock, "reading the simulation timer");
        let (mut scale, mut stepping_ticks) = (0.0, 0.0);
        if unsafe { read(&mut scale, &mut stepping_ticks) } {
            Ok(SimulationClock {
                scale,
                stepping_ticks,
            })
        } else {
            Err(Error("simulation timer unavailable".into()))
        }
    }

    /// Sets the engine timer multiplier. A scale of 1.0 gives normal speed, and zero stops elapsed simulation time.
    pub fn set_simulation_scale(&self, scale: f32) -> Result<()> {
        let set = crate::require_slot!(simulation_set_scale, "setting simulation speed");
        if unsafe { set(scale) } {
            Ok(())
        } else {
            Err(Error(
                "invalid simulation scale or timer unavailable".into(),
            ))
        }
    }

    /// Pauses or resumes the engine simulation timer.
    pub fn set_simulation_paused(&self, paused: bool) -> Result<()> {
        let set = crate::require_slot!(simulation_set_paused, "pausing simulation time");
        if unsafe { set(paused) } {
            Ok(())
        } else {
            Err(Error("simulation timer unavailable".into()))
        }
    }

    /// Sets the remaining simulation timer steps. Read these back with [`Self::simulation_clock`].
    pub fn step_simulation(&self, ticks: i32) -> Result<()> {
        let set = crate::require_slot!(simulation_step, "stepping simulation time");
        if unsafe { set(ticks) } {
            Ok(())
        } else {
            Err(Error("invalid step count or timer unavailable".into()))
        }
    }

    /// Whether the simulation is paused.
    pub fn is_sim_paused(&self) -> Result<bool> {
        let f = crate::require_slot!(get_sim_paused, "querying the simulation pause state");
        Ok(unsafe { f() })
    }

    /// The wall-clock period of the last frame in seconds. At 20 TPS it is 0.05.
    ///
    /// This is the frame period, sleep included, and not the time the server spent computing
    /// the tick: on an idle server it reads 0.05 all the same. It is kept for callers that want
    /// the raw engine value; [`Server::tps`] and [`Server::mspt`] are the numbers a monitor
    /// wants.
    ///
    /// The host returns -1.0 when it cannot read it, translated here into an `Err`: a negative
    /// frame duration would have a caller compute a negative TPS without noticing.
    pub fn tick_delta_time(&self) -> Result<f64> {
        let f = crate::require_slot!(get_tick_delta_time, "reading the frame duration");
        let v = unsafe { f() };
        if v < 0.0 {
            Err(Error(
                "the level is not ready, so the frame duration cannot be read".to_owned(),
            ))
        } else {
            Ok(v)
        }
    }

    /// Ticks per second over the last 5 seconds of wall clock.
    ///
    /// Measured by counting the `Level::tick` calls that really run and dividing by elapsed
    /// time, so it stays right under the tick warp (reads above 20), the tick freeze (reads
    /// 0) and lag (reads below 20). The reciprocal of one frame period is not this number:
    /// it reads above 20 on about half the frames of an idle server and reads 20 while the
    /// world is frozen.
    ///
    /// `Err` until the host has sampled its first frame, which takes two ticks after start.
    pub fn tps(&self) -> Result<f64> {
        self.tps_over(5)
    }

    /// As [`Server::tps`], over a window of `window_seconds` (1..=60, clipped by the host).
    pub fn tps_over(&self, window_seconds: u32) -> Result<f64> {
        let f = crate::require_slot!(get_tps, "reading the tick rate");
        let v = unsafe { f(window_seconds.clamp(1, 60) as i32) };
        if v < 0.0 {
            return Err(Error(
                "no frame has been sampled yet, so no TPS can be computed; retry a tick later"
                    .to_owned(),
            ));
        }
        Ok(v)
    }

    /// Duration of the last server tick recorded by the engine profiler.
    pub fn last_tick_duration(&self) -> Result<std::time::Duration> {
        let read = crate::require_slot!(last_server_tick_ns, "reading the last server tick");
        Ok(std::time::Duration::from_nanos(unsafe { read() }))
    }

    /// Milliseconds spent computing each tick, averaged over the last 5 seconds.
    ///
    /// This excludes the idle sleep between frames: a healthy server reads a few
    /// milliseconds and only approaches 50 when it is saturated. `tick_delta_time() * 1000`
    /// is not this number, it is the frame period and reads about 50 on an idle server.
    pub fn mspt(&self) -> Result<f64> {
        self.mspt_over(5)
    }

    /// As [`Server::mspt`], over a window of `window_seconds` (1..=60, clipped by the host).
    pub fn mspt_over(&self, window_seconds: u32) -> Result<f64> {
        let f = crate::require_slot!(get_mspt, "reading the time per tick");
        let v = unsafe { f(window_seconds.clamp(1, 60) as i32) };
        if v < 0.0 {
            return Err(Error(
                "no tick ran in the window, so no MSPT can be computed; the world is frozen or the host just started".to_owned(),
            ));
        }
        Ok(v)
    }
}

impl core::fmt::Debug for Server {
    fn fmt(&self, f: &mut core::fmt::Formatter<'_>) -> core::fmt::Result {
        f.write_str("Server")
    }
}
