//! Persistent server drawings. The server uses the installed BSCI backend to deliver shapes as chunks become visible.
use crate::rt::{
    error::{Error, Result},
    ffi::s,
    runtime::rt,
};
use serde::Serialize;
use std::{marker::PhantomData, rc::Rc};

/// A position measured in blocks.
pub type Point = [f32; 3];
/// Red, green, blue and alpha in the range 0 through 255.
pub type Color = [u8; 4];

/// Geometry sent in one dimension. Omitted style values select the backend defaults.
#[derive(Debug, Clone, Serialize)]
#[serde(tag = "kind", rename_all = "snake_case")]
pub enum Shape {
    /// Segment between world positions, with an optional thickness in blocks.
    Line {
        /// First endpoint.
        start: Point,
        /// Last endpoint.
        end: Point,
        /// RGBA color.
        color: Color,
        /// Line width.
        thickness: Option<f32>,
    },
    /// Axis-aligned box described by opposite corners.
    Box {
        /// First corner.
        start: Point,
        /// Opposite corner.
        end: Point,
        /// RGBA color.
        color: Color,
        /// Edge width.
        thickness: Option<f32>,
    },
    /// Directed segment with optional head dimensions in blocks.
    Arrow {
        /// Tail.
        start: Point,
        /// Tip.
        end: Point,
        /// RGBA color.
        color: Color,
        /// Head length.
        head_length: Option<f32>,
        /// Head radius.
        head_radius: Option<f32>,
    },
    /// Cylinder between the centers of its two caps.
    Cylinder {
        /// Top center.
        start: Point,
        /// Bottom center.
        end: Point,
        /// Radius in blocks.
        radius: f32,
        /// RGBA color.
        color: Color,
        /// Edge width.
        thickness: Option<f32>,
    },
    /// Text anchored at a world position.
    Text {
        /// World position.
        start: Point,
        /// Displayed text.
        text: String,
        /// RGBA color.
        color: Color,
        /// Text size multiplier.
        scale: Option<f32>,
    },
}

/// Owns a group of shapes on the server thread. Dropping the handle removes them together.
#[must_use = "keep the drawing alive while it should be visible"]
pub struct Drawing {
    id: u64,
    thread: PhantomData<Rc<()>>,
}
impl Drawing {
    /// Creates all shapes together. Fails if the backend is absent or cannot create any requested primitive.
    pub fn new(dimension: i32, shapes: &[Shape]) -> Result<Self> {
        let draw = crate::require_slot!(draw_geometry, "drawing geometry");
        let json = serde_json::to_string(shapes).map_err(Error::new)?;
        let id = unsafe { draw(rt().handle(), dimension, s(&json)) };
        if id == 0 {
            return Err(Error("shape group could not be created".into()));
        }
        Ok(Self {
            id,
            thread: PhantomData,
        })
    }
    /// Removes the group now. A backend failure keeps the handle available for another attempt.
    pub fn remove(&mut self) -> Result<()> {
        if self.id == 0 {
            return Ok(());
        }
        let remove = crate::require_slot!(remove_geometry, "removing geometry");
        if !unsafe { remove(rt().handle(), self.id) } {
            return Err(Error("could not remove drawing".into()));
        }
        self.id = 0;
        Ok(())
    }
}
impl Drop for Drawing {
    fn drop(&mut self) {
        let _ = self.remove();
    }
}
