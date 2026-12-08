# Custom Dimension (Rust)

This example registers `pier_demo:aurum` with `add_dimension_with_seeded_chests`. Rust supplies terrain, caves, gold-block veins and the layout of the court. It does **not** draw a building in the terrain callback. The behavior pack registers the `pier_demo:aurum` biome, the Aurum Horror and its spawn rule. Pier looks up the biome in Bedrock's registry; the resource pack still supplies its yellow sky and the horror's visuals.

`pier_demo:aurum_court` is a native Bedrock `StructureFeature`, not Jigsaw and not a `/structure load` run by a timer. Rust builds two Bedrock templates once at enable. For every 8 × 8 chunk cell their start is the northwest chunk, including negative coordinates. The native blueprint's two halves form a 32 × 8 × 13 court. Each is placed in its own chunk during structure post-processing. No behavior-pack structures or Jigsaw experiments are required for the court. The behavior pack remains necessary for the biome and mob.

Rust defines the reward in `src/loot.rs`. On load the mod publishes its native loot table under its own `behavior_packs/aurum_loot` directory. LL adds that server-side pack to the stack; it needs no entry in the world's pack list. On enable Rust passes the saved world's 64-bit seed (not the example dimension's terrain seed). The structure post-processor binds the table to each chest using the dimension name, table path and actual XYZ. Bedrock unpacks the pending table as ordinary container loot; opening the same chest again does not refill it.

Use these commands after entering the server:

- `/pierdim visit @s` — teleport outside the west half of the origin court.
- `/pierdim cave @s` — go to the large, lit showcase cavern.
- `/pierdim ruin @s` — teleport to `(4104.5, 57, 2049.5)` outside a distant court; this command does not place anything.
- `/locate structure pier_demo:aurum_court` — from inside Aurum, ask the vanilla locator. In the distant court, a gold arch straddles X=4111/4112 at Z=2056, Y=61. The east chest at `(4120, 57, 2056)` in a newly generated court contains **8–16 gold ingots in total**, plus **one emerald (weight 3) or one diamond (weight 1)**. Stacks may occupy different slots. The next east chest is 128 blocks farther east, at `(4248, 57, 2056)`. If these chunks are already saved, use another court at `(24 + 128*i, 57, 8 + 128*j)` in unexplored terrain. Existing fixed-reward chests keep their contents; no save deletion is needed. Remove an item and reopen after a restart to check that it does not return.
- `/pierdim watch @s` — stand on the surface at `(12024, 55, 12144)`. Stay there and look east (+X) over the open slope; no cave, nightfall, or summon is needed.
- `/pierdim spawns` — inspect the surface floor at `(12056, 48, 12144)`, 32 blocks east of the overlook. To inspect another loaded Aurum floor, pass its coordinates, e.g. `/pierdim spawns ~ ~-1 ~`. Neither command spawns anything. `profile_match` checks the Rust gates, `pack_match` means a native horror rule passed, and `placement_ok` checks the floor. `raw_light` uses the same 0–15 raw light as the spawner. `monster_pool` is **used / cap**, not a progress bar; `local_horror` is the local count for that layer. `natural_since_enable` counts successful natural births anywhere in Aurum after the plugin was enabled, excluding summons, spawner blocks and already loaded entities. These checks do not guarantee a spawn tick. If `biome=minecraft:plains`, the Aurum-only rule is correctly ineligible there; installing the pack does not repaint saved chunks.

The showcase cavern is a carved chamber connected to the surface by a shaft. Procedural noise also carves additional caves throughout the underground terrain. Gold-block veins are generated separately from cave carving. The two showcase destinations are deliberately far from spawn so previously generated spawn-area chunks cannot hide the generator output.

The Aurum Horror uses Bedrock natural spawning, not a periodic plugin scan. Rust limits it to the Aurum biome and spawn Y=8–120. On the surface it accepts raw light 0–15, including full daylight; underground it accepts only 0–7. On easy through hard, the behavior pack requests herds of four on the surface and one or two underground. Bedrock still decides when and where to spawn and may place fewer than requested due to space or population caps. `/summon pier_demo:aurum_horror ~ ~ ~` checks the entity and its visuals, **not** natural spawning.

The horror is a ground mob: its native walk navigation and static jump let it follow a player up a one-block ledge with room for its 1.1-wide, 3.5-high collision box. The model hovers at rest, searches while moving, threatens on acquiring a target, and cycles four attack clips on the native delayed melee attack. Damage is applied by the server, never by the visual animation.

## Build the mod

Build from the Pier workspace:

```powershell
cargo build -p custom-dimension-rs --release
```

Install `manifest.json` and `target/release/custom_dimension_rs.dll` in a new `mods/CustomDimension` folder next to the `Pier` mod. The example mod is server-only. The mod and server Pier binaries must be built from the same ABI revision.

## Install the packs

Copy the complete `packs/behavior` directory to the BDS root's `behavior_packs/pier_demo_aurum_behavior` directory. Copy `packs/resource` to `resource_packs/pier_demo_aurum_visuals`.

Enable both packs for the target world before starting the server. In `worlds/<world name>/world_behavior_packs.json`, add:

```json
[
  {
    "pack_id": "3be7377b-e899-4ca1-875c-1eadbc714317",
    "version": [1, 0, 5]
  }
]
```

In `worlds/<world name>/world_resource_packs.json`, add:

```json
[
  {
    "pack_id": "874e3643-1585-418b-8666-f5aaad21ca80",
    "version": [1, 0, 5]
  }
]
```

The behavior pack must be active before the mod registers the dimension: Pier resolves biome palette entries from the server registry and refuses the registration if `pier_demo:aurum` is missing. The resource pack supplies the client-side visuals and is delivered to clients through the world's resource-pack list. Pier applies `default_biome` to the engine dimension definition and the generator biome source. Existing recipes can update this field while preserving their dimension ID, seed, height, and generated chunks. Other recipe changes are rejected. Templates are supplied by the mod on each boot and are not in `dimension_config.json`. A structure change on a live generator is rejected; restart to apply it to new chunks. The C ABI layout is unchanged; this example requires the server Pier build compiled against LeviLamina 26.60.12 that recognizes explicit supplied terrain. An older host rejects the request rather than silently skipping the structures.
