# Compatibility

## Versions

A Pier release is numbered `<BDS major>.<BDS minor>.<release>`, so the first two parts
name the BDS the release was built for and the third counts releases against it.

| Pier    | BDS     | LeviLamina | Notes       |
|---------|---------|------------|-------------|
| 26.60.4 | 1.26.60 | 26.60.12 (server), 26.60.7 (client) | ABI v3 |
| 26.60.3 | 1.26.60 | 26.60.12 (server), 26.60.7 (client) | ABI v3 |
| 26.60.2 | 1.26.60 | 26.60.12 (server), 26.60.7 (client) | ABI v3 |
| 26.60.1 | 1.26.60 | 26.60.7 | ABI v2 |
| 26.51.4 | 1.26.51 | 26.51.7    |             |
| 26.51.3 | 1.26.51 | 26.51.7    |             |
| 26.51.2 | 1.26.51 | 26.51.5    |             |
| 26.51.1 | 1.26.51 | 26.51.5    |             |
| 26.40.3 | 1.26.40 | 26.40.0    |             |
| 26.40.2 | 1.26.40 | 26.40.0    |             |
| 26.40.1 | 1.26.40 | 26.40.0    |             |
| 26.40.0 | 1.26.40 | 26.40.0    | Pre-release |
| 26.32.2 | 1.26.32 | 26.32.1    | Pre-release |
| 26.32.1 | 1.26.32 | 26.32.1    |             |
| 26.20.2 | 1.26.20 | 26.20.4    |             |
| 26.20.1 | 1.26.20 | 26.20.4    |             |

A row is not a range. Each release is built against the one BDS its number names and does
not run on the others: Mojang's 26.32 build inlined away about a third of the functions
LeviLamina could declare in 26.20, so a 26.32 host calls things a 26.20 engine does not
have and the reverse. Match the row, do not interpolate between them.

## Upgrading to Pier 26.60.2

1. Back up the world and mod data. If a mod generated terrain with the old terrain packs,
   migrate the world offline or start a separate save. Reusing a dimension name does not convert chunks.
2. Install `pier-server-windows-x64.zip` on BDS or `pier-client-windows-x64.zip` on Windows clients.
   The host and mod must target the same side (`PIER_FLAG_CLIENT`).
3. Replace every ABI v2 DLL. Authors should rebuild against tag `v26.60.2` (Rust crates 3.0.0)
   and export `pier_main_v3`. Renaming the old entry point alone is not enough.
4. Run `/pier abi` to check for ABI v3 and `/pier list` to confirm the expected mods loaded.

## Matching the ABI

A matching BDS version does not imply a matching ABI. The [handshake](abi.md) checks the
exact ABI version, and that the table the mod was built against is the beginning of the
host's. A mod therefore runs on the Pier it was built for and on every later one of the same
ABI version, without a rebuild. On an earlier one it is refused if the table was shorter then:
update Pier, or build the mod with the SDK of the Pier it has to run on. A development build
whose table grew by other slots is refused too, even when it is labeled v3. For Rust,
`ctx.host_abi()` returns the version and table size.

## Optional external dependencies

[LegacyMoney](https://github.com/LiteLDev/LegacyMoney) is delay-loaded. A server without
it starts normally, the `money` calls return failure values, and everything else is
unaffected. The `money` module documents which value each call returns.

## What is not promised

The Rust SDK can evolve independently of the ABI. Pin your SDK tag and review the release notes before upgrading.
