//! The outbound channels of a player: chat, titles, particles and raw packets.
//!
//! All of these send packets, so they share the same failure mode, that nothing goes out
//! when the person is offline, and the same discipline: text always goes through a
//! structured packet and never an assembled command line.

use crate::data::types::{MessageType, TitleKind, TitleTimes};
use crate::game::player::Player;
use crate::rt::error::{Error, Result};
use crate::rt::ffi::s;

impl Player {
    // Messages and titles

    /// Sends `msg` to the player using the default text packet type.
    ///
    /// Returns an error if the player is offline or the host cannot send the message.
    pub fn send_message(&self, msg: &str) -> Result<()> {
        let f = crate::slot!(player_send_message);
        let ok = unsafe { f(self.sel.raw(), s(msg)) };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "player {} is offline and the message did not go out",
                self.sel
            )))
        }
    }

    /// Sends one with a given `TextPacketType`.
    pub fn tell(&self, msg: &str, kind: MessageType) -> Result<()> {
        let f = crate::slot!(player_send_message_typed);
        let ok = unsafe { f(self.sel.raw(), s(msg), kind.as_i32()) };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "player {} is offline and the message did not go out",
                self.sel
            )))
        }
    }

    /// Sends one title.
    ///
    /// It goes through a real `SetTitlePacket` and not an assembled `/title` command, which
    /// would paste the text into a command line verbatim and turn a plot whose name contains a
    /// quote or an `@e` into a command injection.
    ///
    /// A given `times` sends a Times packet first so the timing is definite, and omitting it
    /// reuses the durations the client stored last. The three durations cannot be given in
    /// part, a combination the host refuses outright.
    pub fn send_title(&self, kind: TitleKind, text: &str, times: Option<TitleTimes>) -> Result<()> {
        let f = crate::slot!(player_send_title);
        let t = times.unwrap_or(TitleTimes::new(-1, -1, -1));
        let ok = unsafe {
            f(
                self.sel.raw(),
                kind.as_i32(),
                s(if kind.uses_text() { text } else { "" }),
                t.fade_in,
                t.stay,
                t.fade_out,
            )
        };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "sending a title to player {} failed: they are offline, or the host refuses the {kind:?} kind",
                self.sel
            )))
        }
    }

    /// Sets the player's main title, reusing the client's current title timings.
    pub fn set_title(&self, text: &str) -> Result<()> {
        self.send_title(TitleKind::Title, text, None)
    }
    /// Sets the player's subtitle, reusing the client's current title timings.
    pub fn set_subtitle(&self, text: &str) -> Result<()> {
        self.send_title(TitleKind::Subtitle, text, None)
    }
    /// Sets the player's action-bar text, reusing the client's current title timings.
    pub fn set_actionbar(&self, text: &str) -> Result<()> {
        self.send_title(TitleKind::Actionbar, text, None)
    }
    /// Clears the player's current title and subtitle.
    pub fn clear_title(&self) -> Result<()> {
        self.send_title(TitleKind::Clear, "", None)
    }

    // Networking

    /// Spawns a particle for this one player only.
    ///
    /// Unlike `World::spawn_particle`, nobody else sees it, since that one broadcasts across
    /// the whole dimension. Something like a selection highlight has to use this one, otherwise
    /// the whole server sees it.
    pub fn spawn_particle(&self, dim: i32, effect: &str, x: f64, y: f64, z: f64) -> Result<()> {
        let f = crate::slot!(spawn_particle_for);
        let ok = unsafe { f(self.sel.raw(), dim, s(effect), x, y, z) };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "player {} is offline and the particle did not go out",
                self.sel
            )))
        }
    }

    /// Pushes a raw packet onto the connection of this player.
    ///
    /// An escape hatch: `body` is the wire format of the current game version and has to
    /// follow every version change, which is the caller's responsibility. A named entry point
    /// is preferred wherever one exists.
    pub fn send_packet(&self, packet_id: i32, body: &[u8]) -> Result<()> {
        let f = crate::slot!(send_packet);
        let ok = unsafe { f(self.sel.raw(), packet_id, body.as_ptr(), body.len()) };
        if ok {
            Ok(())
        } else {
            Err(Error(format!(
                "sending the packet with id={packet_id} to player {} failed: they are offline, the id builds no packet, or the body has the wrong shape on this version",
                self.sel
            )))
        }
    }

    /// Shows `block` (an id such as `"minecraft:barrier"`) at `x y z` of the player's dimension
    /// to this player alone, or the real block again with `None`. The world and every other
    /// player keep the real block. The client keeps what it was shown until that block changes
    /// or its chunk is sent again, so a caller that moves a shown block restores the old place.
    pub fn show_block(&self, x: i32, y: i32, z: i32, block: Option<&str>) -> Result<()> {
        let f = crate::slot!(player_show_block);
        if unsafe { f(self.sel.raw(), x, y, z, s(block.unwrap_or(""))) } {
            Ok(())
        } else {
            Err(Error(format!(
                "showing {} at {x} {y} {z} to player {} failed: they are offline, the id is unknown, or this version builds the packet differently",
                block.unwrap_or("the real block"),
                self.sel
            )))
        }
    }
}
