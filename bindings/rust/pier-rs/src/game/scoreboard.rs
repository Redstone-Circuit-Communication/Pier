//! Objectives and participant scores on the server scoreboard.

use crate::data::nbt::NbtValue;
use crate::rt::error::{Error, Result};
use crate::rt::ffi::{call_out_str, s};
use crate::sys;

/// The display slot of a scoreboard.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum DisplaySlot {
    /// The sidebar shown beside the gameplay view.
    Sidebar,
    /// The player-list display slot.
    List,
    /// The score displayed below player names.
    BelowName,
}

impl DisplaySlot {
    /// The host dispatches on this string.
    pub fn as_str(self) -> &'static str {
        match self {
            DisplaySlot::Sidebar => "sidebar",
            DisplaySlot::List => "list",
            DisplaySlot::BelowName => "belowname",
        }
    }
}

/// One objective.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Objective {
    /// Objective identifier used by scoreboard operations.
    pub name: String,
    /// Human-readable objective title.
    pub display_name: String,
}

/// The scoreboard facade. Zero sized.
#[derive(Clone, Copy)]
pub struct Scoreboard(());

impl Scoreboard {
    /// Returns a handle to the server scoreboard.
    pub fn get() -> Scoreboard {
        Scoreboard(())
    }

    /// Runs one scoreboard verb slot and returns what it wrote.
    fn op(
        &self,
        what: &str,
        f: impl FnOnce(*mut core::ffi::c_void, sys::PierStrSink) -> bool,
    ) -> Result<String> {
        call_out_str(f).ok_or_else(|| {
            Error(format!(
                "{what} failed: the objective does not exist, or an argument is invalid"
            ))
        })
    }
    /// Creates a dummy objective. It fails when one of that name already exists.
    pub fn add_objective(&self, name: &str, display_name: &str) -> Result<()> {
        self.op("scoreboard_add_objective", |_, _| unsafe {
            crate::slot!(scoreboard_add_objective)(s(name), s(display_name))
        })
        .map(|_| ())
    }

    /// Removes an objective by its identifier.
    pub fn remove_objective(&self, name: &str) -> Result<()> {
        self.op("scoreboard_remove_objective", |_, _| unsafe {
            crate::slot!(scoreboard_remove_objective)(s(name))
        })
        .map(|_| ())
    }

    /// Lists the objectives currently registered on the server.
    pub fn objectives(&self) -> Result<Vec<Objective>> {
        let text = self.op("scoreboard_list_objectives", |ctx, sink| unsafe {
            crate::slot!(scoreboard_list_objectives)(ctx, sink)
        })?;
        if text.trim().is_empty() {
            return Ok(Vec::new());
        }
        let v = NbtValue::parse(&text)
            .map_err(|e| Error(format!("parsing the objective list failed: {e}")))?;
        let Some(items) = v.as_list() else {
            return Err(Error(format!(
                "the objective list is not a list but {}",
                v.type_name()
            )));
        };
        Ok(items
            .iter()
            .filter_map(|o| {
                let name = o.opt_str("name")?.to_owned();
                let display_name = o.opt_str("display").unwrap_or(&name).to_owned();
                Some(Objective { name, display_name })
            })
            .collect())
    }

    /// Returns `Ok(Some(0))` for a recorded zero and `Ok(None)` for a participant
    /// without a score. Reading a missing objective returns an error.
    pub fn score(&self, objective: &str, who: &str) -> Result<Option<i64>> {
        let text = self.op("scoreboard_get_score", |ctx, sink| unsafe {
            crate::slot!(scoreboard_get_score)(s(objective), s(who), ctx, sink)
        })?;
        if text.trim().is_empty() {
            return Ok(None);
        }
        text.trim().parse::<i64>().map(Some).map_err(|e| {
            Error(format!(
                "the score {text:?} does not parse as a number: {e}"
            ))
        })
    }

    fn write_score(
        &self,
        what: &str,
        f: impl FnOnce(*mut core::ffi::c_void, sys::PierStrSink) -> bool,
    ) -> Result<i64> {
        let text = self.op(what, f)?;
        text.trim().parse::<i64>().map_err(|e| {
            Error(format!(
                "the new value {text:?} after the write does not parse as a number: {e}"
            ))
        })
    }

    /// Sets it to `value` and returns the value after the write.
    pub fn set_score(&self, objective: &str, who: &str, value: i64) -> Result<i64> {
        self.write_score("scoreboard_set_score", |ctx, sink| unsafe {
            crate::slot!(scoreboard_set_score)(s(objective), s(who), value, ctx, sink)
        })
    }

    /// Adds `delta` to a participant score and returns the resulting score.
    pub fn add_score(&self, objective: &str, who: &str, delta: i64) -> Result<i64> {
        self.write_score("scoreboard_add_score", |ctx, sink| unsafe {
            crate::slot!(scoreboard_add_score)(s(objective), s(who), delta, ctx, sink)
        })
    }

    /// Subtracts `delta` from a participant score and returns the resulting score.
    pub fn reduce_score(&self, objective: &str, who: &str, delta: i64) -> Result<i64> {
        self.write_score("scoreboard_reduce_score", |ctx, sink| unsafe {
            crate::slot!(scoreboard_reduce_score)(s(objective), s(who), delta, ctx, sink)
        })
    }

    /// Erases the score of this person on this objective, which is not setting it to 0.
    pub fn reset_score(&self, objective: &str, who: &str) -> Result<()> {
        self.op("scoreboard_reset_score", |_, _| unsafe {
            crate::slot!(scoreboard_reset_score)(s(objective), s(who))
        })
        .map(|_| ())
    }

    /// Displays an objective in the selected scoreboard slot.
    pub fn set_display(&self, slot: DisplaySlot, objective: &str) -> Result<()> {
        self.op("scoreboard_set_display", |_, _| unsafe {
            crate::slot!(scoreboard_set_display)(s(slot.as_str()), s(objective))
        })
        .map(|_| ())
    }

    /// Clears the objective currently displayed in the selected slot.
    pub fn clear_display(&self, slot: DisplaySlot) -> Result<()> {
        self.op("scoreboard_clear_display", |_, _| unsafe {
            crate::slot!(scoreboard_clear_display)(s(slot.as_str()))
        })
        .map(|_| ())
    }
}

impl core::fmt::Debug for Scoreboard {
    fn fmt(&self, f: &mut core::fmt::Formatter<'_>) -> core::fmt::Result {
        f.write_str("Scoreboard")
    }
}
