//! Actors: everything addressed by an `ActorUniqueID`, players included.
//!
//! # An id is an identity and not a pointer
//!
//! An [`Entity`] holds one `i64`. The host looks the live table up again on every call, so
//! an `Entity` value can be kept across ticks: once the actor dies a call returns `Err`
//! rather than jumping into freed memory. The cost is one lookup per call, so a hot path
//! caches the result itself.
//!
//! # A player passes through here to use actor capabilities
//!
//! `Player::as_entity()` goes through `player_resolve` for the id. The reverse does not
//! hold: an actor id is not necessarily a player, and there is no slot resolving an id back
//! into a selector.

mod actions;
mod props;
mod relations;

use core::ffi::c_void;

use crate::data::nbt::{DisplaySource, NbtPathPart, NbtValue};
use crate::data::types::{PositionF64, RayHit};
use crate::rt::error::{Error, Result};
use crate::rt::ffi::{call_out_str, r_owned};
use crate::sys;

/// One status effect.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Effect {
    /// Effect identifier as text. A host that supplies numeric IDs reports speed as `"1"`.
    pub id: String,
    /// Remaining duration in game ticks.
    pub ticks: i32,
    /// Effect strength, using the host amplifier value.
    pub amplifier: i32,
    /// Whether particles and the effect icon are visible.
    pub visible: bool,
}

/// The axis-aligned bounding box of an actor.
#[derive(serde::Deserialize, Debug, Clone, Copy, PartialEq)]
pub struct Aabb {
    /// Minimum world-space coordinate on each axis.
    pub min: PositionF64,
    /// Maximum world-space coordinate on each axis.
    pub max: PositionF64,
}

/// One entry `list_actors` reports.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ActorEntry {
    /// Runtime actor identifier.
    pub id: i64,
    /// Namespaced actor type identifier.
    pub type_name: String,
}

/// One actor. A zero-cost wrapper around an `ActorUniqueID`.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, PartialOrd, Ord)]
pub struct Entity(i64);

impl Entity {
    /// Formats this actor's saved NBT for chat. Pass `&[]` for the whole tag.
    pub fn display_nbt(&self, path: &[NbtPathPart<'_>]) -> Result<String> {
        DisplaySource::Actor(self.id()).display(path)
    }

    /// Creates a handle for a runtime actor identifier without checking that it is loaded.
    pub fn from_id(id: i64) -> Entity {
        Entity(id)
    }

    /// Returns the runtime actor identifier.
    pub fn id(&self) -> i64 {
        self.0
    }

    /// Enumerates live actors. A `dim` of `None` spans every dimension.
    ///
    /// This slot has no failure bit and reports nothing while the level is not ready, so an
    /// empty table means either that the dimension holds no actor or that the level has not
    /// come up, and a caller tells them apart with `Host::gaming_status()`.
    pub fn list(dim: Option<i32>) -> Vec<ActorEntry> {
        if !crate::has_slot!(list_actors) {
            return Vec::new();
        }
        let Some(f) = crate::__rt::api().list_actors else {
            return Vec::new();
        };
        let mut out: Vec<ActorEntry> = Vec::new();
        unsafe {
            f(
                dim.unwrap_or(-1),
                (&mut out as *mut Vec<ActorEntry>).cast(),
                push_actor,
            )
        };
        out
    }

    /// Whether this id still points at a live actor.
    ///
    /// The criterion is whether the type name can be read: every actor that resolves has one,
    /// and one that does not makes `actor_get_str` return false.
    pub fn exists(&self) -> bool {
        self.text(sys::PIER_ASTR_TYPE_NAME).is_ok()
    }

    /// Reads the current actor save data as an NBT compound.
    pub fn snapshot(&self) -> Result<NbtValue> {
        let f = crate::require_slot!(actor_snapshot, "reading an actor snapshot");
        let text = call_out_str(|ctx, sink| unsafe { f(self.0, ctx, sink) }).ok_or_else(|| {
            Error(format!(
                "actor {} does not resolve, so no snapshot can be taken",
                self.0
            ))
        })?;
        NbtValue::parse(&text)
            .map_err(|e| Error(format!("parsing the actor snapshot SNBT failed: {e}")))
    }

    // Properties

    /// Reads a `PIER_APROP_*` numeric property.
    pub fn num(&self, prop: i32) -> Result<f64> {
        let f = crate::require_slot!(actor_get_num, "reading a numeric actor property");
        let mut out = 0.0f64;
        let ok = unsafe { f(self.0, prop, &mut out) };
        if ok {
            Ok(out)
        } else {
            Err(Error(format!(
                "property {prop} of actor {} could not be read: it is gone, or the host does not recognize the property number",
                self.0
            )))
        }
    }

    /// Reads a `PIER_ASTR_*` string property.
    pub fn text(&self, prop: i32) -> Result<String> {
        let f = crate::require_slot!(actor_get_str, "reading a string actor property");
        call_out_str(|ctx, sink| unsafe { f(self.0, prop, ctx, sink) }).ok_or_else(|| {
            Error(format!(
                "string property {prop} of actor {} could not be read",
                self.0
            ))
        })
    }

    /// The position, from `Actor::getPosition`. For the feet coordinate of a player see
    /// [`Entity::feet_pos`].
    pub fn pos(&self) -> Result<PositionF64> {
        Ok((
            self.num(sys::PIER_APROP_POS_X)?,
            self.num(sys::PIER_APROP_POS_Y)?,
            self.num(sys::PIER_APROP_POS_Z)?,
        ))
    }

    /// Returns the actor position at its feet in world coordinates.
    pub fn feet_pos(&self) -> Result<PositionF64> {
        Ok((
            self.num(sys::PIER_APROP_FEET_X)?,
            self.num(sys::PIER_APROP_FEET_Y)?,
            self.num(sys::PIER_APROP_FEET_Z)?,
        ))
    }

    /// Returns the actor head position in world coordinates.
    pub fn head_pos(&self) -> Result<PositionF64> {
        Ok((
            self.num(sys::PIER_APROP_HEAD_X)?,
            self.num(sys::PIER_APROP_HEAD_Y)?,
            self.num(sys::PIER_APROP_HEAD_Z)?,
        ))
    }

    /// Returns the actor velocity as `(x, y, z)` components.
    pub fn velocity(&self) -> Result<PositionF64> {
        Ok((
            self.num(sys::PIER_APROP_VEL_X)?,
            self.num(sys::PIER_APROP_VEL_Y)?,
            self.num(sys::PIER_APROP_VEL_Z)?,
        ))
    }

    /// The unit vector of the line of sight.
    pub fn view_vector(&self) -> Result<PositionF64> {
        Ok((
            self.num(sys::PIER_APROP_VIEW_X)?,
            self.num(sys::PIER_APROP_VIEW_Y)?,
            self.num(sys::PIER_APROP_VIEW_Z)?,
        ))
    }

    /// `(pitch, yaw)`.
    pub fn rotation(&self) -> Result<(f64, f64)> {
        Ok((
            self.num(sys::PIER_APROP_ROT_PITCH)?,
            self.num(sys::PIER_APROP_ROT_YAW)?,
        ))
    }
}

impl std::fmt::Display for Entity {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "entity#{}", self.0)
    }
}

/// # Safety
/// `ctx` must be a valid `*mut Vec<ActorEntry>`.
unsafe extern "C" fn push_actor(ctx: *mut c_void, id: sys::PierActorId, type_name: sys::PierStr) {
    (*ctx.cast::<Vec<ActorEntry>>()).push(ActorEntry {
        id,
        type_name: r_owned(type_name),
    });
}

/// Decodes the engine hit kind; a missed ray has no usable position.
fn parse_ray_hit(actor: Entity, blocks: bool, text: &str) -> Result<RayHit> {
    let v = NbtValue::parse(text)?;
    match v.get_i32("type")? {
        // LL can leave a default Tile in a missed actor-only trace; no block was tested.
        0 if !blocks => Ok(RayHit::None),
        0 => {
            let block = v.get_block_pos("block")?;
            let name = match v.get("block_name") {
                Some(_) => v.get_str("block_name")?.to_owned(),
                // Older hosts return the hit cell but omit its name.
                None => {
                    crate::game::block::Block::at(actor.dimension()?, block.0, block.1, block.2)
                        .read()?
                        .name
                }
            };
            Ok(RayHit::Block {
                block,
                facing: v.get_i32("facing")?,
                name,
                pos: v.get_vec3("pos")?,
            })
        }
        1 => {
            let id = v.get_i64("entity")?;
            if id == 0 {
                return Err(Error("the ray hit an actor that no longer resolves".into()));
            }
            Ok(RayHit::Entity {
                id,
                pos: v.get_vec3("pos")?,
            })
        }
        2 | 3 => Ok(RayHit::None),
        other => Err(Error(format!("unknown ray hit type {other}"))),
    }
}

#[cfg(test)]
mod ray_tests {
    use super::*;

    #[test]
    fn block_hit_uses_the_engine_cell_at_the_face_boundary() {
        let hit = parse_ray_hit(
            Entity(1),
            true,
            r#"{type:0,block:[-1,2,3],facing:5,pos:[0d,2.5d,3.5d],block_name:"minecraft:stone"}"#,
        )
        .unwrap();
        assert_eq!(
            hit,
            RayHit::Block {
                block: (-1, 2, 3),
                facing: 5,
                name: "minecraft:stone".into(),
                pos: (0.0, 2.5, 3.5)
            }
        );
    }

    #[test]
    fn actor_miss_and_malformed_hits_are_distinct() {
        assert_eq!(
            parse_ray_hit(Entity(1), false, "{type:0}").unwrap(),
            RayHit::None
        );
        let decode = |s| parse_ray_hit(Entity(1), true, s);
        assert_eq!(
            decode("{type:1,entity:-9L,pos:[0d,1d,2d]}")
                .unwrap()
                .entity_id(),
            Some(-9)
        );
        for s in ["{type:2}", "{type:3}"] {
            assert!(decode(s).unwrap().is_none());
        }
        for s in [
            "{}",
            "{type:4}",
            "{type:0}",
            "{type:1,entity:0L}",
            "{type:1,entity:2L}",
        ] {
            assert!(decode(s).is_err());
        }
    }
}
