//! Typed recipes for dimensions backed by a plugin terrain callback.

use super::{add_dimension_generated, attach_structures, GeneratorType, NativeStructure, Terrain};
use crate::{nbt, Error, NbtValue, Result};
use std::ops::Range;

/// A client sky or an engine generator that supports post-processing by a plugin.
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum NativeEnvironment {
    /// Overworld sky or terrain.
    #[default]
    Overworld,
    /// Nether sky or terrain.
    Nether,
    /// End sky or terrain.
    End,
}

impl NativeEnvironment {
    fn spec_name(self) -> &'static str {
        match self {
            Self::Overworld => GeneratorType::Overworld,
            Self::Nether => GeneratorType::Nether,
            Self::End => GeneratorType::TheEnd,
        }
        .spec_name()
    }
}

/// Selects when Bedrock calls the terrain generator and who places structures.
#[derive(Debug, Default)]
pub enum GenerationMode {
    /// The callback fills a blank chunk.
    #[default]
    Blank,
    /// The callback fills a blank chunk, then Bedrock places the registered structures.
    Structures {
        /// Native blueprints shared by all starts in this dimension. Supply at least one.
        structures: Vec<NativeStructure>,
        /// Base for coordinate-seeded reward chests. Use the level seed for world-specific rewards.
        chest_loot_seed: Option<i64>,
    },
    /// The callback edits a decorated native chunk. Untouched cells retain their original values.
    NativeOverlay {
        /// Native terrain generator, independent of the client sky.
        environment: NativeEnvironment,
        /// Whether the engine generates its usual structures before the callback.
        vanilla_structures: bool,
    },
}

/// Registration settings for a plugin-generated dimension. Defaults use a blank generator
/// and the host's default biome, height and Overworld sky.
#[derive(Debug, Default)]
pub struct GeneratedDimension {
    /// Seed passed to Bedrock. Capture it in the terrain source if the callback uses it for noise.
    pub seed: u32,
    /// Registry name used by the dimension definition. The host uses plains when omitted.
    pub default_biome: Option<String>,
    /// Inclusive bottom and exclusive top, in blocks on subchunk boundaries.
    /// The host applies its world bounds. Native overlays use the engine generator's height.
    pub height: Option<Range<i32>>,
    /// Sky shown by the client.
    pub sky: NativeEnvironment,
    /// Override the selected sky's default skylight setting.
    pub skylight: Option<bool>,
    /// Override the selected sky's default weather setting.
    pub weather: Option<bool>,
    /// Fixed time of day in 0..24000. Omit to follow the level clock on an Overworld sky.
    pub fixed_time: Option<u16>,
    /// Chunk generation and structure placement for this dimension.
    pub mode: GenerationMode,
}

impl GeneratedDimension {
    /// Registers the recipe and transfers the terrain source to the host on success.
    /// ```no_run
    /// use levilamina::game::dimensions::{GeneratedDimension, GenerationMode, NativeEnvironment, Terrain};
    /// # fn register(terrain: Terrain) -> levilamina::Result<i32> {
    /// GeneratedDimension {
    ///     sky: NativeEnvironment::Nether,
    ///     mode: GenerationMode::NativeOverlay {
    ///         environment: NativeEnvironment::Nether, vanilla_structures: true,
    ///     },
    ///     ..Default::default()
    /// }.register("demo:deep", terrain)
    /// # }
    /// ```
    pub fn register(self, name: &str, terrain: Terrain) -> Result<i32> {
        add_dimension_generated(name, &self.into_spec()?.to_snbt(), terrain)
    }

    fn into_spec(self) -> Result<NbtValue> {
        // The host reads an IntTag as signed and then casts it to its 32-bit seed.
        let mut spec = nbt!({"seed": self.seed as i32});
        if let Some(biome) = self.default_biome {
            spec.insert("default_biome", biome.into());
        }
        if let Some(height) = self.height {
            if height.is_empty() || height.start % 16 != 0 || height.end % 16 != 0 {
                return Err(Error::new(
                    "dimension height needs a nonempty range aligned to 16 blocks",
                ));
            }
            spec.insert("height", nbt!({"min": height.start, "max": height.end}));
        }
        let mut sky = nbt!({"client": self.sky.spec_name()});
        if let Some(skylight) = self.skylight {
            sky.insert("skylight", skylight.into());
        }
        if let Some(weather) = self.weather {
            sky.insert("weather", weather.into());
        }
        if let Some(tick) = self.fixed_time {
            if tick >= 24_000 {
                return Err(Error::new("fixed time must be in 0..24000"));
            }
            sky.insert("time", i32::from(tick).into());
        }
        spec.insert("sky", sky);
        match self.mode {
            GenerationMode::Blank => {}
            GenerationMode::Structures {
                structures,
                chest_loot_seed,
            } => {
                return attach_structures(spec, structures, chest_loot_seed);
            }
            GenerationMode::NativeOverlay {
                environment,
                vanilla_structures,
            } => {
                spec.insert(
                    "terrain",
                    nbt!({
                        "kind": "native", "generator": environment.spec_name(),
                        "post_process": true, "structures": vanilla_structures,
                    }),
                );
            }
        }
        Ok(spec)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn blank_and_overlay_recipes_use_the_native_tag_types() {
        let blank = GeneratedDimension::default().into_spec().unwrap();
        assert_eq!(blank, nbt!({"seed": 0, "sky": {"client": "overworld"}}));
        let spec = GeneratedDimension {
            seed: u32::MAX,
            default_biome: Some("test:ochre".into()),
            height: Some(-16..48),
            sky: NativeEnvironment::End,
            skylight: Some(false),
            weather: Some(true),
            fixed_time: Some(23_999),
            mode: GenerationMode::NativeOverlay {
                environment: NativeEnvironment::Nether,
                vanilla_structures: false,
            },
        }
        .into_spec()
        .unwrap();
        assert_eq!(
            NbtValue::parse(&spec.to_snbt()).unwrap(),
            nbt!({
                "seed": -1, "default_biome": "test:ochre", "height": {"min": -16, "max": 48},
                "sky": {"client": "end", "skylight": false, "weather": true, "time": 23999},
                "terrain": {"kind": "native", "generator": "nether", "post_process": true, "structures": false},
            })
        );
    }

    #[test]
    fn typed_and_raw_structure_registration_encode_the_same_abi_recipe() {
        let features = || {
            let mut model = NativeStructure::builder("demo:shrine", 3, 40);
            model
                .set_loot_chest((-17, 1, 3), "loot_tables/demo/shrine.json")
                .unwrap();
            vec![model.build().unwrap()]
        };
        for seed in [None, Some(0), Some(i64::MIN)] {
            let typed = GeneratedDimension {
                mode: GenerationMode::Structures {
                    structures: features(),
                    chest_loot_seed: seed,
                },
                ..Default::default()
            }
            .into_spec()
            .unwrap();
            let raw = super::super::structure_spec(
                r#"{seed:0,sky:{client:"overworld"}}"#,
                features(),
                seed,
            )
            .unwrap();
            assert_eq!(typed, raw);
            assert_eq!(NbtValue::parse(&typed.to_snbt()).unwrap(), raw);
        }
    }

    #[test]
    fn invalid_settings_are_reported_before_registration() {
        for height in [0..0, -17..16, 0..31] {
            assert!(GeneratedDimension {
                height: Some(height),
                ..Default::default()
            }
            .into_spec()
            .is_err());
        }
        assert!(GeneratedDimension {
            fixed_time: Some(24_000),
            ..Default::default()
        }
        .into_spec()
        .is_err());
        assert!(GeneratedDimension {
            mode: GenerationMode::Structures {
                structures: vec![],
                chest_loot_seed: Some(0)
            },
            ..Default::default()
        }
        .into_spec()
        .is_err());
    }
}
