# Zig: Players

## `Player` {#Player}

```zig
pub const Player = struct {
    sel_kind: SelKind,
    sel_value: []const u8,
    // ...
};
```

One player, named by a selector.

### `Player.byName` {#Player.byName}

```zig
pub fn byName(sel_name: []const u8) Player
```

- Parameters:
    - sel_name : `[]const u8`
- Return type: `Player`

### `Player.byXuid` {#Player.byXuid}

```zig
pub fn byXuid(sel_xuid: []const u8) Player
```

- Parameters:
    - sel_xuid : `[]const u8`
- Return type: `Player`

### `Player.byUuid` {#Player.byUuid}

```zig
pub fn byUuid(sel_uuid: []const u8) Player
```

- Parameters:
    - sel_uuid : `[]const u8`
- Return type: `Player`

### `Player.cSel` {#Player.cSel}

```zig
pub fn cSel(self: Player) core.c.PierPlayerSel
```

- Return type: `core.c.PierPlayerSel`

### `Player.executeCommand` {#Player.executeCommand}

```zig
pub fn executeCommand(self: Player, cmd: []const u8) core.Error!void
```

Runs cmd as this player, with the player's own permission level. Server thread only. The output lines are logged at debug level; a false from the host, a player who is offline or a level that is not ready, is Refused.

- Parameters:
    - cmd : `[]const u8`
- Return type: `core.Error!void`
- Slots: [`player_execute_command`](../cpp/player.md#player_execute_command), [`log`](../cpp/core.md#log)

### `Player.gameType` {#Player.gameType}

```zig
pub fn gameType(self: Player) core.Error!f64
```

`PIER_PPROP_GAME_TYPE`: (G) `Player::getPlayerGameType`; write via `player_set_gamemode`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.level` {#Player.level}

```zig
pub fn level(self: Player) core.Error!f64
```

`PIER_PPROP_LEVEL`: (S) attribute `Player::LEVEL()`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.setLevel` {#Player.setLevel}

```zig
pub fn setLevel(self: Player, new_value: f64) core.Error!void
```

Writes `PIER_PPROP_LEVEL`: (S) attribute `Player::LEVEL()`

- Parameters:
    - new_value : `f64`
- Return type: `core.Error!void`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player.experience` {#Player.experience}

```zig
pub fn experience(self: Player) core.Error!f64
```

`PIER_PPROP_EXPERIENCE`: (S) attribute `Player::EXPERIENCE()` (progress 0..1)

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.setExperience` {#Player.setExperience}

```zig
pub fn setExperience(self: Player, new_value: f64) core.Error!void
```

Writes `PIER_PPROP_EXPERIENCE`: (S) attribute `Player::EXPERIENCE()` (progress 0..1)

- Parameters:
    - new_value : `f64`
- Return type: `core.Error!void`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player.hunger` {#Player.hunger}

```zig
pub fn hunger(self: Player) core.Error!f64
```

`PIER_PPROP_HUNGER`: (S) attribute `Player::HUNGER()`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.setHunger` {#Player.setHunger}

```zig
pub fn setHunger(self: Player, new_value: f64) core.Error!void
```

Writes `PIER_PPROP_HUNGER`: (S) attribute `Player::HUNGER()`

- Parameters:
    - new_value : `f64`
- Return type: `core.Error!void`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player.saturation` {#Player.saturation}

```zig
pub fn saturation(self: Player) core.Error!f64
```

`PIER_PPROP_SATURATION`: (S) attribute `Player::SATURATION()`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.setSaturation` {#Player.setSaturation}

```zig
pub fn setSaturation(self: Player, new_value: f64) core.Error!void
```

Writes `PIER_PPROP_SATURATION`: (S) attribute `Player::SATURATION()`

- Parameters:
    - new_value : `f64`
- Return type: `core.Error!void`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player.exhaustion` {#Player.exhaustion}

```zig
pub fn exhaustion(self: Player) core.Error!f64
```

`PIER_PPROP_EXHAUSTION`: (S) attribute `Player::EXHAUSTION()`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.setExhaustion` {#Player.setExhaustion}

```zig
pub fn setExhaustion(self: Player, new_value: f64) core.Error!void
```

Writes `PIER_PPROP_EXHAUSTION`: (S) attribute `Player::EXHAUSTION()`

- Parameters:
    - new_value : `f64`
- Return type: `core.Error!void`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player.xpNeededNextLevel` {#Player.xpNeededNextLevel}

```zig
pub fn xpNeededNextLevel(self: Player) core.Error!f64
```

`PIER_PPROP_XP_NEEDED_NEXT_LEVEL`: (G) `Player::getXpNeededForNextLevel`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.luck` {#Player.luck}

```zig
pub fn luck(self: Player) core.Error!f64
```

`PIER_PPROP_LUCK`: (G) `Player::getLuck`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.selectedSlot` {#Player.selectedSlot}

```zig
pub fn selectedSlot(self: Player) core.Error!f64
```

`PIER_PPROP_SELECTED_SLOT`: (G) `Player::getSelectedItemSlot`; set via `player_set_selected_slot`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isOperator` {#Player.isOperator}

```zig
pub fn isOperator(self: Player) core.Error!bool
```

`PIER_PPROP_IS_OPERATOR`: (G) `Player::isOperator`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.canUseOperatorBlocks` {#Player.canUseOperatorBlocks}

```zig
pub fn canUseOperatorBlocks(self: Player) core.Error!bool
```

`PIER_PPROP_CAN_USE_OPERATOR_BLOCKS`: (G) `Player::canUseOperatorBlocks`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isFlying` {#Player.isFlying}

```zig
pub fn isFlying(self: Player) core.Error!bool
```

`PIER_PPROP_IS_FLYING`: (G) `Player::isFlying`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.canJump` {#Player.canJump}

```zig
pub fn canJump(self: Player) core.Error!bool
```

`PIER_PPROP_CAN_JUMP`: (G) `Player::canJump`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isEmoting` {#Player.isEmoting}

```zig
pub fn isEmoting(self: Player) core.Error!bool
```

`PIER_PPROP_IS_EMOTING`: (G) `Player::isEmoting`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isInRaid` {#Player.isInRaid}

```zig
pub fn isInRaid(self: Player) core.Error!bool
```

`PIER_PPROP_IS_IN_RAID`: (G) Player feet inside the bounds of an ongoing raid

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isHurt` {#Player.isHurt}

```zig
pub fn isHurt(self: Player) core.Error!bool
```

`PIER_PPROP_IS_HURT`: (G) `Player::isHurt`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isScoping` {#Player.isScoping}

```zig
pub fn isScoping(self: Player) core.Error!bool
```

`PIER_PPROP_IS_SCOPING`: (G) `Player::isScoping`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.canSleep` {#Player.canSleep}

```zig
pub fn canSleep(self: Player) core.Error!bool
```

`PIER_PPROP_CAN_SLEEP`: (G) `Player::canSleep`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.hasRespawnPosition` {#Player.hasRespawnPosition}

```zig
pub fn hasRespawnPosition(self: Player) core.Error!bool
```

`PIER_PPROP_HAS_RESPAWN_POSITION`: (G) `Player::hasRespawnPosition`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.clientSubId` {#Player.clientSubId}

```zig
pub fn clientSubId(self: Player) core.Error!f64
```

`PIER_PPROP_CLIENT_SUB_ID`: (G) `Player::getClientSubId`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.canUseAbility` {#Player.canUseAbility}

```zig
pub fn canUseAbility(self: Player) core.Error!bool
```

`PIER_PPROP_CAN_USE_ABILITY`: (G) `Player::canUseAbility` needs an ability index: use `player_can_use_ability`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.direction` {#Player.direction}

```zig
pub fn direction(self: Player) core.Error!f64
```

`PIER_PPROP_DIRECTION`: (G) `Player::getDirection` (0=S,1=W,2=N,3=E)

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.chunkRadius` {#Player.chunkRadius}

```zig
pub fn chunkRadius(self: Player) core.Error!f64
```

`PIER_PPROP_CHUNK_RADIUS`: (G) `Player::getChunkRadius`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.networkRtt` {#Player.networkRtt}

```zig
pub fn networkRtt(self: Player) core.Error!f64
```

`PIER_PPROP_NETWORK_RTT`: (G) getNetworkStatus().mPing (ms)

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.platform` {#Player.platform}

```zig
pub fn platform(self: Player) core.Error!f64
```

`PIER_PPROP_PLATFORM`: (G) `Player::getPlatform`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.enchantmentSeed` {#Player.enchantmentSeed}

```zig
pub fn enchantmentSeed(self: Player) core.Error!f64
```

`PIER_PPROP_ENCHANTMENT_SEED`: (G) `Player::getEnchantmentSeed`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isUsingItem` {#Player.isUsingItem}

```zig
pub fn isUsingItem(self: Player) core.Error!bool
```

`PIER_PPROP_IS_USING_ITEM`: (G) `Player::isUsingItem`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isBlocking` {#Player.isBlocking}

```zig
pub fn isBlocking(self: Player) core.Error!bool
```

`PIER_PPROP_IS_BLOCKING`: (G) `Player::isBlocking`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isGliding` {#Player.isGliding}

```zig
pub fn isGliding(self: Player) core.Error!bool
```

`PIER_PPROP_IS_GLIDING`: (G) `Player::isGliding`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isSwimming` {#Player.isSwimming}

```zig
pub fn isSwimming(self: Player) core.Error!bool
```

`PIER_PPROP_IS_SWIMMING`: (G) `Player::isSwimming`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.permissionLevel` {#Player.permissionLevel}

```zig
pub fn permissionLevel(self: Player) core.Error!f64
```

`PIER_PPROP_PERMISSION_LEVEL`: (G) `Player::getPlayerPermissionLevel`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.score` {#Player.score}

```zig
pub fn score(self: Player) core.Error!f64
```

`PIER_PPROP_SCORE`: (G) `Player::getScore`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.fallDistance` {#Player.fallDistance}

```zig
pub fn fallDistance(self: Player) core.Error!f64
```

`PIER_PPROP_FALL_DISTANCE`: (G) `Actor::getFallDistance`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isDead` {#Player.isDead}

```zig
pub fn isDead(self: Player) core.Error!bool
```

`PIER_PPROP_IS_DEAD`: (G) `Actor::isDead`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.hasDiedBefore` {#Player.hasDiedBefore}

```zig
pub fn hasDiedBefore(self: Player) core.Error!bool
```

`PIER_PPROP_HAS_DIED_BEFORE`: (G) `Player::hasDiedBefore`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.dimension` {#Player.dimension}

```zig
pub fn dimension(self: Player) core.Error!f64
```

`PIER_PPROP_DIMENSION`: (G) `Actor::getDimensionId`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isInitialized` {#Player.isInitialized}

```zig
pub fn isInitialized(self: Player) core.Error!bool
```

`PIER_PPROP_IS_INITIALIZED`: (G) `Player::isPlayerInitialized`; 1 for a simulated player

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isSleeping` {#Player.isSleeping}

```zig
pub fn isSleeping(self: Player) core.Error!bool
```

`PIER_PPROP_IS_SLEEPING`: (G) `Player::isSleeping`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.isSimulated` {#Player.isSimulated}

```zig
pub fn isSimulated(self: Player) core.Error!bool
```

`PIER_PPROP_IS_SIMULATED`: (G) `Actor::isSimulatedPlayer`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.itemUseDuration` {#Player.itemUseDuration}

```zig
pub fn itemUseDuration(self: Player) core.Error!f64
```

`PIER_PPROP_ITEM_USE_DURATION`: (G) `Player::getItemUseDuration`, in ticks

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.xpEarnedAtLevel` {#Player.xpEarnedAtLevel}

```zig
pub fn xpEarnedAtLevel(self: Player) core.Error!f64
```

`PIER_PPROP_XP_EARNED_AT_LEVEL`: (G) `Player::getXpEarnedAtCurrentLevel`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.canFly` {#Player.canFly}

```zig
pub fn canFly(self: Player) core.Error!bool
```

`PIER_PPROP_CAN_FLY`: (G) `Actor::canFly`

- Return type: `core.Error!bool`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.inputLocks` {#Player.inputLocks}

```zig
pub fn inputLocks(self: Player) core.Error!f64
```

`PIER_PPROP_INPUT_LOCKS`: (G) the PIER\_INPUT\_\* categories the server has locked, bit n for category n; write via `player_set_input_lock`

- Return type: `core.Error!f64`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.realName` {#Player.realName}

```zig
pub fn realName(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_REAL_NAME`: `Player::getRealName`

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.uuid` {#Player.uuid}

```zig
pub fn uuid(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_UUID`: `Player::getUuid()`.asString()

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.xuid` {#Player.xuid}

```zig
pub fn xuid(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_XUID`: `Player::getXuid`

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.ipAndPort` {#Player.ipAndPort}

```zig
pub fn ipAndPort(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_IP_AND_PORT`: `Player::getIPAndPort`

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.localeCode` {#Player.localeCode}

```zig
pub fn localeCode(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_LOCALE_CODE`: `Player::getLocaleCode`

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.nameTag` {#Player.nameTag}

```zig
pub fn nameTag(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_NAME_TAG`: `Actor::getNameTag` (display name)

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.lastDeathPos` {#Player.lastDeathPos}

```zig
pub fn lastDeathPos(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_LAST_DEATH_POS`: SNBT {x,y,z} or "" if none

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.lastDeathDimension` {#Player.lastDeathDimension}

```zig
pub fn lastDeathDimension(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_LAST_DEATH_DIMENSION`: dimension id as string

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.networkStatus` {#Player.networkStatus}

```zig
pub fn networkStatus(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_NETWORK_STATUS`: SNBT {ping,`avg_ping`,`packet_loss`,`max_ping`}

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.platformOnlineId` {#Player.platformOnlineId}

```zig
pub fn platformOnlineId(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_PLATFORM_ONLINE_ID`: `Player::getPlatformOnlineId`

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.respawnPos` {#Player.respawnPos}

```zig
pub fn respawnPos(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_RESPAWN_POS`: Expected respawn location as SNBT {x,y,z,dim}. Players without a personal respawn position use the world spawn. See `PIER_PPROP_HAS_RESPAWN_POSITION`.

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.selectedItem` {#Player.selectedItem}

```zig
pub fn selectedItem(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_SELECTED_ITEM`: `Player::getSelectedItem` as item SNBT

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.deviceModel` {#Player.deviceModel}

```zig
pub fn deviceModel(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_DEVICE_MODEL`: `ConnectionRequest::getDeviceModel`; fails for a player with no connection request

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.personalSpawn` {#Player.personalSpawn}

```zig
pub fn personalSpawn(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

`PIER_PSTR_PERSONAL_SPAWN`: raw player spawn point, empty if absent; not the world fallback

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.setAbility` {#Player.setAbility}

```zig
pub fn setAbility(self: Player, arg_ability: i32, arg_value: f64) core.Error!void
```

setAbility calls the `player_set_ability` slot.

- Parameters:
    - arg_ability : `i32`
    - arg_value : `f64`
- Return type: `core.Error!void`
- Slots: [`player_set_ability`](../cpp/player.md#player_set_ability)

### `Player.canUseAbilityAction` {#Player.canUseAbilityAction}

```zig
pub fn canUseAbilityAction(self: Player, allocator: std.mem.Allocator, arg_ability: i32) core.Error![]u8
```

canUseAbilityAction calls the `player_can_use_ability` slot.

- Parameters:
    - allocator : `std.mem.Allocator`
    - arg_ability : `i32`
- Return type: `core.Error![]u8`
- Slots: [`player_can_use_ability`](../cpp/player.md#player_can_use_ability)

### `Player.setSelectedSlot` {#Player.setSelectedSlot}

```zig
pub fn setSelectedSlot(self: Player, arg_slot: i32) core.Error!void
```

setSelectedSlot calls the `player_set_selected_slot` slot.

- Parameters:
    - arg_slot : `i32`
- Return type: `core.Error!void`
- Slots: [`player_set_selected_slot`](../cpp/player.md#player_set_selected_slot)

### `Player.swapInventorySlots` {#Player.swapInventorySlots}

```zig
pub fn swapInventorySlots(self: Player, arg_from: i32, arg_to: i32) core.Error!void
```

swapInventorySlots calls the `player_swap_inventory_slots` slot.

- Parameters:
    - arg_from : `i32`
    - arg_to : `i32`
- Return type: `core.Error!void`
- Slots: [`player_swap_inventory_slots`](../cpp/player.md#player_swap_inventory_slots)

### `Player.requestInventorySwap` {#Player.requestInventorySwap}

```zig
pub fn requestInventorySwap(self: Player, arg_from: i32, arg_to: i32) core.Error!void
```

requestInventorySwap calls the `player_request_inventory_swap` slot.

- Parameters:
    - arg_from : `i32`
    - arg_to : `i32`
- Return type: `core.Error!void`
- Slots: [`player_request_inventory_swap`](../cpp/player.md#player_request_inventory_swap)

### `Player.giveItem` {#Player.giveItem}

```zig
pub fn giveItem(self: Player, arg_item_snbt: []const u8) core.Error!void
```

giveItem calls the `player_give_item` slot.

- Parameters:
    - arg_item_snbt : `[]const u8`
- Return type: `core.Error!void`
- Slots: [`player_give_item`](../cpp/player.md#player_give_item)

### `Player.setSpawnPoint` {#Player.setSpawnPoint}

```zig
pub fn setSpawnPoint(self: Player, arg_dim: i32, arg_x: i32, arg_y: i32, arg_z: i32) core.Error!void
```

setSpawnPoint calls the `player_set_spawn_point` slot.

- Parameters:
    - arg_dim : `i32`
    - arg_x : `i32`
    - arg_y : `i32`
    - arg_z : `i32`
- Return type: `core.Error!void`
- Slots: [`player_set_spawn_point`](../cpp/player.md#player_set_spawn_point)

### `Player.clearSpawnPoint` {#Player.clearSpawnPoint}

```zig
pub fn clearSpawnPoint(self: Player) core.Error!void
```

clearSpawnPoint calls the `player_clear_spawn_point` slot.

- Return type: `core.Error!void`
- Slots: [`player_clear_spawn_point`](../cpp/player.md#player_clear_spawn_point)

### `Player.setPersonalSpawn` {#Player.setPersonalSpawn}

```zig
pub fn setPersonalSpawn(self: Player, arg_spawn_snbt: []const u8) core.Error!void
```

setPersonalSpawn calls the `player_set_personal_spawn` slot.

- Parameters:
    - arg_spawn_snbt : `[]const u8`
- Return type: `core.Error!void`
- Slots: [`player_set_personal_spawn`](../cpp/player.md#player_set_personal_spawn)

### `Player.inventoryQuiescent` {#Player.inventoryQuiescent}

```zig
pub fn inventoryQuiescent(self: Player) core.Error!bool
```

inventoryQuiescent calls the `player_inventory_quiescent` slot.

- Return type: `core.Error!bool`
- Slots: [`player_inventory_quiescent`](../cpp/player.md#player_inventory_quiescent)

### `Player.checkpointStable` {#Player.checkpointStable}

```zig
pub fn checkpointStable(self: Player) core.Error!bool
```

checkpointStable calls the `player_checkpoint_stable` slot.

- Return type: `core.Error!bool`
- Slots: [`player_checkpoint_stable`](../cpp/player.md#player_checkpoint_stable)

### `Player.checkpointReady` {#Player.checkpointReady}

```zig
pub fn checkpointReady(self: Player) core.Error!bool
```

checkpointReady calls the `player_checkpoint_ready` slot.

- Return type: `core.Error!bool`
- Slots: [`player_checkpoint_ready`](../cpp/player.md#player_checkpoint_ready)

### `Player.checkpoint` {#Player.checkpoint}

```zig
pub fn checkpoint(self: Player, arg_tag: []const u8) core.Error!void
```

checkpoint calls the `player_checkpoint` slot.

- Parameters:
    - arg_tag : `[]const u8`
- Return type: `core.Error!void`
- Slots: [`player_checkpoint`](../cpp/player.md#player_checkpoint)

### `Player.clearTitle` {#Player.clearTitle}

```zig
pub fn clearTitle(self: Player) core.Error!void
```

clearTitle calls the `player_clear_title` slot.

- Return type: `core.Error!void`
- Slots: [`player_clear_title`](../cpp/player.md#player_clear_title)

### `Player.setTitle` {#Player.setTitle}

```zig
pub fn setTitle(self: Player, arg_text: []const u8, arg_slot: i32) core.Error!void
```

setTitle calls the `player_set_title` slot.

- Parameters:
    - arg_text : `[]const u8`
    - arg_slot : `i32`
- Return type: `core.Error!void`
- Slots: [`player_set_title`](../cpp/player.md#player_set_title)

### `Player.addExperience` {#Player.addExperience}

```zig
pub fn addExperience(self: Player, arg_xp: i32) core.Error!void
```

addExperience calls the `player_add_experience` slot.

- Parameters:
    - arg_xp : `i32`
- Return type: `core.Error!void`
- Slots: [`player_add_experience`](../cpp/player.md#player_add_experience)

### `Player.addLevels` {#Player.addLevels}

```zig
pub fn addLevels(self: Player, arg_levels: i32) core.Error!void
```

addLevels calls the `player_add_levels` slot.

- Parameters:
    - arg_levels : `i32`
- Return type: `core.Error!void`
- Slots: [`player_add_levels`](../cpp/player.md#player_add_levels)

### `Player.startRiding` {#Player.startRiding}

```zig
pub fn startRiding(self: Player, arg_vehicle: i64) core.Error!void
```

startRiding calls the `player_start_riding` slot.

- Parameters:
    - arg_vehicle : `i64`
- Return type: `core.Error!void`
- Slots: [`player_start_riding`](../cpp/player.md#player_start_riding)

### `Player.stopRiding` {#Player.stopRiding}

```zig
pub fn stopRiding(self: Player) core.Error!void
```

stopRiding calls the `player_stop_riding` slot.

- Return type: `core.Error!void`
- Slots: [`player_stop_riding`](../cpp/player.md#player_stop_riding)

### `Player.attack` {#Player.attack}

```zig
pub fn attack(self: Player, arg_target: i64) core.Error!void
```

attack calls the `player_attack` slot.

- Parameters:
    - arg_target : `i64`
- Return type: `core.Error!void`
- Slots: [`player_attack`](../cpp/player.md#player_attack)

### `Player.drop` {#Player.drop}

```zig
pub fn drop(self: Player, arg_item_snbt: []const u8, arg_randomly: bool) core.Error!void
```

drop calls the `player_drop` slot.

- Parameters:
    - arg_item_snbt : `[]const u8`
    - arg_randomly : `bool`
- Return type: `core.Error!void`
- Slots: [`player_drop`](../cpp/player.md#player_drop)

### `Player.interact` {#Player.interact}

```zig
pub fn interact(self: Player, arg_target: i64) core.Error!void
```

interact calls the `player_interact` slot.

- Parameters:
    - arg_target : `i64`
- Return type: `core.Error!void`
- Slots: [`player_interact`](../cpp/player.md#player_interact)

### `Player.startUsingItem` {#Player.startUsingItem}

```zig
pub fn startUsingItem(self: Player, arg_item_snbt: []const u8, arg_duration: i32) core.Error!void
```

startUsingItem calls the `player_start_using_item` slot.

- Parameters:
    - arg_item_snbt : `[]const u8`
    - arg_duration : `i32`
- Return type: `core.Error!void`
- Slots: [`player_start_using_item`](../cpp/player.md#player_start_using_item)

### `Player.stopUsingItem` {#Player.stopUsingItem}

```zig
pub fn stopUsingItem(self: Player) core.Error!void
```

stopUsingItem calls the `player_stop_using_item` slot.

- Return type: `core.Error!void`
- Slots: [`player_stop_using_item`](../cpp/player.md#player_stop_using_item)

### `Player.setChunkRadius` {#Player.setChunkRadius}

```zig
pub fn setChunkRadius(self: Player, arg_radius: i32) core.Error!void
```

setChunkRadius calls the `player_set_chunk_radius` slot.

- Parameters:
    - arg_radius : `i32`
- Return type: `core.Error!void`
- Slots: [`player_set_chunk_radius`](../cpp/player.md#player_set_chunk_radius)

### `Player.setEnchantmentSeed` {#Player.setEnchantmentSeed}

```zig
pub fn setEnchantmentSeed(self: Player, arg_seed: i32) core.Error!void
```

setEnchantmentSeed calls the `player_set_enchantment_seed` slot.

- Parameters:
    - arg_seed : `i32`
- Return type: `core.Error!void`
- Slots: [`player_set_enchantment_seed`](../cpp/player.md#player_set_enchantment_seed)

### `Player.registerTrackedBoss` {#Player.registerTrackedBoss}

```zig
pub fn registerTrackedBoss(self: Player, arg_boss: i64) core.Error!void
```

registerTrackedBoss calls the `player_register_tracked_boss` slot.

- Parameters:
    - arg_boss : `i64`
- Return type: `core.Error!void`
- Slots: [`player_register_tracked_boss`](../cpp/player.md#player_register_tracked_boss)

### `Player.unregisterTrackedBoss` {#Player.unregisterTrackedBoss}

```zig
pub fn unregisterTrackedBoss(self: Player, arg_boss: i64) core.Error!void
```

unregisterTrackedBoss calls the `player_unregister_tracked_boss` slot.

- Parameters:
    - arg_boss : `i64`
- Return type: `core.Error!void`
- Slots: [`player_unregister_tracked_boss`](../cpp/player.md#player_unregister_tracked_boss)

### `Player.playEmote` {#Player.playEmote}

```zig
pub fn playEmote(self: Player, arg_piece_id: []const u8) core.Error!void
```

playEmote calls the `player_play_emote` slot.

- Parameters:
    - arg_piece_id : `[]const u8`
- Return type: `core.Error!void`
- Slots: [`player_play_emote`](../cpp/player.md#player_play_emote)

### `Player.resendAllChunks` {#Player.resendAllChunks}

```zig
pub fn resendAllChunks(self: Player) core.Error!void
```

resendAllChunks calls the `player_resend_all_chunks` slot.

- Return type: `core.Error!void`
- Slots: [`player_resend_all_chunks`](../cpp/player.md#player_resend_all_chunks)

### `Player.openInventory` {#Player.openInventory}

```zig
pub fn openInventory(self: Player) core.Error!void
```

openInventory calls the `player_open_inventory` slot.

- Return type: `core.Error!void`
- Slots: [`player_open_inventory`](../cpp/player.md#player_open_inventory)

### `Player.sidebarSet` {#Player.sidebarSet}

```zig
pub fn sidebarSet(self: Player, arg_spec: []const u8) core.Error!void
```

sidebarSet calls the `player_sidebar_set` slot.

- Parameters:
    - arg_spec : `[]const u8`
- Return type: `core.Error!void`
- Slots: [`player_sidebar_set`](../cpp/player.md#player_sidebar_set)

### `Player.sidebarClear` {#Player.sidebarClear}

```zig
pub fn sidebarClear(self: Player, arg_objective: []const u8) core.Error!void
```

sidebarClear calls the `player_sidebar_clear` slot.

- Parameters:
    - arg_objective : `[]const u8`
- Return type: `core.Error!void`
- Slots: [`player_sidebar_clear`](../cpp/player.md#player_sidebar_clear)

### `Player.stopSleeping` {#Player.stopSleeping}

```zig
pub fn stopSleeping(self: Player, arg_forceful: bool) core.Error!void
```

stopSleeping calls the `player_stop_sleeping` slot.

- Parameters:
    - arg_forceful : `bool`
- Return type: `core.Error!void`
- Slots: [`player_stop_sleeping`](../cpp/player.md#player_stop_sleeping)

### `Player.causeExhaustion` {#Player.causeExhaustion}

```zig
pub fn causeExhaustion(self: Player, arg_amount: f64) core.Error!void
```

causeExhaustion calls the `player_cause_exhaustion` slot.

- Parameters:
    - arg_amount : `f64`
- Return type: `core.Error!void`
- Slots: [`player_cause_exhaustion`](../cpp/player.md#player_cause_exhaustion)

### `Player.syncAbilities` {#Player.syncAbilities}

```zig
pub fn syncAbilities(self: Player) core.Error!void
```

syncAbilities calls the `player_sync_abilities` slot.

- Return type: `core.Error!void`
- Slots: [`player_sync_abilities`](../cpp/player.md#player_sync_abilities)

### `Player.eat` {#Player.eat}

```zig
pub fn eat(self: Player, arg_item_snbt: []const u8) core.Error!void
```

eat calls the `player_eat` slot.

- Parameters:
    - arg_item_snbt : `[]const u8`
- Return type: `core.Error!void`
- Slots: [`player_eat`](../cpp/player.md#player_eat)

### `Player.setPermissionLevel` {#Player.setPermissionLevel}

```zig
pub fn setPermissionLevel(self: Player, arg_level: i32) core.Error!void
```

setPermissionLevel calls the `player_set_permission_level` slot.

- Parameters:
    - arg_level : `i32`
- Return type: `core.Error!void`
- Slots: [`player_set_permission_level`](../cpp/player.md#player_set_permission_level)

### `Player.startCooldown` {#Player.startCooldown}

```zig
pub fn startCooldown(self: Player, arg_item_name: []const u8, arg_ticks: i32) core.Error!void
```

startCooldown calls the `player_start_cooldown` slot.

- Parameters:
    - arg_item_name : `[]const u8`
    - arg_ticks : `i32`
- Return type: `core.Error!void`
- Slots: [`player_start_cooldown`](../cpp/player.md#player_start_cooldown)

### `Player.asEntity` {#Player.asEntity}

```zig
pub fn asEntity(self: Player) core.Error!Entity
```

Resolves the selector to the player's actor, which gives the calls of `Entity`. NoAnswer when the player is offline.

- Return type: `core.Error!Entity`
- Slots: [`player_resolve`](../cpp/player.md#player_resolve)

### `Player.isOnline` {#Player.isOnline}

```zig
pub fn isOnline(self: Player) bool
```

Whether the selector resolves to anyone online now.

- Return type: `bool`
- Slots: [`player_resolve`](../cpp/player.md#player_resolve)

### `Player.connId` {#Player.connId}

```zig
pub fn connId(self: Player) core.Error!u64
```

The connection id of this player, the same number a packet handler sees. NoAnswer when the player is offline or has no network identity.

- Return type: `core.Error!u64`
- Slots: [`player_conn_id`](../cpp/player.md#player_conn_id)

### `Player.teleport` {#Player.teleport}

```zig
pub fn teleport(self: Player, dim: i32, x: f64, y: f64, z: f64) core.Error!void
```

Teleports. A custom dimension, with an id of 3 or above, goes through here too, and the host refuses a dimension whose engine instance does not match.

- Parameters:
    - dim : `i32`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- Return type: `core.Error!void`
- Slots: [`player_teleport`](../cpp/player.md#player_teleport)

### `Player.sendMessage` {#Player.sendMessage}

```zig
pub fn sendMessage(self: Player, msg: []const u8) core.Error!void
```

- Parameters:
    - msg : `[]const u8`
- Return type: `core.Error!void`
- Slots: [`player_send_message`](../cpp/player.md#player_send_message)

### `Player.tell` {#Player.tell}

```zig
pub fn tell(self: Player, msg: []const u8, kind: types.MessageType) core.Error!void
```

Sends one message with a given `TextPacketType`.

- Parameters:
    - msg : `[]const u8`
    - kind : `types.MessageType`
- Return type: `core.Error!void`
- Slots: [`player_send_message_typed`](../cpp/player.md#player_send_message_typed)

### `Player.sendTitle` {#Player.sendTitle}

```zig
pub fn sendTitle(self: Player, kind: types.TitleKind, text: []const u8, times: ?types.TitleTimes) core.Error!void
```

Sends one title. Only a title, a subtitle or an action bar carries text. `times` of null leaves the durations to the host.

- Parameters:
    - kind : `types.TitleKind`
    - text : `[]const u8`
    - times : `?types.TitleTimes`
- Return type: `core.Error!void`
- Slots: [`player_send_title`](../cpp/player.md#player_send_title)

### `Player.setGameMode` {#Player.setGameMode}

```zig
pub fn setGameMode(self: Player, mode: types.GameMode) core.Error!void
```

- Parameters:
    - mode : `types.GameMode`
- Return type: `core.Error!void`
- Slots: [`player_set_gamemode`](../cpp/player.md#player_set_gamemode)

### `Player.disconnect` {#Player.disconnect}

```zig
pub fn disconnect(self: Player, reason: []const u8) core.Error!void
```

Disconnects the player with a reason the client shows.

- Parameters:
    - reason : `[]const u8`
- Return type: `core.Error!void`
- Slots: [`player_disconnect`](../cpp/player.md#player_disconnect)

### `Player.item` {#Player.item}

```zig
pub fn item(self: Player, allocator: std.mem.Allocator, slot: i32) core.Error![]u8
```

One inventory slot as item SNBT, owned by the caller.

- Parameters:
    - allocator : `std.mem.Allocator`
    - slot : `i32`
- Return type: `core.Error![]u8`
- Slots: [`player_get_item`](../cpp/player.md#player_get_item)

### `Player.setItem` {#Player.setItem}

```zig
pub fn setItem(self: Player, slot: i32, item_snbt: []const u8) core.Error!void
```

Writes one inventory slot. Refresh the container afterwards, or the client keeps showing the old item.

- Parameters:
    - slot : `i32`
    - item_snbt : `[]const u8`
- Return type: `core.Error!void`
- Slots: [`player_set_item`](../cpp/player.md#player_set_item)

### `Player.carriedItem` {#Player.carriedItem}

```zig
pub fn carriedItem(self: Player, allocator: std.mem.Allocator) core.Error![]u8
```

The item in hand as item SNBT, owned by the caller.

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error![]u8`
- Slots: [`player_get_carried_item`](../cpp/player.md#player_get_carried_item)

### `Player.equipment` {#Player.equipment}

```zig
pub fn equipment(self: Player, allocator: std.mem.Allocator) core.Error!types.Owned(types.EquipmentEntry)
```

The full equipment set. For the `slot` numbering see `types.EquipSlot`.

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error!types.Owned(types.EquipmentEntry)`
- Slots: [`player_get_equipment`](../cpp/player.md#player_get_equipment)

### `Player.cooldown` {#Player.cooldown}

```zig
pub fn cooldown(self: Player, item_name: []const u8) core.Error!?i32
```

How many ticks of cooldown one item has left; null when it is not on cooldown.

- Parameters:
    - item_name : `[]const u8`
- Return type: `core.Error!?i32`
- Slots: [`player_get_cooldown`](../cpp/player.md#player_get_cooldown)

### `Player.setCooldown` {#Player.setCooldown}

```zig
pub fn setCooldown(self: Player, item_name: []const u8, ticks: i32) core.Error!void
```

- Parameters:
    - item_name : `[]const u8`
    - ticks : `i32`
- Return type: `core.Error!void`
- Slots: [`player_start_cooldown`](../cpp/player.md#player_start_cooldown)

### `Player.networkDetail` {#Player.networkDetail}

```zig
pub fn networkDetail(self: Player, allocator: std.mem.Allocator) core.Error!types.NetworkStatus
```

The network status in detail.

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error!types.NetworkStatus`
- Slots: [`player_get_network_status`](../cpp/player.md#player_get_network_status)

### `Player.position` {#Player.position}

```zig
pub fn position(self: Player, allocator: std.mem.Allocator) core.Error!types.PlayerPosition
```

The feet position and the dimension. It goes through a dedicated slot and not a property number, because a position needs three numbers and an id at once.

- Parameters:
    - allocator : `std.mem.Allocator`
- Return type: `core.Error!types.PlayerPosition`
- Slots: [`get_player_position`](../cpp/player.md#get_player_position), [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.inventory` {#Player.inventory}

```zig
pub fn inventory(self: Player) container.Container
```

- Return type: `container.Container`

### `Player.enderChest` {#Player.enderChest}

```zig
pub fn enderChest(self: Player) container.Container
```

- Return type: `container.Container`

### `Player.armor` {#Player.armor}

```zig
pub fn armor(self: Player) container.Container
```

- Return type: `container.Container`

### `Player.offhandContainer` {#Player.offhandContainer}

```zig
pub fn offhandContainer(self: Player) container.Container
```

- Return type: `container.Container`

## `SelKind` {#SelKind}

```zig
pub const SelKind = enum(i32) {
    name = 0, xuid = 1, uuid = 2
};
```

How a Player selector names its player. A decision about permissions, money or ownership keys on the xuid: a name can change hands.
