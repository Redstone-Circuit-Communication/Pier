# Adding a language

One file is enough: `packages/pier-abi/include/sdk/abi.h`. It parses as C11, so an FFI
tool takes it directly. Nothing else in this repository is a dependency of a binding.

The reference implementation is `bindings/rust/pier-sys-rs`, the first official binding.
Read the four steps, then read that crate; do not copy it, because the contract is the
header and not any one binding.

## The four steps

### 1. Read `sdk/abi.h`, and only that

The header is the product. Everything else in the repository is one implementation of it.

### 2. Mirror `PierApi`, unconditionally

Declare **every** field, with no target branch anywhere. The layout is identical on every
build target, even when a package is omitted.

This is the one rule whose violation is worst. A conditional field set made the tail
offsets drift per target once, every slot after the fork landed on the wrong function
pointer, and both sides compiled. Do not reintroduce it.

### 3. Export `pier_main_v3`

```c
bool pier_main_v3(const PierApi* api, PierModHandle self, PierModVTable* out);
```

Fill `out` with `struct_size`, `abi_version`, `mod_flags`, `layout` and the lifecycle callbacks.
Use `PIER_MAIN_EXPORT` in C or C++ to export the entry point.

### 4. Validate the host at load

Set `out->layout` to `PIER_ABI_TABLE_LAYOUT` before checking the host. First check that
`api->struct_size >= sizeof(PierApi)`, then compare `abi_version` with `PIER_ABI_VERSION` and
`layout` with `PIER_ABI_LAYOUT` for exact matches and verify that `PIER_FLAG_CLIENT` agrees on
both sides. Last, refuse the host unless `api->table_layout(sizeof(PierApi))` answers
`PIER_ABI_TABLE_LAYOUT`. Reject an incomplete function table at load, before calling into the
host.

## Three rules that are not optional

**A buffer crossing the boundary is allocated and freed by whoever produced it.** The
receiver reads it during the callback and copies anything it keeps. The ABI never returns
a pointer for the other side to free, because that needs an allocator contract and the
two allocators are not the same. Every output goes through a sink.

**Every slot is server-thread only unless the header says otherwise.** The exceptions are
noted per slot.

**A panic or exception must not cross back.** Whatever your language calls unwinding,
stop it at the boundary.

**Nothing in your binding's public surface is removed while the ABI version stays the
same.** Deprecate instead, with your language's own mechanism or a documented note, and
remove in the release whose ABI version changes. That is when every mod is rebuilt anyway.
The one exception is an item that is unsound as declared: fix it at once, but keep the old
spelling compiling where the language allows. Contract §2.5 is the full rule.

## Checking optional features

Server and client builds share one table. If a package is omitted, Pier fills its slots with
stub functions that return zero values or do nothing. A non-null pointer does not prove that
a feature is available. Check `md_is_available()`, `native_enabled()` or the client bit in
`host_flags` as appropriate, and handle the documented result of each call.

## Where a binding lives

`bindings/<language>/`, and not in the unconditional include list of the main repository.
What Pier maintains is the contract.

Section 10 of [`CONTRACT.md`](https://github.com/Redstone-Circuit-Communication/pier/blob/main/CONTRACT.md) is
the authoritative version of this page.
