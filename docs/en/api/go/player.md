# Go: Players

## Functions {#functions}

### `PlayerByName` {#PlayerByName}

```go
func PlayerByName(name string) Player
```

PlayerByName is the player with this name. A decision about permissions, money or ownership uses PlayerByXuid: a name can change hands.

- Parameters:
    - name : `string`
- Return type: `Player`

### `PlayerByXuid` {#PlayerByXuid}

```go
func PlayerByXuid(xuid string) Player
```

PlayerByXuid is the player with this xuid.

- Parameters:
    - xuid : `string`
- Return type: `Player`

### `PlayerByUuid` {#PlayerByUuid}

```go
func PlayerByUuid(uuid string) Player
```

PlayerByUuid is the player with this uuid.

- Parameters:
    - uuid : `string`
- Return type: `Player`

### `Broadcast` {#Broadcast}

```go
func Broadcast(msg string) error
```

Broadcast sends a message to every online player.

- Parameters:
    - msg : `string`
- Return type: `error`
- Slots: [`broadcast_message`](../cpp/player.md#broadcast_message)

### `ListPlayers` {#ListPlayers}

```go
func ListPlayers() ([]PlayerInfo, error)
```

ListPlayers lists the online players. An entry that does not parse is skipped with a warning, so one bad entry does not make who is online unanswerable.

- Return type: `([]PlayerInfo, error)`
- Slots: [`list_players`](../cpp/player.md#list_players), [`log`](../cpp/core.md#log)

### `PositionOf` {#PositionOf}

```go
func PositionOf(name string) (PlayerPos, error)
```

PositionOf looks up the feet position and the dimension of a connected player by name.

- Parameters:
    - name : `string`
- Return type: `(PlayerPos, error)`
- Slots: [`get_player_position`](../cpp/player.md#get_player_position)

### `ByName` {#ByName}

```go
func ByName(name string) PlayerSel
```

ByName selects a player by name.

- Parameters:
    - name : `string`
- Return type: `PlayerSel`

### `ByXuid` {#ByXuid}

```go
func ByXuid(xuid string) PlayerSel
```

ByXuid selects a player by xuid.

- Parameters:
    - xuid : `string`
- Return type: `PlayerSel`

### `ByUuid` {#ByUuid}

```go
func ByUuid(uuid string) PlayerSel
```

ByUuid selects a player by uuid.

- Parameters:
    - uuid : `string`
- Return type: `PlayerSel`

## `Player` {#Player}

```go
type Player struct {
    Sel PlayerSel
}
```

Player is one player, named by a selector. Most of its methods are generated from the constant tables of abi.h, one per property and verb; the rest are below.

### `Player.ExecuteCommand` {#Player.ExecuteCommand}

```go
func (p Player) ExecuteCommand(cmd string) ([]CommandOutput, error)
```

ExecuteCommand runs cmd as this player, with the player's own permission level, and returns what it printed. Server thread only. An error means the player is offline, the level is not ready, or the host cannot run commands. One leading slash is accepted and dropped.

- Parameters:
    - cmd : `string`
- Return type: `([]CommandOutput, error)`
- Slots: [`player_execute_command`](../cpp/player.md#player_execute_command)

### `Player.Resolve` {#Player.Resolve}

```go
func (p Player) Resolve() (Entity, error)
```

Resolve is the player's actor. An error means nobody matches the selector.

- Return type: `(Entity, error)`
- Slots: [`player_resolve`](../cpp/player.md#player_resolve)

### `Player.IsOnline` {#Player.IsOnline}

```go
func (p Player) IsOnline() bool
```

IsOnline reports whether the selector matches an online player.

- Return type: `bool`
- Slots: [`player_resolve`](../cpp/player.md#player_resolve)

### `Player.SendMessage` {#Player.SendMessage}

```go
func (p Player) SendMessage(msg string) error
```

SendMessage sends a chat line to the player.

- Parameters:
    - msg : `string`
- Return type: `error`
- Slots: [`player_send_message`](../cpp/player.md#player_send_message)

### `Player.SendMessageTyped` {#Player.SendMessageTyped}

```go
func (p Player) SendMessageTyped(msg string, kind int32) error
```

SendMessageTyped sends a message of a given TextPacket type to the player.

- Parameters:
    - msg : `string`
    - kind : `int32`
- Return type: `error`
- Slots: [`player_send_message_typed`](../cpp/player.md#player_send_message_typed)

### `Player.SendTitle` {#Player.SendTitle}

```go
func (p Player) SendTitle(slot int32, text string, fadeIn, stay, fadeOut int32) error
```

SendTitle shows a title: slot 0 title, 1 subtitle, 2 action bar; the times are in ticks.

- Parameters:
    - slot : `int32`
    - text : `string`
    - fadeIn : `int32`
    - stay : `int32`
    - fadeOut : `int32`
- Return type: `error`
- Slots: [`player_send_title`](../cpp/player.md#player_send_title)

### `Player.Disconnect` {#Player.Disconnect}

```go
func (p Player) Disconnect(reason string) error
```

Disconnect removes the player from the server with a reason.

- Parameters:
    - reason : `string`
- Return type: `error`
- Slots: [`player_disconnect`](../cpp/player.md#player_disconnect)

### `Player.SetGameType` {#Player.SetGameType}

```go
func (p Player) SetGameType(mode int32) error
```

SetGameType sets the player's game mode, the value GameType reads.

- Parameters:
    - mode : `int32`
- Return type: `error`
- Slots: [`player_set_gamemode`](../cpp/player.md#player_set_gamemode)

### `Player.Teleport` {#Player.Teleport}

```go
func (p Player) Teleport(dim int32, x, y, z float64) error
```

Teleport moves the player to a position of any registered dimension.

- Parameters:
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `error`
- Slots: [`player_teleport`](../cpp/player.md#player_teleport)

### `Player.CarriedItem` {#Player.CarriedItem}

```go
func (p Player) CarriedItem() (Item, error)
```

CarriedItem is the item in the player's hand.

- Return type: `(Item, error)`
- Slots: [`player_get_carried_item`](../cpp/player.md#player_get_carried_item)

### `Player.InventoryItem` {#Player.InventoryItem}

```go
func (p Player) InventoryItem(slot int32) (Item, error)
```

InventoryItem is the item in one inventory slot.

- Parameters:
    - slot : `int32`
- Return type: `(Item, error)`
- Slots: [`player_get_item`](../cpp/player.md#player_get_item)

### `Player.SetInventoryItem` {#Player.SetInventoryItem}

```go
func (p Player) SetInventoryItem(slot int32, item Item) error
```

SetInventoryItem puts an item into one inventory slot.

- Parameters:
    - slot : `int32`
    - item : `Item`
- Return type: `error`
- Slots: [`player_set_item`](../cpp/player.md#player_set_item)

### `Player.ConnID` {#Player.ConnID}

```go
func (p Player) ConnID() (uint64, error)
```

ConnID is the player's network connection id.

- Return type: `(uint64, error)`
- Slots: [`player_conn_id`](../cpp/player.md#player_conn_id)

### `Player.Inventory` {#Player.Inventory}

```go
func (p Player) Inventory() Container
```

Inventory is the player's inventory as a container.

- Return type: `Container`

### `Player.EnderChest` {#Player.EnderChest}

```go
func (p Player) EnderChest() Container
```

EnderChest is the player's ender chest as a container.

- Return type: `Container`

### `Player.Armor` {#Player.Armor}

```go
func (p Player) Armor() Container
```

Armor is the player's armor slots as a container.

- Return type: `Container`

### `Player.Offhand` {#Player.Offhand}

```go
func (p Player) Offhand() Container
```

Offhand is the player's offhand slot as a container.

- Return type: `Container`

### `Player.Position` {#Player.Position}

```go
func (p Player) Position() (PlayerPos, error)
```

Position is the player's feet position and dimension.

- Return type: `(PlayerPos, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str), [`get_player_position`](../cpp/player.md#get_player_position)

### `Player.Cooldown` {#Player.Cooldown}

```go
func (p Player) Cooldown(itemName string) (int32, error)
```

Cooldown is how many ticks of cooldown the item has left, and -1 when it is not on cooldown.

- Parameters:
    - itemName : `string`
- Return type: `(int32, error)`
- Slots: [`player_get_cooldown`](../cpp/player.md#player_get_cooldown)

### `Player.SetCooldown` {#Player.SetCooldown}

```go
func (p Player) SetCooldown(itemName string, ticks int32) error
```

SetCooldown puts the item on cooldown for the player.

- Parameters:
    - itemName : `string`
    - ticks : `int32`
- Return type: `error`
- Slots: [`player_start_cooldown`](../cpp/player.md#player_start_cooldown)

### `Player.Equipment` {#Player.Equipment}

```go
func (p Player) Equipment() ([]SlotItem, error)
```

Equipment lists the equipment of the player, one entry per slot of the engine's numbering.

- Return type: `([]SlotItem, error)`
- Slots: [`player_get_equipment`](../cpp/player.md#player_get_equipment)

### `Player.NetworkDetail` {#Player.NetworkDetail}

```go
func (p Player) NetworkDetail() (NetworkStatus, error)
```

NetworkDetail reads the network status of the player.

- Return type: `(NetworkStatus, error)`
- Slots: [`player_get_network_status`](../cpp/player.md#player_get_network_status)

### `Player.SendPacket` {#Player.SendPacket}

```go
func (p Player) SendPacket(packetID int32, body []byte) error
```

SendPacket pushes one raw packet onto the connection of the player: the id and the body, without the header.

- Parameters:
    - packetID : `int32`
    - body : `[]byte`
- Return type: `error`
- Slots: [`send_packet`](../cpp/packet.md#send_packet)

### `Player.ShowParticle` {#Player.ShowParticle}

```go
func (p Player) ShowParticle(dim int32, effect string, x, y, z float64) error
```

ShowParticle spawns a particle that only this player sees.

- Parameters:
    - dim : `int32`
    - effect : `string`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- Return type: `error`
- Slots: [`spawn_particle_for`](../cpp/world.md#spawn_particle_for)

### `Player.GameType` {#Player.GameType}

```go
func (p Player) GameType() (float64, error)
```

GameType reads `PIER_PPROP_GAME_TYPE`: (G) `Player::getPlayerGameType`; write via `player_set_gamemode`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Level` {#Player.Level}

```go
func (p Player) Level() (float64, error)
```

Level reads `PIER_PPROP_LEVEL`: (S) attribute `Player::LEVEL()`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SetLevel` {#Player.SetLevel}

```go
func (p Player) SetLevel(v float64) error
```

SetLevel writes `PIER_PPROP_LEVEL`: (S) attribute `Player::LEVEL()`

- Parameters:
    - v : `float64`
- Return type: `error`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player.Experience` {#Player.Experience}

```go
func (p Player) Experience() (float64, error)
```

Experience reads `PIER_PPROP_EXPERIENCE`: (S) attribute `Player::EXPERIENCE()` (progress 0..1)

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SetExperience` {#Player.SetExperience}

```go
func (p Player) SetExperience(v float64) error
```

SetExperience writes `PIER_PPROP_EXPERIENCE`: (S) attribute `Player::EXPERIENCE()` (progress 0..1)

- Parameters:
    - v : `float64`
- Return type: `error`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player.Hunger` {#Player.Hunger}

```go
func (p Player) Hunger() (float64, error)
```

Hunger reads `PIER_PPROP_HUNGER`: (S) attribute `Player::HUNGER()`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SetHunger` {#Player.SetHunger}

```go
func (p Player) SetHunger(v float64) error
```

SetHunger writes `PIER_PPROP_HUNGER`: (S) attribute `Player::HUNGER()`

- Parameters:
    - v : `float64`
- Return type: `error`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player.Saturation` {#Player.Saturation}

```go
func (p Player) Saturation() (float64, error)
```

Saturation reads `PIER_PPROP_SATURATION`: (S) attribute `Player::SATURATION()`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SetSaturation` {#Player.SetSaturation}

```go
func (p Player) SetSaturation(v float64) error
```

SetSaturation writes `PIER_PPROP_SATURATION`: (S) attribute `Player::SATURATION()`

- Parameters:
    - v : `float64`
- Return type: `error`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player.Exhaustion` {#Player.Exhaustion}

```go
func (p Player) Exhaustion() (float64, error)
```

Exhaustion reads `PIER_PPROP_EXHAUSTION`: (S) attribute `Player::EXHAUSTION()`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SetExhaustion` {#Player.SetExhaustion}

```go
func (p Player) SetExhaustion(v float64) error
```

SetExhaustion writes `PIER_PPROP_EXHAUSTION`: (S) attribute `Player::EXHAUSTION()`

- Parameters:
    - v : `float64`
- Return type: `error`
- Slots: [`player_set_num`](../cpp/player.md#player_set_num)

### `Player.XpNeededNextLevel` {#Player.XpNeededNextLevel}

```go
func (p Player) XpNeededNextLevel() (float64, error)
```

XpNeededNextLevel reads `PIER_PPROP_XP_NEEDED_NEXT_LEVEL`: (G) `Player::getXpNeededForNextLevel`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Luck` {#Player.Luck}

```go
func (p Player) Luck() (float64, error)
```

Luck reads `PIER_PPROP_LUCK`: (G) `Player::getLuck`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SelectedSlot` {#Player.SelectedSlot}

```go
func (p Player) SelectedSlot() (float64, error)
```

SelectedSlot reads `PIER_PPROP_SELECTED_SLOT`: (G) `Player::getSelectedItemSlot`; set via `player_set_selected_slot`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsOperator` {#Player.IsOperator}

```go
func (p Player) IsOperator() (bool, error)
```

IsOperator reads `PIER_PPROP_IS_OPERATOR`: (G) `Player::isOperator`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.CanUseOperatorBlocks` {#Player.CanUseOperatorBlocks}

```go
func (p Player) CanUseOperatorBlocks() (bool, error)
```

CanUseOperatorBlocks reads `PIER_PPROP_CAN_USE_OPERATOR_BLOCKS`: (G) `Player::canUseOperatorBlocks`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsFlying` {#Player.IsFlying}

```go
func (p Player) IsFlying() (bool, error)
```

IsFlying reads `PIER_PPROP_IS_FLYING`: (G) `Player::isFlying`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.CanJump` {#Player.CanJump}

```go
func (p Player) CanJump() (bool, error)
```

CanJump reads `PIER_PPROP_CAN_JUMP`: (G) `Player::canJump`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsEmoting` {#Player.IsEmoting}

```go
func (p Player) IsEmoting() (bool, error)
```

IsEmoting reads `PIER_PPROP_IS_EMOTING`: (G) `Player::isEmoting`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsInRaid` {#Player.IsInRaid}

```go
func (p Player) IsInRaid() (bool, error)
```

IsInRaid reads `PIER_PPROP_IS_IN_RAID`: (G) Player feet inside the bounds of an ongoing raid

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsHurt` {#Player.IsHurt}

```go
func (p Player) IsHurt() (bool, error)
```

IsHurt reads `PIER_PPROP_IS_HURT`: (G) `Player::isHurt`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsScoping` {#Player.IsScoping}

```go
func (p Player) IsScoping() (bool, error)
```

IsScoping reads `PIER_PPROP_IS_SCOPING`: (G) `Player::isScoping`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.CanSleep` {#Player.CanSleep}

```go
func (p Player) CanSleep() (bool, error)
```

CanSleep reads `PIER_PPROP_CAN_SLEEP`: (G) `Player::canSleep`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.HasRespawnPosition` {#Player.HasRespawnPosition}

```go
func (p Player) HasRespawnPosition() (bool, error)
```

HasRespawnPosition reads `PIER_PPROP_HAS_RESPAWN_POSITION`: (G) `Player::hasRespawnPosition`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.ClientSubId` {#Player.ClientSubId}

```go
func (p Player) ClientSubId() (float64, error)
```

ClientSubId reads `PIER_PPROP_CLIENT_SUB_ID`: (G) `Player::getClientSubId`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.CanUseAbility` {#Player.CanUseAbility}

```go
func (p Player) CanUseAbility() (bool, error)
```

CanUseAbility reads `PIER_PPROP_CAN_USE_ABILITY`: (G) `Player::canUseAbility` needs an ability index: use `player_can_use_ability`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Direction` {#Player.Direction}

```go
func (p Player) Direction() (float64, error)
```

Direction reads `PIER_PPROP_DIRECTION`: (G) `Player::getDirection` (0=S,1=W,2=N,3=E)

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.ChunkRadius` {#Player.ChunkRadius}

```go
func (p Player) ChunkRadius() (float64, error)
```

ChunkRadius reads `PIER_PPROP_CHUNK_RADIUS`: (G) `Player::getChunkRadius`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.NetworkRtt` {#Player.NetworkRtt}

```go
func (p Player) NetworkRtt() (float64, error)
```

NetworkRtt reads `PIER_PPROP_NETWORK_RTT`: (G) getNetworkStatus().mPing (ms)

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Platform` {#Player.Platform}

```go
func (p Player) Platform() (float64, error)
```

Platform reads `PIER_PPROP_PLATFORM`: (G) `Player::getPlatform`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.EnchantmentSeed` {#Player.EnchantmentSeed}

```go
func (p Player) EnchantmentSeed() (float64, error)
```

EnchantmentSeed reads `PIER_PPROP_ENCHANTMENT_SEED`: (G) `Player::getEnchantmentSeed`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsUsingItem` {#Player.IsUsingItem}

```go
func (p Player) IsUsingItem() (bool, error)
```

IsUsingItem reads `PIER_PPROP_IS_USING_ITEM`: (G) `Player::isUsingItem`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsBlocking` {#Player.IsBlocking}

```go
func (p Player) IsBlocking() (bool, error)
```

IsBlocking reads `PIER_PPROP_IS_BLOCKING`: (G) `Player::isBlocking`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsGliding` {#Player.IsGliding}

```go
func (p Player) IsGliding() (bool, error)
```

IsGliding reads `PIER_PPROP_IS_GLIDING`: (G) `Player::isGliding`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsSwimming` {#Player.IsSwimming}

```go
func (p Player) IsSwimming() (bool, error)
```

IsSwimming reads `PIER_PPROP_IS_SWIMMING`: (G) `Player::isSwimming`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.PermissionLevel` {#Player.PermissionLevel}

```go
func (p Player) PermissionLevel() (float64, error)
```

PermissionLevel reads `PIER_PPROP_PERMISSION_LEVEL`: (G) `Player::getPlayerPermissionLevel`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Score` {#Player.Score}

```go
func (p Player) Score() (float64, error)
```

Score reads `PIER_PPROP_SCORE`: (G) `Player::getScore`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.FallDistance` {#Player.FallDistance}

```go
func (p Player) FallDistance() (float64, error)
```

FallDistance reads `PIER_PPROP_FALL_DISTANCE`: (G) `Actor::getFallDistance`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsDead` {#Player.IsDead}

```go
func (p Player) IsDead() (bool, error)
```

IsDead reads `PIER_PPROP_IS_DEAD`: (G) `Actor::isDead`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.HasDiedBefore` {#Player.HasDiedBefore}

```go
func (p Player) HasDiedBefore() (bool, error)
```

HasDiedBefore reads `PIER_PPROP_HAS_DIED_BEFORE`: (G) `Player::hasDiedBefore`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Dimension` {#Player.Dimension}

```go
func (p Player) Dimension() (float64, error)
```

Dimension reads `PIER_PPROP_DIMENSION`: (G) `Actor::getDimensionId`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsInitialized` {#Player.IsInitialized}

```go
func (p Player) IsInitialized() (bool, error)
```

IsInitialized reads `PIER_PPROP_IS_INITIALIZED`: (G) `Player::isPlayerInitialized`; 1 for a simulated player

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsSleeping` {#Player.IsSleeping}

```go
func (p Player) IsSleeping() (bool, error)
```

IsSleeping reads `PIER_PPROP_IS_SLEEPING`: (G) `Player::isSleeping`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsSimulated` {#Player.IsSimulated}

```go
func (p Player) IsSimulated() (bool, error)
```

IsSimulated reads `PIER_PPROP_IS_SIMULATED`: (G) `Actor::isSimulatedPlayer`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.ItemUseDuration` {#Player.ItemUseDuration}

```go
func (p Player) ItemUseDuration() (float64, error)
```

ItemUseDuration reads `PIER_PPROP_ITEM_USE_DURATION`: (G) `Player::getItemUseDuration`, in ticks

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.XpEarnedAtLevel` {#Player.XpEarnedAtLevel}

```go
func (p Player) XpEarnedAtLevel() (float64, error)
```

XpEarnedAtLevel reads `PIER_PPROP_XP_EARNED_AT_LEVEL`: (G) `Player::getXpEarnedAtCurrentLevel`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.CanFly` {#Player.CanFly}

```go
func (p Player) CanFly() (bool, error)
```

CanFly reads `PIER_PPROP_CAN_FLY`: (G) `Actor::canFly`

- Return type: `(bool, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.InputLocks` {#Player.InputLocks}

```go
func (p Player) InputLocks() (float64, error)
```

InputLocks reads `PIER_PPROP_INPUT_LOCKS`: (G) the PIER\_INPUT\_\* categories the server has locked, bit n for category n; write via `player_set_input_lock`

- Return type: `(float64, error)`
- Slots: [`player_get_num`](../cpp/player.md#player_get_num)

### `Player.RealName` {#Player.RealName}

```go
func (p Player) RealName() (string, error)
```

RealName reads `PIER_PSTR_REAL_NAME`: `Player::getRealName`

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.Uuid` {#Player.Uuid}

```go
func (p Player) Uuid() (string, error)
```

Uuid reads `PIER_PSTR_UUID`: `Player::getUuid()`.asString()

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.Xuid` {#Player.Xuid}

```go
func (p Player) Xuid() (string, error)
```

Xuid reads `PIER_PSTR_XUID`: `Player::getXuid`

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.IpAndPort` {#Player.IpAndPort}

```go
func (p Player) IpAndPort() (string, error)
```

IpAndPort reads `PIER_PSTR_IP_AND_PORT`: `Player::getIPAndPort`

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.LocaleCode` {#Player.LocaleCode}

```go
func (p Player) LocaleCode() (string, error)
```

LocaleCode reads `PIER_PSTR_LOCALE_CODE`: `Player::getLocaleCode`

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.NameTag` {#Player.NameTag}

```go
func (p Player) NameTag() (string, error)
```

NameTag reads `PIER_PSTR_NAME_TAG`: `Actor::getNameTag` (display name)

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.LastDeathPos` {#Player.LastDeathPos}

```go
func (p Player) LastDeathPos() (string, error)
```

LastDeathPos reads `PIER_PSTR_LAST_DEATH_POS`: SNBT {x,y,z} or "" if none

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.LastDeathDimension` {#Player.LastDeathDimension}

```go
func (p Player) LastDeathDimension() (string, error)
```

LastDeathDimension reads `PIER_PSTR_LAST_DEATH_DIMENSION`: dimension id as string

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.NetworkStatus` {#Player.NetworkStatus}

```go
func (p Player) NetworkStatus() (string, error)
```

NetworkStatus reads `PIER_PSTR_NETWORK_STATUS`: SNBT {ping,`avg_ping`,`packet_loss`,`max_ping`}

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.PlatformOnlineId` {#Player.PlatformOnlineId}

```go
func (p Player) PlatformOnlineId() (string, error)
```

PlatformOnlineId reads `PIER_PSTR_PLATFORM_ONLINE_ID`: `Player::getPlatformOnlineId`

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.RespawnPos` {#Player.RespawnPos}

```go
func (p Player) RespawnPos() (string, error)
```

RespawnPos reads `PIER_PSTR_RESPAWN_POS`: Expected respawn location as SNBT {x,y,z,dim}. Players without a personal respawn position use the world spawn. See `PIER_PPROP_HAS_RESPAWN_POSITION`.

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.SelectedItem` {#Player.SelectedItem}

```go
func (p Player) SelectedItem() (string, error)
```

SelectedItem reads `PIER_PSTR_SELECTED_ITEM`: `Player::getSelectedItem` as item SNBT

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.DeviceModel` {#Player.DeviceModel}

```go
func (p Player) DeviceModel() (string, error)
```

DeviceModel reads `PIER_PSTR_DEVICE_MODEL`: `ConnectionRequest::getDeviceModel`; fails for a player with no connection request

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.PersonalSpawn` {#Player.PersonalSpawn}

```go
func (p Player) PersonalSpawn() (string, error)
```

PersonalSpawn reads `PIER_PSTR_PERSONAL_SPAWN`: raw player spawn point, empty if absent; not the world fallback

- Return type: `(string, error)`
- Slots: [`player_get_str`](../cpp/player.md#player_get_str)

### `Player.SetAbility` {#Player.SetAbility}

```go
func (p Player) SetAbility(ability int32, value float64) error
```

SetAbility calls the `player_set_ability` slot.

- Parameters:
    - ability : `int32`
    - value : `float64`
- Return type: `error`
- Slots: [`player_set_ability`](../cpp/player.md#player_set_ability)

### `Player.CanUseAbilityAction` {#Player.CanUseAbilityAction}

```go
func (p Player) CanUseAbilityAction(ability int32) (string, error)
```

CanUseAbilityAction calls the `player_can_use_ability` slot.

- Parameters:
    - ability : `int32`
- Return type: `(string, error)`
- Slots: [`player_can_use_ability`](../cpp/player.md#player_can_use_ability)

### `Player.SetSelectedSlot` {#Player.SetSelectedSlot}

```go
func (p Player) SetSelectedSlot(slot int32) error
```

SetSelectedSlot calls the `player_set_selected_slot` slot.

- Parameters:
    - slot : `int32`
- Return type: `error`
- Slots: [`player_set_selected_slot`](../cpp/player.md#player_set_selected_slot)

### `Player.SwapInventorySlots` {#Player.SwapInventorySlots}

```go
func (p Player) SwapInventorySlots(from int32, to int32) error
```

SwapInventorySlots calls the `player_swap_inventory_slots` slot.

- Parameters:
    - from : `int32`
    - to : `int32`
- Return type: `error`
- Slots: [`player_swap_inventory_slots`](../cpp/player.md#player_swap_inventory_slots)

### `Player.RequestInventorySwap` {#Player.RequestInventorySwap}

```go
func (p Player) RequestInventorySwap(from int32, to int32) error
```

RequestInventorySwap calls the `player_request_inventory_swap` slot.

- Parameters:
    - from : `int32`
    - to : `int32`
- Return type: `error`
- Slots: [`player_request_inventory_swap`](../cpp/player.md#player_request_inventory_swap)

### `Player.GiveItem` {#Player.GiveItem}

```go
func (p Player) GiveItem(itemSnbt string) error
```

GiveItem calls the `player_give_item` slot.

- Parameters:
    - itemSnbt : `string`
- Return type: `error`
- Slots: [`player_give_item`](../cpp/player.md#player_give_item)

### `Player.SetSpawnPoint` {#Player.SetSpawnPoint}

```go
func (p Player) SetSpawnPoint(dim int32, x int32, y int32, z int32) error
```

SetSpawnPoint calls the `player_set_spawn_point` slot.

- Parameters:
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- Return type: `error`
- Slots: [`player_set_spawn_point`](../cpp/player.md#player_set_spawn_point)

### `Player.ClearSpawnPoint` {#Player.ClearSpawnPoint}

```go
func (p Player) ClearSpawnPoint() error
```

ClearSpawnPoint calls the `player_clear_spawn_point` slot.

- Return type: `error`
- Slots: [`player_clear_spawn_point`](../cpp/player.md#player_clear_spawn_point)

### `Player.SetPersonalSpawn` {#Player.SetPersonalSpawn}

```go
func (p Player) SetPersonalSpawn(spawnSnbt string) error
```

SetPersonalSpawn calls the `player_set_personal_spawn` slot.

- Parameters:
    - spawnSnbt : `string`
- Return type: `error`
- Slots: [`player_set_personal_spawn`](../cpp/player.md#player_set_personal_spawn)

### `Player.InventoryQuiescent` {#Player.InventoryQuiescent}

```go
func (p Player) InventoryQuiescent() (bool, error)
```

InventoryQuiescent calls the `player_inventory_quiescent` slot.

- Return type: `(bool, error)`
- Slots: [`player_inventory_quiescent`](../cpp/player.md#player_inventory_quiescent)

### `Player.CheckpointStable` {#Player.CheckpointStable}

```go
func (p Player) CheckpointStable() (bool, error)
```

CheckpointStable calls the `player_checkpoint_stable` slot.

- Return type: `(bool, error)`
- Slots: [`player_checkpoint_stable`](../cpp/player.md#player_checkpoint_stable)

### `Player.CheckpointReady` {#Player.CheckpointReady}

```go
func (p Player) CheckpointReady() (bool, error)
```

CheckpointReady calls the `player_checkpoint_ready` slot.

- Return type: `(bool, error)`
- Slots: [`player_checkpoint_ready`](../cpp/player.md#player_checkpoint_ready)

### `Player.Checkpoint` {#Player.Checkpoint}

```go
func (p Player) Checkpoint(tag string) error
```

Checkpoint calls the `player_checkpoint` slot.

- Parameters:
    - tag : `string`
- Return type: `error`
- Slots: [`player_checkpoint`](../cpp/player.md#player_checkpoint)

### `Player.ClearTitle` {#Player.ClearTitle}

```go
func (p Player) ClearTitle() error
```

ClearTitle calls the `player_clear_title` slot.

- Return type: `error`
- Slots: [`player_clear_title`](../cpp/player.md#player_clear_title)

### `Player.SetTitle` {#Player.SetTitle}

```go
func (p Player) SetTitle(text string, slot int32) error
```

SetTitle calls the `player_set_title` slot.

- Parameters:
    - text : `string`
    - slot : `int32`
- Return type: `error`
- Slots: [`player_set_title`](../cpp/player.md#player_set_title)

### `Player.AddExperience` {#Player.AddExperience}

```go
func (p Player) AddExperience(xp int32) error
```

AddExperience calls the `player_add_experience` slot.

- Parameters:
    - xp : `int32`
- Return type: `error`
- Slots: [`player_add_experience`](../cpp/player.md#player_add_experience)

### `Player.AddLevels` {#Player.AddLevels}

```go
func (p Player) AddLevels(levels int32) error
```

AddLevels calls the `player_add_levels` slot.

- Parameters:
    - levels : `int32`
- Return type: `error`
- Slots: [`player_add_levels`](../cpp/player.md#player_add_levels)

### `Player.StartRiding` {#Player.StartRiding}

```go
func (p Player) StartRiding(vehicle ActorID) error
```

StartRiding calls the `player_start_riding` slot.

- Parameters:
    - vehicle : `ActorID`
- Return type: `error`
- Slots: [`player_start_riding`](../cpp/player.md#player_start_riding)

### `Player.StopRiding` {#Player.StopRiding}

```go
func (p Player) StopRiding() error
```

StopRiding calls the `player_stop_riding` slot.

- Return type: `error`
- Slots: [`player_stop_riding`](../cpp/player.md#player_stop_riding)

### `Player.Attack` {#Player.Attack}

```go
func (p Player) Attack(target ActorID) error
```

Attack calls the `player_attack` slot.

- Parameters:
    - target : `ActorID`
- Return type: `error`
- Slots: [`player_attack`](../cpp/player.md#player_attack)

### `Player.Drop` {#Player.Drop}

```go
func (p Player) Drop(itemSnbt string, randomly bool) error
```

Drop calls the `player_drop` slot.

- Parameters:
    - itemSnbt : `string`
    - randomly : `bool`
- Return type: `error`
- Slots: [`player_drop`](../cpp/player.md#player_drop)

### `Player.Interact` {#Player.Interact}

```go
func (p Player) Interact(target ActorID) error
```

Interact calls the `player_interact` slot.

- Parameters:
    - target : `ActorID`
- Return type: `error`
- Slots: [`player_interact`](../cpp/player.md#player_interact)

### `Player.StartUsingItem` {#Player.StartUsingItem}

```go
func (p Player) StartUsingItem(itemSnbt string, duration int32) error
```

StartUsingItem calls the `player_start_using_item` slot.

- Parameters:
    - itemSnbt : `string`
    - duration : `int32`
- Return type: `error`
- Slots: [`player_start_using_item`](../cpp/player.md#player_start_using_item)

### `Player.StopUsingItem` {#Player.StopUsingItem}

```go
func (p Player) StopUsingItem() error
```

StopUsingItem calls the `player_stop_using_item` slot.

- Return type: `error`
- Slots: [`player_stop_using_item`](../cpp/player.md#player_stop_using_item)

### `Player.SetChunkRadius` {#Player.SetChunkRadius}

```go
func (p Player) SetChunkRadius(radius int32) error
```

SetChunkRadius calls the `player_set_chunk_radius` slot.

- Parameters:
    - radius : `int32`
- Return type: `error`
- Slots: [`player_set_chunk_radius`](../cpp/player.md#player_set_chunk_radius)

### `Player.SetEnchantmentSeed` {#Player.SetEnchantmentSeed}

```go
func (p Player) SetEnchantmentSeed(seed int32) error
```

SetEnchantmentSeed calls the `player_set_enchantment_seed` slot.

- Parameters:
    - seed : `int32`
- Return type: `error`
- Slots: [`player_set_enchantment_seed`](../cpp/player.md#player_set_enchantment_seed)

### `Player.RegisterTrackedBoss` {#Player.RegisterTrackedBoss}

```go
func (p Player) RegisterTrackedBoss(boss ActorID) error
```

RegisterTrackedBoss calls the `player_register_tracked_boss` slot.

- Parameters:
    - boss : `ActorID`
- Return type: `error`
- Slots: [`player_register_tracked_boss`](../cpp/player.md#player_register_tracked_boss)

### `Player.UnregisterTrackedBoss` {#Player.UnregisterTrackedBoss}

```go
func (p Player) UnregisterTrackedBoss(boss ActorID) error
```

UnregisterTrackedBoss calls the `player_unregister_tracked_boss` slot.

- Parameters:
    - boss : `ActorID`
- Return type: `error`
- Slots: [`player_unregister_tracked_boss`](../cpp/player.md#player_unregister_tracked_boss)

### `Player.PlayEmote` {#Player.PlayEmote}

```go
func (p Player) PlayEmote(pieceId string) error
```

PlayEmote calls the `player_play_emote` slot.

- Parameters:
    - pieceId : `string`
- Return type: `error`
- Slots: [`player_play_emote`](../cpp/player.md#player_play_emote)

### `Player.ResendAllChunks` {#Player.ResendAllChunks}

```go
func (p Player) ResendAllChunks() error
```

ResendAllChunks calls the `player_resend_all_chunks` slot.

- Return type: `error`
- Slots: [`player_resend_all_chunks`](../cpp/player.md#player_resend_all_chunks)

### `Player.OpenInventory` {#Player.OpenInventory}

```go
func (p Player) OpenInventory() error
```

OpenInventory calls the `player_open_inventory` slot.

- Return type: `error`
- Slots: [`player_open_inventory`](../cpp/player.md#player_open_inventory)

### `Player.SidebarSet` {#Player.SidebarSet}

```go
func (p Player) SidebarSet(spec string) error
```

SidebarSet calls the `player_sidebar_set` slot.

- Parameters:
    - spec : `string`
- Return type: `error`
- Slots: [`player_sidebar_set`](../cpp/player.md#player_sidebar_set)

### `Player.SidebarClear` {#Player.SidebarClear}

```go
func (p Player) SidebarClear(objective string) error
```

SidebarClear calls the `player_sidebar_clear` slot.

- Parameters:
    - objective : `string`
- Return type: `error`
- Slots: [`player_sidebar_clear`](../cpp/player.md#player_sidebar_clear)

### `Player.StopSleeping` {#Player.StopSleeping}

```go
func (p Player) StopSleeping(forceful bool) error
```

StopSleeping calls the `player_stop_sleeping` slot.

- Parameters:
    - forceful : `bool`
- Return type: `error`
- Slots: [`player_stop_sleeping`](../cpp/player.md#player_stop_sleeping)

### `Player.CauseExhaustion` {#Player.CauseExhaustion}

```go
func (p Player) CauseExhaustion(amount float64) error
```

CauseExhaustion calls the `player_cause_exhaustion` slot.

- Parameters:
    - amount : `float64`
- Return type: `error`
- Slots: [`player_cause_exhaustion`](../cpp/player.md#player_cause_exhaustion)

### `Player.SyncAbilities` {#Player.SyncAbilities}

```go
func (p Player) SyncAbilities() error
```

SyncAbilities calls the `player_sync_abilities` slot.

- Return type: `error`
- Slots: [`player_sync_abilities`](../cpp/player.md#player_sync_abilities)

### `Player.Eat` {#Player.Eat}

```go
func (p Player) Eat(itemSnbt string) error
```

Eat calls the `player_eat` slot.

- Parameters:
    - itemSnbt : `string`
- Return type: `error`
- Slots: [`player_eat`](../cpp/player.md#player_eat)

### `Player.SetPermissionLevel` {#Player.SetPermissionLevel}

```go
func (p Player) SetPermissionLevel(level int32) error
```

SetPermissionLevel calls the `player_set_permission_level` slot.

- Parameters:
    - level : `int32`
- Return type: `error`
- Slots: [`player_set_permission_level`](../cpp/player.md#player_set_permission_level)

### `Player.StartCooldown` {#Player.StartCooldown}

```go
func (p Player) StartCooldown(itemName string, ticks int32) error
```

StartCooldown calls the `player_start_cooldown` slot.

- Parameters:
    - itemName : `string`
    - ticks : `int32`
- Return type: `error`
- Slots: [`player_start_cooldown`](../cpp/player.md#player_start_cooldown)

## `PlayerInfo` {#PlayerInfo}

```go
type PlayerInfo struct {
    Name, Xuid, Uuid string
    Dim              int32
    HasDim           bool
    X, Y, Z          float64
    HasPos           bool
}
```

PlayerInfo is one online player as ListPlayers reports it. Dim and the position are read only when present, and HasDim and HasPos say whether they were.

## `NetworkStatus` {#NetworkStatus}

```go
type NetworkStatus struct {
    Ping, AvgPing, MaxPing, PacketLoss int32
}
```

NetworkStatus is the network status of a player. A value the host could not measure is -1.

## `SelKind` {#SelKind}

```go
type SelKind int32
```

SelKind says how a PlayerSel names its player.

| Name | Value | Description |
|---|---|---|
| <span id="SelName"></span>`SelName` | `0` |  |
| <span id="SelXuid"></span>`SelXuid` | `1` |  |
| <span id="SelUuid"></span>`SelUuid` | `2` |  |

## `PlayerSel` {#PlayerSel}

```go
type PlayerSel struct {
    Kind  SelKind
    Value string
}
```

PlayerSel names one player by name, xuid or uuid.

## `PlayerPos` {#PlayerPos}

```go
type PlayerPos struct {
    X, Y, Z   float64
    Dimension int32
    Found     bool
}
```

PlayerPos is where a player is; Found is false when nobody matched.

## `PProp*` {#PProp}

| Name | Value | Description |
|---|---|---|
| <span id="PPropGameType"></span>`PPropGameType` | `0` | PPropGameType is `PIER_PPROP_GAME_TYPE`: (G) `Player::getPlayerGameType`; write via `player_set_gamemode` |
| <span id="PPropLevel"></span>`PPropLevel` | `1` | PPropLevel is `PIER_PPROP_LEVEL`: (S) attribute `Player::LEVEL()` |
| <span id="PPropExperience"></span>`PPropExperience` | `2` | PPropExperience is `PIER_PPROP_EXPERIENCE`: (S) attribute `Player::EXPERIENCE()` (progress 0..1) |
| <span id="PPropHunger"></span>`PPropHunger` | `3` | PPropHunger is `PIER_PPROP_HUNGER`: (S) attribute `Player::HUNGER()` |
| <span id="PPropSaturation"></span>`PPropSaturation` | `4` | PPropSaturation is `PIER_PPROP_SATURATION`: (S) attribute `Player::SATURATION()` |
| <span id="PPropExhaustion"></span>`PPropExhaustion` | `5` | PPropExhaustion is `PIER_PPROP_EXHAUSTION`: (S) attribute `Player::EXHAUSTION()` |
| <span id="PPropXpNeededNextLevel"></span>`PPropXpNeededNextLevel` | `6` | PPropXpNeededNextLevel is `PIER_PPROP_XP_NEEDED_NEXT_LEVEL`: (G) `Player::getXpNeededForNextLevel` |
| <span id="PPropLuck"></span>`PPropLuck` | `7` | PPropLuck is `PIER_PPROP_LUCK`: (G) `Player::getLuck` |
| <span id="PPropSelectedSlot"></span>`PPropSelectedSlot` | `8` | PPropSelectedSlot is `PIER_PPROP_SELECTED_SLOT`: (G) `Player::getSelectedItemSlot`; set via `player_set_selected_slot` |
| <span id="PPropIsOperator"></span>`PPropIsOperator` | `9` | PPropIsOperator is `PIER_PPROP_IS_OPERATOR`: (G) `Player::isOperator` |
| <span id="PPropCanUseOperatorBlocks"></span>`PPropCanUseOperatorBlocks` | `10` | PPropCanUseOperatorBlocks is `PIER_PPROP_CAN_USE_OPERATOR_BLOCKS`: (G) `Player::canUseOperatorBlocks` |
| <span id="PPropIsFlying"></span>`PPropIsFlying` | `11` | PPropIsFlying is `PIER_PPROP_IS_FLYING`: (G) `Player::isFlying` |
| <span id="PPropCanJump"></span>`PPropCanJump` | `12` | PPropCanJump is `PIER_PPROP_CAN_JUMP`: (G) `Player::canJump` |
| <span id="PPropIsEmoting"></span>`PPropIsEmoting` | `13` | PPropIsEmoting is `PIER_PPROP_IS_EMOTING`: (G) `Player::isEmoting` |
| <span id="PPropIsInRaid"></span>`PPropIsInRaid` | `14` | PPropIsInRaid is `PIER_PPROP_IS_IN_RAID`: (G) Player feet inside the bounds of an ongoing raid |
| <span id="PPropIsHurt"></span>`PPropIsHurt` | `15` | PPropIsHurt is `PIER_PPROP_IS_HURT`: (G) `Player::isHurt` |
| <span id="PPropIsScoping"></span>`PPropIsScoping` | `16` | PPropIsScoping is `PIER_PPROP_IS_SCOPING`: (G) `Player::isScoping` |
| <span id="PPropCanSleep"></span>`PPropCanSleep` | `17` | PPropCanSleep is `PIER_PPROP_CAN_SLEEP`: (G) `Player::canSleep` |
| <span id="PPropHasRespawnPosition"></span>`PPropHasRespawnPosition` | `18` | PPropHasRespawnPosition is `PIER_PPROP_HAS_RESPAWN_POSITION`: (G) `Player::hasRespawnPosition` |
| <span id="PPropClientSubId"></span>`PPropClientSubId` | `19` | PPropClientSubId is `PIER_PPROP_CLIENT_SUB_ID`: (G) `Player::getClientSubId` |
| <span id="PPropCanUseAbility"></span>`PPropCanUseAbility` | `20` | PPropCanUseAbility is `PIER_PPROP_CAN_USE_ABILITY`: (G) `Player::canUseAbility` needs an ability index: use `player_can_use_ability` |
| <span id="PPropDirection"></span>`PPropDirection` | `21` | PPropDirection is `PIER_PPROP_DIRECTION`: (G) `Player::getDirection` (0=S,1=W,2=N,3=E) |
| <span id="PPropChunkRadius"></span>`PPropChunkRadius` | `22` | PPropChunkRadius is `PIER_PPROP_CHUNK_RADIUS`: (G) `Player::getChunkRadius` |
| <span id="PPropNetworkRtt"></span>`PPropNetworkRtt` | `23` | PPropNetworkRtt is `PIER_PPROP_NETWORK_RTT`: (G) getNetworkStatus().mPing (ms) |
| <span id="PPropPlatform"></span>`PPropPlatform` | `24` | PPropPlatform is `PIER_PPROP_PLATFORM`: (G) `Player::getPlatform` |
| <span id="PPropEnchantmentSeed"></span>`PPropEnchantmentSeed` | `25` | PPropEnchantmentSeed is `PIER_PPROP_ENCHANTMENT_SEED`: (G) `Player::getEnchantmentSeed` |
| <span id="PPropIsUsingItem"></span>`PPropIsUsingItem` | `26` | PPropIsUsingItem is `PIER_PPROP_IS_USING_ITEM`: (G) `Player::isUsingItem` |
| <span id="PPropIsBlocking"></span>`PPropIsBlocking` | `27` | PPropIsBlocking is `PIER_PPROP_IS_BLOCKING`: (G) `Player::isBlocking` |
| <span id="PPropIsGliding"></span>`PPropIsGliding` | `28` | PPropIsGliding is `PIER_PPROP_IS_GLIDING`: (G) `Player::isGliding` |
| <span id="PPropIsSwimming"></span>`PPropIsSwimming` | `29` | PPropIsSwimming is `PIER_PPROP_IS_SWIMMING`: (G) `Player::isSwimming` |
| <span id="PPropPermissionLevel"></span>`PPropPermissionLevel` | `30` | PPropPermissionLevel is `PIER_PPROP_PERMISSION_LEVEL`: (G) `Player::getPlayerPermissionLevel` |
| <span id="PPropScore"></span>`PPropScore` | `31` | PPropScore is `PIER_PPROP_SCORE`: (G) `Player::getScore` |
| <span id="PPropFallDistance"></span>`PPropFallDistance` | `32` | PPropFallDistance is `PIER_PPROP_FALL_DISTANCE`: (G) `Actor::getFallDistance` |
| <span id="PPropIsDead"></span>`PPropIsDead` | `33` | PPropIsDead is `PIER_PPROP_IS_DEAD`: (G) `Actor::isDead` |
| <span id="PPropHasDiedBefore"></span>`PPropHasDiedBefore` | `34` | PPropHasDiedBefore is `PIER_PPROP_HAS_DIED_BEFORE`: (G) `Player::hasDiedBefore` |
| <span id="PPropDimension"></span>`PPropDimension` | `35` | PPropDimension is `PIER_PPROP_DIMENSION`: (G) `Actor::getDimensionId` |
| <span id="PPropIsInitialized"></span>`PPropIsInitialized` | `36` | PPropIsInitialized is `PIER_PPROP_IS_INITIALIZED`: (G) `Player::isPlayerInitialized`; 1 for a simulated player |
| <span id="PPropIsSleeping"></span>`PPropIsSleeping` | `37` | PPropIsSleeping is `PIER_PPROP_IS_SLEEPING`: (G) `Player::isSleeping` |
| <span id="PPropIsSimulated"></span>`PPropIsSimulated` | `38` | PPropIsSimulated is `PIER_PPROP_IS_SIMULATED`: (G) `Actor::isSimulatedPlayer` |
| <span id="PPropItemUseDuration"></span>`PPropItemUseDuration` | `39` | PPropItemUseDuration is `PIER_PPROP_ITEM_USE_DURATION`: (G) `Player::getItemUseDuration`, in ticks |
| <span id="PPropXpEarnedAtLevel"></span>`PPropXpEarnedAtLevel` | `40` | PPropXpEarnedAtLevel is `PIER_PPROP_XP_EARNED_AT_LEVEL`: (G) `Player::getXpEarnedAtCurrentLevel` |
| <span id="PPropCanFly"></span>`PPropCanFly` | `41` | PPropCanFly is `PIER_PPROP_CAN_FLY`: (G) `Actor::canFly` |
| <span id="PPropInputLocks"></span>`PPropInputLocks` | `42` | PPropInputLocks is `PIER_PPROP_INPUT_LOCKS`: (G) the PIER\_INPUT\_\* categories the server has locked, bit n for category n; write via `player_set_input_lock` |

## `PStr*` {#PStr}

| Name | Value | Description |
|---|---|---|
| <span id="PStrRealName"></span>`PStrRealName` | `0` | PStrRealName is `PIER_PSTR_REAL_NAME`: `Player::getRealName` |
| <span id="PStrUuid"></span>`PStrUuid` | `1` | PStrUuid is `PIER_PSTR_UUID`: `Player::getUuid()`.asString() |
| <span id="PStrXuid"></span>`PStrXuid` | `2` | PStrXuid is `PIER_PSTR_XUID`: `Player::getXuid` |
| <span id="PStrIpAndPort"></span>`PStrIpAndPort` | `3` | PStrIpAndPort is `PIER_PSTR_IP_AND_PORT`: `Player::getIPAndPort` |
| <span id="PStrLocaleCode"></span>`PStrLocaleCode` | `4` | PStrLocaleCode is `PIER_PSTR_LOCALE_CODE`: `Player::getLocaleCode` |
| <span id="PStrNameTag"></span>`PStrNameTag` | `5` | PStrNameTag is `PIER_PSTR_NAME_TAG`: `Actor::getNameTag` (display name) |
| <span id="PStrLastDeathPos"></span>`PStrLastDeathPos` | `6` | PStrLastDeathPos is `PIER_PSTR_LAST_DEATH_POS`: SNBT {x,y,z} or "" if none |
| <span id="PStrLastDeathDimension"></span>`PStrLastDeathDimension` | `7` | PStrLastDeathDimension is `PIER_PSTR_LAST_DEATH_DIMENSION`: dimension id as string |
| <span id="PStrNetworkStatus"></span>`PStrNetworkStatus` | `8` | PStrNetworkStatus is `PIER_PSTR_NETWORK_STATUS`: SNBT {ping,`avg_ping`,`packet_loss`,`max_ping`} |
| <span id="PStrPlatformOnlineId"></span>`PStrPlatformOnlineId` | `9` | PStrPlatformOnlineId is `PIER_PSTR_PLATFORM_ONLINE_ID`: `Player::getPlatformOnlineId` |
| <span id="PStrRespawnPos"></span>`PStrRespawnPos` | `10` | PStrRespawnPos is `PIER_PSTR_RESPAWN_POS`: Expected respawn location as SNBT {x,y,z,dim}. Players without a personal respawn position use the world spawn. See `PIER_PPROP_HAS_RESPAWN_POSITION`. |
| <span id="PStrSelectedItem"></span>`PStrSelectedItem` | `11` | PStrSelectedItem is `PIER_PSTR_SELECTED_ITEM`: `Player::getSelectedItem` as item SNBT |
| <span id="PStrDeviceModel"></span>`PStrDeviceModel` | `12` | PStrDeviceModel is `PIER_PSTR_DEVICE_MODEL`: `ConnectionRequest::getDeviceModel`; fails for a player with no connection request |
| <span id="PStrPersonalSpawn"></span>`PStrPersonalSpawn` | `13` | PStrPersonalSpawn is `PIER_PSTR_PERSONAL_SPAWN`: raw player spawn point, empty if absent; not the world fallback |
