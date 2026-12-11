//! Events: subscribing, reading a payload, editing it, cancelling.
//!
//! # A missing key and a value of 0 must stay apart
//!
//! Contract §5.1 records a land-protection bypass: an event in a custom dimension could
//! not read `dim`, the consumer wrote `unwrap_or(0)` and treated it as the overworld, and
//! it was allowed with nothing logged. [`Event`] therefore offers typed access, where a
//! missing key and a type mismatch are two different errors.
//!
//! It also recognizes `_unresolved`, a marker the host injects when it cannot resolve the
//! source of an event. Methods such as [`Event::dim`] return `Err` on it, so a protection
//! decision fails closed instead of continuing with an invented 0.
//!
//! [`Wiring`] does chained batch subscription and holds the handles together.

pub mod names;

use crate::data::nbt::NbtValue;
use crate::game::entity::Entity;
use crate::game::item::ItemStack;
use crate::rt::callback::{self, Token};
use crate::rt::error::{Error, Result};
use crate::rt::ffi::{r, s};
use crate::rt::handle::Handle;
use crate::rt::logger::Logger;
use crate::rt::runtime::rt;
use crate::sys;
use std::collections::BTreeMap;
use std::ffi::c_void;

/// Dispatch priority. A lower value runs first, aligned with 0..4 in the ABI.
#[derive(Debug, Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Default)]
pub enum Priority {
    /// Runs before listeners at lower priorities.
    Highest = 0,
    /// Runs after `Highest` and before `Normal` listeners.
    High = 1,
    #[default]
    /// Default listener priority.
    Normal = 2,
    /// Runs after `Normal` listeners.
    Low = 3,
    /// Runs after listeners at all higher priorities.
    Lowest = 4,
}

impl Priority {
    fn raw(self) -> i32 {
        self as i32
    }
}

/// Movement settings restored before the player's initial ability synchronization.
/// Each `None` leaves that field unchanged. Listeners claim individual fields in priority order.
#[derive(Debug, Clone, Copy, PartialEq, Default)]
pub struct LoadedMovement {
    /// Whether the player starts flying.
    pub flying: Option<bool>,
    /// Whether the player can move through blocks.
    pub no_clip: Option<bool>,
    /// Horizontal flight speed in Bedrock ability units.
    pub fly_speed: Option<f32>,
    /// Vertical flight speed in Bedrock ability units.
    pub vertical_fly_speed: Option<f32>,
    /// Client simulation scale to send to this player, without changing the server clock.
    pub time_scale: Option<f32>,
}

/// The block argument captured when this listener receives a player interaction.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct InteractionBlock {
    /// Namespaced block type identifier.
    pub type_name: String,
    /// Display name built by the engine for this permutation.
    pub display_name: String,
    /// Legacy variant of the interacted block.
    pub variant: i32,
}

/// The player identity inside an event.
///
/// The three fields each have their own use and must not be mixed:
/// * `xuid` is unique and cannot be changed, and is the only key for permissions or
///   economy. It may be empty in offline mode.
/// * `uuid` is equally stable and suits a save key.
/// * `name` is for display. A player can change their display name, and host name
///   resolution falls back to the display name when the account name misses (see
///   `bridge::resolvePlayer`), so it must not be used as an identity.
#[derive(Debug, Clone, Default, PartialEq, Eq)]
pub struct PlayerIdentity {
    /// Player display name at the time of the event.
    pub name: String,
    /// Xbox user identifier, when available.
    pub xuid: String,
    /// Engine UUID identifying the player.
    pub uuid: String,
}

impl PlayerIdentity {
    /// Returns a selector usable for calling the API.
    ///
    /// The xuid comes first, since it cannot be forged. An empty xuid, in offline mode, falls
    /// back to the uuid and then to the name. On a fall back to `Name`,
    /// [`crate::game::selector::PlayerSel::is_stable`] is false, which a permission or economy decision should treat
    /// with care, since a name goes through the display-name fallback; see the `sel` module.
    pub fn selector(&self) -> crate::game::selector::PlayerSel {
        use crate::game::selector::PlayerSel;
        if !self.xuid.is_empty() {
            PlayerSel::Xuid(self.xuid.clone())
        } else if !self.uuid.is_empty() {
            PlayerSel::Uuid(self.uuid.clone())
        } else {
            PlayerSel::Name(self.name.clone())
        }
    }

    /// Whether there is a reliable identity, an xuid or a uuid. Ask this before using one as
    /// a permission key.
    pub fn is_identified(&self) -> bool {
        !self.xuid.is_empty() || !self.uuid.is_empty()
    }
}

/// One event dispatch. This is what a callback receives.
///
/// It lives only for the duration of the callback and must not be stored, which the
/// lifetime parameter also prevents.
pub struct Event<'a> {
    id: &'a str,
    snbt: &'a str,
    /// Parsed lazily: the many listeners that only watch the id should not pay for
    /// parsing SNBT.
    parsed: Option<NbtValue>,
    /// What goes back to the host. Either an overlay holding only the top-level keys this
    /// callback wrote, or, after [`Event::edit`], a full copy of the payload with the edits
    /// applied. `edited_is_full` says which.
    edited: Option<NbtValue>,
    edited_is_full: bool,
    write_ctx: *mut c_void,
    write_back: sys::PierStrSink,
}

impl<'a> Event<'a> {
    /// The event id, such as `"ll::event::player::PlayerChatEvent"` or the synthetic
    /// `"BlockDestroyEvent"`.
    pub fn id(&self) -> &str {
        self.id
    }

    /// The raw payload SNBT. The most direct thing while debugging.
    pub fn snbt(&self) -> &str {
        self.snbt
    }

    /// The parsed payload. Parsed on the first call and reused afterwards.
    pub fn value(&mut self) -> Result<&NbtValue> {
        if self.parsed.is_none() {
            self.parsed = Some(NbtValue::parse(self.snbt).map_err(Error::from)?);
        }
        Ok(self.parsed.as_ref().expect("just filled in"))
    }

    /// Returns `None` rather than an error when the payload cannot be parsed, for an
    /// observing listener that treats an unparsable payload as no event at all.
    pub fn value_opt(&mut self) -> Option<&NbtValue> {
        self.value().ok()
    }

    /* Typed access to the fields of the payload */

    /// Reads a string by path. A missing key and a type mismatch both name the key.
    pub fn str_at(&mut self, path: &str) -> Result<&str> {
        let v = self.value()?;
        v.get_str(path).map_err(Error::from)
    }

    /// Reads an integer payload field, returning an error when it is absent or has another type.
    pub fn i64_at(&mut self, path: &str) -> Result<i64> {
        let v = self.value()?;
        v.get_i64(path).map_err(Error::from)
    }

    /// Reads an integer payload field and checks that it fits in `i32`.
    pub fn i32_at(&mut self, path: &str) -> Result<i32> {
        let v = self.value()?;
        v.get_i32(path).map_err(Error::from)
    }

    /// Reads a numeric payload field as `f64`.
    pub fn f64_at(&mut self, path: &str) -> Result<f64> {
        let v = self.value()?;
        v.get_f64(path).map_err(Error::from)
    }

    /// Reads a boolean payload field, preserving missing and wrong-type errors.
    pub fn bool_at(&mut self, path: &str) -> Result<bool> {
        let v = self.value()?;
        v.get_bool(path).map_err(Error::from)
    }

    /// The lenient form: `None` when it cannot be read, with no explanation. Only for cases
    /// where not reading it does not matter.
    pub fn opt_str(&mut self, path: &str) -> Option<String> {
        self.value_opt()?.opt_str(path).map(str::to_owned)
    }

    /// Reads an optional integer payload field; missing and invalid values both return `None`.
    pub fn opt_i64(&mut self, path: &str) -> Option<i64> {
        self.value_opt()?.opt_i64(path)
    }

    /* Common fields, where the shape differences are absorbed */

    /// The list of fields the host could not resolve, `_unresolved`.
    ///
    /// When an event carries an Actor stub that is neither an online player nor present in
    /// the runtime actor table, the host records the field name here. A non-empty list means
    /// the payload is incomplete, and a protection decision should refuse rather than guess.
    /// The list is empty too when the payload could not be parsed at all, which
    /// [`Self::check_complete`] does not count as complete.
    pub fn unresolved(&mut self) -> Vec<String> {
        let Some(v) = self.value_opt() else {
            return Vec::new();
        };
        v.path("_unresolved")
            .and_then(NbtValue::as_list)
            .map(|l| {
                l.iter()
                    .filter_map(|x| x.as_str().map(str::to_owned))
                    .collect()
            })
            .unwrap_or_default()
    }

    /// Checks whether the payload is complete: it parsed, and `_unresolved` is empty. A
    /// payload that did not parse is not complete, since nothing in it could be resolved.
    pub fn check_complete(&mut self) -> bool {
        self.value_opt().is_some() && self.unresolved().is_empty()
    }

    /// Which dimension the event happened in.
    ///
    /// An unreadable value is an `Err`. An
    /// earlier design had callers write `payload.i32_at("dim").unwrap_or(0)`, so every event
    /// in a custom dimension, whose id is 3 or above, was judged to be in the overworld, and
    /// land protection refusing in the overworld and allowing elsewhere was bypassed with
    /// nothing logged.
    pub fn dim(&mut self) -> Result<i32> {
        if self.value_opt().is_none() {
            return Err(Error(format!(
                "the payload of event `{}` could not be parsed, so the dimension is unknown",
                self.id
            )));
        }
        if !self.check_complete() {
            let miss = self.unresolved().join(", ");
            return Err(Error(format!(
                "the payload of event `{}` is incomplete, the host could not resolve {miss}, so the \
                             dimension is unknown and treating it as the overworld is refused",
                self.id
            )));
        }
        self.i32_at("dim")
    }

    /// The player identity inside an event.
    ///
    /// Handles three shapes: the `_player:{name,xuid,uuid}` of a synthetic event, the
    /// `_player` the host enriched, and an older event carrying only a name. Callers used to
    /// have to know the differences themselves.
    pub fn player(&mut self) -> Option<PlayerIdentity> {
        let v = self.value_opt()?;
        if let Some(p) = v.path("_player") {
            return Some(PlayerIdentity {
                name: p.opt_str("name").unwrap_or_default().to_owned(),
                xuid: p.opt_str("xuid").unwrap_or_default().to_owned(),
                uuid: p.opt_str("uuid").unwrap_or_default().to_owned(),
            });
        }
        // The fallback: an event carrying only a name.
        let name = v.first_str(&["playerName", "player", "name"])?;
        Some(PlayerIdentity {
            name: name.to_owned(),
            ..Default::default()
        })
    }

    /// Reads integer block coordinates from `x`, `y`, `z`, `pos`, or the interaction target `blockPos`.
    /// Flat fields take precedence when present. A partial position, a non-integer coordinate,
    /// or a value outside the `i32` range returns an error.
    pub fn pos(&mut self) -> Result<(i32, i32, i32)> {
        let value = self.value()?;
        if ["x", "y", "z"].iter().any(|axis| value.get(axis).is_some()) {
            return Ok((
                value.get_i32("x")?,
                value.get_i32("y")?,
                value.get_i32("z")?,
            ));
        }
        let key = if value.get("pos").is_some() {
            "pos"
        } else {
            "blockPos"
        };
        value.get_block_pos(key).map_err(Error::from)
    }

    /// Reads `x`, `y`, `z`, `pos`, or the interaction target `blockPos` as `f64`.
    /// Flat fields take precedence when present. Missing or non-numeric coordinates return an error.
    pub fn pos_f64(&mut self) -> Result<(f64, f64, f64)> {
        let value = self.value()?;
        if ["x", "y", "z"].iter().any(|axis| value.get(axis).is_some()) {
            return Ok((
                value.get_f64("x")?,
                value.get_f64("y")?,
                value.get_f64("z")?,
            ));
        }
        let key = if value.get("pos").is_some() {
            "pos"
        } else {
            "blockPos"
        };
        value.get_vec3(key).map_err(Error::from)
    }

    /* Editing and cancelling */

    /// Whether this event can be cancelled.
    ///
    /// * `Some(true)`: it can;
    /// * `Some(false)`: it cannot, and [`Event::cancel`] returns `Err`;
    /// * `None`: it is not in the tables, being an event a third-party mod emits itself or a
    ///   new upstream event the tables have not caught up with. `cancel()` then writes back as
    ///   usual and nobody can confirm for you that it took effect.
    pub fn can_cancel(&self) -> Option<bool> {
        names::is_cancellable(self.id)
    }

    /// Cancels this event.
    ///
    /// An event that cannot be cancelled returns `Err` and says which event to block instead,
    /// such as `PlayerStartDestroyBlockEvent` pointing at `PlayerDestroyBlockEvent`. Returning
    /// `()` would let a protection mod believe it had blocked something, and that belief is
    /// more dangerous than a crash, since a crash is at least visible.
    ///
    /// An event that is not in the tables, where `can_cancel()` is `None`, does not stand in
    /// the way: it writes back as usual and returns `Ok`. The SDK does not pretend to know
    /// what it does not know.
    ///
    /// An `Ok` means only that the cancel bit was written back to the host and not that the
    /// engine stopped: some hook points sit half updated and the host does not accept a cancel
    /// there at all. That boundary rests on the event documentation alone.
    pub fn cancel(&mut self) -> Result<()> {
        if self.can_cancel() == Some(false) {
            let why = names::why_not_cancellable(self.id)
                .unwrap_or("this event does not support cancelling");
            return Err(Error(format!(
                "event `{}` cannot be cancelled: {why}",
                self.id
            )));
        }
        self.set("cancelled", NbtValue::Byte(1));
        Ok(())
    }

    /// Cancels without caring whether cancelling is possible.
    ///
    /// There is one legitimate use: a generic forwarding or proxy component where the event id
    /// arrives at runtime and failing to block simply has to be accepted. Business code uses
    /// [`Event::cancel`] and handles the `Err`.
    pub fn cancel_lenient(&mut self) -> bool {
        if self.can_cancel() == Some(false) {
            return false;
        }
        self.set("cancelled", NbtValue::Byte(1));
        true
    }

    /// Undoes an earlier cancel by writing `cancelled` back to 0.
    ///
    /// For a two-stage decision that blocks first, decides, and then finds it may allow. Note
    /// that it undoes only a cancel written by this callback itself: a cancel another mod made
    /// at an earlier priority cannot be undone, and the host bus does not allow a veto to be
    /// turned back into an approval either.
    pub fn uncancel(&mut self) {
        self.set("cancelled", NbtValue::Byte(0));
    }

    /// Selects one action supported by this engine decision event. The first nonempty action in listener priority order wins.
    pub fn choose_action(&mut self, action: &str) {
        self.set("action", NbtValue::String(action.into()));
    }

    /// Edits one field of the payload.
    ///
    /// The write-back is a difference: only the keys really touched go back to the host and
    /// untouched ones stay as they are, so two mods on the same event do not erase each
    /// other's edits.
    pub fn set(&mut self, path: &str, value: NbtValue) {
        // Written into the overlay, never into a copy of the whole payload. The host
        // merges the keys that arrive and leaves the rest alone (Events.cpp), and a
        // synthetic hook event reads only `cancelled`, so the touched keys are enough.
        // Going through `edit` instead clones and reserializes the whole event, item NBT
        // included, on every cancel.
        if self.edited.is_none() {
            self.edited = Some(NbtValue::compound());
            self.edited_is_full = false;
        }
        if let Some(e) = self.edited.as_mut() {
            e.insert(path, value);
        }
    }

    /// An arbitrary rewrite. The closure receives a mutable copy of the payload.
    ///
    /// This is the one path that copies the whole payload; [`Event::set`] and
    /// [`Event::cancel`] write only the keys they touch.
    pub fn edit(&mut self, f: impl FnOnce(&mut NbtValue)) {
        if !self.edited_is_full {
            // Based on the current payload; an unparsable one starts from an empty compound tag,
            // which is at least enough to write cancelled.
            //
            // Cloned into a local before assigning: `self.value()` borrows `self`, and writing
            // `self.edited` in the same statement is a borrow conflict.
            let mut base = match self.value() {
                Ok(v) => v.clone(),
                Err(_) => NbtValue::compound(),
            };
            // Keys written through the overlay before this call win over the payload.
            if let Some(NbtValue::Compound(overlay)) = self.edited.take() {
                for (k, v) in overlay {
                    base.insert(k, v);
                }
            }
            self.edited = Some(base);
            self.edited_is_full = true;
        }
        if let Some(e) = self.edited.as_mut() {
            f(e);
        }
    }

    /// Reads the actual stack and its custom data from [`names::PLAYER_USE_ITEM`],
    /// [`names::PLAYER_INTERACT_BLOCK`], or [`names::PLAYER_ITEM_USE_START`].
    pub fn used_stack(&mut self) -> Result<ItemStack> {
        let key = match self.id {
            names::PLAYER_USE_ITEM | names::PLAYER_INTERACT_BLOCK => "_item.stack",
            names::PLAYER_ITEM_USE_START => "stack",
            _ => {
                return Err(Error(
                    "expected an item-use or block-interaction event".into(),
                ))
            }
        };
        match self.value()?.path(key) {
            Some(stack @ NbtValue::Compound(_)) => Ok(ItemStack::from_snbt(stack.to_snbt())),
            _ => Err(Error("used stack snapshot is unavailable".into())),
        }
    }

    /// Reads the target of [`names::PLAYER_INTERACT_BLOCK`]. `None` means the engine supplied no block.
    pub fn interaction_block(&mut self) -> Result<Option<InteractionBlock>> {
        if self.id != names::PLAYER_INTERACT_BLOCK {
            return Err(Error("expected PlayerInteractBlockEvent".into()));
        }
        let value = self.value()?;
        if matches!(value.get("_block"), Some(NbtValue::Compound(fields)) if fields.is_empty()) {
            return Ok(None);
        }
        Ok(Some(InteractionBlock {
            type_name: value.get_str("_block.name")?.to_owned(),
            display_name: value.get_str("_block.display_name")?.to_owned(),
            variant: value.get_i32("_block.variant")?,
        }))
    }

    /// Returns the entity created by [`names::SPAWNED_MOB`]. A failed spawn produces `Ok(None)`.
    pub fn spawned_mob(&mut self) -> Result<Option<Entity>> {
        if self.id != names::SPAWNED_MOB {
            return Err(Error("expected SpawnedMobEvent".into()));
        }
        let value = self.value()?;
        match value.get("_spawned") {
            Some(NbtValue::Compound(fields)) if fields.is_empty() => Ok(None),
            Some(NbtValue::Compound(_)) => {
                Ok(Some(Entity::from_id(value.get_i64("_spawned.uid")?)))
            }
            _ => Err(Error("spawn result unavailable".into())),
        }
    }

    /// Replaces the stack returned from [`names::PLAYER_ITEM_USE_FINISH`]. The host writes to the
    /// engine's item argument; it does not use the selected slot as temporary storage.
    /// The caller supplies a nonempty stack and accounts for any source inventory change.
    pub fn replace_used_stack(&mut self, item: &ItemStack) -> Result<()> {
        if self.id != names::PLAYER_ITEM_USE_FINISH {
            return Err(Error("expected PlayerItemUseFinishEvent".into()));
        }
        let nbt = item.to_nbt()?;
        if !matches!(&nbt, NbtValue::Compound(_)) || item.count()? == 0 {
            return Err(Error("expected a nonempty item stack".into()));
        }
        self.choose_action("replace_stack");
        self.set("replacement", nbt);
        Ok(())
    }

    /// Restores movement on the player being loaded without looking up a not-yet-online player.
    /// Only accepted on [`names::PLAYER_LOADED`]. Speeds and time scale must be finite and nonnegative.
    pub fn set_loaded_movement(&mut self, movement: LoadedMovement) -> Result<()> {
        if self.id != names::PLAYER_LOADED {
            return Err(Error("expected PlayerLoadedEvent".into()));
        }
        let scales = [
            ("loadFlySpeed", movement.fly_speed),
            ("loadVerticalFlySpeed", movement.vertical_fly_speed),
            ("loadTimeScale", movement.time_scale),
        ];
        if scales
            .iter()
            .filter_map(|(_, v)| *v)
            .any(|v| !v.is_finite() || v < 0.0)
        {
            return Err(Error("expected finite, nonnegative movement scales".into()));
        }
        for (key, value) in scales {
            if let Some(value) = value {
                self.set(key, NbtValue::Float(value));
            }
        }
        for (key, value) in [
            ("loadFlying", movement.flying),
            ("loadNoClip", movement.no_clip),
        ] {
            if let Some(value) = value {
                self.set(key, value.into());
            }
        }
        Ok(())
    }

    /// Called by the trampoline when the callback ends, sending the edited payload back to
    /// the host.
    fn flush(&mut self) {
        let Some(edited) = self.edited.take() else {
            return;
        };
        let text = edited.to_snbt();
        // The host side, in Events.cpp, diffs this against its own snapshot: only keys that
        // really changed are written back into the event object and an absent key is not
        // deleted. Treating absence as deletion loses the whole edit.
        unsafe { (self.write_back)(self.write_ctx, s(&text)) };
    }
}

/// A subscription handle. Dropping it unsubscribes.
///
/// [`Listener::forget`] keeps it alive until the mod unloads. The host removes whatever
/// remains at unload, really calling `removeListener` and reporting a failure rather than
/// staying silent.
#[must_use = "dropping it unsubscribes; keep it, or call forget() to keep it until the mod unloads"]
pub struct Listener {
    handle: Handle,
    /// The callback stays in the process registry until the host confirms unsubscription.
    callback: Option<Token>,
    id: String,
}

impl Listener {
    /// The id of the subscribed event.
    pub fn event_id(&self) -> &str {
        &self.id
    }

    /// Gives up automatic unsubscription. The closure leaks with it and lives until the
    /// process ends.
    pub fn forget(mut self) {
        // Keep the registry entry: the host may still dispatch this listener until unload.
        self.callback = None;
    }
}

impl Drop for Listener {
    fn drop(&mut self) {
        // `forget` no longer nulls the handle, since `Handle` has no setter, so the flag
        // is what tells a given-up subscription from a live one.
        if self.handle.is_null() {
            return;
        }
        let Some(token) = self.callback else {
            return;
        };
        if !crate::has_slot!(unsubscribe_event) {
            Logger::get().warn(&format!(
                "host cannot unsubscribe from event `{}`; its callback is retained until process exit.",
                self.id
            ));
            return;
        }
        let Some(f) = rt().api.unsubscribe_event else {
            Logger::get().warn(&format!(
                "host has no unsubscribe_event function for `{}`; its callback is retained until process exit.",
                self.id
            ));
            return;
        };
        if unsafe { f(rt().handle(), self.handle.get()) } {
            callback::retire(token);
        } else {
            // The host may still hold this cookie, so leave the callback registered.
            Logger::get().error(&format!(
                "unsubscribing from event `{}` failed; its callback remains retained because the host may still call it.",
                self.id
            ));
        }
    }
}

type Handler = dyn Fn(&mut Event<'_>) + Send + Sync + 'static;

/// Subscribes to an event. The handler must implement `Fn + Send + Sync`; use interior
/// mutability for captured state while editing the per-dispatch `Event` through `&mut`.
///
/// ```ignore
/// let l = event::subscribe(names::PLAYER_CHAT, |ev| {
///     let Ok(msg) = ev.str_at("message") else { return };
///     if !msg.contains("badword") { return; }
///     // cancel() returns a Result: an event that cannot be blocked says why and where.
///     if let Err(e) = ev.cancel() {
///         Logger::get().error(&format!("the chat filter did not take effect: {e}"));
///     }
/// })?;
/// ```
pub fn subscribe(
    id: &str,
    handler: impl Fn(&mut Event<'_>) + Send + Sync + 'static,
) -> Result<Listener> {
    subscribe_with(id, Priority::Normal, handler)
}

/// Subscribes with a priority.
pub fn subscribe_with(
    id: &str,
    priority: Priority,
    handler: impl Fn(&mut Event<'_>) + Send + Sync + 'static,
) -> Result<Listener> {
    let f = crate::require_slot!(subscribe_event, "subscribing to an event");
    let token = callback::insert(Box::new(handler) as Box<Handler>).ok_or_else(|| {
        Error(
            "registering the event callback failed: callback cookie space is exhausted".to_owned(),
        )
    })?;
    let handle = unsafe {
        f(
            rt().handle(),
            s(id),
            priority.raw(),
            trampoline,
            token.as_user(),
        )
    };
    if handle.is_null() {
        callback::retire(token);
        return Err(Error(format!(
            "subscribing to `{id}` failed. The host log lists the nearby ids it knows, and the \
             cause is usually a misspelled event name or an event this BDS version does not have."
        )));
    }
    Ok(Listener {
        handle: Handle::new(handle),
        callback: Some(token),
        id: id.to_owned(),
    })
}

/// Every event id the host knows, from the registry plus every synthetic event.
///
/// Reading it beats guessing when an event name is misspelled.
pub fn list() -> Vec<String> {
    // Preserve the best-effort listing on older hosts. New coverage consumers use try_list.
    if crate::has_slot!(list_events_checked) { return try_list().unwrap_or_default(); }
    if !crate::has_slot!(list_events) { return Vec::new(); }
    rt().api.list_events.map(|f| crate::rt::ffi::collect_strs(|ctx, sink| unsafe { f(ctx, sink) })).unwrap_or_default()
}

/// Lists registered IDs only when the host confirms that the registry and all providers
/// were visited. A missing checked capability or partial callback stream is not an empty list.
pub fn try_list() -> Result<Vec<String>> {
    let f = crate::require_slot!(list_events_checked, "checked event enumeration");
    crate::rt::ffi::try_collect_strs(|ctx, sink| unsafe { f(ctx, sink) })
        .ok_or_else(|| Error("event enumeration did not finish".into()))
}

/// Whether this host knows a given event id.
pub fn exists(id: &str) -> bool {
    list().iter().any(|e| e == id)
}

/// # Safety
/// `user` must be a callback cookie created by `subscribe_with`; it is resolved without
/// dereferencing it.
unsafe extern "C" fn trampoline(
    user: *mut c_void,
    event_id: sys::PierStr,
    snbt: sys::PierStr,
    write_ctx: *mut c_void,
    write_back: sys::PierStrSink,
) {
    let Some(f) = callback::get::<Box<Handler>>(user) else {
        return;
    };
    let id = r(event_id);
    let text = r(snbt);

    let mut ev = Event {
        id,
        snbt: text,
        parsed: None,
        edited: None,
        edited_is_full: false,
        write_ctx,
        write_back,
    };

    // A panic must not cross an extern "C" boundary, which is undefined behavior. It is
    // caught here and logged, and the edit is not written back, since what a half-panicked
    // decision would write back means nothing.
    let result = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
        f(&mut ev);
        ev.flush();
    }));
    if result.is_err() {
        Logger::get().error(&format!(
            "a listener for event `{id}` panicked. It was caught here and this edit was discarded."
        ));
    }
}

/* ═══════════════════════════ Wiring ═══════════════════════════ */

/// Batch subscription, holding the handles together.
///
/// Two things over subscribing by hand: a failed subscription is not silent, since
/// failures are recorded in [`Wiring::failures`] and `arm()` can fail as a whole, and the
/// tag goes into the log so the failing entry can be located.
///
/// ```ignore
/// let wiring = Wiring::new("plots")
///     .on(names::PLAYER_DESTROY_BLOCK, "protect-break", |ev| { ... })
///     .at(names::PLAYER_DISCONNECT, Priority::Low, "forget", |ev| { ... })
///     .arm()?;                       // any failure fails the whole thing
///
/// // wiring going out of scope unsubscribes everything
/// ```
pub struct Wiring {
    owner: String,
    pending: Vec<(String, Priority, String, Box<Handler>)>,
    listeners: Vec<Listener>,
    failures: Vec<(String, String)>,
}

impl Wiring {
    /// Creates an event wiring group owned by the named mod.
    pub fn new(owner: impl Into<String>) -> Wiring {
        Wiring {
            owner: owner.into(),
            pending: Vec::new(),
            listeners: Vec::new(),
            failures: Vec::new(),
        }
    }

    /// Adds a subscription at Normal priority. `tag` is used only for logging.
    #[must_use]
    pub fn on(
        self,
        id: &str,
        tag: &str,
        handler: impl Fn(&mut Event<'_>) + Send + Sync + 'static,
    ) -> Wiring {
        self.at(id, Priority::Normal, tag, handler)
    }

    /// Adds a subscription at a given priority.
    #[must_use]
    pub fn at(
        mut self,
        id: &str,
        priority: Priority,
        tag: &str,
        handler: impl Fn(&mut Event<'_>) + Send + Sync + 'static,
    ) -> Wiring {
        self.pending
            .push((id.to_owned(), priority, tag.to_owned(), Box::new(handler)));
        self
    }

    /// Performs the subscriptions. Any failure fails the whole thing and the ones that
    /// succeeded are unsubscribed before returning, because half-attached protection is more
    /// dangerous than none: some points block and some do not, and nobody knows which.
    pub fn arm(mut self) -> Result<Wiring> {
        let pending = std::mem::take(&mut self.pending);
        for (id, prio, tag, handler) in pending {
            // `Box<Handler>` implements Fn itself, so it is passed straight through with no
            // extra
            // closure around it.
            match subscribe_with(&id, prio, handler) {
                Ok(l) => self.listeners.push(l),
                Err(e) => {
                    self.failures
                        .push((format!("{}/{}", self.owner, tag), e.to_string()));
                }
            }
        }
        if !self.failures.is_empty() {
            let detail = self
                .failures
                .iter()
                .map(|(t, e)| format!("  {t}: {e}"))
                .collect::<Vec<_>>()
                .join("\n");
            // listeners unsubscribe automatically when self drops, so no manual cleanup.
            return Err(Error(format!(
                "the event wiring of `{}` had {} entries fail to attach, so the whole set was withdrawn:\n{detail}",
                self.owner,
                self.failures.len()
            )));
        }
        Ok(self)
    }

    /// The lenient form: failures are recorded and successes attach as usual. Suited to an
    /// optional feature that is nice to have.
    pub fn arm_lenient(mut self) -> Wiring {
        let pending = std::mem::take(&mut self.pending);
        for (id, prio, tag, handler) in pending {
            match subscribe_with(&id, prio, handler) {
                Ok(l) => self.listeners.push(l),
                Err(e) => {
                    Logger::get().warn(&format!(
                        "`{}/{}` failed to subscribe to `{id}`, continuing with the rest: {e}",
                        self.owner, tag
                    ));
                    self.failures
                        .push((format!("{}/{}", self.owner, tag), e.to_string()));
                }
            }
        }
        self
    }

    /// The ones that did not attach, as (tag, reason).
    pub fn failures(&self) -> &[(String, String)] {
        &self.failures
    }

    /// How many attached.
    pub fn armed(&self) -> usize {
        self.listeners.len()
    }

    /// Switches everything to no automatic unsubscription, living until the mod unloads.
    pub fn forget(mut self) {
        for l in self.listeners.drain(..) {
            l.forget();
        }
    }
}

/* Compatibility aliases */

/// An earlier generation called this `EventRef`. The name is kept and points at the same
/// type.
pub type EventRef<'a> = Event<'a>;

/// An earlier generation called the priority `EventPriority`.
pub type EventPriority = Priority;

/// The raw error type of a failed payload read, exposed so business code can branch
/// finely on it.
pub use crate::data::nbt::NbtError as PayloadError;

/// Builds a `PlayerIdentity` straight from a compound tag, for a custom payload.
impl From<&BTreeMap<String, NbtValue>> for PlayerIdentity {
    fn from(m: &BTreeMap<String, NbtValue>) -> Self {
        let get = |k: &str| {
            m.get(k)
                .and_then(NbtValue::as_str)
                .unwrap_or_default()
                .to_owned()
        };
        PlayerIdentity {
            name: get("name"),
            xuid: get("xuid"),
            uuid: get("uuid"),
        }
    }
}

impl std::fmt::Debug for Event<'_> {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.debug_struct("Event")
            .field("id", &self.id)
            .field("snbt", &self.snbt)
            .finish()
    }
}

impl core::fmt::Debug for Listener {
    fn fmt(&self, f: &mut core::fmt::Formatter<'_>) -> core::fmt::Result {
        f.debug_struct("Listener")
            .field("event_id", &self.id)
            .finish_non_exhaustive()
    }
}

impl core::fmt::Debug for Wiring {
    fn fmt(&self, f: &mut core::fmt::Formatter<'_>) -> core::fmt::Result {
        f.debug_struct("Wiring")
            .field("owner", &self.owner)
            .field("pending", &self.pending.len())
            .field("listeners", &self.listeners.len())
            .field("failures", &self.failures)
            .finish_non_exhaustive()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn event(snbt: &str) -> Event<'_> {
        unsafe extern "C" fn discard(_: *mut c_void, _: sys::PierStr) {}
        Event {
            id: "position_test",
            snbt,
            parsed: None,
            edited: None,
            edited_is_full: false,
            write_ctx: std::ptr::null_mut(),
            write_back: discard,
        }
    }

    #[test]
    fn load_movement_rejects_invalid_fields_before_writing() {
        let mut ev = event("{}");
        let change = LoadedMovement {
            flying: Some(true),
            fly_speed: Some(0.25),
            ..Default::default()
        };
        assert!(ev.set_loaded_movement(change).is_err());
        ev.id = names::PLAYER_LOADED;
        for invalid in [f32::NAN, -1.0, f32::INFINITY] {
            assert!(ev
                .set_loaded_movement(LoadedMovement {
                    time_scale: Some(invalid),
                    ..change
                })
                .is_err());
            assert!(ev.edited.is_none());
        }
        ev.set_loaded_movement(change).unwrap();
        let fields = ev.edited.unwrap();
        assert_eq!(fields.get("loadFlying"), Some(&NbtValue::Byte(1)));
        assert_eq!(fields.get("loadFlySpeed"), Some(&NbtValue::Float(0.25)));
        assert!(fields.get("loadNoClip").is_none());
    }

    #[test]
    fn item_use_reads_the_argument_and_only_writes_a_finish_reply() {
        let mut ev = event(r#"{slot:0,stack:{Name:"minecraft:stick",Count:3b,tag:{v:9}}}"#);
        assert!(ev.used_stack().is_err());
        ev.id = names::PLAYER_ITEM_USE_START;
        let stack = ev.used_stack().unwrap();
        assert_eq!(stack.to_nbt().unwrap().opt_i64("tag.v"), Some(9));
        assert!(ev.replace_used_stack(&stack).is_err());
        ev.id = names::PLAYER_ITEM_USE_FINISH;
        assert!(ev.replace_used_stack(&ItemStack::empty()).is_err());
        assert!(ev.edited.is_none());
        ev.replace_used_stack(&stack).unwrap();
        let fields = ev.edited.unwrap();
        assert_eq!(fields.opt_str("action"), Some("replace_stack"));
        assert_eq!(fields.opt_i64("replacement.Count"), Some(3));
    }

    #[test]
    fn registry_snapshots_distinguish_null_targets_from_missing_data() {
        let mut hit = event(
            r#"{_item:{stack:{Name:"minecraft:stick",Count:3b}},blockPos:[-1,5,3],clickPos:[0.5f,0.0f,0.5f],_block:{name:oak_log,display_name:"Oak Log",variant:2}}"#,
        );
        for id in [names::PLAYER_USE_ITEM, names::PLAYER_INTERACT_BLOCK] {
            hit.id = id;
            assert_eq!(hit.used_stack().unwrap().count().unwrap(), 3);
        }
        assert_eq!(hit.pos().unwrap(), (-1, 5, 3));
        assert_eq!(hit.pos_f64().unwrap(), (-1., 5., 3.));
        assert_eq!(hit.interaction_block().unwrap().unwrap().variant, 2);
        let mut empty = event("{_block:{},_spawned:{}}");
        empty.id = names::PLAYER_INTERACT_BLOCK;
        assert!(empty.interaction_block().unwrap().is_none());
        empty.id = names::SPAWNED_MOB;
        assert!(empty.spawned_mob().unwrap().is_none());
        let mut spawned = event("{_spawned:{uid:42l}}");
        spawned.id = names::SPAWNED_MOB;
        assert_eq!(spawned.spawned_mob().unwrap().unwrap().id(), 42);
        let mut old = event("{}");
        old.id = names::PLAYER_INTERACT_BLOCK;
        assert!(old.interaction_block().is_err());
        assert!(old.used_stack().is_err());
        old.id = names::SPAWNED_MOB;
        assert!(old.spawned_mob().is_err());
    }

    #[test]
    fn reads_flat_and_list_event_coordinates() {
        let mut flat = event("{x:-3,y:2,z:4,pos:[8,9,10]}");
        assert_eq!(flat.pos().unwrap(), (-3, 2, 4));
        assert_eq!(flat.pos_f64().unwrap(), (-3., 2., 4.));
        let mut list = event("{pos:[-3,2,4]}");
        assert_eq!(list.pos().unwrap(), (-3, 2, 4));
        assert_eq!(list.pos_f64().unwrap(), (-3., 2., 4.));
        let mut precise = event("{pos:[-3.5f,2.0f,4.5f]}");
        assert_eq!(precise.pos_f64().unwrap(), (-3.5, 2., 4.5));
        assert!(precise.pos().is_err());
    }

    #[test]
    fn rejects_incomplete_or_invalid_event_coordinates() {
        for snbt in ["{}", "{pos:[1,2]}", "{x:1,pos:[0,0,0]}", "{pos:[a,b,c]}"] {
            assert!(event(snbt).pos().is_err());
            assert!(event(snbt).pos_f64().is_err());
        }
        assert!(event("{pos:[2147483648l,2l,1l]}").pos().is_err());
    }
}
