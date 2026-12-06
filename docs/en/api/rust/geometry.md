# levilamina::integrations::geometry

Persistent server drawings. The server uses the installed BSCI backend to deliver shapes as chunks become visible.

## `Drawing` {#Drawing}

```rust
pub struct Drawing {
    // private fields
}
```

Owns a group of shapes on the server thread. Dropping the handle removes them together.

- Implements: `Drop`

### `Drawing::new` {#Drawing.new}

```rust
pub fn new(dimension: i32, shapes: &[Shape]) -> Result<Self>
```

Creates all shapes together. Fails if the backend is absent or cannot create any requested primitive.

- Parameters:
    - dimension : `i32`
    - shapes : `&[Shape]`
- Return type: `Result<Self>`
- Slots: [`draw_geometry`](../cpp/world.md#draw_geometry)

### `Drawing::remove` {#Drawing.remove}

```rust
pub fn remove(&mut self) -> Result<()>
```

Removes the group now. A backend failure keeps the handle available for another attempt.

- Return type: `Result<()>`
- Slots: [`remove_geometry`](../cpp/world.md#remove_geometry)

## `Point` {#Point}

```rust
pub type Point = [f32; 3];
```

A position measured in blocks.

## `Color` {#Color}

```rust
pub type Color = [u8; 4];
```

Red, green, blue and alpha in the range 0 through 255.

## `Shape` {#Shape}

```rust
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
```

Geometry sent in one dimension. Omitted style values select the backend defaults.

- Implements: `Debug`, `Clone`, `Serialize`
