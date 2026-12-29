//! Chunks kept loaded while a mod works in them.

use super::World;
use crate::rt::error::{Error, Result};
use crate::rt::runtime::rt;

/// Chunks that stay loaded and ticking while this value lives.
///
/// Dropping it lets them unload as they would have without it, and so does unloading the mod.
/// Nothing is saved with the world. Server thread only, dropping it included.
#[must_use = "dropping the hold lets the chunks unload"]
#[derive(Debug)]
pub struct ChunkHold {
    id: u64,
}

impl World {
    /// Keeps the chunks that cover the block columns `from` to `to`, both as `(x, z)` and
    /// inclusive, loaded and ticking whether or not a player is near.
    ///
    /// They load over the next ticks; [`World::chunks_loaded`] says when they are there.
    ///
    /// # Errors
    /// For a dimension that is not there and for a side longer than 255 chunks.
    pub fn hold_chunks(&self, dim: i32, from: (i32, i32), to: (i32, i32)) -> Result<ChunkHold> {
        let hold = crate::slot!(chunk_hold);
        let (x0, x1) = (from.0.min(to.0), from.0.max(to.0));
        let (z0, z1) = (from.1.min(to.1), from.1.max(to.1));
        let id = unsafe { hold(rt().handle(), dim, x0, z0, x1, z1) };
        if id == 0 {
            return Err(Error(format!(
                "the chunks from {x0} {z0} to {x1} {z1} cannot be held: dimension {dim} is not there, or a side is longer than 255 chunks"
            )));
        }
        Ok(ChunkHold { id })
    }
}

impl Drop for ChunkHold {
    fn drop(&mut self) {
        // False says that the hold has ended already, which is what dropping it is for.
        let _ = unsafe { crate::slot!(chunk_release)(rt().handle(), self.id) };
    }
}
