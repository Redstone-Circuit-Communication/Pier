=== "Go"

    ```go
    func blockDrops() (*levilamina.Listener, error) {
        return levilamina.Subscribe("PlayerDropItemEvent", levilamina.PriorityNormal,
            func(ev *levilamina.Event) { ev.Cancel() })
    }
    ```

    [Subscribe](go/events.md#Subscribe) · [Event.Payload](go/events.md#Event.Payload) · [Event.Set](go/events.md#Event.Set) · [Listener.Unsubscribe](go/events.md#Listener.Unsubscribe)

=== "Zig"

    ```zig
    const ll = @import("levilamina");

    fn onDrop(ev: *const ll.Event) void {
        ev.cancel();
    }

    fn blockDrops() !ll.Listener {
        return ll.subscribe("PlayerDropItemEvent", .normal, onDrop);
    }
    ```

    [subscribe](zig/events.md#subscribe) · [Event.snbt](zig/events.md#Event) · [Event.writeBack](zig/events.md#Event.writeBack) · [Listener.unsubscribe](zig/events.md#Listener.unsubscribe)

=== "C++"

    ```cpp
    #include "sdk/abi.h"

    static void onDrop(void*, PierStr, PierStr, void* ctx, PierStrSink write) {
        constexpr char reply[] = "{cancelled:1b}";
        if (write) write(ctx, PierStr{reply, sizeof(reply) - 1});
    }

    PierListenerHandle blockDrops(const PierApi* api, PierModHandle mod) {
        constexpr char id[] = "PlayerDropItemEvent";
        return api->subscribe_event(mod, PierStr{id, sizeof(id) - 1}, 2, onDrop, nullptr);
    }
    ```

    [subscribe_event](cpp/events.md#subscribe_event) · [PierEventCb](cpp/events.md#PierEventCb) · [unsubscribe_event](cpp/events.md#unsubscribe_event)

=== "Rust"

    ```rust
    use levilamina::plugin::event::{self, names};

    let listener = event::subscribe(names::PLAYER_DROP_ITEM, |ev| {
        if let Err(err) = ev.cancel() {
            eprintln!("Cannot cancel drop: {err}");
        }
    })?;
    ```

    [subscribe](rust/event.md#fn.subscribe) · [Event::cancel](rust/event.md#Event.cancel) · [names](rust/event-names.md)
