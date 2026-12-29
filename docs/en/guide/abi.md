# The ABI

The contract is one file:
[`packages/pier-abi/include/sdk/abi.h`](https://github.com/Redstone-Circuit-Communication/pier/blob/main/packages/pier-abi/include/sdk/abi.h).

It parses as C11 and as C++20, and CI compiles it both ways on every push. It is also the
reference documentation: every slot carries what its parameters mean, what it returns on
failure, and what it requires of threads. A binding author in any language has nothing
else to read, which is why that header is exempt from the comment budgets the rest of the
repository follows.

This page covers the shape. Read the header for the slots.

## The shape

```c
typedef struct PierApi {
    uint32_t struct_size;     /* the length THIS host compiled */
    uint32_t abi_version;
    uint32_t host_flags;      /* bit 0: PIER_FLAG_CLIENT */
    uint32_t layout;          /* PIER_ABI_LAYOUT */

    /* ... */
} PierApi;
```

Server and client builds share one table. If a package is omitted, Pier fills its slots with
stub functions that return zero values or do nothing. A non-null pointer does not prove that
a feature is available. Check `md_is_available()`, `native_enabled()` or the client bit in
`host_flags` as appropriate, and handle the documented result of each call.

## Load-time checks

Set `out->layout` to `PIER_ABI_TABLE_LAYOUT` before checking the host. First check that
`api->struct_size >= sizeof(PierApi)`, then compare `abi_version` with `PIER_ABI_VERSION` and
`layout` with `PIER_ABI_LAYOUT` for exact matches and verify that `PIER_FLAG_CLIENT` agrees on
both sides. Last, `api->table_layout(sizeof(PierApi))` has to answer `PIER_ABI_TABLE_LAYOUT`:
the host's table can be longer than yours, and this says that it begins with yours. Reject an
incomplete function table at load, before calling into the host.

The host checks the same from its side. A mod built against an earlier table of the version
is accepted; one built against a longer or a different table is refused.

## Ownership

Any buffer crossing the boundary is allocated and freed by whoever produced it. The
receiver reads it during the callback and copies anything it keeps.

| Shape | Allocated by | The receiver may |
|---|---|---|
| `PierStr` (pointer and length) | the caller | read it before returning, and copy what it keeps |
| A sink callback | the host | copy inside the sink; the pointer dies on return |
| A lane's `data` and `vtable` | the provider | call only while the liveness flag is true |

The ABI never returns a pointer for the other side to free. That would need an allocator
contract across the boundary, and the two allocators are not the same. Every output goes
through a sink.

## Structured data is SNBT

Event payloads, forms, items, block
states, actor snapshots, command arguments and service requests are all SNBT strings.

The Rust SDK parses them for you through `NbtValue`. A binding in another language either
writes an SNBT parser or goes through `nbt_snbt_to_binary` and uses an existing NBT
library.

## Threads

Every slot is server-thread only by default, and each exception is noted on the slot.
`schedule_for`, `log` and the `kvdb_*` family are the ones marked thread safe.

Packet interception callbacks are the exception in the other direction: they do not run
on the server thread at all.

## Evolution

Within an ABI version the table only grows, at its end. Adding a slot there needs no new
version, and a mod built before it keeps loading unchanged. Removing, reordering or changing a
released slot requires a new ABI version. CI checks `tools/abi-v3.slots`,
`tools/abi-v3.values` and both fingerprints. See [Compatibility](compatibility.md) for the v3
upgrade steps.

To add a slot, declare it after the last one in `abi.h`, then run
`tools/checks/abi_additive.py --bless` and the generators that `tools/run-checks.py` names.

## Seeing it on a real host

`tools/pier-probe` is a mod that walks the whole table and reports, for each slot,
whether the host provides it and what it answers. It reads only, so it is safe on a
server with players on it.

It also demonstrates the claim this page makes. The mod includes `sdk/abi.h`, links no
library and needs no build system: `build-msvc.bat` is one `cl` invocation. If a future
change made that untrue, the ABI would have grown a dependency it does not admit to.

Write the entry point with `PIER_MAIN_EXPORT`, which the header defines. Declaring the
symbol does not export it: a Windows DLL exports only what is marked, so a plain
declaration builds and then fails to load. An ELF build exports it by default,
which is what makes this worth stating rather than leaving to the reader.

`ABSENT` indicates an incomplete table, not an optional package. `REFUSED` means the call
reported failure. `THREW` indicates an exception crossing the ABI boundary.
