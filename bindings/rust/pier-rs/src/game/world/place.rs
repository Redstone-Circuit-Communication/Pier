//! Putting a saved box of blocks down as it was saved, redstone included.

use std::collections::BTreeMap;

use serde::Deserialize;

use super::World;
use crate::data::types::Bounds;
use crate::rt::error::{Error, Result};
use crate::rt::ffi::{call_out_bytes, call_out_str, s};
use crate::rt::runtime::rt;
use crate::sys;

/// The most cells one [`World::place`] or [`World::redstone_snapshot`] takes.
pub const MAX_PLACE_CELLS: usize = 1 << 20;
/// The longest a placement can be held afterwards, in game ticks.
pub const MAX_HOLD_TICKS: u32 = 1200;

/// A saved box of blocks for [`World::place`].
///
/// Cells count as in a Bedrock structure file: `(x * size.1 + y) * size.2 + z` from the lowest
/// corner of the box as it was saved.
#[derive(Clone, Copy, Debug)]
pub struct Placement<'a> {
    /// Where the lowest corner of the box comes to.
    pub at: (i32, i32, i32),
    /// Blocks along x, y and z, as saved.
    pub size: (i32, i32, i32),
    /// Block specs, as [`World::set_blocks`] takes them.
    pub palette: &'a [&'a str],
    /// Per cell the palette index of the block and of the one sharing its cell, such as water.
    /// `-1` leaves the block that is there; a cell with a block of its own and `-1` beside it
    /// loses the water it had.
    pub cells: &'a [[i32; 2]],
    /// SNBT of block entities by cell. Their own coordinates are filled in; any other position
    /// inside has to be the one it has in the new place.
    pub block_entities: &'a [(u32, String)],
    /// What [`World::redstone_snapshot`] returned for the box this was saved from, or empty.
    pub redstone: &'a [u8],
    /// How long nothing may change the box afterwards, up to [`MAX_HOLD_TICKS`] game ticks.
    pub hold_ticks: u32,
    /// Tells the blocks on both sides of the box's faces about each other once that time is
    /// over. Without it nothing beside the box is updated.
    pub notify: bool,
    /// Quarter turns, clockwise seen from above, 0 to 3. Everything else here is given as
    /// saved; the host turns it, blocks included. An odd turn swaps the box's x and z.
    pub rotation: u8,
}

/// What [`World::place`] did.
#[derive(Clone, Debug, Default, PartialEq, Eq, Deserialize)]
#[serde(default)]
pub struct Placed {
    /// Cells that held something else before.
    pub written: usize,
    /// Cells the placing code had altered and that were put right.
    pub corrected: usize,
    /// The corrected cells by block name.
    pub altered: BTreeMap<String, usize>,
    /// Blocks that still differ from the saved ones.
    pub wrong: usize,
    /// Redstone components given their saved state.
    pub components: usize,
    /// Redstone components set from what their blocks show.
    pub derived: usize,
    /// Derived components, by block name, that will change at once: they were running when
    /// saved, or get power from outside.
    pub restless: BTreeMap<String, usize>,
    /// Saved redstone components with no counterpart in the world.
    pub unmatched: usize,
    /// Pending block ticks queued again.
    pub ticks: usize,
    /// Block entities filled in.
    pub block_entities: usize,
    /// Saved block entities whose cell has none.
    pub without_entity: usize,
    /// `saved`, `none` or `unreadable`, for the redstone snapshot.
    pub memory: String,
}

impl World {
    /// Puts a saved box down as it was saved and keeps it that way while it settles.
    ///
    /// Placing a block runs its own code, which can change what was written: a redstone wire
    /// comes out dark. The host corrects every cell afterwards, gives redstone its saved inner
    /// state and shows clients each block entity together with its block. For `hold_ticks` it
    /// refuses every change inside, a player's too, and entities there stand still.
    ///
    /// # Errors
    /// The dimension is not ready, a chunk is not loaded, a block is unknown, or the box is too
    /// large or past the height limits. The reason is in the log, and nothing was written.
    pub fn place(&self, dim: i32, what: &Placement<'_>) -> Result<Placed> {
        let f = crate::slot!(edit_place);
        let palette: Vec<sys::PierStr> = what.palette.iter().map(|p| s(p)).collect();
        let entities: Vec<sys::PierCellData> = what
            .block_entities
            .iter()
            .map(|(cell, snbt)| sys::PierCellData {
                cell: *cell,
                snbt: s(snbt),
            })
            .collect();
        let request = sys::PierPlacement {
            struct_size: core::mem::size_of::<sys::PierPlacement>() as u32,
            dimension: dim,
            x: what.at.0,
            y: what.at.1,
            z: what.at.2,
            size_x: what.size.0,
            size_y: what.size.1,
            size_z: what.size.2,
            palette_count: u32::try_from(palette.len())
                .map_err(|_| Error("the palette has more than 2^32 entries".to_owned()))?,
            palette: palette.as_ptr(),
            // [i32; 2] has the layout of two i32 in a row.
            cells: what.cells.as_ptr().cast(),
            cell_count: what.cells.len(),
            block_entities: entities.as_ptr(),
            block_entity_count: entities.len(),
            redstone: what.redstone.as_ptr(),
            redstone_len: what.redstone.len(),
            hold_ticks: what.hold_ticks,
            notify: what.notify,
            rotation: what.rotation,
        };
        let raw = call_out_str(|ctx, sink| unsafe { f(rt().handle(), &request, ctx, sink) })
            .ok_or_else(|| {
                Error(
                    "the placement was refused and nothing was written; the log says why"
                        .to_owned(),
                )
            })?;
        serde_json::from_str(&raw).map_err(|e| Error(format!("invalid placement report: {e}")))
    }

    /// Reads what the redstone in a box remembers and no block state shows: delay lines,
    /// burnout counters, pulses, power levels and pending block ticks.
    ///
    /// Take it in the same tick as the blocks, keep the bytes as they are and pass them to
    /// [`World::place`] with a copy of the same box, at any position.
    ///
    /// # Errors
    /// The dimension is not ready, a chunk is not loaded, or the box has more than
    /// [`MAX_PLACE_CELLS`] cells.
    pub fn redstone_snapshot(&self, dim: i32, bounds: Bounds) -> Result<Vec<u8>> {
        let f = crate::slot!(redstone_snapshot);
        let (x1, y1, z1) = bounds.min;
        let (x2, y2, z2) = bounds.max;
        call_out_bytes(|ctx, sink| unsafe { f(dim, x1, y1, z1, x2, y2, z2, ctx, sink) })
            .ok_or_else(|| {
                Error(format!(
                    "reading the redstone of a box in dimension {dim} failed: the dimension or a chunk is not loaded, or the box exceeds 2^20 cells"
                ))
            })
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn a_report_reads_with_fields_missing_or_added() {
        let r: Placed = serde_json::from_str(
            r#"{"written":175,"corrected":26,"altered":{"minecraft:redstone_wire":26},"memory":"saved","later":[1]}"#,
        )
        .unwrap();
        assert_eq!((r.written, r.corrected, r.wrong), (175, 26, 0));
        assert_eq!(r.altered["minecraft:redstone_wire"], 26);
        assert_eq!(r.memory, "saved");
    }

    #[test]
    fn a_pair_of_indices_is_two_numbers_in_a_row() {
        let cells = [[1, -1], [2, 3]];
        let flat = unsafe { core::slice::from_raw_parts(cells.as_ptr().cast::<i32>(), 4) };
        assert_eq!(flat, [1, -1, 2, 3]);
    }
}
