//! Script events: what the scripts of behavior packs hear from the server.
//!
//! A pack reads them in `system.afterEvents.scriptEventReceive`. There is no slot for the way
//! back: a script runs a command the mod registered ([`crate::plugin::command`]), and the mod
//! looks at the origin before it believes what the command says.

use crate::rt::error::{Error, Result};
use crate::rt::ffi::s;

/// Raises the script event `id`, such as `mypack:hello`, with the text `message`, as the
/// server. The scripts of every behavior pack hear it, with the source type `Server`.
///
/// The message arrives as it was given. `/scriptevent` raises the same event and is not a
/// substitute: it expands selectors in the message, and it is refused while cheats are off.
///
/// Returns how many of the engine's listeners for script events were given it. The script
/// engine is one such listener for all scripts together, so a number above 0 does not say that
/// any script subscribed. A mod that has to know has its pack answer.
///
/// # Errors
/// Before the level is up, and for an `id` without a namespace. Server thread only.
pub fn send(id: &str, message: &str) -> Result<u32> {
    let raise = crate::slot!(script_event_send);
    let heard = unsafe { raise(s(id), s(message)) };
    u32::try_from(heard).map_err(|_| {
        Error(format!(
            "the script event `{id}` was not raised: there is no level yet, or the id has no namespace"
        ))
    })
}
