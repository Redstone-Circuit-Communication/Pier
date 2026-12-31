//! All drawing and hit testing here belong to the mod. Pier only sees an image and a rectangle.
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::Arc;
use std::thread::{self, JoinHandle};
use std::time::Duration;

use levilamina::plugin::client::{
    MouseButton, Surface, SurfaceEventKind, SurfaceImage, SurfaceLayout,
};
use levilamina::prelude::*;

const WIDTH: usize = 256;
const HEIGHT: usize = 112;
const TAP: Rect = Rect(116, 58, 128, 42);
const CLOSE: Rect = Rect(220, 0, 36, 36);

#[derive(Clone, Copy, PartialEq)]
struct Rect(usize, usize, usize, usize);

impl Rect {
    fn contains(self, x: f32, y: f32) -> bool {
        (self.0 as f32..(self.0 + self.2) as f32).contains(&x)
            && (self.1 as f32..(self.1 + self.3) as f32).contains(&y)
    }

    fn fill(self, pixels: &mut [u8], rgb: u32) {
        let [_, r, g, b] = rgb.to_be_bytes();
        for y in self.1..self.1 + self.3 {
            for x in self.0..self.0 + self.2 {
                let i = 4 * (y * WIDTH + x);
                pixels[i..i + 4].copy_from_slice(&[r, g, b, 255]);
            }
        }
    }
}

// Each octal digit gives the three pixels in one row of a glyph.
fn text(pixels: &mut [u8], x: usize, y: usize, size: usize, label: &str, color: u32) {
    const GLYPHS: [u16; 18] = [
        0o75557, 0o26227, 0o71747, 0o71717, 0o55711, 0o74717, 0o74757, 0o71111, 0o75757, 0o75717,
        0o75765, 0o55557, 0o74717, 0o72222, 0o25755, 0o75744, 0o55255, 0,
    ];
    for (n, ch) in label.chars().enumerate() {
        let glyph = GLYPHS["0123456789RUSTAPX ".find(ch).unwrap()];
        for i in 0..15 {
            if glyph & (1 << (14 - i)) != 0 {
                Rect(x + (4 * n + i % 3) * size, y + i / 3 * size, size, size).fill(pixels, color);
            }
        }
    }
}

fn paint(surface: &Surface, count: u64) -> Result<()> {
    let mut pixels = vec![0; WIDTH * HEIGHT * 4];
    let p = &mut pixels;
    let ink = 0x142137;
    let (accent, sky, water) = if count.is_multiple_of(2) {
        (0xffaa68, 0xa04353, 0xe67158)
    } else {
        (0x70ebcd, 0x304b80, 0x208f9d)
    };
    Rect(0, 0, WIDTH, HEIGHT).fill(p, ink);
    Rect(0, 0, 4, HEIGHT).fill(p, accent);
    Rect(12, 12, 92, 88).fill(p, sky);
    for y in 0i32..32 {
        for x in 0i32..32 {
            if (x - 16).pow(2) + (y - 16).pow(2) < 256 {
                Rect(54 + x as usize, 22 + y as usize, 1, 1).fill(p, accent);
            }
        }
    }
    for x in (0usize..92).step_by(4) {
        let h = 32usize.saturating_sub(x.abs_diff(28));
        Rect(12 + x, 66 - h, 4, h + 4).fill(p, 0x233252);
    }
    Rect(12, 70, 92, 30).fill(p, water);
    Rect(52, 74, 36, 4).fill(p, accent);
    Rect(60, 84, 20, 3).fill(p, accent);
    Rect(12, 68, 46, 6).fill(p, ink);
    for x in [16, 32, 48] {
        Rect(x, 74, 4, 18).fill(p, ink);
    }
    text(p, 120, 16, 6, "RUST", 0xfff6e9);
    text(p, 232, 10, 3, "X", 0xb2c4d7);
    TAP.fill(p, accent);
    text(p, 134, 69, 4, &format!("TAP {:02}", count % 100), ink);
    surface.present(SurfaceImage::rgba8(WIDTH as u32, HEIGHT as u32, p).with_frame_id(count + 1))
}

fn run(surface: Surface, stop: Arc<AtomicBool>) -> Result<()> {
    let mut count = 0;
    let mut pressed = None;
    while !stop.load(Ordering::Relaxed) {
        while let Some(event) = surface.poll_event() {
            let hit = [TAP, CLOSE]
                .into_iter()
                .find(|r| r.contains(event.x, event.y));
            match event.kind {
                SurfaceEventKind::Down(MouseButton::Left) => pressed = hit,
                SurfaceEventKind::Cancel => pressed = None,
                SurfaceEventKind::Up(MouseButton::Left) => {
                    Logger::get().info(&format!(
                        "Frame {} up ({:.1}, {:.1})",
                        event.frame_id, event.x, event.y
                    ));
                    if pressed.take() != hit {
                        continue;
                    }
                    match hit {
                        Some(CLOSE) => return Ok(()), // Last handle drops on this worker.
                        Some(TAP) => {
                            count += 1;
                            paint(&surface, count)?;
                        }
                        _ => {}
                    }
                }
                _ => {}
            }
        }
        thread::sleep(Duration::from_millis(16));
    }
    Ok(())
}

#[derive(Default)]
struct SurfaceRust {
    stop: Arc<AtomicBool>,
    worker: Option<JoinHandle<()>>,
}

impl SurfaceRust {
    fn stop(&mut self) {
        self.stop.store(true, Ordering::Relaxed);
        if let Some(worker) = self.worker.take() {
            let _ = worker.join();
        }
    }
}

impl Drop for SurfaceRust {
    fn drop(&mut self) {
        self.stop();
    }
}

impl LeviMod for SurfaceRust {
    fn on_load(_: &ModContext) -> Result<Self> {
        Ok(Self::default())
    }

    fn on_enable(&mut self, _: &ModContext) -> Result<()> {
        self.stop();
        let layout = SurfaceLayout::new(12.0, 12.0, 128.0, 56.0).interactive(true);
        let surface = Surface::new("start_screen", layout)?;
        paint(&surface, 0)?;
        // The start screen has no world ticks. Poll only the thread-safe surface API here.
        self.stop.store(false, Ordering::Relaxed);
        let stop = self.stop.clone();
        let worker = thread::Builder::new()
            .spawn(move || {
                if let Err(err) = run(surface, stop) {
                    Logger::get().error(&err.to_string());
                }
            })
            .map_err(|err| Error::from(err.to_string()))?;
        self.worker = Some(worker);
        Ok(())
    }

    fn on_disable(&mut self, _: &ModContext) -> Result<()> {
        self.stop();
        Ok(())
    }
}

levilamina::register_mod!(SurfaceRust);
