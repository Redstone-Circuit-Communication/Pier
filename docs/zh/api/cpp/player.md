# 玩家

??? note "abi.h 里的分节说明"

    **追加（`Appended`）**

    **§B 玩家管理（`§B player management`）**

    **§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）**

    **玩家：装备、冷却、网络（专用函数）（`Player: equipment, cooldown, network (dedicated fns)`）**

    **标题（`Titles`）**

    旧的玩家标题动作是通过执行控制台命令 `title "<name>" title <text>` 到达客户端的。这样做有三个
    问题，而且都不是假设：
      - 文本未加引号就拼进命令行，名为 `He said "hi"` 的地块会截断命令；
      - `title` 的文本参数类型是 `message`，会展开选择器——名为 `@e` 的地块是命令注入，不是名字；
      - `/title` 无法在同一次调用里设置淡入淡出和停留时间，时间只能沿用客户端上一次存下的值。
    这个槽位改为构造真正的 SetTitlePacket。没有线上格式跨越 FFI（数据包在这一侧逐字段构造），
    所以它能像 `spawn_particle_for` 一样扛过协议升级。

    `type` 是 SetTitlePacketPayload::TitleType：
      0 Clear · 1 Reset · 2 Title · 3 Subtitle · 4 Actionbar · 5 Times
    TextObject 系列（6..8）需要 ResolvedTextObject，会被拒绝。
    Clear/Reset/Times 忽略 `text`。

    时长单位是 **tick**。对 2/3/4，三个值都 >= 0 时会先发一个 Times 包，让时间是确定的，而不是沿用
    客户端上一次存下的值；三个都传 -1 则保留客户端当前的时间。混用（-1 与 >=0）会被拒绝，不去猜——
    只指定一半的时长没有合理含义。
    只能在服务器线程调用。

    **同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）**

    追加了五个槽位，没有改动 `PIER_ABI_VERSION`：单纯的追加不算版本变化，`struct_size` 才是准确的关卡。

    两个方向都成立。新加载器运行旧模组：旧表是新表逐字节相同的前缀，模组够不着这五个槽位，照常工作。新模组配旧加载器：SDK 运行时初始化时比较 `struct_size`，发现加载器的表比它编译时用的短，于是拒绝加载。这是正确的结果，因为在没有 `lane_publish` 的加载器上读那个单元会越界。

    简单地说：版本号记录「语义变了」，`struct_size` 记录「表变长了」。这次改动只属于后者。

    见上面 `PierLaneDesc` 处的长注释。一句话概括：服务是跨语言的 (名字, JSON) -> JSON 通道；快速通道直接调用函数表，只在两边由同一个工具链构建时成立；指纹对不上时一个指针都不交出，使用方退回到服务通道。

    只能在服务器线程调用。

    **以玩家身份执行命令（`Commands as a player`）**

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    世界快照。服务器线程。成功的调用向 sink 写入一个 UTF-8 JSON 值。
    返回 false 表示世界或区块不可用，或参数无效。
    区块查询从不加载区块。快照与之后的世界变化无关。

    **调用方 mod 自己的目录。线程安全。（`The calling mod's own directories. Thread-safe.`）**

    **ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）**

    宿主的函数表如果在其中某个槽位之前就结束了，会拒绝照着它编译的 mod。

## 槽位 {#slots}

### `get_player_position` {#get_player_position}

```c
PierPlayerPos (*get_player_position)(PierStr name);
```

按名字查找一名已连接玩家的脚下位置和所在维度。用于根据玩家站的位置选取选区的角。只能在服务器线程调用。

- 调用形式：`api->get_player_position(name)`
- 参数：
    - name : `PierStr`
- 返回值类型：`PierPlayerPos`
- 所在分节：追加（`Appended`）
- 表内序号：第 14 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`PositionOf`](../go/player.md#PositionOf)、[`Player.Position`](../go/player.md#Player.Position)、[`Raw.GetPlayerPosition`](../go/raw.md#Raw.GetPlayerPosition)
    - Zig：[`Player.position`](../zig/player.md#Player.position)、[`world.playerPosition`](../zig/world.md#world.playerPosition)

### `list_players` {#list_players}

```c
void (*list_players)(void* ctx, PierStrSink snbt_sink);
```

每个在线玩家一段 SNBT：`{name,xuid,uuid,dim,x,y,z}`。

- 调用形式：`api->list_players(ctx, snbt_sink)`
- 参数：
    - ctx : `void*`
    - snbt_sink : `PierStrSink`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 21 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ListPlayers`](../go/player.md#ListPlayers)、[`Raw.ListPlayers`](../go/raw.md#Raw.ListPlayers)
    - Zig：[`server.listPlayers`](../zig/server.md#server.listPlayers)

### `player_resolve` {#player_resolve}

```c
bool (*player_resolve)(PierPlayerSel sel, PierActorId* out);
```

把玩家选择器解析成这名玩家的 `ActorUniqueID`，由此接到 `actor_*` 这组接口上。

- 调用形式：`api->player_resolve(sel, out)`
- 参数：
    - sel : `PierPlayerSel`
    - out : `PierActorId*`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 22 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.Resolve`](../go/player.md#Player.Resolve)、[`Player.IsOnline`](../go/player.md#Player.IsOnline)、[`Raw.PlayerResolve`](../go/raw.md#Raw.PlayerResolve)
    - Zig：[`Player.asEntity`](../zig/player.md#Player.asEntity)、[`Player.isOnline`](../zig/player.md#Player.isOnline)

### `player_send_message` {#player_send_message}

```c
bool (*player_send_message)(PierPlayerSel sel, PierStr msg);
```

- 调用形式：`api->player_send_message(sel, msg)`
- 参数：
    - sel : `PierPlayerSel`
    - msg : `PierStr`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 23 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SendMessage`](../go/player.md#Player.SendMessage)、[`Raw.PlayerSendMessage`](../go/raw.md#Raw.PlayerSendMessage)
    - Zig：[`Player.sendMessage`](../zig/player.md#Player.sendMessage)

### `player_disconnect` {#player_disconnect}

```c
bool (*player_disconnect)(PierPlayerSel sel, PierStr reason);
```

- 调用形式：`api->player_disconnect(sel, reason)`
- 参数：
    - sel : `PierPlayerSel`
    - reason : `PierStr`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 24 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.Disconnect`](../go/player.md#Player.Disconnect)、[`Raw.PlayerDisconnect`](../go/raw.md#Raw.PlayerDisconnect)
    - Zig：[`Player.disconnect`](../zig/player.md#Player.disconnect)

### `broadcast_message` {#broadcast_message}

```c
void (*broadcast_message)(PierStr msg);
```

对每个在线玩家调用 `sendMessage`。

- 调用形式：`api->broadcast_message(msg)`
- 参数：
    - msg : `PierStr`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 25 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Broadcast`](../go/player.md#Broadcast)、[`Raw.BroadcastMessage`](../go/raw.md#Raw.BroadcastMessage)
    - Zig：[`server.broadcast`](../zig/server.md#server.broadcast)

### `player_set_gamemode` {#player_set_gamemode}

```c
bool (*player_set_gamemode)(PierPlayerSel sel, int32_t mode);
```

0=生存，1=创造，2=冒险，6=旁观，原生调用（`Player::setPlayerGameType`）。

- 调用形式：`api->player_set_gamemode(sel, mode)`
- 参数：
    - sel : `PierPlayerSel`
    - mode : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 26 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetGameType`](../go/player.md#Player.SetGameType)、[`Raw.PlayerSetGamemode`](../go/raw.md#Raw.PlayerSetGamemode)
    - Zig：[`Player.setGameMode`](../zig/player.md#Player.setGameMode)

### `player_teleport` {#player_teleport}

```c
bool (*player_teleport)(PierPlayerSel sel, int32_t dim, double x, double y, double z);
```

原生传送（`Actor::teleport`）。可以传送到自定义维度（id >= 3），但维度桥接必须产出 id 一致的引擎实例；对不上时调用失败，不会把玩家送进一个对不上的维度。

- 调用形式：`api->player_teleport(sel, dim, x, y, z)`
- 参数：
    - sel : `PierPlayerSel`
    - dim : `int32_t`
    - x : `double`
    - y : `double`
    - z : `double`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 27 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.Teleport`](../go/player.md#Player.Teleport)、[`Raw.PlayerTeleport`](../go/raw.md#Raw.PlayerTeleport)
    - Zig：[`Player.teleport`](../zig/player.md#Player.teleport)

### `player_get_num` {#player_get_num}

```c
bool (*player_get_num)(PierPlayerSel sel, int32_t prop, double* out);
```

四个 `*_get_num` 槽位遵守同一个约定。返回值表示宿主有没有答案，`*out` 是答案；返回 false 时 `*out` 不会被改动。

false 和「值为零」是两种结果，调用方不能把它们合成一种（契约 §5.2）。false 有两个原因，宿主不加区分：对象没找到，或者这个属性在当前引擎版本上取不到。这两种情况宿主都不记日志，因为调用方轮询一个读不到的属性会把日志写满；在某个版本上总是回答 false 的属性，列在 CHANGELOG.md 里那个版本的条目下。

- 调用形式：`api->player_get_num(sel, prop, out)`
- 参数：
    - sel : `PierPlayerSel`
    - prop : `int32_t`
    - out : `double*`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 28 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.GameType`](../go/player.md#Player.GameType)、[`Player.Level`](../go/player.md#Player.Level)、[`Player.Experience`](../go/player.md#Player.Experience)、[`Player.Hunger`](../go/player.md#Player.Hunger)、[`Player.Saturation`](../go/player.md#Player.Saturation)、[`Player.Exhaustion`](../go/player.md#Player.Exhaustion) 等，共 44 个
    - Zig：[`Player.gameType`](../zig/player.md#Player.gameType)、[`Player.level`](../zig/player.md#Player.level)、[`Player.experience`](../zig/player.md#Player.experience)、[`Player.hunger`](../zig/player.md#Player.hunger)、[`Player.saturation`](../zig/player.md#Player.saturation)、[`Player.exhaustion`](../zig/player.md#Player.exhaustion) 等，共 43 个

### `player_get_str` {#player_get_str}

```c
bool (*player_get_str)(PierPlayerSel sel, int32_t prop, void* ctx, PierStrSink sink);
```

- 调用形式：`api->player_get_str(sel, prop, ctx, sink)`
- 参数：
    - sel : `PierPlayerSel`
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 29 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.Position`](../go/player.md#Player.Position)、[`Player.RealName`](../go/player.md#Player.RealName)、[`Player.Uuid`](../go/player.md#Player.Uuid)、[`Player.Xuid`](../go/player.md#Player.Xuid)、[`Player.IpAndPort`](../go/player.md#Player.IpAndPort)、[`Player.LocaleCode`](../go/player.md#Player.LocaleCode) 等，共 16 个
    - Zig：[`Player.realName`](../zig/player.md#Player.realName)、[`Player.uuid`](../zig/player.md#Player.uuid)、[`Player.xuid`](../zig/player.md#Player.xuid)、[`Player.ipAndPort`](../zig/player.md#Player.ipAndPort)、[`Player.localeCode`](../zig/player.md#Player.localeCode)、[`Player.nameTag`](../zig/player.md#Player.nameTag) 等，共 15 个

### `player_set_num` {#player_set_num}

```c
bool (*player_set_num)(PierPlayerSel sel, int32_t prop, double v);
```

- 调用形式：`api->player_set_num(sel, prop, v)`
- 参数：
    - sel : `PierPlayerSel`
    - prop : `int32_t`
    - v : `double`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 30 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetLevel`](../go/player.md#Player.SetLevel)、[`Player.SetExperience`](../go/player.md#Player.SetExperience)、[`Player.SetHunger`](../go/player.md#Player.SetHunger)、[`Player.SetSaturation`](../go/player.md#Player.SetSaturation)、[`Player.SetExhaustion`](../go/player.md#Player.SetExhaustion)、[`Raw.PlayerSetNum`](../go/raw.md#Raw.PlayerSetNum)
    - Zig：[`Player.setLevel`](../zig/player.md#Player.setLevel)、[`Player.setExperience`](../zig/player.md#Player.setExperience)、[`Player.setHunger`](../zig/player.md#Player.setHunger)、[`Player.setSaturation`](../zig/player.md#Player.setSaturation)、[`Player.setExhaustion`](../zig/player.md#Player.setExhaustion)

### `player_set_ability` {#player_set_ability}

```c
bool (*player_set_ability)(PierPlayerSel sel, int32_t ability, double value);
```

把能力 `ability`（一个 AbilitiesIndex）设为 `value`：开关类能力写 0 或 1，FlySpeed 等数值类写数值。引擎的 LayeredAbilities::setAbility 会把玩家切到 Custom 权限等级，这个等级随能力层一起发给客户端，所以写完会把等级放回原来的值；改等级用 player_set_permission_level。玩家处在加载画面时（进服或换维度之后），引擎会在服务端挂一个只在服务端生效的 LoadingScreen 层，禁止建造、挖掘、门和开关、容器以及两种攻击；这时写这几位会先存下，等引擎撤掉这一层后生效，在那之前 player_can_use_ability 按这一层回答。专用服务器任何时候都可以写。客户端构建在玩家完成进入（Player::isPlayerInitialized）之前拒绝写入；模拟玩家不受限制。

- 调用形式：`api->player_set_ability(sel, ability, value)`
- 参数：
    - sel : `PierPlayerSel`
    - ability : `int32_t`
    - value : `double`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 31 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetAbility`](../go/player.md#Player.SetAbility)、[`Raw.PlayerSetAbility`](../go/raw.md#Raw.PlayerSetAbility)
    - Zig：[`Player.setAbility`](../zig/player.md#Player.setAbility)

### `player_can_use_ability` {#player_can_use_ability}

```c
bool (*player_can_use_ability)(PierPlayerSel sel, int32_t ability, void* ctx, PierStrSink out);
```

玩家可以使用能力 `ability`（一个 AbilitiesIndex）时写入 "1"，否则写入 "0"。Player::canUseAbility。

- 调用形式：`api->player_can_use_ability(sel, ability, ctx, out)`
- 参数：
    - sel : `PierPlayerSel`
    - ability : `int32_t`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 32 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.CanUseAbilityAction`](../go/player.md#Player.CanUseAbilityAction)、[`Raw.PlayerCanUseAbility`](../go/raw.md#Raw.PlayerCanUseAbility)
    - Zig：[`Player.canUseAbilityAction`](../zig/player.md#Player.canUseAbilityAction)

### `player_set_selected_slot` {#player_set_selected_slot}

```c
bool (*player_set_selected_slot)(PierPlayerSel sel, int32_t slot);
```

选中快捷栏槽位 `slot`。Player::setSelectedSlot。

- 调用形式：`api->player_set_selected_slot(sel, slot)`
- 参数：
    - sel : `PierPlayerSel`
    - slot : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 33 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetSelectedSlot`](../go/player.md#Player.SetSelectedSlot)、[`Raw.PlayerSetSelectedSlot`](../go/raw.md#Raw.PlayerSetSelectedSlot)
    - Zig：[`Player.setSelectedSlot`](../zig/player.md#Player.setSelectedSlot)

### `player_swap_inventory_slots` {#player_swap_inventory_slots}

```c
bool (*player_swap_inventory_slots)(PierPlayerSel sel, int32_t from, int32_t to);
```

在服务器上交换主物品栏的槽位 `from` 和 `to`；刷新物品栏才会把内容发给玩家。

- 调用形式：`api->player_swap_inventory_slots(sel, from, to)`
- 参数：
    - sel : `PierPlayerSel`
    - from : `int32_t`
    - to : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 34 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SwapInventorySlots`](../go/player.md#Player.SwapInventorySlots)、[`Raw.PlayerSwapInventorySlots`](../go/raw.md#Raw.PlayerSwapInventorySlots)
    - Zig：[`Player.swapInventorySlots`](../zig/player.md#Player.swapInventorySlots)

### `player_request_inventory_swap` {#player_request_inventory_swap}

```c
bool (*player_request_inventory_swap)(PierPlayerSel sel, int32_t from, int32_t to);
```

在客户端宿主上，通过一次正常的物品栏事务，请求服务器交换本地玩家主物品栏的槽位 `from` 和 `to`。
 没有本地玩家，或 `sel` 是其他玩家时返回 false。

- 调用形式：`api->player_request_inventory_swap(sel, from, to)`
- 参数：
    - sel : `PierPlayerSel`
    - from : `int32_t`
    - to : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 35 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.RequestInventorySwap`](../go/player.md#Player.RequestInventorySwap)、[`Raw.PlayerRequestInventorySwap`](../go/raw.md#Raw.PlayerRequestInventorySwap)
    - Zig：[`Player.requestInventorySwap`](../zig/player.md#Player.requestInventorySwap)

### `player_give_item` {#player_give_item}

```c
bool (*player_give_item)(PierPlayerSel sel, PierStr item_snbt);
```

把物品 `item_snbt` 给玩家。先 ItemStack::fromTag，再 Player::addAndRefresh。

- 调用形式：`api->player_give_item(sel, item_snbt)`
- 参数：
    - sel : `PierPlayerSel`
    - item_snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 36 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.GiveItem`](../go/player.md#Player.GiveItem)、[`Raw.PlayerGiveItem`](../go/raw.md#Raw.PlayerGiveItem)
    - Zig：[`Player.giveItem`](../zig/player.md#Player.giveItem)

### `player_set_spawn_point` {#player_set_spawn_point}

```c
bool (*player_set_spawn_point)(PierPlayerSel sel, int32_t dim, int32_t x, int32_t y, int32_t z);
```

把玩家的重生点设为维度 `dim`（任何已注册维度）中的 x, y, z。Player::setRespawnPosition。

- 调用形式：`api->player_set_spawn_point(sel, dim, x, y, z)`
- 参数：
    - sel : `PierPlayerSel`
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 37 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetSpawnPoint`](../go/player.md#Player.SetSpawnPoint)、[`Raw.PlayerSetSpawnPoint`](../go/raw.md#Raw.PlayerSetSpawnPoint)
    - Zig：[`Player.setSpawnPoint`](../zig/player.md#Player.setSpawnPoint)

### `player_clear_spawn_point` {#player_clear_spawn_point}

```c
bool (*player_clear_spawn_point)(PierPlayerSel sel);
```

清除玩家自己的重生点（床、重生锚或命令设置的），改用世界的出生点。

- 调用形式：`api->player_clear_spawn_point(sel)`
- 参数：
    - sel : `PierPlayerSel`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 38 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.ClearSpawnPoint`](../go/player.md#Player.ClearSpawnPoint)、[`Raw.PlayerClearSpawnPoint`](../go/raw.md#Raw.PlayerClearSpawnPoint)
    - Zig：[`Player.clearSpawnPoint`](../zig/player.md#Player.clearSpawnPoint)

### `player_set_personal_spawn` {#player_set_personal_spawn}

```c
bool (*player_set_personal_spawn)(PierPlayerSel sel, PierStr spawn_snbt);
```

从 `spawn_snbt` 恢复精确的个人重生点，格式为 PIER_PSTR_PERSONAL_SPAWN 读出的 `{dim,x,y,z,bx,by,bz}`。

- 调用形式：`api->player_set_personal_spawn(sel, spawn_snbt)`
- 参数：
    - sel : `PierPlayerSel`
    - spawn_snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 39 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetPersonalSpawn`](../go/player.md#Player.SetPersonalSpawn)、[`Raw.PlayerSetPersonalSpawn`](../go/raw.md#Raw.PlayerSetPersonalSpawn)
    - Zig：[`Player.setPersonalSpawn`](../zig/player.md#Player.setPersonalSpawn)

### `player_inventory_quiescent` {#player_inventory_quiescent}

```c
bool (*player_inventory_quiescent)(PierPlayerSel sel);
```

玩家没有打开外部容器、临时 UI 槽位（例如光标）里也没有物品时为 true。不做任何改动。

- 调用形式：`api->player_inventory_quiescent(sel)`
- 参数：
    - sel : `PierPlayerSel`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 40 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.InventoryQuiescent`](../go/player.md#Player.InventoryQuiescent)、[`Raw.PlayerInventoryQuiescent`](../go/raw.md#Raw.PlayerInventoryQuiescent)
    - Zig：[`Player.inventoryQuiescent`](../zig/player.md#Player.inventoryQuiescent)

### `player_checkpoint_stable` {#player_checkpoint_stable}

```c
bool (*player_checkpoint_stable)(PierPlayerSel sel);
```

引擎没有因为维度转移而暂缓保存这名玩家时为 true。

- 调用形式：`api->player_checkpoint_stable(sel)`
- 参数：
    - sel : `PierPlayerSel`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 41 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.CheckpointStable`](../go/player.md#Player.CheckpointStable)、[`Raw.PlayerCheckpointStable`](../go/raw.md#Raw.PlayerCheckpointStable)
    - Zig：[`Player.checkpointStable`](../zig/player.md#Player.checkpointStable)

### `player_checkpoint_ready` {#player_checkpoint_ready}

```c
bool (*player_checkpoint_ready)(PierPlayerSel sel);
```

player_checkpoint 现在能为这名玩家执行时为 true：已认证的玩家，且服务器的关卡存储已打开。
 不做任何改动。

- 调用形式：`api->player_checkpoint_ready(sel)`
- 参数：
    - sel : `PierPlayerSel`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 42 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.CheckpointReady`](../go/player.md#Player.CheckpointReady)、[`Raw.PlayerCheckpointReady`](../go/raw.md#Raw.PlayerCheckpointReady)
    - Zig：[`Player.checkpointReady`](../zig/player.md#Player.checkpointReady)

### `player_checkpoint` {#player_checkpoint}

```c
bool (*player_checkpoint)(PierPlayerSel sel, PierStr tag);
```

保存这名在线玩家，并确认保存的记录带有实体标签 `tag`。只能在服务器线程调用。

- 调用形式：`api->player_checkpoint(sel, tag)`
- 参数：
    - sel : `PierPlayerSel`
    - tag : `PierStr`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 43 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.Checkpoint`](../go/player.md#Player.Checkpoint)、[`Raw.PlayerCheckpoint`](../go/raw.md#Raw.PlayerCheckpoint)
    - Zig：[`Player.checkpoint`](../zig/player.md#Player.checkpoint)

### `player_clear_title` {#player_clear_title}

```c
bool (*player_clear_title)(PierPlayerSel sel);
```

用 SetTitlePacket 清除玩家屏幕上的标题。

- 调用形式：`api->player_clear_title(sel)`
- 参数：
    - sel : `PierPlayerSel`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 44 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.ClearTitle`](../go/player.md#Player.ClearTitle)、[`Raw.PlayerClearTitle`](../go/raw.md#Raw.PlayerClearTitle)
    - Zig：[`Player.clearTitle`](../zig/player.md#Player.clearTitle)

### `player_set_title` {#player_set_title}

```c
bool (*player_set_title)(PierPlayerSel sel, PierStr text, int32_t slot);
```

在标题槽位 `slot` 显示 `text`：0 标题，1 副标题，2 动作栏。文本原样放进 SetTitlePacket。

- 调用形式：`api->player_set_title(sel, text, slot)`
- 参数：
    - sel : `PierPlayerSel`
    - text : `PierStr`
    - slot : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 45 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetTitle`](../go/player.md#Player.SetTitle)、[`Raw.PlayerSetTitle`](../go/raw.md#Raw.PlayerSetTitle)
    - Zig：[`Player.setTitle`](../zig/player.md#Player.setTitle)

### `player_add_experience` {#player_add_experience}

```c
bool (*player_add_experience)(PierPlayerSel sel, int32_t xp);
```

增加 `xp` 点经验。Player::addExperience。

- 调用形式：`api->player_add_experience(sel, xp)`
- 参数：
    - sel : `PierPlayerSel`
    - xp : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 46 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.AddExperience`](../go/player.md#Player.AddExperience)、[`Raw.PlayerAddExperience`](../go/raw.md#Raw.PlayerAddExperience)
    - Zig：[`Player.addExperience`](../zig/player.md#Player.addExperience)

### `player_add_levels` {#player_add_levels}

```c
bool (*player_add_levels)(PierPlayerSel sel, int32_t levels);
```

增加 `levels` 级经验等级；负数则扣除。Player::addLevels。

- 调用形式：`api->player_add_levels(sel, levels)`
- 参数：
    - sel : `PierPlayerSel`
    - levels : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 47 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.AddLevels`](../go/player.md#Player.AddLevels)、[`Raw.PlayerAddLevels`](../go/raw.md#Raw.PlayerAddLevels)
    - Zig：[`Player.addLevels`](../zig/player.md#Player.addLevels)

### `player_start_riding` {#player_start_riding}

```c
bool (*player_start_riding)(PierPlayerSel sel, PierActorId vehicle);
```

让玩家骑上实体 `vehicle`。Player::startRiding。

- 调用形式：`api->player_start_riding(sel, vehicle)`
- 参数：
    - sel : `PierPlayerSel`
    - vehicle : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 48 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.StartRiding`](../go/player.md#Player.StartRiding)、[`Raw.PlayerStartRiding`](../go/raw.md#Raw.PlayerStartRiding)
    - Zig：[`Player.startRiding`](../zig/player.md#Player.startRiding)

### `player_stop_riding` {#player_stop_riding}

```c
bool (*player_stop_riding)(PierPlayerSel sel);
```

让玩家下坐骑。Player::stopRiding。

- 调用形式：`api->player_stop_riding(sel)`
- 参数：
    - sel : `PierPlayerSel`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 49 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.StopRiding`](../go/player.md#Player.StopRiding)、[`Raw.PlayerStopRiding`](../go/raw.md#Raw.PlayerStopRiding)
    - Zig：[`Player.stopRiding`](../zig/player.md#Player.stopRiding)

### `player_attack` {#player_attack}

```c
bool (*player_attack)(PierPlayerSel sel, PierActorId target);
```

让玩家攻击实体 `target`。Player::attack。

- 调用形式：`api->player_attack(sel, target)`
- 参数：
    - sel : `PierPlayerSel`
    - target : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 50 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.Attack`](../go/player.md#Player.Attack)、[`Raw.PlayerAttack`](../go/raw.md#Raw.PlayerAttack)
    - Zig：[`Player.attack`](../zig/player.md#Player.attack)

### `player_drop` {#player_drop}

```c
bool (*player_drop)(PierPlayerSel sel, PierStr item_snbt, bool randomly);
```

让玩家丢出物品 `item_snbt`，`randomly` 时朝随机方向抛出。Player::drop。

- 调用形式：`api->player_drop(sel, item_snbt, randomly)`
- 参数：
    - sel : `PierPlayerSel`
    - item_snbt : `PierStr`
    - randomly : `bool`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 51 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.Drop`](../go/player.md#Player.Drop)、[`Raw.PlayerDrop`](../go/raw.md#Raw.PlayerDrop)
    - Zig：[`Player.drop`](../zig/player.md#Player.drop)

### `player_interact` {#player_interact}

```c
bool (*player_interact)(PierPlayerSel sel, PierActorId target);
```

让玩家与实体 `target` 交互，相当于右键。Player::interact。

- 调用形式：`api->player_interact(sel, target)`
- 参数：
    - sel : `PierPlayerSel`
    - target : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 52 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.Interact`](../go/player.md#Player.Interact)、[`Raw.PlayerInteract`](../go/raw.md#Raw.PlayerInteract)
    - Zig：[`Player.interact`](../zig/player.md#Player.interact)

### `player_start_using_item` {#player_start_using_item}

```c
bool (*player_start_using_item)(PierPlayerSel sel, PierStr item_snbt, int32_t duration);
```

开始使用物品 `item_snbt`，持续 `duration` tick。Player::startUsingItem。

- 调用形式：`api->player_start_using_item(sel, item_snbt, duration)`
- 参数：
    - sel : `PierPlayerSel`
    - item_snbt : `PierStr`
    - duration : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 53 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.StartUsingItem`](../go/player.md#Player.StartUsingItem)、[`Raw.PlayerStartUsingItem`](../go/raw.md#Raw.PlayerStartUsingItem)
    - Zig：[`Player.startUsingItem`](../zig/player.md#Player.startUsingItem)

### `player_stop_using_item` {#player_stop_using_item}

```c
bool (*player_stop_using_item)(PierPlayerSel sel);
```

停止使用正在使用的物品。Player::stopUsingItem。

- 调用形式：`api->player_stop_using_item(sel)`
- 参数：
    - sel : `PierPlayerSel`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 54 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.StopUsingItem`](../go/player.md#Player.StopUsingItem)、[`Raw.PlayerStopUsingItem`](../go/raw.md#Raw.PlayerStopUsingItem)
    - Zig：[`Player.stopUsingItem`](../zig/player.md#Player.stopUsingItem)

### `player_set_chunk_radius` {#player_set_chunk_radius}

```c
bool (*player_set_chunk_radius)(PierPlayerSel sel, int32_t radius);
```

把玩家的区块视距设为 `radius`。Player::setChunkRadius。

- 调用形式：`api->player_set_chunk_radius(sel, radius)`
- 参数：
    - sel : `PierPlayerSel`
    - radius : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 55 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetChunkRadius`](../go/player.md#Player.SetChunkRadius)、[`Raw.PlayerSetChunkRadius`](../go/raw.md#Raw.PlayerSetChunkRadius)
    - Zig：[`Player.setChunkRadius`](../zig/player.md#Player.setChunkRadius)

### `player_set_enchantment_seed` {#player_set_enchantment_seed}

```c
bool (*player_set_enchantment_seed)(PierPlayerSel sel, int32_t seed);
```

设置玩家附魔台选项的种子。Player::setEnchantmentSeed。

- 调用形式：`api->player_set_enchantment_seed(sel, seed)`
- 参数：
    - sel : `PierPlayerSel`
    - seed : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 56 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetEnchantmentSeed`](../go/player.md#Player.SetEnchantmentSeed)、[`Raw.PlayerSetEnchantmentSeed`](../go/raw.md#Raw.PlayerSetEnchantmentSeed)
    - Zig：[`Player.setEnchantmentSeed`](../zig/player.md#Player.setEnchantmentSeed)

### `player_register_tracked_boss` {#player_register_tracked_boss}

```c
bool (*player_register_tracked_boss)(PierPlayerSel sel, PierActorId boss);
```

向玩家显示实体 `boss` 的 Boss 血条。Player::registerTrackedBoss。

- 调用形式：`api->player_register_tracked_boss(sel, boss)`
- 参数：
    - sel : `PierPlayerSel`
    - boss : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 57 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.RegisterTrackedBoss`](../go/player.md#Player.RegisterTrackedBoss)、[`Raw.PlayerRegisterTrackedBoss`](../go/raw.md#Raw.PlayerRegisterTrackedBoss)
    - Zig：[`Player.registerTrackedBoss`](../zig/player.md#Player.registerTrackedBoss)

### `player_unregister_tracked_boss` {#player_unregister_tracked_boss}

```c
bool (*player_unregister_tracked_boss)(PierPlayerSel sel, PierActorId boss);
```

对玩家隐藏实体 `boss` 的 Boss 血条。Player::unRegisterTrackedBoss。

- 调用形式：`api->player_unregister_tracked_boss(sel, boss)`
- 参数：
    - sel : `PierPlayerSel`
    - boss : `PierActorId`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 58 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.UnregisterTrackedBoss`](../go/player.md#Player.UnregisterTrackedBoss)、[`Raw.PlayerUnregisterTrackedBoss`](../go/raw.md#Raw.PlayerUnregisterTrackedBoss)
    - Zig：[`Player.unregisterTrackedBoss`](../zig/player.md#Player.unregisterTrackedBoss)

### `player_play_emote` {#player_play_emote}

```c
bool (*player_play_emote)(PierPlayerSel sel, PierStr piece_id);
```

播放部件 id 为 `piece_id` 的表情。Player::playEmote。

- 调用形式：`api->player_play_emote(sel, piece_id)`
- 参数：
    - sel : `PierPlayerSel`
    - piece_id : `PierStr`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 59 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.PlayEmote`](../go/player.md#Player.PlayEmote)、[`Raw.PlayerPlayEmote`](../go/raw.md#Raw.PlayerPlayEmote)
    - Zig：[`Player.playEmote`](../zig/player.md#Player.playEmote)

### `player_resend_all_chunks` {#player_resend_all_chunks}

```c
bool (*player_resend_all_chunks)(PierPlayerSel sel);
```

把玩家周围的所有区块重新发送一遍。Player::resendAllChunks。

- 调用形式：`api->player_resend_all_chunks(sel)`
- 参数：
    - sel : `PierPlayerSel`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 60 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.ResendAllChunks`](../go/player.md#Player.ResendAllChunks)、[`Raw.PlayerResendAllChunks`](../go/raw.md#Raw.PlayerResendAllChunks)
    - Zig：[`Player.resendAllChunks`](../zig/player.md#Player.resendAllChunks)

### `player_open_inventory` {#player_open_inventory}

```c
bool (*player_open_inventory)(PierPlayerSel sel);
```

打开玩家的物品栏界面。Player::openInventory。

- 调用形式：`api->player_open_inventory(sel)`
- 参数：
    - sel : `PierPlayerSel`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 61 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.OpenInventory`](../go/player.md#Player.OpenInventory)、[`Raw.PlayerOpenInventory`](../go/raw.md#Raw.PlayerOpenInventory)
    - Zig：[`Player.openInventory`](../zig/player.md#Player.openInventory)

### `player_sidebar_set` {#player_sidebar_set}

```c
bool (*player_sidebar_set)(PierPlayerSel sel, PierStr spec);
```

只向这名玩家显示一个侧边栏。`spec` 依次是计分项名、标题，然后每行一条，用换行分隔。

- 调用形式：`api->player_sidebar_set(sel, spec)`
- 参数：
    - sel : `PierPlayerSel`
    - spec : `PierStr`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 62 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SidebarSet`](../go/player.md#Player.SidebarSet)、[`Raw.PlayerSidebarSet`](../go/raw.md#Raw.PlayerSidebarSet)
    - Zig：[`Player.sidebarSet`](../zig/player.md#Player.sidebarSet)

### `player_sidebar_clear` {#player_sidebar_clear}

```c
bool (*player_sidebar_clear)(PierPlayerSel sel, PierStr objective);
```

移除 player_sidebar_set 向这名玩家显示的侧边栏计分项 `objective`。

- 调用形式：`api->player_sidebar_clear(sel, objective)`
- 参数：
    - sel : `PierPlayerSel`
    - objective : `PierStr`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 63 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SidebarClear`](../go/player.md#Player.SidebarClear)、[`Raw.PlayerSidebarClear`](../go/raw.md#Raw.PlayerSidebarClear)
    - Zig：[`Player.sidebarClear`](../zig/player.md#Player.sidebarClear)

### `player_stop_sleeping` {#player_stop_sleeping}

```c
bool (*player_stop_sleeping)(PierPlayerSel sel, bool forceful);
```

叫醒玩家，`forceful` 时强制叫醒；玩家没在睡觉时返回 false。Player::stopSleepInBed。

- 调用形式：`api->player_stop_sleeping(sel, forceful)`
- 参数：
    - sel : `PierPlayerSel`
    - forceful : `bool`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 64 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.StopSleeping`](../go/player.md#Player.StopSleeping)、[`Raw.PlayerStopSleeping`](../go/raw.md#Raw.PlayerStopSleeping)
    - Zig：[`Player.stopSleeping`](../zig/player.md#Player.stopSleeping)

### `player_cause_exhaustion` {#player_cause_exhaustion}

```c
bool (*player_cause_exhaustion)(PierPlayerSel sel, double amount);
```

增加 `amount` 点饥饿消耗，`amount` 为正数。Player::causeFoodExhaustion。

- 调用形式：`api->player_cause_exhaustion(sel, amount)`
- 参数：
    - sel : `PierPlayerSel`
    - amount : `double`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 65 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.CauseExhaustion`](../go/player.md#Player.CauseExhaustion)、[`Raw.PlayerCauseExhaustion`](../go/raw.md#Raw.PlayerCauseExhaustion)
    - Zig：[`Player.causeExhaustion`](../zig/player.md#Player.causeExhaustion)

### `player_sync_abilities` {#player_sync_abilities}

```c
bool (*player_sync_abilities)(PierPlayerSel sel);
```

向此玩家同步当前的能力层和权限。

- 调用形式：`api->player_sync_abilities(sel)`
- 参数：
    - sel : `PierPlayerSel`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 66 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SyncAbilities`](../go/player.md#Player.SyncAbilities)、[`Raw.PlayerSyncAbilities`](../go/raw.md#Raw.PlayerSyncAbilities)
    - Zig：[`Player.syncAbilities`](../zig/player.md#Player.syncAbilities)

### `player_eat` {#player_eat}

```c
bool (*player_eat)(PierPlayerSel sel, PierStr item_snbt);
```

让玩家获得物品 `item_snbt` 的食物值。Player::eat。

- 调用形式：`api->player_eat(sel, item_snbt)`
- 参数：
    - sel : `PierPlayerSel`
    - item_snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 67 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.Eat`](../go/player.md#Player.Eat)、[`Raw.PlayerEat`](../go/raw.md#Raw.PlayerEat)
    - Zig：[`Player.eat`](../zig/player.md#Player.eat)

### `player_set_permission_level` {#player_set_permission_level}

```c
bool (*player_set_permission_level)(PierPlayerSel sel, int32_t level);
```

设置权限等级：0 Visitor、1 Member、2 Operator、3 Custom。先 LayeredAbilities::setPlayerPermissions，再发一个 UpdateAbilitiesPacket；PIER_PPROP_PERMISSION_LEVEL 读取它。客户端构建在玩家完成进入之前拒绝，和 player_set_ability 一样。

- 调用形式：`api->player_set_permission_level(sel, level)`
- 参数：
    - sel : `PierPlayerSel`
    - level : `int32_t`
- 返回值类型：`bool`
- 所在分节：§B 玩家管理（`§B player management`）
- 表内序号：第 68 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetPermissionLevel`](../go/player.md#Player.SetPermissionLevel)、[`Raw.PlayerSetPermissionLevel`](../go/raw.md#Raw.PlayerSetPermissionLevel)
    - Zig：[`Player.setPermissionLevel`](../zig/player.md#Player.setPermissionLevel)

### `player_send_message_typed` {#player_send_message_typed}

```c
bool (*player_send_message_typed)(PierPlayerSel sel, PierStr msg, int32_t type);
```

!!! note "分组说明"

    给一名玩家发送指定 `TextPacketType` 的消息（追加的槽位，受 `struct_size` 约束）。`type` 是 `TextPacketType` 的值：0 Raw · 1 Chat · 2 Translate · 3 Popup · 4 JukeboxPopup · 5 Tip · 6 SystemMessage · 7 Whisper · 8 Announcement · 9 TextObjectWhisper · 10 TextObject · 11 TextObjectAnnouncement。超出范围时按 Raw 处理。消息体只有一个字符串（和 LSE 的 tell 一样）：需要作者或参数的类型（Chat、Whisper、Translate）收到的是纯文本。普通的 `player_send_message` 仍然是发 Raw 或 Chat 消息的便捷路径。

- 调用形式：`api->player_send_message_typed(sel, msg, type)`
- 参数：
    - sel : `PierPlayerSel`
    - msg : `PierStr`
    - type : `int32_t`
- 返回值类型：`bool`
- 所在分节：§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息（`§I NBT binary, KvDb (thread-safe), system & server info`）
- 表内序号：第 190 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SendMessageTyped`](../go/player.md#Player.SendMessageTyped)、[`Raw.PlayerSendMessageTyped`](../go/raw.md#Raw.PlayerSendMessageTyped)
    - Zig：[`Player.tell`](../zig/player.md#Player.tell)

### `player_get_carried_item` {#player_get_carried_item}

```c
bool (*player_get_carried_item)(PierPlayerSel sel, void* ctx, PierStrSink sink);
```

- 调用形式：`api->player_get_carried_item(sel, ctx, sink)`
- 参数：
    - sel : `PierPlayerSel`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：玩家：装备、冷却、网络（专用函数）（`Player: equipment, cooldown, network (dedicated fns)`）
- 表内序号：第 201 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.CarriedItem`](../go/player.md#Player.CarriedItem)、[`Raw.PlayerGetCarriedItem`](../go/raw.md#Raw.PlayerGetCarriedItem)
    - Zig：[`Player.carriedItem`](../zig/player.md#Player.carriedItem)

### `player_get_item` {#player_get_item}

```c
bool (*player_get_item)(PierPlayerSel sel, int32_t slot, void* ctx, PierStrSink sink);
```

- 调用形式：`api->player_get_item(sel, slot, ctx, sink)`
- 参数：
    - sel : `PierPlayerSel`
    - slot : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：玩家：装备、冷却、网络（专用函数）（`Player: equipment, cooldown, network (dedicated fns)`）
- 表内序号：第 202 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.InventoryItem`](../go/player.md#Player.InventoryItem)、[`Raw.PlayerGetItem`](../go/raw.md#Raw.PlayerGetItem)
    - Zig：[`Player.item`](../zig/player.md#Player.item)

### `player_set_item` {#player_set_item}

```c
bool (*player_set_item)(PierPlayerSel sel, int32_t slot, PierStr item_snbt);
```

- 调用形式：`api->player_set_item(sel, slot, item_snbt)`
- 参数：
    - sel : `PierPlayerSel`
    - slot : `int32_t`
    - item_snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：玩家：装备、冷却、网络（专用函数）（`Player: equipment, cooldown, network (dedicated fns)`）
- 表内序号：第 203 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetInventoryItem`](../go/player.md#Player.SetInventoryItem)、[`Raw.PlayerSetItem`](../go/raw.md#Raw.PlayerSetItem)
    - Zig：[`Player.setItem`](../zig/player.md#Player.setItem)

### `player_get_equipment` {#player_get_equipment}

```c
bool (*player_get_equipment)(PierPlayerSel sel, void* ctx, PierStrSink sink);
```

全部装备，以 SNBT `[{slot, item_snbt},…]` 给出。`slot`：0 为主手，1 为副手，2 到 5 为盔甲。

- 调用形式：`api->player_get_equipment(sel, ctx, sink)`
- 参数：
    - sel : `PierPlayerSel`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：玩家：装备、冷却、网络（专用函数）（`Player: equipment, cooldown, network (dedicated fns)`）
- 表内序号：第 204 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.Equipment`](../go/player.md#Player.Equipment)、[`Raw.PlayerGetEquipment`](../go/raw.md#Raw.PlayerGetEquipment)
    - Zig：[`Player.equipment`](../zig/player.md#Player.equipment)

### `player_get_cooldown` {#player_get_cooldown}

```c
int32_t (*player_get_cooldown)(PierPlayerSel sel, PierStr item_name);
```

一个物品的冷却还剩多少刻（不在冷却中或者玩家不在线时为 -1）。

- 调用形式：`api->player_get_cooldown(sel, item_name)`
- 参数：
    - sel : `PierPlayerSel`
    - item_name : `PierStr`
- 返回值类型：`int32_t`
- 所在分节：玩家：装备、冷却、网络（专用函数）（`Player: equipment, cooldown, network (dedicated fns)`）
- 表内序号：第 205 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.Cooldown`](../go/player.md#Player.Cooldown)、[`Raw.PlayerGetCooldown`](../go/raw.md#Raw.PlayerGetCooldown)
    - Zig：[`Player.cooldown`](../zig/player.md#Player.cooldown)

### `player_start_cooldown` {#player_start_cooldown}

```c
bool (*player_start_cooldown)(PierPlayerSel sel, PierStr item_name, int32_t ticks);
```

- 调用形式：`api->player_start_cooldown(sel, item_name, ticks)`
- 参数：
    - sel : `PierPlayerSel`
    - item_name : `PierStr`
    - ticks : `int32_t`
- 返回值类型：`bool`
- 所在分节：玩家：装备、冷却、网络（专用函数）（`Player: equipment, cooldown, network (dedicated fns)`）
- 表内序号：第 206 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SetCooldown`](../go/player.md#Player.SetCooldown)、[`Player.StartCooldown`](../go/player.md#Player.StartCooldown)、[`Raw.PlayerStartCooldown`](../go/raw.md#Raw.PlayerStartCooldown)
    - Zig：[`Player.startCooldown`](../zig/player.md#Player.startCooldown)、[`Player.setCooldown`](../zig/player.md#Player.setCooldown)

### `player_get_network_status` {#player_get_network_status}

```c
bool (*player_get_network_status)(PierPlayerSel sel, void* ctx, PierStrSink sink);
```

- 调用形式：`api->player_get_network_status(sel, ctx, sink)`
- 参数：
    - sel : `PierPlayerSel`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：玩家：装备、冷却、网络（专用函数）（`Player: equipment, cooldown, network (dedicated fns)`）
- 表内序号：第 207 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.NetworkDetail`](../go/player.md#Player.NetworkDetail)、[`Raw.PlayerGetNetworkStatus`](../go/raw.md#Raw.PlayerGetNetworkStatus)
    - Zig：[`Player.networkDetail`](../zig/player.md#Player.networkDetail)

### `player_send_title` {#player_send_title}

```c
bool (*player_send_title)(
    PierPlayerSel sel, int32_t type, PierStr text, int32_t fade_in_ticks,
    int32_t stay_ticks, int32_t fade_out_ticks);
```

- 调用形式：`api->player_send_title(sel, type, text, fade_in_ticks, stay_ticks, fade_out_ticks)`
- 参数：
    - sel : `PierPlayerSel`
    - type : `int32_t`
    - text : `PierStr`
    - fade_in_ticks : `int32_t`
    - stay_ticks : `int32_t`
    - fade_out_ticks : `int32_t`
- 返回值类型：`bool`
- 所在分节：标题（`Titles`）
- 表内序号：第 255 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.SendTitle`](../go/player.md#Player.SendTitle)、[`Raw.PlayerSendTitle`](../go/raw.md#Raw.PlayerSendTitle)
    - Zig：[`Player.sendTitle`](../zig/player.md#Player.sendTitle)

### `player_conn_id` {#player_conn_id}

```c
uint64_t (*player_conn_id)(PierPlayerSel who);
```

这名玩家的连接 id，和数据包拦截器在数据包上下文里看到的是同一个数。

数据包回调手里只有 `conn_id`，没有玩家，所以没有这个槽位就没法按玩家改写发出的数据包。比如锁定天空的颜色，需要知道这个连接上的人在哪个维度，也就需要知道这个人是谁。

另一种做法是定时发包覆盖服务器发出的包，这样做是错的：服务器发的是真实时间，模组发的是锁定的时间，两种包交错到达，客户端的天空就在两者之间闪烁。正确的做法是改写，而改写需要这个槽位。

返回连接 id；玩家不在线，或者拿不到它的网络标识时返回 0。

纯追加：`PIER_ABI_VERSION` 不变，由 `struct_size` 把关。

- 调用形式：`api->player_conn_id(who)`
- 参数：
    - who : `PierPlayerSel`
- 返回值类型：`uint64_t`
- 所在分节：同工具链快速通道，追加的槽位，受 `struct_size` 约束（`Same-toolchain fast lane, appended and struct_size-gated.`）
- 表内序号：第 279 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.ConnID`](../go/player.md#Player.ConnID)、[`Raw.PlayerConnId`](../go/raw.md#Raw.PlayerConnId)
    - Zig：[`Player.connId`](../zig/player.md#Player.connId)

### `player_execute_command` {#player_execute_command}

```c
bool (*player_execute_command)(PierPlayerSel sel, PierStr cmd, void* ctx,
                               PierCmdOutputSink sink);
```

以一个在线玩家的身份运行一条命令，并通过 `sink` 收集它输出的内容，做法和 `execute_command` 对控制台所做的一样。只能在服务器线程调用。

命令的来源是这个玩家：`@s` 是他，相对坐标是他的位置，引擎看到的权限等级是他自己的，不是控制台的。`cmd` 是不带斜杠的命令；开头的一个斜杠会被接受并去掉，因为玩家就是这样输入的。

`sink` 只调用一次，带着成功标志和输出文字，命令成功或被引擎拒绝都一样；`sink` 为空则丢弃输出。玩家不在线或世界还没就绪时返回 false，并且不调用 `sink`：这表示宿主没有运行命令，和命令执行失败不是一回事。

- 调用形式：`api->player_execute_command(sel, cmd, ctx, sink)`
- 参数：
    - sel : `PierPlayerSel`
    - cmd : `PierStr`
    - ctx : `void*`
    - sink : `PierCmdOutputSink`
- 返回值类型：`bool`
- 所在分节：以玩家身份执行命令（`Commands as a player`）
- 表内序号：第 298 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Player.ExecuteCommand`](../go/player.md#Player.ExecuteCommand)
    - Zig：[`Player.executeCommand`](../zig/player.md#Player.executeCommand)

### `player_send_time_scale` {#player_send_time_scale}

```c
bool (*player_send_time_scale)(PierPlayerSel player, float scale);
```

向选中玩家发送一次 SimTimeScale 世界事件，不改变服务器计时器或玩家能力。

- 调用形式：`api->player_send_time_scale(player, scale)`
- 参数：
    - player : `PierPlayerSel`
    - scale : `float`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 350 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.PlayerSendTimeScale`](../go/raw.md#Raw.PlayerSendTimeScale)

### `player_view_mode` {#player_view_mode}

```c
bool (*player_view_mode)(PierPlayerSel player, int32_t mode);
```

仅改变客户端显示的游戏模式。传入 -1 恢复服务端模式并重新同步玩家能力。

- 调用形式：`api->player_view_mode(player, mode)`
- 参数：
    - player : `PierPlayerSel`
    - mode : `int32_t`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 361 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.PlayerViewMode`](../go/raw.md#Raw.PlayerViewMode)

### `player_create_replica` {#player_create_replica}

```c
uint64_t (*player_create_replica)(PierModHandle mod, PierPlayerSel viewer, PierPlayerSel source);
```

向观察者显示仅存在于其客户端的玩家替身。替身使用新的身份标识，并带有来源玩家的外观和皮肤。返回归模组所有的句柄，失败返回零。

- 调用形式：`api->player_create_replica(mod, viewer, source)`
- 参数：
    - mod : `PierModHandle`
    - viewer : `PierPlayerSel`
    - source : `PierPlayerSel`
- 返回值类型：`uint64_t`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 362 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.PlayerCreateReplica`](../go/raw.md#Raw.PlayerCreateReplica)

### `player_remove_replica` {#player_remove_replica}

```c
bool (*player_remove_replica)(PierModHandle mod, uint64_t id);
```

移除由当前模组创建的替身。观察者离线时也会释放其句柄。

- 调用形式：`api->player_remove_replica(mod, id)`
- 参数：
    - mod : `PierModHandle`
    - id : `uint64_t`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 363 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.PlayerRemoveReplica`](../go/raw.md#Raw.PlayerRemoveReplica)

### `player_show_block` {#player_show_block}

```c
bool (*player_show_block)(PierPlayerSel sel, int32_t x, int32_t y, int32_t z, PierStr block);
```

只对这个玩家，在他所在维度的 x y z 处显示方块 `block`（如 "minecraft:barrier" 这样的 id）；世界本身和其他玩家
 看到的仍是真实方块。`block` 为空时重新显示真实方块。客户端会一直显示收到的方块，直到那个方块变化或所在区块
 被重新发送，所以挪动显示位置的调用方要把旧位置恢复回来。玩家不在线、id 未知、或本版本构造的数据包格式不同时
 返回 false。仅限服务器线程。

- 调用形式：`api->player_show_block(sel, x, y, z, block)`
- 参数：
    - sel : `PierPlayerSel`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - block : `PierStr`
- 返回值类型：`bool`
- 所在分节：调用方 mod 自己的目录。线程安全。（`The calling mod's own directories. Thread-safe.`）
- 表内序号：第 397 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.PlayerShowBlock`](../go/raw.md#Raw.PlayerShowBlock)

### `player_set_input_lock` {#player_set_input_lock}

```c
bool (*player_set_input_lock)(PierPlayerSel sel, int32_t input, bool locked);
```

锁住或放开玩家自己的一组输入（PIER_INPUT_* 的值），效果与 /inputpermission 相同。锁由服务器保管，并告知客户端。两组输入都包含的动作，要等两组都放开才会放开。用 PIER_PPROP_INPUT_LOCKS 读取哪些被锁住。玩家不在线或者分组未知时返回 false。只能在服务器线程调用。

- 调用形式：`api->player_set_input_lock(sel, input, locked)`
- 参数：
    - sel : `PierPlayerSel`
    - input : `int32_t`
    - locked : `bool`
- 返回值类型：`bool`
- 所在分节：ABI v3 发布之后追加的槽位（`Added since ABI v3 was released.`）
- 表内序号：第 400 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Raw.PlayerSetInputLock`](../go/raw.md#Raw.PlayerSetInputLock)

## `PierPlayerNumProp` {#PierPlayerNumProp}

`player_get_num` / `player_set_num` 的键。(G) 表示只能读，(S) 表示可以写。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_PPROP_GAME_TYPE"></span>`PIER_PPROP_GAME_TYPE` | `0` | (G) `Player::getPlayerGameType`；写入用 `player_set_gamemode` |
| <span id="PIER_PPROP_LEVEL"></span>`PIER_PPROP_LEVEL` | `1` | (S) 属性 `Player::LEVEL()` |
| <span id="PIER_PPROP_EXPERIENCE"></span>`PIER_PPROP_EXPERIENCE` | `2` | (S) 属性 `Player::EXPERIENCE()`（经验条进度，0 到 1） |
| <span id="PIER_PPROP_HUNGER"></span>`PIER_PPROP_HUNGER` | `3` | (S) 属性 `Player::HUNGER()` |
| <span id="PIER_PPROP_SATURATION"></span>`PIER_PPROP_SATURATION` | `4` | (S) 属性 `Player::SATURATION()` |
| <span id="PIER_PPROP_EXHAUSTION"></span>`PIER_PPROP_EXHAUSTION` | `5` | (S) 属性 `Player::EXHAUSTION()` |
| <span id="PIER_PPROP_XP_NEEDED_NEXT_LEVEL"></span>`PIER_PPROP_XP_NEEDED_NEXT_LEVEL` | `6` | (G) `Player::getXpNeededForNextLevel` |
| <span id="PIER_PPROP_LUCK"></span>`PIER_PPROP_LUCK` | `7` | (G) `Player::getLuck` |
| <span id="PIER_PPROP_SELECTED_SLOT"></span>`PIER_PPROP_SELECTED_SLOT` | `8` | （G）Player::getSelectedItemSlot；写入用 player_set_selected_slot。 |
| <span id="PIER_PPROP_IS_OPERATOR"></span>`PIER_PPROP_IS_OPERATOR` | `9` | (G) `Player::isOperator` |
| <span id="PIER_PPROP_CAN_USE_OPERATOR_BLOCKS"></span>`PIER_PPROP_CAN_USE_OPERATOR_BLOCKS` | `10` | (G) `Player::canUseOperatorBlocks` |
| <span id="PIER_PPROP_IS_FLYING"></span>`PIER_PPROP_IS_FLYING` | `11` | (G) `Player::isFlying` |
| <span id="PIER_PPROP_CAN_JUMP"></span>`PIER_PPROP_CAN_JUMP` | `12` | (G) `Player::canJump` |
| <span id="PIER_PPROP_IS_EMOTING"></span>`PIER_PPROP_IS_EMOTING` | `13` | (G) `Player::isEmoting` |
| <span id="PIER_PPROP_IS_IN_RAID"></span>`PIER_PPROP_IS_IN_RAID` | `14` | (G) 玩家的脚下位置是否落在进行中的袭击范围内。 |
| <span id="PIER_PPROP_IS_HURT"></span>`PIER_PPROP_IS_HURT` | `15` | (G) `Player::isHurt` |
| <span id="PIER_PPROP_IS_SCOPING"></span>`PIER_PPROP_IS_SCOPING` | `16` | (G) `Player::isScoping` |
| <span id="PIER_PPROP_CAN_SLEEP"></span>`PIER_PPROP_CAN_SLEEP` | `17` | (G) `Player::canSleep` |
| <span id="PIER_PPROP_HAS_RESPAWN_POSITION"></span>`PIER_PPROP_HAS_RESPAWN_POSITION` | `18` | (G) `Player::hasRespawnPosition` |
| <span id="PIER_PPROP_CLIENT_SUB_ID"></span>`PIER_PPROP_CLIENT_SUB_ID` | `19` | (G) `Player::getClientSubId` |
| <span id="PIER_PPROP_CAN_USE_ABILITY"></span>`PIER_PPROP_CAN_USE_ABILITY` | `20` | （G）Player::canUseAbility 需要能力编号：请用 player_can_use_ability。 |
| <span id="PIER_PPROP_DIRECTION"></span>`PIER_PPROP_DIRECTION` | `21` | (G) `Player::getDirection`（0=南，1=西，2=北，3=东） |
| <span id="PIER_PPROP_CHUNK_RADIUS"></span>`PIER_PPROP_CHUNK_RADIUS` | `22` | (G) `Player::getChunkRadius` |
| <span id="PIER_PPROP_NETWORK_RTT"></span>`PIER_PPROP_NETWORK_RTT` | `23` | (G) `getNetworkStatus().mPing`（毫秒） |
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
| <span id="PIER_PPROP_IS_INITIALIZED"></span>`PIER_PPROP_IS_INITIALIZED` | `36` | (G) `Player::isPlayerInitialized`；模拟玩家读到 1 |
| <span id="PIER_PPROP_IS_SLEEPING"></span>`PIER_PPROP_IS_SLEEPING` | `37` | (G) `Player::isSleeping` |
| <span id="PIER_PPROP_IS_SIMULATED"></span>`PIER_PPROP_IS_SIMULATED` | `38` | (G) `Actor::isSimulatedPlayer` |
| <span id="PIER_PPROP_ITEM_USE_DURATION"></span>`PIER_PPROP_ITEM_USE_DURATION` | `39` | (G) `Player::getItemUseDuration`，单位为刻 |
| <span id="PIER_PPROP_XP_EARNED_AT_LEVEL"></span>`PIER_PPROP_XP_EARNED_AT_LEVEL` | `40` | (G) `Player::getXpEarnedAtCurrentLevel` |
| <span id="PIER_PPROP_CAN_FLY"></span>`PIER_PPROP_CAN_FLY` | `41` | (G) `Actor::canFly` |
| <span id="PIER_PPROP_INPUT_LOCKS"></span>`PIER_PPROP_INPUT_LOCKS` | `42` | （只读）服务器锁住的 PIER_INPUT_* 分组，第 n 位对应分组 n；用 player_set_input_lock 写入 |

## `PierPlayerStrProp` {#PierPlayerStrProp}

`player_get_str` 的键。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_PSTR_REAL_NAME"></span>`PIER_PSTR_REAL_NAME` | `0` | 取自 `Player::getRealName` |
| <span id="PIER_PSTR_UUID"></span>`PIER_PSTR_UUID` | `1` | 取自 `Player::getUuid().asString()` |
| <span id="PIER_PSTR_XUID"></span>`PIER_PSTR_XUID` | `2` | 取自 `Player::getXuid` |
| <span id="PIER_PSTR_IP_AND_PORT"></span>`PIER_PSTR_IP_AND_PORT` | `3` | 取自 `Player::getIPAndPort` |
| <span id="PIER_PSTR_LOCALE_CODE"></span>`PIER_PSTR_LOCALE_CODE` | `4` | 取自 `Player::getLocaleCode` |
| <span id="PIER_PSTR_NAME_TAG"></span>`PIER_PSTR_NAME_TAG` | `5` | 取自 `Actor::getNameTag`（显示名） |
| <span id="PIER_PSTR_LAST_DEATH_POS"></span>`PIER_PSTR_LAST_DEATH_POS` | `6` | SNBT `{x,y,z}`；没有时为 `""` |
| <span id="PIER_PSTR_LAST_DEATH_DIMENSION"></span>`PIER_PSTR_LAST_DEATH_DIMENSION` | `7` | 维度 id，以字符串表示 |
| <span id="PIER_PSTR_NETWORK_STATUS"></span>`PIER_PSTR_NETWORK_STATUS` | `8` | SNBT `{ping,avg_ping,packet_loss,max_ping}` |
| <span id="PIER_PSTR_PLATFORM_ONLINE_ID"></span>`PIER_PSTR_PLATFORM_ONLINE_ID` | `9` | 取自 `Player::getPlatformOnlineId` |
| <span id="PIER_PSTR_RESPAWN_POS"></span>`PIER_PSTR_RESPAWN_POS` | `10` | 以 SNBT `{x,y,z,dim}` 返回预计重生位置。玩家未设置个人重生点时使用世界出生点，见 `PIER_PPROP_HAS_RESPAWN_POSITION`。 |
| <span id="PIER_PSTR_SELECTED_ITEM"></span>`PIER_PSTR_SELECTED_ITEM` | `11` | `Player::getSelectedItem`，物品 SNBT |
| <span id="PIER_PSTR_DEVICE_MODEL"></span>`PIER_PSTR_DEVICE_MODEL` | `12` | `ConnectionRequest::getDeviceModel`；没有连接请求的玩家读取失败 |
| <span id="PIER_PSTR_PERSONAL_SPAWN"></span>`PIER_PSTR_PERSONAL_SPAWN` | `13` | 玩家自己的原始重生点，没有时为空；不是世界的后备出生点。 |

## `PIER_INPUT_*` {#PIER_INPUT_CAMERA-group}

player_set_input_lock：玩家自己的哪一组输入，按引擎的分组。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_INPUT_CAMERA"></span>`PIER_INPUT_CAMERA` | `1` |  |
| <span id="PIER_INPUT_MOVEMENT"></span>`PIER_INPUT_MOVEMENT` | `2` | 4 到 8 合在一起 |
| <span id="PIER_INPUT_LATERAL_MOVEMENT"></span>`PIER_INPUT_LATERAL_MOVEMENT` | `4` |  |
| <span id="PIER_INPUT_SNEAK"></span>`PIER_INPUT_SNEAK` | `5` | 也包括飞行时下降 |
| <span id="PIER_INPUT_JUMP"></span>`PIER_INPUT_JUMP` | `6` | 也包括飞行时上升 |
| <span id="PIER_INPUT_MOUNT"></span>`PIER_INPUT_MOUNT` | `7` |  |
| <span id="PIER_INPUT_DISMOUNT"></span>`PIER_INPUT_DISMOUNT` | `8` |  |
| <span id="PIER_INPUT_MOVE_FORWARD"></span>`PIER_INPUT_MOVE_FORWARD` | `9` |  |
| <span id="PIER_INPUT_MOVE_BACKWARD"></span>`PIER_INPUT_MOVE_BACKWARD` | `10` |  |
| <span id="PIER_INPUT_MOVE_LEFT"></span>`PIER_INPUT_MOVE_LEFT` | `11` |  |
| <span id="PIER_INPUT_MOVE_RIGHT"></span>`PIER_INPUT_MOVE_RIGHT` | `12` |  |
