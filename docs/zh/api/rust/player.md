# levilamina::game::player · 玩家

玩家由选择器寻址，并在每次调用时重新解析。

# 只能用 xuid 作为身份键

当 `PlayerSel::Name` 在宿主侧找不到账户名时，会退回到可被其他模组修改的显示名。玩家把显示名改成某个离线玩家的账户名，就能把所有按名称进行的调用重定向到自己。权限、经济和所有权判断都使用 [`Player::by_xuid`](player.md#Player.by_xuid)；原因见 [`crate::game::selector`](player.md) 的模块说明。

# 玩家也是实体

[`Player::as_entity`](player.md#Player.as_entity) 通过 `player_resolve` 获取 `ActorUniqueID`，随后即可使用完整的 [`crate::game::entity::Entity`](entity.md#Entity) API。两组 API 互为补充：库存、能力位、称号和踢出等玩家专属功能在这里，生命值、传送和标签等实体通用功能则在实体 API 中。

## 函数 {#functions}

### `game::selector::dimension_selector` {#fn.dimension_selector}

```rust
pub fn dimension_selector(dim: i32) -> Option<String>
```

命令文本中使用的维度名称，例如 `execute in <sel> run ...`。

三个原版维度使用固定名称。自定义维度（ID 大于等于 3）的名称来自 [`crate::game::dimensions::list`](dimensions.md#fn.list)，因此会多经过一次 ABI 调用，速度也慢于原版维度分支。

返回 `None` 表示该维度没有可用的选择器：ID 为负数，或维度尚未注册。
不能用 `dim.to_string()` 作为回退：`execute in 3` 不是有效命令，最终只会让引擎侧组装的命令失败，而且错误信息也无法说明问题出在这里。

- 参数：
    - dim : `i32`
- 返回值类型：`Option<String>`
- 对应槽位：[`md_list_dimensions`](../cpp/dimensions.md#md_list_dimensions)

## `Player` {#Player}

```rust
pub struct Player {
    // private fields
}
```

一名玩家。它只存着选择器，不存指针。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Hash`、`Display`、`From`、`CommandValue`

### `Player::by_name` {#Player.by_name}

```rust
pub fn by_name(name: impl Into<String>) -> Player
```

按名字指定。这会经过显示名的回退，所以认人要用 [`Player::by_xuid`](player.md#Player.by_xuid)。

- 参数：
    - name : `impl Into<String>`
- 返回值类型：`Player`

### `Player::by_xuid` {#Player.by_xuid}

```rust
pub fn by_xuid(xuid: impl Into<String>) -> Player
```

按 xuid 指定：唯一，伪造不了，玩家自己也改不了。

- 参数：
    - xuid : `impl Into<String>`
- 返回值类型：`Player`

### `Player::by_uuid` {#Player.by_uuid}

```rust
pub fn by_uuid(uuid: impl Into<String>) -> Player
```

使用引擎 UUID 创建玩家选择器。

- 参数：
    - uuid : `impl Into<String>`
- 返回值类型：`Player`

### `Player::from_sel` {#Player.from_sel}

```rust
pub fn from_sel(sel: PlayerSel) -> Player
```

使用已有的选择器创建玩家句柄。

- 参数：
    - sel : `PlayerSel`
- 返回值类型：`Player`

### `Player::sel` {#Player.sel}

```rust
pub fn sel(&self) -> &PlayerSel
```

返回此玩家句柄使用的选择器。

- 返回值类型：`&PlayerSel`

### `Player::list` {#Player.list}

```rust
pub fn list() -> Vec<PlayerInfo>
```

在线玩家的列表。

宿主每个玩家输出一段 SNBT。解析不了的条目会被跳过并记一条警告，不会让整张表变空：一条坏数据不应该让「服务器上有谁」变得答不上来。每个 ABI v2 宿主都提供 `list_players`，服务器和客户端都一样，所以列表为空就表示没有人在线。

- 返回值类型：`Vec<PlayerInfo>`
- 对应槽位：[`list_players`](../cpp/player.md#list_players)、[`list_players`](../cpp/player.md#list_players)

### `Player::broadcast` {#Player.broadcast}

```rust
pub fn broadcast(msg: &str) -> Result<()>
```

给每个在线玩家发送一条消息。

- 参数：
    - msg : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`broadcast_message`](../cpp/player.md#broadcast_message)

### `Player::is_online` {#Player.is_online}

```rust
pub fn is_online(&self) -> bool
```

这个选择器当前能不能解析到某个人。每个 ABI v2 宿主都提供 `player_resolve`，服务器和客户端都一样，所以这里的 false 表示没有人对得上，不会是宿主分辨不出来。

- 返回值类型：`bool`
- 对应槽位：[`player_resolve`](../cpp/player.md#player_resolve)

### `Player::as_entity` {#Player.as_entity}

```rust
pub fn as_entity(&self) -> Result<Entity>
```

把玩家当作实体使用，获得 [`Entity`](entity.md#Entity) 的全部能力。

- 返回值类型：`Result<Entity>`
- 对应槽位：[`player_resolve`](../cpp/player.md#player_resolve)

### `Player::num` {#Player.num}

```rust
pub fn num(&self, prop: i32) -> Result<f64>
```

读取一个 `PIER_PPROP_*` 数值属性。

- 参数：
    - prop : `i32`
- 返回值类型：`Result<f64>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::set_num` {#Player.set_num}

```rust
pub fn set_num(&self, prop: i32, v: f64) -> Result<()>
```

写入一个 `PIER_PPROP_*` 数值属性。只有标着 (S) 的才能写。

- 参数：
    - prop : `i32`
    - v : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Player::text` {#Player.text}

```rust
pub fn text(&self, prop: i32) -> Result<String>
```

读取一个 `PIER_PSTR_*` 字符串属性。

- 参数：
    - prop : `i32`
- 返回值类型：`Result<String>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::last_death_pos` {#Player.last_death_pos}

```rust
pub fn last_death_pos(&self) -> Result<Option<(PositionF64, i32)>>
```

上一次死亡的位置。从来没死过时返回 `Ok(None)`，因为宿主给的是空字符串。

- 返回值类型：`Result<Option<(PositionF64, i32)>>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::game_type` {#Player.game_type}

```rust
pub fn game_type(&self) -> Result<GameMode>
```

返回玩家的游戏模式。

- 返回值类型：`Result<GameMode>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::permission_level` {#Player.permission_level}

```rust
pub fn permission_level(&self) -> Result<PlayerPermission>
```

返回玩家的权限等级。

- 返回值类型：`Result<PlayerPermission>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::set_level` {#Player.set_level}

```rust
pub fn set_level(&self, level: i32) -> Result<()>
```

设置玩家的经验等级。

- 参数：
    - level : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Player::set_experience` {#Player.set_experience}

```rust
pub fn set_experience(&self, progress: f64) -> Result<()>
```

经验条的进度，从 0 到 1。

- 参数：
    - progress : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Player::set_hunger` {#Player.set_hunger}

```rust
pub fn set_hunger(&self, v: f64) -> Result<()>
```

设置玩家的饥饿值。

- 参数：
    - v : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Player::set_saturation` {#Player.set_saturation}

```rust
pub fn set_saturation(&self, v: f64) -> Result<()>
```

设置玩家的饱和度。

- 参数：
    - v : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Player::set_exhaustion` {#Player.set_exhaustion}

```rust
pub fn set_exhaustion(&self, v: f64) -> Result<()>
```

设置玩家的消耗度。

- 参数：
    - v : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_set_num`](../cpp/player.md#player_set_num)

### `Player::position` {#Player.position}

```rust
pub fn position(&self) -> Result<(PositionF64, i32)>
```

位置。它走的是专用的槽位，没有用属性编号：一次调用就拿到三个坐标和维度，分三次读属性的话，玩家可能在两次调用之间移动了。

- 返回值类型：`Result<(PositionF64, i32)>`
- 对应槽位：[`get_player_position`](../cpp/player.md#get_player_position)、[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::network_status` {#Player.network_status}

```rust
pub fn network_status(&self) -> Result<NetworkStatus>
```

详细的网络状态。

- 返回值类型：`Result<NetworkStatus>`
- 对应槽位：[`player_get_network_status`](../cpp/player.md#player_get_network_status)

### `Player::conn_id` {#Player.conn_id}

```rust
pub fn conn_id(&self) -> Result<u64>
```

这名玩家的连接 id，和数据包拦截器看到的是同一个数。

0 表示不在线，或者拿不到网络标识。在 ABI 上 0 不是有效的连接 id，所以这里如实地把它报告成 `Err`，不交出一个 0。

- 返回值类型：`Result<u64>`
- 对应槽位：[`player_conn_id`](../cpp/player.md#player_conn_id)

### `Player::send_time_scale` {#Player.send_time_scale}

```rust
pub fn send_time_scale(&self, scale: f32) -> Result<()>
```

向此客户端发送模拟时间倍率。传入 1.0 恢复正常速度。飞行速度是独立的浮点型玩家能力。

- 参数：
    - scale : `f32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_send_time_scale`](../cpp/player.md#player_send_time_scale)

### `Player::disconnect` {#Player.disconnect}

```rust
pub fn disconnect(&self, reason: &str) -> Result<()>
```

断开玩家连接，并发送给定原因。

- 参数：
    - reason : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_disconnect`](../cpp/player.md#player_disconnect)

### `Player::execute_command` {#Player.execute_command}

```rust
pub fn execute_command(&self, cmd: &str) -> Result<String>
```

在服务器线程以该玩家的权限运行 `cmd`，返回命令输出。

`@s` 选中该玩家，相对坐标以玩家位置为准。命令开头可以带一个斜杠。这个方法直接调用 LeviLamina 的命令注册器。`ExecutingCommandEvent` 和 `ExecutedCommandEvent` 监听服务器从玩家输入接收的命令，调用这个方法时不会触发它们。

宿主缺少此接口、找不到玩家或世界、命令执行失败时返回错误。执行失败的错误信息包含引擎返回的输出。

- 参数：
    - cmd : `&str`
- 返回值类型：`Result<String>`
- 对应槽位：[`player_execute_command`](../cpp/player.md#player_execute_command)

### `Player::set_gamemode` {#Player.set_gamemode}

```rust
pub fn set_gamemode(&self, mode: GameMode) -> Result<()>
```

设置玩家的游戏模式。

- 参数：
    - mode : `GameMode`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_set_gamemode`](../cpp/player.md#player_set_gamemode)

### `Player::teleport` {#Player.teleport}

```rust
pub fn teleport(&self, dim: i32, x: f64, y: f64, z: f64) -> Result<()>
```

传送。id 为 3 及以上的自定义维度也走这里；维度桥接构造不出对得上的实例时，宿主会让调用失败，不会把人丢进一个对不上的维度。

- 参数：
    - dim : `i32`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_teleport`](../cpp/player.md#player_teleport)

### `Player::act` {#Player.act}

```rust
pub fn act(&self, action: i32, sarg: &str, a: f64, b: f64, c: f64) -> Result<String>
```

执行一个 `PIER_PACT_*` 动作，返回它的输出。

- 参数：
    - action : `i32`
    - sarg : `&str`
    - a : `f64`
    - b : `f64`
    - c : `f64`
- 返回值类型：`Result<String>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::set_ability` {#Player.set_ability}

```rust
pub fn set_ability<V: AbilityValue>(&self, ability: Ability, value: V) -> Result<()>
```

设置一个能力位。

在浮点类的能力上传布尔值不会报错，只会按另一种解释写进去，所以 [`Ability::is_float`](types.md#Ability.is_float) 会先把它拦下来。

- 参数：
    - ability : `Ability`
    - value : `V`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::set_ability_raw` {#Player.set_ability_raw}

```rust
pub fn set_ability_raw(&self, index: i32, value: f64) -> Result<()>
```

按下标设置能力位，用于宿主比这一层新、多出了能力位的情况。

- 参数：
    - index : `i32`
    - value : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::can_use_ability` {#Player.can_use_ability}

```rust
pub fn can_use_ability(&self, ability: Ability) -> Result<bool>
```

判断玩家当前是否获准使用指定能力。

- 参数：
    - ability : `Ability`
- 返回值类型：`Result<bool>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::set_permission_level` {#Player.set_permission_level}

```rust
pub fn set_permission_level(&self, level: PlayerPermission) -> Result<()>
```

设置玩家的权限等级。

- 参数：
    - level : `PlayerPermission`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::stop_sleeping` {#Player.stop_sleeping}

```rust
pub fn stop_sleeping(&self, forceful: bool) -> Result<()>
```

唤醒正在睡觉的玩家；玩家没在睡觉时返回 `Err`。

- 参数：
    - forceful : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::cause_exhaustion` {#Player.cause_exhaustion}

```rust
pub fn cause_exhaustion(&self, amount: f32) -> Result<()>
```

增加食物消耗值，引擎会把它换算成饱和度和饥饿值的损失。

- 参数：
    - amount : `f32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::eat` {#Player.eat}

```rust
pub fn eat(&self, item_snbt: &str) -> Result<()>
```

按一个物品（以物品 SNBT 给出）的食物值让玩家进食。

- 参数：
    - item_snbt : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::set_selected_slot` {#Player.set_selected_slot}

```rust
pub fn set_selected_slot(&self, slot: i32) -> Result<()>
```

根据从零开始的索引选择快捷栏槽位。

- 参数：
    - slot : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::give_item` {#Player.give_item}

```rust
pub fn give_item(&self, item: &ItemStack) -> Result<()>
```

将物品快照的副本交给玩家。

- 参数：
    - item : `&ItemStack`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::set_spawn_point` {#Player.set_spawn_point}

```rust
pub fn set_spawn_point(&self, dim: i32, x: i32, y: i32, z: i32) -> Result<()>
```

在指定维度设置玩家的重生点。

- 参数：
    - dim : `i32`
    - x : `i32`
    - y : `i32`
    - z : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::add_experience` {#Player.add_experience}

```rust
pub fn add_experience(&self, xp: i32) -> Result<()>
```

增加指定数量的经验点数。

- 参数：
    - xp : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::add_levels` {#Player.add_levels}

```rust
pub fn add_levels(&self, levels: i32) -> Result<()>
```

增加指定的经验等级数。

- 参数：
    - levels : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::set_chunk_radius` {#Player.set_chunk_radius}

```rust
pub fn set_chunk_radius(&self, radius: i32) -> Result<()>
```

设置为此玩家请求的区块可视半径。

- 参数：
    - radius : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::set_enchantment_seed` {#Player.set_enchantment_seed}

```rust
pub fn set_enchantment_seed(&self, seed: i32) -> Result<()>
```

设置为此玩家生成附魔选项时使用的种子。

- 参数：
    - seed : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::play_emote` {#Player.play_emote}

```rust
pub fn play_emote(&self, piece_id: &str) -> Result<()>
```

按动作片段 ID 播放表情动作。

- 参数：
    - piece_id : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::resend_all_chunks` {#Player.resend_all_chunks}

```rust
pub fn resend_all_chunks(&self) -> Result<()>
```

请求向客户端重新发送当前可见的区块。

- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::open_inventory` {#Player.open_inventory}

```rust
pub fn open_inventory(&self) -> Result<()>
```

在客户端打开玩家物品栏。

- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::start_riding` {#Player.start_riding}

```rust
pub fn start_riding(&self, vehicle: Entity) -> Result<()>
```

让玩家骑上指定的载具实体。

- 参数：
    - vehicle : `Entity`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::stop_riding` {#Player.stop_riding}

```rust
pub fn stop_riding(&self) -> Result<()>
```

让玩家离开当前载具。

- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::attack` {#Player.attack}

```rust
pub fn attack(&self, target: Entity) -> Result<()>
```

让玩家攻击目标实体。

- 参数：
    - target : `Entity`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::interact` {#Player.interact}

```rust
pub fn interact(&self, target: Entity) -> Result<()>
```

让玩家与目标实体交互。

- 参数：
    - target : `Entity`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::drop_item` {#Player.drop_item}

```rust
pub fn drop_item(&self, item: &ItemStack, random: bool) -> Result<()>
```

掉落物品快照，可选用引擎的随机抛出方式。

- 参数：
    - item : `&ItemStack`
    - random : `bool`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::set_sidebar` {#Player.set_sidebar}

```rust
pub fn set_sidebar(&self, objective: &str, title: &str, lines: &[String]) -> Result<()>
```

只对这名玩家显示的侧边栏。`lines` 从上到下排列。

- 参数：
    - objective : `&str`
    - title : `&str`
    - lines : `&[String]`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::clear_sidebar` {#Player.clear_sidebar}

```rust
pub fn clear_sidebar(&self, objective: &str) -> Result<()>
```

清除此玩家侧边栏中指定的记分项。

- 参数：
    - objective : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::send_message` {#Player.send_message}

```rust
pub fn send_message(&self, msg: &str) -> Result<()>
```

使用默认文本数据包向玩家发送 `msg`。玩家离线或宿主无法发送消息时返回错误。

- 参数：
    - msg : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_send_message`](../cpp/player.md#player_send_message)

### `Player::tell` {#Player.tell}

```rust
pub fn tell(&self, msg: &str, kind: MessageType) -> Result<()>
```

按指定的 `TextPacketType` 发送一条消息。

- 参数：
    - msg : `&str`
    - kind : `MessageType`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_send_message_typed`](../cpp/player.md#player_send_message_typed)

### `Player::send_title` {#Player.send_title}

```rust
pub fn send_title(&self, kind: TitleKind, text: &str, times: Option<TitleTimes>) -> Result<()>
```

发送一个标题。

它通过真正的 `SetTitlePacket` 发送，没有拼 `/title` 命令：拼命令会把文本原样塞进命令行，名字里带引号或者 `@e` 的地皮就成了一次命令注入。

给了 `times` 时会先发一个 Times 包，计时是确定的；省略它则沿用客户端上一次存下的时长。三个时长不能只给一部分，那样的组合宿主会直接拒绝。

- 参数：
    - kind : `TitleKind`
    - text : `&str`
    - times : `Option<TitleTimes>`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_send_title`](../cpp/player.md#player_send_title)

### `Player::set_title` {#Player.set_title}

```rust
pub fn set_title(&self, text: &str) -> Result<()>
```

设置玩家的主标题，沿用客户端当前的标题显示时间。

- 参数：
    - text : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_send_title`](../cpp/player.md#player_send_title)

### `Player::set_subtitle` {#Player.set_subtitle}

```rust
pub fn set_subtitle(&self, text: &str) -> Result<()>
```

设置玩家的副标题，沿用客户端当前的标题显示时间。

- 参数：
    - text : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_send_title`](../cpp/player.md#player_send_title)

### `Player::set_actionbar` {#Player.set_actionbar}

```rust
pub fn set_actionbar(&self, text: &str) -> Result<()>
```

设置玩家的动作栏文字，沿用客户端当前的标题显示时间。

- 参数：
    - text : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_send_title`](../cpp/player.md#player_send_title)

### `Player::clear_title` {#Player.clear_title}

```rust
pub fn clear_title(&self) -> Result<()>
```

清除玩家当前的主标题和副标题。

- 返回值类型：`Result<()>`
- 对应槽位：[`player_send_title`](../cpp/player.md#player_send_title)

### `Player::spawn_particle` {#Player.spawn_particle}

```rust
pub fn spawn_particle(&self, dim: i32, effect: &str, x: f64, y: f64, z: f64) -> Result<()>
```

只为这一名玩家生成粒子。

`World::spawn_particle` 会向整个维度广播，这个则只有这名玩家看得到。选区高亮这类东西必须用这个，否则全服务器都看得到。

- 参数：
    - dim : `i32`
    - effect : `&str`
    - x : `f64`
    - y : `f64`
    - z : `f64`
- 返回值类型：`Result<()>`
- 对应槽位：[`spawn_particle_for`](../cpp/world.md#spawn_particle_for)

### `Player::send_packet` {#Player.send_packet}

```rust
pub fn send_packet(&self, packet_id: i32, body: &[u8]) -> Result<()>
```

把一个原始数据包推到这名玩家的连接上。

这是一个逃生口：`body` 是当前游戏版本的线上格式，每次版本变化都要跟着改，这由调用方负责。有命名的接口时，请优先用那些。

- 参数：
    - packet_id : `i32`
    - body : `&[u8]`
- 返回值类型：`Result<()>`
- 对应槽位：[`send_packet`](../cpp/packet.md#send_packet)

### `Player::inventory` {#Player.inventory}

```rust
pub fn inventory(&self) -> Container
```

返回玩家主物品栏的句柄。

- 返回值类型：`Container`

### `Player::ender_chest` {#Player.ender_chest}

```rust
pub fn ender_chest(&self) -> Container
```

返回玩家末影箱的存储句柄。

- 返回值类型：`Container`

### `Player::armor` {#Player.armor}

```rust
pub fn armor(&self) -> Container
```

返回玩家盔甲槽的句柄。

- 返回值类型：`Container`

### `Player::offhand_container` {#Player.offhand_container}

```rust
pub fn offhand_container(&self) -> Container
```

返回玩家单槽副手容器的句柄。

- 返回值类型：`Container`

### `Player::offhand` {#Player.offhand}

```rust
pub fn offhand(&self) -> Result<ItemStack>
```

副手里的物品。空手给出的是空气物品，不算错误。

- 返回值类型：`Result<ItemStack>`

### `Player::set_offhand` {#Player.set_offhand}

```rust
pub fn set_offhand(&self, item: &ItemStack) -> Result<()>
```

写入副手。之后记得调用 [`Container::refresh`](container.md#Container.refresh)，否则客户端会一直显示旧的物品。

- 参数：
    - item : `&ItemStack`
- 返回值类型：`Result<()>`

### `Player::display_selected_item_nbt` {#Player.display_selected_item_nbt}

```rust
pub fn display_selected_item_nbt(&self, path: &[NbtPathPart<'_>]) -> Result<String>
```

按聊天栏样式显示当前选中物品的存档 NBT，保留原始标签类型。

- 参数：
    - path : `&[NbtPathPart<'_>]`
- 返回值类型：`Result<String>`
- 对应槽位：[`player_resolve`](../cpp/player.md#player_resolve)

### `Player::carried_item` {#Player.carried_item}

```rust
pub fn carried_item(&self) -> Result<ItemStack>
```

手里拿着的物品。

- 返回值类型：`Result<ItemStack>`
- 对应槽位：[`player_get_carried_item`](../cpp/player.md#player_get_carried_item)

### `Player::item` {#Player.item}

```rust
pub fn item(&self, slot: i32) -> Result<ItemStack>
```

物品栏的某一格。

- 参数：
    - slot : `i32`
- 返回值类型：`Result<ItemStack>`
- 对应槽位：[`player_get_item`](../cpp/player.md#player_get_item)

### `Player::set_item` {#Player.set_item}

```rust
pub fn set_item(&self, slot: i32, item: &ItemStack) -> Result<()>
```

使用 `item` 替换一个物品栏槽位的内容。若客户端需要立即显示改动，写入后调用 [`Container::refresh`](container.md#Container.refresh)。

- 参数：
    - slot : `i32`
    - item : `&ItemStack`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_set_item`](../cpp/player.md#player_set_item)

### `Player::swap_inventory_slots` {#Player.swap_inventory_slots}

```rust
pub fn swap_inventory_slots(&self, from: i32, to: i32) -> Result<()>
```

在服务端交换主库存中的两个槽位。调用 [`Container::refresh`](container.md#Container.refresh) 将结果同步给客户端。两个下标相同时成功。槽位无效或玩家来自客户端世界时返回错误。

- 参数：
    - from : `i32`
    - to : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::request_inventory_swap` {#Player.request_inventory_swap}

```rust
pub fn request_inventory_swap(&self, from: i32, to: i32) -> Result<()>
```

在客户端宿主上为本地玩家发送普通的双槽交换事务。物品相同时无需发包。专用服务器、另一个玩家或无效槽位均返回错误。

- 参数：
    - from : `i32`
    - to : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::equipment` {#Player.equipment}

```rust
pub fn equipment(&self) -> Result<Vec<(i32, ItemStack)>>
```

完整的装备集合。`slot` 的编号见 [`crate::data::types::EquipSlot`](types.md#EquipSlot)。

- 返回值类型：`Result<Vec<(i32, ItemStack)>>`
- 对应槽位：[`player_get_equipment`](../cpp/player.md#player_get_equipment)

### `Player::cooldown` {#Player.cooldown}

```rust
pub fn cooldown(&self, item_name: &str) -> Result<i32>
```

某个物品的冷却还剩多少刻。

在 ABI 上，-1 同时表示不在冷却中和玩家不在线。这里原样交出，并把这一点写明，不替调用方去猜（契约 §5.2）。要区分这两种情况，先调用 [`Player::is_online`](player.md#Player.is_online)。

- 参数：
    - item_name : `&str`
- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_cooldown`](../cpp/player.md#player_get_cooldown)

### `Player::start_using_item` {#Player.start_using_item}

```rust
pub fn start_using_item(&self, item: &ItemStack, duration_ticks: i32) -> Result<()>
```

在主手中开始使用 `item`，持续 `duration_ticks` 个游戏刻。

- 参数：
    - item : `&ItemStack`
    - duration_ticks : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::stop_using_item` {#Player.stop_using_item}

```rust
pub fn stop_using_item(&self) -> Result<()>
```

松开玩家当前正在使用的物品。

- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::start_cooldown` {#Player.start_cooldown}

```rust
pub fn start_cooldown(&self, item_name: &str, ticks: i32) -> Result<()>
```

为物品设置持续 `ticks` 个游戏刻的冷却。玩家离线或宿主无法识别 `item_name` 时返回错误。

- 参数：
    - item_name : `&str`
    - ticks : `i32`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_start_cooldown`](../cpp/player.md#player_start_cooldown)

### `Player::real_name` {#Player.real_name}

```rust
pub fn real_name(&self) -> Result<String>
```

账号名。

- 返回值类型：`Result<String>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::uuid` {#Player.uuid}

```rust
pub fn uuid(&self) -> Result<String>
```

- 返回值类型：`Result<String>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::xuid` {#Player.xuid}

```rust
pub fn xuid(&self) -> Result<String>
```

- 返回值类型：`Result<String>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::ip_and_port` {#Player.ip_and_port}

```rust
pub fn ip_and_port(&self) -> Result<String>
```

`地址:端口`。IPv6 也是这个形状，所以不能按最后一个冒号去切分。

- 返回值类型：`Result<String>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::locale_code` {#Player.locale_code}

```rust
pub fn locale_code(&self) -> Result<String>
```

- 返回值类型：`Result<String>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::respawn_pos` {#Player.respawn_pos}

```rust
pub fn respawn_pos(&self) -> Result<String>
```

以含 `x`、`y`、`z`、`dim` 字段的 SNBT 返回预计重生位置。玩家未设置个人重生点时返回世界出生点。参见 [`Player::has_respawn_position`](player.md#Player.has_respawn_position)。

- 返回值类型：`Result<String>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::name_tag` {#Player.name_tag}

```rust
pub fn name_tag(&self) -> Result<String>
```

显示在头顶上的名字，可以被修改。认人要用 [`Player::xuid`](player.md#Player.xuid)。

- 返回值类型：`Result<String>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::platform_online_id` {#Player.platform_online_id}

```rust
pub fn platform_online_id(&self) -> Result<String>
```

- 返回值类型：`Result<String>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::dimension` {#Player.dimension}

```rust
pub fn dimension(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::level` {#Player.level}

```rust
pub fn level(&self) -> Result<i32>
```

经验等级。

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::experience` {#Player.experience}

```rust
pub fn experience(&self) -> Result<f64>
```

经验条的进度，从 0 到 1。它表示的并非累计的经验值。

- 返回值类型：`Result<f64>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::hunger` {#Player.hunger}

```rust
pub fn hunger(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::saturation` {#Player.saturation}

```rust
pub fn saturation(&self) -> Result<f64>
```

饱和度；它耗尽以后饥饿值才开始下降。

- 返回值类型：`Result<f64>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::exhaustion` {#Player.exhaustion}

```rust
pub fn exhaustion(&self) -> Result<f64>
```

消耗度；每攒满一个单位，扣掉一点饱和度。

- 返回值类型：`Result<f64>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::xp_needed_for_next_level` {#Player.xp_needed_for_next_level}

```rust
pub fn xp_needed_for_next_level(&self) -> Result<i32>
```

距离下一级还差多少经验。

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::luck` {#Player.luck}

```rust
pub fn luck(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::selected_slot` {#Player.selected_slot}

```rust
pub fn selected_slot(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::score` {#Player.score}

```rust
pub fn score(&self) -> Result<i32>
```

计分板上的 `score` 伪计分项，和任何自定义的计分项无关。

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::chunk_radius` {#Player.chunk_radius}

```rust
pub fn chunk_radius(&self) -> Result<i32>
```

客户端请求的视距，单位是区块。

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::enchantment_seed` {#Player.enchantment_seed}

```rust
pub fn enchantment_seed(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::platform` {#Player.platform}

```rust
pub fn platform(&self) -> Result<i32>
```

`BuildPlatform` 的值，并非操作系统的名字。

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::direction` {#Player.direction}

```rust
pub fn direction(&self) -> Result<i32>
```

朝向：0 南，1 西，2 北，3 东。

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::ping` {#Player.ping}

```rust
pub fn ping(&self) -> Result<i32>
```

往返延迟，单位毫秒。详细情况见 [`Player::network_status`](player.md#Player.network_status)。

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::client_sub_id` {#Player.client_sub_id}

```rust
pub fn client_sub_id(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::fall_distance` {#Player.fall_distance}

```rust
pub fn fall_distance(&self) -> Result<f64>
```

- 返回值类型：`Result<f64>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_operator` {#Player.is_operator}

```rust
pub fn is_operator(&self) -> Result<bool>
```

在 `permissions.json` 里被列为管理员。它和 [`Player::permission_level`](player.md#Player.permission_level) 是两回事，后者在运行时可能改变。

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::can_use_operator_blocks` {#Player.can_use_operator_blocks}

```rust
pub fn can_use_operator_blocks(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_flying` {#Player.is_flying}

```rust
pub fn is_flying(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::can_jump` {#Player.can_jump}

```rust
pub fn can_jump(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_emoting` {#Player.is_emoting}

```rust
pub fn is_emoting(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_in_raid` {#Player.is_in_raid}

```rust
pub fn is_in_raid(&self) -> Result<bool>
```

判断玩家的脚下位置是否落在当前维度一场进行中的村庄袭击范围内。

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_hurt` {#Player.is_hurt}

```rust
pub fn is_hurt(&self) -> Result<bool>
```

正处在受伤后的无敌帧里。

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_scoping` {#Player.is_scoping}

```rust
pub fn is_scoping(&self) -> Result<bool>
```

返回玩家当前使用的物品是否正在播放望远镜使用动画。

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::can_sleep` {#Player.can_sleep}

```rust
pub fn can_sleep(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::has_respawn_position` {#Player.has_respawn_position}

```rust
pub fn has_respawn_position(&self) -> Result<bool>
```

返回玩家是否设置了个人重生点。

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_using_item` {#Player.is_using_item}

```rust
pub fn is_using_item(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_blocking` {#Player.is_blocking}

```rust
pub fn is_blocking(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_gliding` {#Player.is_gliding}

```rust
pub fn is_gliding(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_swimming` {#Player.is_swimming}

```rust
pub fn is_swimming(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_dead` {#Player.is_dead}

```rust
pub fn is_dead(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::has_died_before` {#Player.has_died_before}

```rust
pub fn has_died_before(&self) -> Result<bool>
```

在这个存档里至少死过一次。

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_initialized` {#Player.is_initialized}

```rust
pub fn is_initialized(&self) -> Result<bool>
```

客户端已经完成加入。在这之前写能力，会写到一个还没建好能力层的客户端上，这次写入会被拒绝。定时器如果会碰到可能还在加载的玩家，应该先问这一项。模拟玩家没有客户端，永远答复为真。

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_sleeping` {#Player.is_sleeping}

```rust
pub fn is_sleeping(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::is_simulated_player` {#Player.is_simulated_player}

```rust
pub fn is_simulated_player(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::item_use_duration` {#Player.item_use_duration}

```rust
pub fn item_use_duration(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::xp_earned_at_level` {#Player.xp_earned_at_level}

```rust
pub fn xp_earned_at_level(&self) -> Result<i32>
```

- 返回值类型：`Result<i32>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::can_fly` {#Player.can_fly}

```rust
pub fn can_fly(&self) -> Result<bool>
```

- 返回值类型：`Result<bool>`
- 对应槽位：[`player_get_num`](../cpp/player.md#player_get_num)

### `Player::selected_item_snbt` {#Player.selected_item_snbt}

```rust
pub fn selected_item_snbt(&self) -> Result<String>
```

快捷栏中选中的那一格里的物品，物品 SNBT 形式。

- 返回值类型：`Result<String>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::device_model` {#Player.device_model}

```rust
pub fn device_model(&self) -> Result<String>
```

客户端连接时报告的设备型号。

- 返回值类型：`Result<String>`
- 对应槽位：[`player_get_str`](../cpp/player.md#player_get_str)

### `Player::set_view_mode` {#Player.set_view_mode}

```rust
pub fn set_view_mode(&self, mode: Option<GameMode>) -> Result<()>
```

仅改变此客户端显示的游戏模式。传入 `None` 恢复服务端模式并同步能力。

- 参数：
    - mode : `Option<GameMode>`
- 返回值类型：`Result<()>`
- 对应槽位：[`player_view_mode`](../cpp/player.md#player_view_mode)

### `Player::sync_abilities` {#Player.sync_abilities}

```rust
pub fn sync_abilities(&self) -> Result<()>
```

向此客户端同步玩家当前在服务端的能力层和权限。

- 返回值类型：`Result<()>`
- 对应槽位：[`player_action`](../cpp/player.md#player_action)

### `Player::show_replica` {#Player.show_replica}

```rust
pub fn show_replica(&self, source: &Player) -> Result<PlayerReplica>
```

向观察者显示仅在其客户端存在的玩家替身，沿用来源玩家的皮肤、装备和位置。

- 参数：
    - source : `&Player`
- 返回值类型：`Result<PlayerReplica>`
- 对应槽位：[`player_create_replica`](../cpp/player.md#player_create_replica)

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

怎样指定一名玩家。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Hash`、`From`、`Display`

### `PlayerSel::name` {#PlayerSel.name}

```rust
pub fn name(v: impl Into<String>) -> PlayerSel
```

按名称创建选择器。名称可能匹配玩家可更改的显示名。

- 参数：
    - v : `impl Into<String>`
- 返回值类型：`PlayerSel`

### `PlayerSel::xuid` {#PlayerSel.xuid}

```rust
pub fn xuid(v: impl Into<String>) -> PlayerSel
```

按 XUID 创建选择器。持久保存玩家身份时优先使用此标识。

- 参数：
    - v : `impl Into<String>`
- 返回值类型：`PlayerSel`

### `PlayerSel::uuid` {#PlayerSel.uuid}

```rust
pub fn uuid(v: impl Into<String>) -> PlayerSel
```

使用标准字符串格式的 UUID 创建选择器。

- 参数：
    - v : `impl Into<String>`
- 返回值类型：`PlayerSel`

### `PlayerSel::kind` {#PlayerSel.kind}

```rust
pub fn kind(&self) -> i32
```

底层的 `kind` 值，0、1 或 2，和 `abi.h` 对齐。

- 返回值类型：`i32`

### `PlayerSel::value` {#PlayerSel.value}

```rust
pub fn value(&self) -> &str
```

返回选择器中保存的名称、XUID 或 UUID。

- 返回值类型：`&str`

### `PlayerSel::is_stable` {#PlayerSel.is_stable}

```rust
pub fn is_stable(&self) -> bool
```

这个选择器是不是可靠的身份，也就是 xuid 或 uuid。

权限、经济或归属的判断拿到 `false` 时要当心；见模块文档。

- 返回值类型：`bool`

### `PlayerSel::is_empty` {#PlayerSel.is_empty}

```rust
pub fn is_empty(&self) -> bool
```

检查是否为空：空的选择器解析不到任何人，早点发现，好过在调用处看到一个莫名其妙的 `false`。

- 返回值类型：`bool`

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

`list_players` 报告的一项。

`dimension` 和 `pos` 是 `Option`，没有用裸值。世界还没就绪，或者这名玩家正在换维度时，宿主会省略这两个键，而填 0 就等于说他在主世界的原点。契约 §5.1 记录的领地保护绕过就是这个形状：自定义维度里的一个事件读不到 `dim`，使用方写了 `unwrap_or(0)`，结果一切都被当成主世界放行了。

想要默认值的调用方自己写 `.unwrap_or(0)`，这个默认值的后果也由它自己负责。

- 实现的 trait：`Debug`、`Clone`、`Default`、`PartialEq`

### `PlayerInfo::selector` {#PlayerInfo.selector}

```rust
pub fn selector(&self) -> PlayerSel
```

用 xuid 构造一个稳定的选择器。离线模式的服务器上 xuid 为空，这时退回到名字，并且会表明这一点，调用方由此知道这个键靠不住。

- 返回值类型：`PlayerSel`

## `PlayerReplica` {#PlayerReplica}

```rust
pub struct PlayerReplica {
    // private fields
}
```

客户端玩家模型。释放句柄会从观察者的世界中移除替身。

- 实现的 trait：`Drop`

### `PlayerReplica::remove` {#PlayerReplica.remove}

```rust
pub fn remove(&mut self) -> Result<()>
```

立即移除替身。宿主报告失败时可重试。

- 返回值类型：`Result<()>`
- 对应槽位：[`player_remove_replica`](../cpp/player.md#player_remove_replica)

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

一名玩家的网络状态，取自 `PIER_PSTR_NETWORK_STATUS`。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`Default`、`PartialEq`、`Eq`
