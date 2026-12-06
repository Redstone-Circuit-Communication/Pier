# levilamina::integrations::geometry · 绘图

持久显示的服务端图形。服务器通过已安装的 BSCI 后端，在区块对玩家可见时发送图元。

## `Drawing` {#Drawing}

```rust
pub struct Drawing {
    // private fields
}
```

在服务器线程持有一组图元。释放句柄会移除整组图元。

- 实现的 trait：`Drop`

### `Drawing::new` {#Drawing.new}

```rust
pub fn new(dimension: i32, shapes: &[Shape]) -> Result<Self>
```

创建整组图元。后端不存在或任一图元无法创建时返回错误。

- 参数：
    - dimension : `i32`
    - shapes : `&[Shape]`
- 返回值类型：`Result<Self>`
- 对应槽位：[`draw_geometry`](../cpp/world.md#draw_geometry)

### `Drawing::remove` {#Drawing.remove}

```rust
pub fn remove(&mut self) -> Result<()>
```

立即移除整组图元。后端报告失败时保留句柄，可稍后重试。

- 返回值类型：`Result<()>`
- 对应槽位：[`remove_geometry`](../cpp/world.md#remove_geometry)

## `Point` {#Point}

```rust
pub type Point = [f32; 3];
```

以方块为单位的位置。

## `Color` {#Color}

```rust
pub type Color = [u8; 4];
```

红、绿、蓝和不透明度四个通道，取值均为 0 至 255。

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

在同一维度发送的图元。省略样式参数时采用后端默认值。

- 实现的 trait：`Debug`、`Clone`、`Serialize`
