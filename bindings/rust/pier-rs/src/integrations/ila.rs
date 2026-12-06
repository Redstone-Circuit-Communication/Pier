//! Events registered by iListenAttentively (ILA). Requires the `ila` Cargo feature (`lia` is
//! an alias). Pier's own event names and listeners do not require this feature or ILA.

use crate::plugin::event::{self, Event, Listener, Priority};
use crate::rt::error::{Error, Result};
use std::collections::BTreeSet;

const PREFIX: &str = "ila::";

/// Takes a snapshot of the event registry. Call after server startup, and again after a mod
/// reload. Without ILA, the snapshot contains no ILA events. A host without registry enumeration
/// returns an error instead.
pub fn events() -> Result<IlaEvents> {
    Ok(IlaEvents::from_registry(event::try_list()?))
}

/// A snapshot of ILA event IDs, including those that share a name with a Pier provider.
#[derive(Debug, Default)]
pub struct IlaEvents {
    ids: BTreeSet<String>,
    bare: BTreeSet<String>,
}

impl IlaEvents {
    fn from_registry(registry: Vec<String>) -> Self {
        let mut catalog = Self::default();
        for id in registry {
            if id.starts_with(PREFIX) {
                catalog.ids.insert(id);
            } else if !id.contains([':', '.']) {
                catalog.bare.insert(id);
            }
        }
        catalog
    }

    /// Full ILA IDs in sorted order, with duplicate emitter registrations removed.
    pub fn ids(&self) -> impl ExactSizeIterator<Item = &str> {
        self.ids.iter().map(String::as_str)
    }

    /// Subscribes to a full `ila::` ID. An absent ID returns `Ok(None)` without asking the host
    /// to subscribe or logging a missing optional dependency. Keep the listener to stay subscribed.
    /// A matching bare ID is refused: Pier resolves providers first and could deliver a different
    /// payload. Registry enumeration does not identify which bare IDs belong to providers.
    pub fn subscribe_if_present(
        &self,
        id: &str,
        priority: Priority,
        handler: impl Fn(&mut Event<'_>) + Send + Sync + 'static,
    ) -> Result<Option<Listener>> {
        if !self.can_subscribe(id)? {
            return Ok(None);
        }
        event::subscribe_with(id, priority, handler).map(Some)
    }

    fn can_subscribe(&self, id: &str) -> Result<bool> {
        let name = id
            .strip_prefix(PREFIX)
            .filter(|name| !name.is_empty())
            .ok_or_else(|| {
                Error(format!(
                    "expected a full ILA event ID starting with `{PREFIX}`, got `{id}`"
                ))
            })?;
        if !self.ids.contains(id) {
            return Ok(false);
        }
        let short = name.rsplit([':', '.']).next().unwrap_or(name);
        if self.bare.contains(short) {
            return Err(Error(format!(
                "`{id}` shares the bare ID `{short}`; this host cannot guarantee ILA dispatch"
            )));
        }
        Ok(true)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn only_full_ila_ids_survive_and_emitters_are_deduplicated() {
        let id = "ila::mc::LevelTickAfterEvent";
        let packet = "ila::mc::SendPacketAfterEvent<class TextPacket>";
        let catalog = IlaEvents::from_registry(
            [packet, id, "ll::event::LevelTickEvent", "notila::Other", id]
                .map(str::to_owned)
                .into(),
        );
        assert_eq!(catalog.ids().collect::<Vec<_>>(), [id, packet]);
        assert!(catalog.can_subscribe(id).unwrap());
        assert!(catalog.can_subscribe(packet).unwrap());
    }

    #[test]
    fn absence_is_silent_and_provider_collisions_never_subscribe() {
        let id = "ila::mc::ActorDestroyBlockEvent";
        let short = "ActorDestroyBlockEvent";
        let mut catalog = IlaEvents::from_registry(vec![short.to_owned()]);
        assert!(catalog
            .subscribe_if_present(id, Priority::Normal, |_| {})
            .unwrap()
            .is_none());
        assert!(catalog
            .subscribe_if_present(short, Priority::Normal, |_| {})
            .is_err());
        catalog.ids.insert(id.to_owned());
        assert!(catalog
            .subscribe_if_present(id, Priority::Normal, |_| {})
            .is_err());
    }
}
