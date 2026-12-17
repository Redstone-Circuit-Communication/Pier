# FAQ

## Which languages can I write a mod in?

Any language that can export a C function from a DLL. Rust, Go, Zig and C++ are official; the
[Adding a language](adding-a-language.md) guide is the whole list of what a new binding
has to do.

## Do I have to rebuild my mod when Pier updates?

Rebuild when the ABI changes. In particular, Pier 26.60.1 and 26.60.2 target the same BDS
but use different ABIs. Follow the [upgrade steps](compatibility.md) before switching.

## How do I get the killer from a death event?

From the damage source of `MobDieEvent` or `PlayerDieEvent`: `attackerUid` is the actor
responsible, the shooter for a projectile, and `attacker` describes it while it exists.
[Event payloads](event-payloads.md#who-killed-whom) has the details.

## Can Pier stop a mod that hangs the server?

It can name it and restart the server, not stop the mod alone. A mod runs on the server's
own threads, and no thread can be pulled out of code that holds locks without leaving them
held. The [watchdog](configuration.md#watchdog) logs the mod and ends the process so a
supervisor restarts it.

## Does Pier work on the client?

Yes. Install the client archive and use client-target mods. The [bridge](bridge.md) is server only.

## How do I check whether a feature is available?

Use the feature query, such as `md_is_available()` for custom dimensions. A non-null
[ABI slot](abi.md) can point to a stub when a package is omitted.

## Can a LeviLamina C++ plugin call into a Pier mod?

Through the [bridge](bridge.md): a single header that lets a native plugin call the
services Pier mods register, by name, without linking against Pier.
