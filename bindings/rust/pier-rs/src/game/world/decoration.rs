//! Observe completed feature decoration without running mod callbacks on generation workers.
use super::{inspection::snapshot, World};
use crate::{
    data::types::PositionI32,
    rt::{
        error::{Error, Result},
        runtime::rt,
    },
};
use serde::Deserialize;
use std::{marker::PhantomData, rc::Rc};

/// Input to a feature placement in one decoration pass, in execution order.
#[derive(Debug, Clone, Deserialize)]
pub struct FeaturePlacement {
    /// Spring, fire, glowstone, mushroom, ore, scattered_ore, end_island, chorus or end_gateway.
    pub kind: String,
    /// World position supplied to the generator.
    pub pos: PositionI32,
    /// Placed block type for mushrooms and ores.
    pub block: Option<String>,
    /// Block at the start position before glowstone generation.
    pub at: Option<String>,
    /// Block above the start position before glowstone generation.
    pub above: Option<String>,
    /// Root position for an outermost chorus placement.
    pub root: Option<PositionI32>,
    /// Island layer radii in descending Y order, evaluated with a copy of the placement RNG.
    #[serde(default)]
    pub layer_radii: Vec<f32>,
    /// Scattered ore candidates within six blocks of the origin.
    #[serde(default)]
    pub samples: Vec<OreSample>,
}
/// One position visited by the scattered ore feature's random walk.
#[derive(Debug, Clone, Deserialize)]
pub struct OreSample {
    /// Predicted block position in world coordinates.
    pub pos: PositionI32,
    /// Whether the position shifted by the origin-to-candidate chunk delta is solid inside the origin chunk.
    pub neighbor_test_solid: bool,
}
/// One completed generator call. Several passes may refer to the same chunk.
#[derive(Debug, Clone, Deserialize)]
pub struct Decoration {
    /// Dimension identifier, currently Nether or End.
    pub dim: i32,
    /// Decorated chunk coordinates.
    pub chunk: [i32; 2],
    /// Saved flags at entry for the 3 by 3 neighborhood, ordered by increasing Z then X.
    pub saved: [bool; 9],
    /// The result returned by the engine generator.
    pub completed: bool,
    /// Ordered placement inputs recorded during the pass.
    pub features: Vec<FeaturePlacement>,
}
/// Collects decoration data for this mod until dropped. Drain it regularly on the server thread.
pub struct DecorationWatch(PhantomData<Rc<()>>);
impl DecorationWatch {
    /// Starts an independent stream. One stream per mod can be active.
    pub fn start() -> Result<Self> {
        let watch = crate::require_slot!(decoration_watch, "observing chunk decoration");
        Self::started(unsafe { watch(rt().handle(), true) })
    }

    /// Retains all completed passes until [`Self::take`] or drop, including large generation bursts.
    /// Drain on the server thread each tick to release the memory held by unread passes.
    pub fn start_lossless() -> Result<Self> {
        let watch = crate::require_slot!(
            decoration_watch_all,
            "retaining all chunk decoration passes"
        );
        Self::started(unsafe { watch(rt().handle()) })
    }

    fn started(ok: bool) -> Result<Self> {
        if ok {
            Ok(Self(PhantomData))
        } else {
            Err(Error(
                "decoration capture unavailable or already active".into(),
            ))
        }
    }
    /// Drains the completed passes since the last read. Generation continues while consumers process them.
    /// A watch created with [`Self::start`] reports an error and resets its window after 4096 unread
    /// passes are exceeded. [`Self::start_lossless`] retains them all.
    pub fn take(&self) -> Result<Vec<Decoration>> {
        let take = crate::require_slot!(decoration_take, "reading chunk decoration");
        snapshot("decoration passes", |ctx, sink| unsafe {
            take(rt().handle(), ctx, sink)
        })
    }
}
impl Drop for DecorationWatch {
    fn drop(&mut self) {
        if let Some(stop) = crate::opt_slot!(decoration_watch) {
            unsafe {
                stop(rt().handle(), false);
            }
        }
    }
}
impl World {
    /// Reads whether chunk storage has a saved record, including for unloaded chunks.
    pub fn is_chunk_saved(&self, dim: i32, cx: i32, cz: i32) -> Result<bool> {
        let read = crate::require_slot!(chunk_saved, "checking chunk storage");
        let mut saved = false;
        if unsafe { read(dim, cx, cz, &mut saved) } {
            Ok(saved)
        } else {
            Err(Error("chunk storage unavailable".into()))
        }
    }
}
