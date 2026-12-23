## Cancellation, actions and field edits {#reply}

Run `/pier events` or enumerate with [Go](go/events.md#ListEvents), [Zig](zig/server.md#server.listEventsChecked), [C++](cpp/events.md#list_events_checked) or [Rust](rust/event.md#fn.try_list). If the host lists an extra namespace such as `ll::event::player::PlayerChatEvent`, copy the full runtime ID. A suffix works only when unique. Always check the subscription result: enumeration does not install the hook.

**Choose the right phase:** veto `PlayerChangeGameModeEvent`, observe `PlayerModeChangedEvent`. Block an entire explosion with `ExplosionEvent`, or protect just the blocks with `ExplosionBlocksEvent`. A trailing `?` marks a conditional field and is not part of the key. These are key fields, not every possible value. Check `partial`, `_unresolved` and `targetKnown` before relying on a payload.

| Reply | Example SNBT | Limits |
|---|---|---|
| Cancel | `{cancelled:1b}` | `1b` is a byte. Only cancellable events accept this. Intercept an earlier stage for read-only notifications. |
| Edit | `{message:"hello"}` | Send only the keys to change. Never write enriched fields such as `_player` and `_source` back to the engine. |
| `action` | `{action:"keep"}` | On `PlayerKeepInventoryEvent`, retain inventory for this death only, without preventing death. `replace_stack` requires a `replacement` compound. |
| `keep` | `{keep:[[1,64,2]]}` | On `ExplosionBlocksEvent`, protect these cells. Cancellation wins. If `truncated` is 1, an empty list does not mean no blocks are affected. |

Redirect a dimension change in `PlayerChangeDimensionEvent` with `to` or all three of `to_x`, `to_y`, `to_z`. `PlayerDimensionTransferEvent` can veto admission but cannot change dimension. A landing override is valid only for `default_landing`. `PlayerDimensionTransferAcceptedEvent` is not arrival; wait for `PlayerChangedDimensionEvent`.

## Subscribe in four languages {#subscribe}

These examples **block every player drop**. Use a test world. Register on the appropriate host thread after initialization. Priority runs from `0` first to `4` last, with `2` normal. Check errors or null handles, retain the listener on the mod instance and unsubscribe on disable. Dropping a Rust listener unsubscribes. The C++ example assumes ABI and slot checks have passed. Read `PierStr` by length. The write sink and context, as well as Zig's `ev.snbt`, are valid only during the callback.
