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

    /// Runs one `PIER_SB_*` operation.
    fn op(&self, op: i32, a: &str, b: &str, n: i64) -> Result<String> {
        let f = crate::require_slot!(scoreboard_op, "a scoreboard operation");
        call_out_str(|ctx, sink| unsafe { f(op, s(a), s(b), n, ctx, sink) }).ok_or_else(|| {
            Error(format!(
                "scoreboard operation {op} failed: the objective does not exist, or an argument is invalid"
            ))
        })
    }

    /// Creates a dummy objective. It fails when one of that name already exists.
    pub fn add_objective(&self, name: &str, display_name: &str) -> Result<()> {
        self.op(sys::PIER_SB_ADD_OBJECTIVE, name, display_name, 0)
            .map(|_| ())
    }

    /// Removes an objective by its identifier.
    pub fn remove_objective(&self, name: &str) -> Result<()> {
        self.op(sys::PIER_SB_REMOVE_OBJECTIVE, name, "", 0)
            .map(|_| ())
    }

    /// Lists the objectives currently registered on the server.
    pub fn objectives(&self) -> Result<Vec<Objective>> {
        let text = self.op(sys::PIER_SB_LIST_OBJECTIVES, "", "", 0)?;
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
        let text = self.op(sys::PIER_SB_GET_SCORE, objective, who, 0)?;
        if text.trim().is_empty() {
            return Ok(None);
        }
        text.trim().parse::<i64>().map(Some).map_err(|e| {
            Error(format!(
                "the score {text:?} does not parse as a number: {e}"
            ))
        })
    }

    fn write_score(&self, op: i32, objective: &str, who: &str, value: i64) -> Result<i64> {
        let text = self.op(op, objective, who, value)?;
        text.trim().parse::<i64>().map_err(|e| {
            Error(format!(
                "the new value {text:?} after the write does not parse as a number: {e}"
            ))
        })
    }

    /// Sets it to `value` and returns the value after the write.
    pub fn set_score(&self, objective: &str, who: &str, value: i64) -> Result<i64> {
        self.write_score(sys::PIER_SB_SET_SCORE, objective, who, value)
    }

    /// Adds `delta` to a participant score and returns the resulting score.
    pub fn add_score(&self, objective: &str, who: &str, delta: i64) -> Result<i64> {
        self.write_score(sys::PIER_SB_ADD_SCORE, objective, who, delta)
    }

    /// Subtracts `delta` from a participant score and returns the resulting score.
    pub fn reduce_score(&self, objective: &str, who: &str, delta: i64) -> Result<i64> {
        self.write_score(sys::PIER_SB_REDUCE_SCORE, objective, who, delta)
    }

    /// Erases the score of this person on this objective, which is not setting it to 0.
    pub fn reset_score(&self, objective: &str, who: &str) -> Result<()> {
        self.op(sys::PIER_SB_RESET_SCORE, objective, who, 0)
            .map(|_| ())
    }

    /// Displays an objective in the selected scoreboard slot.
    pub fn set_display(&self, slot: DisplaySlot, objective: &str) -> Result<()> {
        self.op(sys::PIER_SB_SET_DISPLAY, slot.as_str(), objective, 0)
            .map(|_| ())
    }

    /// Clears the objective currently displayed in the selected slot.
    pub fn clear_display(&self, slot: DisplaySlot) -> Result<()> {
        self.op(sys::PIER_SB_CLEAR_DISPLAY, slot.as_str(), "", 0)
            .map(|_| ())
    }
}

impl core::fmt::Debug for Scoreboard {
    fn fmt(&self, f: &mut core::fmt::Formatter<'_>) -> core::fmt::Result {
        f.write_str("Scoreboard")
    }
}
