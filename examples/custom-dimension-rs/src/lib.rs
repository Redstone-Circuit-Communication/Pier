//! A complete terrain example: no vanilla terrain generator is used.
#![allow(
    dead_code,
    reason = "Command derive reads schema fields during macro expansion"
)]

mod court;
mod loot;

use levilamina::game::dimensions::{
    add_dimension_with_seeded_chests, ChunkBuffer, ChunkSource, Terrain,
};
use levilamina::plugin::command::types;
use levilamina::plugin::event::{self, names};
use levilamina::{nbt, Command, LeviMod, ModContext, NbtValue, Player, Result, World};
use std::sync::{
    atomic::{AtomicU64, Ordering},
    Arc,
};

const DIMENSION_NAME: &str = "pier_demo:aurum";
const DIMENSION_SPEC: &str = r#"{seed:20261207,default_biome:"pier_demo:aurum",height:{min:0,max:128},sky:{client:"overworld",skylight:1b,weather:1b,time:6000}}"#;
const HORROR_ID: &str = "pier_demo:aurum_horror";
const SPAWN_HEIGHT: std::ops::RangeInclusive<i32> = 8..=120;

fn spawn_light_limit(surface: bool) -> i32 {
    if surface {
        15
    } else {
        7
    }
}

fn aurum_spawn_profile() -> String {
    let entries = NbtValue::list([true, false].map(|surface| {
        nbt!({
            "id": HORROR_ID, "biomes": [DIMENSION_NAME],
            "rules": {
                "surface_spawner": surface,
                "min_height": *SPAWN_HEIGHT.start(), "max_height": *SPAWN_HEIGHT.end(),
                "max_brightness": spawn_light_limit(surface),
            },
        })
    }));
    nbt!({"entries": entries}).to_snbt()
}

const AIR: u16 = 0;
const BEDROCK: u16 = 1;
const STONE: u16 = 2;
const DIRT: u16 = 3;
const NETHERRACK: u16 = 4;
const GOLD: u16 = 5;
const GLOWSTONE: u16 = 6;
const TERRAIN_SEED: u64 = 20_261_207;
const RUIN_GROUND: i32 = 56;
const STRUCTURE_CELL_CHUNKS: i32 = 8;
const SHOWCASE_STRUCTURE_CELL: (i32, i32) = (32, 16);
const CAVE_CENTER: (i32, i32, i32) = (2048, 30, 2048);
// The eastward slope keeps the sampled floor in sight without the observer standing on it.
const WATCH_FEET: types::BlockPos = (12024, 55, 12144);
const WATCH_FLOOR: types::BlockPos = (12056, 48, 12144);

#[derive(Command)]
struct PlayerTarget {
    player: types::Player,
}

#[derive(Command)]
struct SpawnFloor {
    floor: Option<types::BlockPos>,
}

#[derive(Command)]
#[command(
    name = "pierdim",
    description = "Inspect Aurum terrain, landmarks, and natural spawning",
    permission = Any
)]
enum DimensionCommands {
    Visit(PlayerTarget),
    Cave(PlayerTarget),
    Watch(PlayerTarget),
    Ruin(PlayerTarget),
    Spawns(SpawnFloor),
}

struct AurumTerrain;

impl ChunkSource for AurumTerrain {
    fn fill(&self, chunk: &mut ChunkBuffer<'_>) -> bool {
        let Ok(height) = i32::try_from(chunk.height) else {
            return false;
        };
        let end_y = chunk.min_y.saturating_add(height);
        chunk.biomes.fill(0);
        chunk.biomes_3d.fill(u16::MAX);

        for local_x in 0_u8..16 {
            let world_x = chunk
                .position
                .0
                .saturating_mul(16)
                .saturating_add(i32::from(local_x));
            for local_z in 0_u8..16 {
                let world_z = chunk
                    .position
                    .1
                    .saturating_mul(16)
                    .saturating_add(i32::from(local_z));
                let surface = surface_height(world_x, world_z);
                for y in chunk.min_y..end_y {
                    let Some(index) = chunk.index(local_x, y, local_z) else {
                        continue;
                    };
                    let material = if y == chunk.min_y {
                        BEDROCK
                    } else if y > surface {
                        AIR
                    } else if is_showcase_cavern(world_x, y, world_z)
                        && is_cave_light(world_x, y, world_z)
                    {
                        GLOWSTONE
                    } else if is_showcase_cavern(world_x, y, world_z)
                        && is_cave_pillar(world_x, y, world_z)
                    {
                        GOLD
                    } else if is_cave(world_x, y, world_z, surface, chunk.min_y) {
                        AIR
                    } else if is_gold_vein(world_x, y, world_z, surface) {
                        GOLD
                    } else if y == surface {
                        NETHERRACK
                    } else if y >= surface - 4 {
                        DIRT
                    } else {
                        STONE
                    };
                    chunk.blocks[index] = material;
                    chunk.extra[index] = AIR;
                }
            }
        }

        true
    }
}

fn mix64(mut value: u64) -> u64 {
    value ^= value >> 30;
    value = value.wrapping_mul(0xBF58_476D_1CE4_E5B9);
    value ^= value >> 27;
    value = value.wrapping_mul(0x94D0_49BB_1331_11EB);
    value ^ (value >> 31)
}

fn hash2(x: i32, z: i32, salt: u64) -> u64 {
    let x = (i64::from(x) as u64).wrapping_mul(0x9E37_79B9_7F4A_7C15);
    let z = (i64::from(z) as u64).wrapping_mul(0xC2B2_AE3D_27D4_EB4F);
    mix64(x ^ z.rotate_left(23) ^ TERRAIN_SEED ^ salt)
}

fn hash3(x: i32, y: i32, z: i32, salt: u64) -> u64 {
    mix64(
        hash2(x, z, salt ^ 0xD1B5_4A32_D192_ED03)
            ^ (i64::from(y) as u64).wrapping_mul(0x1656_67B1_9E37_79F9),
    )
}

fn lattice_value(x: i32, z: i32, cell: i32, salt: u64) -> f64 {
    let gx = x.div_euclid(cell);
    let gz = z.div_euclid(cell);
    let tx = f64::from(x.rem_euclid(cell)) / f64::from(cell);
    let tz = f64::from(z.rem_euclid(cell)) / f64::from(cell);
    let smooth_x = tx * tx * (3.0 - 2.0 * tx);
    let smooth_z = tz * tz * (3.0 - 2.0 * tz);
    let value = |ix, iz| (hash2(ix, iz, salt) % 2001) as f64 / 1000.0 - 1.0;
    let top = value(gx, gz) * (1.0 - smooth_x) + value(gx + 1, gz) * smooth_x;
    let bottom = value(gx, gz + 1) * (1.0 - smooth_x) + value(gx + 1, gz + 1) * smooth_x;
    top * (1.0 - smooth_z) + bottom * smooth_z
}

fn lattice_value3(x: i32, y: i32, z: i32, cell: i32, salt: u64) -> f64 {
    let gx = x.div_euclid(cell);
    let gy = y.div_euclid(cell);
    let gz = z.div_euclid(cell);
    let tx = f64::from(x.rem_euclid(cell)) / f64::from(cell);
    let ty = f64::from(y.rem_euclid(cell)) / f64::from(cell);
    let tz = f64::from(z.rem_euclid(cell)) / f64::from(cell);
    let smooth = |t: f64| t * t * (3.0 - 2.0 * t);
    let (tx, ty, tz) = (smooth(tx), smooth(ty), smooth(tz));
    let value = |ix, iy, iz| (hash3(ix, iy, iz, salt) % 2001) as f64 / 1000.0 - 1.0;
    let lower_a = value(gx, gy, gz) * (1.0 - tx) + value(gx + 1, gy, gz) * tx;
    let lower_b = value(gx, gy, gz + 1) * (1.0 - tx) + value(gx + 1, gy, gz + 1) * tx;
    let upper_a = value(gx, gy + 1, gz) * (1.0 - tx) + value(gx + 1, gy + 1, gz) * tx;
    let upper_b = value(gx, gy + 1, gz + 1) * (1.0 - tx) + value(gx + 1, gy + 1, gz + 1) * tx;
    let lower = lower_a * (1.0 - tz) + lower_b * tz;
    let upper = upper_a * (1.0 - tz) + upper_b * tz;
    lower * (1.0 - ty) + upper * ty
}

fn is_showcase_cavern(x: i32, y: i32, z: i32) -> bool {
    let dx = f64::from(x - CAVE_CENTER.0) / 20.0;
    let dy = f64::from(y - CAVE_CENTER.1) / 10.0;
    let dz = f64::from(z - CAVE_CENTER.2) / 18.0;
    dx * dx + dy * dy + dz * dz <= 1.0
}

fn is_showcase_entrance(x: i32, y: i32, z: i32, surface: i32) -> bool {
    let dx = x - (CAVE_CENTER.0 + 18);
    let dz = z - CAVE_CENTER.2;
    dx.abs() <= 3 && dz.abs() <= 3 && dx * dx + dz * dz <= 9 && y > CAVE_CENTER.1 && y <= surface
}

fn is_cave(x: i32, y: i32, z: i32, surface: i32, min_y: i32) -> bool {
    if y <= min_y + 2 {
        return false;
    }
    if is_showcase_cavern(x, y, z) || is_showcase_entrance(x, y, z, surface) {
        return true;
    }
    if y >= surface - 5 {
        return false;
    }

    let cavern = lattice_value3(x, y, z, 18, 0xCA7E_5EED);
    let detail = lattice_value3(x, y, z, 9, 0x0051_A71E);
    cavern > 0.48 && detail > -0.15
}

fn is_cave_light(x: i32, y: i32, z: i32) -> bool {
    y == CAVE_CENTER.1 + 7
        && [CAVE_CENTER.0 - 8, CAVE_CENTER.0 + 8].contains(&x)
        && [CAVE_CENTER.2 - 8, CAVE_CENTER.2 + 8].contains(&z)
}

fn is_cave_pillar(x: i32, y: i32, z: i32) -> bool {
    (CAVE_CENTER.1 - 9..=CAVE_CENTER.1 - 3).contains(&y)
        && ((x == CAVE_CENTER.0 - 8 || x == CAVE_CENTER.0 + 8) && z == CAVE_CENTER.2
            || (z == CAVE_CENTER.2 - 8 || z == CAVE_CENTER.2 + 8) && x == CAVE_CENTER.0)
}

fn surface_height(x: i32, z: i32) -> i32 {
    if x.rem_euclid(STRUCTURE_CELL_CHUNKS * 16) < 34
        && z.rem_euclid(STRUCTURE_CELL_CHUNKS * 16) < 18
    {
        return RUIN_GROUND;
    }
    let broad = (lattice_value(x, z, 48, 0x12) * 11.0).round() as i32;
    let detail = (lattice_value(x, z, 16, 0x34) * 4.0).round() as i32;
    56 + broad + detail
}

fn is_gold_vein(x: i32, y: i32, z: i32, surface: i32) -> bool {
    if y < 8 || y > surface - 5 {
        return false;
    }
    let cell_x = x.div_euclid(13);
    let cell_y = y.div_euclid(9);
    let cell_z = z.div_euclid(13);
    let seed = hash3(cell_x, cell_y, cell_z, 0xD1B5_4A32_D192_ED03);
    if !seed.is_multiple_of(17) {
        return false;
    }
    let center_x = cell_x * 13 + ((seed >> 8) % 13) as i32;
    let center_y = cell_y * 9 + ((seed >> 16) % 9) as i32;
    let center_z = cell_z * 13 + ((seed >> 24) % 13) as i32;
    let dx = x - center_x;
    let dy = y - center_y;
    let dz = z - center_z;
    dx * dx + dy * dy + dz * dz <= 6
}

#[derive(Default)]
struct NaturalBirths {
    horror: AtomicU64,
    vanilla: AtomicU64,
}

impl NaturalBirths {
    // Use the actual spawned actor, not the requested type or a population snapshot.
    fn observe(&self, dim: i32, payload: &NbtValue) {
        if payload.get_bool("naturalSpawn") != Ok(true)
            || payload.get_bool("fromSpawner") != Ok(false)
            || payload.get_i32("_spawned.dim") != Ok(dim)
        {
            return;
        }
        match payload.get_str("_spawned.type") {
            Ok(HORROR_ID) => self.horror.fetch_add(1, Ordering::Relaxed),
            Ok(id) if id.starts_with("minecraft:") => self.vanilla.fetch_add(1, Ordering::Relaxed),
            _ => return,
        };
    }
}

// Samples a loaded column on demand; never asks the engine to spawn an actor.
fn inspect_spawn_floor(dim: i32, floor: types::BlockPos, births: &NaturalBirths) -> Result<String> {
    let world = World::get();
    let Some(site) = world.spawn_conditions(dim, floor)? else {
        return Ok(format!("{floor:?} is not a spawn floor in {DIMENSION_NAME}. Select the solid block below the mob's feet."));
    };
    let y = if site.water || site.lava {
        floor.1
    } else {
        floor.1 + 1
    };
    let profile_match = site.biome == DIMENSION_NAME
        && SPAWN_HEIGHT.contains(&y)
        && site.brightness <= spawn_light_limit(site.surface);
    let mut matches = site
        .candidates
        .iter()
        .filter(|c| c.name == HORROR_ID)
        .peekable();
    let pack_match = matches.peek().is_some();
    let placement_ok = matches.any(|c| c.position_ok);
    let density = world.spawn_density(dim, floor.0.div_euclid(16), floor.2.div_euclid(16))?;
    let (layer, pool) = if site.surface {
        ("surface", density.surface)
    } else {
        ("underground", density.underground)
    };
    Ok(format!(
        "{HORROR_ID} at {floor:?}: biome={}, {layer}, spawn_y={y}, raw_light={}, profile_match={profile_match}, pack_match={pack_match}, placement_ok={placement_ok}, monster_pool={}/{} (used/cap), local_horror={}, natural_since_enable(horror={}, vanilla={})",
        site.biome, site.brightness, pool.counts[1], pool.caps[1],
        pool.by_type.get(HORROR_ID).copied().unwrap_or(0),
        births.horror.load(Ordering::Relaxed), births.vanilla.load(Ordering::Relaxed)
    ))
}

impl LeviMod for CustomDimension {
    fn on_load(ctx: &ModContext) -> Result<Self> {
        // LL discovers mod-local packs after loading mods and before enabling them. The folder is
        // this mod's own, as the host reports it, and not one built from a folder name.
        let pack = ctx
            .host()
            .dir(levilamina::ModDir::Mod)?
            .join("behavior_packs/aurum_loot");
        loot::publish(&pack).map_err(|e| {
            levilamina::Error::new(format!(
                "cannot publish Aurum loot in {}: {e}",
                pack.display()
            ))
        })?;
        Ok(Self {
            dimension_id: None,
            spawn_observer: None,
        })
    }

    fn on_enable(&mut self, ctx: &ModContext) -> Result<()> {
        let dimension_id = add_dimension_with_seeded_chests(
            DIMENSION_NAME,
            DIMENSION_SPEC,
            Terrain {
                source: Box::new(AurumTerrain),
                materials: vec![
                    "minecraft:air".into(),
                    "minecraft:bedrock".into(),
                    "minecraft:stone".into(),
                    "minecraft:dirt".into(),
                    "minecraft:netherrack".into(),
                    "minecraft:gold_block".into(),
                    "minecraft:glowstone".into(),
                ],
                biomes: vec![DIMENSION_NAME.into()],
            },
            vec![court::native_court()],
            ctx.world().seed()?,
        )?;

        let births = Arc::new(NaturalBirths::default());
        let observed = Arc::clone(&births);
        let observer = event::subscribe(names::SPAWNED_MOB, move |ev| {
            if let Ok(payload) = ev.value() {
                observed.observe(dimension_id, payload);
            }
        })?;
        DimensionCommands::register(move |args, output| {
            use DimensionCommands::*;
            let watching = matches!(&args, Watch(_));
            let (targets, (x, y, z), landmark) = match args {
                Visit(cmd) => (
                    cmd.player,
                    (8, RUIN_GROUND + 1, 1),
                    "native court (west gate)",
                ),
                Cave(cmd) => (cmd.player, CAVE_CENTER, "showcase cavern"),
                Watch(cmd) => (cmd.player, WATCH_FEET, "surface overlook"),
                Ruin(cmd) => {
                    let x = SHOWCASE_STRUCTURE_CELL.0 * STRUCTURE_CELL_CHUNKS * 16 + 8;
                    let z = SHOWCASE_STRUCTURE_CELL.1 * STRUCTURE_CELL_CHUNKS * 16 + 1;
                    (
                        cmd.player,
                        (x, surface_height(x, z) + 1, z),
                        "distant native court (west gate)",
                    )
                }
                Spawns(cmd) => {
                    return match inspect_spawn_floor(
                        dimension_id,
                        cmd.floor.unwrap_or(WATCH_FLOOR),
                        &births,
                    ) {
                        Ok(report) => output.success(&report),
                        Err(error) => output.error(&error.to_string()),
                    };
                }
            };
            let (x, y, z) = (f64::from(x) + 0.5, f64::from(y), f64::from(z) + 0.5);
            if targets.is_empty() {
                return output.error("the player selector matched nobody");
            }
            for target in &targets {
                if target.xuid.is_empty() {
                    return output.error("the selected player has no XUID");
                }
                if let Err(error) = Player::by_xuid(&target.xuid).teleport(dimension_id, x, y, z) {
                    output.error(&error.to_string());
                    return;
                }
            }
            let mut message = format!("Teleported to the {landmark} in {DIMENSION_NAME}.");
            if watching {
                message.push_str(" Stay here, look east (+X), and use /pierdim spawns to inspect the open ground.");
            }
            output.success(&message);
        })?;

        World::get().set_native_spawn_profile(dimension_id, &aurum_spawn_profile())?;

        self.spawn_observer = Some(observer);
        self.dimension_id = Some(dimension_id);
        ctx.logger().info(&format!(
            "registered {DIMENSION_NAME} (id {dimension_id}) with native structure pier_demo:aurum_court and native spawning; /pierdim ruin @s only teleports."
        ));
        Ok(())
    }

    fn on_disable(&mut self, ctx: &ModContext) -> Result<()> {
        self.spawn_observer.take();
        if let Some(dimension_id) = self.dimension_id {
            World::get().set_native_spawn_profile(dimension_id, "")?;
        }
        match self.dimension_id {
            Some(dimension_id) => ctx.logger().info(&format!(
                "disabled; generated dimension {DIMENSION_NAME} (id {dimension_id}) remains persisted for the next enable."
            )),
            None => ctx.logger().info("disabled before the generated dimension was registered."),
        }
        Ok(())
    }

    fn on_unload(&mut self, ctx: &ModContext) -> Result<()> {
        ctx.logger().info("unloaded.");
        Ok(())
    }
}

struct CustomDimension {
    dimension_id: Option<i32>,
    spawn_observer: Option<event::Listener>,
}

levilamina::register_mod!(CustomDimension);

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn surface_watch_overlooks_a_separate_open_spawn_floor() {
        let (x, y, z) = WATCH_FEET;
        let (tx, floor, tz) = WATCH_FLOOR;
        assert_eq!(tx - x, 32);
        assert_eq!(tz - z, 0);
        assert!(SPAWN_HEIGHT.contains(&(floor + 1)));
        for (x, ground) in [(x, y - 1), (tx, floor)] {
            for dx in -1..=1 {
                for dz in -1..=1 {
                    assert_eq!(surface_height(x + dx, z + dz), ground);
                    assert!(!is_cave(x + dx, ground, z + dz, ground, 0));
                }
            }
        }
        for i in x..=tx {
            let sightline =
                f64::from(y + 1) + f64::from((i - x) * (floor + 1 - y)) / f64::from(tx - x);
            assert!(f64::from(surface_height(i, z) + 1) < sightline);
            assert!(
                i.div_euclid(16).rem_euclid(STRUCTURE_CELL_CHUNKS) != 0
                    || z.div_euclid(16).rem_euclid(STRUCTURE_CELL_CHUNKS) != 0
            );
        }
    }

    #[test]
    fn native_profile_allows_daylight_only_on_the_surface() {
        let profile = NbtValue::parse(&aurum_spawn_profile()).unwrap();
        let entries = profile.get_list("entries").unwrap();
        assert_eq!(entries.len(), 2);
        for (surface, limit) in [(true, 15), (false, 7)] {
            let entry = entries
                .iter()
                .find(|e| e.get_bool("rules.surface_spawner") == Ok(surface))
                .unwrap();
            assert_eq!(entry.get_str("id").unwrap(), HORROR_ID);
            assert_eq!(
                entry.get_list("biomes").unwrap(),
                &[NbtValue::from(DIMENSION_NAME)]
            );
            assert_eq!(entry.get_i32("rules.min_height").unwrap(), 8);
            assert_eq!(entry.get_i32("rules.max_height").unwrap(), 120);
            assert_eq!(entry.get_i32("rules.max_brightness").unwrap(), limit);
        }
    }

    #[test]
    fn observation_counts_only_successful_natural_births_in_aurum() {
        let births = NaturalBirths::default();
        let dim = 1000;
        for (natural, spawner, actual_dim, entity) in [
            (true, false, dim, HORROR_ID),
            (true, false, dim, "minecraft:creeper"),
            (true, false, 0, "minecraft:zombie"),
            (false, false, dim, HORROR_ID),
            (true, true, dim, HORROR_ID),
            (true, false, dim, "another_mod:entity"),
        ] {
            births.observe(
                dim,
                &nbt!({"naturalSpawn": natural, "fromSpawner": spawner,
                       "_spawned": {"dim": actual_dim, "type": entity}}),
            );
        }
        births.observe(
            dim,
            &nbt!({"naturalSpawn": true, "fromSpawner": false, "_spawned": {}}),
        );
        assert_eq!(births.horror.load(Ordering::Relaxed), 1);
        assert_eq!(births.vanilla.load(Ordering::Relaxed), 1);
    }

    #[test]
    fn showcase_cavern_and_surface_shaft_are_carved() {
        let surface = 60;
        assert!(is_cave(
            CAVE_CENTER.0,
            CAVE_CENTER.1,
            CAVE_CENTER.2,
            surface,
            0
        ));
        assert!(is_cave(
            CAVE_CENTER.0 + 18,
            surface,
            CAVE_CENTER.2,
            surface,
            0
        ));
        assert!(!is_cave(
            CAVE_CENTER.0,
            surface - 1,
            CAVE_CENTER.2,
            surface,
            0
        ));
        assert!(is_cave_light(
            CAVE_CENTER.0 - 8,
            CAVE_CENTER.1 + 7,
            CAVE_CENTER.2 - 8
        ));
        assert!(is_cave_pillar(
            CAVE_CENTER.0 + 8,
            CAVE_CENTER.1 - 5,
            CAVE_CENTER.2
        ));
    }

    #[test]
    fn procedural_caves_exist_outside_the_showcase() {
        let mut carved = 0;
        for x in (-48..=48).step_by(4) {
            for y in (12..=40).step_by(4) {
                for z in (-48..=48).step_by(4) {
                    carved += usize::from(is_cave(x, y, z, 64, 0));
                }
            }
        }
        assert!(carved > 0, "the seeded cave field should carve terrain");
    }
}
