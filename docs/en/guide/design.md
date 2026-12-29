# How Pier is designed

Every mechanism here exists because of something in [Why Pier exists](why.md). This page is
the C++ side: what the host does and why it is arranged that way. A mod author does not
need it, but a binding author does, and anyone judging whether to build on Pier should
read it.

The rules are in [`CONTRACT.md`](https://github.com/Redstone-Circuit-Communication/pier/blob/main/CONTRACT.md),
with the reasoning for each.

## Everything starts from the header

`packages/pier-abi/include/sdk/abi.h` is the deliverable. Everything else in the
repository is one implementation of it, and any change that bends the ABI to suit the
implementation is going the wrong way.

That is why it has to parse as **C11**: the consumers are any language, and C is the one
they all read. CI compiles it as C11 and as C++20 on every push, and a check rejects a C++
spelling or a platform-dependent width appearing in it.

## Eight packages, edges pointing one way

```
pier-abi        pure C header, no sources, no dependencies      <- the contract
   ^
pier-support    small shared utilities
   ^
pier-host       the mod lifecycle, the SPI registry, the owner of PierApi
   ^
   |-- pier-api           the core domains
   |-- pier-hooks         events synthesized with native detours
   |-- pier-lane          the same-toolchain fast lane          (optional)
   |-- pier-dimensions    custom dimensions                     (optional)
   +-- pier-client        client-only slots                     (client builds)
```

Arrows point upward only, and that graph is the complete set of edges. Capability packages
neither include nor link one another.

A superfluous edge counts as a violation too. An unused sideways entry in `add_deps`
causes no trouble today while demoting "this edge does not exist" from a structural fact
to a coincidence, and the next person reaching for it is stopped by neither compilation
nor linking. The `pkg-layering` check reads both graphs, the link graph and the include
graph.

## Capability packages register themselves

The loader's dispatch table called each package's functions directly, which is what made
an optional package impossible to drop. Pier reverses the edge.

A capability package registers itself with the host through a service provider interface,
at four points:

| What it registers | When the host uses it |
|---|---|
| A slot pack | Filling `PierApi` at load time |
| Teardown steps, with a stage number | At unload, in ascending stage order |
| An unload veto | Asked before an unload is allowed |
| An event provider | While a subscription is being resolved |

Omit a package and the host fills its slots with generated stubs. The build matrix tests
client and server builds with each optional package removed in turn.

Self-registration has one precondition worth naming: every package is compiled as an
object library rather than a static one. A static library lets the linker discard a
translation unit with no external reference, and those registrations are file-level static
objects with exactly no external reference. The symptom of one being discarded is a
capability silently disappearing. That is in the contract, and a check guards it, because
it was violated once after being written down.

## Every target shares one table

Keeping every slot in the same position prevents a server binding from reading a different
function at the same offset on a client build. The [ABI guide](abi.md) explains how to
check for optional features.

`tools/gen-rust-sys.py` generates the Rust mirror and layout tests from `abi.h`. The tests
compare field offsets and sizes against the C compiler, not just the names of the slots.

## One check at load time

The binding checks the ABI version, layout, size and target during the [handshake](abi.md).
After that, a call does not need a table-length or null check.

## What crosses the boundary: names and ids

Nothing crosses the ABI as a pointer into the server. A player is a selector, an actor is
an `ActorUniqueID`, a block is a dimension and a coordinate. Every call resolves again.

A handle can therefore be kept across ticks: once the actor is gone a call returns an
error instead of jumping into freed memory. The cost is a lookup per call, which is the
right trade for a boundary whose other side is code Pier does not control.

One identity rule is worth stating because it is a security property. A player selector by
**name** falls back to the display name when no account name matches, and another mod can
change a display name. A player who sets theirs to the account name of an offline player
would redirect every by-name call onto themselves. Permissions, economy and ownership take
an xuid, and the Rust binding writes that distinction into the type so it is visible at
the call site.

## Whoever allocates a buffer frees it

Any buffer crossing the boundary is allocated and freed by its producer, and the receiver
copies anything it keeps.

| Shape | Allocated by | The receiver may |
|---|---|---|
| `PierStr`, a pointer and a length | the caller | read it before returning, and copy what it keeps |
| A sink callback | the host | copy inside the sink; the pointer dies on return |
| A lane's `data` and `vtable` | the provider | call while the liveness flag holds |

The ABI never returns a pointer for the other side to free. That needs an allocator
contract across the boundary and the two allocators are not the same. Every output goes
through a sink.

Structured data is SNBT rather than a struct passed by value, so a language that cannot
express the engine's memory layout does not have to.

## When a slot cannot answer

A slot that cannot answer does one of three things: it returns a value that can mean "no
answer"; it logs, falls back, and says in the log what it fell back to; or it refuses.

Take a function deciding whether a player may enter a plot, which cannot answer when the
player cannot be read. Returning a bare boolean, it would give `false` and the caller could
not tell "may not enter" from "unknown", or give `true` and let the unreadable player in. So
the return type of such a function has room for the third case.

A log line says what to do next. For a failed subscription it says that the event does not
exist on this BDS version and lists the nearby ids from the registry, and the reader knows
which name to fix.

## How an event name is matched

One matcher, `idMatches`, accepts an exact id or a suffix that starts at a namespace
separator, and no substring. With two matchers, one by substring and one by suffix, the same
name could match a different event in each place.

Resolution goes in this order, and the step that claims a name answers for it:

1. An event provider claims it. A failed subscription then reports an error rather than
   falling through to another path.
2. An exact registry name, then a unique suffix.
3. Everything failing reports an error and lists the nearby ids.

A provider comes before the registry because the emitter of a command event is *in* the
registry while LeviLamina dispatches it only to typed listeners: the dynamic path finds it
and cannot receive it. Such a provider declares that it covers the registry path. A purely
synthetic event declares that it does not, and warns the day an id with the same suffix
appears upstream, because that shadowing has to be visible.

## How the contract grows

Within an ABI version the table only grows, at its end. Adding a slot there needs no new
version, and a mod built before it keeps loading unchanged. Removing, reordering or changing a
released slot requires a new ABI version. CI checks `tools/abi-v3.slots`,
`tools/abi-v3.values` and both fingerprints. See [Compatibility](compatibility.md) for the v3
upgrade steps.

## The checks in the repository

The object-library rule was first only written in the contract, and a delivery note said it
held; then it was broken in the four packages that depend on self-registration. Since then
every rule has a script in `tools/checks/`.

`python3 tools/run-checks.py` runs the lot. They find what neither the compiler nor clippy
can:

| | |
|---|---|
| `abi-c-parse` | the header compiles as C11 and as C++20 |
| `abi-additive` | the ABI table, values and layout match the baseline |
| `abi-fixed-width` | no platform-dependent width in the contract |
| `abi-no-lang` | no consumer language's spelling or types in the header |
| `pkg-layering` | both graphs follow the package diagram |
| `object-kind` | every package is an object library |
| `optional-drops` | no optional package's symbols are referenced across packages |
| `sys-mirrors-abi` | the Rust mirror matches parameter by parameter |
| `manifest-matches-host` | an example manifest really loads |
| `host-loadable` | the memory operators and mod registration reach the artifact |
| `comment-claims` | a comment claiming an exception is caught has a catch beside it |
| `no-silent-fallback` | no catch block that drops an exception without a trace |

The three at the end of that list share a shape worth naming: what they watch is
**invisible at compile time and reported at load time, in words that have nothing to do
with the build**. A mod with a wrong manifest type is never scanned and reports nothing.
A build with no memory operators links fine and is refused when the server starts.

Each check states what it covers and what it cannot see, and a delivery note may copy that
sentence and nothing stronger. A passing script means the mechanical rule holds, not that
the property does.
