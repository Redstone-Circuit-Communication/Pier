# levilamina::game::player

Players: addressed by selector and resolved again on every call.

**Only an xuid may be used as a key**

When `PlayerSel::Name` matches no account name on the host side it falls back to the display
name, which another mod can change. A player setting their display name to the account name of
an offline player redirects every by-name call onto themselves. Permission, economy and
ownership decisions all use [`Player::by_xuid`](player.md#Player.by_xuid); see the module documentation of [`crate::game::selector`](player.md).

**A player is an actor too**

[`Player::as_entity`](player.md#Player.as_entity) goes through `player_resolve` for an `ActorUniqueID`, after which the
whole of [`crate::game::entity::Entity`](entity.md#Entity) applies. The two APIs are complementary: player-specific
things such as inventory, ability bits, titles and kicking are here, and actor-general ones such
as health, teleporting and tags are there.

## Functions {#functions}

### `game::selector::dimension_selector` {#fn.dimension_selector}

```rust
pub fn dimension_selector(dim: i32) -> Option<String>
```

The name of a dimension in command text, for `execute in <sel> run ...`.

The three vanilla dimensions have fixed names. The name of a custom dimension, with an
id of 3 or above, comes from [`crate::game::dimensions::list`](dimensions.md#fn.list), so that branch crosses the
ABI once and is slower than the three vanilla ones.

A `None` means the dimension has no usable selector: the id is negative, or it was
never registered.
`dim.to_string()` must not be used as a fallback: `execute in 3` is not a valid command,
the assembled command fails on the engine side, and the failure message shows nothing
about the cause being here.

- Parameters:
    - dim : `i32`
- Return type: `Option<String>`
- Slots: [`md_list_dimensions`](../cpp/dimensions.md#md_list_dimensions)

## `Player` {#Player}

```rust
pub struct Player {
    // private fields
}
```

One player. It holds a selector and no pointer.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`, `Hash`, `Display`, `From`, `CommandValue`

### `Player::by_name` {#Player.by_name}

```rust
pub fn by_name(name: impl Into<String>) -> Player
```

By name. This goes through the display-name fallback, so identity uses
[`Player::by_xuid`](player.md#Player.by_xuid).

- Parameters:
    - name : `impl Into<String>`
- Return type: `Player`

### `Player::by_xuid` {#Player.by_xuid}

```rust
pub fn by_xuid(xuid: impl Into<String>) -> Player
```

By xuid: unique, unforgeable and unchangeable by the player.

- Parameters:
    - xuid : `impl Into<String>`
- Return type: `Player`

### `Player::by_uuid` {#Player.by_uuid}

```rust
pub fn by_uuid(uuid: impl Into<String>) -> Player
```

Creates a player selector from the engine UUID.

- Parameters:
    - uuid : `impl Into<String>`
- Return type: `Player`

### `Player::from_sel` {#Player.from_sel}

```rust
pub fn from_sel(sel: PlayerSel) -> Player
```

Creates a player handle from an existing selector.

- Parameters:
    - sel : `PlayerSel`
- Return type: `Player`

### `Player::sel` {#Player.sel}

```rust
pub fn sel(&self) -> &PlayerSel
```

Returns the selector used by this player handle.

- Return type: `&PlayerSel`

### `Player::list` {#Player.list}

```rust
pub fn list() -> Vec<PlayerInfo>
```

The list of online players.

The host sinks one SNBT per player. An unparsable entry is skipped with a warning
rather than emptying the whole table: one bad entry should not make who is on the
server unanswerable. Every ABI v2 host fills `list_players`, server and client alike,
so an empty list means that nobody is online.

- Return type: `Vec<PlayerInfo>`
- Slots: [`list_players`](../cpp/player.md#list_players), [`list_players`](../cpp/player.md#list_players)

### `Player::broadcast` {#Player.broadcast}

```rust
pub fn broadcast(msg: &str) -> Result<()>
```

Sends one message to every online player.

- Parameters:
    - msg : `&str`
- Return type: `Result<()>`
- Slots: [`broadcast_message`](../cpp/player.md#broadcast_message)

### `Player::is_online` {#Player.is_online}

```rust
pub fn is_online(&self) -> bool
```

Whether this selector currently resolves to anyone. Every ABI v2 host fills
`player_resolve`, server and client alike, so false here means nobody matches, never
a host that cannot tell.

- Return type: `bool`
- Slots: [`player_resolve`](../cpp/player.md#player_resolve)

### `Player::as_entity` {#Player.as_entity}

```rust
pub fn as_entity(&self) -> Result<Entity>
```

Uses it as an actor, giving the full set of [`Entity`](entity.md#Entity) capabilities.

- Return type: `Result<Entity>`
- Slots: [`player_resolve`](../cpp/player.md#player_resolve)

### `Player::num` {#Player.num}

```rust
pub fn num(&self, prop: i32) -> Result<f64>
```

Reads a `PIER_PPROP_*` numeric property.

- Parameters:
    - prop : `i32`
- Return type: `Result<f64>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::set_num` {#Player.set_num}

```rust
pub fn set_num(&self, prop: i32, v: f64) -> Result<()>
```

Writes a `PIER_PPROP_*` numeric property. Only the ones marked (S) are writable.

- Parameters:
    - prop : `i32`
    - v : `f64`
- Return type: `Result<()>`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player::text` {#Player.text}

```rust
pub fn text(&self, prop: i32) -> Result<String>
```

Reads a `PIER_PSTR_*` string property.

- Parameters:
    - prop : `i32`
- Return type: `Result<String>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::last_death_pos` {#Player.last_death_pos}

```rust
pub fn last_death_pos(&self) -> Result<Option<(PositionF64, i32)>>
```

The position of the last death. Never having died gives `Ok(None)`, since the host
sends an empty string.

- Return type: `Result<Option<(PositionF64, i32)>>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::game_type` {#Player.game_type}

```rust
pub fn game_type(&self) -> Result<GameMode>
```

Returns the player game mode.

- Return type: `Result<GameMode>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::permission_level` {#Player.permission_level}

```rust
pub fn permission_level(&self) -> Result<PlayerPermission>
```

Returns the player permission level.

- Return type: `Result<PlayerPermission>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::set_level` {#Player.set_level}

```rust
pub fn set_level(&self, level: i32) -> Result<()>
```

Sets the player experience level.

- Parameters:
    - level : `i32`
- Return type: `Result<()>`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player::set_experience` {#Player.set_experience}

```rust
pub fn set_experience(&self, progress: f64) -> Result<()>
```

The experience bar progress, from 0 to 1.

- Parameters:
    - progress : `f64`
- Return type: `Result<()>`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player::set_hunger` {#Player.set_hunger}

```rust
pub fn set_hunger(&self, v: f64) -> Result<()>
```

Sets the player hunger value.

- Parameters:
    - v : `f64`
- Return type: `Result<()>`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player::set_saturation` {#Player.set_saturation}

```rust
pub fn set_saturation(&self, v: f64) -> Result<()>
```

Sets the player saturation value.

- Parameters:
    - v : `f64`
- Return type: `Result<()>`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player::set_exhaustion` {#Player.set_exhaustion}

```rust
pub fn set_exhaustion(&self, v: f64) -> Result<()>
```

Sets the player exhaustion value.

- Parameters:
    - v : `f64`
- Return type: `Result<()>`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player::position` {#Player.position}

```rust
pub fn position(&self) -> Result<(PositionF64, i32)>
```

The position. It goes through a dedicated slot rather than a property number, because
one call gives all three axes plus the dimension, while a player may have moved between
three separate property calls.

- Return type: `Result<(PositionF64, i32)>`
- Slots: [`get_player_position`](../cpp/player.md#get_player_position), [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::network_status` {#Player.network_status}

```rust
pub fn network_status(&self) -> Result<NetworkStatus>
```

The network status in detail.

- Return type: `Result<NetworkStatus>`
- Slots: [`player_get_network_status`](../cpp/player.md#player_get_network_status)

### `Player::conn_id` {#Player.conn_id}

```rust
pub fn conn_id(&self) -> Result<u64>
```

The connection id of this player, the same number a packet interceptor sees.

A 0 means offline or no network identity available. On the ABI 0 is not a valid
connection id, so this reports it truthfully as an `Err` rather than handing over a 0.

- Return type: `Result<u64>`
- Slots: [`player_conn_id`](../cpp/player.md#player_conn_id)

### `Player::send_time_scale` {#Player.send_time_scale}

```rust
pub fn send_time_scale(&self, scale: f32) -> Result<()>
```

Sends the client a simulation time multiplier. Send 1.0 to restore normal time.
Flight speed is a separate floating-point player ability.

- Parameters:
    - scale : `f32`
- Return type: `Result<()>`
- Slots: [`player_send_time_scale`](../cpp/player.md#player_send_time_scale)

### `Player::disconnect` {#Player.disconnect}

```rust
pub fn disconnect(&self, reason: &str) -> Result<()>
```

Disconnects the player with the supplied reason.

- Parameters:
    - reason : `&str`
- Return type: `Result<()>`
- Slots: [`player_disconnect`](../cpp/player.md#player_disconnect)

### `Player::execute_command` {#Player.execute_command}

```rust
pub fn execute_command(&self, cmd: &str) -> Result<String>
```

Runs `cmd` with this player's permissions and returns the command output. Server thread only.

`@s` selects the player and relative coordinates use the player's position. One leading
slash is accepted. LeviLamina executes this call directly through its command registrar.
The `ExecutingCommandEvent` and `ExecutedCommandEvent` listeners observe player input
through the server command dispatcher. They do not receive calls to this method.

Returns an error if the host lacks the operation, the player or level is unavailable,
or the command fails. Command failures include the output returned by the engine.

- Parameters:
    - cmd : `&str`
- Return type: `Result<String>`
- Slots: [`player_execute_command`](../cpp/player.md#player_execute_command)

### `Player::set_gamemode` {#Player.set_gamemode}

```rust
pub fn set_gamemode(&self, mode: GameMode) -> Result<()>
```

Sets the player game mode.

- Parameters:
    - mode : `GameMode`
- Return type: `Result<()>`
- Slots: [`player_set_gamemode`](../cpp/player.md#player_set_gamemode)

### `Player::teleport` {#Player.teleport}

```rust
pub fn teleport(&self, dim: i32, x: f64, y: f64, z: f64) -> Result<()>
```

Teleports. A custom dimension, with an id of 3 or above, goes through here too, and
when the dimension bridge cannot build a matching instance the host fails rather than
dropping the person into a mismatched dimension.

- Parameters:
    - dim : `i32`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- Return type: `Result<()>`
- Slots: [`player_teleport`](../cpp/player.md#player_teleport)

### `Player::act` {#Player.act}

```rust
pub fn act(&self, action: i32, sarg: &str, a: f64, b: f64, c: f64) -> Result<String>
```

Runs a `PIER_PACT_*` action and returns its output.

- Parameters:
    - action : `i32`
    - sarg : `&str`
    - a : `f64`
    - b : `f64`
    - c : `f64`
- Return type: `Result<String>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::set_ability` {#Player.set_ability}

```rust
pub fn set_ability<V: AbilityValue>(&self, ability: Ability, value: V) -> Result<()>
```

Sets one ability bit.

Passing a boolean ability where a floating-point one belongs raises no error and is
simply written under the other interpretation, so [`Ability::is_float`](types.md#Ability.is_float) stops it first.

- Parameters:
    - ability : `Ability`
    - value : `V`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::set_ability_raw` {#Player.set_ability_raw}

```rust
pub fn set_ability_raw(&self, index: i32, value: f64) -> Result<()>
```

Sets an ability bit by index, for when the host is newer than this layer and has extra
bits.

- Parameters:
    - index : `i32`
    - value : `f64`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::can_use_ability` {#Player.can_use_ability}

```rust
pub fn can_use_ability(&self, ability: Ability) -> Result<bool>
```

Returns whether the player is currently permitted to use the given ability.

- Parameters:
    - ability : `Ability`
- Return type: `Result<bool>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::set_permission_level` {#Player.set_permission_level}

```rust
pub fn set_permission_level(&self, level: PlayerPermission) -> Result<()>
```

Sets the player permission level.

- Parameters:
    - level : `PlayerPermission`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::stop_sleeping` {#Player.stop_sleeping}

```rust
pub fn stop_sleeping(&self, forceful: bool) -> Result<()>
```

Wakes a sleeping player; an `Err` when the player is not asleep.

- Parameters:
    - forceful : `bool`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::cause_exhaustion` {#Player.cause_exhaustion}

```rust
pub fn cause_exhaustion(&self, amount: f32) -> Result<()>
```

Adds food exhaustion, which the engine turns into lost saturation and hunger.

- Parameters:
    - amount : `f32`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::eat` {#Player.eat}

```rust
pub fn eat(&self, item_snbt: &str) -> Result<()>
```

Feeds the player the food value of an item, given as item SNBT.

- Parameters:
    - item_snbt : `&str`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::set_selected_slot` {#Player.set_selected_slot}

```rust
pub fn set_selected_slot(&self, slot: i32) -> Result<()>
```

Selects a hotbar slot by its zero-based index.

- Parameters:
    - slot : `i32`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::give_item` {#Player.give_item}

```rust
pub fn give_item(&self, item: &ItemStack) -> Result<()>
```

Gives the player a copy of the item snapshot.

- Parameters:
    - item : `&ItemStack`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::set_spawn_point` {#Player.set_spawn_point}

```rust
pub fn set_spawn_point(&self, dim: i32, x: i32, y: i32, z: i32) -> Result<()>
```

Sets the player respawn point in the specified dimension.

- Parameters:
    - dim : `i32`
    - x : `i32`
    - y : `i32`
    - z : `i32`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::add_experience` {#Player.add_experience}

```rust
pub fn add_experience(&self, xp: i32) -> Result<()>
```

Adds the specified amount of experience points.

- Parameters:
    - xp : `i32`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::add_levels` {#Player.add_levels}

```rust
pub fn add_levels(&self, levels: i32) -> Result<()>
```

Adds the specified number of experience levels.

- Parameters:
    - levels : `i32`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::set_chunk_radius` {#Player.set_chunk_radius}

```rust
pub fn set_chunk_radius(&self, radius: i32) -> Result<()>
```

Sets the chunk-view radius requested for this player.

- Parameters:
    - radius : `i32`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::set_enchantment_seed` {#Player.set_enchantment_seed}

```rust
pub fn set_enchantment_seed(&self, seed: i32) -> Result<()>
```

Sets the seed used for this player's enchantment offers.

- Parameters:
    - seed : `i32`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::play_emote` {#Player.play_emote}

```rust
pub fn play_emote(&self, piece_id: &str) -> Result<()>
```

Plays the emote identified by its animation piece ID.

- Parameters:
    - piece_id : `&str`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::resend_all_chunks` {#Player.resend_all_chunks}

```rust
pub fn resend_all_chunks(&self) -> Result<()>
```

Requests that the client receive its visible chunks again.

- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::open_inventory` {#Player.open_inventory}

```rust
pub fn open_inventory(&self) -> Result<()>
```

Opens the player inventory on the client.

- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::start_riding` {#Player.start_riding}

```rust
pub fn start_riding(&self, vehicle: Entity) -> Result<()>
```

Mounts the player on the specified vehicle entity.

- Parameters:
    - vehicle : `Entity`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::stop_riding` {#Player.stop_riding}

```rust
pub fn stop_riding(&self) -> Result<()>
```

Dismounts the player from the current vehicle.

- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::attack` {#Player.attack}

```rust
pub fn attack(&self, target: Entity) -> Result<()>
```

Makes the player attack the target entity.

- Parameters:
    - target : `Entity`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::interact` {#Player.interact}

```rust
pub fn interact(&self, target: Entity) -> Result<()>
```

Makes the player interact with the target entity.

- Parameters:
    - target : `Entity`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::drop_item` {#Player.drop_item}

```rust
pub fn drop_item(&self, item: &ItemStack, random: bool) -> Result<()>
```

Drops the item snapshot, optionally using the engine's randomized drop behavior.

- Parameters:
    - item : `&ItemStack`
    - random : `bool`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::set_sidebar` {#Player.set_sidebar}

```rust
pub fn set_sidebar(&self, objective: &str, title: &str, lines: &[String]) -> Result<()>
```

A per-player sidebar. `lines` runs from top to bottom.

- Parameters:
    - objective : `&str`
    - title : `&str`
    - lines : `&[String]`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::clear_sidebar` {#Player.clear_sidebar}

```rust
pub fn clear_sidebar(&self, objective: &str) -> Result<()>
```

Clears this player's sidebar for the named objective.

- Parameters:
    - objective : `&str`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::send_message` {#Player.send_message}

```rust
pub fn send_message(&self, msg: &str) -> Result<()>
```

Sends `msg` to the player using the default text packet type.

Returns an error if the player is offline or the host cannot send the message.

- Parameters:
    - msg : `&str`
- Return type: `Result<()>`
- Slots: [`player_send_message`](../cpp/player.md#player_send_message)

### `Player::tell` {#Player.tell}

```rust
pub fn tell(&self, msg: &str, kind: MessageType) -> Result<()>
```

Sends one with a given `TextPacketType`.

- Parameters:
    - msg : `&str`
    - kind : `MessageType`
- Return type: `Result<()>`
- Slots: [`player_send_message_typed`](../cpp/player.md#player_send_message_typed)

### `Player::send_title` {#Player.send_title}

```rust
pub fn send_title(&self, kind: TitleKind, text: &str, times: Option<TitleTimes>) -> Result<()>
```

Sends one title.

It goes through a real `SetTitlePacket` and not an assembled `/title` command, which
would paste the text into a command line verbatim and turn a plot whose name contains a
quote or an `@e` into a command injection.

A given `times` sends a Times packet first so the timing is definite, and omitting it
reuses the durations the client stored last. The three durations cannot be given in
part, a combination the host refuses outright.

- Parameters:
    - kind : `TitleKind`
    - text : `&str`
    - times : `Option<TitleTimes>`
- Return type: `Result<()>`
- Slots: [`player_send_title`](../cpp/player.md#player_send_title)

### `Player::set_title` {#Player.set_title}

```rust
pub fn set_title(&self, text: &str) -> Result<()>
```

Sets the player's main title, reusing the client's current title timings.

- Parameters:
    - text : `&str`
- Return type: `Result<()>`
- Slots: [`player_send_title`](../cpp/player.md#player_send_title)

### `Player::set_subtitle` {#Player.set_subtitle}

```rust
pub fn set_subtitle(&self, text: &str) -> Result<()>
```

Sets the player's subtitle, reusing the client's current title timings.

- Parameters:
    - text : `&str`
- Return type: `Result<()>`
- Slots: [`player_send_title`](../cpp/player.md#player_send_title)

### `Player::set_actionbar` {#Player.set_actionbar}

```rust
pub fn set_actionbar(&self, text: &str) -> Result<()>
```

Sets the player's action-bar text, reusing the client's current title timings.

- Parameters:
    - text : `&str`
- Return type: `Result<()>`
- Slots: [`player_send_title`](../cpp/player.md#player_send_title)

### `Player::clear_title` {#Player.clear_title}

```rust
pub fn clear_title(&self) -> Result<()>
```

Clears the player's current title and subtitle.

- Return type: `Result<()>`
- Slots: [`player_send_title`](../cpp/player.md#player_send_title)

### `Player::spawn_particle` {#Player.spawn_particle}

```rust
pub fn spawn_particle(&self, dim: i32, effect: &str, x: f64, y: f64, z: f64) -> Result<()>
```

Spawns a particle for this one player only.

Unlike `World::spawn_particle`, nobody else sees it, since that one broadcasts across
the whole dimension. Something like a selection highlight has to use this one, otherwise
the whole server sees it.

- Parameters:
    - dim : `i32`
    - effect : `&str`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- Return type: `Result<()>`
- Slots: [`spawn_particle_for`](../cpp/world.md#spawn_particle_for)

### `Player::send_packet` {#Player.send_packet}

```rust
pub fn send_packet(&self, packet_id: i32, body: &[u8]) -> Result<()>
```

Pushes a raw packet onto the connection of this player.

An escape hatch: `body` is the wire format of the current game version and has to
follow every version change, which is the caller's responsibility. A named entry point
is preferred wherever one exists.

- Parameters:
    - packet_id : `i32`
    - body : `&[u8]`
- Return type: `Result<()>`
- Slots: [`send_packet`](../cpp/packet.md#send_packet)

### `Player::inventory` {#Player.inventory}

```rust
pub fn inventory(&self) -> Container
```

Returns a handle to the player's main inventory.

- Return type: `Container`

### `Player::ender_chest` {#Player.ender_chest}

```rust
pub fn ender_chest(&self) -> Container
```

Returns a handle to the player's ender chest storage.

- Return type: `Container`

### `Player::armor` {#Player.armor}

```rust
pub fn armor(&self) -> Container
```

Returns a handle to the player's armor slots.

- Return type: `Container`

### `Player::offhand_container` {#Player.offhand_container}

```rust
pub fn offhand_container(&self) -> Container
```

Returns a handle to the player's one-slot off-hand container.

- Return type: `Container`

### `Player::offhand` {#Player.offhand}

```rust
pub fn offhand(&self) -> Result<ItemStack>
```

The item in the off hand. An empty hand gives the air item and is not an error.

- Return type: `Result<ItemStack>`

### `Player::set_offhand` {#Player.set_offhand}

```rust
pub fn set_offhand(&self, item: &ItemStack) -> Result<()>
```

Writes the off hand. Remember [`Container::refresh`](container.md#Container.refresh) afterwards, otherwise the client
keeps showing the old item.

- Parameters:
    - item : `&ItemStack`
- Return type: `Result<()>`

### `Player::display_selected_item_nbt` {#Player.display_selected_item_nbt}

```rust
pub fn display_selected_item_nbt(&self, path: &[NbtPathPart<'_>]) -> Result<String>
```

Formats the selected inventory item's saved NBT for chat, preserving the original tag types.

- Parameters:
    - path : `&[NbtPathPart<'_>]`
- Return type: `Result<String>`
- Slots: [`player_resolve`](../cpp/player.md#player_resolve)

### `Player::carried_item` {#Player.carried_item}

```rust
pub fn carried_item(&self) -> Result<ItemStack>
```

The item in hand.

- Return type: `Result<ItemStack>`
- Slots: [`player_get_carried_item`](../cpp/player.md#player_get_carried_item)

### `Player::item` {#Player.item}

```rust
pub fn item(&self, slot: i32) -> Result<ItemStack>
```

One inventory slot.

- Parameters:
    - slot : `i32`
- Return type: `Result<ItemStack>`
- Slots: [`player_get_item`](../cpp/player.md#player_get_item)

### `Player::set_item` {#Player.set_item}

```rust
pub fn set_item(&self, slot: i32, item: &ItemStack) -> Result<()>
```

Replaces one inventory slot with `item`.

Call [`Container::refresh`](container.md#Container.refresh) after writing if the client must immediately see the change.

- Parameters:
    - slot : `i32`
    - item : `&ItemStack`
- Return type: `Result<()>`
- Slots: [`player_set_item`](../cpp/player.md#player_set_item)

### `Player::swap_inventory_slots` {#Player.swap_inventory_slots}

```rust
pub fn swap_inventory_slots(&self, from: i32, to: i32) -> Result<()>
```

Exchanges two main inventory slots on the server. Call [`Container::refresh`](container.md#Container.refresh) to update the client.
Identical slot indices succeed. An invalid slot or a client-side player returns an error.

- Parameters:
    - from : `i32`
    - to : `i32`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::request_inventory_swap` {#Player.request_inventory_swap}

```rust
pub fn request_inventory_swap(&self, from: i32, to: i32) -> Result<()>
```

Sends a normal two-slot swap transaction for the local player on a client host.
Equal items need no packet. A dedicated host, a different player or an invalid slot returns an error.

- Parameters:
    - from : `i32`
    - to : `i32`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::equipment` {#Player.equipment}

```rust
pub fn equipment(&self) -> Result<Vec<(i32, ItemStack)>>
```

The full equipment set. For the `slot` numbering see [`crate::data::types::EquipSlot`](types.md#EquipSlot).

- Return type: `Result<Vec<(i32, ItemStack)>>`
- Slots: [`player_get_equipment`](../cpp/player.md#player_get_equipment)

### `Player::cooldown` {#Player.cooldown}

```rust
pub fn cooldown(&self, item_name: &str) -> Result<i32>
```

How many ticks of cooldown one item has left.

On the ABI a -1 means both not on cooldown and the player being offline. It is handed
over unchanged and stated rather than guessed at on the caller's behalf
(contract §5.2). Telling them apart starts with
[`Player::is_online`](player.md#Player.is_online).

- Parameters:
    - item_name : `&str`
- Return type: `Result<i32>`
- Slots: [`player_get_cooldown`](../cpp/player.md#player_get_cooldown)

### `Player::start_using_item` {#Player.start_using_item}

```rust
pub fn start_using_item(&self, item: &ItemStack, duration_ticks: i32) -> Result<()>
```

Starts using `item` in the main hand for `duration_ticks` game ticks.

- Parameters:
    - item : `&ItemStack`
    - duration_ticks : `i32`
- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::stop_using_item` {#Player.stop_using_item}

```rust
pub fn stop_using_item(&self) -> Result<()>
```

Releases the item the player is currently using.

- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::start_cooldown` {#Player.start_cooldown}

```rust
pub fn start_cooldown(&self, item_name: &str, ticks: i32) -> Result<()>
```

Starts an item cooldown for `ticks` game ticks.

Returns an error if the player is offline or the host does not recognize `item_name`.

- Parameters:
    - item_name : `&str`
    - ticks : `i32`
- Return type: `Result<()>`
- Slots: [`player_start_cooldown`](../cpp/player.md#player_start_cooldown)

### `Player::real_name` {#Player.real_name}

```rust
pub fn real_name(&self) -> Result<String>
```

The account name.

- Return type: `Result<String>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::uuid` {#Player.uuid}

```rust
pub fn uuid(&self) -> Result<String>
```

- Return type: `Result<String>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::xuid` {#Player.xuid}

```rust
pub fn xuid(&self) -> Result<String>
```

- Return type: `Result<String>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::ip_and_port` {#Player.ip_and_port}

```rust
pub fn ip_and_port(&self) -> Result<String>
```

`address:port`. IPv6 has the same shape, so it must not be split on the last colon.

- Return type: `Result<String>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::locale_code` {#Player.locale_code}

```rust
pub fn locale_code(&self) -> Result<String>
```

- Return type: `Result<String>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::respawn_pos` {#Player.respawn_pos}

```rust
pub fn respawn_pos(&self) -> Result<String>
```

Returns the expected respawn location as SNBT with fields `x`, `y`, `z` and `dim`.
A player without a personal spawn uses the world spawn. See [`Player::has_respawn_position`](player.md#Player.has_respawn_position).

- Return type: `Result<String>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::name_tag` {#Player.name_tag}

```rust
pub fn name_tag(&self) -> Result<String>
```

The name shown above the head, which can be changed. An identity decision uses
[`Player::xuid`](player.md#Player.xuid).

- Return type: `Result<String>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::platform_online_id` {#Player.platform_online_id}

```rust
pub fn platform_online_id(&self) -> Result<String>
```

- Return type: `Result<String>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::dimension` {#Player.dimension}

```rust
pub fn dimension(&self) -> Result<i32>
```

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::level` {#Player.level}

```rust
pub fn level(&self) -> Result<i32>
```

The experience level.

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::experience` {#Player.experience}

```rust
pub fn experience(&self) -> Result<f64>
```

The progress of the experience bar, from 0 to 1. It is not the accumulated experience.

- Return type: `Result<f64>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::hunger` {#Player.hunger}

```rust
pub fn hunger(&self) -> Result<f64>
```

- Return type: `Result<f64>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::saturation` {#Player.saturation}

```rust
pub fn saturation(&self) -> Result<f64>
```

The saturation; hunger only starts dropping once it is spent.

- Return type: `Result<f64>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::exhaustion` {#Player.exhaustion}

```rust
pub fn exhaustion(&self) -> Result<f64>
```

The exhaustion; filling one unit costs a point of saturation.

- Return type: `Result<f64>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::xp_needed_for_next_level` {#Player.xp_needed_for_next_level}

```rust
pub fn xp_needed_for_next_level(&self) -> Result<i32>
```

How much experience remains to the next level.

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::luck` {#Player.luck}

```rust
pub fn luck(&self) -> Result<f64>
```

- Return type: `Result<f64>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::selected_slot` {#Player.selected_slot}

```rust
pub fn selected_slot(&self) -> Result<i32>
```

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::score` {#Player.score}

```rust
pub fn score(&self) -> Result<i32>
```

The `score` pseudo-objective of the scoreboard, not any custom objective.

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::chunk_radius` {#Player.chunk_radius}

```rust
pub fn chunk_radius(&self) -> Result<i32>
```

The view distance the client requested, in chunks.

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::enchantment_seed` {#Player.enchantment_seed}

```rust
pub fn enchantment_seed(&self) -> Result<i32>
```

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::platform` {#Player.platform}

```rust
pub fn platform(&self) -> Result<i32>
```

The value of `BuildPlatform`, not an operating system name.

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::direction` {#Player.direction}

```rust
pub fn direction(&self) -> Result<i32>
```

The facing: 0 is south, 1 west, 2 north and 3 east.

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::ping` {#Player.ping}

```rust
pub fn ping(&self) -> Result<i32>
```

The round-trip latency in milliseconds. For the detail see [`Player::network_status`](player.md#Player.network_status).

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::client_sub_id` {#Player.client_sub_id}

```rust
pub fn client_sub_id(&self) -> Result<i32>
```

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::fall_distance` {#Player.fall_distance}

```rust
pub fn fall_distance(&self) -> Result<f64>
```

- Return type: `Result<f64>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_operator` {#Player.is_operator}

```rust
pub fn is_operator(&self) -> Result<bool>
```

Listed as an operator in `permissions.json`. Not the same thing as
[`Player::permission_level`](player.md#Player.permission_level), which can change at runtime.

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::can_use_operator_blocks` {#Player.can_use_operator_blocks}

```rust
pub fn can_use_operator_blocks(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_flying` {#Player.is_flying}

```rust
pub fn is_flying(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::can_jump` {#Player.can_jump}

```rust
pub fn can_jump(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_emoting` {#Player.is_emoting}

```rust
pub fn is_emoting(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_in_raid` {#Player.is_in_raid}

```rust
pub fn is_in_raid(&self) -> Result<bool>
```

Returns whether the player's feet are inside an ongoing village raid in the current dimension.

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_hurt` {#Player.is_hurt}

```rust
pub fn is_hurt(&self) -> Result<bool>
```

Currently inside the invulnerability frames after taking damage.

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_scoping` {#Player.is_scoping}

```rust
pub fn is_scoping(&self) -> Result<bool>
```

Returns whether the active item is using the spyglass animation.

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::can_sleep` {#Player.can_sleep}

```rust
pub fn can_sleep(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::has_respawn_position` {#Player.has_respawn_position}

```rust
pub fn has_respawn_position(&self) -> Result<bool>
```

Returns whether a personal respawn position is set.

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_using_item` {#Player.is_using_item}

```rust
pub fn is_using_item(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_blocking` {#Player.is_blocking}

```rust
pub fn is_blocking(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_gliding` {#Player.is_gliding}

```rust
pub fn is_gliding(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_swimming` {#Player.is_swimming}

```rust
pub fn is_swimming(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_dead` {#Player.is_dead}

```rust
pub fn is_dead(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::has_died_before` {#Player.has_died_before}

```rust
pub fn has_died_before(&self) -> Result<bool>
```

Has died at least once in this save.

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_initialized` {#Player.is_initialized}

```rust
pub fn is_initialized(&self) -> Result<bool>
```

The client has finished joining. An ability written before that reaches a client that
has not built its ability layers yet, and the write is refused. A timer that reaches
players who may still be loading asks this first. A simulated player has no client
and always answers true.

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_sleeping` {#Player.is_sleeping}

```rust
pub fn is_sleeping(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_simulated_player` {#Player.is_simulated_player}

```rust
pub fn is_simulated_player(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::item_use_duration` {#Player.item_use_duration}

```rust
pub fn item_use_duration(&self) -> Result<i32>
```

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::xp_earned_at_level` {#Player.xp_earned_at_level}

```rust
pub fn xp_earned_at_level(&self) -> Result<i32>
```

- Return type: `Result<i32>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::can_fly` {#Player.can_fly}

```rust
pub fn can_fly(&self) -> Result<bool>
```

- Return type: `Result<bool>`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player::selected_item_snbt` {#Player.selected_item_snbt}

```rust
pub fn selected_item_snbt(&self) -> Result<String>
```

The item in the selected hotbar slot, as item SNBT.

- Return type: `Result<String>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::device_model` {#Player.device_model}

```rust
pub fn device_model(&self) -> Result<String>
```

The device model the client reported when it connected.

- Return type: `Result<String>`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player::set_view_mode` {#Player.set_view_mode}

```rust
pub fn set_view_mode(&self, mode: Option<GameMode>) -> Result<()>
```

Changes only the mode displayed by this client. `None` restores its authoritative mode and abilities.

- Parameters:
    - mode : `Option<GameMode>`
- Return type: `Result<()>`
- Slots: [`player_view_mode`](../cpp/player.md#player_view_mode)

### `Player::sync_abilities` {#Player.sync_abilities}

```rust
pub fn sync_abilities(&self) -> Result<()>
```

Sends the current server-side ability layers and permissions to this client.

- Return type: `Result<()>`
- Slots: [`player_action`](../cpp/player.md#player_action)

### `Player::show_replica` {#Player.show_replica}

```rust
pub fn show_replica(&self, source: &Player) -> Result<PlayerReplica>
```

Shows this viewer a client-only copy of `source`, including its skin, equipment and position.

- Parameters:
    - source : `&Player`
- Return type: `Result<PlayerReplica>`
- Slots: [`player_create_replica`](../cpp/player.md#player_create_replica)

## `PlayerSel` {#PlayerSel}

```rust
pub enum PlayerSel {
        /// By name. The account name is matched first and the host falls back to the display
        /// name on a miss; see the module documentation and do not use it as an identity.
        Name(String),
        /// By xuid: unique, unforgeable and unchangeable by the player. This is the one to use
        /// as a key.
        /// It may be an empty string on an offline-mode server, where only `Name` remains.
        Xuid(String),
        /// By uuid in its canonical string form. Equally stable and suited to a save key.
        Uuid(String),
}
```

How to point at a player.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`, `Hash`, `From`, `Display`

### `PlayerSel::name` {#PlayerSel.name}

```rust
pub fn name(v: impl Into<String>) -> PlayerSel
```

Creates a selector by name. Name selectors may match a mutable display name.

- Parameters:
    - v : `impl Into<String>`
- Return type: `PlayerSel`

### `PlayerSel::xuid` {#PlayerSel.xuid}

```rust
pub fn xuid(v: impl Into<String>) -> PlayerSel
```

Creates a selector by XUID, the preferred key for persistent player identity.

- Parameters:
    - v : `impl Into<String>`
- Return type: `PlayerSel`

### `PlayerSel::uuid` {#PlayerSel.uuid}

```rust
pub fn uuid(v: impl Into<String>) -> PlayerSel
```

Creates a selector by UUID in its canonical string form.

- Parameters:
    - v : `impl Into<String>`
- Return type: `PlayerSel`

### `PlayerSel::kind` {#PlayerSel.kind}

```rust
pub fn kind(&self) -> i32
```

The underlying `kind` value, 0, 1 or 2, aligned with `abi.h`.

- Return type: `i32`

### `PlayerSel::value` {#PlayerSel.value}

```rust
pub fn value(&self) -> &str
```

Returns the name, XUID, or UUID stored in this selector.

- Return type: `&str`

### `PlayerSel::is_stable` {#PlayerSel.is_stable}

```rust
pub fn is_stable(&self) -> bool
```

Whether this selector is a reliable identity, meaning an xuid or a uuid.

A permission, economy or ownership decision receiving `false` should take care; see
the module documentation.

- Return type: `bool`

### `PlayerSel::is_empty` {#PlayerSel.is_empty}

```rust
pub fn is_empty(&self) -> bool
```

An emptiness check: an empty selector resolves to nobody, and finding that early beats
seeing an inexplicable `false` at the call site.

- Return type: `bool`

## `PlayerInfo` {#PlayerInfo}

```rust
pub struct PlayerInfo {
    /// Current display name of the player.
    pub name: String,
    /// Xbox user identifier; empty on servers where it is unavailable.
    pub xuid: String,
    /// Engine UUID identifying this player.
    pub uuid: String,
    /// Current dimension ID, or `None` while the host cannot report it.
    pub dimension: Option<i32>,
    /// Current world position, or `None` while the host cannot report it.
    pub pos: Option<PositionF64>,
}
```

One entry `list_players` reports.

`dimension` and `pos` are `Option` and not bare values. The host omits those keys when
the level is not ready, or while that player is midway through a dimension change, and
filling them with 0 would say they are at the origin of the overworld. The land
protection bypass contract §5.1 records has exactly that shape: an event in a custom
dimension could not read `dim`, the consumer wrote `unwrap_or(0)`, and everything was
allowed as the overworld.

A caller that wants a fallback writes `.unwrap_or(0)` itself, and is then the one
answerable for that default.

- Implements: `Debug`, `Clone`, `Default`, `PartialEq`

### `PlayerInfo::selector` {#PlayerInfo.selector}

```rust
pub fn selector(&self) -> PlayerSel
```

Builds a stable selector from an xuid. An empty xuid, on an offline-mode server, falls
back to the name and says so, so a caller knows the key is unreliable.

- Return type: `PlayerSel`

## `PlayerReplica` {#PlayerReplica}

```rust
pub struct PlayerReplica {
    // private fields
}
```

A client-only player model. Dropping the handle removes the replica from the viewer's world.

- Implements: `Drop`

### `PlayerReplica::remove` {#PlayerReplica.remove}

```rust
pub fn remove(&mut self) -> Result<()>
```

Removes the replica now. Can be retried when the host reports a failure.

- Return type: `Result<()>`
- Slots: [`player_remove_replica`](../cpp/player.md#player_remove_replica)

## `NetworkStatus` {#NetworkStatus}

```rust
pub struct NetworkStatus {
    /// Most recent round-trip latency, in milliseconds.
    pub ping: i32,
    /// Average round-trip latency, in milliseconds.
    pub avg_ping: i32,
    /// Maximum round-trip latency, in milliseconds.
    pub max_ping: i32,
    /// Per mille, exactly as the host gives it.
    pub packet_loss: i32,
}
```

The network status of a player, from `PIER_PSTR_NETWORK_STATUS`.

- Implements: `Debug`, `Clone`, `Copy`, `Default`, `PartialEq`, `Eq`
