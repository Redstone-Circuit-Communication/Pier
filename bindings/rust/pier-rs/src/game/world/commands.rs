//! What a native slot has replaced, kept until the next ABI version (contract §2.5).
//!
//! The ticking areas here are the only place where this crate assembles a vanilla command.
//! They are persistent, and the engine exports nothing that makes such an area;
//! [`World::hold_chunks`] is what a mod wants instead.

use crate::data::types::{BlockUpdate, Bounds, PositionI32};
use crate::game::world::World;
use crate::rt::error::{Error, Result};

/// A cuboid in whole cells, as `(min, max)`.
pub type Box3D = (PositionI32, PositionI32);

/// The volume cap of one `/fill` command, which [`split_box`] cuts by.
///
/// Exceeding it fails the whole command: not a few cells short, but not one cell filled.
/// [`World::fill_region`] takes up to 2^24 cells at once.
pub const MAX_FILL_VOLUME: i64 = 32_768;

/// Cuts a cuboid along y into slices, each within [`MAX_FILL_VOLUME`].
///
/// Along y rather than along the longest edge: the cost of a `/fill` lies mostly in how
/// many chunks it spans, and the cells of one y column are necessarily in the same chunk.
pub fn split_box(from: PositionI32, to: PositionI32) -> Vec<Box3D> {
    let (x0, x1) = (from.0.min(to.0), from.0.max(to.0));
    let (y0, y1) = (from.1.min(to.1), from.1.max(to.1));
    let (z0, z1) = (from.2.min(to.2), from.2.max(to.2));
    let area = (x1 - x0 + 1) as i64 * (z1 - z0 + 1) as i64;
    if area <= 0 {
        return Vec::new();
    }
    // When one layer alone already exceeds the cap, per is clamped to 1, so each command
    // covers one layer, may still exceed it, and the engine refuses it itself. This does
    // not pretend to be able to cut it up on its behalf.
    let per = (MAX_FILL_VOLUME / area).max(1);
    let mut out = Vec::new();
    let mut y = y0 as i64;
    while y <= y1 as i64 {
        let top = (y + per - 1).min(y1 as i64);
        out.push(((x0, y as i32, z0), (x1, top as i32, z1)));
        y = top + 1;
    }
    out
}

/// Whether the name of a ticking area is valid.
///
/// The engine accepts `A-Z a-z 0-9 _` only. A name containing a space or a non-ASCII
/// character makes `/tickingarea add` parse the name as the next argument, and the error
/// it reports has nothing to do with the name.
pub fn is_valid_ticking_area_name(name: &str) -> bool {
    !name.is_empty() && name.chars().all(|c| c.is_ascii_alphanumeric() || c == '_')
}

impl World {
    /// Fills a region with one block, in slices of at most [`MAX_FILL_VOLUME`] cells, and
    /// returns how many slices there were.
    ///
    /// `block` is a bare name or SNBT, as for [`World::fill_region`]. A failure partway stops
    /// there and returns `Err` rather than continuing.
    #[deprecated(
        since = "3.1.0",
        note = "use fill_region: it takes the region whole and returns the cells it wrote"
    )]
    pub fn fill_blocks(
        &self,
        dim: i32,
        from: PositionI32,
        to: PositionI32,
        block: &str,
    ) -> Result<usize> {
        let slices = split_box(from, to);
        for (a, b) in &slices {
            self.fill_region(dim, Bounds::new(*a, *b), block, BlockUpdate::DEFAULT)?;
        }
        Ok(slices.len())
    }

    /// Creates a ticking area.
    ///
    /// A ticking area belongs to the save, survives a restart and belongs to no mod, so it is
    /// not removed automatically when a mod unloads and needs
    /// [`World::remove_ticking_area`].
    #[deprecated(
        since = "3.1.0",
        note = "it runs /tickingarea; use hold_chunks, which ends with the mod and is not saved"
    )]
    pub fn add_ticking_area(
        &self,
        dim: i32,
        from: (i32, i32),
        to: (i32, i32),
        name: &str,
    ) -> Result<()> {
        if !is_valid_ticking_area_name(name) {
            return Err(Error(format!(
                "the ticking area name `{name}` is invalid: only A-Z, a-z, 0-9 and underscore are allowed"
            )));
        }
        let sel = dim_sel(dim)?;
        let out = crate::Host::get().execute_command(&format!(
            "execute in {sel} run tickingarea add {} 0 {} {} 0 {} {name}",
            from.0, from.1, to.0, to.1
        ))?;
        if out.contains("error") || out.contains("Unknown") {
            return Err(Error(format!(
                "the ticking area `{name}` could not be created: {out}"
            )));
        }
        Ok(())
    }

    /// Removes the named ticking area from `dim`.
    ///
    /// Names must be non-empty ASCII letters, digits, or underscores.
    #[deprecated(
        since = "3.1.0",
        note = "it runs /tickingarea; use hold_chunks, which ends with the mod and is not saved"
    )]
    pub fn remove_ticking_area(&self, dim: i32, name: &str) -> Result<()> {
        if !is_valid_ticking_area_name(name) {
            return Err(Error(format!(
                "the ticking area name `{name}` is invalid: only A-Z, a-z, 0-9 and underscore are allowed"
            )));
        }
        let sel = dim_sel(dim)?;
        let out = crate::Host::get()
            .execute_command(&format!("execute in {sel} run tickingarea remove {name}"))?;
        if out.contains("error") || out.contains("Unknown") {
            return Err(Error(format!(
                "the ticking area `{name}` could not be removed: {out}"
            )));
        }
        Ok(())
    }

    /// Lists the ticking area names of one dimension.
    ///
    /// The engine output is prose meant for a human, split here on commas and whitespace. The
    /// format follows the version, so failing to split returns an empty table rather than an
    /// error, and the raw output is in the log.
    #[deprecated(
        since = "3.1.0",
        note = "it runs /tickingarea; use hold_chunks, which ends with the mod and is not saved"
    )]
    pub fn list_ticking_areas(&self, dim: i32) -> Result<Vec<String>> {
        let sel = dim_sel(dim)?;
        let out = crate::Host::get()
            .execute_command(&format!("execute in {sel} run tickingarea list"))?;
        let names: Vec<String> = out
            .split([',', '\n', ' ', '\t'])
            .map(|s| s.trim())
            .filter(|s| is_valid_ticking_area_name(s))
            .map(|s| s.to_owned())
            .collect();
        if names.is_empty() && !out.trim().is_empty() {
            crate::Logger::get().warn(&format!(
                "not one name could be split out of the tickingarea list output; the engine output format may have changed: {out}"
            ));
        }
        Ok(names)
    }
}

fn dim_sel(dim: i32) -> Result<String> {
    crate::game::selector::dimension_selector(dim).ok_or_else(|| {
        Error(format!(
            "dimension {dim} has no command selector: the id is negative, or it was never registered (see dimensions::list)"
        ))
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    fn volume(b: &Box3D) -> i64 {
        let ((x0, y0, z0), (x1, y1, z1)) = *b;
        (x1 - x0 + 1) as i64 * (y1 - y0 + 1) as i64 * (z1 - z0 + 1) as i64
    }

    #[test]
    fn a_box_within_the_cap_is_one_slice() {
        let slices = split_box((0, 0, 0), (15, 15, 15));
        assert_eq!(slices, vec![((0, 0, 0), (15, 15, 15))]);
    }

    #[test]
    fn a_tall_box_is_cut_along_y_and_every_layer_is_covered_once() {
        let slices = split_box((0, 0, 0), (31, 255, 31));
        assert!(slices.len() > 1);
        let mut next_y = 0;
        for s in &slices {
            assert!(volume(s) <= MAX_FILL_VOLUME);
            assert_eq!((s.0).1, next_y);
            next_y = (s.1).1 + 1;
        }
        assert_eq!(next_y, 256);
    }

    #[test]
    fn a_layer_wider_than_the_cap_still_advances_one_layer_at_a_time() {
        let slices = split_box((0, 0, 0), (999, 2, 999));
        assert_eq!(slices.len(), 3);
    }

    #[test]
    fn the_corners_may_come_in_either_order() {
        assert_eq!(
            split_box((15, 15, 15), (0, 0, 0)),
            split_box((0, 0, 0), (15, 15, 15))
        );
    }

    #[test]
    fn a_ticking_area_name_is_ascii_letters_digits_and_underscores() {
        assert!(is_valid_ticking_area_name("plot_1"));
        assert!(!is_valid_ticking_area_name(""));
        assert!(!is_valid_ticking_area_name("two words"));
        assert!(!is_valid_ticking_area_name("plot; say injected"));
        assert!(!is_valid_ticking_area_name("plot\nsay injected"));
        assert!(!is_valid_ticking_area_name("naïve"));
    }
}
