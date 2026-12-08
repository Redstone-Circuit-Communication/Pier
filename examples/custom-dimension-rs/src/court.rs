//! The landmark is described once at enable. No structure is drawn by the terrain callback.
use super::{loot::TABLE_PATH, RUIN_GROUND, STRUCTURE_CELL_CHUNKS};
use levilamina::game::dimensions::{NativeStructure, StructureTile};
use levilamina::{nbt, NbtValue as N};

const HEIGHT: i32 = 8;
const DEPTH: i32 = 13;
const BLOCK_VERSION: i32 = 18_168_865; // Bedrock palette serialization version, not a game version string.

fn block(x: i32, y: i32, z: i32) -> i32 {
    if y == 0 {
        return if z == 6 { 2 } else { 1 };
    }
    if x == 24 && y == 1 && z == 6 {
        return 4;
    }
    if [1, 14, 17, 30].contains(&x) && [1, 11].contains(&z) {
        return if y == HEIGHT - 1 { 3 } else { 2 };
    }
    if [15, 16].contains(&x) && (y == 5 || [3, 9].contains(&z) && y < 5) && (3..=9).contains(&z) {
        return 2;
    }
    if y <= 3
        && (x == 0 || x == 31 || z == 0 || z == DEPTH - 1)
        && !(z == 0 && (7..=9).contains(&x))
    {
        return 1;
    }
    0
}

fn index(x: i32, y: i32, z: i32) -> i32 {
    (x * HEIGHT + y) * DEPTH + z
}

fn tile(half: i32) -> StructureTile {
    let x0 = half * 16;
    let palette = N::list(
        ["air", "stone_bricks", "gold_block", "glowstone", "chest"].map(|id| {
            let states = if id == "chest" {
                nbt!({"minecraft:cardinal_direction": "north"})
            } else {
                nbt!({})
            };
            nbt!({"name": format!("minecraft:{id}"), "states": states, "version": BLOCK_VERSION})
        }),
    );
    let positions = if half == 1 {
        nbt!({(index(8, 1, 6).to_string()): {"block_entity_data": {
            "id": "Chest", "x": 8, "y": 1, "z": 6, "LootTable": TABLE_PATH,
        }}})
    } else {
        nbt!({})
    };
    let mut blocks = Vec::with_capacity((16 * HEIGHT * DEPTH) as usize);
    for x in 0..16 {
        for y in 0..HEIGHT {
            for z in 0..DEPTH {
                blocks.push(block(x0 + x, y, z));
            }
        }
    }
    let n = blocks.len();
    StructureTile {
        offset: (x0, 0, 2),
        template: nbt!({
            "format_version": 1, "size": [16, HEIGHT, DEPTH], "structure_world_origin": [0, 0, 0],
            "structure": {
                "block_indices": [blocks, vec![-1; n]], "entities": [],
                "palette": {"default": {"block_palette": palette, "block_position_data": positions}},
            },
        }),
    }
}

pub(super) fn native_court() -> NativeStructure {
    NativeStructure {
        id: "pier_demo:aurum_court".into(),
        spacing: STRUCTURE_CELL_CHUNKS,
        y: RUIN_GROUND,
        tiles: vec![tile(0), tile(1)],
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn court_crosses_a_chunk_seam_and_has_one_reward_actor() {
        let court = native_court();
        for (half, tile) in court.tiles.iter().enumerate() {
            assert_eq!(tile.offset.0, half as i32 * 16);
            assert_eq!(tile.offset.1, 0);
            assert_eq!(tile.offset.2, 2);
            let layers = tile.template.get_list("structure.block_indices").unwrap();
            let blocks = layers[0].as_list().unwrap();
            assert_eq!(blocks.len(), (16 * HEIGHT * DEPTH) as usize);
            assert_eq!(layers[1].as_list().unwrap().len(), blocks.len());
            let seam = if half == 0 { 15 } else { 0 };
            assert_eq!(blocks[index(seam, 5, 6) as usize], N::Int(2));
            assert_eq!(blocks.iter().filter(|v| **v == N::Int(4)).count(), half);
            let data = tile
                .template
                .path("structure.palette.default.block_position_data")
                .unwrap();
            assert_eq!(data.as_compound().unwrap().len(), half);
            if half == 1 {
                let chest = data.get(&index(8, 1, 6).to_string()).unwrap();
                let actor = chest.get("block_entity_data").unwrap();
                assert_eq!(actor.opt_str("LootTable"), Some(TABLE_PATH));
                assert!(actor.get("Items").is_none());
                assert!(actor.get("LootTableSeed").is_none());
            }
        }
    }
}
