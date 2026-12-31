# levilamina::plugin::event::names · 事件名

**[事件速查表](../events.md)** · 按触发时机查订阅 ID、SNBT 字段、取消与写回规则，含 Go、Zig、C++ 和 Rust 示例。

事件 ID 常量。

事件 ID 是字符串。拼写错误会让订阅成功但回调永远不触发。宿主会报告解析失败并列出相近的 ID（§5.3），这些常量把这种错误提前到编译期。

注册表事件使用完整名称 `ll::event::<类名>`，中间没有分类段。宿主也接受唯一后缀，但上游加入同名事件后，后缀会产生歧义。合成事件使用裸名称，补充 LL 未覆盖的事件点。它的数据源可以是 Pier 的 detour，也可以是对其他已加载模组 hook 事件的监听器。

每项都说明是否可以取消。对不可取消的事件调用 `Event::cancel()` 会返回错误，并指出应该拦截哪个事件，防止监听器把观察结果当作成功的否决。

## 函数 {#functions}

### `plugin::event::names::registry_leaf` {#fn.registry_leaf}

```rust
pub fn registry_leaf(id: &str) -> Option<&str>
```

LL 头文件中的命名空间，而不是对任意提供方 ID 做后缀匹配。
 只有当类确实声明在某个内联命名空间里时，才去掉这个命名空间。

- 参数：
    - id : `&str`
- 返回值类型：`Option<&str>`

### `plugin::event::names::is_cancellable` {#fn.is_cancellable}

```rust
pub fn is_cancellable(id: &str) -> Option<bool>
```

这个事件能不能取消。

- `Some(true)`：能，`Event::cancel()` 会生效；
- `Some(false)`：不能，`cancel()` 会返回 `Err`，说明应该去拦哪个事件；
- `None`：不在表里。第三方模组自己发出的事件，或者这些表还没跟上的上游新事件，都会落在这里。`cancel()` 照常写回，什么都拦不住，也无法替调用方确认任何事情。

- 参数：
    - id : `&str`
- 返回值类型：`Option<bool>`

### `plugin::event::names::why_not_cancellable` {#fn.why_not_cancellable}

```rust
pub fn why_not_cancellable(id: &str) -> Option<&'static str>
```

只能观察的事件为什么不能取消，以及应该改去拦哪个事件。

- 参数：
    - id : `&str`
- 返回值类型：`Option<&'static str>`

## 常量 {#constants}

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="KEY_INPUT"></span>`KEY_INPUT` | `"ll::event::KeyInputEvent"` | 游戏处理前的客户端按键输入。keyCode 为键码；action 为 0 表示松开、1 表示按下。取消事件可拦截按键。 |
| <span id="PLAYER_JOIN"></span>`PLAYER_JOIN` | `"ll::event::PlayerJoinEvent"` | 可以取消，类型是 `Cancellable<ServerPlayerEvent>`。取消就是拒绝加入。 |
| <span id="PLAYER_CONNECT"></span>`PLAYER_CONNECT` | `"ll::event::PlayerConnectEvent"` | 可以取消。 |
| <span id="PLAYER_DISCONNECT"></span>`PLAYER_DISCONNECT` | `"ll::event::PlayerDisconnectEvent"` | 只能观察；玩家已经在离开，拦不住。 |
| <span id="PLAYER_DIE"></span>`PLAYER_DIE` | `"ll::event::PlayerDieEvent"` | 只能观察。 |
| <span id="PLAYER_RESPAWN"></span>`PLAYER_RESPAWN` | `"ll::event::PlayerRespawnEvent"` | 只能观察。 |
| <span id="PLAYER_CHAT"></span>`PLAYER_CHAT` | `"ll::event::PlayerChatEvent"` | 可以取消。载荷里有 `message`，修改它就改写了说的话。 |
| <span id="PLAYER_DESTROY_BLOCK"></span>`PLAYER_DESTROY_BLOCK` | `"ll::event::PlayerDestroyBlockEvent"` | 可以取消。玩家挖掉了一个方块。 |
| <span id="PLAYER_PLACING_BLOCK"></span>`PLAYER_PLACING_BLOCK` | `"ll::event::PlayerPlacingBlockEvent"` | 可以取消。`PlayerPlacingBlockEvent` 是即将放置，`Placed` 是已经放好。 |
| <span id="PLAYER_PLACED_BLOCK"></span>`PLAYER_PLACED_BLOCK` | `"ll::event::PlayerPlacedBlockEvent"` | 只能观察；已经放好了。要拦请用 [`PLAYER_PLACING_BLOCK`](event-names.md#PLAYER_PLACING_BLOCK)。 |
| <span id="PLAYER_INTERACT_BLOCK"></span>`PLAYER_INTERACT_BLOCK` | `"ll::event::PlayerInteractBlockEvent"` | 可以取消。右键点方块：开箱子、按按钮、使用工具。 |
| <span id="PLAYER_USE_ITEM"></span>`PLAYER_USE_ITEM` | `"ll::event::PlayerUseItemEvent"` | 可以取消。禁止某种食物或药水要在这里拦，不要在 [`PLAYER_USE_ITEM_COMPLETE`](event-names.md#PLAYER_USE_ITEM_COMPLETE) 拦。 |
| <span id="PLAYER_PICK_UP_ITEM"></span>`PLAYER_PICK_UP_ITEM` | `"ll::event::PlayerPickUpItemEvent"` | 可以取消。 |
| <span id="PLAYER_ATTACK"></span>`PLAYER_ATTACK` | `"ll::event::PlayerAttackEvent"` | 可以取消。注意它分不清攻击的是玩家还是生物；要区分得用 [`PLAYER_ATTACK_TARGET`](event-names.md#PLAYER_ATTACK_TARGET)，那是一个合成事件，载荷里带着 `targetIsPlayer`。 |
| <span id="PLAYER_SWING"></span>`PLAYER_SWING` | `"ll::event::PlayerSwingEvent"` | 只能观察。 |
| <span id="PLAYER_JUMP"></span>`PLAYER_JUMP` | `"ll::event::PlayerJumpEvent"` | 可取消。取消后，LeviLamina 会向玩家发送位置校正。 |
| <span id="PLAYER_SNEAKING"></span>`PLAYER_SNEAKING` | `"ll::event::PlayerSneakingEvent"` | 可以取消，因为基类 `PlayerSneakEvent` 是 `Cancellable<>`。 |
| <span id="PLAYER_SNEAKED"></span>`PLAYER_SNEAKED` | `"ll::event::PlayerSneakedEvent"` | 可以取消，同上。 |
| <span id="PLAYER_SPRINTING"></span>`PLAYER_SPRINTING` | `"ll::event::PlayerSprintingEvent"` | 只能观察：和潜行不同，`PlayerSprintEvent` 不是 Cancellable。 |
| <span id="PLAYER_SPRINTED"></span>`PLAYER_SPRINTED` | `"ll::event::PlayerSprintedEvent"` | 只能观察，同上。 |
| <span id="PLAYER_ADD_EXPERIENCE"></span>`PLAYER_ADD_EXPERIENCE` | `"ll::event::PlayerAddExperienceEvent"` | 可以取消。 |
| <span id="PLAYER_CHANGE_PERM"></span>`PLAYER_CHANGE_PERM` | `"ll::event::PlayerChangePermEvent"` | 可以取消。 |
| <span id="PLAYER_LEFT_CLICK"></span>`PLAYER_LEFT_CLICK` | `"ll::event::PlayerLeftClickEvent"` | 左键事件的基类。在 BDS 上可订阅 `PLAYER_ATTACK`、`PLAYER_DESTROY_BLOCK` 或 `PLAYER_SWING`。 |
| <span id="PLAYER_RIGHT_CLICK"></span>`PLAYER_RIGHT_CLICK` | `"ll::event::PlayerRightClickEvent"` | 右键事件的基类。在 BDS 上可订阅 `PLAYER_INTERACT_BLOCK`、`PLAYER_USE_ITEM` 或 `PLAYER_PLACING_BLOCK`。 |
| <span id="ACTOR_HURT"></span>`ACTOR_HURT` | `"ll::event::ActorHurtEvent"` | 可以取消。 |
| <span id="MOB_DIE"></span>`MOB_DIE` | `"ll::event::MobDieEvent"` | 只能观察：`MobEvent` 不是 Cancellable。 |
| <span id="SPAWNING_MOB"></span>`SPAWNING_MOB` | `"ll::event::SpawningMobEvent"` | 可以取消。 |
| <span id="SPAWNED_MOB"></span>`SPAWNED_MOB` | `"ll::event::SpawnedMobEvent"` | 只能观察；已经发生了。 |
| <span id="BLOCK_CHANGED"></span>`BLOCK_CHANGED` | `"ll::event::BlockChangedEvent"` | 只能观察。方块的变化要通过 [`PLAYER_PLACING_BLOCK`](event-names.md#PLAYER_PLACING_BLOCK)、[`PLAYER_DESTROY_BLOCK`](event-names.md#PLAYER_DESTROY_BLOCK) 或 [`BLOCK_DESTROY`](event-names.md#BLOCK_DESTROY) 来拦，最后一个覆盖非玩家的来源。 |
| <span id="FIRE_SPREAD"></span>`FIRE_SPREAD` | `"ll::event::FireSpreadEvent"` | 可以取消。 |
| <span id="SERVER_STARTED"></span>`SERVER_STARTED` | `"ll::event::ServerStartedEvent"` | 只能观察。 |
| <span id="SERVER_STOPPING"></span>`SERVER_STOPPING` | `"ll::event::ServerStoppingEvent"` | 只能观察。 |
| <span id="SERVER_LEVEL_TICK"></span>`SERVER_LEVEL_TICK` | `"ll::event::ServerLevelTickEvent"` | LeviLamina 在服务器子刻开始时发布此事件。 |
| <span id="EXECUTING_COMMAND"></span>`EXECUTING_COMMAND` | `"ll::event::ExecutingCommandEvent"` | 服务器分发玩家输入的命令前触发。取消后命令不会执行。[`Player::execute_command`](player.md#Player.execute_command) 直接通过命令注册器运行。 |
| <span id="EXECUTED_COMMAND"></span>`EXECUTED_COMMAND` | `"ll::event::ExecutedCommandEvent"` | 只能观察；已经发生了。 |
| <span id="BLOCK_DESTROY"></span>`BLOCK_DESTROY` | `"BlockDestroyEvent"` | 可以取消。有东西移除了这一格，不问是谁。 它补上了最大的一块空缺：末影人搬走草方块、凋灵撞碎墙、苦力怕炸出的坑、蠹虫钻进石头、`/setblock ... destroy`、另一个插件调用 destroyBlock。以前这些都不触发任何事件，地皮保护只能看着方块消失。 载荷：`x` `y` `z` `dim` `dropResources` `block`。注意里面没有「是谁」：引擎在这一层已经丢掉了来源，编一个出来只会误导人。 |
| <span id="EXPLOSION"></span>`EXPLOSION` | `"ExplosionEvent"` | 可以取消。取消就是这次爆炸完全不发生，伤害和方块都不受影响。 载荷：`x` `y` `z` `dim` `radius` `maxResistance` `fire` `breaksBlocks` `underwater` `sourceIsPlayer` `sourceId` `source`，有字段读不出来时还带 `partial`。 |
| <span id="LIQUID_FLOW"></span>`LIQUID_FLOW` | `"LiquidFlowEvent"` | 可以取消。水或岩浆即将流进一格。用来拦这种情况：邻居在自己的地上倒水，水却流过了边界；倒水本身是合法的，流过去的那一步才越界。 载荷：目标格 `x` `y` `z` `dim`，来源格 `fromX` `fromY` `fromZ`，以及 `direction` 和 `liquid`。 这是热路径：液体每刻都在扩散，所以判断必须很快。 |
| <span id="FARMLAND_DECAY"></span>`FARMLAND_DECAY` | `"FarmlandDecayEvent"` | 可以取消。有东西从高处落下，把耕地踩回了泥土，不需要任何权限，也不留任何日志。 载荷：`x` `y` `z` `dim` `fallDistance` `byPlayer` `actor`，是玩家时还有 `_player`，有字段读不出来时还带 `partial`。 |
| <span id="PISTON_PUSH"></span>`PISTON_PUSH` | `"PistonPushEvent"` | 可以取消。活塞即将推动或拉回一组方块。用来拦跨地皮的活塞机器。 载荷：活塞的 `x` `y` `z` `dim`，`facing:[x,y,z]` 和 `attached:[[x,y,z],...]`，有字段读不出来时还带 `partial`。 |
| <span id="CHEST_PAIR"></span>`CHEST_PAIR` | `"ChestPairEvent"` | 可以取消。两个箱子即将合成一个大箱子。 贴着边界放的箱子会和邻居的箱子合并，打开靠自己这边的一半，就能看到对方那边的所有东西。容器保护按你点的那一格做判断，而那一格确实属于放箱子的人。 载荷：`x` `y` `z` `dim` `otherX` `otherY` `otherZ`，有字段读不出来时还带 `partial`。 |
| <span id="SPAWN_ITEM_ACTOR"></span>`SPAWN_ITEM_ACTOR` | `"SpawnItemActorEvent"` | 可以取消。取消就是不生成这个掉落物，物品直接消失，不会躺在地上。 用于防刷和掉落物归属。载荷：`x` `y` `z` `dim` `item` `count` `throwTime` `sourceIsPlayer` `source`，有字段读不出来时还带 `partial`。 |
| <span id="WEATHER_CHANGE"></span>`WEATHER_CHANGE` | `"WeatherChangeEvent"` | 只能观察。天气变化。载荷：`rainLevel` `rainTime` `lightningLevel` `lightningTime`。 |
| <span id="PLAYER_SLEEP"></span>`PLAYER_SLEEP` | `"PlayerSleepEvent"` | 可以取消，取消时用引擎自己的 `NotPossibleHere`，所以客户端显示的是原版的提示。 用于别人的床、不能跳过夜晚的玩法，以及床会爆炸的维度。 |
| <span id="PLAYER_CHANGE_SLOT"></span>`PLAYER_CHANGE_SLOT` | `"PlayerChangeSlotEvent"` | 只能观察：返回值是新槽位里那个物品的引用，取消就意味着凭空编出一个物品。 载荷：`from` `to` `item` `dim` `_player`。 |
| <span id="PLAYER_USE_ITEM_COMPLETE"></span>`PLAYER_USE_ITEM_COMPLETE` | `"PlayerUseItemCompleteEvent"` | 只能观察：在这里取消，玩家会一直拿着这个物品放不下来。吃完、喝完，或者放下望远镜时触发。 禁止某种食物，要在 [`PLAYER_USE_ITEM`](event-names.md#PLAYER_USE_ITEM) 拦住使用的开始。 |
| <span id="ARMOR_STAND_SWAP_ITEM"></span>`ARMOR_STAND_SWAP_ITEM` | `"ArmorStandSwapItemEvent"` | 可以取消。玩家和盔甲架交换装备；盔甲架既不是容器也不是方块，两种保护都看不到它。 |
| <span id="PLAYER_ATTACK_ITEM_FRAME"></span>`PLAYER_ATTACK_ITEM_FRAME` | `"PlayerAttackItemFrameEvent"` | 可以取消。左键点物品展示框取出物品：展示框还在，所以不算破坏方块；展示框是方块，所以也不算攻击实体。 |
| <span id="PLAYER_OPERATED_ITEM_FRAME"></span>`PLAYER_OPERATED_ITEM_FRAME` | `"PlayerOperatedItemFrameEvent"` | 可以取消。旋转展示框里的物品，是展示框这一对事件的另一半，攻击的那一半是 [`PLAYER_ATTACK_ITEM_FRAME`](event-names.md#PLAYER_ATTACK_ITEM_FRAME)。两者都不是放方块，也不是攻击实体，所以别的事件都看不到。 |
| <span id="PLAYER_EDIT_SIGN"></span>`PLAYER_EDIT_SIGN` | `"PlayerEditSignEvent"` | 可以取消。修改一块已经放好的告示牌上的文字。放告示牌属于放方块，早就覆盖了；改文字既不是放置也不是交互。 |
| <span id="PLAYER_REQUEST_ITEM_ACTION"></span>`PLAYER_REQUEST_ITEM_ACTION` | `"PlayerRequestItemActionEvent"` | 可取消。玩家的客户端请求服务器在槽位间移动一叠物品、移除一叠，或消耗合成材料；这些作为 物品堆请求逐个动作执行。取消时返回引擎自己的错误结果，客户端会把界面恢复成服务器上的样子。 载荷：`action` `actionName` `amount` `srcContainer` `srcSlot` `dstContainer` `dstSlot` `x` `y` `z` `dim` `_player`。`action` 是引擎的动作类型编号，`actionName` 是同一动作的小写 单词（`take`、`place`、`consume` 等），容器是引擎容器枚举的编号。移除和消耗没有值得读的目标， 它们的 `dst` 字段只是客户端发来的内容。 |
| <span id="PLAYER_ATTACK_TARGET"></span>`PLAYER_ATTACK_TARGET` | `"PlayerAttackTargetEvent"` | 可取消。玩家攻击一个目标。载荷带 `targetIsPlayer`，PvP 开关靠它区分攻击玩家和攻击生物； 还有 `targetKnown`：目标读不出来时它为 0，同时 `targetIsPlayer` 为 1，于是 PvP 规则会拒绝。 更新过的宿主还会为已知目标提供 `targetId`（SNBT long）。不要从格子位置去推断它。 |
| <span id="PLAYER_CHANGE_GAME_MODE"></span>`PLAYER_CHANGE_GAME_MODE` | `"PlayerChangeGameModeEvent"` | 可以取消。玩家切换游戏模式，包括通过 `/gamemode` 和其他插件的调用。 |
| <span id="PLAYER_DROP_ITEM"></span>`PLAYER_DROP_ITEM` | `"PlayerDropItemEvent"` | 可以取消。丢出物品，手动丢弃和从物品栏界面拖出去都算。 |
| <span id="PLAYER_INTERACT_ENTITY"></span>`PLAYER_INTERACT_ENTITY` | `"PlayerInteractEntityEvent"` | 可取消。右键实体：村民交易、喂动物、剪羊毛。 更新过的宿主会为已知目标提供 `targetId`（SNBT long），与位置无关。 |
| <span id="PLAYER_STEP_ON_PRESSURE_PLATE"></span>`PLAYER_STEP_ON_PRESSURE_PLATE` | `"PlayerStepOnPressurePlateEvent"` | 可以取消。玩家踩上压力板或绊线。内部按（玩家，位置）节流，每 250 毫秒最多触发一次。 |
| <span id="ACTOR_STEP_ON_PRESSURE_PLATE"></span>`ACTOR_STEP_ON_PRESSURE_PLATE` | `"ActorStepOnPressurePlateEvent"` | 可以取消。同上，但针对非玩家的实体，用的是另一张节流表。 |
| <span id="PLAYER_SPAWN_PROJECTILE"></span>`PLAYER_SPAWN_PROJECTILE` | `"PlayerSpawnProjectileEvent"` | 可以取消。玩家发射一个弹射物：雪球、末影珍珠、箭、三叉戟、弩射出的烟花。 |
| <span id="PLAYER_PUSH_ENTITY"></span>`PLAYER_PUSH_ENTITY` | `"PlayerPushEntityEvent"` | 可以取消。玩家推动一个实体。内部有节流。 |
| <span id="PLAYER_RIDE"></span>`PLAYER_RIDE` | `"PlayerRideEvent"` | 可以取消。玩家骑上一个载具。 |
| <span id="ACTOR_RIDE"></span>`ACTOR_RIDE` | `"ActorRideEvent"` | 可以取消。非玩家的实体骑上一个载具，比如村民坐船、猪坐矿车。 载荷用 `passenger` 和 `passengerId`，没有 `_player`。 |
| <span id="PLAYER_TAKE_ENTITY"></span>`PLAYER_TAKE_ENTITY` | `"PlayerTakeEntityEvent"` | 可以取消。玩家捡起一个弹射物实体，比如箭或三叉戟。 |
| <span id="PLAYER_OPEN_CONTAINER"></span>`PLAYER_OPEN_CONTAINER` | `"PlayerOpenContainerEvent"` | 可以取消。玩家打开一个容器。 |
| <span id="PLAYER_START_DESTROY_BLOCK"></span>`PLAYER_START_DESTROY_BLOCK` | `"PlayerStartDestroyBlockEvent"` | 只能观察，在原函数之前发出，用于记录是谁开始挖哪一格。 |
| <span id="PLAYER_CHANGE_DIMENSION"></span>`PLAYER_CHANGE_DIMENSION` | `"PlayerChangeDimensionEvent"` | 可取消，且可以改写目标。玩家因任何原因更换维度：传送门、传送、`/execute in`、重生。 载荷：`from` `from_x` `from_y` `from_z` `to` `to_x` `to_y` `to_z` `use_portal` `respawn` `_player`。 `use_portal` 区分走进传送门和被传送；把两者一样对待的规则会让写它的人吃惊。 回答 `to`，或同时回答 `to_x` `to_y` `to_z` 三者，就会改道这次转移，随后由引擎自己完成。 如果改在回调里直接传送，玩家还站在传送门里时会再次进入这个事件，并且每刻重复。 |
| <span id="PLAYER_CHANGED_DIMENSION"></span>`PLAYER_CHANGED_DIMENSION` | `"PlayerChangedDimensionEvent"` | 观察引擎已完成的维度变更。载荷：`from`、`to`、`_player`。 |
| <span id="PLAYER_DIMENSION_TRANSFER"></span>`PLAYER_DIMENSION_TRANSFER` | `"PlayerDimensionTransferEvent"` | 可取消。所有改道都处理完之后、把转移提交给引擎之前的最终准入。 载荷与 [`PLAYER_CHANGE_DIMENSION`](event-names.md#PLAYER_CHANGE_DIMENSION) 相同；对这个事件的回答不能再改道。 |
| <span id="PLAYER_DIMENSION_TRANSFER_ACCEPTED"></span>`PLAYER_DIMENSION_TRANSFER_ACCEPTED` | `"PlayerDimensionTransferAcceptedEvent"` | 请求已到达 Bedrock 的转移管理器。只读；是否成功到达是另一回事。 |
| <span id="PLAYER_STATE_INPUT"></span>`PLAYER_STATE_INPUT` | `"PlayerStateInputEvent"` | 已识别玩家发来的可取消游戏数据包，在原版处理之前。 不包括登录、加载、重生和关闭容器的确认包。 载荷：`dim`、`packet`、`_player`。 |
| <span id="PLAYER_KEEP_INVENTORY"></span>`PLAYER_KEEP_INVENTORY` | `"PlayerKeepInventoryEvent"` | 在 Bedrock 结算玩家死亡之前。选择 `keep` 即对这次死亡应用保留物品栏。 载荷：`dim`、`_player`。存档的游戏规则不变。 |
| <span id="PORTAL_CREATE"></span>`PORTAL_CREATE` | `"PortalCreateEvent"` | 可以取消。一个框架即将变成下界传送门。 它在引擎量好框架、找到火之后触发，所以使用方不需要自己做任何几何计算。载荷：`dim` `x` `y` `z`。 里面没有玩家：火可以来自发射器、闪电和蔓延，按玩家判断的规则会漏掉这些情况。 |
| <span id="HOPPER_TRANSFER"></span>`HOPPER_TRANSFER` | `"HopperTransferEvent"` | 只能观察。漏斗转移了一个物品。载荷：`x` `y` `z` `slot` `item` `count` `old_item` `old_count`。 |
| <span id="PLAYER_USE_ITEM_ON"></span>`PLAYER_USE_ITEM_ON` | `"PlayerUseItemOnEvent"` | 可以取消。玩家对一个方块使用物品，放置它，或者拿着它右键。 |
| <span id="HOPPER_SEARCH_ITEM"></span>`HOPPER_SEARCH_ITEM` | `"HopperSearchItemEvent"` | 可取消。漏斗或漏斗矿车即将拉进一个物品，来源是上方的容器，或者落在上方的掉落物。和 [`HOPPER_TRANSFER`](event-names.md#HOPPER_TRANSFER) 不同，它在物品移动之前触发，并带着维度；取消它，引擎就当作什么都没移动，漏斗稍后会再试。它能挡住一块地上的漏斗把下一块地上的箱子抽空。 载荷：`x` `y` `z` `dim` `minecart` `fromEntity` `item` `count` `slot` `face`，有字段读不出来时还带 `partial`。`x` `y` `z` 是漏斗所在的方块坐标，掉落物的 `fromEntity` 为 1。 |
| <span id="HOPPER_PUSH_OUT"></span>`HOPPER_PUSH_OUT` | `"HopperPushOutEvent"` | 可取消。漏斗或漏斗矿车即将把一个物品推进它朝向的容器。载荷和 [`HOPPER_SEARCH_ITEM`](event-names.md#HOPPER_SEARCH_ITEM) 相同，其中 `face` 是漏斗推向的那一侧。它能挡住一块地上的漏斗把东西塞进下一块地上的箱子。 |
| <span id="DISPENSE_ITEM"></span>`DISPENSE_ITEM` | `"DispenseItemEvent"` | 可取消。发射器即将把一个物品弹到世界里。这不是谁的操作，所以没有玩家事件看得到它，而朝着地界边缘的发射器会够到邻居那一侧。取消后物品留在发射器里。 载荷：`x` `y` `z` `dim` `item` `count` `slot` `face`，有字段读不出来时还带 `partial`。 |
| <span id="COMMAND_BLOCK_EXECUTE"></span>`COMMAND_BLOCK_EXECUTE` | `"CommandBlockExecuteEvent"` | 可取消。命令方块或命令方块矿车即将执行它的命令。来源不是玩家，所以 [`EXECUTING_COMMAND`](event-names.md#EXECUTING_COMMAND) 永远不会报告它。取消就是这条命令不执行。 载荷：`command` `x` `y` `z` `dim` `minecart`，有字段读不出来时还带 `partial`。 |
| <span id="WITHER_DESTROY"></span>`WITHER_DESTROY` | `"WitherDestroyEvent"` | 可取消。凋零即将破坏它身体周围的方块，它在生成时、受伤时和冲撞时都会这样做。这既不是爆炸也不是玩家。 载荷：`x` `y` `z` `dim` `range` `attackType` `witherId`。 |
| <span id="RESPAWN_ANCHOR_EXPLODE"></span>`RESPAWN_ANCHOR_EXPLODE` | `"RespawnAnchorExplodeEvent"` | 可取消。玩家在下界以外右键一个已充能的重生锚，它会爆炸。用荧石充能不会触发任何事件。取消后锚和玩家都保持原样。 载荷：`x` `y` `z` `dim` `charge` `_player`。 |
| <span id="PLAYER_USE_RESPAWN_ANCHOR"></span>`PLAYER_USE_RESPAWN_ANCHOR` | `"PlayerUseRespawnAnchorEvent"` | 可取消。玩家在下界右键一个已充能的重生锚，它会成为玩家的重生点。载荷和 [`RESPAWN_ANCHOR_EXPLODE`](event-names.md#RESPAWN_ANCHOR_EXPLODE) 相同。 |
| <span id="PLAYER_ATTACK_BLOCK"></span>`PLAYER_ATTACK_BLOCK` | `"PlayerAttackBlockEvent"` | 可取消。玩家开始敲击一个方块。它挂在“开始破坏”请求的处理函数上，比 [`PLAYER_START_DESTROY_BLOCK`](event-names.md#PLAYER_START_DESTROY_BLOCK) 更早运行，所以取消它能在游戏模式得知之前就停止挖掘。 载荷：`x` `y` `z` `dim` `face` `block` `_player`，其中 `block` 是被击中方块的类型名， 读不出来时为空。 |
| <span id="PLAYER_USE_BUCKET_PLACE"></span>`PLAYER_USE_BUCKET_PLACE` | `"PlayerUseBucketPlaceEvent"` | 可取消。桶即将把它的液体放进一个格子。这既不是放置方块也不是破坏方块，所以那两个事件都看不到它。取消就是引擎对“桶没倒出来”的回答。 载荷：`x` `y` `z` `dim` `face` `item` `block` `byPlayer`，玩家操作时还带 `_player`，有字段读不出来时带 `partial`。`block` 是桶里的液体。 |
| <span id="PLAYER_USE_BUCKET_TAKE"></span>`PLAYER_USE_BUCKET_TAKE` | `"PlayerUseBucketTakeEvent"` | 可取消。空桶即将从一个格子里取走液体或细雪。载荷和 [`PLAYER_USE_BUCKET_PLACE`](event-names.md#PLAYER_USE_BUCKET_PLACE) 相同，其中 `block` 是瞄准的方块。 |
| <span id="PLAYER_CONSUME_TOTEM"></span>`PLAYER_CONSUME_TOTEM` | `"PlayerConsumeTotemEvent"` | 可取消。不死图腾即将救下一名玩家。取消后不消耗图腾，死亡照常发生，适合一击必死的玩法。 载荷：`x` `y` `z` `dim` `_player`。 |
| <span id="PLAYER_DEATH_PROTECTION"></span>`PLAYER_DEATH_PROTECTION` | `"PlayerDeathProtectionEvent"` | 未装备图腾的玩家受到最终致死伤害且未被原版救下时触发，虚空和自毁除外。若 `cancelled` 为真，说明其他监听者已接管；否则在支付代价后选择 `protect`，使玩家保留 1 点生命值。载荷：`x` `y` `z` `dim` `_player` `cause`。 |
| <span id="PLAYER_STOP_SLEEP"></span>`PLAYER_STOP_SLEEP` | `"PlayerStopSleepEvent"` | 只观察，在 origin 之前发出，所以回调看到的玩家还在床上。它是 [`PLAYER_SLEEP`](event-names.md#PLAYER_SLEEP) 的另一半。 载荷：`x` `y` `z` `dim` `forceful` `updateLevelList` `_player`。 |
| <span id="EXPLOSION_BLOCKS"></span>`EXPLOSION_BLOCKS` | `"ExplosionBlocksEvent"` | 可取消。爆炸已经算出它会波及哪些方块，正要把它们毁掉。这是 [`EXPLOSION`](event-names.md#EXPLOSION) 更细的那一半，后者只能拒绝整场爆炸：在这里，地块可以保住自己的方块，其余的照炸。 载荷：`x` `y` `z` `dim` `radius` `sourceIsPlayer` `sourceId` `source` `count` `truncated` 和 `blocks:[[x,y,z],...]`，来源读不出来时还带 `partial`。格子超过 16384 个时 `blocks` 为空、`truncated` 为 1，决定不了的订阅者应当取消。 回复 `keep:[[x,y,z],...]` 把这些格子从爆炸里拿掉，或者取消爆炸。所有订阅者的格子会合在一起保留，所以一个订阅者保护某个格子就够了。不是三个整数组成的列表的元素会被跳过并写进日志。 |
| <span id="BLOCK_INTERACTED"></span>`BLOCK_INTERACTED` | `"BlockInteractedEvent"` | 可取消。玩家右键一个会有反应的方块：门、按钮、拉杆、容器、工作台、床。它是在手持物品之下判定的，所以 [`PLAYER_USE_ITEM_ON`](event-names.md#PLAYER_USE_ITEM_ON) 看不到空手按拉杆。 载荷：`x` `y` `z` `dim` `face` `block` `_player`。 |
| <span id="NPC_COMMAND"></span>`NPC_COMMAND` | `"NpcCommandEvent"` | 可取消。玩家按下 NPC 对话里一个会执行命令的按钮，在命令执行之前询问。执行哪些命令是 NPC 作者的决定，不是玩家的。取消就是这个按钮什么也不做。 载荷：`x` `y` `z` `dim` `npc` `npcId` `actionIndex` `scene` `command` `_player`，命令读不出来时还带 `partial`。`command` 是这个动作的各条命令用分号连起来的文本。 |
| <span id="PLAYER_PULL_FISHING_HOOK"></span>`PLAYER_PULL_FISHING_HOOK` | `"PlayerPullFishingHookEvent"` | 可取消。鱼钩即将把钩到的东西往钓鱼的人拉过去：物品、生物、另一名玩家。取消后那个实体留在原地。 载荷：`x` `y` `z` `dim` `pulled` `pulledId` `pulledIsPlayer` `item` `_player`，被拉的实体读不出来时还带 `partial`。被拉的是地上的物品时 `item` 有值。没有玩家主人的鱼钩不上报。 |
| <span id="PORTAL_SPAWN_PIG_ZOMBIE"></span>`PORTAL_SPAWN_PIG_ZOMBIE` | `"PortalSpawnPigZombieEvent"` | 可取消。下界传送门即将生成一只僵尸猪灵。取消就是这一刻不生成。门框是引擎在这个线程上最后量过的那一个，它总是在询问之前刚量过。 载荷：`x` `y` `z` `dim` `axis`。 |
| <span id="ACTOR_GET_EFFECT"></span>`ACTOR_GET_EFFECT` | `"ActorGetEffectEvent"` | 可取消。一个实体即将获得一个效果，或者被续上一个。取消后它保持原样。 载荷：`effect` `effectId` `amplifier` `duration` `updated` `x` `y` `z` `dim` `actor` `actorId`，玩家还带 `_player`，有字段读不出来时带 `partial`。实体已经有这个效果时 `updated` 为 1。 |
| <span id="ACTOR_REMOVE_EFFECT"></span>`ACTOR_REMOVE_EFFECT` | `"ActorRemoveEffectEvent"` | 只观察，在 origin 之前发出。一个效果正从实体身上被移除。引擎是在效果已经没了之后才运行它的，在这里取消会留下一个已经不存在的效果的修饰值，所以想留住一个效果，就去拦住移除它的来源。载荷和 [`ACTOR_GET_EFFECT`](event-names.md#ACTOR_GET_EFFECT) 相同，只是没有 `updated`。 |
| <span id="PLAYER_SET_ARMOR"></span>`PLAYER_SET_ARMOR` | `"PlayerSetArmorEvent"` | 可取消。玩家的盔甲槽即将被设置，穿上、脱下和替换都算。取消后这个槽保持原样。 载荷：`slot` `item` `count` `x` `y` `z` `dim` `_player`，物品读不出来时还带 `partial`。槽被清空时 `item` 为空。 |
| <span id="PLAYER_OPEN_INVENTORY"></span>`PLAYER_OPEN_INVENTORY` | `"PlayerOpenInventoryEvent"` | 可取消。玩家打开自己的背包界面。[`PLAYER_OPEN_CONTAINER`](event-names.md#PLAYER_OPEN_CONTAINER) 管的是容器方块，看不到这个。 载荷：`x` `y` `z` `dim` `_player`。 |
| <span id="PLAYER_OPEN_CONTAINER_SCREEN"></span>`PLAYER_OPEN_CONTAINER_SCREEN` | `"PlayerOpenContainerScreenEvent"` | 可取消。容器界面即将为玩家打开，不管属于谁：容器方块、运输矿车、马。取消即界面不打开。 载荷：`x` `y` `z` `dim` `owner` `_player`，`owner` 为 `block`、`actor`、`none` 之一； 属于方块时带 `ownerX` `ownerY` `ownerZ`，属于实体时带 `ownerId` 和 `ownerType`（其类型名）。 |
| <span id="PLAYER_CLOSE_CONTAINER"></span>`PLAYER_CLOSE_CONTAINER` | `"PlayerCloseContainerEvent"` | 只观察，在 origin 之前发出，所以回调看到的界面还开着。玩家不再看着一个容器方块：关掉界面、断开连接，或者活塞把方块推走了。只上报属于容器方块的界面。 载荷：`x` `y` `z` `dim` `block` `_player`。 |
| <span id="CONTAINER_CHANGE"></span>`CONTAINER_CHANGE` | `"ContainerChangeEvent"` | 只观察。玩家打开着的容器方块的一个格子变了。它在格子已经装上新物品之后才运行。 载荷：`x` `y` `z` `dim` `slot` `oldItem` `oldCount` `newItem` `newCount` `_player`，物品读不出来时还带 `partial`。`slot` 按玩家界面的数法计。 |
| <span id="PLAYER_INVENTORY_CHANGE"></span>`PLAYER_INVENTORY_CHANGE` | `"PlayerInventoryChangeEvent"` | 只观察。玩家某个容器里的一叠物品变了，不管原因：捡起、合成、命令、别的模组。它不是 [`PLAYER_CHANGE_SLOT`](event-names.md#PLAYER_CHANGE_SLOT)，那个是手持格子在动。它在物品变了之后才运行，所以要拦就拦原因。 载荷：`slot` `oldItem` `oldCount` `newItem` `newCount` `forceBalanced` `x` `y` `z` `dim` `_player`，物品读不出来时还带 `partial`。 |
| <span id="SCORE_CHANGED"></span>`SCORE_CHANGED` | `"ScoreChangedEvent"` | 只观察。一个分数有了新值，不管是谁改的：命令、命令方块、别的模组。 载荷：`objective` `displayName` `score` `kind` `name` `entityId`，在线的玩家还带 `_player`，有字段读不出来时带 `partial`。`kind` 是 `player`、`entity` 或 `fake`，`entityId` 是玩家或实体的 id，`name` 是虚拟玩家的名字。 |
| <span id="PROJECTILE_CREATED"></span>`PROJECTILE_CREATED` | `"ProjectileCreatedEvent"` | 只观察。引擎成功创建了一个投射物。 载荷：`x` `y` `z` `dim` `projectile` `projectileId`；引擎提供了生成者时还带 `spawner` 和 `spawnerId`，生成者是玩家时还带 `_player`；字段读不出来时带 `partial`。坐标是投射物的位置，实体字段是类型名和唯一 ID，不是存活实体句柄。 |
| <span id="PROJECTILE_HIT_ENTITY"></span>`PROJECTILE_HIT_ENTITY` | `"ProjectileHitEntityEvent"` | 只观察，在 origin 之前发出。一个投射物击中了一个实体。 载荷：`x` `y` `z` `dim` `projectile` `projectileId` `target` `targetId` `targetIsPlayer`，位置是投射物的。要拦住一个投射物，就在 [`PLAYER_SPAWN_PROJECTILE`](event-names.md#PLAYER_SPAWN_PROJECTILE) 拒绝它的发射。 |
| <span id="PROJECTILE_HIT_BLOCK"></span>`PROJECTILE_HIT_BLOCK` | `"ProjectileHitBlockEvent"` | 只观察，在 origin 之前发出。一个投射物击中了一个方块。 载荷：`x` `y` `z` `dim` `block` `projectile` `projectileId`，位置是被击中的方块的。 |
| <span id="ACTOR_TRANSFORM"></span>`ACTOR_TRANSFORM` | `"ActorTransformEvent"` | 只观察。一个实体被另一个实体取代，新实体换了 id 站在原来的位置上，比如村民变成僵尸村民。 载荷：`x` `y` `z` `dim` `from` `fromId` `to` `toId`，新实体读不出来时还带 `partial`。位置是新实体的。 |
| <span id="ACTOR_DESTROY_BLOCK"></span>`ACTOR_DESTROY_BLOCK` | `"ActorDestroyBlockEvent"` | 可取消。一只生物即将拿走或破坏一个方块，比如末影人捡起一个。这不是谁的操作，所以没有玩家事件看得到它。取消就是引擎自己的 Cancel 回答，方块留在原处。 载荷：`x` `y` `z` `dim` `actor` `actorId` `block`，方块读不出来时还带 `partial`。位置是这个实体想改动的那个格子。 |
| <span id="ACTOR_PICKUP_ITEM"></span>`ACTOR_PICKUP_ITEM` | `"ActorPickupItemEvent"` | 可取消。一个实体即将把地上的一件物品捡起来，玩家也算。取消后物品留在原地。 载荷：`x` `y` `z` `dim` `actor` `actorId` `item` `itemId`，玩家捡的时候还带 `_player`，物品读不出来时带 `partial`。位置是物品的。 |
| <span id="ACTOR_CHANGE_DIMENSION"></span>`ACTOR_CHANGE_DIMENSION` | `"ActorChangeDimensionEvent"` | 可取消。一个不是玩家的实体即将去另一个维度：穿过传送门的掉落物、生物、矿车或船。玩家有 [`PLAYER_CHANGE_DIMENSION`](event-names.md#PLAYER_CHANGE_DIMENSION)。取消就是它留在原地。 载荷：`x` `y` `z` `dim` `from` `to` `actor` `actorId`，实体读不出来时还带 `partial`。`dim` 和 `from` 是它现在所在的维度，`to` 是它要去的那个。 |
| <span id="DRAGON_EGG_TELEPORT"></span>`DRAGON_EGG_TELEPORT` | `"DragonEggTeleportEvent"` | 可取消。一枚龙蛋即将跳到别处。取消后它留在原地。它要跳去的格子此时还不知道。 载荷：`x` `y` `z` `dim`。 |
| <span id="BLOCK_FALL"></span>`BLOCK_FALL` | `"BlockFallEvent"` | 可取消。一个失去支撑的方块即将变成下落的方块：沙子、沙砾、铁砧。取消后它悬在原处。 载荷：`x` `y` `z` `dim` `block` `creative`，方块读不出来时还带 `partial`。创造模式玩家的操作引起它时 `creative` 为 1。 |
| <span id="SCULK_BLOCK_GROWTH"></span>`SCULK_BLOCK_GROWTH` | `"SculkBlockGrowthEvent"` | 可取消。一份幽匿电荷即将被花掉，把一个格子变成幽匿方块。取消就是引擎对“电荷没有用掉”的回答，那个格子保持原样。属于世界生成的调用不会被询问。 载荷：`x` `y` `z` `dim`。 |
| <span id="DRAGON_RESPAWN"></span>`DRAGON_RESPAWN` | `"DragonRespawnEvent"` | 可取消。末地战斗即将在末影龙被杀死之后再造一条。全新末地的第一条龙不会被询问。取消后末地保持没有龙，直到下一次尝试。 载荷：`dim`，总是末地。 |
| <span id="REDSTONE_UPDATE"></span>`REDSTONE_UPDATE` | `"RedstoneUpdateEvent"` | 可取消。电路组件即将更新，或侦测器即将发出脉冲。`x`、`y`、`z` 和 `dim` 标识方块位置与维度。`strength` 是新的信号强度，`isFirstTime` 表示此次是否为该组件的首次更新。侦测器开始脉冲时，强度为 15，`isFirstTime` 为假。取消只跳过当前更新，其他组件继续运行。 Pier 可以使用自身的 hook，也可以复用已启用的 iListenAttentively 事件。两种来源向同一订阅提供相同的字段。 |
| <span id="PLACEMENT_CHECK"></span>`PLACEMENT_CHECK` | `"PlacementCheckEvent"` | 方块放置判定前触发，含目标位置、面、方块及放置者。支持 allow、deny、ignore_entities、test_as_stone。 |
| <span id="CHEST_OPEN_CHECK"></span>`CHEST_OPEN_CHECK` | `"ChestOpenCheckEvent"` | 箱盖可开启性检查后触发，含 allowed 及已知的交互玩家。可选择 allow 或 deny。 |
| <span id="HOPPER_SLOT_WRITE"></span>`HOPPER_SLOT_WRITE` | `"HopperSlotWriteEvent"` | 漏斗转移过程中、写入槽位前触发。含维度、位置、输出面、槽位、物品类型、显示名、自定义名和数量。选择 consume 将写入空物品堆。 |
| <span id="PLAYER_INPUT"></span>`PLAYER_INPUT` | `"PlayerInputEvent"` | 服务器处理玩家输入包前触发。取消可阻止此包改变服务端玩家状态。 |
| <span id="PLAYER_PORTAL_CHECK"></span>`PLAYER_PORTAL_CHECK` | `"PlayerPortalCheckEvent"` | 检查玩家能否通过传送门前触发。取消可拒绝此次传送。 |
| <span id="PLAYER_MINE_PROGRESS"></span>`PLAYER_MINE_PROGRESS` | `"PlayerMineProgressEvent"` | 继续挖掘前触发。选择 bind_target 会在挖掘进度为零时设置当前目标。 |
| <span id="PLAYER_PICK_BLOCK"></span>`PLAYER_PICK_BLOCK` | `"PlayerPickBlockEvent"` | 服务器处理选取方块请求前触发，包含目标和 with_data。设置替代物品后可取消原请求。 |
| <span id="PLAYER_ITEM_USE_START"></span>`PLAYER_ITEM_USE_START` | `"PlayerItemUseStartEvent"` | 在服务端使用物品前触发，提供玩家、使用方式、是否消耗、槽位及物品标识。用 [`Event::used_stack`](event.md#Event.used_stack) 读取原始物品和数据。 |
| <span id="PLAYER_ITEM_USE_FINISH"></span>`PLAYER_ITEM_USE_FINISH` | `"PlayerItemUseFinishEvent"` | 使用物品后触发，提供原物品标识、槽位、剩余数量和是否为空。可调用 [`Event::replace_used_stack`](event.md#Event.replace_used_stack) 或选择 `refill_from_slot`。 |
| <span id="PLAYER_TOTEM_CHECK"></span>`PLAYER_TOTEM_CHECK` | `"PlayerTotemCheckEvent"` | 玩家开始消耗图腾时触发。自行处理物品后选择 consumed 返回真，或选择 skip 返回假。 |
| <span id="PLAYER_LOADED"></span>`PLAYER_LOADED` | `"PlayerLoadedEvent"` | 在读档成功、控制权交还引擎之前触发。可读取 `mode`，用 [`Event::set_loaded_movement`](event.md#Event.set_loaded_movement) 恢复本次会话的移动状态。 |
| <span id="PLAYER_MODE_CHANGED"></span>`PLAYER_MODE_CHANGED` | `"PlayerModeChangedEvent"` | 服务器应用玩家游戏模式后触发。 |
| <span id="PLAYER_HURT_RESULT"></span>`PLAYER_HURT_RESULT` | `"PlayerHurtResultEvent"` | 引擎处理玩家伤害后触发；生命值未改变的情况也包括在内。 |
| <span id="BLOCK_LOOT"></span>`BLOCK_LOOT` | `"BlockLootEvent"` | 生成方块掉落物前触发。选择 self_item 掉落一个对应物品，选择 none 使掉落为空。 |
| <span id="MOVING_BLOCK_DROPS"></span>`MOVING_BLOCK_DROPS` | `"MovingBlockDropsEvent"` | 移动方块产生掉落前触发。选择 unwrap 会先还原所携带的方块和方块实体，再继续计算掉落。 |
| <span id="PISTON_PART_BREAK"></span>`PISTON_PART_BREAK` | `"PistonPartBreakEvent"` | 活塞破坏成对方块前触发。second 给出另一格的位置；选择 drop_secondary 会处理另一部分及液体的掉落，并将其从待破坏列表移除。 |
| <span id="PISTON_COLLISION"></span>`PISTON_COLLISION` | `"PistonCollisionEvent"` | 移动方块推动实体前触发，含 block 和 slime。选择 preserve_axes 会在引擎速度分量为零的轴上保留原速度。 |
| <span id="FALLING_BLOCK_TELEPORT"></span>`FALLING_BLOCK_TELEPORT` | `"FallingBlockTeleportEvent"` | 下落方块传送前触发。选择 keep_falling 可使其传送后继续下落。 |
| <span id="PORTAL_SPAWN_ROLL"></span>`PORTAL_SPAWN_ROLL` | `"PortalSpawnRollEvent"` | 传送门刷怪掷骰成功后触发。选择 manual 可抑制默认生成；本刻结束时由 PortalTickFinishedEvent 提供位置。 |
| <span id="PORTAL_TICK_FINISHED"></span>`PORTAL_TICK_FINISHED` | `"PortalTickFinishedEvent"` | 同一传送门刻中成功的掷骰选择 manual 后，在该刻结束时触发。含位置、维度和轴向。 |
| <span id="MACHINE_ITEM_COST"></span>`MACHINE_ITEM_COST` | `"MachineItemCostEvent"` | 发射器或投掷器消耗物品前触发。选择 keep 保留物品；若物品成功转入其他容器，来源仍会扣除。 |
| <span id="PLAYER_DROPPED_STACK"></span>`PLAYER_DROPPED_STACK` | `"PlayerDroppedStackEvent"` | 玩家成功丢弃物品后触发。stack 是完整物品复合标签；randomly 表示是否随机抛出。 |
| <span id="VILLAGE_ADDED"></span>`VILLAGE_ADDED` | `"VillageAddedEvent"` | 村庄登记到所在维度的管理器后触发。`uuid` 和 `dim` 标识村庄，`restored` 表示这条记录来自维度初始化。若需保留初始顺序，请在加载世界前订阅。稍后订阅时可用 `World::village_summaries` 取得当前清单。 |
| <span id="VILLAGE_TICK"></span>`VILLAGE_TICK` | `"VillageTickEvent"` | 村庄更新前触发，提供村庄 UUID、维度和当前刻。 |
| <span id="SERVER_LEVEL_TICK_END"></span>`SERVER_LEVEL_TICK_END` | `"ServerLevelTickEndEvent"` | 每次世界模拟完成一刻后，在服务端线程触发。`tick` 是当前世界的刻号。冻结且没有步进的帧不触发事件。单步或一帧内执行多刻时，每个实际完成的刻各触发一次。 |
| <span id="PLAYER_TRY_PLACE_BLOCK"></span>`PLAYER_TRY_PLACE_BLOCK` | `"PlayerTryPlaceBlockEvent"` | 放置之前，游戏协调器上的玩家和实际的方块变体。 载荷：`_player`、`block`、`dim`、`x`、`y`、`z`、`face`。 |
| <span id="ALL_REGISTRY"></span>`ALL_REGISTRY` | `&[ KEY_INPUT, PLAYER_JOIN, PLAYER_CONNECT, PLAYER_DISCONNECT, PLAYER_DIE, PLAYER_RESPAWN, PLAYER_CHAT, PLAYER_DESTROY_BLOCK, PLAYER_PLACING_BLOCK, PLAYER_PLACED_BLOCK, PLAYER_INTERACT_BLOCK, PLAYER_USE_ITEM, PLAYER_PICK_UP_ITEM, PLAYER_ATTACK, PLAYER_SWING, PLAYER_JUMP, PLAYER_SNEAKING, PLAYER_SNEAKED, PLAYER_SPRINTING, PLAYER_SPRINTED, PLAYER_ADD_EXPERIENCE, PLAYER_CHANGE_PERM, PLAYER_LEFT_CLICK, PLAYER_RIGHT_CLICK, ACTOR_HURT, MOB_DIE, SPAWNING_MOB, SPAWNED_MOB, BLOCK_CHANGED, FIRE_SPREAD, SERVER_STARTED, SERVER_STOPPING, SERVER_LEVEL_TICK, EXECUTING_COMMAND, EXECUTED_COMMAND, ]` | 本 SDK 声明的规范注册表 ID，与宿主的能力包无关。 |
| <span id="ALL_SYNTHETIC"></span>`ALL_SYNTHETIC` | `&[ PLAYER_TRY_PLACE_BLOCK, BLOCK_LOOT, MOVING_BLOCK_DROPS, PISTON_PART_BREAK, PISTON_COLLISION, FALLING_BLOCK_TELEPORT, PORTAL_SPAWN_ROLL, PORTAL_TICK_FINISHED, MACHINE_ITEM_COST, PLAYER_DROPPED_STACK, VILLAGE_ADDED, VILLAGE_TICK, SERVER_LEVEL_TICK_END, PLACEMENT_CHECK, CHEST_OPEN_CHECK, HOPPER_SLOT_WRITE, PLAYER_INPUT, PLAYER_PORTAL_CHECK, PLAYER_MINE_PROGRESS, PLAYER_PICK_BLOCK, PLAYER_ITEM_USE_START, PLAYER_ITEM_USE_FINISH, PLAYER_TOTEM_CHECK, PLAYER_LOADED, PLAYER_CHANGED_DIMENSION, PLAYER_DIMENSION_TRANSFER, PLAYER_DIMENSION_TRANSFER_ACCEPTED, PLAYER_STATE_INPUT, PLAYER_KEEP_INVENTORY, PLAYER_MODE_CHANGED, PLAYER_HURT_RESULT, BLOCK_DESTROY, EXPLOSION, LIQUID_FLOW, FARMLAND_DECAY, PISTON_PUSH, CHEST_PAIR, SPAWN_ITEM_ACTOR, WEATHER_CHANGE, PLAYER_SLEEP, PLAYER_CHANGE_SLOT, PLAYER_USE_ITEM_COMPLETE, ARMOR_STAND_SWAP_ITEM, PLAYER_ATTACK_ITEM_FRAME, PLAYER_OPERATED_ITEM_FRAME, PLAYER_EDIT_SIGN, PLAYER_ATTACK_TARGET, PLAYER_CHANGE_GAME_MODE, PLAYER_DROP_ITEM, PLAYER_INTERACT_ENTITY, PLAYER_STEP_ON_PRESSURE_PLATE, ACTOR_STEP_ON_PRESSURE_PLATE, PLAYER_SPAWN_PROJECTILE, PROJECTILE_CREATED, PLAYER_PUSH_ENTITY, PLAYER_RIDE, ACTOR_RIDE, PLAYER_TAKE_ENTITY, PLAYER_OPEN_CONTAINER, PLAYER_START_DESTROY_BLOCK, PLAYER_CHANGE_DIMENSION, PORTAL_CREATE, HOPPER_TRANSFER, PLAYER_USE_ITEM_ON, HOPPER_SEARCH_ITEM, HOPPER_PUSH_OUT, DISPENSE_ITEM, COMMAND_BLOCK_EXECUTE, WITHER_DESTROY, RESPAWN_ANCHOR_EXPLODE, PLAYER_USE_RESPAWN_ANCHOR, PLAYER_ATTACK_BLOCK, PLAYER_USE_BUCKET_PLACE, PLAYER_USE_BUCKET_TAKE, PLAYER_CONSUME_TOTEM, PLAYER_DEATH_PROTECTION, PLAYER_STOP_SLEEP, EXPLOSION_BLOCKS, BLOCK_INTERACTED, NPC_COMMAND, PLAYER_PULL_FISHING_HOOK, PORTAL_SPAWN_PIG_ZOMBIE, ACTOR_GET_EFFECT, ACTOR_REMOVE_EFFECT, PLAYER_SET_ARMOR, PLAYER_OPEN_INVENTORY, PLAYER_OPEN_CONTAINER_SCREEN, PLAYER_CLOSE_CONTAINER, CONTAINER_CHANGE, PLAYER_INVENTORY_CHANGE, SCORE_CHANGED, PROJECTILE_HIT_ENTITY, PROJECTILE_HIT_BLOCK, ACTOR_TRANSFORM, PLAYER_REQUEST_ITEM_ACTION, ACTOR_DESTROY_BLOCK, ACTOR_PICKUP_ITEM, ACTOR_CHANGE_DIMENSION, DRAGON_EGG_TELEPORT, BLOCK_FALL, SCULK_BLOCK_GROWTH, DRAGON_RESPAWN, REDSTONE_UPDATE, ]` | 所有合成事件的 id。启动时拿它和 [`super::list()`](dimensions.md#fn.list) 对比，就能看出这个宿主编入了哪些能力包。 |
