# C++ API

A C++ mod compiled with the Pier SDK includes `sdk/abi.h` directly, receives the function table `PierApi` in `pier_main_v3`, and calls `api->slot_name(...)` from then on. The 420 slots of the table are spread over the pages below by subject. Each slot names its section in abi.h and its position in the table, and lists the interfaces of Rust, Go and Zig that call it.

A mod checks once, at load, that the host's table begins with the one it was built against, and calls the slots without a test after that. The [C++ binding](../../cpp/index.md) page shows how, with a complete mod.

`bindings/bridge/pier-bridge.h`, for LeviLamina native plugins calling Pier services, is not part of this reference; see [bridge](../../guide/bridge.md).

**[Event reference](../events.md)** · Look up subscription IDs, SNBT fields, cancellation and edits. Includes Go, Zig, C++ and Rust examples.

| Page | Slots and macros | Types | Constants |
|---|---|---|---|
| [Core](core.md) | 14 | 5 | 2 |
| [Events](events.md) | 4 | 2 | 0 |
| [Commands](commands.md) | 6 | 2 | 0 |
| [Server, ticks and system information](server.md) | 35 | 22 | 33 |
| [World](world.md) | 56 | 0 | 7 |
| [Bulk world editing](edit.md) | 12 | 2 | 0 |
| [Players](player.md) | 66 | 0 | 68 |
| [Actors](entity.md) | 61 | 0 | 65 |
| [Blocks](block.md) | 9 | 0 | 47 |
| [Items and containers](item.md) | 28 | 0 | 52 |
| [Scoreboard](scoreboard.md) | 10 | 0 | 0 |
| [Forms](form.md) | 1 | 1 | 0 |
| [NBT and the key-value database](data.md) | 13 | 3 | 0 |
| [Economy](money.md) | 10 | 1 | 4 |
| [Packets](packet.md) | 6 | 5 | 7 |
| [Simulated players](sim.md) | 4 | 0 | 0 |
| [Client](client.md) | 47 | 8 | 93 |
| [Native escape hatch](native.md) | 11 | 0 | 14 |
| [Custom dimensions](dimensions.md) | 13 | 5 | 20 |
| [Cross-mod](crossmod.md) | 18 | 5 | 8 |
| [Registries](registry.md) | 1 | 0 | 4 |
| [Shared types](types.md) | 0 | 10 | 0 |

## The header of abi.h

The file header states the conventions of the whole ABI:

```text
Pier ABI — sdk/abi.h (ABI v3)

This header is the product: the sole contract between the C++ host
(pier-host plus the capability packages) and an SDK written in any language.
The reference mirror is the pier-sys-rs crate under bindings/, generated from this
file without bindgen; its source reads as an annotated copy of this file.

This file must parse as C. Consumers are "any language", so it uses C11 only:
no std::string_view, no enum class, no nested types. The C++ convenience
wrappers (PierStr to string_view and back) live in pier-support, not here; a
language-specific type in the contract forces every other language to guess
that type's layout. CI compiles this file once as C11 and once as C++20.

Rules for changing this file. These are the only versioning rules anywhere.
  1. While PIER_ABI_VERSION stays the same, PierApi only grows, and only at its
     end. Adding a slot there does not advance the version. Removing a released
     slot, moving it or giving it another signature does.
  2. The binding mirrors and their layout tests are generated from this file,
     and so is the table of stubs the host fills empty slots with
     (tools/gen-abi-stubs.py); CI fails when any of them is stale.

A mod loads on every host of its own ABI version whose table begins with the one
the mod was built against. That is checked once, at load, together with no slot
being NULL, and after it no call tests a slot. So a mod keeps loading, unchanged,
on every later Pier of its version, and one that was built against a longer table
than the host's is refused.

The layout is identical across all build targets. PierApi carries no
conditional compilation: slots for client-only and dimension capabilities are
always present, and a slot whose package was not built into this host points at
a generated stub that answers its declared failure value (zero, false or NULL,
or for a signed status slot the status that means unavailable). Whether a
capability is there is asked through its own query slot (md_is_available,
native_enabled) or the client bit of host_flags.

One verb is one slot with typed parameters. A slot that takes a verb number and
generic arguments makes every verb decode and range-check its arguments, and
every binding encode them again.

Conventions for the whole file; per-slot comments record only the exceptions.
  - A sink, callback or output pointer a slot takes is never NULL; a slot does not
    test it. Where NULL means something (an optional result), the slot says so.
  - Strings are UTF-8 (ptr, len) views and are NOT guaranteed NUL-terminated.
  - A string passed into a callback is owned by the caller and valid only for
    that call; copy it to keep it.
  - A mod hands strings out through a sink callback within the current call
    frame. Ownership never crosses the boundary: this ABI has no "returns a
    pointer the other side must free".
  - Threading: unless a slot says otherwise, call only on the server thread.
    log, gaming_status, schedule and schedule_after are thread-safe. Every
    callback (event, command, scheduled task) fires on the server thread.
  - No address of an engine object or engine function crosses this boundary.
    The native_* group is the one exception, off unless the operator turns it
    on; its section below says what a caller then answers for.
```

```text
World reads (scan)
```

```text
Per-domain payload types
```

```text
Cross-mod event bus FFI types
A mod cannot hand another mod a function pointer: `ModHost::unload`
calls FreeLibrary, so the publisher would be left holding a pointer into an
unmapped dylib. The loader therefore owns the subscription table, with the
same weak_ptr + ticket discipline as Forms.cpp and the mod-scoped scheduler.

The loader never parses `payload` — it is opaque UTF-8 (JSON, SNBT, or
anything else the two mods agree on). Keeping the loader format-agnostic is
deliberate: the alternative is a schema that every publisher has to satisfy
and that the loader has to version.

Topics are plain strings; namespace them (`plot:enter`, not `enter`).
```

```text
Same-toolchain fast lane

bus and service are both "(name, UTF-8 payload) -> UTF-8 payload". That shape
is the cross-language common denominator: a mod in any language can speak it.
The price is a serialization round trip per call, with all type information
lost inside the string.

This lane serves one special case: both sides built by the same toolchain, so
the C-layout function tables in the two dynamic libraries are byte-identical
and pointers can be handed over directly.

The loader owns the name -> lane table (exclusive, like service), validates
the fingerprint, issues and collects leases, and holds a liveness flag that it
clears the moment the provider goes away. It does not interpret a single byte
of data or vtable; both pointers are opaque to it, exactly like a bus payload.

The loader has to be involved because ModHost::unload calls FreeLibrary. The
provider's memory can stay alive by reference counting, but its code section
is unmapped, so the consumer's function pointer becomes a use-after-free. The
crash then lands in the consumer, with nothing in the log pointing at the mod
that just left. Hence:
  1. alive points at one cell on the loader's own heap and is never freed
     (lanes number in the dozens, so this leaks a few dozen uint32). The
     loader writes 0 when the provider goes away, and the consumer reads the
     cell before each call: one plain atomic read, no FFI, no lock. That is
     what "fast" means here, the loader runs no code on the hot path.
  2. When the provider goes away, the loader calls release for every
     outstanding lease before FreeLibrary, so the provider frees its own
     objects inside its own dylib with its own allocator.

Most native languages have no stable ABI. The same contract type compiled
twice into two cdylibs can end up with different field order when compiler
metadata differs, and that is silent memory corruption rather than a crash.
So the check is a fingerprint, not a version number: compiler version, target
triple, contract name and version, and the type identity, size and alignment
of the function table, all folded into one u64. Any difference yields a
different fingerprint, lane_acquire returns PIER_LANE_FINGERPRINT, and not a
single pointer is handed over.

The failure mode is "slow" (the consumer falls back to the service channel),
never undefined behavior. That property is the entire reason this lane is
allowed to exist.

The host compares fingerprints for equality and never interprets them; it has
to be that way, or "add one more item to the fingerprint" would become an ABI
change.
```

```text
Packet interception FFI types
Used by packet_hook_register / packet_conn_hook_register. See the block
comment on those fields in PierApi for the full contract.
```

```text
FFI types for the client capability group. The type declarations are always
present (they take no layout); whether the capability is available is told by
the client bit of PierApi.host_flags.
```

```text
Native escape hatch

Every other slot in this file hands over names and ids, and the host looks the object
up again on each call. The native_* slots are the exception: they hand over raw
addresses of engine functions and engine objects, and they install native detours.
They exist for an engine call this table does not wrap, made by a mod that knows the
engine's own API and LeviLamina's.

The host checks nothing about what a mod does with an address. The caller answers for
the signature and calling convention of a function, the layout of an object on this
exact engine build, the thread it calls on, and the lifetime of every object it was
handed. A pointer from native_player stays valid while that player is online, and
nothing here tells the mod when the player leaves. No exception and no other
unwinding may cross an engine function or a detour.

The group is off unless config.json of the host sets "native_detour": true. While it
is off, every native_* slot except native_enabled returns PIER_NATIVE_DISABLED and
writes no output, and the host logs once per mod, to that mod's logger, which setting
to change. One switch covers the whole group, because an engine object's address
reaches the same memory a detour does.
```

```text
Property and action keys. APPEND-ONLY: never renumber or remove. Unknown
values make the call return false; a safe SDK layer maps that to an
"unsupported" error, which is the forward-compatibility negotiation.
```
