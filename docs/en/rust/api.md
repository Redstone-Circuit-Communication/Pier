# API overview

The Rust SDK is documented in full by rustdoc, generated from the same comments that
govern the implementation:

```bash
cargo doc --open -p pier-rs
```

This page is the map. Each entry says what the module is for and what to watch out for;
the details are in rustdoc.

## The mod itself

| | |
|---|---|
| `LeviMod` | The trait your mod implements. Only `on_load` is required. |
| `ModContext` | What a lifecycle callback receives: `logger()`, `host()`, `world()`, `packets()`, `server()`. |
| `register_mod!` | Generates the entry point. Without it the mod is refused at load. |
| `Logger` | Logs under your mod's name. Thread safe and `Copy`. |

## The world

| | |
|---|---|
| `World` | Time, weather, difficulty, game rules, biomes, chunk save keys, villages, structures, region scans. |
| `Block` | One cell, addressed by dimension and coordinate. Reads, writes, block states, block entities, the liquid layer. |
| `Server` | Tick freezing, stepping and warping, plus per-subsystem profiling. |

!!! warning "A waterlogged block is two blocks"

    Waterlogging in Bedrock is not a block state, it is a second block in the same cell.
    `Block::name` sees only the main layer, so copying a waterlogged stair loses the water
    unless you also move `Block::extra`.

## Players and actors

| | |
|---|---|
| `Player` | Addressed by a `PlayerSel`, resolved again on every call. |
| `PlayerSel` | By name, XUID or UUID. `is_stable()` says whether it is an identity. |
| `Entity` | Any actor by `ActorUniqueID`, players included. `Player::as_entity()` crosses over. |
| `Container` | The four on a player plus one at a coordinate. |
| `ItemStack` | A value object, not a handle. |

!!! danger "Only an xuid is an identity"

    `PlayerSel::Name` falls back to the display name, which another mod can change. A player
    who sets theirs to the account name of an offline player redirects every by-name call
    onto themselves. Permissions, economy and ownership use `Player::by_xuid`.

!!! warning "An ItemStack is a snapshot"

    `container.item(0)` returns a copy. Changing it does not change the container; write it
    back with `container.set_item(0, &stack)` and then `container.refresh()`.

## Events and commands

| | |
|---|---|
| `event` | `subscribe`, `subscribe_with`, and `Wiring` for batches. |
| `event::names` | The id constants. Use these, never a literal. |
| `Event` | Typed payload access, `dim()`, `player()`, `pos()`, `edit()`, `cancel()`. |
| `command` | `register` for raw text, `builder` for typed overloads. |

## Cross-mod

| | |
|---|---|
| `service` | One to one, with a reply. Names are exclusive. |
| `bus` | One to many, no reply. You never receive your own publish. |
| `lane` | One to one, native calls, same toolchain only. |

## Everything else

| | |
|---|---|
| `gui` | The three form kinds. A callback runs at most once and may never run. |
| `scoreboard` | Objectives, scores, the sidebar. |
| `money` | The economy bridge. Degrades to failure values without a backend. |
| `kvdb` | A key-value store scoped to your mod's data directory. Thread safe. |
| `packet` | Raw packet interception. **Not on the server thread.** |
| `dimensions` | Registering custom dimensions, cell grids, per-dimension rules. Optional package. |
| `client` | Client-only capabilities. Check `client::is_available()` before use. |
| `sim` | Simulated players. |
| `nbt` | `NbtValue`, SNBT parsing and writing, the binary bridge. |

## Client images and clicks

Enable the `client` feature of `pier-rs`. This example displays a 256 × 112 image in a
128 × 56 logical rectangle on the start screen. Keep the returned `Surface` alive.
Dropping its last clone removes the image.

```rust
use levilamina::plugin::client::{Surface, SurfaceImage, SurfaceLayout};

fn show_card(rgba: &[u8]) -> levilamina::Result<Surface> {
    let layout = SurfaceLayout::new(12.0, 12.0, 128.0, 56.0).interactive(true);
    let card = Surface::new("start_screen", layout)?;
    card.present(SurfaceImage::rgba8(256, 112, rgba).with_frame_id(1))?;
    Ok(card)
}
```

Reuse the buffer as soon as `present` returns. For padded, premultiplied BGRA use
`SurfaceImage::new(w, h, PixelFormat::Bgra8Premultiplied, pixels).with_stride(stride)`.
Change placement, layer or input settings with `set_layout` without uploading pixels again.

Drain input with `while let Some(event) = card.poll_event()` in your event loop. The host
reports `event.x` and `event.y` in source pixels and `event.frame_id` for the frame it drew.
The mod decides whether a press and release hit the same button. Clear pressed state on
`Cancel`. The menu has no world ticks. See `examples/client-surface-rs` for polling and
redrawing on a worker and joining it on disable. The [client API](../api/rust/client.md#Surface)
lists the methods and event types.

## Server and level versions

`Host` reports three version numbers and they answer different questions. Mixing them up
is a bug that shipped once already.

| | |
|---|---|
| `protocol_version()` | What the **running server** speaks. `Err` means cannot be determined — see below. |
| `level_protocol_version()` | What the **save** was last written by. Says how old the world is. |
| `game_sem_version()` | `"major.minor.patch"` of the running build. |

`protocol_version()` fails on a BDS version Pier does not have in its table, and on any
pre-release build. That is the honest answer, not a fault: the protocol constant is not
readable on a dedicated server, so the number is derived from the game version, and a
pre-release shares its version triple with retail while speaking a different protocol.

When it fails and you still need the number, read `game_sem_version()` and map it
yourself. Do not fall back to `level_protocol_version()` — that is the save's tag, and on
any world older than the server it is a different and wrong number. Before 26.40.1
`protocol_version()` returned exactly that value, which is why the two are now separate.

## Two habits worth forming

**Handle the `Err`.** Everything that can fail to answer returns one, and it says why.
Reaching for `unwrap_or` puts back exactly the bug this SDK exists to prevent.

**Hold the handle.** `Listener`, `Registration`, `Subscription` and `PacketHook` all
release on drop. Dropping one immediately looks the same in code as forgetting to keep
it, so say `.forget()` when that is what you mean.

## Edit a native Nether chunk

Call `register` once when the level is ready. This example replaces one block in the origin chunk with a reward chest. It disables native structures, not native terrain or decoration. No terrain pack is involved.

```rust
use levilamina::game::dimensions::{add_dimension_generated, ChunkBuffer, ChunkSource, Terrain};

struct NetherRuin;

impl ChunkSource for NetherRuin {
    fn fill(&self, chunk: &mut ChunkBuffer<'_>) -> bool {
        if chunk.position != (0, 0) { return true; }
        let Some(i) = chunk.index(8, 64, 8) else { return false };
        chunk.blocks[i] = 1; // minecraft:chest in this generator's palette
        chunk.extra[i] = 0;
        chunk.put_block_entity(8, 64, 8,
            r#"{id:"Chest",Items:[{Slot:0b,Name:"minecraft:gold_ingot",Count:3b,Damage:0s}]}"#)
    }
}

pub fn register() -> levilamina::Result<i32> {
    add_dimension_generated("ruins_nether",
        r#"{seed:42,sky:{client:"nether"},terrain:{kind:"native",generator:"nether",post_process:1b,structures:0b}}"#,
        Terrain {
            source: Box::new(NetherRuin),
            materials: vec!["minecraft:air".into(), "minecraft:chest".into()],
            biomes: vec!["minecraft:plains".into()],
        })
}
```

For a ruin spanning several chunks, compute its footprint from the seed and world coordinates and emit only the current chunk’s part. Never load a neighboring chunk from this callback. Omitting `terrain` instead passes blank buffers and makes the plugin responsible for the whole terrain.
