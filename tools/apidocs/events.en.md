# Event reference

**{count} event entries**, plus two click base types. Go, Zig and C++ use the ID on the first line. Rust can also use the `names::` constant on the second line. Follow a constant for event-specific notes. IDs starting with `ll::event::` belong to LL; bare names are Pier hooks. Pier labels show which builds compile each hook, not whether it is enabled.

[Examples in four languages](#subscribe) · [Cancellation and edits](#reply) · [Payloads and missing fields](../guide/event-payloads.md) · [Client only](#client)

Run `/pier events` to verify availability. A trailing `?` marks an optional key, not part of its name.
