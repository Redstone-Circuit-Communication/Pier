# Go：玩家

## 函数 {#functions}

### `PlayerByName` {#PlayerByName}

```go
func PlayerByName(name string) Player
```

这个名字的玩家。关于权限、金钱或归属的判断要用 `PlayerByXuid`：名字会换主人。

- 参数：
    - name : `string`
- 返回值类型：`Player`

### `PlayerByXuid` {#PlayerByXuid}

```go
func PlayerByXuid(xuid string) Player
```

这个 xuid 的玩家。

- 参数：
    - xuid : `string`
- 返回值类型：`Player`

### `PlayerByUuid` {#PlayerByUuid}

```go
func PlayerByUuid(uuid string) Player
```

这个 uuid 的玩家。

- 参数：
    - uuid : `string`
- 返回值类型：`Player`

### `Broadcast` {#Broadcast}

```go
func Broadcast(msg string) error
```

给每个在线玩家发送一条消息。

- 参数：
    - msg : `string`
- 返回值类型：`error`
- 对应槽位：[`broadcast_message`](../cpp/player.md#broadcast_message)

### `ListPlayers` {#ListPlayers}

```go
func ListPlayers() ([]PlayerInfo, error)
```

列出在线玩家。解析不了的条目会被跳过，并记一条警告，所以一条坏数据不会让「谁在线」变得答不上来。

- 返回值类型：`([]PlayerInfo, error)`
- 对应槽位：[`list_players`](../cpp/player.md#list_players)、[`log`](../cpp/core.md#log)

### `PositionOf` {#PositionOf}

```go
func PositionOf(name string) (PlayerPos, error)
```

PositionOf 按名字查找一名已连接玩家的脚下位置和所在维度。

- 参数：
    - name : `string`
- 返回值类型：`(PlayerPos, error)`
- 对应槽位：[`get_player_position`](../cpp/player.md#get_player_position)

### `ByName` {#ByName}

```go
func ByName(name string) PlayerSel
```

按名字选择一名玩家。

- 参数：
    - name : `string`
- 返回值类型：`PlayerSel`

### `ByXuid` {#ByXuid}

```go
func ByXuid(xuid string) PlayerSel
```

按 xuid 选择一名玩家。

- 参数：
    - xuid : `string`
- 返回值类型：`PlayerSel`

### `ByUuid` {#ByUuid}

```go
func ByUuid(uuid string) PlayerSel
```

按 uuid 选择一名玩家。

- 参数：
    - uuid : `string`
- 返回值类型：`PlayerSel`

## `Player` {#Player}

```go
type Player struct {
    Sel PlayerSel
}
```

一名玩家，由选择器指定。它的大部分方法由 abi.h 的常量表生成，每个属性和动作一个；其余是手写的方法。

### `Player.ExecuteCommand` {#Player.ExecuteCommand}

```go
func (p Player) ExecuteCommand(cmd string) ([]CommandOutput, error)
```

以这个玩家的身份运行 `cmd`，用他自己的权限等级，返回它输出的内容。只能在服务器线程调用。返回错误表示玩家不在线、世界还没就绪，或者宿主不能运行命令。开头的一个斜杠会被接受并去掉。

- 参数：
    - cmd : `string`
- 返回值类型：`([]CommandOutput, error)`
- 对应槽位：[`player_execute_command`](../cpp/player.md#player_execute_command)

### `Player.Resolve` {#Player.Resolve}

```go
func (p Player) Resolve() (Entity, error)
```

这名玩家对应的实体。返回错误表示没有人和选择器对得上。

- 返回值类型：`(Entity, error)`
- 对应槽位：[`player_resolve`](../cpp/player.md#player_resolve)

### `Player.IsOnline` {#Player.IsOnline}

```go
func (p Player) IsOnline() bool
```

判断选择器是否匹配一名在线玩家。

- 返回值类型：`bool`
- 对应槽位：[`player_resolve`](../cpp/player.md#player_resolve)

### `Player.SendMessage` {#Player.SendMessage}

```go
func (p Player) SendMessage(msg string) error
```

给这名玩家发送一行聊天消息。

- 参数：
    - msg : `string`
- 返回值类型：`error`
- 对应槽位：[`player_send_message`](../cpp/player.md#player_send_message)

### `Player.SendMessageTyped` {#Player.SendMessageTyped}

```go
func (p Player) SendMessageTyped(msg string, kind int32) error
```

给这名玩家发送一条指定 `TextPacket` 类型的消息。

- 参数：
    - msg : `string`
    - kind : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_send_message_typed`](../cpp/player.md#player_send_message_typed)

### `Player.SendTitle` {#Player.SendTitle}

```go
func (p Player) SendTitle(slot int32, text string, fadeIn, stay, fadeOut int32) error
```

显示一个标题：`slot` 为 0 是主标题，1 是副标题，2 是动作栏；时间的单位是刻。

- 参数：
    - slot : `int32`
    - text : `string`
    - fadeIn : `int32`
    - stay : `int32`
    - fadeOut : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_send_title`](../cpp/player.md#player_send_title)

### `Player.Disconnect` {#Player.Disconnect}

```go
func (p Player) Disconnect(reason string) error
```

带着原因把这名玩家从服务器上移除。

- 参数：
    - reason : `string`
- 返回值类型：`error`
- 对应槽位：[`player_disconnect`](../cpp/player.md#player_disconnect)

### `Player.SetGameType` {#Player.SetGameType}

```go
func (p Player) SetGameType(mode int32) error
```

设置这名玩家的游戏模式，也就是 `GameType` 读到的那个值。

- 参数：
    - mode : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_set_gamemode`](../cpp/player.md#player_set_gamemode)

### `Player.Teleport` {#Player.Teleport}

```go
func (p Player) Teleport(dim int32, x, y, z float64) error
```

把这名玩家移到任何已注册维度里的一个位置。

- 参数：
    - dim : `int32`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`error`
- 对应槽位：[`player_teleport`](../cpp/player.md#player_teleport)

### `Player.CarriedItem` {#Player.CarriedItem}

```go
func (p Player) CarriedItem() (Item, error)
```

这名玩家手里拿着的物品。

- 返回值类型：`(Item, error)`
- 对应槽位：[`player_get_carried_item`](../cpp/player.md#player_get_carried_item)

### `Player.InventoryItem` {#Player.InventoryItem}

```go
func (p Player) InventoryItem(slot int32) (Item, error)
```

物品栏某一格里的物品。

- 参数：
    - slot : `int32`
- 返回值类型：`(Item, error)`
- 对应槽位：[`player_get_item`](../cpp/player.md#player_get_item)

### `Player.SetInventoryItem` {#Player.SetInventoryItem}

```go
func (p Player) SetInventoryItem(slot int32, item Item) error
```

把一个物品放进物品栏的某一格。

- 参数：
    - slot : `int32`
    - item : `Item`
- 返回值类型：`error`
- 对应槽位：[`player_set_item`](../cpp/player.md#player_set_item)

### `Player.ConnID` {#Player.ConnID}

```go
func (p Player) ConnID() (uint64, error)
```

这名玩家的网络连接 id。

- 返回值类型：`(uint64, error)`
- 对应槽位：[`player_conn_id`](../cpp/player.md#player_conn_id)

### `Player.Inventory` {#Player.Inventory}

```go
func (p Player) Inventory() Container
```

把这名玩家的物品栏当作容器。

- 返回值类型：`Container`

### `Player.EnderChest` {#Player.EnderChest}

```go
func (p Player) EnderChest() Container
```

把这名玩家的末影箱当作容器。

- 返回值类型：`Container`

### `Player.Armor` {#Player.Armor}

```go
func (p Player) Armor() Container
```

把这名玩家的盔甲栏当作容器。

- 返回值类型：`Container`

### `Player.Offhand` {#Player.Offhand}

```go
func (p Player) Offhand() Container
```

把这名玩家的副手栏当作容器。

- 返回值类型：`Container`

### `Player.Position` {#Player.Position}

```go
func (p Player) Position() (PlayerPos, error)
```

Position 是玩家脚下的位置和所在维度。

- 返回值类型：`(PlayerPos, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)、[`get_player_position`](../cpp/player.md#get_player_position)

### `Player.Cooldown` {#Player.Cooldown}

```go
func (p Player) Cooldown(itemName string) (int32, error)
```

Cooldown 是物品还剩多少 tick 的冷却，不在冷却中时为 -1。

- 参数：
    - itemName : `string`
- 返回值类型：`(int32, error)`
- 对应槽位：[`player_get_cooldown`](../cpp/player.md#player_get_cooldown)

### `Player.SetCooldown` {#Player.SetCooldown}

```go
func (p Player) SetCooldown(itemName string, ticks int32) error
```

SetCooldown 让这名玩家的这个物品进入冷却。

- 参数：
    - itemName : `string`
    - ticks : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_start_cooldown`](../cpp/player.md#player_start_cooldown)

### `Player.Equipment` {#Player.Equipment}

```go
func (p Player) Equipment() ([]SlotItem, error)
```

Equipment 列出玩家的装备，按引擎的槽位编号每个槽位一项。

- 返回值类型：`([]SlotItem, error)`
- 对应槽位：[`player_get_equipment`](../cpp/player.md#player_get_equipment)

### `Player.NetworkDetail` {#Player.NetworkDetail}

```go
func (p Player) NetworkDetail() (NetworkStatus, error)
```

NetworkDetail 读取玩家的网络状态。

- 返回值类型：`(NetworkStatus, error)`
- 对应槽位：[`player_get_network_status`](../cpp/player.md#player_get_network_status)

### `Player.SendPacket` {#Player.SendPacket}

```go
func (p Player) SendPacket(packetID int32, body []byte) error
```

SendPacket 把一个原始数据包推到这名玩家的连接上：id 和包体，不含包头。

- 参数：
    - packetID : `int32`
    - body : `[]byte`
- 返回值类型：`error`
- 对应槽位：[`send_packet`](../cpp/packet.md#send_packet)

### `Player.ShowParticle` {#Player.ShowParticle}

```go
func (p Player) ShowParticle(dim int32, effect string, x, y, z float64) error
```

ShowParticle 生成一个只有这名玩家能看到的粒子。

- 参数：
    - dim : `int32`
    - effect : `string`
    - x : `float64`
    - y : `float64`
    - z : `float64`
- 返回值类型：`error`
- 对应槽位：[`spawn_particle_for`](../cpp/world.md#spawn_particle_for)

### `Player.GameType` {#Player.GameType}

```go
func (p Player) GameType() (float64, error)
```

读取 `PIER_PPROP_GAME_TYPE`：(G) `Player::getPlayerGameType`；写入用 `player_set_gamemode`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Level` {#Player.Level}

```go
func (p Player) Level() (float64, error)
```

读取 `PIER_PPROP_LEVEL`：(S) 属性 `Player::LEVEL()`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SetLevel` {#Player.SetLevel}

```go
func (p Player) SetLevel(v float64) error
```

写入 `PIER_PPROP_LEVEL`：(S) 属性 `Player::LEVEL()`

- 参数：
    - v : `float64`
- 返回值类型：`error`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Player.Experience` {#Player.Experience}

```go
func (p Player) Experience() (float64, error)
```

读取 `PIER_PPROP_EXPERIENCE`：(S) 属性 `Player::EXPERIENCE()`（经验条进度，0 到 1）

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SetExperience` {#Player.SetExperience}

```go
func (p Player) SetExperience(v float64) error
```

写入 `PIER_PPROP_EXPERIENCE`：(S) 属性 `Player::EXPERIENCE()`（经验条进度，0 到 1）

- 参数：
    - v : `float64`
- 返回值类型：`error`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Player.Hunger` {#Player.Hunger}

```go
func (p Player) Hunger() (float64, error)
```

读取 `PIER_PPROP_HUNGER`：(S) 属性 `Player::HUNGER()`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SetHunger` {#Player.SetHunger}

```go
func (p Player) SetHunger(v float64) error
```

写入 `PIER_PPROP_HUNGER`：(S) 属性 `Player::HUNGER()`

- 参数：
    - v : `float64`
- 返回值类型：`error`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Player.Saturation` {#Player.Saturation}

```go
func (p Player) Saturation() (float64, error)
```

读取 `PIER_PPROP_SATURATION`：(S) 属性 `Player::SATURATION()`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SetSaturation` {#Player.SetSaturation}

```go
func (p Player) SetSaturation(v float64) error
```

写入 `PIER_PPROP_SATURATION`：(S) 属性 `Player::SATURATION()`

- 参数：
    - v : `float64`
- 返回值类型：`error`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Player.Exhaustion` {#Player.Exhaustion}

```go
func (p Player) Exhaustion() (float64, error)
```

读取 `PIER_PPROP_EXHAUSTION`：(S) 属性 `Player::EXHAUSTION()`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SetExhaustion` {#Player.SetExhaustion}

```go
func (p Player) SetExhaustion(v float64) error
```

写入 `PIER_PPROP_EXHAUSTION`：(S) 属性 `Player::EXHAUSTION()`

- 参数：
    - v : `float64`
- 返回值类型：`error`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Player.XpNeededNextLevel` {#Player.XpNeededNextLevel}

```go
func (p Player) XpNeededNextLevel() (float64, error)
```

读取 `PIER_PPROP_XP_NEEDED_NEXT_LEVEL`：(G) `Player::getXpNeededForNextLevel`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Luck` {#Player.Luck}

```go
func (p Player) Luck() (float64, error)
```

读取 `PIER_PPROP_LUCK`：(G) `Player::getLuck`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.SelectedSlot` {#Player.SelectedSlot}

```go
func (p Player) SelectedSlot() (float64, error)
```

读取 `PIER_PPROP_SELECTED_SLOT`：（G）Player::getSelectedItemSlot；写入用 player_set_selected_slot。

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsOperator` {#Player.IsOperator}

```go
func (p Player) IsOperator() (bool, error)
```

读取 `PIER_PPROP_IS_OPERATOR`：(G) `Player::isOperator`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.CanUseOperatorBlocks` {#Player.CanUseOperatorBlocks}

```go
func (p Player) CanUseOperatorBlocks() (bool, error)
```

读取 `PIER_PPROP_CAN_USE_OPERATOR_BLOCKS`：(G) `Player::canUseOperatorBlocks`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsFlying` {#Player.IsFlying}

```go
func (p Player) IsFlying() (bool, error)
```

读取 `PIER_PPROP_IS_FLYING`：(G) `Player::isFlying`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.CanJump` {#Player.CanJump}

```go
func (p Player) CanJump() (bool, error)
```

读取 `PIER_PPROP_CAN_JUMP`：(G) `Player::canJump`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsEmoting` {#Player.IsEmoting}

```go
func (p Player) IsEmoting() (bool, error)
```

读取 `PIER_PPROP_IS_EMOTING`：(G) `Player::isEmoting`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsInRaid` {#Player.IsInRaid}

```go
func (p Player) IsInRaid() (bool, error)
```

读取 `PIER_PPROP_IS_IN_RAID`：(G) 玩家的脚下位置是否落在进行中的袭击范围内。

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsHurt` {#Player.IsHurt}

```go
func (p Player) IsHurt() (bool, error)
```

读取 `PIER_PPROP_IS_HURT`：(G) `Player::isHurt`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsScoping` {#Player.IsScoping}

```go
func (p Player) IsScoping() (bool, error)
```

读取 `PIER_PPROP_IS_SCOPING`：(G) `Player::isScoping`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.CanSleep` {#Player.CanSleep}

```go
func (p Player) CanSleep() (bool, error)
```

读取 `PIER_PPROP_CAN_SLEEP`：(G) `Player::canSleep`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.HasRespawnPosition` {#Player.HasRespawnPosition}

```go
func (p Player) HasRespawnPosition() (bool, error)
```

读取 `PIER_PPROP_HAS_RESPAWN_POSITION`：(G) `Player::hasRespawnPosition`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.ClientSubId` {#Player.ClientSubId}

```go
func (p Player) ClientSubId() (float64, error)
```

读取 `PIER_PPROP_CLIENT_SUB_ID`：(G) `Player::getClientSubId`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.CanUseAbility` {#Player.CanUseAbility}

```go
func (p Player) CanUseAbility() (bool, error)
```

读取 `PIER_PPROP_CAN_USE_ABILITY`：（G）Player::canUseAbility 需要能力编号：请用 player_can_use_ability。

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Direction` {#Player.Direction}

```go
func (p Player) Direction() (float64, error)
```

读取 `PIER_PPROP_DIRECTION`：(G) `Player::getDirection`（0=南，1=西，2=北，3=东）

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.ChunkRadius` {#Player.ChunkRadius}

```go
func (p Player) ChunkRadius() (float64, error)
```

读取 `PIER_PPROP_CHUNK_RADIUS`：(G) `Player::getChunkRadius`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.NetworkRtt` {#Player.NetworkRtt}

```go
func (p Player) NetworkRtt() (float64, error)
```

读取 `PIER_PPROP_NETWORK_RTT`：(G) `getNetworkStatus().mPing`（毫秒）

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Platform` {#Player.Platform}

```go
func (p Player) Platform() (float64, error)
```

读取 `PIER_PPROP_PLATFORM`：(G) `Player::getPlatform`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.EnchantmentSeed` {#Player.EnchantmentSeed}

```go
func (p Player) EnchantmentSeed() (float64, error)
```

读取 `PIER_PPROP_ENCHANTMENT_SEED`：(G) `Player::getEnchantmentSeed`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsUsingItem` {#Player.IsUsingItem}

```go
func (p Player) IsUsingItem() (bool, error)
```

读取 `PIER_PPROP_IS_USING_ITEM`：(G) `Player::isUsingItem`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsBlocking` {#Player.IsBlocking}

```go
func (p Player) IsBlocking() (bool, error)
```

读取 `PIER_PPROP_IS_BLOCKING`：(G) `Player::isBlocking`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsGliding` {#Player.IsGliding}

```go
func (p Player) IsGliding() (bool, error)
```

读取 `PIER_PPROP_IS_GLIDING`：(G) `Player::isGliding`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsSwimming` {#Player.IsSwimming}

```go
func (p Player) IsSwimming() (bool, error)
```

读取 `PIER_PPROP_IS_SWIMMING`：(G) `Player::isSwimming`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.PermissionLevel` {#Player.PermissionLevel}

```go
func (p Player) PermissionLevel() (float64, error)
```

读取 `PIER_PPROP_PERMISSION_LEVEL`：(G) `Player::getPlayerPermissionLevel`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Score` {#Player.Score}

```go
func (p Player) Score() (float64, error)
```

读取 `PIER_PPROP_SCORE`：(G) `Player::getScore`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.FallDistance` {#Player.FallDistance}

```go
func (p Player) FallDistance() (float64, error)
```

读取 `PIER_PPROP_FALL_DISTANCE`：(G) `Actor::getFallDistance`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsDead` {#Player.IsDead}

```go
func (p Player) IsDead() (bool, error)
```

读取 `PIER_PPROP_IS_DEAD`：(G) `Actor::isDead`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.HasDiedBefore` {#Player.HasDiedBefore}

```go
func (p Player) HasDiedBefore() (bool, error)
```

读取 `PIER_PPROP_HAS_DIED_BEFORE`：(G) `Player::hasDiedBefore`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.Dimension` {#Player.Dimension}

```go
func (p Player) Dimension() (float64, error)
```

读取 `PIER_PPROP_DIMENSION`：(G) `Actor::getDimensionId`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsInitialized` {#Player.IsInitialized}

```go
func (p Player) IsInitialized() (bool, error)
```

读取 `PIER_PPROP_IS_INITIALIZED`：(G) `Player::isPlayerInitialized`；模拟玩家读到 1

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsSleeping` {#Player.IsSleeping}

```go
func (p Player) IsSleeping() (bool, error)
```

读取 `PIER_PPROP_IS_SLEEPING`：(G) `Player::isSleeping`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.IsSimulated` {#Player.IsSimulated}

```go
func (p Player) IsSimulated() (bool, error)
```

读取 `PIER_PPROP_IS_SIMULATED`：(G) `Actor::isSimulatedPlayer`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.ItemUseDuration` {#Player.ItemUseDuration}

```go
func (p Player) ItemUseDuration() (float64, error)
```

读取 `PIER_PPROP_ITEM_USE_DURATION`：(G) `Player::getItemUseDuration`，单位为刻

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.XpEarnedAtLevel` {#Player.XpEarnedAtLevel}

```go
func (p Player) XpEarnedAtLevel() (float64, error)
```

读取 `PIER_PPROP_XP_EARNED_AT_LEVEL`：(G) `Player::getXpEarnedAtCurrentLevel`

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.CanFly` {#Player.CanFly}

```go
func (p Player) CanFly() (bool, error)
```

读取 `PIER_PPROP_CAN_FLY`：(G) `Actor::canFly`

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.InputLocks` {#Player.InputLocks}

```go
func (p Player) InputLocks() (float64, error)
```

读取 `PIER_PPROP_INPUT_LOCKS`：（只读）服务器锁住的 PIER_INPUT_* 分组，第 n 位对应分组 n；用 player_set_input_lock 写入

- 返回值类型：`(float64, error)`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player.RealName` {#Player.RealName}

```go
func (p Player) RealName() (string, error)
```

读取 `PIER_PSTR_REAL_NAME`：取自 `Player::getRealName`

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.Uuid` {#Player.Uuid}

```go
func (p Player) Uuid() (string, error)
```

读取 `PIER_PSTR_UUID`：取自 `Player::getUuid().asString()`

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.Xuid` {#Player.Xuid}

```go
func (p Player) Xuid() (string, error)
```

读取 `PIER_PSTR_XUID`：取自 `Player::getXuid`

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.IpAndPort` {#Player.IpAndPort}

```go
func (p Player) IpAndPort() (string, error)
```

读取 `PIER_PSTR_IP_AND_PORT`：取自 `Player::getIPAndPort`

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.LocaleCode` {#Player.LocaleCode}

```go
func (p Player) LocaleCode() (string, error)
```

读取 `PIER_PSTR_LOCALE_CODE`：取自 `Player::getLocaleCode`

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.NameTag` {#Player.NameTag}

```go
func (p Player) NameTag() (string, error)
```

读取 `PIER_PSTR_NAME_TAG`：取自 `Actor::getNameTag`（显示名）

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.LastDeathPos` {#Player.LastDeathPos}

```go
func (p Player) LastDeathPos() (string, error)
```

读取 `PIER_PSTR_LAST_DEATH_POS`：SNBT `{x,y,z}`；没有时为 `""`

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.LastDeathDimension` {#Player.LastDeathDimension}

```go
func (p Player) LastDeathDimension() (string, error)
```

读取 `PIER_PSTR_LAST_DEATH_DIMENSION`：维度 id，以字符串表示

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.NetworkStatus` {#Player.NetworkStatus}

```go
func (p Player) NetworkStatus() (string, error)
```

读取 `PIER_PSTR_NETWORK_STATUS`：SNBT `{ping,avg_ping,packet_loss,max_ping}`

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.PlatformOnlineId` {#Player.PlatformOnlineId}

```go
func (p Player) PlatformOnlineId() (string, error)
```

读取 `PIER_PSTR_PLATFORM_ONLINE_ID`：取自 `Player::getPlatformOnlineId`

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.RespawnPos` {#Player.RespawnPos}

```go
func (p Player) RespawnPos() (string, error)
```

读取 `PIER_PSTR_RESPAWN_POS`：以 SNBT `{x,y,z,dim}` 返回预计重生位置。玩家未设置个人重生点时使用世界出生点，见 `PIER_PPROP_HAS_RESPAWN_POSITION`。

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.SelectedItem` {#Player.SelectedItem}

```go
func (p Player) SelectedItem() (string, error)
```

读取 `PIER_PSTR_SELECTED_ITEM`：`Player::getSelectedItem`，物品 SNBT

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.DeviceModel` {#Player.DeviceModel}

```go
func (p Player) DeviceModel() (string, error)
```

读取 `PIER_PSTR_DEVICE_MODEL`：`ConnectionRequest::getDeviceModel`；没有连接请求的玩家读取失败

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.PersonalSpawn` {#Player.PersonalSpawn}

```go
func (p Player) PersonalSpawn() (string, error)
```

读取 `PIER_PSTR_PERSONAL_SPAWN`：玩家自己的原始重生点，没有时为空；不是世界的后备出生点。

- 返回值类型：`(string, error)`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player.SetAbility` {#Player.SetAbility}

```go
func (p Player) SetAbility(ability int32, value float64) error
```

调用 `player_set_ability` 槽位。

- 参数：
    - ability : `int32`
    - value : `float64`
- 返回值类型：`error`
- 对应槽位：[`player_set_ability`](../cpp/player.md#player_set_ability)

### `Player.CanUseAbilityAction` {#Player.CanUseAbilityAction}

```go
func (p Player) CanUseAbilityAction(ability int32) (string, error)
```

调用 `player_can_use_ability` 槽位。

- 参数：
    - ability : `int32`
- 返回值类型：`(string, error)`
- 对应槽位：[`player_can_use_ability`](../cpp/player.md#player_can_use_ability)

### `Player.SetSelectedSlot` {#Player.SetSelectedSlot}

```go
func (p Player) SetSelectedSlot(slot int32) error
```

调用 `player_set_selected_slot` 槽位。

- 参数：
    - slot : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_set_selected_slot`](../cpp/player.md#player_set_selected_slot)

### `Player.SwapInventorySlots` {#Player.SwapInventorySlots}

```go
func (p Player) SwapInventorySlots(from int32, to int32) error
```

调用 `player_swap_inventory_slots` 槽位。

- 参数：
    - from : `int32`
    - to : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_swap_inventory_slots`](../cpp/player.md#player_swap_inventory_slots)

### `Player.RequestInventorySwap` {#Player.RequestInventorySwap}

```go
func (p Player) RequestInventorySwap(from int32, to int32) error
```

调用 `player_request_inventory_swap` 槽位。

- 参数：
    - from : `int32`
    - to : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_request_inventory_swap`](../cpp/player.md#player_request_inventory_swap)

### `Player.GiveItem` {#Player.GiveItem}

```go
func (p Player) GiveItem(itemSnbt string) error
```

调用 `player_give_item` 槽位。

- 参数：
    - itemSnbt : `string`
- 返回值类型：`error`
- 对应槽位：[`player_give_item`](../cpp/player.md#player_give_item)

### `Player.SetSpawnPoint` {#Player.SetSpawnPoint}

```go
func (p Player) SetSpawnPoint(dim int32, x int32, y int32, z int32) error
```

调用 `player_set_spawn_point` 槽位。

- 参数：
    - dim : `int32`
    - x : `int32`
    - y : `int32`
    - z : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_set_spawn_point`](../cpp/player.md#player_set_spawn_point)

### `Player.ClearSpawnPoint` {#Player.ClearSpawnPoint}

```go
func (p Player) ClearSpawnPoint() error
```

调用 `player_clear_spawn_point` 槽位。

- 返回值类型：`error`
- 对应槽位：[`player_clear_spawn_point`](../cpp/player.md#player_clear_spawn_point)

### `Player.SetPersonalSpawn` {#Player.SetPersonalSpawn}

```go
func (p Player) SetPersonalSpawn(spawnSnbt string) error
```

调用 `player_set_personal_spawn` 槽位。

- 参数：
    - spawnSnbt : `string`
- 返回值类型：`error`
- 对应槽位：[`player_set_personal_spawn`](../cpp/player.md#player_set_personal_spawn)

### `Player.InventoryQuiescent` {#Player.InventoryQuiescent}

```go
func (p Player) InventoryQuiescent() (bool, error)
```

调用 `player_inventory_quiescent` 槽位。

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_inventory_quiescent`](../cpp/player.md#player_inventory_quiescent)

### `Player.CheckpointStable` {#Player.CheckpointStable}

```go
func (p Player) CheckpointStable() (bool, error)
```

调用 `player_checkpoint_stable` 槽位。

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_checkpoint_stable`](../cpp/player.md#player_checkpoint_stable)

### `Player.CheckpointReady` {#Player.CheckpointReady}

```go
func (p Player) CheckpointReady() (bool, error)
```

调用 `player_checkpoint_ready` 槽位。

- 返回值类型：`(bool, error)`
- 对应槽位：[`player_checkpoint_ready`](../cpp/player.md#player_checkpoint_ready)

### `Player.Checkpoint` {#Player.Checkpoint}

```go
func (p Player) Checkpoint(tag string) error
```

调用 `player_checkpoint` 槽位。

- 参数：
    - tag : `string`
- 返回值类型：`error`
- 对应槽位：[`player_checkpoint`](../cpp/player.md#player_checkpoint)

### `Player.ClearTitle` {#Player.ClearTitle}

```go
func (p Player) ClearTitle() error
```

调用 `player_clear_title` 槽位。

- 返回值类型：`error`
- 对应槽位：[`player_clear_title`](../cpp/player.md#player_clear_title)

### `Player.SetTitle` {#Player.SetTitle}

```go
func (p Player) SetTitle(text string, slot int32) error
```

调用 `player_set_title` 槽位。

- 参数：
    - text : `string`
    - slot : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_set_title`](../cpp/player.md#player_set_title)

### `Player.AddExperience` {#Player.AddExperience}

```go
func (p Player) AddExperience(xp int32) error
```

调用 `player_add_experience` 槽位。

- 参数：
    - xp : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_add_experience`](../cpp/player.md#player_add_experience)

### `Player.AddLevels` {#Player.AddLevels}

```go
func (p Player) AddLevels(levels int32) error
```

调用 `player_add_levels` 槽位。

- 参数：
    - levels : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_add_levels`](../cpp/player.md#player_add_levels)

### `Player.StartRiding` {#Player.StartRiding}

```go
func (p Player) StartRiding(vehicle ActorID) error
```

调用 `player_start_riding` 槽位。

- 参数：
    - vehicle : `ActorID`
- 返回值类型：`error`
- 对应槽位：[`player_start_riding`](../cpp/player.md#player_start_riding)

### `Player.StopRiding` {#Player.StopRiding}

```go
func (p Player) StopRiding() error
```

调用 `player_stop_riding` 槽位。

- 返回值类型：`error`
- 对应槽位：[`player_stop_riding`](../cpp/player.md#player_stop_riding)

### `Player.Attack` {#Player.Attack}

```go
func (p Player) Attack(target ActorID) error
```

调用 `player_attack` 槽位。

- 参数：
    - target : `ActorID`
- 返回值类型：`error`
- 对应槽位：[`player_attack`](../cpp/player.md#player_attack)

### `Player.Drop` {#Player.Drop}

```go
func (p Player) Drop(itemSnbt string, randomly bool) error
```

调用 `player_drop` 槽位。

- 参数：
    - itemSnbt : `string`
    - randomly : `bool`
- 返回值类型：`error`
- 对应槽位：[`player_drop`](../cpp/player.md#player_drop)

### `Player.Interact` {#Player.Interact}

```go
func (p Player) Interact(target ActorID) error
```

调用 `player_interact` 槽位。

- 参数：
    - target : `ActorID`
- 返回值类型：`error`
- 对应槽位：[`player_interact`](../cpp/player.md#player_interact)

### `Player.StartUsingItem` {#Player.StartUsingItem}

```go
func (p Player) StartUsingItem(itemSnbt string, duration int32) error
```

调用 `player_start_using_item` 槽位。

- 参数：
    - itemSnbt : `string`
    - duration : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_start_using_item`](../cpp/player.md#player_start_using_item)

### `Player.StopUsingItem` {#Player.StopUsingItem}

```go
func (p Player) StopUsingItem() error
```

调用 `player_stop_using_item` 槽位。

- 返回值类型：`error`
- 对应槽位：[`player_stop_using_item`](../cpp/player.md#player_stop_using_item)

### `Player.SetChunkRadius` {#Player.SetChunkRadius}

```go
func (p Player) SetChunkRadius(radius int32) error
```

调用 `player_set_chunk_radius` 槽位。

- 参数：
    - radius : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_set_chunk_radius`](../cpp/player.md#player_set_chunk_radius)

### `Player.SetEnchantmentSeed` {#Player.SetEnchantmentSeed}

```go
func (p Player) SetEnchantmentSeed(seed int32) error
```

调用 `player_set_enchantment_seed` 槽位。

- 参数：
    - seed : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_set_enchantment_seed`](../cpp/player.md#player_set_enchantment_seed)

### `Player.RegisterTrackedBoss` {#Player.RegisterTrackedBoss}

```go
func (p Player) RegisterTrackedBoss(boss ActorID) error
```

调用 `player_register_tracked_boss` 槽位。

- 参数：
    - boss : `ActorID`
- 返回值类型：`error`
- 对应槽位：[`player_register_tracked_boss`](../cpp/player.md#player_register_tracked_boss)

### `Player.UnregisterTrackedBoss` {#Player.UnregisterTrackedBoss}

```go
func (p Player) UnregisterTrackedBoss(boss ActorID) error
```

调用 `player_unregister_tracked_boss` 槽位。

- 参数：
    - boss : `ActorID`
- 返回值类型：`error`
- 对应槽位：[`player_unregister_tracked_boss`](../cpp/player.md#player_unregister_tracked_boss)

### `Player.PlayEmote` {#Player.PlayEmote}

```go
func (p Player) PlayEmote(pieceId string) error
```

调用 `player_play_emote` 槽位。

- 参数：
    - pieceId : `string`
- 返回值类型：`error`
- 对应槽位：[`player_play_emote`](../cpp/player.md#player_play_emote)

### `Player.ResendAllChunks` {#Player.ResendAllChunks}

```go
func (p Player) ResendAllChunks() error
```

调用 `player_resend_all_chunks` 槽位。

- 返回值类型：`error`
- 对应槽位：[`player_resend_all_chunks`](../cpp/player.md#player_resend_all_chunks)

### `Player.OpenInventory` {#Player.OpenInventory}

```go
func (p Player) OpenInventory() error
```

调用 `player_open_inventory` 槽位。

- 返回值类型：`error`
- 对应槽位：[`player_open_inventory`](../cpp/player.md#player_open_inventory)

### `Player.SidebarSet` {#Player.SidebarSet}

```go
func (p Player) SidebarSet(spec string) error
```

调用 `player_sidebar_set` 槽位。

- 参数：
    - spec : `string`
- 返回值类型：`error`
- 对应槽位：[`player_sidebar_set`](../cpp/player.md#player_sidebar_set)

### `Player.SidebarClear` {#Player.SidebarClear}

```go
func (p Player) SidebarClear(objective string) error
```

调用 `player_sidebar_clear` 槽位。

- 参数：
    - objective : `string`
- 返回值类型：`error`
- 对应槽位：[`player_sidebar_clear`](../cpp/player.md#player_sidebar_clear)

### `Player.StopSleeping` {#Player.StopSleeping}

```go
func (p Player) StopSleeping(forceful bool) error
```

调用 `player_stop_sleeping` 槽位。

- 参数：
    - forceful : `bool`
- 返回值类型：`error`
- 对应槽位：[`player_stop_sleeping`](../cpp/player.md#player_stop_sleeping)

### `Player.CauseExhaustion` {#Player.CauseExhaustion}

```go
func (p Player) CauseExhaustion(amount float64) error
```

调用 `player_cause_exhaustion` 槽位。

- 参数：
    - amount : `float64`
- 返回值类型：`error`
- 对应槽位：[`player_cause_exhaustion`](../cpp/player.md#player_cause_exhaustion)

### `Player.SyncAbilities` {#Player.SyncAbilities}

```go
func (p Player) SyncAbilities() error
```

调用 `player_sync_abilities` 槽位。

- 返回值类型：`error`
- 对应槽位：[`player_sync_abilities`](../cpp/player.md#player_sync_abilities)

### `Player.Eat` {#Player.Eat}

```go
func (p Player) Eat(itemSnbt string) error
```

调用 `player_eat` 槽位。

- 参数：
    - itemSnbt : `string`
- 返回值类型：`error`
- 对应槽位：[`player_eat`](../cpp/player.md#player_eat)

### `Player.SetPermissionLevel` {#Player.SetPermissionLevel}

```go
func (p Player) SetPermissionLevel(level int32) error
```

调用 `player_set_permission_level` 槽位。

- 参数：
    - level : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_set_permission_level`](../cpp/player.md#player_set_permission_level)

### `Player.StartCooldown` {#Player.StartCooldown}

```go
func (p Player) StartCooldown(itemName string, ticks int32) error
```

调用 `player_start_cooldown` 槽位。

- 参数：
    - itemName : `string`
    - ticks : `int32`
- 返回值类型：`error`
- 对应槽位：[`player_start_cooldown`](../cpp/player.md#player_start_cooldown)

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

`ListPlayers` 报告的一名在线玩家。`Dim` 和位置只在有的时候才读取，`HasDim` 和 `HasPos` 说明它们有没有。

## `NetworkStatus` {#NetworkStatus}

```go
type NetworkStatus struct {
    Ping, AvgPing, MaxPing, PacketLoss int32
}
```

NetworkStatus 是一名玩家的网络状态。宿主测不出来的值是 -1。

## `SelKind` {#SelKind}

```go
type SelKind int32
```

说明 `PlayerSel` 用什么来指定玩家。

| 名称 | 值 | 说明 |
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

按名字、xuid 或 uuid 指定一名玩家。

## `PlayerPos` {#PlayerPos}

```go
type PlayerPos struct {
    X, Y, Z   float64
    Dimension int32
    Found     bool
}
```

一名玩家所在的位置；没有人对得上时 `Found` 为 false。

## `PProp*` {#PProp}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PPropGameType"></span>`PPropGameType` | `0` | 即 `PIER_PPROP_GAME_TYPE`：(G) `Player::getPlayerGameType`；写入用 `player_set_gamemode` |
| <span id="PPropLevel"></span>`PPropLevel` | `1` | 即 `PIER_PPROP_LEVEL`：(S) 属性 `Player::LEVEL()` |
| <span id="PPropExperience"></span>`PPropExperience` | `2` | 即 `PIER_PPROP_EXPERIENCE`：(S) 属性 `Player::EXPERIENCE()`（经验条进度，0 到 1） |
| <span id="PPropHunger"></span>`PPropHunger` | `3` | 即 `PIER_PPROP_HUNGER`：(S) 属性 `Player::HUNGER()` |
| <span id="PPropSaturation"></span>`PPropSaturation` | `4` | 即 `PIER_PPROP_SATURATION`：(S) 属性 `Player::SATURATION()` |
| <span id="PPropExhaustion"></span>`PPropExhaustion` | `5` | 即 `PIER_PPROP_EXHAUSTION`：(S) 属性 `Player::EXHAUSTION()` |
| <span id="PPropXpNeededNextLevel"></span>`PPropXpNeededNextLevel` | `6` | 即 `PIER_PPROP_XP_NEEDED_NEXT_LEVEL`：(G) `Player::getXpNeededForNextLevel` |
| <span id="PPropLuck"></span>`PPropLuck` | `7` | 即 `PIER_PPROP_LUCK`：(G) `Player::getLuck` |
| <span id="PPropSelectedSlot"></span>`PPropSelectedSlot` | `8` | 即 `PIER_PPROP_SELECTED_SLOT`：（G）Player::getSelectedItemSlot；写入用 player_set_selected_slot。 |
| <span id="PPropIsOperator"></span>`PPropIsOperator` | `9` | 即 `PIER_PPROP_IS_OPERATOR`：(G) `Player::isOperator` |
| <span id="PPropCanUseOperatorBlocks"></span>`PPropCanUseOperatorBlocks` | `10` | 即 `PIER_PPROP_CAN_USE_OPERATOR_BLOCKS`：(G) `Player::canUseOperatorBlocks` |
| <span id="PPropIsFlying"></span>`PPropIsFlying` | `11` | 即 `PIER_PPROP_IS_FLYING`：(G) `Player::isFlying` |
| <span id="PPropCanJump"></span>`PPropCanJump` | `12` | 即 `PIER_PPROP_CAN_JUMP`：(G) `Player::canJump` |
| <span id="PPropIsEmoting"></span>`PPropIsEmoting` | `13` | 即 `PIER_PPROP_IS_EMOTING`：(G) `Player::isEmoting` |
| <span id="PPropIsInRaid"></span>`PPropIsInRaid` | `14` | 即 `PIER_PPROP_IS_IN_RAID`：(G) 玩家的脚下位置是否落在进行中的袭击范围内。 |
| <span id="PPropIsHurt"></span>`PPropIsHurt` | `15` | 即 `PIER_PPROP_IS_HURT`：(G) `Player::isHurt` |
| <span id="PPropIsScoping"></span>`PPropIsScoping` | `16` | 即 `PIER_PPROP_IS_SCOPING`：(G) `Player::isScoping` |
| <span id="PPropCanSleep"></span>`PPropCanSleep` | `17` | 即 `PIER_PPROP_CAN_SLEEP`：(G) `Player::canSleep` |
| <span id="PPropHasRespawnPosition"></span>`PPropHasRespawnPosition` | `18` | 即 `PIER_PPROP_HAS_RESPAWN_POSITION`：(G) `Player::hasRespawnPosition` |
| <span id="PPropClientSubId"></span>`PPropClientSubId` | `19` | 即 `PIER_PPROP_CLIENT_SUB_ID`：(G) `Player::getClientSubId` |
| <span id="PPropCanUseAbility"></span>`PPropCanUseAbility` | `20` | 即 `PIER_PPROP_CAN_USE_ABILITY`：（G）Player::canUseAbility 需要能力编号：请用 player_can_use_ability。 |
| <span id="PPropDirection"></span>`PPropDirection` | `21` | 即 `PIER_PPROP_DIRECTION`：(G) `Player::getDirection`（0=南，1=西，2=北，3=东） |
| <span id="PPropChunkRadius"></span>`PPropChunkRadius` | `22` | 即 `PIER_PPROP_CHUNK_RADIUS`：(G) `Player::getChunkRadius` |
| <span id="PPropNetworkRtt"></span>`PPropNetworkRtt` | `23` | 即 `PIER_PPROP_NETWORK_RTT`：(G) `getNetworkStatus().mPing`（毫秒） |
| <span id="PPropPlatform"></span>`PPropPlatform` | `24` | 即 `PIER_PPROP_PLATFORM`：(G) `Player::getPlatform` |
| <span id="PPropEnchantmentSeed"></span>`PPropEnchantmentSeed` | `25` | 即 `PIER_PPROP_ENCHANTMENT_SEED`：(G) `Player::getEnchantmentSeed` |
| <span id="PPropIsUsingItem"></span>`PPropIsUsingItem` | `26` | 即 `PIER_PPROP_IS_USING_ITEM`：(G) `Player::isUsingItem` |
| <span id="PPropIsBlocking"></span>`PPropIsBlocking` | `27` | 即 `PIER_PPROP_IS_BLOCKING`：(G) `Player::isBlocking` |
| <span id="PPropIsGliding"></span>`PPropIsGliding` | `28` | 即 `PIER_PPROP_IS_GLIDING`：(G) `Player::isGliding` |
| <span id="PPropIsSwimming"></span>`PPropIsSwimming` | `29` | 即 `PIER_PPROP_IS_SWIMMING`：(G) `Player::isSwimming` |
| <span id="PPropPermissionLevel"></span>`PPropPermissionLevel` | `30` | 即 `PIER_PPROP_PERMISSION_LEVEL`：(G) `Player::getPlayerPermissionLevel` |
| <span id="PPropScore"></span>`PPropScore` | `31` | 即 `PIER_PPROP_SCORE`：(G) `Player::getScore` |
| <span id="PPropFallDistance"></span>`PPropFallDistance` | `32` | 即 `PIER_PPROP_FALL_DISTANCE`：(G) `Actor::getFallDistance` |
| <span id="PPropIsDead"></span>`PPropIsDead` | `33` | 即 `PIER_PPROP_IS_DEAD`：(G) `Actor::isDead` |
| <span id="PPropHasDiedBefore"></span>`PPropHasDiedBefore` | `34` | 即 `PIER_PPROP_HAS_DIED_BEFORE`：(G) `Player::hasDiedBefore` |
| <span id="PPropDimension"></span>`PPropDimension` | `35` | 即 `PIER_PPROP_DIMENSION`：(G) `Actor::getDimensionId` |
| <span id="PPropIsInitialized"></span>`PPropIsInitialized` | `36` | 即 `PIER_PPROP_IS_INITIALIZED`：(G) `Player::isPlayerInitialized`；模拟玩家读到 1 |
| <span id="PPropIsSleeping"></span>`PPropIsSleeping` | `37` | 即 `PIER_PPROP_IS_SLEEPING`：(G) `Player::isSleeping` |
| <span id="PPropIsSimulated"></span>`PPropIsSimulated` | `38` | 即 `PIER_PPROP_IS_SIMULATED`：(G) `Actor::isSimulatedPlayer` |
| <span id="PPropItemUseDuration"></span>`PPropItemUseDuration` | `39` | 即 `PIER_PPROP_ITEM_USE_DURATION`：(G) `Player::getItemUseDuration`，单位为刻 |
| <span id="PPropXpEarnedAtLevel"></span>`PPropXpEarnedAtLevel` | `40` | 即 `PIER_PPROP_XP_EARNED_AT_LEVEL`：(G) `Player::getXpEarnedAtCurrentLevel` |
| <span id="PPropCanFly"></span>`PPropCanFly` | `41` | 即 `PIER_PPROP_CAN_FLY`：(G) `Actor::canFly` |
| <span id="PPropInputLocks"></span>`PPropInputLocks` | `42` | 即 `PIER_PPROP_INPUT_LOCKS`：（只读）服务器锁住的 PIER_INPUT_* 分组，第 n 位对应分组 n；用 player_set_input_lock 写入 |

## `PStr*` {#PStr}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PStrRealName"></span>`PStrRealName` | `0` | 即 `PIER_PSTR_REAL_NAME`：取自 `Player::getRealName` |
| <span id="PStrUuid"></span>`PStrUuid` | `1` | 即 `PIER_PSTR_UUID`：取自 `Player::getUuid().asString()` |
| <span id="PStrXuid"></span>`PStrXuid` | `2` | 即 `PIER_PSTR_XUID`：取自 `Player::getXuid` |
| <span id="PStrIpAndPort"></span>`PStrIpAndPort` | `3` | 即 `PIER_PSTR_IP_AND_PORT`：取自 `Player::getIPAndPort` |
| <span id="PStrLocaleCode"></span>`PStrLocaleCode` | `4` | 即 `PIER_PSTR_LOCALE_CODE`：取自 `Player::getLocaleCode` |
| <span id="PStrNameTag"></span>`PStrNameTag` | `5` | 即 `PIER_PSTR_NAME_TAG`：取自 `Actor::getNameTag`（显示名） |
| <span id="PStrLastDeathPos"></span>`PStrLastDeathPos` | `6` | 即 `PIER_PSTR_LAST_DEATH_POS`：SNBT `{x,y,z}`；没有时为 `""` |
| <span id="PStrLastDeathDimension"></span>`PStrLastDeathDimension` | `7` | 即 `PIER_PSTR_LAST_DEATH_DIMENSION`：维度 id，以字符串表示 |
| <span id="PStrNetworkStatus"></span>`PStrNetworkStatus` | `8` | 即 `PIER_PSTR_NETWORK_STATUS`：SNBT `{ping,avg_ping,packet_loss,max_ping}` |
| <span id="PStrPlatformOnlineId"></span>`PStrPlatformOnlineId` | `9` | 即 `PIER_PSTR_PLATFORM_ONLINE_ID`：取自 `Player::getPlatformOnlineId` |
| <span id="PStrRespawnPos"></span>`PStrRespawnPos` | `10` | 即 `PIER_PSTR_RESPAWN_POS`：以 SNBT `{x,y,z,dim}` 返回预计重生位置。玩家未设置个人重生点时使用世界出生点，见 `PIER_PPROP_HAS_RESPAWN_POSITION`。 |
| <span id="PStrSelectedItem"></span>`PStrSelectedItem` | `11` | 即 `PIER_PSTR_SELECTED_ITEM`：`Player::getSelectedItem`，物品 SNBT |
| <span id="PStrDeviceModel"></span>`PStrDeviceModel` | `12` | 即 `PIER_PSTR_DEVICE_MODEL`：`ConnectionRequest::getDeviceModel`；没有连接请求的玩家读取失败 |
| <span id="PStrPersonalSpawn"></span>`PStrPersonalSpawn` | `13` | 即 `PIER_PSTR_PERSONAL_SPAWN`：玩家自己的原始重生点，没有时为空；不是世界的后备出生点。 |
