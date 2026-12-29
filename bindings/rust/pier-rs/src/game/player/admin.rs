//! Kicking, changing the game mode, teleporting, ability bits, permissions and running a
//! command as the player.
//!
//! What they share is changing the player's own state, and almost all of them need server
//! permission.

use crate::data::types::{Ability, AbilityValue, GameMode, InputGroup, PlayerPermission};
use crate::game::entity::Entity;
use crate::game::item::ItemStack;
use crate::game::player::Player;
use crate::rt::error::{Error, Result};
use crate::rt::ffi::{call_out_str, cmd_sink, s, CmdOut};
use crate::sys;

impl Player {
    /// Sends the client a simulation time multiplier. Send 1.0 to restore normal time.
    /// Flight speed is a separate floating-point player ability.
    pub fn send_time_scale(&self, scale: f32) -> Result<()> {
        let send = crate::slot!(player_send_time_scale);
        if unsafe { send(self.sel.raw(), scale) } {
            Ok(())
        } else {
            Err(Error("invalid scale or player unavailable".into()))
        }
    }

    // Administration

    /// Disconnects the player with the supplied reason.
    pub fn disconnect(&self, reason: &str) -> Result<()> {
        let f = crate::slot!(player_disconnect);
        let ok = unsafe { f(self.sel.raw(), s(reason)) };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "player {} is offline and cannot be kicked",
                self.sel
            )))
        }
    }

    /// Runs `cmd` with this player's permissions and returns the command output. Server thread only.
    ///
    /// `@s` selects the player and relative coordinates use the player's position. One leading
    /// slash is accepted. LeviLamina executes this call directly through its command registrar.
    /// The `ExecutingCommandEvent` and `ExecutedCommandEvent` listeners observe player input
    /// through the server command dispatcher. They do not receive calls to this method.
    ///
    /// Returns an error if the host lacks the operation, the player or level is unavailable,
    /// or the command fails. Command failures include the output returned by the engine.
    pub fn execute_command(&self, cmd: &str) -> Result<String> {
        let f = crate::slot!(player_execute_command);
        let mut out = CmdOut {
            success: false,
            text: String::new(),
        };
        let ok = unsafe {
            f(
                self.sel.raw(),
                s(cmd),
                (&mut out as *mut CmdOut).cast(),
                cmd_sink,
            )
        };
        if !ok {
            return Err(Error(format!(
                "command `{cmd}` was not run: player {} is offline or the level is not ready",
                self.sel
            )));
        }
        if !out.success {
            return Err(Error(format!(
                "command `{cmd}` failed for player {}: {}",
                self.sel, out.text
            )));
        }
        Ok(out.text)
    }

    /// Locks or frees one group of the player's own inputs, as `/inputpermission` does.
    ///
    /// The server keeps the lock and tells the client. An input that two locked groups share,
    /// such as jumping in [`InputGroup::Jump`] and [`InputGroup::Movement`], stays locked until
    /// both are free.
    pub fn set_input_lock(&self, input: InputGroup, locked: bool) -> Result<()> {
        let f = crate::slot!(player_set_input_lock);
        if unsafe { f(self.sel.raw(), input.as_i32(), locked) } {
            Ok(())
        } else {
            Err(Error(format!(
                "the {input:?} input of player {} could not be {}: they are offline",
                self.sel,
                if locked { "locked" } else { "freed" }
            )))
        }
    }

    /// Whether this group of inputs is locked for the player.
    pub fn is_input_locked(&self, input: InputGroup) -> Result<bool> {
        let locked = self.num(sys::PIER_PPROP_INPUT_LOCKS)? as u32;
        Ok(locked & (1 << input.as_i32()) != 0)
    }

    /// Sets the player game mode.
    pub fn set_gamemode(&self, mode: GameMode) -> Result<()> {
        let f = crate::slot!(player_set_gamemode);
        let ok = unsafe { f(self.sel.raw(), mode.as_i32()) };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "the game mode of player {} could not be set: they are offline",
                self.sel
            )))
        }
    }

    /// Teleports. A custom dimension, with an id of 3 or above, goes through here too, and
    /// when the dimension bridge cannot build a matching instance the host fails rather than
    /// dropping the person into a mismatched dimension.
    pub fn teleport(&self, dim: i32, x: f64, y: f64, z: f64) -> Result<()> {
        let f = crate::slot!(player_teleport);
        let ok = unsafe { f(self.sel.raw(), dim, x, y, z) };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "player {} could not be teleported: they are offline, or dimension {dim} is unavailable",
                self.sel
            )))
        }
    }

    /// Runs one verb slot on this player; the output is what the slot wrote, empty for the
    /// verbs that write nothing.
    pub(super) fn verb(
        &self,
        what: &str,
        f: impl FnOnce(sys::PierPlayerSel, *mut core::ffi::c_void, sys::PierStrSink) -> bool,
    ) -> Result<String> {
        call_out_str(|ctx, sink| f(self.sel.raw(), ctx, sink)).ok_or_else(|| {
            Error(format!(
                "{what} on player {} failed: they are offline, or an argument is invalid",
                self.sel
            ))
        })
    }

    /// Sets one ability bit.
    ///
    /// Passing a boolean ability where a floating-point one belongs raises no error and is
    /// simply written under the other interpretation, so [`Ability::is_float`] stops it first.
    pub fn set_ability<V: AbilityValue>(&self, ability: Ability, value: V) -> Result<()> {
        if ability.is_float() == V::IS_BOOL {
            return Err(Error(format!(
                "the ability bit {ability:?} wants a {} value and was given a {} value",
                if ability.is_float() {
                    "floating-point"
                } else {
                    "boolean"
                },
                if V::IS_BOOL { "boolean" } else { "numeric" }
            )));
        }
        self.set_ability_raw(ability.as_i32(), value.as_f64())
    }

    /// Sets an ability bit by index, for when the host is newer than this layer and has extra
    /// bits.
    pub fn set_ability_raw(&self, index: i32, value: f64) -> Result<()> {
        self.verb("player_set_ability", |this, _, _| unsafe {
            crate::slot!(player_set_ability)(this, index, value)
        })
        .map(|_| ())
    }

    /// Returns whether the player is currently permitted to use the given ability.
    pub fn can_use_ability(&self, ability: Ability) -> Result<bool> {
        let out = self.verb("player_can_use_ability", |this, ctx, sink| unsafe {
            crate::slot!(player_can_use_ability)(this, ability.as_i32(), ctx, sink)
        })?;
        match out.trim() {
            "1" => Ok(true),
            "0" => Ok(false),
            other => Err(Error(format!(
                "an ability bit query should answer \"0\" or \"1\" and answered {other:?}"
            ))),
        }
    }

    /// Sets the player permission level.
    pub fn set_permission_level(&self, level: PlayerPermission) -> Result<()> {
        self.verb("player_set_permission_level", |this, _, _| unsafe {
            crate::slot!(player_set_permission_level)(this, level.as_i32())
        })
        .map(|_| ())
    }

    /// Wakes a sleeping player; an `Err` when the player is not asleep.
    pub fn stop_sleeping(&self, forceful: bool) -> Result<()> {
        self.verb("player_stop_sleeping", |this, _, _| unsafe {
            crate::slot!(player_stop_sleeping)(this, forceful)
        })
        .map(|_| ())
    }

    /// Adds food exhaustion, which the engine turns into lost saturation and hunger.
    pub fn cause_exhaustion(&self, amount: f32) -> Result<()> {
        self.verb("player_cause_exhaustion", |this, _, _| unsafe {
            crate::slot!(player_cause_exhaustion)(this, f64::from(amount))
        })
        .map(|_| ())
    }

    /// Feeds the player the food value of an item, given as item SNBT.
    pub fn eat(&self, item_snbt: &str) -> Result<()> {
        self.verb("player_eat", |this, _, _| unsafe {
            crate::slot!(player_eat)(this, s(item_snbt))
        })
        .map(|_| ())
    }

    /// Selects a hotbar slot by its zero-based index.
    pub fn set_selected_slot(&self, slot: i32) -> Result<()> {
        self.verb("player_set_selected_slot", |this, _, _| unsafe {
            crate::slot!(player_set_selected_slot)(this, slot)
        })
        .map(|_| ())
    }
    /// Gives the player a copy of the item snapshot.
    pub fn give_item(&self, item: &ItemStack) -> Result<()> {
        self.verb("player_give_item", |this, _, _| unsafe {
            crate::slot!(player_give_item)(this, s(item.snbt()))
        })
        .map(|_| ())
    }
    /// Sets the player respawn point in the specified dimension.
    pub fn set_spawn_point(&self, dim: i32, x: i32, y: i32, z: i32) -> Result<()> {
        self.verb("player_set_spawn_point", |this, _, _| unsafe {
            crate::slot!(player_set_spawn_point)(this, dim, x, y, z)
        })
        .map(|_| ())
    }
    /// Removes a personal respawn point so normal world spawn selection applies.
    pub fn clear_spawn_point(&self) -> Result<()> {
        self.verb("player_clear_spawn_point", |this, _, _| unsafe {
            crate::slot!(player_clear_spawn_point)(this)
        })
        .map(|_| ())
    }
    /// Restores an exact personal bed, anchor, or command spawn from [`Self::personal_spawn_pos`].
    pub fn set_personal_spawn_pos(&self, spawn_snbt: &str) -> Result<()> {
        self.verb("player_set_personal_spawn", |this, _, _| unsafe {
            crate::slot!(player_set_personal_spawn)(this, s(spawn_snbt))
        })
        .map(|_| ())
    }
    /// Checks that temporary UI slots are empty and no external container is open.
    /// Does not close a container, discard a cursor item, or modify any slot.
    pub fn inventory_quiescent(&self) -> Result<()> {
        self.verb("player_inventory_quiescent", |this, _, _| unsafe {
            crate::slot!(player_inventory_quiescent)(this)
        })
        .map(|_| ())
    }
    /// Checks whether this host provides the player-state checkpoint operations.
    pub fn supports_state_checkpoints() -> bool {
        // The checkpoint slots save through the server's player storage, which a client host
        // does not have; there they are the stubs that answer false.
        !crate::rt::runtime::rt().api.is_client_host()
    }
    /// Checks that the engine is no longer suspending this player's saves for a transfer.
    pub fn checkpoint_stable(&self) -> Result<()> {
        self.verb("player_checkpoint_stable", |this, _, _| unsafe {
            crate::slot!(player_checkpoint_stable)(this)
        })
        .map(|_| ())
    }
    /// Checks that the server can checkpoint this authenticated player without mutating the saved record.
    pub fn checkpoint_ready(&self) -> Result<()> {
        self.verb("player_checkpoint_ready", |this, _, _| unsafe {
            crate::slot!(player_checkpoint_ready)(this)
        })
        .map(|_| ())
    }
    /// Persists this player and verifies an existing actor tag in the saved player record.
    /// Server thread only. A refusal leaves the caller responsible for any pending write.
    pub fn checkpoint(&self, marker: &str) -> Result<()> {
        self.verb("player_checkpoint", |this, _, _| unsafe {
            crate::slot!(player_checkpoint)(this, s(marker))
        })
        .map(|_| ())
    }
    /// Adds the specified amount of experience points.
    pub fn add_experience(&self, xp: i32) -> Result<()> {
        self.verb("player_add_experience", |this, _, _| unsafe {
            crate::slot!(player_add_experience)(this, xp)
        })
        .map(|_| ())
    }
    /// Adds the specified number of experience levels.
    pub fn add_levels(&self, levels: i32) -> Result<()> {
        self.verb("player_add_levels", |this, _, _| unsafe {
            crate::slot!(player_add_levels)(this, levels)
        })
        .map(|_| ())
    }
    /// Sets the chunk-view radius requested for this player.
    pub fn set_chunk_radius(&self, radius: i32) -> Result<()> {
        self.verb("player_set_chunk_radius", |this, _, _| unsafe {
            crate::slot!(player_set_chunk_radius)(this, radius)
        })
        .map(|_| ())
    }
    /// Sets the seed used for this player's enchantment offers.
    pub fn set_enchantment_seed(&self, seed: i32) -> Result<()> {
        self.verb("player_set_enchantment_seed", |this, _, _| unsafe {
            crate::slot!(player_set_enchantment_seed)(this, seed)
        })
        .map(|_| ())
    }
    /// Plays the emote identified by its animation piece ID.
    pub fn play_emote(&self, piece_id: &str) -> Result<()> {
        self.verb("player_play_emote", |this, _, _| unsafe {
            crate::slot!(player_play_emote)(this, s(piece_id))
        })
        .map(|_| ())
    }
    /// Requests that the client receive its visible chunks again.
    pub fn resend_all_chunks(&self) -> Result<()> {
        self.verb("player_resend_all_chunks", |this, _, _| unsafe {
            crate::slot!(player_resend_all_chunks)(this)
        })
        .map(|_| ())
    }
    /// Opens the player inventory on the client.
    pub fn open_inventory(&self) -> Result<()> {
        self.verb("player_open_inventory", |this, _, _| unsafe {
            crate::slot!(player_open_inventory)(this)
        })
        .map(|_| ())
    }
    /// Mounts the player on the specified vehicle entity.
    pub fn start_riding(&self, vehicle: Entity) -> Result<()> {
        self.verb("player_start_riding", |this, _, _| unsafe {
            crate::slot!(player_start_riding)(this, vehicle.id() as sys::PierActorId)
        })
        .map(|_| ())
    }
    /// Dismounts the player from the current vehicle.
    pub fn stop_riding(&self) -> Result<()> {
        self.verb("player_stop_riding", |this, _, _| unsafe {
            crate::slot!(player_stop_riding)(this)
        })
        .map(|_| ())
    }
    /// Makes the player attack the target entity.
    pub fn attack(&self, target: Entity) -> Result<()> {
        self.verb("player_attack", |this, _, _| unsafe {
            crate::slot!(player_attack)(this, target.id() as sys::PierActorId)
        })
        .map(|_| ())
    }
    /// Makes the player interact with the target entity.
    pub fn interact(&self, target: Entity) -> Result<()> {
        self.verb("player_interact", |this, _, _| unsafe {
            crate::slot!(player_interact)(this, target.id() as sys::PierActorId)
        })
        .map(|_| ())
    }
    /// Drops the item snapshot, optionally using the engine's randomized drop behavior.
    pub fn drop_item(&self, item: &ItemStack, random: bool) -> Result<()> {
        self.verb("player_drop", |this, _, _| unsafe {
            crate::slot!(player_drop)(this, s(item.snbt()), random)
        })
        .map(|_| ())
    }

    /// A per-player sidebar. `lines` runs from top to bottom.
    pub fn set_sidebar(&self, objective: &str, title: &str, lines: &[String]) -> Result<()> {
        // The host takes the newline-separated form "objective\ntitle\nline...".
        let mut payload = String::with_capacity(objective.len() + title.len() + 16);
        payload.push_str(objective);
        payload.push('\n');
        payload.push_str(title);
        for l in lines {
            payload.push('\n');
            payload.push_str(l);
        }
        self.verb("player_sidebar_set", |this, _, _| unsafe {
            crate::slot!(player_sidebar_set)(this, s(&payload))
        })
        .map(|_| ())
    }

    /// Clears this player's sidebar for the named objective.
    pub fn clear_sidebar(&self, objective: &str) -> Result<()> {
        self.verb("player_sidebar_clear", |this, _, _| unsafe {
            crate::slot!(player_sidebar_clear)(this, s(objective))
        })
        .map(|_| ())
    }
}
