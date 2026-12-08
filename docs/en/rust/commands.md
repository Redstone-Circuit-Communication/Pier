# Commands

## Raw text

```rust
use levilamina::plugin::command::{self, CommandPermission};

command::register("hello", "Say hello", CommandPermission::Any, |inv| {
    let who = if inv.raw().is_empty() {
        inv.origin().name
    } else {
        inv.raw().to_owned()
    };
    inv.success(&format!("Hello, {who}!"));
})?;
```

`inv.raw()` is everything after `/hello`, parsed by you.

## Typed overloads

Declaring the parameters lets the engine parse and complete them, so a player sees
argument hints on the client:

```rust
use levilamina::plugin::command::{self, CommandPermission, ParamType};

command::builder("plot", "Plot management", CommandPermission::Any)
    .overload(|o| {
        o.required("action", ParamType::String)
            .optional("target", ParamType::Player)
    })
    .register(|inv| {
        match inv.arg_str("action").unwrap_or("") {
            "claim" => inv.success("claimed"),
            "info" => inv.success("..."),
            _ => inv.error("unrecognized subcommand"),
        }
    })?;
```

`arg_str`, `arg_i64`, `arg_f64` and `arg_bool` read a named argument; `arg` gives the raw
`NbtValue`. An omitted optional argument reads as `None`.

At least one overload is required. A builder with none is refused with a message saying
to use `command::register` instead, rather than leaving a bare registration failure to be
guessed at.

## Derive a typed command tree (optional feature)

Enable the macros feature on pier-rs to define a command and its typed arguments as Rust structs. For ordinary arguments, the Rust type determines both the native `ParamType` and how its payload is decoded: `String` means plain text, while `types::Player` means a player-selector parameter with player and selector completion. Use `#[command(choices)]` for a fixed enum, `#[command(soft_enum)]` with a `SoftEnum` type for a mutable enum, and nested structs for subcommands. The field name is a subcommand word unless `rename` is provided.

~~~toml
[dependencies]
levilamina = { package = "pier-rs", version = "4", features = ["macros"] }
~~~

~~~rust
use levilamina::plugin::command::{self, types};
use levilamina::{Command, CommandEnum, SoftEnum};

#[derive(CommandEnum)]
enum Action {
    Claim,
    Info,
}

#[derive(Command)]
struct Rate {
    #[command(required)]
    score: i32,
}

#[derive(Command)]
#[command(name = "plot", description = "Plot management", permission = Any, terminal)]
struct Plot {
    #[command(choices)]
    action: Action,
    #[command(optional)]
    target: Option<types::Player>,
    rate: Rate,
}

Plot::register(|args, inv| {
    if let Some(rate) = args.rate {
        inv.success(&format!("rating: {}", rate.score));
    } else {
        match args.action {
            Action::Claim => inv.success("claimed"),
            Action::Info => inv.success("plot information"),
        }
    }
})?;
~~~

Plot::register generates the overloads and decodes them into an owned argument tree. Nested struct fields are optional branches in that tree; their fields are available only when the branch was selected. The terminal option also registers the parent path itself. A nested struct may use `#[command(terminal)]` without a command name to make its own path executable as well as its children. The built-in `types::Player` value contains all selector matches, not a single player. Add `#[command(subcommand)]` to force a custom struct field to be treated as a child, or `#[command(argument)]` when a custom type implementing `plugin::command::CommandValue` should be treated as an argument. Static enum definitions with the same name and values can be registered again safely during a mod reload.

A selector argument must use a selector-aware Rust type. This example makes the distinction explicit:

```rust
#[derive(Debug, SoftEnum)]
#[command(name = "membership_groups")]
enum MembershipGroup {
    Member,
    Moderator,
}

#[derive(Command)]
#[command(name = "membership", description = "Manage memberships")]
struct Membership {
    player: types::Player,
    #[command(soft_enum)]
    group: MembershipGroup,
}

Membership::register(|args, inv| {
    for player in args.player {
        inv.success(&format!("{} belongs to {:?}", player.name, args.group));
    }
})?;

// The derived soft enum is registered with its initial values automatically.
command::update_soft_enum(
    MembershipGroup::NAME,
    levilamina::SoftEnumOp::Set,
    &["member"],
)?;
```

A derived `SoftEnum` must be a unit-variant enum. Variant names become lowercase underscore values by default; `#[command(rename = "...")]` customizes one value, and `#[command(name = "...")]` fixes the enum's runtime name. Re-registering the same name and initial values is safe during a mod reload; changing the definition requires a new name or server restart. Keep runtime updates within the declared variants for type-safe decoding. For an open-ended set of values, use `String` with `#[command(soft_enum = "membership_groups")]`, then register and update that name yourself with `register_soft_enum` and `update_soft_enum`.


## Dispatch mutually exclusive subcommands

With the `macros` feature, deriving `Command` on `enum Travel` generates `TravelArgs` for the handler. Each variant is a unit word or wraps one derived struct or enum. `#[command(rename = "...")]` changes the word sent to the client.

```rust
use levilamina::{Command, plugin::command::types};

#[derive(Command)]
struct Target { player: types::Player }

#[derive(Command)]
#[command(name = "travel", permission = Any)]
enum Travel {
    Visit(Target),
    Cave(Target),
    Help,
}

Travel::register(|args, out| match args {
    TravelArgs::Visit(args) | TravelArgs::Cave(args) => {
        out.success(&format!("Selected {} player(s)", args.player.len()));
    }
    TravelArgs::Help => out.success("Use /travel visit <player> or /travel cave <player>"),
})?;
```

`visit` and `cave` share one native enum followed by a `Player` selector. `help` has its own literal overload. Grouping uses the complete argument schema, including parameter names, types, enum definitions and optionality. The same rules apply inside a nested enum. A server restart applies a changed overload shape to a command already registered with Bedrock.

## Sibling words are one enum

Words that take the same arguments go into one enum parameter, not one `text` literal
each. The client lists every overload as its own line, so three literals read as three
unrelated commands where one enum reads as one command with a choice:

```rust
command::register_enum("plot_simple", &[("menu", 0), ("help", 1), ("status", 2)])?;
command::builder("plot", "Plots", CommandPermission::Any)
    .overload(|o| o.required_enum("simple", ParamType::Enum, "plot_simple"))
    // A word followed by arguments of its own stays a literal.
    .overload(|o| o.text("verb", "rate").required("score", ParamType::Int))
    .register(handler)?;
```

The handler reads the word from whichever parameter carries it. Register each word once,
and let the console through every permission gate: what it cannot do is what needs a
player, and such a command says that instead. The rule is CONTRACT.md 6.1.

## Success and error are different channels

```rust
inv.success("done");
inv.error("that plot is not yours");
```

The client colours them differently, and a command block reads the difference. A failed
command must not go out on the success channel.

## Registration is one way

Bedrock cannot remove a command. One registered by your mod lives until the server stops;
while your mod is disabled the host mutes the callback and re-enabling resumes it.

Two consequences:

- There is no `unregister` and no handle that deregisters on drop.
- Registering in `on_enable` has to survive running more than once. Re-registering the
  same name only swaps the callback, so that part is already safe.

A re-registration that *changes the shape* is refused: a Bedrock command cannot change
once built. The message says to restart the server to adopt the new declaration.

## Origin is a name, not an identity

```rust
let origin = inv.origin();
origin.name      // a player name, or the console
origin.kind      // CommandOriginType: 0 is a player, 7 the dedicated server console
origin.at        // Option, since the console has no position
```

A permission decision uses `kind` plus your own player table. A name goes through the
display-name fallback, so it is not an identity. See
[Errors and logging](errors.md#identity) for why that matters.
