//! Actor actions: one typed slot per verb.
//!
//! They share one multiplexed slot, `actor_action`, and therefore share the same failure
//! modes: the actor is gone, an argument is invalid, or the host does not recognize the
//! action number.

use crate::game::entity::Entity;
use crate::rt::error::{Error, Result};
use crate::rt::ffi::{call_out_str, s};
use crate::sys;

impl Entity {
    // Actions

    /// Runs one verb slot on this actor; the output is what the slot wrote, empty for the verbs
    /// that write nothing.
    fn verb(
        &self,
        what: &str,
        f: impl FnOnce(sys::PierActorId, *mut core::ffi::c_void, sys::PierStrSink) -> bool,
    ) -> Result<String> {
        call_out_str(|ctx, sink| f(self.0, ctx, sink)).ok_or_else(|| {
            Error(format!(
                "{what} on actor {} failed: it is gone, or an argument is invalid",
                self.0
            ))
        })
    }

    /// A verb that answers `"1"` or `"0"`.
    fn flag(
        &self,
        what: &str,
        f: impl FnOnce(sys::PierActorId, *mut core::ffi::c_void, sys::PierStrSink) -> bool,
    ) -> Result<bool> {
        match self.verb(what, f)?.trim() {
            "1" => Ok(true),
            "0" => Ok(false),
            other => Err(Error(format!(
                "{what} should answer \"0\" or \"1\" and answered {other:?}"
            ))),
        }
    }

    /// Kills this entity.
    pub fn kill(&self) -> Result<()> {
        self.verb("actor_kill", |this, _, _| unsafe {
            crate::slot!(actor_kill)(this)
        })
        .map(|_| ())
    }
    /// Removes this entity without applying the kill action.
    pub fn despawn(&self) -> Result<()> {
        self.verb("actor_despawn", |this, _, _| unsafe {
            crate::slot!(actor_despawn)(this)
        })
        .map(|_| ())
    }
    /// Removes all status effects from this entity.
    pub fn clear_effects(&self) -> Result<()> {
        self.verb("actor_clear_effects", |this, _, _| unsafe {
            crate::slot!(actor_clear_effects)(this)
        })
        .map(|_| ())
    }
    /// Stops this entity from burning.
    pub fn stop_fire(&self) -> Result<()> {
        self.verb("actor_stop_fire", |this, _, _| unsafe {
            crate::slot!(actor_stop_fire)(this)
        })
        .map(|_| ())
    }
    /// Dismounts every passenger riding this entity.
    pub fn remove_all_passengers(&self) -> Result<()> {
        self.verb("actor_remove_all_passengers", |this, _, _| unsafe {
            crate::slot!(actor_remove_all_passengers)(this)
        })
        .map(|_| ())
    }

    /// Restores the specified amount of health.
    pub fn heal(&self, amount: f64) -> Result<()> {
        self.verb("actor_heal", |this, _, _| unsafe {
            crate::slot!(actor_heal)(this, (amount) as i32)
        })
        .map(|_| ())
    }
    /// Applies the specified amount of ordinary damage.
    pub fn hurt(&self, amount: f64) -> Result<()> {
        self.verb("actor_hurt", |this, _, _| unsafe {
            crate::slot!(actor_hurt)(this, (amount) as f32)
        })
        .map(|_| ())
    }
    /// Applies fire damage without setting a burn duration.
    pub fn burn(&self, damage: f64) -> Result<()> {
        self.verb("actor_burn", |this, _, _| unsafe {
            crate::slot!(actor_burn)(this, (damage) as i32)
        })
        .map(|_| ())
    }
    /// Sets how long this entity burns, in seconds.
    pub fn set_on_fire(&self, seconds: i32) -> Result<()> {
        self.verb("actor_set_on_fire", |this, _, _| unsafe {
            crate::slot!(actor_set_on_fire)(this, seconds)
        })
        .map(|_| ())
    }

    /// Teleports elsewhere within the same dimension.
    pub fn teleport(&self, x: f64, y: f64, z: f64) -> Result<()> {
        let dim = self.dimension()?;
        self.teleport_to(dim, x, y, z)
    }

    /// Teleports into a given dimension. A custom dimension, with an id of 3 or above, goes
    /// through here too. A cross-dimension move can be asynchronous; `Ok` acknowledges
    /// submission. Re-resolve the actor and read its actual dimension and position to confirm arrival.
    pub fn teleport_to(&self, dim: i32, x: f64, y: f64, z: f64) -> Result<()> {
        self.verb("actor_teleport", |this, _, _| unsafe {
            crate::slot!(actor_teleport)(this, dim, x, y, z)
        })
        .map(|_| ())
    }

    /// Puts a projectile to rest in the block its `StuckToBlockPos` names, the way an arrow or a
    /// trident rests that has hit it. `pos` is where it rests and `hit` the point it struck, both
    /// in world coordinates within that block.
    ///
    /// One spawned from a saved one is pushed out of its block and falls. Call this in the same
    /// tick as [`World::spawn_entity_nbt`](crate::World::spawn_entity_nbt) and it stays. Nothing
    /// of the hit happens again.
    ///
    /// # Errors
    /// The actor is not a projectile or is moving, a point lies outside the block, or the block
    /// is air or not loaded.
    pub fn rest_in_block(&self, pos: (f64, f64, f64), hit: (f64, f64, f64)) -> Result<()> {
        self.verb("actor_rest_in_block", |this, _, _| unsafe {
            crate::slot!(actor_rest_in_block)(this, pos.0, pos.1, pos.2, hit.0, hit.1, hit.2)
        })
        .map(|_| ())
    }

    /// Sets the entity rotation using pitch and yaw angles.
    pub fn set_rotation(&self, pitch: f64, yaw: f64) -> Result<()> {
        self.verb("actor_set_rotation", |this, _, _| unsafe {
            crate::slot!(actor_set_rotation)(this, pitch, yaw)
        })
        .map(|_| ())
    }

    /// The tags the entity carries, the ones `/tag` lists.
    pub fn tags(&self) -> Result<Vec<String>> {
        let text = self.tags_json()?;
        serde_json::from_str(&text).map_err(|e| {
            crate::Error(format!(
                "the tags of entity {} could not be read: {e}",
                self.id()
            ))
        })
    }

    /// The id of the entity's owner, or -1 when it has none.
    pub fn owner_id(&self) -> Result<i64> {
        let text = self.owner_id_text()?;
        text.trim().parse::<i64>().map_err(|_| {
            crate::Error(format!(
                "the owner of entity {} could not be read",
                self.id()
            ))
        })
    }

    /// Sets whether this entity is sitting.
    pub fn set_sitting(&self, sitting: bool) -> Result<()> {
        self.verb("actor_set_sitting", |this, _, _| unsafe {
            crate::slot!(actor_set_sitting)(this, sitting)
        })
        .map(|_| ())
    }

    /// Mounts this entity on `vehicle`; `force` mounts it where the vehicle has no free seat.
    pub fn start_riding(&self, vehicle: &Entity, force: bool) -> Result<()> {
        self.verb("actor_start_riding", |this, _, _| unsafe {
            crate::slot!(actor_start_riding)(this, vehicle.id(), force)
        })
        .map(|_| ())
    }

    /// The current, minimum, maximum and default value of one attribute, by a name such as
    /// `"minecraft:health"` or `"minecraft:movement"`.
    pub fn attribute_info(&self, name: &str) -> Result<crate::data::types::AttributeValue> {
        let text = self.verb("actor_attribute_info", |this, ctx, sink| unsafe {
            crate::slot!(actor_attribute_info)(this, s(name), ctx, sink)
        })?;
        let v: serde_json::Value = serde_json::from_str(&text).map_err(|e| {
            crate::Error(format!(
                "attribute {name} of entity {} could not be read: {e}",
                self.id()
            ))
        })?;
        let num = |key: &str| {
            v.get(key)
                .and_then(serde_json::Value::as_f64)
                .ok_or_else(|| {
                    crate::Error(format!(
                        "attribute {name} of entity {} has no {key}",
                        self.id()
                    ))
                })
        };
        Ok(crate::data::types::AttributeValue {
            current: num("current")?,
            min: num("min")?,
            max: num("max")?,
            default: num("default")?,
        })
    }

    /// Sets the current value of a named attribute, such as `minecraft:health`.
    pub fn set_attribute(&self, name: &str, value: f32) -> Result<()> {
        self.verb("actor_attribute_set", |this, _, _| unsafe {
            crate::slot!(actor_attribute_set)(this, s(name), (f64::from(value)) as f32)
        })
        .map(|_| ())
    }

    /// Sets the maximum value of a named attribute.
    pub fn set_attribute_max(&self, name: &str, value: f32) -> Result<()> {
        self.verb("actor_attribute_set_max", |this, _, _| unsafe {
            crate::slot!(actor_attribute_set_max)(this, s(name), (f64::from(value)) as f32)
        })
        .map(|_| ())
    }

    /// Sets the default value of a named attribute.
    pub fn set_attribute_default(&self, name: &str, value: f32) -> Result<()> {
        self.verb("actor_attribute_set_default", |this, _, _| unsafe {
            crate::slot!(actor_attribute_set_default)(this, s(name), (f64::from(value)) as f32)
        })
        .map(|_| ())
    }

    /// The names of the attributes the entity has, of the ones the attribute calls can name.
    pub fn attribute_names(&self) -> Result<Vec<String>> {
        let text = self.verb("actor_attribute_list", |this, ctx, sink| unsafe {
            crate::slot!(actor_attribute_list)(this, ctx, sink)
        })?;
        serde_json::from_str(&text).map_err(|e| {
            crate::Error(format!(
                "the attributes of entity {} could not be listed: {e}",
                self.id()
            ))
        })
    }
    /// Replaces the entity velocity with the supplied `(x, y, z)` components.
    pub fn set_velocity(&self, x: f64, y: f64, z: f64) -> Result<()> {
        self.verb("actor_set_velocity", |this, _, _| unsafe {
            crate::slot!(actor_set_velocity)(this, (x) as f32, (y) as f32, (z) as f32)
        })
        .map(|_| ())
    }
    /// Adds an impulse with the supplied `(x, y, z)` components.
    pub fn apply_impulse(&self, x: f64, y: f64, z: f64) -> Result<()> {
        self.verb("actor_apply_impulse", |this, _, _| unsafe {
            crate::slot!(actor_apply_impulse)(this, (x) as f32, (y) as f32, (z) as f32)
        })
        .map(|_| ())
    }

    /// Sets the text displayed above the entity.
    pub fn set_name_tag(&self, name: &str) -> Result<()> {
        self.verb("actor_set_name_tag", |this, _, _| unsafe {
            crate::slot!(actor_set_name_tag)(this, s(name))
        })
        .map(|_| ())
    }
    /// Shows or hides the name tag above the entity.
    pub fn set_name_tag_visible(&self, on: bool) -> Result<()> {
        self.verb("actor_set_name_tag_visible", |this, _, _| unsafe {
            crate::slot!(actor_set_name_tag_visible)(this, on)
        })
        .map(|_| ())
    }
    /// Sets the line below the name tag. Returns an error if the entity has no score field.
    pub fn set_score_tag(&self, text: &str) -> Result<()> {
        self.verb("actor_set_score_tag", |this, _, _| unsafe {
            crate::slot!(actor_set_score_tag)(this, s(text))
        })
        .map(|_| ())
    }

    /// Adds a tag and reports whether the tag set changed.
    pub fn add_tag(&self, tag: &str) -> Result<bool> {
        self.flag("actor_add_tag", |this, ctx, sink| unsafe {
            crate::slot!(actor_add_tag)(this, s(tag), ctx, sink)
        })
    }
    /// Removes a tag and reports whether the tag set changed.
    pub fn remove_tag(&self, tag: &str) -> Result<bool> {
        self.flag("actor_remove_tag", |this, ctx, sink| unsafe {
            crate::slot!(actor_remove_tag)(this, s(tag), ctx, sink)
        })
    }
    /// Returns whether the entity currently has the given tag.
    pub fn has_tag(&self, tag: &str) -> Result<bool> {
        self.flag("actor_has_tag", |this, ctx, sink| unsafe {
            crate::slot!(actor_has_tag)(this, s(tag), ctx, sink)
        })
    }

    /// Adds one status effect.
    pub fn add_effect(
        &self,
        effect: &str,
        ticks: i32,
        amplifier: i32,
        visible: bool,
    ) -> Result<()> {
        self.verb("actor_add_effect", |this, _, _| unsafe {
            crate::slot!(actor_add_effect)(this, s(effect), ticks, amplifier, visible)
        })
        .map(|_| ())
    }

    /// Removes the named status effect from the entity.
    pub fn remove_effect(&self, effect: &str) -> Result<()> {
        self.verb("actor_remove_effect", |this, _, _| unsafe {
            crate::slot!(actor_remove_effect)(this, s(effect))
        })
        .map(|_| ())
    }

    /// Reads the current value of one attribute, named as `minecraft:health` is.
    pub fn attribute(&self, name: &str) -> Result<f64> {
        let out = self.verb("actor_attribute_get", |this, ctx, sink| unsafe {
            crate::slot!(actor_attribute_get)(this, s(name), ctx, sink)
        })?;
        out.trim().parse::<f64>().map_err(|e| {
            Error(format!(
                "the value {out:?} of attribute {name} does not parse as a number: {e}"
            ))
        })
    }

    /// Sets the entity variant value used by its type.
    pub fn set_variant(&self, v: i32) -> Result<()> {
        self.verb("actor_set_variant", |this, _, _| unsafe {
            crate::slot!(actor_set_variant)(this, v as f64)
        })
        .map(|_| ())
    }
    /// Sets the entity mark-variant value used by its type.
    pub fn set_mark_variant(&self, v: i32) -> Result<()> {
        self.verb("actor_set_mark_variant", |this, _, _| unsafe {
            crate::slot!(actor_set_mark_variant)(this, v as f64)
        })
        .map(|_| ())
    }
    /// Marks the entity as persistent so it is not removed by normal despawn rules.
    pub fn set_persistent(&self) -> Result<()> {
        self.verb("actor_set_persistent", |this, _, _| unsafe {
            crate::slot!(actor_set_persistent)(this)
        })
        .map(|_| ())
    }
    /// Sets whether the entity is invisible.
    pub fn set_invisible(&self, on: bool) -> Result<()> {
        self.verb("actor_set_invisible", |this, _, _| unsafe {
            crate::slot!(actor_set_invisible)(this, on)
        })
        .map(|_| ())
    }
    /// Sets whether the entity is sneaking.
    pub fn set_sneaking(&self, on: bool) -> Result<()> {
        self.verb("actor_set_sneaking", |this, _, _| unsafe {
            crate::slot!(actor_set_sneaking)(this, on)
        })
        .map(|_| ())
    }
    /// Sets the numeric skin identifier in the entity metadata.
    pub fn set_skin_id(&self, id: i32) -> Result<()> {
        self.verb("actor_set_skin_id", |this, _, _| unsafe {
            crate::slot!(actor_set_skin_id)(this, id)
        })
        .map(|_| ())
    }
    /// Sets the entity strength value used by its type.
    pub fn set_strength(&self, v: i32) -> Result<()> {
        self.verb("actor_set_strength", |this, _, _| unsafe {
            crate::slot!(actor_set_strength)(this, v)
        })
        .map(|_| ())
    }
    /// Sets this entity's current target.
    pub fn set_target(&self, target: Entity) -> Result<()> {
        self.verb("actor_set_target", |this, _, _| unsafe {
            crate::slot!(actor_set_target)(this, target.0 as sys::PierActorId)
        })
        .map(|_| ())
    }
    /// Sets the owning entity.
    pub fn set_owner(&self, owner: Entity) -> Result<()> {
        self.verb("actor_set_owner", |this, _, _| unsafe {
            crate::slot!(actor_set_owner)(this, owner.0 as sys::PierActorId)
        })
        .map(|_| ())
    }
    /// Sets the entity holding this entity's leash.
    pub fn set_leash_holder(&self, holder: Entity) -> Result<()> {
        self.verb("actor_set_leash_holder", |this, _, _| unsafe {
            crate::slot!(actor_set_leash_holder)(this, holder.0 as sys::PierActorId)
        })
        .map(|_| ())
    }
    /// Runs a named entity event defined by the entity type.
    pub fn execute_event(&self, event: &str) -> Result<()> {
        self.verb("actor_execute_event", |this, _, _| unsafe {
            crate::slot!(actor_execute_event)(this, s(event))
        })
        .map(|_| ())
    }
}
