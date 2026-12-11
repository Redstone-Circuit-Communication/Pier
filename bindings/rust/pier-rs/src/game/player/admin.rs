//! Kicking, changing the game mode, teleporting, ability bits, permissions and running a
//! command as the player.
//!
//! What they share is changing the player's own state, and almost all of them need server
//! permission.

use crate::data::types::{Ability, AbilityValue, GameMode, PlayerPermission};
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
        let send = crate::require_slot!(player_send_time_scale, "sending simulation speed");
        if unsafe { send(self.sel.raw(), scale) } {
            Ok(())
        } else {
            Err(Error("invalid scale or player unavailable".into()))
        }
    }

    // Administration

    /// Disconnects the player with the supplied reason.
    pub fn disconnect(&self, reason: &str) -> Result<()> {
        let f = crate::require_slot!(player_disconnect, "kicking a player");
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
        let f = crate::require_slot!(player_execute_command, "running a command as a player");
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

    /// Sets the player game mode.
    pub fn set_gamemode(&self, mode: GameMode) -> Result<()> {
        let f = crate::require_slot!(player_set_gamemode, "setting the game mode of a player");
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
        let f = crate::require_slot!(player_teleport, "teleporting a player");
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

    /// Runs a `PIER_PACT_*` action and returns its output.
    pub fn act(&self, action: i32, sarg: &str, a: f64, b: f64, c: f64) -> Result<String> {
        let f = crate::require_slot!(player_action, "running a player action");
        call_out_str(|ctx, sink| unsafe { f(self.sel.raw(), action, s(sarg), a, b, c, ctx, sink) })
            .ok_or_else(|| {
                Error(format!(
                    "action {action} on player {} failed: they are offline, an argument is invalid, or the host does not recognize the action number",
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
        self.act(sys::PIER_PACT_SET_ABILITY, "", index as f64, value, 0.0)
            .map(|_| ())
    }

    /// Returns whether the player is currently permitted to use the given ability.
    pub fn can_use_ability(&self, ability: Ability) -> Result<bool> {
        let out = self.act(
            sys::PIER_PACT_CAN_USE_ABILITY,
            "",
            ability.as_i32() as f64,
            0.0,
            0.0,
        )?;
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
        self.act(
            sys::PIER_PACT_SET_PERMISSION_LEVEL,
            "",
            level.as_i32() as f64,
            0.0,
            0.0,
        )
        .map(|_| ())
    }

    /// Wakes a sleeping player; an `Err` when the player is not asleep.
    pub fn stop_sleeping(&self, forceful: bool) -> Result<()> {
        let a = if forceful { 1.0 } else { 0.0 };
        self.act(sys::PIER_PACT_STOP_SLEEPING, "", a, 0.0, 0.0)
            .map(|_| ())
    }

    /// Adds food exhaustion, which the engine turns into lost saturation and hunger.
    pub fn cause_exhaustion(&self, amount: f32) -> Result<()> {
        self.act(
            sys::PIER_PACT_CAUSE_EXHAUSTION,
            "",
            f64::from(amount),
            0.0,
            0.0,
        )
        .map(|_| ())
    }

    /// Feeds the player the food value of an item, given as item SNBT.
    pub fn eat(&self, item_snbt: &str) -> Result<()> {
        self.act(sys::PIER_PACT_EAT, item_snbt, 0.0, 0.0, 0.0)
            .map(|_| ())
    }

    /// Selects a hotbar slot by its zero-based index.
    pub fn set_selected_slot(&self, slot: i32) -> Result<()> {
        self.act(sys::PIER_PACT_SET_SELECTED_SLOT, "", slot as f64, 0.0, 0.0)
            .map(|_| ())
    }
    /// Gives the player a copy of the item snapshot.
    pub fn give_item(&self, item: &ItemStack) -> Result<()> {
        self.act(sys::PIER_PACT_GIVE_ITEM, item.snbt(), 0.0, 0.0, 0.0)
            .map(|_| ())
    }
    /// Sets the player respawn point in the specified dimension.
    pub fn set_spawn_point(&self, dim: i32, x: i32, y: i32, z: i32) -> Result<()> {
        self.act(
            sys::PIER_PACT_SET_SPAWN_POINT,
            &dim.to_string(),
            x as f64,
            y as f64,
            z as f64,
        )
        .map(|_| ())
    }
    /// Removes a personal respawn point so normal world spawn selection applies.
    pub fn clear_spawn_point(&self) -> Result<()> {
        self.act(sys::PIER_PACT_CLEAR_SPAWN_POINT, "", 0.0, 0.0, 0.0)
            .map(|_| ())
    }
    /// Restores an exact personal bed, anchor, or command spawn from [`Self::personal_spawn_pos`].
    pub fn set_personal_spawn_pos(&self, spawn_snbt: &str) -> Result<()> {
        self.act(sys::PIER_PACT_SET_PERSONAL_SPAWN, spawn_snbt, 0.0, 0.0, 0.0)
            .map(|_| ())
    }
    /// Checks that temporary UI slots are empty and no external container is open.
    /// Does not close a container, discard a cursor item, or modify any slot.
    pub fn inventory_quiescent(&self) -> Result<()> {
        self.act(sys::PIER_PACT_INVENTORY_QUIESCENT, "", 0.0, 0.0, 0.0)
            .map(|_| ())
    }
    /// Checks whether this host provides the player-state checkpoint operations.
    pub fn supports_state_checkpoints() -> bool {
        Self::by_uuid("").act(sys::PIER_PACT_CHECKPOINT_READY, "probe", 0.0, 0.0, 0.0).is_ok()
    }
    /// Checks that the engine is no longer suspending this player's saves for a transfer.
    pub fn checkpoint_stable(&self) -> Result<()> {
        self.act(sys::PIER_PACT_CHECKPOINT_STABLE, "", 0.0, 0.0, 0.0).map(|_| ())
    }
    /// Checks that the server can checkpoint this authenticated player without mutating the saved record.
    pub fn checkpoint_ready(&self) -> Result<()> {
        self.act(sys::PIER_PACT_CHECKPOINT_READY, "", 0.0, 0.0, 0.0)
            .map(|_| ())
    }
    /// Persists this player and verifies an existing actor tag in the saved player record.
    /// Server thread only. A refusal leaves the caller responsible for any pending write.
    pub fn checkpoint(&self, marker: &str) -> Result<()> {
        self.act(sys::PIER_PACT_CHECKPOINT, marker, 0.0, 0.0, 0.0)
            .map(|_| ())
    }
    /// Adds the specified amount of experience points.
    pub fn add_experience(&self, xp: i32) -> Result<()> {
        self.act(sys::PIER_PACT_ADD_EXPERIENCE, "", xp as f64, 0.0, 0.0)
            .map(|_| ())
    }
    /// Adds the specified number of experience levels.
    pub fn add_levels(&self, levels: i32) -> Result<()> {
        self.act(sys::PIER_PACT_ADD_LEVELS, "", levels as f64, 0.0, 0.0)
            .map(|_| ())
    }
    /// Sets the chunk-view radius requested for this player.
    pub fn set_chunk_radius(&self, radius: i32) -> Result<()> {
        self.act(sys::PIER_PACT_SET_CHUNK_RADIUS, "", radius as f64, 0.0, 0.0)
            .map(|_| ())
    }
    /// Sets the seed used for this player's enchantment offers.
    pub fn set_enchantment_seed(&self, seed: i32) -> Result<()> {
        self.act(
            sys::PIER_PACT_SET_ENCHANTMENT_SEED,
            "",
            seed as f64,
            0.0,
            0.0,
        )
        .map(|_| ())
    }
    /// Plays the emote identified by its animation piece ID.
    pub fn play_emote(&self, piece_id: &str) -> Result<()> {
        self.act(sys::PIER_PACT_PLAY_EMOTE, piece_id, 0.0, 0.0, 0.0)
            .map(|_| ())
    }
    /// Requests that the client receive its visible chunks again.
    pub fn resend_all_chunks(&self) -> Result<()> {
        self.act(sys::PIER_PACT_RESEND_ALL_CHUNKS, "", 0.0, 0.0, 0.0)
            .map(|_| ())
    }
    /// Opens the player inventory on the client.
    pub fn open_inventory(&self) -> Result<()> {
        self.act(sys::PIER_PACT_OPEN_INVENTORY, "", 0.0, 0.0, 0.0)
            .map(|_| ())
    }
    /// Mounts the player on the specified vehicle entity.
    pub fn start_riding(&self, vehicle: Entity) -> Result<()> {
        self.act(
            sys::PIER_PACT_START_RIDING,
            "",
            vehicle.id() as f64,
            0.0,
            0.0,
        )
        .map(|_| ())
    }
    /// Dismounts the player from the current vehicle.
    pub fn stop_riding(&self) -> Result<()> {
        self.act(sys::PIER_PACT_STOP_RIDING, "", 0.0, 0.0, 0.0)
            .map(|_| ())
    }
    /// Makes the player attack the target entity.
    pub fn attack(&self, target: Entity) -> Result<()> {
        self.act(sys::PIER_PACT_ATTACK, "", target.id() as f64, 0.0, 0.0)
            .map(|_| ())
    }
    /// Makes the player interact with the target entity.
    pub fn interact(&self, target: Entity) -> Result<()> {
        self.act(sys::PIER_PACT_INTERACT, "", target.id() as f64, 0.0, 0.0)
            .map(|_| ())
    }
    /// Drops the item snapshot, optionally using the engine's randomized drop behavior.
    pub fn drop_item(&self, item: &ItemStack, random: bool) -> Result<()> {
        self.act(
            sys::PIER_PACT_DROP,
            item.snbt(),
            if random { 1.0 } else { 0.0 },
            0.0,
            0.0,
        )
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
        self.act(sys::PIER_PACT_SIDEBAR_SET, &payload, 0.0, 0.0, 0.0)
            .map(|_| ())
    }

    /// Clears this player's sidebar for the named objective.
    pub fn clear_sidebar(&self, objective: &str) -> Result<()> {
        self.act(sys::PIER_PACT_SIDEBAR_CLEAR, objective, 0.0, 0.0, 0.0)
            .map(|_| ())
    }
}
