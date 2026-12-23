# Events

**[Event reference](../events.md)** · Look up subscription IDs, SNBT fields, cancellation and edits. Includes Go, Zig, C++ and Rust examples.

??? note "Section notes in abi.h"

    **the core slots, present since ABI v1**

    **Host information. Thread-safe.**

    World snapshots. Server thread. A successful call sinks one UTF-8 JSON value. False indicates an unavailable world or chunk, or invalid arguments. Chunk queries never load a chunk. The snapshot is independent of later world changes.

## Slots {#slots}

### `subscribe_event` {#subscribe_event}

```c
PierListenerHandle (*subscribe_event)(
    PierModHandle mod,
    PierStr event_id,
    int32_t priority,
    PierEventCb cb,
    void* user
);
```

Subscribe to a LeviLamina event by id (server thread only).

```text
event_id : full id, e.g. "ll::event::PlayerChatEvent". If no exact
           match exists, the loader falls back to a unique suffix
           match ("PlayerChatEvent" works if unambiguous).
priority : 0..4 (Highest..Lowest), 2 = Normal
           (mirrors ll::event::EventPriority).
```

Returns NULL on failure (unknown/ambiguous id).

- Call: `api->subscribe_event(mod, event_id, priority, cb, user)`
- Parameters:
    - mod : `PierModHandle`
    - event_id : `PierStr`
    - priority : `int32_t`
    - cb : `PierEventCb`
    - user : `void*`
- Return type: `PierListenerHandle`
- Section of abi.h: the core slots, present since ABI v1
- Position in the table: slot 4, counting from 0
- Callers in each binding:
    - Go: [`Subscribe`](../go/events.md#Subscribe)
    - Zig: [`subscribe`](../zig/events.md#subscribe)

### `unsubscribe_event` {#unsubscribe_event}

```c
bool (*unsubscribe_event)(PierModHandle mod, PierListenerHandle listener);
```

Remove a listener previously returned by `subscribe_event`. Server thread only.

- Call: `api->unsubscribe_event(mod, listener)`
- Parameters:
    - mod : `PierModHandle`
    - listener : `PierListenerHandle`
- Return type: `bool`
- Section of abi.h: the core slots, present since ABI v1
- Position in the table: slot 5, counting from 0
- Callers in each binding:
    - Go: [`Listener.Unsubscribe`](../go/events.md#Listener.Unsubscribe), [`Raw.UnsubscribeEvent`](../go/raw.md#Raw.UnsubscribeEvent)
    - Zig: [`Listener.unsubscribe`](../zig/events.md#Listener.unsubscribe)

### `list_events` {#list_events}

```c
void (*list_events)(void* ctx, PierStrSink sink);
```

Enumerate all currently registered event ids. Server thread only.

- Call: `api->list_events(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Section of abi.h: the core slots, present since ABI v1
- Position in the table: slot 6, counting from 0
- Callers in each binding:
    - Go: [`ListEvents`](../go/events.md#ListEvents), [`Raw.ListEvents`](../go/raw.md#Raw.ListEvents)
    - Zig: [`server.listEvents`](../zig/server.md#server.listEvents)

### `list_events_checked` {#list_events_checked}

```c
bool (*list_events_checked)(void* ctx, PierStrSink sink);
```

Enumerate event IDs on the server thread. False means enumeration did not finish; discard even IDs already delivered to the sink. An empty successful list is valid.

- Call: `api->list_events_checked(ctx, sink)`
- Parameters:
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 393, counting from 0
- Callers in each binding:
    - Go: [`Raw.ListEventsChecked`](../go/raw.md#Raw.ListEventsChecked)
    - Zig: [`server.listEventsChecked`](../zig/server.md#server.listEventsChecked)

## Types {#types}

### `PierListenerHandle` {#PierListenerHandle}

```c
typedef void* PierListenerHandle;
```

Opaque handle to an event listener.

### `PierEventCb` {#PierEventCb}

```c
typedef void (*PierEventCb)(
    void* user,
    PierStr event_id,
    PierStr snbt,
    void* write_ctx,
    PierStrSink write_back
);
```

Event callback.

```text
event_id : the full event id this listener fired for.
snbt     : event data serialized as SNBT (CompoundTag). For cancellable
           events it contains a `cancelled` byte field.
write_ctx / write_back : to mutate the event (e.g. cancel it, edit the
           chat message), call write_back(write_ctx, new_snbt) with the
           modified SNBT before returning. The loader deserializes it
           back into the event. Calling it zero times leaves the event
           untouched; the last call wins.
```
