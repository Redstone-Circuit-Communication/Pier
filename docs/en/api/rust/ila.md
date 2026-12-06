# levilamina::integrations::ila

Events registered by iListenAttentively (ILA). Requires the `ila` Cargo feature (`lia` is
an alias). Pier's own event names and listeners do not require this feature or ILA.

## Functions {#functions}

### `integrations::ila::events` {#fn.events}

```rust
pub fn events() -> Result<IlaEvents>
```

Takes a snapshot of the event registry. Call after server startup, and again after a mod
reload. Without ILA, the snapshot contains no ILA events. A host without registry enumeration
returns an error instead.

- Return type: `Result<IlaEvents>`
- Slots: [`list_events`](../cpp/events.md#list_events)

## `IlaEvents` {#IlaEvents}

```rust
pub struct IlaEvents {
    // private fields
}
```

A snapshot of ILA event IDs, including those that share a name with a Pier provider.

- Implements: `Debug`, `Default`

### `IlaEvents::ids` {#IlaEvents.ids}

```rust
pub fn ids(&self) -> impl ExactSizeIterator<Item = &str>
```

Full ILA IDs in sorted order, with duplicate emitter registrations removed.

- Return type: `impl ExactSizeIterator<Item = &str>`

### `IlaEvents::subscribe_if_present` {#IlaEvents.subscribe_if_present}

```rust
pub fn subscribe_if_present(
        &self,
        id: &str,
        priority: Priority,
        handler: impl Fn(&mut Event<'_>) + Send + Sync + 'static,
    ) -> Result<Option<Listener>>
```

Subscribes to a full `ila::` ID. An absent ID returns `Ok(None)` without asking the host
to subscribe or logging a missing optional dependency. Keep the listener to stay subscribed.
A matching bare ID is refused: Pier resolves providers first and could deliver a different
payload. Registry enumeration does not identify which bare IDs belong to providers.

- Parameters:
    - id : `&str`
    - priority : `Priority`
    - handler : `impl Fn(&mut Event<'_>) + Send + Sync + 'static`
- Return type: `Result<Option<Listener>>`
- Slots: [`subscribe_event`](../cpp/events.md#subscribe_event)
