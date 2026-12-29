# Players

??? note "Section notes in abi.h"

    **Appended**

    **§B player management**

    **§I NBT binary, KvDb (thread-safe), system & server info**

    **Player: equipment, cooldown, network (dedicated fns)**

    **Titles**

    The old title verb of the player reached the client by running the console command `title "<name>" title <text>`. Three things are wrong with that and none of them are theoretical:

    ```text
    - the text is pasted into a command line unquoted, so a plot named
      `He said "hi"` truncates the command;
    - `title`'s text parameter is a `message`, which expands selectors —
      a plot named `@e` is a command injection, not a name;
    - `/title` has no way to set fade/stay for the same call, so timing is
      whatever the client last stored.
    ```

    This slot builds a real SetTitlePacket instead. No wire format crosses the FFI (the packet is constructed field-by-field on this side), so it survives protocol bumps the way `spawn_particle_for` does.

    `type` is `SetTitlePacketPayload::TitleType`:

    ```text
    0 Clear · 1 Reset · 2 Title · 3 Subtitle · 4 Actionbar · 5 Times
    ```

    The TextObject variants (6..8) need a ResolvedTextObject and are refused. `text` is ignored for Clear/Reset/Times.

    Durations are in TICKS. For 2/3/4, when all three are &gt;= 0 a Times packet is sent first so the timing is deterministic rather than inherited from whatever the client last stored; pass -1 for all three to keep the client's current timing. Mixing (-1 with &gt;=0) is refused rather than guessed at — a half-specified duration set has no sane meaning. Server thread only.

    **Same-toolchain fast lane, appended and struct\_size-gated.**

    Five slots appended without touching `PIER_ABI_VERSION`: a pure append is not a version change, and `struct_size` is the precise gate.

    Both directions hold. A new loader running an old mod: the old table is a byte-identical prefix of the new one, the mod cannot reach these five slots, and it works unchanged. A new mod on an old loader: SDK runtime init compares `struct_size`, finds the loader's table shorter than the one it was compiled against, and refuses to load. That is the right outcome, since a mod that reads the `lane_publish` cell on a loader without it would read out of bounds.

    In short: the version number tracks "semantics changed", `struct_size` tracks "the table grew". This change is only the latter.

    See the long comment at PierLaneDesc above. In one line: service is the cross-language (name, JSON) -&gt; JSON channel, while this is a direct function-table call that holds only when both sides were built by the same toolchain; a fingerprint mismatch yields no pointer and the consumer falls back to service.

    Server thread only.

    **Commands as a player**

    **Host information. Thread-safe.**

    World snapshots. Server thread. A successful call sinks one UTF-8 JSON value. False indicates an unavailable world or chunk, or invalid arguments. Chunk queries never load a chunk. The snapshot is independent of later world changes.

    **The calling mod's own directories. Thread-safe.**

    **Added since ABI v3 was released.**

    A host whose table ends before one of these refuses a mod that was built against it.

## Slots {#slots}

### `get_player_position` {#get_player_position}

```c
PierPlayerPos (*get_player_position)(PierStr name);
```

Look up a connected player's feet position and dimension by name. Used to pick selection corners from where the player is standing. Server thread only.

- Call: `api->get_player_position(name)`
- Parameters:
    - name : `PierStr`
- Return type: `PierPlayerPos`
- Section of abi.h: Appended
- Position in the table: slot 14, counting from 0
- Callers in each binding:
    - Go: [`PositionOf`](../go/player.md#PositionOf), [`Player.Position`](../go/player.md#Player.Position), [`Raw.GetPlayerPosition`](../go/raw.md#Raw.GetPlayerPosition)
    - Zig: [`Player.position`](../zig/player.md#Player.position), [`world.playerPosition`](../zig/world.md#world.playerPosition)

### `list_players` {#list_players}

```c
void (*list_players)(void* ctx, PierStrSink snbt_sink);
```

One SNBT per online player: {name,xuid,uuid,dim,x,y,z}.

- Call: `api->list_players(ctx, snbt_sink)`
- Parameters:
    - ctx : `void*`
    - snbt_sink : `PierStrSink`
- Section of abi.h: §B player management
- Position in the table: slot 21, counting from 0
- Callers in each binding:
    - Go: [`ListPlayers`](../go/player.md#ListPlayers), [`Raw.ListPlayers`](../go/raw.md#Raw.ListPlayers)
    - Zig: [`server.listPlayers`](../zig/server.md#server.listPlayers)

### `player_resolve` {#player_resolve}

```c
bool (*player_resolve)(PierPlayerSel sel, PierActorId* out);
```

Resolve a player selector to their ActorUniqueID (bridges into the actor\_\* API).

- Call: `api->player_resolve(sel, out)`
- Parameters:
    - sel : `PierPlayerSel`
    - out : `PierActorId*`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 22, counting from 0
- Callers in each binding:
    - Go: [`Player.Resolve`](../go/player.md#Player.Resolve), [`Player.IsOnline`](../go/player.md#Player.IsOnline), [`Raw.PlayerResolve`](../go/raw.md#Raw.PlayerResolve)
    - Zig: [`Player.asEntity`](../zig/player.md#Player.asEntity), [`Player.isOnline`](../zig/player.md#Player.isOnline)

### `player_send_message` {#player_send_message}

```c
bool (*player_send_message)(PierPlayerSel sel, PierStr msg);
```

- Call: `api->player_send_message(sel, msg)`
- Parameters:
    - sel : `PierPlayerSel`
    - msg : `PierStr`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 23, counting from 0
- Callers in each binding:
    - Go: [`Player.SendMessage`](../go/player.md#Player.SendMessage), [`Raw.PlayerSendMessage`](../go/raw.md#Raw.PlayerSendMessage)
    - Zig: [`Player.sendMessage`](../zig/player.md#Player.sendMessage)

### `player_disconnect` {#player_disconnect}

```c
bool (*player_disconnect)(PierPlayerSel sel, PierStr reason);
```

- Call: `api->player_disconnect(sel, reason)`
- Parameters:
    - sel : `PierPlayerSel`
    - reason : `PierStr`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 24, counting from 0
- Callers in each binding:
    - Go: [`Player.Disconnect`](../go/player.md#Player.Disconnect), [`Raw.PlayerDisconnect`](../go/raw.md#Raw.PlayerDisconnect)
    - Zig: [`Player.disconnect`](../zig/player.md#Player.disconnect)

### `broadcast_message` {#broadcast_message}

```c
void (*broadcast_message)(PierStr msg);
```

sendMessage to every online player.

- Call: `api->broadcast_message(msg)`
- Parameters:
    - msg : `PierStr`
- Section of abi.h: §B player management
- Position in the table: slot 25, counting from 0
- Callers in each binding:
    - Go: [`Broadcast`](../go/player.md#Broadcast), [`Raw.BroadcastMessage`](../go/raw.md#Raw.BroadcastMessage)
    - Zig: [`server.broadcast`](../zig/server.md#server.broadcast)

### `player_set_gamemode` {#player_set_gamemode}

```c
bool (*player_set_gamemode)(PierPlayerSel sel, int32_t mode);
```

0=survival 1=creative 2=adventure 6=spectator, native (`Player::setPlayerGameType`).

- Call: `api->player_set_gamemode(sel, mode)`
- Parameters:
    - sel : `PierPlayerSel`
    - mode : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 26, counting from 0
- Callers in each binding:
    - Go: [`Player.SetGameType`](../go/player.md#Player.SetGameType), [`Raw.PlayerSetGamemode`](../go/raw.md#Raw.PlayerSetGamemode)
    - Zig: [`Player.setGameMode`](../zig/player.md#Player.setGameMode)

### `player_teleport` {#player_teleport}

```c
bool (*player_teleport)(PierPlayerSel sel, int32_t dim, double x, double y, double z);
```

Teleport natively (`Actor::teleport`). Custom dimensions (id &gt;= 3) are allowed; the dimension bridge must produce an engine instance whose id matches, or the call fails instead of sending the player into a mismatched dimension.

- Call: `api->player_teleport(sel, dim, x, y, z)`
- Parameters:
    - sel : `PierPlayerSel`
    - dim : `int32_t`
    - x : `double`
    - y : `double`
    - z : `double`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 27, counting from 0
- Callers in each binding:
    - Go: [`Player.Teleport`](../go/player.md#Player.Teleport), [`Raw.PlayerTeleport`](../go/raw.md#Raw.PlayerTeleport)
    - Zig: [`Player.teleport`](../zig/player.md#Player.teleport)

### `player_get_num` {#player_get_num}

```c
bool (*player_get_num)(PierPlayerSel sel, int32_t prop, double* out);
```

The four \*\_get\_num slots share one convention. The return is whether the host has an answer, and \*out is the answer; a false leaves \*out untouched.

False and "the value is zero" are different results and a caller must not collapse them (contract §5.2). False has two causes it does not distinguish: the subject was not found, and the property is one this engine version does not expose. Neither is an error the host logs, because a caller polling a property it cannot read would fill the log with it; the list of properties that always answer false on a given version is in CHANGELOG.md under the release.

- Call: `api->player_get_num(sel, prop, out)`
- Parameters:
    - sel : `PierPlayerSel`
    - prop : `int32_t`
    - out : `double*`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 28, counting from 0
- Callers in each binding:
    - Go: [`Player.GameType`](../go/player.md#Player.GameType), [`Player.Level`](../go/player.md#Player.Level), [`Player.Experience`](../go/player.md#Player.Experience), [`Player.Hunger`](../go/player.md#Player.Hunger), [`Player.Saturation`](../go/player.md#Player.Saturation), [`Player.Exhaustion`](../go/player.md#Player.Exhaustion) and more, 44 in all
    - Zig: [`Player.gameType`](../zig/player.md#Player.gameType), [`Player.level`](../zig/player.md#Player.level), [`Player.experience`](../zig/player.md#Player.experience), [`Player.hunger`](../zig/player.md#Player.hunger), [`Player.saturation`](../zig/player.md#Player.saturation), [`Player.exhaustion`](../zig/player.md#Player.exhaustion) and more, 43 in all

### `player_get_str` {#player_get_str}

```c
bool (*player_get_str)(PierPlayerSel sel, int32_t prop, void* ctx, PierStrSink sink);
```

- Call: `api->player_get_str(sel, prop, ctx, sink)`
- Parameters:
    - sel : `PierPlayerSel`
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 29, counting from 0
- Callers in each binding:
    - Go: [`Player.Position`](../go/player.md#Player.Position), [`Player.RealName`](../go/player.md#Player.RealName), [`Player.Uuid`](../go/player.md#Player.Uuid), [`Player.Xuid`](../go/player.md#Player.Xuid), [`Player.IpAndPort`](../go/player.md#Player.IpAndPort), [`Player.LocaleCode`](../go/player.md#Player.LocaleCode) and more, 16 in all
    - Zig: [`Player.realName`](../zig/player.md#Player.realName), [`Player.uuid`](../zig/player.md#Player.uuid), [`Player.xuid`](../zig/player.md#Player.xuid), [`Player.ipAndPort`](../zig/player.md#Player.ipAndPort), [`Player.localeCode`](../zig/player.md#Player.localeCode), [`Player.nameTag`](../zig/player.md#Player.nameTag) and more, 15 in all

### `player_set_num` {#player_set_num}

```c
bool (*player_set_num)(PierPlayerSel sel, int32_t prop, double v);
```

- Call: `api->player_set_num(sel, prop, v)`
- Parameters:
    - sel : `PierPlayerSel`
    - prop : `int32_t`
    - v : `double`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 30, counting from 0
- Callers in each binding:
    - Go: [`Player.SetLevel`](../go/player.md#Player.SetLevel), [`Player.SetExperience`](../go/player.md#Player.SetExperience), [`Player.SetHunger`](../go/player.md#Player.SetHunger), [`Player.SetSaturation`](../go/player.md#Player.SetSaturation), [`Player.SetExhaustion`](../go/player.md#Player.SetExhaustion), [`Raw.PlayerSetNum`](../go/raw.md#Raw.PlayerSetNum)
    - Zig: [`Player.setLevel`](../zig/player.md#Player.setLevel), [`Player.setExperience`](../zig/player.md#Player.setExperience), [`Player.setHunger`](../zig/player.md#Player.setHunger), [`Player.setSaturation`](../zig/player.md#Player.setSaturation), [`Player.setExhaustion`](../zig/player.md#Player.setExhaustion)

### `player_set_ability` {#player_set_ability}

```c
bool (*player_set_ability)(PierPlayerSel sel, int32_t ability, double value);
```

Sets ability `ability` (an AbilitiesIndex) to `value`: 0 or 1 for an on/off ability, the number for FlySpeed and the other values. The engine's `LayeredAbilities::setAbility` moves the player to the Custom permission level, which ships to the client with the ability layer, so the level is put back to what it was; `player_set_permission_level` changes the level. While the player is in a loading screen, at join or after a dimension change, the engine sets a server-only LoadingScreen layer that denies build, mine, doors, containers and both attacks; a value written for one of those is stored and applies once the engine removes the layer, and `player_can_use_ability` answers from the layer until then. A dedicated server writes at any time. The client build refuses a write until the player has finished joining (`Player::isPlayerInitialized`); simulated players are exempt.

- Call: `api->player_set_ability(sel, ability, value)`
- Parameters:
    - sel : `PierPlayerSel`
    - ability : `int32_t`
    - value : `double`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 31, counting from 0
- Callers in each binding:
    - Go: [`Player.SetAbility`](../go/player.md#Player.SetAbility), [`Raw.PlayerSetAbility`](../go/raw.md#Raw.PlayerSetAbility)
    - Zig: [`Player.setAbility`](../zig/player.md#Player.setAbility)

### `player_can_use_ability` {#player_can_use_ability}

```c
bool (*player_can_use_ability)(PierPlayerSel sel, int32_t ability, void* ctx, PierStrSink out);
```

Writes "1" when the player may use ability `ability` (an AbilitiesIndex), else "0". `Player::canUseAbility`.

- Call: `api->player_can_use_ability(sel, ability, ctx, out)`
- Parameters:
    - sel : `PierPlayerSel`
    - ability : `int32_t`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 32, counting from 0
- Callers in each binding:
    - Go: [`Player.CanUseAbilityAction`](../go/player.md#Player.CanUseAbilityAction), [`Raw.PlayerCanUseAbility`](../go/raw.md#Raw.PlayerCanUseAbility)
    - Zig: [`Player.canUseAbilityAction`](../zig/player.md#Player.canUseAbilityAction)

### `player_set_selected_slot` {#player_set_selected_slot}

```c
bool (*player_set_selected_slot)(PierPlayerSel sel, int32_t slot);
```

Selects hotbar slot `slot`. `Player::setSelectedSlot`.

- Call: `api->player_set_selected_slot(sel, slot)`
- Parameters:
    - sel : `PierPlayerSel`
    - slot : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 33, counting from 0
- Callers in each binding:
    - Go: [`Player.SetSelectedSlot`](../go/player.md#Player.SetSelectedSlot), [`Raw.PlayerSetSelectedSlot`](../go/raw.md#Raw.PlayerSetSelectedSlot)
    - Zig: [`Player.setSelectedSlot`](../zig/player.md#Player.setSelectedSlot)

### `player_swap_inventory_slots` {#player_swap_inventory_slots}

```c
bool (*player_swap_inventory_slots)(PierPlayerSel sel, int32_t from, int32_t to);
```

Exchanges main inventory slots `from` and `to` on the server; refresh the inventory to send the contents to its owner.

- Call: `api->player_swap_inventory_slots(sel, from, to)`
- Parameters:
    - sel : `PierPlayerSel`
    - from : `int32_t`
    - to : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 34, counting from 0
- Callers in each binding:
    - Go: [`Player.SwapInventorySlots`](../go/player.md#Player.SwapInventorySlots), [`Raw.PlayerSwapInventorySlots`](../go/raw.md#Raw.PlayerSwapInventorySlots)
    - Zig: [`Player.swapInventorySlots`](../zig/player.md#Player.swapInventorySlots)

### `player_request_inventory_swap` {#player_request_inventory_swap}

```c
bool (*player_request_inventory_swap)(PierPlayerSel sel, int32_t from, int32_t to);
```

On a client host, asks the server to exchange main inventory slots `from` and `to` of the local player through a normal inventory transaction. False without a local player, or when `sel` is another player.

- Call: `api->player_request_inventory_swap(sel, from, to)`
- Parameters:
    - sel : `PierPlayerSel`
    - from : `int32_t`
    - to : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 35, counting from 0
- Callers in each binding:
    - Go: [`Player.RequestInventorySwap`](../go/player.md#Player.RequestInventorySwap), [`Raw.PlayerRequestInventorySwap`](../go/raw.md#Raw.PlayerRequestInventorySwap)
    - Zig: [`Player.requestInventorySwap`](../zig/player.md#Player.requestInventorySwap)

### `player_give_item` {#player_give_item}

```c
bool (*player_give_item)(PierPlayerSel sel, PierStr item_snbt);
```

Gives the item `item_snbt` to the player. `ItemStack::fromTag`, then `Player::addAndRefresh`.

- Call: `api->player_give_item(sel, item_snbt)`
- Parameters:
    - sel : `PierPlayerSel`
    - item_snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 36, counting from 0
- Callers in each binding:
    - Go: [`Player.GiveItem`](../go/player.md#Player.GiveItem), [`Raw.PlayerGiveItem`](../go/raw.md#Raw.PlayerGiveItem)
    - Zig: [`Player.giveItem`](../zig/player.md#Player.giveItem)

### `player_set_spawn_point` {#player_set_spawn_point}

```c
bool (*player_set_spawn_point)(PierPlayerSel sel, int32_t dim, int32_t x, int32_t y, int32_t z);
```

Sets the player's respawn point to x, y, z in dimension `dim`, any registered dimension. `Player::setRespawnPosition`.

- Call: `api->player_set_spawn_point(sel, dim, x, y, z)`
- Parameters:
    - sel : `PierPlayerSel`
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 37, counting from 0
- Callers in each binding:
    - Go: [`Player.SetSpawnPoint`](../go/player.md#Player.SetSpawnPoint), [`Raw.PlayerSetSpawnPoint`](../go/raw.md#Raw.PlayerSetSpawnPoint)
    - Zig: [`Player.setSpawnPoint`](../zig/player.md#Player.setSpawnPoint)

### `player_clear_spawn_point` {#player_clear_spawn_point}

```c
bool (*player_clear_spawn_point)(PierPlayerSel sel);
```

Clears the player's own respawn point (bed, anchor or command), so the world's spawn applies.

- Call: `api->player_clear_spawn_point(sel)`
- Parameters:
    - sel : `PierPlayerSel`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 38, counting from 0
- Callers in each binding:
    - Go: [`Player.ClearSpawnPoint`](../go/player.md#Player.ClearSpawnPoint), [`Raw.PlayerClearSpawnPoint`](../go/raw.md#Raw.PlayerClearSpawnPoint)
    - Zig: [`Player.clearSpawnPoint`](../zig/player.md#Player.clearSpawnPoint)

### `player_set_personal_spawn` {#player_set_personal_spawn}

```c
bool (*player_set_personal_spawn)(PierPlayerSel sel, PierStr spawn_snbt);
```

Restores an exact personal respawn point from `spawn_snbt`, `{dim,x,y,z,bx,by,bz}` as `PIER_PSTR_PERSONAL_SPAWN` reads it.

- Call: `api->player_set_personal_spawn(sel, spawn_snbt)`
- Parameters:
    - sel : `PierPlayerSel`
    - spawn_snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 39, counting from 0
- Callers in each binding:
    - Go: [`Player.SetPersonalSpawn`](../go/player.md#Player.SetPersonalSpawn), [`Raw.PlayerSetPersonalSpawn`](../go/raw.md#Raw.PlayerSetPersonalSpawn)
    - Zig: [`Player.setPersonalSpawn`](../zig/player.md#Player.setPersonalSpawn)

### `player_inventory_quiescent` {#player_inventory_quiescent}

```c
bool (*player_inventory_quiescent)(PierPlayerSel sel);
```

True when the player has no external container open and nothing in a temporary UI slot, such as the cursor. Changes nothing.

- Call: `api->player_inventory_quiescent(sel)`
- Parameters:
    - sel : `PierPlayerSel`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 40, counting from 0
- Callers in each binding:
    - Go: [`Player.InventoryQuiescent`](../go/player.md#Player.InventoryQuiescent), [`Raw.PlayerInventoryQuiescent`](../go/raw.md#Raw.PlayerInventoryQuiescent)
    - Zig: [`Player.inventoryQuiescent`](../zig/player.md#Player.inventoryQuiescent)

### `player_checkpoint_stable` {#player_checkpoint_stable}

```c
bool (*player_checkpoint_stable)(PierPlayerSel sel);
```

True when the engine is not holding back this player's saves for a dimension transfer.

- Call: `api->player_checkpoint_stable(sel)`
- Parameters:
    - sel : `PierPlayerSel`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 41, counting from 0
- Callers in each binding:
    - Go: [`Player.CheckpointStable`](../go/player.md#Player.CheckpointStable), [`Raw.PlayerCheckpointStable`](../go/raw.md#Raw.PlayerCheckpointStable)
    - Zig: [`Player.checkpointStable`](../zig/player.md#Player.checkpointStable)

### `player_checkpoint_ready` {#player_checkpoint_ready}

```c
bool (*player_checkpoint_ready)(PierPlayerSel sel);
```

True when `player_checkpoint` can run for this player now: an authenticated player on a server whose level storage is open. Changes nothing.

- Call: `api->player_checkpoint_ready(sel)`
- Parameters:
    - sel : `PierPlayerSel`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 42, counting from 0
- Callers in each binding:
    - Go: [`Player.CheckpointReady`](../go/player.md#Player.CheckpointReady), [`Raw.PlayerCheckpointReady`](../go/raw.md#Raw.PlayerCheckpointReady)
    - Zig: [`Player.checkpointReady`](../zig/player.md#Player.checkpointReady)

### `player_checkpoint` {#player_checkpoint}

```c
bool (*player_checkpoint)(PierPlayerSel sel, PierStr tag);
```

Saves this online player and confirms that the saved record carries the actor tag `tag`. Server thread only.

- Call: `api->player_checkpoint(sel, tag)`
- Parameters:
    - sel : `PierPlayerSel`
    - tag : `PierStr`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 43, counting from 0
- Callers in each binding:
    - Go: [`Player.Checkpoint`](../go/player.md#Player.Checkpoint), [`Raw.PlayerCheckpoint`](../go/raw.md#Raw.PlayerCheckpoint)
    - Zig: [`Player.checkpoint`](../zig/player.md#Player.checkpoint)

### `player_clear_title` {#player_clear_title}

```c
bool (*player_clear_title)(PierPlayerSel sel);
```

Clears the title on the player's screen with a SetTitlePacket.

- Call: `api->player_clear_title(sel)`
- Parameters:
    - sel : `PierPlayerSel`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 44, counting from 0
- Callers in each binding:
    - Go: [`Player.ClearTitle`](../go/player.md#Player.ClearTitle), [`Raw.PlayerClearTitle`](../go/raw.md#Raw.PlayerClearTitle)
    - Zig: [`Player.clearTitle`](../zig/player.md#Player.clearTitle)

### `player_set_title` {#player_set_title}

```c
bool (*player_set_title)(PierPlayerSel sel, PierStr text, int32_t slot);
```

Shows `text` in title slot `slot`: 0 title, 1 subtitle, 2 action bar. The text goes in a SetTitlePacket as written.

- Call: `api->player_set_title(sel, text, slot)`
- Parameters:
    - sel : `PierPlayerSel`
    - text : `PierStr`
    - slot : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 45, counting from 0
- Callers in each binding:
    - Go: [`Player.SetTitle`](../go/player.md#Player.SetTitle), [`Raw.PlayerSetTitle`](../go/raw.md#Raw.PlayerSetTitle)
    - Zig: [`Player.setTitle`](../zig/player.md#Player.setTitle)

### `player_add_experience` {#player_add_experience}

```c
bool (*player_add_experience)(PierPlayerSel sel, int32_t xp);
```

Adds `xp` experience points. `Player::addExperience`.

- Call: `api->player_add_experience(sel, xp)`
- Parameters:
    - sel : `PierPlayerSel`
    - xp : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 46, counting from 0
- Callers in each binding:
    - Go: [`Player.AddExperience`](../go/player.md#Player.AddExperience), [`Raw.PlayerAddExperience`](../go/raw.md#Raw.PlayerAddExperience)
    - Zig: [`Player.addExperience`](../zig/player.md#Player.addExperience)

### `player_add_levels` {#player_add_levels}

```c
bool (*player_add_levels)(PierPlayerSel sel, int32_t levels);
```

Adds `levels` experience levels; a negative value takes them away. `Player::addLevels`.

- Call: `api->player_add_levels(sel, levels)`
- Parameters:
    - sel : `PierPlayerSel`
    - levels : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 47, counting from 0
- Callers in each binding:
    - Go: [`Player.AddLevels`](../go/player.md#Player.AddLevels), [`Raw.PlayerAddLevels`](../go/raw.md#Raw.PlayerAddLevels)
    - Zig: [`Player.addLevels`](../zig/player.md#Player.addLevels)

### `player_start_riding` {#player_start_riding}

```c
bool (*player_start_riding)(PierPlayerSel sel, PierActorId vehicle);
```

Mounts the player on actor `vehicle`. `Player::startRiding`.

- Call: `api->player_start_riding(sel, vehicle)`
- Parameters:
    - sel : `PierPlayerSel`
    - vehicle : `PierActorId`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 48, counting from 0
- Callers in each binding:
    - Go: [`Player.StartRiding`](../go/player.md#Player.StartRiding), [`Raw.PlayerStartRiding`](../go/raw.md#Raw.PlayerStartRiding)
    - Zig: [`Player.startRiding`](../zig/player.md#Player.startRiding)

### `player_stop_riding` {#player_stop_riding}

```c
bool (*player_stop_riding)(PierPlayerSel sel);
```

Dismounts the player. `Player::stopRiding`.

- Call: `api->player_stop_riding(sel)`
- Parameters:
    - sel : `PierPlayerSel`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 49, counting from 0
- Callers in each binding:
    - Go: [`Player.StopRiding`](../go/player.md#Player.StopRiding), [`Raw.PlayerStopRiding`](../go/raw.md#Raw.PlayerStopRiding)
    - Zig: [`Player.stopRiding`](../zig/player.md#Player.stopRiding)

### `player_attack` {#player_attack}

```c
bool (*player_attack)(PierPlayerSel sel, PierActorId target);
```

Makes the player attack actor `target`. `Player::attack`.

- Call: `api->player_attack(sel, target)`
- Parameters:
    - sel : `PierPlayerSel`
    - target : `PierActorId`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 50, counting from 0
- Callers in each binding:
    - Go: [`Player.Attack`](../go/player.md#Player.Attack), [`Raw.PlayerAttack`](../go/raw.md#Raw.PlayerAttack)
    - Zig: [`Player.attack`](../zig/player.md#Player.attack)

### `player_drop` {#player_drop}

```c
bool (*player_drop)(PierPlayerSel sel, PierStr item_snbt, bool randomly);
```

Drops the item `item_snbt` from the player, thrown in a random direction when `randomly`. `Player::drop`.

- Call: `api->player_drop(sel, item_snbt, randomly)`
- Parameters:
    - sel : `PierPlayerSel`
    - item_snbt : `PierStr`
    - randomly : `bool`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 51, counting from 0
- Callers in each binding:
    - Go: [`Player.Drop`](../go/player.md#Player.Drop), [`Raw.PlayerDrop`](../go/raw.md#Raw.PlayerDrop)
    - Zig: [`Player.drop`](../zig/player.md#Player.drop)

### `player_interact` {#player_interact}

```c
bool (*player_interact)(PierPlayerSel sel, PierActorId target);
```

Makes the player interact with actor `target`, as a right click does. `Player::interact`.

- Call: `api->player_interact(sel, target)`
- Parameters:
    - sel : `PierPlayerSel`
    - target : `PierActorId`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 52, counting from 0
- Callers in each binding:
    - Go: [`Player.Interact`](../go/player.md#Player.Interact), [`Raw.PlayerInteract`](../go/raw.md#Raw.PlayerInteract)
    - Zig: [`Player.interact`](../zig/player.md#Player.interact)

### `player_start_using_item` {#player_start_using_item}

```c
bool (*player_start_using_item)(PierPlayerSel sel, PierStr item_snbt, int32_t duration);
```

Starts using the item `item_snbt` for `duration` ticks. `Player::startUsingItem`.

- Call: `api->player_start_using_item(sel, item_snbt, duration)`
- Parameters:
    - sel : `PierPlayerSel`
    - item_snbt : `PierStr`
    - duration : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 53, counting from 0
- Callers in each binding:
    - Go: [`Player.StartUsingItem`](../go/player.md#Player.StartUsingItem), [`Raw.PlayerStartUsingItem`](../go/raw.md#Raw.PlayerStartUsingItem)
    - Zig: [`Player.startUsingItem`](../zig/player.md#Player.startUsingItem)

### `player_stop_using_item` {#player_stop_using_item}

```c
bool (*player_stop_using_item)(PierPlayerSel sel);
```

Stops using the item in use. `Player::stopUsingItem`.

- Call: `api->player_stop_using_item(sel)`
- Parameters:
    - sel : `PierPlayerSel`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 54, counting from 0
- Callers in each binding:
    - Go: [`Player.StopUsingItem`](../go/player.md#Player.StopUsingItem), [`Raw.PlayerStopUsingItem`](../go/raw.md#Raw.PlayerStopUsingItem)
    - Zig: [`Player.stopUsingItem`](../zig/player.md#Player.stopUsingItem)

### `player_set_chunk_radius` {#player_set_chunk_radius}

```c
bool (*player_set_chunk_radius)(PierPlayerSel sel, int32_t radius);
```

Sets the player's chunk view radius to `radius`. `Player::setChunkRadius`.

- Call: `api->player_set_chunk_radius(sel, radius)`
- Parameters:
    - sel : `PierPlayerSel`
    - radius : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 55, counting from 0
- Callers in each binding:
    - Go: [`Player.SetChunkRadius`](../go/player.md#Player.SetChunkRadius), [`Raw.PlayerSetChunkRadius`](../go/raw.md#Raw.PlayerSetChunkRadius)
    - Zig: [`Player.setChunkRadius`](../zig/player.md#Player.setChunkRadius)

### `player_set_enchantment_seed` {#player_set_enchantment_seed}

```c
bool (*player_set_enchantment_seed)(PierPlayerSel sel, int32_t seed);
```

Sets the seed of the player's enchanting table offers. `Player::setEnchantmentSeed`.

- Call: `api->player_set_enchantment_seed(sel, seed)`
- Parameters:
    - sel : `PierPlayerSel`
    - seed : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 56, counting from 0
- Callers in each binding:
    - Go: [`Player.SetEnchantmentSeed`](../go/player.md#Player.SetEnchantmentSeed), [`Raw.PlayerSetEnchantmentSeed`](../go/raw.md#Raw.PlayerSetEnchantmentSeed)
    - Zig: [`Player.setEnchantmentSeed`](../zig/player.md#Player.setEnchantmentSeed)

### `player_register_tracked_boss` {#player_register_tracked_boss}

```c
bool (*player_register_tracked_boss)(PierPlayerSel sel, PierActorId boss);
```

Shows the boss bar of actor `boss` to the player. `Player::registerTrackedBoss`.

- Call: `api->player_register_tracked_boss(sel, boss)`
- Parameters:
    - sel : `PierPlayerSel`
    - boss : `PierActorId`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 57, counting from 0
- Callers in each binding:
    - Go: [`Player.RegisterTrackedBoss`](../go/player.md#Player.RegisterTrackedBoss), [`Raw.PlayerRegisterTrackedBoss`](../go/raw.md#Raw.PlayerRegisterTrackedBoss)
    - Zig: [`Player.registerTrackedBoss`](../zig/player.md#Player.registerTrackedBoss)

### `player_unregister_tracked_boss` {#player_unregister_tracked_boss}

```c
bool (*player_unregister_tracked_boss)(PierPlayerSel sel, PierActorId boss);
```

Hides the boss bar of actor `boss` from the player. `Player::unRegisterTrackedBoss`.

- Call: `api->player_unregister_tracked_boss(sel, boss)`
- Parameters:
    - sel : `PierPlayerSel`
    - boss : `PierActorId`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 58, counting from 0
- Callers in each binding:
    - Go: [`Player.UnregisterTrackedBoss`](../go/player.md#Player.UnregisterTrackedBoss), [`Raw.PlayerUnregisterTrackedBoss`](../go/raw.md#Raw.PlayerUnregisterTrackedBoss)
    - Zig: [`Player.unregisterTrackedBoss`](../zig/player.md#Player.unregisterTrackedBoss)

### `player_play_emote` {#player_play_emote}

```c
bool (*player_play_emote)(PierPlayerSel sel, PierStr piece_id);
```

Plays the emote with piece id `piece_id`. `Player::playEmote`.

- Call: `api->player_play_emote(sel, piece_id)`
- Parameters:
    - sel : `PierPlayerSel`
    - piece_id : `PierStr`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 59, counting from 0
- Callers in each binding:
    - Go: [`Player.PlayEmote`](../go/player.md#Player.PlayEmote), [`Raw.PlayerPlayEmote`](../go/raw.md#Raw.PlayerPlayEmote)
    - Zig: [`Player.playEmote`](../zig/player.md#Player.playEmote)

### `player_resend_all_chunks` {#player_resend_all_chunks}

```c
bool (*player_resend_all_chunks)(PierPlayerSel sel);
```

Sends every chunk around the player again. `Player::resendAllChunks`.

- Call: `api->player_resend_all_chunks(sel)`
- Parameters:
    - sel : `PierPlayerSel`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 60, counting from 0
- Callers in each binding:
    - Go: [`Player.ResendAllChunks`](../go/player.md#Player.ResendAllChunks), [`Raw.PlayerResendAllChunks`](../go/raw.md#Raw.PlayerResendAllChunks)
    - Zig: [`Player.resendAllChunks`](../zig/player.md#Player.resendAllChunks)

### `player_open_inventory` {#player_open_inventory}

```c
bool (*player_open_inventory)(PierPlayerSel sel);
```

Opens the player's inventory screen. `Player::openInventory`.

- Call: `api->player_open_inventory(sel)`
- Parameters:
    - sel : `PierPlayerSel`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 61, counting from 0
- Callers in each binding:
    - Go: [`Player.OpenInventory`](../go/player.md#Player.OpenInventory), [`Raw.PlayerOpenInventory`](../go/raw.md#Raw.PlayerOpenInventory)
    - Zig: [`Player.openInventory`](../zig/player.md#Player.openInventory)

### `player_sidebar_set` {#player_sidebar_set}

```c
bool (*player_sidebar_set)(PierPlayerSel sel, PierStr spec);
```

Shows a sidebar to this player alone. `spec` is the objective name, the title and then one line per row, separated by line breaks.

- Call: `api->player_sidebar_set(sel, spec)`
- Parameters:
    - sel : `PierPlayerSel`
    - spec : `PierStr`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 62, counting from 0
- Callers in each binding:
    - Go: [`Player.SidebarSet`](../go/player.md#Player.SidebarSet), [`Raw.PlayerSidebarSet`](../go/raw.md#Raw.PlayerSidebarSet)
    - Zig: [`Player.sidebarSet`](../zig/player.md#Player.sidebarSet)

### `player_sidebar_clear` {#player_sidebar_clear}

```c
bool (*player_sidebar_clear)(PierPlayerSel sel, PierStr objective);
```

Removes the sidebar objective `objective` that `player_sidebar_set` showed to this player.

- Call: `api->player_sidebar_clear(sel, objective)`
- Parameters:
    - sel : `PierPlayerSel`
    - objective : `PierStr`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 63, counting from 0
- Callers in each binding:
    - Go: [`Player.SidebarClear`](../go/player.md#Player.SidebarClear), [`Raw.PlayerSidebarClear`](../go/raw.md#Raw.PlayerSidebarClear)
    - Zig: [`Player.sidebarClear`](../zig/player.md#Player.sidebarClear)

### `player_stop_sleeping` {#player_stop_sleeping}

```c
bool (*player_stop_sleeping)(PierPlayerSel sel, bool forceful);
```

Wakes the player, forcefully when `forceful`; false when the player is not asleep. `Player::stopSleepInBed`.

- Call: `api->player_stop_sleeping(sel, forceful)`
- Parameters:
    - sel : `PierPlayerSel`
    - forceful : `bool`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 64, counting from 0
- Callers in each binding:
    - Go: [`Player.StopSleeping`](../go/player.md#Player.StopSleeping), [`Raw.PlayerStopSleeping`](../go/raw.md#Raw.PlayerStopSleeping)
    - Zig: [`Player.stopSleeping`](../zig/player.md#Player.stopSleeping)

### `player_cause_exhaustion` {#player_cause_exhaustion}

```c
bool (*player_cause_exhaustion)(PierPlayerSel sel, double amount);
```

Adds `amount` food exhaustion; `amount` is positive. `Player::causeFoodExhaustion`.

- Call: `api->player_cause_exhaustion(sel, amount)`
- Parameters:
    - sel : `PierPlayerSel`
    - amount : `double`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 65, counting from 0
- Callers in each binding:
    - Go: [`Player.CauseExhaustion`](../go/player.md#Player.CauseExhaustion), [`Raw.PlayerCauseExhaustion`](../go/raw.md#Raw.PlayerCauseExhaustion)
    - Zig: [`Player.causeExhaustion`](../zig/player.md#Player.causeExhaustion)

### `player_sync_abilities` {#player_sync_abilities}

```c
bool (*player_sync_abilities)(PierPlayerSel sel);
```

Sends the current ability layers and permissions to this player.

- Call: `api->player_sync_abilities(sel)`
- Parameters:
    - sel : `PierPlayerSel`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 66, counting from 0
- Callers in each binding:
    - Go: [`Player.SyncAbilities`](../go/player.md#Player.SyncAbilities), [`Raw.PlayerSyncAbilities`](../go/raw.md#Raw.PlayerSyncAbilities)
    - Zig: [`Player.syncAbilities`](../zig/player.md#Player.syncAbilities)

### `player_eat` {#player_eat}

```c
bool (*player_eat)(PierPlayerSel sel, PierStr item_snbt);
```

Feeds the player the food value of the item `item_snbt`. `Player::eat`.

- Call: `api->player_eat(sel, item_snbt)`
- Parameters:
    - sel : `PierPlayerSel`
    - item_snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 67, counting from 0
- Callers in each binding:
    - Go: [`Player.Eat`](../go/player.md#Player.Eat), [`Raw.PlayerEat`](../go/raw.md#Raw.PlayerEat)
    - Zig: [`Player.eat`](../zig/player.md#Player.eat)

### `player_set_permission_level` {#player_set_permission_level}

```c
bool (*player_set_permission_level)(PierPlayerSel sel, int32_t level);
```

Sets the permission level: 0 Visitor, 1 Member, 2 Operator, 3 Custom. `LayeredAbilities::setPlayerPermissions`, then an UpdateAbilitiesPacket; `PIER_PPROP_PERMISSION_LEVEL` reads it. Refused on the client build until the player has finished joining, like `player_set_ability`.

- Call: `api->player_set_permission_level(sel, level)`
- Parameters:
    - sel : `PierPlayerSel`
    - level : `int32_t`
- Return type: `bool`
- Section of abi.h: §B player management
- Position in the table: slot 68, counting from 0
- Callers in each binding:
    - Go: [`Player.SetPermissionLevel`](../go/player.md#Player.SetPermissionLevel), [`Raw.PlayerSetPermissionLevel`](../go/raw.md#Raw.PlayerSetPermissionLevel)
    - Zig: [`Player.setPermissionLevel`](../zig/player.md#Player.setPermissionLevel)

### `player_send_message_typed` {#player_send_message_typed}

```c
bool (*player_send_message_typed)(PierPlayerSel sel, PierStr msg, int32_t type);
```

!!! note "Group note"

    Send a message of a specific TextPacketType to one player (additive, gated by `struct_size`). `type` is a TextPacketType value:

    ```text
    0 Raw · 1 Chat · 2 Translate · 3 Popup · 4 JukeboxPopup · 5 Tip ·
    6 SystemMessage · 7 Whisper · 8 Announcement · 9 TextObjectWhisper ·
    10 TextObject · 11 TextObjectAnnouncement.
    ```

    Out-of-range falls back to Raw. Single-string body (like LSE tell): the author/param kinds (Chat/Whisper/Translate) arrive as plain text. plain `player_send_message` remains the Raw/Chat convenience path.

- Call: `api->player_send_message_typed(sel, msg, type)`
- Parameters:
    - sel : `PierPlayerSel`
    - msg : `PierStr`
    - type : `int32_t`
- Return type: `bool`
- Section of abi.h: §I NBT binary, KvDb (thread-safe), system & server info
- Position in the table: slot 190, counting from 0
- Callers in each binding:
    - Go: [`Player.SendMessageTyped`](../go/player.md#Player.SendMessageTyped), [`Raw.PlayerSendMessageTyped`](../go/raw.md#Raw.PlayerSendMessageTyped)
    - Zig: [`Player.tell`](../zig/player.md#Player.tell)

### `player_get_carried_item` {#player_get_carried_item}

```c
bool (*player_get_carried_item)(PierPlayerSel sel, void* ctx, PierStrSink sink);
```

- Call: `api->player_get_carried_item(sel, ctx, sink)`
- Parameters:
    - sel : `PierPlayerSel`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Player: equipment, cooldown, network (dedicated fns)
- Position in the table: slot 201, counting from 0
- Callers in each binding:
    - Go: [`Player.CarriedItem`](../go/player.md#Player.CarriedItem), [`Raw.PlayerGetCarriedItem`](../go/raw.md#Raw.PlayerGetCarriedItem)
    - Zig: [`Player.carriedItem`](../zig/player.md#Player.carriedItem)

### `player_get_item` {#player_get_item}

```c
bool (*player_get_item)(PierPlayerSel sel, int32_t slot, void* ctx, PierStrSink sink);
```

- Call: `api->player_get_item(sel, slot, ctx, sink)`
- Parameters:
    - sel : `PierPlayerSel`
    - slot : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Player: equipment, cooldown, network (dedicated fns)
- Position in the table: slot 202, counting from 0
- Callers in each binding:
    - Go: [`Player.InventoryItem`](../go/player.md#Player.InventoryItem), [`Raw.PlayerGetItem`](../go/raw.md#Raw.PlayerGetItem)
    - Zig: [`Player.item`](../zig/player.md#Player.item)

### `player_set_item` {#player_set_item}

```c
bool (*player_set_item)(PierPlayerSel sel, int32_t slot, PierStr item_snbt);
```

- Call: `api->player_set_item(sel, slot, item_snbt)`
- Parameters:
    - sel : `PierPlayerSel`
    - slot : `int32_t`
    - item_snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: Player: equipment, cooldown, network (dedicated fns)
- Position in the table: slot 203, counting from 0
- Callers in each binding:
    - Go: [`Player.SetInventoryItem`](../go/player.md#Player.SetInventoryItem), [`Raw.PlayerSetItem`](../go/raw.md#Raw.PlayerSetItem)
    - Zig: [`Player.setItem`](../zig/player.md#Player.setItem)

### `player_get_equipment` {#player_get_equipment}

```c
bool (*player_get_equipment)(PierPlayerSel sel, void* ctx, PierStrSink sink);
```

All equipment as SNBT: \[{slot, `item_snbt`},…\] slot: 0=mainhand 1=offhand 2-5=armor

- Call: `api->player_get_equipment(sel, ctx, sink)`
- Parameters:
    - sel : `PierPlayerSel`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Player: equipment, cooldown, network (dedicated fns)
- Position in the table: slot 204, counting from 0
- Callers in each binding:
    - Go: [`Player.Equipment`](../go/player.md#Player.Equipment), [`Raw.PlayerGetEquipment`](../go/raw.md#Raw.PlayerGetEquipment)
    - Zig: [`Player.equipment`](../zig/player.md#Player.equipment)

### `player_get_cooldown` {#player_get_cooldown}

```c
int32_t (*player_get_cooldown)(PierPlayerSel sel, PierStr item_name);
```

Ticks remaining for an item cooldown (-1 if not on cooldown / player offline).

- Call: `api->player_get_cooldown(sel, item_name)`
- Parameters:
    - sel : `PierPlayerSel`
    - item_name : `PierStr`
- Return type: `int32_t`
- Section of abi.h: Player: equipment, cooldown, network (dedicated fns)
- Position in the table: slot 205, counting from 0
- Callers in each binding:
    - Go: [`Player.Cooldown`](../go/player.md#Player.Cooldown), [`Raw.PlayerGetCooldown`](../go/raw.md#Raw.PlayerGetCooldown)
    - Zig: [`Player.cooldown`](../zig/player.md#Player.cooldown)

### `player_start_cooldown` {#player_start_cooldown}

```c
bool (*player_start_cooldown)(PierPlayerSel sel, PierStr item_name, int32_t ticks);
```

- Call: `api->player_start_cooldown(sel, item_name, ticks)`
- Parameters:
    - sel : `PierPlayerSel`
    - item_name : `PierStr`
    - ticks : `int32_t`
- Return type: `bool`
- Section of abi.h: Player: equipment, cooldown, network (dedicated fns)
- Position in the table: slot 206, counting from 0
- Callers in each binding:
    - Go: [`Player.SetCooldown`](../go/player.md#Player.SetCooldown), [`Player.StartCooldown`](../go/player.md#Player.StartCooldown), [`Raw.PlayerStartCooldown`](../go/raw.md#Raw.PlayerStartCooldown)
    - Zig: [`Player.startCooldown`](../zig/player.md#Player.startCooldown), [`Player.setCooldown`](../zig/player.md#Player.setCooldown)

### `player_get_network_status` {#player_get_network_status}

```c
bool (*player_get_network_status)(PierPlayerSel sel, void* ctx, PierStrSink sink);
```

- Call: `api->player_get_network_status(sel, ctx, sink)`
- Parameters:
    - sel : `PierPlayerSel`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Player: equipment, cooldown, network (dedicated fns)
- Position in the table: slot 207, counting from 0
- Callers in each binding:
    - Go: [`Player.NetworkDetail`](../go/player.md#Player.NetworkDetail), [`Raw.PlayerGetNetworkStatus`](../go/raw.md#Raw.PlayerGetNetworkStatus)
    - Zig: [`Player.networkDetail`](../zig/player.md#Player.networkDetail)

### `player_send_title` {#player_send_title}

```c
bool (*player_send_title)(
    PierPlayerSel sel, int32_t type, PierStr text, int32_t fade_in_ticks,
    int32_t stay_ticks, int32_t fade_out_ticks);
```

- Call: `api->player_send_title(sel, type, text, fade_in_ticks, stay_ticks, fade_out_ticks)`
- Parameters:
    - sel : `PierPlayerSel`
    - type : `int32_t`
    - text : `PierStr`
    - fade_in_ticks : `int32_t`
    - stay_ticks : `int32_t`
    - fade_out_ticks : `int32_t`
- Return type: `bool`
- Section of abi.h: Titles
- Position in the table: slot 255, counting from 0
- Callers in each binding:
    - Go: [`Player.SendTitle`](../go/player.md#Player.SendTitle), [`Raw.PlayerSendTitle`](../go/raw.md#Raw.PlayerSendTitle)
    - Zig: [`Player.sendTitle`](../zig/player.md#Player.sendTitle)

### `player_conn_id` {#player_conn_id}

```c
uint64_t (*player_conn_id)(PierPlayerSel who);
```

This player's connection id — the same number packet interceptors see in the packet context.

A packet callback has only `conn_id`, not a player, so per-player rewriting of outbound packets is impossible without this: locking the sky color needs the dimension of the person on that connection, which needs to know who they are.

The alternative is to periodically send packets that override the server's, and that is wrong: the server sends real time while the mod sends locked time, the two kinds interleave, and the client's sky flickers between them. Rewriting is correct, and rewriting needs this slot.

@return the connection id; 0 if the player is offline or their network

```text
identifier is unavailable.
```

Pure append: `PIER_ABI_VERSION` is unchanged, `struct_size` is the gate.

- Call: `api->player_conn_id(who)`
- Parameters:
    - who : `PierPlayerSel`
- Return type: `uint64_t`
- Section of abi.h: Same-toolchain fast lane, appended and struct\_size-gated.
- Position in the table: slot 279, counting from 0
- Callers in each binding:
    - Go: [`Player.ConnID`](../go/player.md#Player.ConnID), [`Raw.PlayerConnId`](../go/raw.md#Raw.PlayerConnId)
    - Zig: [`Player.connId`](../zig/player.md#Player.connId)

### `player_execute_command` {#player_execute_command}

```c
bool (*player_execute_command)(PierPlayerSel sel, PierStr cmd, void* ctx,
                               PierCmdOutputSink sink);
```

Runs one command as an online player and collects what it printed through `sink`, the way `execute_command` does for the console. Server thread only.

The player is the origin of the command: `@s` is the player, relative coordinates are the player's position, and the permission level the engine sees is the player's own, not the console's. `cmd` is the command without the slash; one leading slash is accepted and dropped, since that is how a player types it.

`sink` is called once, with the success flag and the output text, whether the command succeeded or the engine refused it; a null `sink` discards the output. Returns false, and sinks nothing, when the player is not online or the level is not ready: the host did not run the command, which is not the same as the command failing.

- Call: `api->player_execute_command(sel, cmd, ctx, sink)`
- Parameters:
    - sel : `PierPlayerSel`
    - cmd : `PierStr`
    - ctx : `void*`
    - sink : `PierCmdOutputSink`
- Return type: `bool`
- Section of abi.h: Commands as a player
- Position in the table: slot 298, counting from 0
- Callers in each binding:
    - Go: [`Player.ExecuteCommand`](../go/player.md#Player.ExecuteCommand)
    - Zig: [`Player.executeCommand`](../zig/player.md#Player.executeCommand)

### `player_send_time_scale` {#player_send_time_scale}

```c
bool (*player_send_time_scale)(PierPlayerSel player, float scale);
```

Sends one SimTimeScale level event to the selected player. The server timer and abilities are unchanged.

- Call: `api->player_send_time_scale(player, scale)`
- Parameters:
    - player : `PierPlayerSel`
    - scale : `float`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 350, counting from 0
- Callers in each binding:
    - Go: [`Raw.PlayerSendTimeScale`](../go/raw.md#Raw.PlayerSendTimeScale)

### `player_view_mode` {#player_view_mode}

```c
bool (*player_view_mode)(PierPlayerSel player, int32_t mode);
```

Sends a client-only game mode. Pass -1 to restore the authoritative mode and resynchronize abilities.

- Call: `api->player_view_mode(player, mode)`
- Parameters:
    - player : `PierPlayerSel`
    - mode : `int32_t`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 361, counting from 0
- Callers in each binding:
    - Go: [`Raw.PlayerViewMode`](../go/raw.md#Raw.PlayerViewMode)

### `player_create_replica` {#player_create_replica}

```c
uint64_t (*player_create_replica)(PierModHandle mod, PierPlayerSel viewer, PierPlayerSel source);
```

Shows a client-only replica of the source to the viewer with fresh identities, current appearance and skin. Returns a mod-owned handle, zero on failure.

- Call: `api->player_create_replica(mod, viewer, source)`
- Parameters:
    - mod : `PierModHandle`
    - viewer : `PierPlayerSel`
    - source : `PierPlayerSel`
- Return type: `uint64_t`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 362, counting from 0
- Callers in each binding:
    - Go: [`Raw.PlayerCreateReplica`](../go/raw.md#Raw.PlayerCreateReplica)

### `player_remove_replica` {#player_remove_replica}

```c
bool (*player_remove_replica)(PierModHandle mod, uint64_t id);
```

Removes a replica created by this mod. A disconnected viewer also releases the handle.

- Call: `api->player_remove_replica(mod, id)`
- Parameters:
    - mod : `PierModHandle`
    - id : `uint64_t`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 363, counting from 0
- Callers in each binding:
    - Go: [`Raw.PlayerRemoveReplica`](../go/raw.md#Raw.PlayerRemoveReplica)

### `player_show_block` {#player_show_block}

```c
bool (*player_show_block)(PierPlayerSel sel, int32_t x, int32_t y, int32_t z, PierStr block);
```

Shows block `block` (an id such as "minecraft:barrier") at x y z of the player's dimension to this player alone; the world and every other player keep the real block. An empty `block` shows the real block again. The client keeps what it was shown until that block changes or its chunk is sent again, so a caller that moves a shown block restores the old place. False for a player offline, an unknown id, or a packet this version builds differently. Server thread only.

- Call: `api->player_show_block(sel, x, y, z, block)`
- Parameters:
    - sel : `PierPlayerSel`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - block : `PierStr`
- Return type: `bool`
- Section of abi.h: The calling mod's own directories. Thread-safe.
- Position in the table: slot 397, counting from 0
- Callers in each binding:
    - Go: [`Raw.PlayerShowBlock`](../go/raw.md#Raw.PlayerShowBlock)

### `player_set_input_lock` {#player_set_input_lock}

```c
bool (*player_set_input_lock)(PierPlayerSel sel, int32_t input, bool locked);
```

Locks or frees one group of the player's own inputs, a PIER\_INPUT\_\* value, as /inputpermission does. The server keeps the lock and tells the client. An input that two locked groups share stays locked until both are free. `PIER_PPROP_INPUT_LOCKS` reads what is locked. False for a player offline or an unknown group. Server thread only.

- Call: `api->player_set_input_lock(sel, input, locked)`
- Parameters:
    - sel : `PierPlayerSel`
    - input : `int32_t`
    - locked : `bool`
- Return type: `bool`
- Section of abi.h: Added since ABI v3 was released.
- Position in the table: slot 400, counting from 0
- Callers in each binding:
    - Go: [`Raw.PlayerSetInputLock`](../go/raw.md#Raw.PlayerSetInputLock)

## `PierPlayerNumProp` {#PierPlayerNumProp}

`player_get_num` / `player_set_num` keys. (G)=get-only, (S)=settable.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_PPROP_GAME_TYPE"></span>`PIER_PPROP_GAME_TYPE` | `0` | (G) `Player::getPlayerGameType`; write via `player_set_gamemode` |
| <span id="PIER_PPROP_LEVEL"></span>`PIER_PPROP_LEVEL` | `1` | (S) attribute `Player::LEVEL()` |
| <span id="PIER_PPROP_EXPERIENCE"></span>`PIER_PPROP_EXPERIENCE` | `2` | (S) attribute `Player::EXPERIENCE()` (progress 0..1) |
| <span id="PIER_PPROP_HUNGER"></span>`PIER_PPROP_HUNGER` | `3` | (S) attribute `Player::HUNGER()` |
| <span id="PIER_PPROP_SATURATION"></span>`PIER_PPROP_SATURATION` | `4` | (S) attribute `Player::SATURATION()` |
| <span id="PIER_PPROP_EXHAUSTION"></span>`PIER_PPROP_EXHAUSTION` | `5` | (S) attribute `Player::EXHAUSTION()` |
| <span id="PIER_PPROP_XP_NEEDED_NEXT_LEVEL"></span>`PIER_PPROP_XP_NEEDED_NEXT_LEVEL` | `6` | (G) `Player::getXpNeededForNextLevel` |
| <span id="PIER_PPROP_LUCK"></span>`PIER_PPROP_LUCK` | `7` | (G) `Player::getLuck` |
| <span id="PIER_PPROP_SELECTED_SLOT"></span>`PIER_PPROP_SELECTED_SLOT` | `8` | (G) `Player::getSelectedItemSlot`; set via `player_set_selected_slot` |
| <span id="PIER_PPROP_IS_OPERATOR"></span>`PIER_PPROP_IS_OPERATOR` | `9` | (G) `Player::isOperator` |
| <span id="PIER_PPROP_CAN_USE_OPERATOR_BLOCKS"></span>`PIER_PPROP_CAN_USE_OPERATOR_BLOCKS` | `10` | (G) `Player::canUseOperatorBlocks` |
| <span id="PIER_PPROP_IS_FLYING"></span>`PIER_PPROP_IS_FLYING` | `11` | (G) `Player::isFlying` |
| <span id="PIER_PPROP_CAN_JUMP"></span>`PIER_PPROP_CAN_JUMP` | `12` | (G) `Player::canJump` |
| <span id="PIER_PPROP_IS_EMOTING"></span>`PIER_PPROP_IS_EMOTING` | `13` | (G) `Player::isEmoting` |
| <span id="PIER_PPROP_IS_IN_RAID"></span>`PIER_PPROP_IS_IN_RAID` | `14` | (G) Player feet inside the bounds of an ongoing raid |
| <span id="PIER_PPROP_IS_HURT"></span>`PIER_PPROP_IS_HURT` | `15` | (G) `Player::isHurt` |
| <span id="PIER_PPROP_IS_SCOPING"></span>`PIER_PPROP_IS_SCOPING` | `16` | (G) `Player::isScoping` |
| <span id="PIER_PPROP_CAN_SLEEP"></span>`PIER_PPROP_CAN_SLEEP` | `17` | (G) `Player::canSleep` |
| <span id="PIER_PPROP_HAS_RESPAWN_POSITION"></span>`PIER_PPROP_HAS_RESPAWN_POSITION` | `18` | (G) `Player::hasRespawnPosition` |
| <span id="PIER_PPROP_CLIENT_SUB_ID"></span>`PIER_PPROP_CLIENT_SUB_ID` | `19` | (G) `Player::getClientSubId` |
| <span id="PIER_PPROP_CAN_USE_ABILITY"></span>`PIER_PPROP_CAN_USE_ABILITY` | `20` | (G) `Player::canUseAbility` needs an ability index: use `player_can_use_ability` |
| <span id="PIER_PPROP_DIRECTION"></span>`PIER_PPROP_DIRECTION` | `21` | (G) `Player::getDirection` (0=S,1=W,2=N,3=E) |
| <span id="PIER_PPROP_CHUNK_RADIUS"></span>`PIER_PPROP_CHUNK_RADIUS` | `22` | (G) `Player::getChunkRadius` |
| <span id="PIER_PPROP_NETWORK_RTT"></span>`PIER_PPROP_NETWORK_RTT` | `23` | (G) getNetworkStatus().mPing (ms) |
| <span id="PIER_PPROP_PLATFORM"></span>`PIER_PPROP_PLATFORM` | `24` | (G) `Player::getPlatform` |
| <span id="PIER_PPROP_ENCHANTMENT_SEED"></span>`PIER_PPROP_ENCHANTMENT_SEED` | `25` | (G) `Player::getEnchantmentSeed` |
| <span id="PIER_PPROP_IS_USING_ITEM"></span>`PIER_PPROP_IS_USING_ITEM` | `26` | (G) `Player::isUsingItem` |
| <span id="PIER_PPROP_IS_BLOCKING"></span>`PIER_PPROP_IS_BLOCKING` | `27` | (G) `Player::isBlocking` |
| <span id="PIER_PPROP_IS_GLIDING"></span>`PIER_PPROP_IS_GLIDING` | `28` | (G) `Player::isGliding` |
| <span id="PIER_PPROP_IS_SWIMMING"></span>`PIER_PPROP_IS_SWIMMING` | `29` | (G) `Player::isSwimming` |
| <span id="PIER_PPROP_PERMISSION_LEVEL"></span>`PIER_PPROP_PERMISSION_LEVEL` | `30` | (G) `Player::getPlayerPermissionLevel` |
| <span id="PIER_PPROP_SCORE"></span>`PIER_PPROP_SCORE` | `31` | (G) `Player::getScore` |
| <span id="PIER_PPROP_FALL_DISTANCE"></span>`PIER_PPROP_FALL_DISTANCE` | `32` | (G) `Actor::getFallDistance` |
| <span id="PIER_PPROP_IS_DEAD"></span>`PIER_PPROP_IS_DEAD` | `33` | (G) `Actor::isDead` |
| <span id="PIER_PPROP_HAS_DIED_BEFORE"></span>`PIER_PPROP_HAS_DIED_BEFORE` | `34` | (G) `Player::hasDiedBefore` |
| <span id="PIER_PPROP_DIMENSION"></span>`PIER_PPROP_DIMENSION` | `35` | (G) `Actor::getDimensionId` |
| <span id="PIER_PPROP_IS_INITIALIZED"></span>`PIER_PPROP_IS_INITIALIZED` | `36` | (G) `Player::isPlayerInitialized`; 1 for a simulated player |
| <span id="PIER_PPROP_IS_SLEEPING"></span>`PIER_PPROP_IS_SLEEPING` | `37` | (G) `Player::isSleeping` |
| <span id="PIER_PPROP_IS_SIMULATED"></span>`PIER_PPROP_IS_SIMULATED` | `38` | (G) `Actor::isSimulatedPlayer` |
| <span id="PIER_PPROP_ITEM_USE_DURATION"></span>`PIER_PPROP_ITEM_USE_DURATION` | `39` | (G) `Player::getItemUseDuration`, in ticks |
| <span id="PIER_PPROP_XP_EARNED_AT_LEVEL"></span>`PIER_PPROP_XP_EARNED_AT_LEVEL` | `40` | (G) `Player::getXpEarnedAtCurrentLevel` |
| <span id="PIER_PPROP_CAN_FLY"></span>`PIER_PPROP_CAN_FLY` | `41` | (G) `Actor::canFly` |
| <span id="PIER_PPROP_INPUT_LOCKS"></span>`PIER_PPROP_INPUT_LOCKS` | `42` | (G) the PIER\_INPUT\_\* categories the server has locked, bit n for category n; write via `player_set_input_lock` |

## `PierPlayerStrProp` {#PierPlayerStrProp}

`player_get_str` keys.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_PSTR_REAL_NAME"></span>`PIER_PSTR_REAL_NAME` | `0` | `Player::getRealName` |
| <span id="PIER_PSTR_UUID"></span>`PIER_PSTR_UUID` | `1` | `Player::getUuid()`.asString() |
| <span id="PIER_PSTR_XUID"></span>`PIER_PSTR_XUID` | `2` | `Player::getXuid` |
| <span id="PIER_PSTR_IP_AND_PORT"></span>`PIER_PSTR_IP_AND_PORT` | `3` | `Player::getIPAndPort` |
| <span id="PIER_PSTR_LOCALE_CODE"></span>`PIER_PSTR_LOCALE_CODE` | `4` | `Player::getLocaleCode` |
| <span id="PIER_PSTR_NAME_TAG"></span>`PIER_PSTR_NAME_TAG` | `5` | `Actor::getNameTag` (display name) |
| <span id="PIER_PSTR_LAST_DEATH_POS"></span>`PIER_PSTR_LAST_DEATH_POS` | `6` | SNBT {x,y,z} or "" if none |
| <span id="PIER_PSTR_LAST_DEATH_DIMENSION"></span>`PIER_PSTR_LAST_DEATH_DIMENSION` | `7` | dimension id as string |
| <span id="PIER_PSTR_NETWORK_STATUS"></span>`PIER_PSTR_NETWORK_STATUS` | `8` | SNBT {ping,`avg_ping`,`packet_loss`,`max_ping`} |
| <span id="PIER_PSTR_PLATFORM_ONLINE_ID"></span>`PIER_PSTR_PLATFORM_ONLINE_ID` | `9` | `Player::getPlatformOnlineId` |
| <span id="PIER_PSTR_RESPAWN_POS"></span>`PIER_PSTR_RESPAWN_POS` | `10` | Expected respawn location as SNBT {x,y,z,dim}. Players without a personal respawn position use the world spawn. See `PIER_PPROP_HAS_RESPAWN_POSITION`. |
| <span id="PIER_PSTR_SELECTED_ITEM"></span>`PIER_PSTR_SELECTED_ITEM` | `11` | `Player::getSelectedItem` as item SNBT |
| <span id="PIER_PSTR_DEVICE_MODEL"></span>`PIER_PSTR_DEVICE_MODEL` | `12` | `ConnectionRequest::getDeviceModel`; fails for a player with no connection request |
| <span id="PIER_PSTR_PERSONAL_SPAWN"></span>`PIER_PSTR_PERSONAL_SPAWN` | `13` | raw player spawn point, empty if absent; not the world fallback |

## `PIER_INPUT_*` {#PIER_INPUT_CAMERA-group}

`player_set_input_lock`: which of the player's own inputs, as the engine groups them.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_INPUT_CAMERA"></span>`PIER_INPUT_CAMERA` | `1` |  |
| <span id="PIER_INPUT_MOVEMENT"></span>`PIER_INPUT_MOVEMENT` | `2` | 4 to 8 together |
| <span id="PIER_INPUT_LATERAL_MOVEMENT"></span>`PIER_INPUT_LATERAL_MOVEMENT` | `4` |  |
| <span id="PIER_INPUT_SNEAK"></span>`PIER_INPUT_SNEAK` | `5` | flying down as well |
| <span id="PIER_INPUT_JUMP"></span>`PIER_INPUT_JUMP` | `6` | flying up as well |
| <span id="PIER_INPUT_MOUNT"></span>`PIER_INPUT_MOUNT` | `7` |  |
| <span id="PIER_INPUT_DISMOUNT"></span>`PIER_INPUT_DISMOUNT` | `8` |  |
| <span id="PIER_INPUT_MOVE_FORWARD"></span>`PIER_INPUT_MOVE_FORWARD` | `9` |  |
| <span id="PIER_INPUT_MOVE_BACKWARD"></span>`PIER_INPUT_MOVE_BACKWARD` | `10` |  |
| <span id="PIER_INPUT_MOVE_LEFT"></span>`PIER_INPUT_MOVE_LEFT` | `11` |  |
| <span id="PIER_INPUT_MOVE_RIGHT"></span>`PIER_INPUT_MOVE_RIGHT` | `12` |  |
