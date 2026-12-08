//! Coordinate-based construction of Bedrock block templates at dimension registration.

use super::{NativeStructure, StructureTile};
use crate::{nbt, Error, NbtValue, PositionI32, Result};
use std::collections::{BTreeMap, HashMap};

// Bedrock block-state serialization version used for named entries in generated templates.
const BLOCK_STATE_VERSION: i32 = 18_168_865;

/// Builds a native structure using offsets from its start chunk and base Y. Unwritten
/// cells preserve existing terrain. Write `minecraft:air` explicitly to carve space.
pub struct StructureBuilder {
    feature: NativeStructure,
    tiles: BTreeMap<PositionI32, TileDraft>,
    palette: BlockPalette,
}

impl NativeStructure {
    /// Starts a structure with one origin every `spacing` chunks at absolute `y`.
    /// ```
    /// use levilamina::game::dimensions::NativeStructure;
    /// let mut ruin = NativeStructure::builder("demo:ruin", 8, 56);
    /// for x in -2..=18 { ruin.set_block((x, 0, 0), "minecraft:stone_bricks")?; }
    /// ruin.set_loot_chest((18, 1, 0), "loot_tables/demo/reward.json")?;
    /// let ruin = ruin.build()?;
    /// assert_eq!(ruin.tiles.len(), 3);
    /// # Ok::<(), levilamina::Error>(())
    /// ```
    pub fn builder(id: impl Into<String>, spacing: i32, y: i32) -> StructureBuilder {
        StructureBuilder {
            feature: NativeStructure {
                id: id.into(),
                spacing,
                y,
                tiles: Vec::new(),
            },
            tiles: BTreeMap::new(),
            palette: BlockPalette::default(),
        }
    }
}

impl StructureBuilder {
    /// Places a primary block by registry name or block-state SNBT. Use a compound with `name`
    /// and `states` for blocks that need a particular orientation or variant. Replacing the
    /// primary block clears its previous block entity and preserves the extra layer.
    pub fn set_block(&mut self, pos: PositionI32, block: &str) -> Result<()> {
        let (cell, index) = self.cell(pos, block)?;
        cell.primary = index;
        cell.entity = None;
        Ok(())
    }

    /// Places a secondary block, such as water, without changing the primary block or its entity.
    pub fn set_extra(&mut self, pos: PositionI32, block: &str) -> Result<()> {
        let (cell, index) = self.cell(pos, block)?;
        cell.extra = index;
        Ok(())
    }

    /// Places a primary block and its block entity together. Supply a compound with a string `id`.
    /// The builder writes tile-local `x`, `y` and `z` when it encodes the template.
    pub fn set_block_entity(
        &mut self,
        pos: PositionI32,
        block: &str,
        data: NbtValue,
    ) -> Result<()> {
        if data.opt_str("id").unwrap_or_default().is_empty() {
            return Err(Error::new("a structure block entity needs a string id"));
        }
        let (cell, index) = self.cell(pos, block)?;
        cell.primary = index;
        cell.entity = Some(Box::new(data));
        Ok(())
    }

    /// Places a north-facing chest referencing a native loot table. Set `chest_loot_seed` in
    /// [`GenerationMode::Structures`](super::GenerationMode::Structures) for coordinate-based rewards.
    /// Use [`Self::set_block_entity`] to choose a different facing or an explicit loot seed.
    pub fn set_loot_chest(&mut self, pos: PositionI32, table: &str) -> Result<()> {
        const CHEST: &str =
            r#"{name:"minecraft:chest",states:{"minecraft:cardinal_direction":"north"}}"#;
        self.set_block_entity(pos, CHEST, nbt!({"id": "Chest", "LootTable": table}))
    }

    /// Encodes occupied 16-block sections as cropped Bedrock tiles. An empty structure is an error.
    /// The host resolves block states and validates the structure ID, spacing and dimension height at registration.
    pub fn build(self) -> Result<NativeStructure> {
        let mut feature = self.feature;
        feature.tiles = self
            .tiles
            .into_values()
            .map(|tile| tile.finish(&self.palette.states))
            .collect();
        if feature.tiles.is_empty() {
            return Err(Error::new("a native structure needs at least one block"));
        }
        Ok(feature)
    }

    fn cell(&mut self, pos: PositionI32, spec: &str) -> Result<(&mut Cell, i32)> {
        let section = (
            pos.0.div_euclid(16),
            pos.1.div_euclid(16),
            pos.2.div_euclid(16),
        );
        if !(-32..=32).contains(&section.0) || !(-32..=32).contains(&section.2) {
            return Err(Error::new(format!(
                "structure position {pos:?} is outside the 32-chunk radius"
            )));
        }
        let index = self.palette.index(spec)?;
        let tile = self
            .tiles
            .entry(section)
            .or_insert_with(|| TileDraft::new(pos));
        Ok((tile.cell(pos), index))
    }
}

struct Cell {
    primary: i32,
    extra: i32,
    entity: Option<Box<NbtValue>>,
}

impl Default for Cell {
    fn default() -> Self {
        Self {
            primary: -1,
            extra: -1,
            entity: None,
        }
    }
}

#[derive(Default)]
struct BlockPalette {
    states: Vec<NbtValue>,
    indices: HashMap<String, i32>,
}

impl BlockPalette {
    fn index(&mut self, spec: &str) -> Result<i32> {
        let spec = spec.trim();
        if let Some(&index) = self.indices.get(spec) {
            return Ok(index);
        }
        let mut state = if spec.starts_with('{') {
            NbtValue::parse(spec)?
        } else {
            nbt!({"name": spec})
        };
        if state.opt_str("name").unwrap_or_default().is_empty() {
            return Err(Error::new("a structure palette entry needs a block name"));
        }
        match state.get("states") {
            None => {
                state.insert("states", NbtValue::compound());
            }
            Some(states) if !states.is_compound() => {
                return Err(Error::new("block states must be a compound"))
            }
            _ => {}
        }
        match state.get("version") {
            None => {
                state.insert("version", BLOCK_STATE_VERSION.into());
            }
            Some(NbtValue::Int(_)) => {}
            _ => return Err(Error::new("a block-state version must be an int")),
        }
        let index = i32::try_from(self.states.len())
            .map_err(|_| Error::new("structure palette index exceeds an int"))?;
        self.indices.insert(spec.to_owned(), index);
        self.states.push(state);
        Ok(index)
    }
}

struct TileDraft {
    min: PositionI32,
    max: PositionI32,
    cells: BTreeMap<PositionI32, Cell>,
}

impl TileDraft {
    fn new(pos: PositionI32) -> Self {
        Self {
            min: pos,
            max: pos,
            cells: BTreeMap::new(),
        }
    }

    fn cell(&mut self, pos: PositionI32) -> &mut Cell {
        let (x, y, z) = pos;
        self.min = (self.min.0.min(x), self.min.1.min(y), self.min.2.min(z));
        self.max = (self.max.0.max(x), self.max.1.max(y), self.max.2.max(z));
        self.cells.entry(pos).or_default()
    }

    fn finish(self, states: &[NbtValue]) -> StructureTile {
        let (min, max) = (self.min, self.max);
        let (w, h, d) = (max.0 - min.0 + 1, max.1 - min.1 + 1, max.2 - min.2 + 1);
        let volume = (w * h * d) as usize;
        let mut primary = vec![NbtValue::Int(-1); volume];
        let mut extra = vec![NbtValue::Int(-1); volume];
        let mut positions = NbtValue::compound();
        let mut palette = Vec::new();
        let mut indices = HashMap::new();
        let mut local_index = |source: i32| {
            if source < 0 {
                return NbtValue::Int(-1);
            }
            let index = indices.entry(source).or_insert_with(|| {
                let next = palette.len() as i32;
                palette.push(states[source as usize].clone());
                next
            });
            NbtValue::Int(*index)
        };
        for ((x, y, z), cell) in self.cells {
            let (x, y, z) = (x - min.0, y - min.1, z - min.2);
            let index = ((x * h + y) * d + z) as usize;
            primary[index] = local_index(cell.primary);
            extra[index] = local_index(cell.extra);
            if let Some(mut actor) = cell.entity {
                actor.insert("x", x.into());
                actor.insert("y", y.into());
                actor.insert("z", z.into());
                positions.insert(index.to_string(), nbt!({"block_entity_data": *actor}));
            }
        }
        let palette = NbtValue::List(palette);
        StructureTile {
            offset: min,
            template: nbt!({
                "format_version": 1, "size": [w, h, d], "structure_world_origin": [0, 0, 0],
                "structure": {
                    "block_indices": [NbtValue::List(primary), NbtValue::List(extra)], "entities": [],
                    "palette": {"default": {"block_palette": palette, "block_position_data": positions}},
                },
            }),
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn cropped_tiles_reassemble_across_negative_chunk_seams_with_native_chest_coordinates() {
        let mut model = NativeStructure::builder("test:ruin", 8, 56);
        model.set_block((-4, -3, -6), "minecraft:air").unwrap();
        model
            .set_block((-1, -1, -2), "minecraft:gold_block")
            .unwrap();
        model
            .set_loot_chest((-2, -2, -5), "loot_tables/test/prize.json")
            .unwrap();
        model.set_extra((-2, -2, -5), "minecraft:water").unwrap();
        for pos in [(0, -2, -5), (-1, -2, 0), (-1, 0, -5)] {
            model.set_block(pos, "minecraft:stone").unwrap();
        }
        let feature = model.build().unwrap();
        assert_eq!(
            (feature.id.as_str(), feature.spacing, feature.y),
            ("test:ruin", 8, 56)
        );
        let tiles = &feature.tiles;
        assert_eq!(
            tiles.iter().map(|t| t.offset).collect::<Vec<_>>(),
            [(-4, -3, -6), (-1, -2, 0), (-1, 0, -5), (0, -2, -5)]
        );
        let tag = &tiles[0].template;
        assert_eq!(NbtValue::parse(&tag.to_snbt()).unwrap(), *tag);
        assert_eq!(tag.get("size"), Some(&nbt!([4, 3, 5])));
        assert_eq!(tag.get("structure_world_origin"), Some(&nbt!([0, 0, 0])));
        let palette = tag
            .get_list("structure.palette.default.block_palette")
            .unwrap();
        let layers = tag.get_list("structure.block_indices").unwrap();
        assert_eq!(layers.len(), 2);
        let primary = layers[0].as_list().unwrap();
        let extra = layers[1].as_list().unwrap();
        assert_eq!((primary.len(), extra.len()), (60, 60));
        assert_eq!(primary[0], NbtValue::Int(0));
        assert_eq!(palette[0].opt_str("name"), Some("minecraft:air"));
        assert_eq!(primary[1], NbtValue::Int(-1));
        assert_eq!(extra[0], NbtValue::Int(-1));
        let name = |id: &NbtValue| palette[id.as_i32().unwrap() as usize].opt_str("name");
        assert_eq!(name(&primary[59]), Some("minecraft:gold_block"));
        let chest = &palette[primary[36].as_i32().unwrap() as usize];
        assert_eq!(
            chest,
            &nbt!({"name": "minecraft:chest", "states": {"minecraft:cardinal_direction": "north"}, "version": 18_168_865})
        );
        assert_eq!(name(&extra[36]), Some("minecraft:water"));
        let actor = tag
            .path("structure.palette.default.block_position_data.36.block_entity_data")
            .unwrap();
        assert_eq!(
            actor,
            &nbt!({"id": "Chest", "x": 2, "y": 1, "z": 1, "LootTable": "loot_tables/test/prize.json"})
        );
    }

    #[test]
    fn replacements_preserve_extras_and_failed_writes_leave_the_previous_actor() {
        let mut model = NativeStructure::builder("test:states", 1, 0);
        let chest = r#"{name:"minecraft:chest",states:{"minecraft:cardinal_direction":"north"},version:123}"#;
        let pos = (5, 2, 3);
        model
            .set_block_entity(
                pos,
                chest,
                nbt!({"id":"Chest", "LootTableSeed": 42, "x": 999}),
            )
            .unwrap();
        model.set_extra(pos, "minecraft:water").unwrap();
        assert!(model.set_block_entity(pos, chest, nbt!({})).is_err());
        assert!(model
            .set_block(pos, "{name:'minecraft:chest',states:1}")
            .is_err());
        let other = (6, 2, 3);
        model.set_block(other, "test:discarded").unwrap();
        model
            .set_block_entity(other, chest, nbt!({"id":"Chest"}))
            .unwrap();
        model.set_extra(other, "minecraft:water").unwrap();
        model.set_block(other, "minecraft:stone").unwrap();
        let tile = model.build().unwrap().tiles.pop().unwrap();
        assert_eq!(tile.offset, pos);
        let palette = tile
            .template
            .get_list("structure.palette.default.block_palette")
            .unwrap();
        assert_eq!(palette.len(), 3);
        assert_eq!(palette[0], NbtValue::parse(chest).unwrap());
        let positions = tile
            .template
            .path("structure.palette.default.block_position_data")
            .unwrap();
        assert_eq!(
            positions,
            &nbt!({"0": {"block_entity_data": {"id":"Chest", "LootTableSeed":42, "x":0, "y":0, "z":0}}})
        );
        assert_eq!(
            tile.template.path("structure.block_indices"),
            Some(&nbt!([[0, 2], [1, 1]]))
        );
    }

    #[test]
    fn build_observes_the_blueprint_radius_and_ignores_rejected_writes() {
        let mut model = NativeStructure::builder("test:limits", 1, 0);
        for pos in [(-513, 0, 0), (0, 0, 528)] {
            assert!(model.set_block(pos, "minecraft:air").is_err());
        }
        assert!(model.set_block((0, 0, 0), "{name:1}").is_err());
        assert!(model.build().is_err());
        let mut model = NativeStructure::builder("test:limits", 1, 0);
        assert!(model
            .set_block((0, 0, 0), "{name:'minecraft:air',version:'bad'}")
            .is_err());
        for pos in [(-512, 0, 527), (527, 0, -512)] {
            model.set_block(pos, "minecraft:air").unwrap();
        }
        assert_eq!(model.build().unwrap().tiles.len(), 2);
    }
}
