//! Biome spawn rules and the counters Bedrock uses when selecting natural spawns.
use super::{inspection::snapshot, World};
use crate::data::types::PositionI32;
use crate::rt::error::{Error, Result};
use serde::Deserialize;
use std::collections::BTreeMap;

/// Counters for one side of the chunk spawning pool.
#[derive(Debug, Clone, PartialEq, Deserialize)]
pub struct SpawnPool {
    /// Animal, monster, water animal, villager, ambient, cat and pillager counts, in that order.
    pub counts: [i32; 7],
    /// Dimension limits in the same category order. Limits may be fractional.
    pub caps: [f32; 7],
    /// Current counts keyed by canonical entity identifier.
    pub by_type: BTreeMap<String, i32>,
}
/// Density counters refreshed for one loaded chunk.
#[derive(Debug, Clone, PartialEq, Deserialize)]
pub struct SpawnDensity {
    /// Global spawnable mob tick count.
    pub active: u32,
    /// Surface pool counters and limits.
    pub surface: SpawnPool,
    /// Underground pool counters and limits.
    pub underground: SpawnPool,
}
/// A biome spawn rule which passed the environmental checks.
#[derive(Debug, Clone, PartialEq, Eq, Deserialize)]
pub struct SpawnCandidate {
    /// Canonical entity identifier.
    pub name: String,
    /// Weight relative to other matching rules.
    pub weight: i32,
    /// Whether the engine would accept the block immediately above the floor.
    pub position_ok: bool,
    /// Per-type cap on the surface. Negative means unlimited.
    pub surface_cap: i32,
    /// Per-type cap underground. Negative means unlimited.
    pub underground_cap: i32,
}
/// Conditions evaluated at a specific spawn floor.
#[derive(Debug, Clone, PartialEq, Eq, Deserialize)]
pub struct SpawnConditions {
    /// Whether this is the first spawn floor from the top of the column.
    pub surface: bool,
    /// Whether the spawning space meets the water requirement.
    pub water: bool,
    /// Whether the spawning space meets the bubble column requirement.
    pub bubble: bool,
    /// Whether the spawning space meets the lava requirement.
    pub lava: bool,
    /// Brightness used to evaluate the biome rules.
    pub brightness: i32,
    /// Biome at the native selection position: the feet for land, the supplied floor for water or lava.
    pub biome: String,
    /// Matching rules in engine order.
    pub candidates: Vec<SpawnCandidate>,
}
impl World {
    /// Overrides the global natural spawn budget. `None` restores vanilla. The host releases the override on unload.
    pub fn set_global_spawn_cap(&self, cap: Option<u32>) -> Result<()> {
        let set = crate::require_slot!(spawn_set_global_cap, "setting the global spawn budget");
        let value = cap
            .map(i32::try_from)
            .transpose()
            .map_err(Error::new)?
            .unwrap_or(-1);
        if unsafe { set(crate::rt::runtime::rt().handle(), value) } {
            Ok(())
        } else {
            Err(Error(
                "global spawn budget is unavailable or already owned".into(),
            ))
        }
    }
    /// Installs a data-only native natural-spawn candidate profile for one dimension.
    ///
    /// The profile selects canonical entity identifiers already present in Bedrock's biome
    /// spawn tables. Their behavior-pack spawn rules stay in the native engine, so brightness,
    /// height, fluids, blocks, distance, difficulty, world age, placement, collision, density,
    /// herd, caps and spawn events do not cross the Rust ABI on each attempt. The optional
    /// `rules` object adds profile gates for brightness, height and surface/fluid kind.
    ///
    /// Pass an empty string to remove this mod-owned profile. `{entries:[]}` suppresses natural
    /// candidates in the dimension. The entity must have native spawn rules in the behavior pack;
    /// this API does not construct unavailable Bedrock `MobSpawnRules` objects in Rust.
    pub fn set_native_spawn_profile(&self, dim: i32, profile_snbt: &str) -> Result<()> {
        let set = crate::require_slot!(
            spawn_set_native_profile,
            "setting a native natural-spawn profile"
        );
        if unsafe {
            set(
                crate::rt::runtime::rt().handle(),
                dim,
                crate::rt::ffi::s(profile_snbt),
            )
        } {
            Ok(())
        } else {
            Err(Error(format!(
                "native natural-spawn profile for dimension {dim} was rejected"
            )))
        }
    }
    /// Spawns one mob of the requested type above a loaded floor using natural-spawn placement.
    /// Bedrock offsets land mobs towards the block center and places aquatic mobs at the corner.
    pub fn spawn_natural_mob(
        &self,
        dim: i32,
        type_name: &str,
        floor: PositionI32,
    ) -> Result<crate::game::entity::Entity> {
        let spawn = crate::require_slot!(spawn_natural_mob, "spawning a natural mob");
        let mut id = 0;
        if unsafe {
            spawn(
                dim,
                crate::rt::ffi::s(type_name),
                floor.0,
                floor.1,
                floor.2,
                &mut id,
            )
        } {
            Ok(crate::game::entity::Entity::from_id(id))
        } else {
            Err(Error(format!(
                "cannot spawn {type_name} above {floor:?} in dimension {dim}"
            )))
        }
    }

    /// Attempts a natural herd at an explicit floor or below an air block. Empty means no mobs passed the rules.
    /// `global_cap` is the caller's configured population limit (vanilla uses 200).
    pub fn spawn_cluster(
        &self,
        dim: i32,
        pos: PositionI32,
        global_cap: u32,
    ) -> Result<Vec<String>> {
        let f = crate::require_slot!(spawn_cluster, "spawning a herd");
        snapshot("spawned herd", |ctx, sink| unsafe {
            f(dim, pos.0, pos.1, pos.2, global_cap, ctx, sink)
        })
    }

    /// Refreshes and reads both natural spawning pools around a loaded chunk.
    pub fn spawn_density(&self, dim: i32, cx: i32, cz: i32) -> Result<SpawnDensity> {
        let f = crate::require_slot!(spawn_density, "reading local mob density");
        snapshot("spawn density", |ctx, sink| unsafe {
            f(dim, cx, cz, ctx, sink)
        })
    }
    /// Evaluates natural spawning rules at a ground block. `None` means it is not a spawn floor.
    pub fn spawn_conditions(&self, dim: i32, pos: PositionI32) -> Result<Option<SpawnConditions>> {
        let f = crate::require_slot!(spawn_conditions, "evaluating spawn conditions");
        snapshot("spawn conditions", |ctx, sink| unsafe {
            f(dim, pos.0, pos.1, pos.2, ctx, sink)
        })
    }
    /// Overrides selected spawning categories, including in dimensions not yet initialized.
    /// A `None` entry keeps the original category limit. Removing all overrides or unloading the mod restores the pool.
    pub fn override_spawn_caps(
        &self,
        dim: i32,
        surface: bool,
        limits: [Option<f32>; 7],
    ) -> Result<()> {
        let set = crate::require_slot!(spawn_override_caps, "overriding dimension spawn caps");
        let mut mask = 0;
        let mut values = [0.0; 7];
        for (i, cap) in limits.into_iter().enumerate() {
            if let Some(n) = cap {
                mask |= 1 << i;
                values[i] = n;
            }
        }
        if unsafe {
            set(
                crate::rt::runtime::rt().handle(),
                dim,
                surface,
                mask,
                values.as_ptr(),
            )
        } {
            Ok(())
        } else {
            Err(Error(
                "invalid spawn caps or spawning pool already owned".into(),
            ))
        }
    }

    /// Replaces one dimension's seven category caps. Read the previous caps through [`Self::spawn_density`].
    pub fn set_spawn_density_caps(&self, dim: i32, surface: bool, caps: [f32; 7]) -> Result<()> {
        let f = crate::require_slot!(spawn_set_density_caps, "setting mob density caps");
        if unsafe { f(dim, surface, caps.as_ptr(), caps.len()) } {
            Ok(())
        } else {
            Err(Error(
                "dimension unavailable or invalid spawning caps".into(),
            ))
        }
    }
}
