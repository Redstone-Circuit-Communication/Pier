//! Pixel surfaces on a named client screen. The mod owns the widgets and submits complete images.

use std::sync::Arc;

use crate::rt::error::{Error, Result};
use crate::rt::ffi::s;
use crate::rt::runtime::rt;
use crate::sys;

/// A screen rectangle in logical GUI units, measured from the upper left.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct SurfaceLayout {
    /// Left edge.
    pub x: f32,
    /// Top edge.
    pub y: f32,
    /// Display width, independent of the image resolution.
    pub width: f32,
    /// Display height, independent of the image resolution.
    pub height: f32,
    /// Higher layers draw later. At equal layers the newest surface is on top.
    pub layer: i32,
    /// Hidden surfaces keep their image but release pointer capture.
    pub visible: bool,
    /// Receive free-cursor input over the whole rectangle, even transparent pixels.
    pub interactive: bool,
}

impl SurfaceLayout {
    /// Creates a visible, non-interactive rectangle at layer zero.
    pub const fn new(x: f32, y: f32, width: f32, height: f32) -> Self {
        Self {
            x,
            y,
            width,
            height,
            layer: 0,
            visible: true,
            interactive: false,
        }
    }

    /// Sets the draw order. Higher values appear on top.
    pub const fn layer(mut self, layer: i32) -> Self {
        self.layer = layer;
        self
    }

    /// Shows or hides the overlay without discarding its image.
    pub const fn visible(mut self, visible: bool) -> Self {
        self.visible = visible;
        self
    }

    /// Chooses whether this rectangle consumes mouse buttons and scrolling.
    pub const fn interactive(mut self, enabled: bool) -> Self {
        self.interactive = enabled;
        self
    }

    fn raw(self) -> Result<sys::PierSurfaceLayout> {
        if !(self.width > 0.0
            && self.height > 0.0
            && (self.x + self.width).is_finite()
            && (self.y + self.height).is_finite())
        {
            return Err(Error::from(
                "surface coordinates must be finite and dimensions positive",
            ));
        }
        let mut flags = 0;
        if self.visible {
            flags |= sys::PIER_SURFACE_VISIBLE;
        }
        if self.interactive {
            flags |= sys::PIER_SURFACE_INTERACTIVE;
        }
        Ok(sys::PierSurfaceLayout {
            x: self.x,
            y: self.y,
            width: self.width,
            height: self.height,
            layer: self.layer,
            flags,
        })
    }
}

/// Byte order and alpha representation of a top-down sRGB image.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
#[repr(u32)]
pub enum PixelFormat {
    /// Red, green, blue, alpha.
    Rgba8 = sys::PIER_SURFACE_RGBA8,
    /// Blue, green, red, alpha.
    Bgra8 = sys::PIER_SURFACE_BGRA8,
    /// Blue, green and red multiplied by alpha, followed by alpha.
    Bgra8Premultiplied = sys::PIER_SURFACE_BGRA8_PREMULTIPLIED,
}

/// A borrowed frame. The host copies its pixels before `present` returns.
#[derive(Debug, Clone, Copy)]
pub struct SurfaceImage<'a> {
    /// Rows from top to bottom.
    pub pixels: &'a [u8],
    /// Image width in pixels, from 1 to 4096.
    pub width: u32,
    /// Image height in pixels, from 1 to 4096.
    pub height: u32,
    /// Distance between row starts in bytes, including optional padding.
    pub stride: usize,
    /// Channel order and alpha representation.
    pub format: PixelFormat,
    /// Application-defined ID echoed on input for the frame actually drawn.
    pub frame_id: u64,
}

impl<'a> SurfaceImage<'a> {
    /// Wraps a tightly packed frame in the given pixel format without copying it.
    pub fn new(width: u32, height: u32, format: PixelFormat, pixels: &'a [u8]) -> Self {
        Self {
            pixels,
            width,
            height,
            stride: (width as usize).saturating_mul(4),
            format,
            frame_id: 0,
        }
    }

    /// A tightly packed RGBA image with frame ID zero.
    pub fn rgba8(width: u32, height: u32, pixels: &'a [u8]) -> Self {
        Self::new(width, height, PixelFormat::Rgba8, pixels)
    }

    /// Sets the byte distance between row starts for a padded pixel buffer.
    pub const fn with_stride(mut self, bytes: usize) -> Self {
        self.stride = bytes;
        self
    }

    /// Associates input with a particular frame of the mod's UI.
    pub const fn with_frame_id(mut self, id: u64) -> Self {
        self.frame_id = id;
        self
    }

    fn raw(self) -> Result<sys::PierSurfaceImage> {
        if !(1..=4096).contains(&self.width) || !(1..=4096).contains(&self.height) {
            return Err(Error::from("surface image dimensions must be in 1..=4096"));
        }
        let row = self.width as usize * 4;
        let required = self
            .stride
            .checked_mul(self.height as usize - 1)
            .and_then(|start| start.checked_add(row));
        if self.stride < row || !matches!(required, Some(n) if n <= self.pixels.len()) {
            return Err(Error::from(
                "surface stride or buffer is too short for the image",
            ));
        }
        Ok(sys::PierSurfaceImage {
            pixels: self.pixels.as_ptr(),
            length: self.pixels.len(),
            stride: self.stride,
            width: self.width,
            height: self.height,
            format: self.format as u32,
            frame_id: self.frame_id,
        })
    }
}

/// A mouse button reported by a surface.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum MouseButton {
    /// Left button.
    Left,
    /// Right button.
    Right,
    /// Middle button.
    Middle,
    /// Back side button.
    Back,
    /// Forward side button.
    Forward,
    /// A button code from a newer host.
    Other(i32),
}

impl From<i32> for MouseButton {
    fn from(button: i32) -> Self {
        match button {
            1 => Self::Left,
            2 => Self::Right,
            3 => Self::Middle,
            4 => Self::Back,
            5 => Self::Forward,
            n => Self::Other(n),
        }
    }
}

/// An input transition on a surface.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum SurfaceEventKind {
    /// Pointer moved. Consecutive moves can coalesce.
    Move,
    /// A button was pressed and captured.
    Down(MouseButton),
    /// A captured button was released, possibly outside the image.
    Up(MouseButton),
    /// Signed wheel delta.
    Wheel(i32),
    /// The pointer left the rectangle.
    Leave,
    /// Clear all pressed state after losing capture or overflowing the queue.
    Cancel,
    /// An event code from a newer host.
    Unknown(u32),
}

/// Input in the last drawn image's pixel coordinates, not screen coordinates.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct SurfaceEvent {
    /// The frame that was on screen when this event occurred.
    pub frame_id: u64,
    /// Horizontal pixel coordinate, possibly outside the image during a drag.
    pub x: f32,
    /// Vertical pixel coordinate, possibly outside the image during a drag.
    pub y: f32,
    /// What happened at this position.
    pub kind: SurfaceEventKind,
}

impl From<sys::PierSurfaceEvent> for SurfaceEvent {
    fn from(event: sys::PierSurfaceEvent) -> Self {
        use SurfaceEventKind as Kind;
        let kind = match event.kind {
            sys::PIER_SURFACE_MOVE => Kind::Move,
            sys::PIER_SURFACE_DOWN => Kind::Down(event.button.into()),
            sys::PIER_SURFACE_UP => Kind::Up(event.button.into()),
            sys::PIER_SURFACE_WHEEL => Kind::Wheel(event.wheel),
            sys::PIER_SURFACE_LEAVE => Kind::Leave,
            sys::PIER_SURFACE_CANCEL => Kind::Cancel,
            other => Kind::Unknown(other),
        };
        Self {
            frame_id: event.frame_id,
            x: event.x,
            y: event.y,
            kind,
        }
    }
}

/// Size and scale of the last matching client view.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct SurfaceMetrics {
    /// View width in logical GUI units.
    pub width: f32,
    /// View height in logical GUI units.
    pub height: f32,
    /// Physical pixels per logical GUI unit.
    pub scale: f32,
}

#[derive(Debug)]
struct OwnedSurface {
    id: u64,
}

impl Drop for OwnedSurface {
    fn drop(&mut self) {
        // The mod may already have been torn down. The host releases textures on its UI thread.
        unsafe { crate::slot!(client_surface_destroy)(rt().handle(), self.id) };
    }
}

/// A mod-owned overlay. Clones share one image and input queue. Dropping the last clone
/// removes it. All surface operations are thread-safe. Stop and join worker threads before
/// unloading the mod.
#[must_use = "keep the surface alive while it should be displayed"]
#[derive(Debug, Clone)]
pub struct Surface(Arc<OwnedSurface>);

impl Surface {
    /// Creates an overlay on a named screen such as `start_screen` or `hud_screen`.
    /// A server host or an invalid layout returns an error.
    pub fn new(screen: &str, layout: SurfaceLayout) -> Result<Self> {
        if !super::is_available() {
            return Err(Error::from("surfaces require a client host"));
        }
        if screen.is_empty() || screen.len() > 256 || screen.contains('\0') {
            return Err(Error::from("invalid surface screen name"));
        }
        let rect = layout.raw()?;
        let id = unsafe { crate::slot!(client_surface_create)(rt().handle(), s(screen), &rect) };
        if id == 0 {
            return Err(Error::from("the client could not create the surface"));
        }
        Ok(Self(Arc::new(OwnedSurface { id })))
    }

    /// Updates geometry, visibility and input flags without re-uploading pixels.
    pub fn set_layout(&self, layout: SurfaceLayout) -> Result<()> {
        let rect = layout.raw()?;
        if unsafe { crate::slot!(client_surface_set_layout)(rt().handle(), self.0.id, &rect) } {
            Ok(())
        } else {
            Err(Error::from("the client rejected the surface layout"))
        }
    }

    /// Submits one complete image. A newer frame can replace one not yet drawn.
    pub fn present(&self, image: SurfaceImage<'_>) -> Result<()> {
        let raw = image.raw()?;
        // SAFETY: raw points into image.pixels, which covers every row and lives through the copy.
        if unsafe { crate::slot!(client_surface_present)(rt().handle(), self.0.id, &raw) } {
            Ok(())
        } else {
            Err(Error::from("the client rejected the surface image"))
        }
    }

    /// Pops the oldest event without blocking. Returns `None` when the queue is empty.
    pub fn poll_event(&self) -> Option<SurfaceEvent> {
        let mut raw = core::mem::MaybeUninit::uninit();
        // SAFETY: the host initializes the complete event exactly when the slot returns true.
        unsafe {
            crate::slot!(client_surface_poll_event)(rt().handle(), self.0.id, raw.as_mut_ptr())
                .then(|| raw.assume_init().into())
        }
    }

    /// Returns the logical view size and GUI scale, or `None` before the first matching view.
    pub fn metrics(&self) -> Option<SurfaceMetrics> {
        let (mut width, mut height, mut scale) = (0.0, 0.0, 0.0);
        unsafe {
            crate::slot!(client_surface_get_metrics)(
                rt().handle(),
                self.0.id,
                &mut width,
                &mut height,
                &mut scale,
            )
        }
        .then_some(SurfaceMetrics {
            width,
            height,
            scale,
        })
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn layout_defaults_and_validation() {
        fn send_sync<T: Send + Sync + Clone>() {}
        send_sync::<Surface>();
        let layout = SurfaceLayout::new(-12.0, 3.0, 128.0, 60.0);
        assert_eq!(layout.raw().unwrap().flags, sys::PIER_SURFACE_VISIBLE);
        let raw = layout
            .visible(false)
            .layer(-2)
            .interactive(true)
            .raw()
            .unwrap();
        assert_eq!(raw.flags, sys::PIER_SURFACE_INTERACTIVE);
        assert_eq!(raw.layer, -2);
        for width in [0.0, -1.0, f32::INFINITY, f32::NAN] {
            assert!(SurfaceLayout { width, ..layout }.raw().is_err());
        }
        assert!(SurfaceLayout::new(0.0, f32::NAN, 1.0, 1.0).raw().is_err());
        assert!(SurfaceLayout::new(f32::MAX, 0.0, f32::MAX, 1.0)
            .raw()
            .is_err());
    }

    #[test]
    fn accepts_padding_between_rows_but_does_not_require_it_at_the_end() {
        let pixels = [0u8; 20];
        let mut image = SurfaceImage::new(2, 2, PixelFormat::Bgra8Premultiplied, &pixels)
            .with_stride(12)
            .with_frame_id(17);
        let raw = image.raw().unwrap();
        assert_eq!(raw.pixels, pixels.as_ptr());
        assert_eq!(raw.length, 20);
        assert_eq!(raw.stride, 12);
        assert_eq!(raw.frame_id, 17);
        assert_eq!(raw.format, sys::PIER_SURFACE_BGRA8_PREMULTIPLIED);
        image.pixels = &pixels[..19];
        assert!(image.raw().is_err());
    }

    #[test]
    fn rejects_bad_stride_overflow_and_out_of_range_dimensions() {
        let mut image = SurfaceImage::rgba8(2, 3, &[0; 24]);
        assert!(image.raw().is_ok());
        for stride in [0, 7, usize::MAX / 2, usize::MAX] {
            image.stride = stride;
            assert!(image.raw().is_err());
        }
        for (w, h) in [(0, 1), (1, 0), (4097, 1), (1, 4097)] {
            assert!(SurfaceImage::rgba8(w, h, &[0; 4097 * 4]).raw().is_err());
        }
    }

    #[test]
    fn events_keep_frame_drag_coordinates_and_unknown_codes() {
        use SurfaceEventKind as Kind;
        for (kind, button, expected) in [
            (sys::PIER_SURFACE_MOVE, 0, Kind::Move),
            (sys::PIER_SURFACE_DOWN, 1, Kind::Down(MouseButton::Left)),
            (sys::PIER_SURFACE_UP, 9, Kind::Up(MouseButton::Other(9))),
            (sys::PIER_SURFACE_WHEEL, 0, Kind::Wheel(-120)),
            (sys::PIER_SURFACE_LEAVE, 0, Kind::Leave),
            (sys::PIER_SURFACE_CANCEL, 0, Kind::Cancel),
            (77, 0, Kind::Unknown(77)),
        ] {
            let event = SurfaceEvent::from(sys::PierSurfaceEvent {
                frame_id: 42,
                x: -1.5,
                y: 193.0,
                kind,
                button,
                wheel: -120,
            });
            assert_eq!(event.kind, expected);
            assert_eq!(event.frame_id, 42);
            assert_eq!(event.x, -1.5);
            assert_eq!(event.y, 193.0);
        }
    }
}
