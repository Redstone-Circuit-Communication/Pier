//! Lines in the world.

use crate::rt::error::{Error, Result};
use crate::rt::runtime::rt;
use crate::sys;

/// One straight line in the world, for [`set_world_lines`].
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct WorldLine {
    /// One end, in world coordinates.
    pub from: [f64; 3],
    /// The other end.
    pub to: [f64; 3],
    /// `0xRRGGBB`. Lines have no transparency.
    pub color: u32,
    /// Thickness of what is in sight, up to 16. It counts pixels of a screen 1080 pixels high
    /// and grows with taller ones.
    pub width: f32,
    /// Thickness of what blocks hide. 0 leaves it hidden, as with any other thing in the world;
    /// a thin one lets a box be followed through a wall.
    pub hidden_width: f32,
}

/// Draws lines in the world, along with everything else in it.
///
/// An image over the screen is a frame or more behind the camera and in front of every block.
/// These lines stay where they are however fast the view turns, and blocks hide them. They show
/// while the local player is in `dimension`, below every menu and the HUD.
///
/// Each call replaces the set `set` of this mod, a number the mod picks, and an empty slice
/// removes it. The lines stay until then or until the mod unloads, so a call is needed only when
/// they change. At most 16384 lines in a set.
///
/// # Errors
/// Too many lines, a coordinate or width out of range, or a game without the step they are drawn
/// in. Client thread only.
pub fn set_world_lines(set: u32, dimension: i32, lines: &[WorldLine]) -> Result<()> {
    let raw: Vec<sys::PierWorldLine> = lines
        .iter()
        .map(|l| sys::PierWorldLine {
            x1: l.from[0],
            y1: l.from[1],
            z1: l.from[2],
            x2: l.to[0],
            y2: l.to[1],
            z2: l.to[2],
            color: l.color,
            width: l.width,
            hidden_width: l.hidden_width,
            reserved: 0,
        })
        .collect();
    let count = u32::try_from(raw.len()).unwrap_or(u32::MAX);
    if unsafe {
        crate::slot!(client_world_lines)(rt().handle(), set, dimension, raw.as_ptr(), count)
    } {
        Ok(())
    } else {
        Err(Error(
            "the host did not take the lines: too many, one out of range, or it cannot draw them"
                .to_owned(),
        ))
    }
}
