# SurfaceRust

A client mod using only `levilamina::plugin::client` and the mod lifecycle.
It draws a 256 × 112 RGBA image in a 128 × 56 logical rectangle on `start_screen`.
The Rust code chooses what to draw and which rectangles are buttons. The host
uploads the image and maps mouse input back to the displayed frame.

## Build and run

Build the client target of Pier with the surface slots. From the Pier root:

```powershell
cargo build --release --manifest-path examples/client-surface-rs/Cargo.toml --target-dir build/surface-rust
New-Item -ItemType Directory -Force bin/SurfaceRust
Copy-Item examples/client-surface-rs/manifest.json,build/surface-rust/release/surface_rust.dll bin/SurfaceRust/
```

Install `bin/Pier` and `bin/SurfaceRust` as separate directories under the
client's `mods`. Run this example without `SurfaceProbe`, which uses the same
position. No world or web renderer is needed.

- At the top left, click **TAP 00** to switch colors and increment the counter.
  At GUI scale 2, client pixel `(204, 103)` is image pixel `(180, 79)`.
- Click the landscape, or press **TAP** and release outside the button. Neither
  should increment the counter. A captured release may have coordinates outside
  the image. `Cancel` resets the pressed state.
- Click **X** to stop the worker and drop the last `Surface`. The card goes away,
  but the bottom-right Pier version stays: the host draws it without this mod.

`present` copies the pixels before returning. Reuse the buffer immediately, and
use `event.frame_id` to hit-test against the image that actually reached the
screen. Clones share a queue, so use a single consumer. The menu has no world
ticks; the worker polls at 16 ms intervals and joins when the mod is disabled.
