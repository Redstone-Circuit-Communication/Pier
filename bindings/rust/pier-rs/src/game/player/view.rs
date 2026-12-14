//! Visual state sent to an individual client on the server thread.
use super::Player;
use crate::{
    data::types::GameMode,
    rt::{
        error::{Error, Result},
        runtime::rt,
    },
};
use std::{marker::PhantomData, rc::Rc};

/// A client-only player model. Dropping the handle removes the replica from the viewer's world.
#[must_use = "the replica remains visible while this handle is alive"]
pub struct PlayerReplica {
    id: u64,
    thread: PhantomData<Rc<()>>,
}
impl PlayerReplica {
    /// Removes the replica now. Can be retried when the host reports a failure.
    pub fn remove(&mut self) -> Result<()> {
        if self.id == 0 {
            return Ok(());
        }
        let remove = crate::slot!(player_remove_replica);
        if !unsafe { remove(rt().handle(), self.id) } {
            return Err(Error("unable to remove player replica".into()));
        }
        self.id = 0;
        Ok(())
    }
}
impl Drop for PlayerReplica {
    fn drop(&mut self) {
        let _ = self.remove();
    }
}
impl Player {
    /// Changes only the mode displayed by this client. `None` restores its authoritative mode and abilities.
    pub fn set_view_mode(&self, mode: Option<GameMode>) -> Result<()> {
        let set = crate::slot!(player_view_mode);
        if unsafe { set(self.sel.raw(), mode.map_or(-1, GameMode::as_i32)) } {
            Ok(())
        } else {
            Err(Error("player view unavailable".into()))
        }
    }
    /// Sends the current server-side ability layers and permissions to this client.
    pub fn sync_abilities(&self) -> Result<()> {
        self.verb("player_sync_abilities", |this, _, _| unsafe {
            crate::slot!(player_sync_abilities)(this)
        })
        .map(|_| ())
    }
    /// Shows this viewer a client-only copy of `source`, including its skin, equipment and position.
    pub fn show_replica(&self, source: &Player) -> Result<PlayerReplica> {
        let show = crate::slot!(player_create_replica);
        let id = unsafe { show(rt().handle(), self.sel.raw(), source.sel.raw()) };
        if id == 0 {
            return Err(Error("source appearance or viewer unavailable".into()));
        }
        Ok(PlayerReplica {
            id,
            thread: PhantomData,
        })
    }
}
