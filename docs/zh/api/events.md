# 事件速查表

**150 个事件条目**，另列两个点击基类。Go、Zig 和 C++ 使用第一行的字符串；Rust 可用第二行的 `names::` 常量。点击常量看该事件的详细说明。表中 `ll::event::` 开头的是 LL 事件，裸名是 Pier 合成事件。合成事件标注编译目标，不代表已启用。

[四种语言订阅示例](#subscribe) · [取消与写回](#reply) · [载荷结构与缺失字段](../guide/event-payloads.md) · [仅客户端](#client)

用 `/pier events` 核对当前主机。字段后的 `?` 表示有条件出现，不是键名的一部分。

<div class="pier-events" markdown="1">

<div class="pier-event-group" markdown="1">

## 玩家会话、聊天与命令 {#session}

| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |
|---|---|---|---|
| <span id="PlayerConnectEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerConnectEvent`<br>[`PLAYER_CONNECT`](rust/event-names.md#PLAYER_CONNECT) | 玩家发起连接 | 可取消 | `_player` `networkIdentifier` `connectionRequest` |
| <span id="PlayerJoinEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerJoinEvent`<br>[`PLAYER_JOIN`](rust/event-names.md#PLAYER_JOIN) | 加入前，取消可拒绝进入 | 可取消 | `_player` |
| <span id="PlayerLoadedEvent" data-reply="edit" data-side="both"></span>`PlayerLoadedEvent`<br><small>BDS + 客户端</small> [`PLAYER_LOADED`](rust/event-names.md#PLAYER_LOADED) | 读档成功，交还控制权前 | 可改 `loadFlying` `loadNoClip` `loadFlySpeed` `loadVerticalFlySpeed` `loadTimeScale` | `_player` `dim` `mode` |
| <span id="PlayerDisconnectEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerDisconnectEvent`<br>[`PLAYER_DISCONNECT`](rust/event-names.md#PLAYER_DISCONNECT) | 玩家离开，已无法阻止 | 只读 | `_player` |
| <span id="PlayerChatEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerChatEvent`<br>[`PLAYER_CHAT`](rust/event-names.md#PLAYER_CHAT) | 聊天消息发送前 | 可取消<br>可改 `message` | `_player` `message` |
| <span id="ExecutingCommandEvent" data-reply="cancel" data-side="registry"></span>`ll::event::ExecutingCommandEvent`<br>[`EXECUTING_COMMAND`](rust/event-names.md#EXECUTING_COMMAND) | 执行玩家命令前 | 可取消 | `_player` `name` `command` `verb` `cancelled` |
| <span id="ExecutedCommandEvent" data-reply="observe" data-side="registry"></span>`ll::event::ExecutedCommandEvent`<br>[`EXECUTED_COMMAND`](rust/event-names.md#EXECUTED_COMMAND) | 执行玩家命令后 | 只读 | `_player` `name` `command` `verb` `cancelled` |
| <span id="ServerCommandRegisterEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServerCommandRegisterEvent` | 服务端注册命令 | 只读 | `commandRegistry` `isClientHostedServer` |
| <span id="ConsoleOutputtingEvent" data-reply="cancel" data-side="registry"></span>`ll::event::ConsoleOutputtingEvent` | 控制台输出前 | 可取消<br>可改 `message` | `message` |
| <span id="ConsoleOutputtedEvent" data-reply="observe" data-side="registry"></span>`ll::event::ConsoleOutputtedEvent` | 控制台输出结果 | 只读 | `message` `cancelled` |
| <span id="PlayerChangePermEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerChangePermEvent`<br>[`PLAYER_CHANGE_PERM`](rust/event-names.md#PLAYER_CHANGE_PERM) | 玩家权限变更前 | 可取消<br>可改 `permission` | `_player` `permission` |
| <span id="PlayerAddExperienceEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerAddExperienceEvent`<br>[`PLAYER_ADD_EXPERIENCE`](rust/event-names.md#PLAYER_ADD_EXPERIENCE) | 增加经验前 | 可取消<br>可改 `experience` | `_player` `experience` |
| <span id="ScoreChangedEvent" data-reply="observe" data-side="bds"></span>`ScoreChangedEvent`<br><small>BDS</small> [`SCORE_CHANGED`](rust/event-names.md#SCORE_CHANGED) | 计分板分值已改变 | 只读 | `objective` `displayName` `score` `kind` `name` `entityId` `_player?` |
| <span id="PlayerChangeGameModeEvent" data-reply="cancel" data-side="both"></span>`PlayerChangeGameModeEvent`<br><small>BDS + 客户端</small> [`PLAYER_CHANGE_GAME_MODE`](rust/event-names.md#PLAYER_CHANGE_GAME_MODE) | 切换游戏模式前 | 可取消 | `_player` `x` `y` `z` `dim` `from` `to` |
| <span id="PlayerModeChangedEvent" data-reply="observe" data-side="both"></span>`PlayerModeChangedEvent`<br><small>BDS + 客户端</small> [`PLAYER_MODE_CHANGED`](rust/event-names.md#PLAYER_MODE_CHANGED) | 游戏模式已生效 | 只读 | `_player` `dim` `mode` |

</div>

<div class="pier-event-group" markdown="1">

## 移动、输入与维度 {#movement}

| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |
|---|---|---|---|
| <span id="PlayerInputEvent" data-reply="cancel" data-side="both"></span>`PlayerInputEvent`<br><small>BDS + 客户端</small> [`PLAYER_INPUT`](rust/event-names.md#PLAYER_INPUT) | 处理玩家输入包前 | 可取消 | `_player` `dim` |
| <span id="PlayerStateInputEvent" data-reply="cancel" data-side="bds"></span>`PlayerStateInputEvent`<br><small>BDS</small> [`PLAYER_STATE_INPUT`](rust/event-names.md#PLAYER_STATE_INPUT) | 处理玩法包前，不含加载确认 | 可取消 | `_player` `dim` `packet` |
| <span id="PlayerJumpEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerJumpEvent`<br>[`PLAYER_JUMP`](rust/event-names.md#PLAYER_JUMP) | 玩家跳跃前 | 可取消 | `_player` `fromPosition` `toPosition` |
| <span id="PlayerSneakingEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerSneakingEvent`<br>[`PLAYER_SNEAKING`](rust/event-names.md#PLAYER_SNEAKING) | 开始潜行 | 可取消 | `_player` |
| <span id="PlayerSneakedEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerSneakedEvent`<br>[`PLAYER_SNEAKED`](rust/event-names.md#PLAYER_SNEAKED) | 结束潜行 | 可取消 | `_player` |
| <span id="PlayerSprintingEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerSprintingEvent`<br>[`PLAYER_SPRINTING`](rust/event-names.md#PLAYER_SPRINTING) | 开始疾跑 | 只读 | `_player` |
| <span id="PlayerSprintedEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerSprintedEvent`<br>[`PLAYER_SPRINTED`](rust/event-names.md#PLAYER_SPRINTED) | 结束疾跑 | 只读 | `_player` |
| <span id="PlayerRideEvent" data-reply="cancel" data-side="bds"></span>`PlayerRideEvent`<br><small>BDS</small> [`PLAYER_RIDE`](rust/event-names.md#PLAYER_RIDE) | 玩家乘骑前 | 可取消 | `_player` `x` `y` `z` `dim` `vehicle` `vehicleId` |
| <span id="ActorRideEvent" data-reply="cancel" data-side="bds"></span>`ActorRideEvent`<br><small>BDS</small> [`ACTOR_RIDE`](rust/event-names.md#ACTOR_RIDE) | 非玩家实体乘骑前 | 可取消 | `passenger` `passengerId` `x` `y` `z` `dim` `vehicle` `vehicleId` |
| <span id="PlayerPushEntityEvent" data-reply="cancel" data-side="bds"></span>`PlayerPushEntityEvent`<br><small>BDS</small> [`PLAYER_PUSH_ENTITY`](rust/event-names.md#PLAYER_PUSH_ENTITY) | 玩家推动实体前 | 可取消 | `_player` `x` `y` `z` `dim` `target` |
| <span id="PlayerSleepEvent" data-reply="cancel" data-side="bds"></span>`PlayerSleepEvent`<br><small>BDS</small> [`PLAYER_SLEEP`](rust/event-names.md#PLAYER_SLEEP) | 玩家上床前 | 可取消 | `_player` `x` `y` `z` `dim` |
| <span id="PlayerStopSleepEvent" data-reply="observe" data-side="bds"></span>`PlayerStopSleepEvent`<br><small>BDS</small> [`PLAYER_STOP_SLEEP`](rust/event-names.md#PLAYER_STOP_SLEEP) | 玩家离床时 | 只读 | `_player` `x` `y` `z` `dim` `forceful` `updateLevelList` |
| <span id="PlayerPortalCheckEvent" data-reply="cancel" data-side="both"></span>`PlayerPortalCheckEvent`<br><small>BDS + 客户端</small> [`PLAYER_PORTAL_CHECK`](rust/event-names.md#PLAYER_PORTAL_CHECK) | 检查玩家能否通过传送门前 | 可取消 | `_player` `dim` |
| <span id="PlayerChangeDimensionEvent" data-reply="cancel" data-side="bds"></span>`PlayerChangeDimensionEvent`<br><small>BDS</small> [`PLAYER_CHANGE_DIMENSION`](rust/event-names.md#PLAYER_CHANGE_DIMENSION) | 跨维度请求，可在此重定向 | 可取消<br>可改 `to` `to_x` `to_y` `to_z` | `_player` `from` `from_x` `from_y` `from_z` `to` `to_x` `to_y` `to_z` `use_portal` `default_landing` `respawn` |
| <span id="PlayerDimensionTransferEvent" data-reply="cancel" data-side="bds"></span>`PlayerDimensionTransferEvent`<br><small>BDS</small> [`PLAYER_DIMENSION_TRANSFER`](rust/event-names.md#PLAYER_DIMENSION_TRANSFER) | 重定向后最终准入，仅可调整默认传送门落点 | 可取消<br>可改 `to_x` `to_y` `to_z` | `_player` `from` `from_x` `from_y` `from_z` `to` `to_x` `to_y` `to_z` `use_portal` `default_landing` `respawn` |
| <span id="PlayerDimensionTransferAcceptedEvent" data-reply="observe" data-side="bds"></span>`PlayerDimensionTransferAcceptedEvent`<br><small>BDS</small> [`PLAYER_DIMENSION_TRANSFER_ACCEPTED`](rust/event-names.md#PLAYER_DIMENSION_TRANSFER_ACCEPTED) | 请求已受理，不代表已到达 | 只读 | `_player` `from` `from_x` `from_y` `from_z` `to` `to_x` `to_y` `to_z` `use_portal` `default_landing` `respawn` |
| <span id="PlayerChangedDimensionEvent" data-reply="observe" data-side="bds"></span>`PlayerChangedDimensionEvent`<br><small>BDS</small> [`PLAYER_CHANGED_DIMENSION`](rust/event-names.md#PLAYER_CHANGED_DIMENSION) | 玩家已到达目标维度 | 只读 | `_player` `from` `to` |
| <span id="ActorChangeDimensionEvent" data-reply="cancel" data-side="bds"></span>`ActorChangeDimensionEvent`<br><small>BDS</small> [`ACTOR_CHANGE_DIMENSION`](rust/event-names.md#ACTOR_CHANGE_DIMENSION) | 非玩家实体跨维度前 | 可取消 | `actor` `actorId` `x` `y` `z` `dim` `from` `to` |

</div>

<div class="pier-event-group" markdown="1">

## 战斗、死亡与投射物 {#combat}

| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |
|---|---|---|---|
| <span id="PlayerSwingEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerSwingEvent`<br>[`PLAYER_SWING`](rust/event-names.md#PLAYER_SWING) | 玩家挥手动画 | 只读 | `_player` |
| <span id="PlayerAttackEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerAttackEvent`<br>[`PLAYER_ATTACK`](rust/event-names.md#PLAYER_ATTACK) | 玩家攻击前 | 可取消 | `_player` `target` `cause` |
| <span id="PlayerAttackTargetEvent" data-reply="cancel" data-side="bds"></span>`PlayerAttackTargetEvent`<br><small>BDS</small> [`PLAYER_ATTACK_TARGET`](rust/event-names.md#PLAYER_ATTACK_TARGET) | 攻击目标判定，先检查 targetKnown | 可取消 | `_player` `x` `y` `z` `dim` `target` `targetId?` `targetIsPlayer` `targetKnown` `cause` |
| <span id="ActorHurtEvent" data-reply="cancel" data-side="registry"></span>`ll::event::ActorHurtEvent`<br>[`ACTOR_HURT`](rust/event-names.md#ACTOR_HURT) | 实体受到伤害前 | 可取消<br>可改 `damage` | `self` `_player?` `source` `_source` `damage` |
| <span id="PlayerHurtResultEvent" data-reply="observe" data-side="both"></span>`PlayerHurtResultEvent`<br><small>BDS + 客户端</small> [`PLAYER_HURT_RESULT`](rust/event-names.md#PLAYER_HURT_RESULT) | 伤害已处理，不保证扣血 | 只读 | `_player` `dim` `damage` |
| <span id="PlayerTotemCheckEvent" data-reply="edit" data-side="both"></span>`PlayerTotemCheckEvent`<br><small>BDS + 客户端</small> [`PLAYER_TOTEM_CHECK`](rust/event-names.md#PLAYER_TOTEM_CHECK) | 图腾检查，自行处理物品后选择结果 | `action` → `consumed` `skip` | `_player` `dim` |
| <span id="PlayerConsumeTotemEvent" data-reply="cancel" data-side="bds"></span>`PlayerConsumeTotemEvent`<br><small>BDS</small> [`PLAYER_CONSUME_TOTEM`](rust/event-names.md#PLAYER_CONSUME_TOTEM) | 消耗图腾前 | 可取消 | `_player` `x` `y` `z` `dim` |
| <span id="PlayerDeathProtectionEvent" data-reply="edit" data-side="bds"></span>`PlayerDeathProtectionEvent`<br><small>BDS</small> [`PLAYER_DEATH_PROTECTION`](rust/event-names.md#PLAYER_DEATH_PROTECTION) | 最终致死且无手持图腾、未被原版救下；已有监听者接管时跳过 | `action` → `protect` | `_player` `x` `y` `z` `dim` `cause` `cancelled?` |
| <span id="PlayerKeepInventoryEvent" data-reply="edit" data-side="bds"></span>`PlayerKeepInventoryEvent`<br><small>BDS</small> [`PLAYER_KEEP_INVENTORY`](rust/event-names.md#PLAYER_KEEP_INVENTORY) | 单次死亡结算，不修改世界规则 | `action` → `keep` | `_player` `dim` |
| <span id="PlayerDieEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerDieEvent`<br>[`PLAYER_DIE`](rust/event-names.md#PLAYER_DIE) | 玩家已死亡，要阻止请拦截伤害 | 只读 | `_player` `source` `_source` |
| <span id="MobDieEvent" data-reply="observe" data-side="registry"></span>`ll::event::MobDieEvent`<br>[`MOB_DIE`](rust/event-names.md#MOB_DIE) | 生物已死亡 | 只读 | `self` `_self` `source` `_source` |
| <span id="PlayerRespawnEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerRespawnEvent`<br>[`PLAYER_RESPAWN`](rust/event-names.md#PLAYER_RESPAWN) | 玩家重生 | 只读 | `_player` |
| <span id="PlayerSpawnProjectileEvent" data-reply="cancel" data-side="bds"></span>`PlayerSpawnProjectileEvent`<br><small>BDS</small> [`PLAYER_SPAWN_PROJECTILE`](rust/event-names.md#PLAYER_SPAWN_PROJECTILE) | 玩家发射投射物前 | 可取消 | `_player` `x` `y` `z` `dim` `projectile` |
| <span id="ProjectileCreatedEvent" data-reply="observe" data-side="bds"></span>`ProjectileCreatedEvent`<br><small>BDS</small> [`PROJECTILE_CREATED`](rust/event-names.md#PROJECTILE_CREATED) | 投射物已创建 | 只读 | `x` `y` `z` `dim` `projectile` `projectileId` `spawner?` `spawnerId?` `_player?` |
| <span id="ProjectileHitEntityEvent" data-reply="observe" data-side="bds"></span>`ProjectileHitEntityEvent`<br><small>BDS</small> [`PROJECTILE_HIT_ENTITY`](rust/event-names.md#PROJECTILE_HIT_ENTITY) | 投射物命中实体 | 只读 | `x` `y` `z` `dim` `projectile` `projectileId` `target` `targetId` `targetIsPlayer` |
| <span id="ProjectileHitBlockEvent" data-reply="observe" data-side="bds"></span>`ProjectileHitBlockEvent`<br><small>BDS</small> [`PROJECTILE_HIT_BLOCK`](rust/event-names.md#PROJECTILE_HIT_BLOCK) | 投射物命中方块 | 只读 | `x` `y` `z` `dim` `projectile` `projectileId` `block` |
| <span id="PlayerTakeEntityEvent" data-reply="cancel" data-side="bds"></span>`PlayerTakeEntityEvent`<br><small>BDS</small> [`PLAYER_TAKE_ENTITY`](rust/event-names.md#PLAYER_TAKE_ENTITY) | 玩家拾取箭等实体前 | 可取消 | `_player` `x` `y` `z` `dim` `entity` `entityId` `isItemActor` `item` |
| <span id="PlayerPullFishingHookEvent" data-reply="cancel" data-side="bds"></span>`PlayerPullFishingHookEvent`<br><small>BDS</small> [`PLAYER_PULL_FISHING_HOOK`](rust/event-names.md#PLAYER_PULL_FISHING_HOOK) | 玩家收竿前 | 可取消 | `_player` `x` `y` `z` `dim` `pulled` `pulledId` `pulledIsPlayer` `item` |

</div>

<div class="pier-event-group" markdown="1">

## 物品与背包 {#items}

| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |
|---|---|---|---|
| <span id="PlayerUseItemEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerUseItemEvent`<br>[`PLAYER_USE_ITEM`](rust/event-names.md#PLAYER_USE_ITEM) | 玩家使用物品前 | 可取消 | `_player` `item` |
| <span id="PlayerItemUseStartEvent" data-reply="cancel" data-side="both"></span>`PlayerItemUseStartEvent`<br><small>BDS + 客户端</small> [`PLAYER_ITEM_USE_START`](rust/event-names.md#PLAYER_ITEM_USE_START) | 服务端消耗物品前 | 可取消 | `_player` `dim` `item` `slot` `method` `consume` `stack?` |
| <span id="PlayerItemUseFinishEvent" data-reply="edit" data-side="both"></span>`PlayerItemUseFinishEvent`<br><small>BDS + 客户端</small> [`PLAYER_ITEM_USE_FINISH`](rust/event-names.md#PLAYER_ITEM_USE_FINISH) | 使用结束，替换时需提供物品复合标签 | `action` → `refill_from_slot` `replace_stack` | `_player` `dim` `item` `slot` `method` `consume` `remaining` `empty` |
| <span id="PlayerUseItemCompleteEvent" data-reply="observe" data-side="bds"></span>`PlayerUseItemCompleteEvent`<br><small>BDS</small> [`PLAYER_USE_ITEM_COMPLETE`](rust/event-names.md#PLAYER_USE_ITEM_COMPLETE) | 进食、饮药等动作完成 | 只读 | `_player` `dim` `item` `count` |
| <span id="PlayerChangeSlotEvent" data-reply="observe" data-side="bds"></span>`PlayerChangeSlotEvent`<br><small>BDS</small> [`PLAYER_CHANGE_SLOT`](rust/event-names.md#PLAYER_CHANGE_SLOT) | 已切换快捷栏槽位 | 只读 | `_player` `dim` `from` `to` `item` |
| <span id="PlayerOpenInventoryEvent" data-reply="cancel" data-side="bds"></span>`PlayerOpenInventoryEvent`<br><small>BDS</small> [`PLAYER_OPEN_INVENTORY`](rust/event-names.md#PLAYER_OPEN_INVENTORY) | 打开个人背包前 | 可取消 | `_player` `x` `y` `z` `dim` |
| <span id="PlayerRequestItemActionEvent" data-reply="cancel" data-side="bds"></span>`PlayerRequestItemActionEvent`<br><small>BDS</small> [`PLAYER_REQUEST_ITEM_ACTION`](rust/event-names.md#PLAYER_REQUEST_ITEM_ACTION) | 逐条处理物品堆请求前 | 可取消 | `_player` `x` `y` `z` `dim` `action` `actionName` `amount` `srcContainer` `srcSlot` `dstContainer` `dstSlot` |
| <span id="PlayerInventoryChangeEvent" data-reply="observe" data-side="bds"></span>`PlayerInventoryChangeEvent`<br><small>BDS</small> [`PLAYER_INVENTORY_CHANGE`](rust/event-names.md#PLAYER_INVENTORY_CHANGE) | 背包格内容已改变 | 只读 | `_player` `x` `y` `z` `dim` `slot` `oldItem` `oldCount` `newItem` `newCount` `forceBalanced` |
| <span id="PlayerSetArmorEvent" data-reply="cancel" data-side="bds"></span>`PlayerSetArmorEvent`<br><small>BDS</small> [`PLAYER_SET_ARMOR`](rust/event-names.md#PLAYER_SET_ARMOR) | 盔甲槽变更前 | 可取消 | `_player` `x` `y` `z` `dim` `slot` `item` `count` |
| <span id="PlayerPickUpItemEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerPickUpItemEvent`<br>[`PLAYER_PICK_UP_ITEM`](rust/event-names.md#PLAYER_PICK_UP_ITEM) | 玩家拾取物品前 | 可取消<br>可改 `orgCount` `favoredSlot` | `_player` `item` `orgCount` `favoredSlot` |
| <span id="ActorPickupItemEvent" data-reply="cancel" data-side="bds"></span>`ActorPickupItemEvent`<br><small>BDS</small> [`ACTOR_PICKUP_ITEM`](rust/event-names.md#ACTOR_PICKUP_ITEM) | 实体或玩家拾取掉落物前 | 可取消 | `actor` `actorId` `x` `y` `z` `dim` `item` `itemId` `_player?` |
| <span id="PlayerDropItemEvent" data-reply="cancel" data-side="bds"></span>`PlayerDropItemEvent`<br><small>BDS</small> [`PLAYER_DROP_ITEM`](rust/event-names.md#PLAYER_DROP_ITEM) | 手动或从背包丢弃物品前 | 可取消 | `_player` `x` `y` `z` `dim` `item` `randomly` `viaInventoryUi` |
| <span id="PlayerDroppedStackEvent" data-reply="observe" data-side="both"></span>`PlayerDroppedStackEvent`<br><small>BDS + 客户端</small> [`PLAYER_DROPPED_STACK`](rust/event-names.md#PLAYER_DROPPED_STACK) | 丢弃成功，含完整物品数据 | 只读 | `_player` `dim` `stack` `randomly` |
| <span id="SpawnItemActorEvent" data-reply="cancel" data-side="bds"></span>`SpawnItemActorEvent`<br><small>BDS</small> [`SPAWN_ITEM_ACTOR`](rust/event-names.md#SPAWN_ITEM_ACTOR) | 生成物品实体前 | 可取消 | `x` `y` `z` `dim` `item` `count` `throwTime` `sourceIsPlayer` `source` |
| <span id="PlayerPickBlockEvent" data-reply="cancel" data-side="both"></span>`PlayerPickBlockEvent`<br><small>BDS + 客户端</small> [`PLAYER_PICK_BLOCK`](rust/event-names.md#PLAYER_PICK_BLOCK) | 服务端处理选取方块请求前 | 可取消 | `_player` `x` `y` `z` `dim` `with_data` |

</div>

<div class="pier-event-group" markdown="1">

## 交互与容器 {#interaction}

| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |
|---|---|---|---|
| <span id="PlayerInteractBlockEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerInteractBlockEvent`<br>[`PLAYER_INTERACT_BLOCK`](rust/event-names.md#PLAYER_INTERACT_BLOCK) | 玩家右键方块 | 可取消 | `_player` `item` `blockPos` `face` `clickPos` `block` |
| <span id="PlayerUseItemOnEvent" data-reply="cancel" data-side="bds"></span>`PlayerUseItemOnEvent`<br><small>BDS</small> [`PLAYER_USE_ITEM_ON`](rust/event-names.md#PLAYER_USE_ITEM_ON) | 对方块使用物品 | 可取消 | `_player` `x` `y` `z` `dim` `face` `isFirstEvent` `item` |
| <span id="BlockInteractedEvent" data-reply="cancel" data-side="bds"></span>`BlockInteractedEvent`<br><small>BDS</small> [`BLOCK_INTERACTED`](rust/event-names.md#BLOCK_INTERACTED) | 门、拉杆等方块响应交互前 | 可取消 | `_player` `x` `y` `z` `dim` `face` `block` |
| <span id="PlayerInteractEntityEvent" data-reply="cancel" data-side="bds"></span>`PlayerInteractEntityEvent`<br><small>BDS</small> [`PLAYER_INTERACT_ENTITY`](rust/event-names.md#PLAYER_INTERACT_ENTITY) | 与实体交易、喂食等交互前 | 可取消 | `_player` `x` `y` `z` `dim` `target` `targetId?` `targetKnown` `targetIsPlayer` `item` |
| <span id="ArmorStandSwapItemEvent" data-reply="cancel" data-side="bds"></span>`ArmorStandSwapItemEvent`<br><small>BDS</small> [`ARMOR_STAND_SWAP_ITEM`](rust/event-names.md#ARMOR_STAND_SWAP_ITEM) | 交换盔甲架装备前 | 可取消 | `_player` `x` `y` `z` `dim` `slot` `standId` |
| <span id="PlayerAttackItemFrameEvent" data-reply="cancel" data-side="bds"></span>`PlayerAttackItemFrameEvent`<br><small>BDS</small> [`PLAYER_ATTACK_ITEM_FRAME`](rust/event-names.md#PLAYER_ATTACK_ITEM_FRAME) | 攻击物品展示框取物前 | 可取消 | `_player` `x` `y` `z` `dim` |
| <span id="PlayerOperatedItemFrameEvent" data-reply="cancel" data-side="bds"></span>`PlayerOperatedItemFrameEvent`<br><small>BDS</small> [`PLAYER_OPERATED_ITEM_FRAME`](rust/event-names.md#PLAYER_OPERATED_ITEM_FRAME) | 旋转展示框内的物品前 | 可取消 | `_player` `x` `y` `z` `dim` |
| <span id="PlayerEditSignEvent" data-reply="cancel" data-side="bds"></span>`PlayerEditSignEvent`<br><small>BDS</small> [`PLAYER_EDIT_SIGN`](rust/event-names.md#PLAYER_EDIT_SIGN) | 编辑已有告示牌前 | 可取消 | `_player` `x` `y` `z` `dim` |
| <span id="PlayerOpenContainerEvent" data-reply="cancel" data-side="bds"></span>`PlayerOpenContainerEvent`<br><small>BDS</small> [`PLAYER_OPEN_CONTAINER`](rust/event-names.md#PLAYER_OPEN_CONTAINER) | 玩家打开容器方块前 | 可取消 | `_player` `x` `y` `z` `dim` `containerType` `container` `block` |
| <span id="PlayerOpenContainerScreenEvent" data-reply="cancel" data-side="bds"></span>`PlayerOpenContainerScreenEvent`<br><small>BDS</small> [`PLAYER_OPEN_CONTAINER_SCREEN`](rust/event-names.md#PLAYER_OPEN_CONTAINER_SCREEN) | 打开容器界面前，含实体容器 | 可取消 | `_player` `x` `y` `z` `dim` `owner` `ownerX?` `ownerY?` `ownerZ?` `ownerId?` `ownerType?` |
| <span id="PlayerCloseContainerEvent" data-reply="observe" data-side="bds"></span>`PlayerCloseContainerEvent`<br><small>BDS</small> [`PLAYER_CLOSE_CONTAINER`](rust/event-names.md#PLAYER_CLOSE_CONTAINER) | 关闭容器时 | 只读 | `_player` `x` `y` `z` `dim` `block` |
| <span id="ContainerChangeEvent" data-reply="observe" data-side="bds"></span>`ContainerChangeEvent`<br><small>BDS</small> [`CONTAINER_CHANGE`](rust/event-names.md#CONTAINER_CHANGE) | 容器格内容已改变 | 只读 | `x` `y` `z` `dim` `slot` `oldItem` `oldCount` `newItem` `newCount` |
| <span id="ChestPairEvent" data-reply="cancel" data-side="bds"></span>`ChestPairEvent`<br><small>BDS</small> [`CHEST_PAIR`](rust/event-names.md#CHEST_PAIR) | 两个箱子合并前 | 可取消 | `x` `y` `z` `dim` `otherX` `otherY` `otherZ` |
| <span id="ChestOpenCheckEvent" data-reply="edit" data-side="both"></span>`ChestOpenCheckEvent`<br><small>BDS + 客户端</small> [`CHEST_OPEN_CHECK`](rust/event-names.md#CHEST_OPEN_CHECK) | 覆盖箱盖可开启性判定 | `action` → `allow` `deny` | `x` `y` `z` `dim` `allowed` `_player?` |
| <span id="PlayerUseBucketPlaceEvent" data-reply="cancel" data-side="bds"></span>`PlayerUseBucketPlaceEvent`<br><small>BDS</small> [`PLAYER_USE_BUCKET_PLACE`](rust/event-names.md#PLAYER_USE_BUCKET_PLACE) | 桶放出液体前 | 可取消 | `x` `y` `z` `dim` `face` `item` `block` `byPlayer` `_player?` |
| <span id="PlayerUseBucketTakeEvent" data-reply="cancel" data-side="bds"></span>`PlayerUseBucketTakeEvent`<br><small>BDS</small> [`PLAYER_USE_BUCKET_TAKE`](rust/event-names.md#PLAYER_USE_BUCKET_TAKE) | 桶收取液体或细雪前 | 可取消 | `x` `y` `z` `dim` `face` `item` `block` `byPlayer` `_player?` |
| <span id="PlayerUseRespawnAnchorEvent" data-reply="cancel" data-side="bds"></span>`PlayerUseRespawnAnchorEvent`<br><small>BDS</small> [`PLAYER_USE_RESPAWN_ANCHOR`](rust/event-names.md#PLAYER_USE_RESPAWN_ANCHOR) | 使用重生锚前 | 可取消 | `_player` `x` `y` `z` `dim` `charge` |
| <span id="NpcCommandEvent" data-reply="cancel" data-side="bds"></span>`NpcCommandEvent`<br><small>BDS</small> [`NPC_COMMAND`](rust/event-names.md#NPC_COMMAND) | NPC 执行命令前 | 可取消 | `x` `y` `z` `dim` `npc` `npcId` `actionIndex` `scene` `command` `_player?` |

</div>

<div class="pier-event-group" markdown="1">

## 挖掘、放置与方块变化 {#blocks}

| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |
|---|---|---|---|
| <span id="PlayerAttackBlockEvent" data-reply="cancel" data-side="bds"></span>`PlayerAttackBlockEvent`<br><small>BDS</small> [`PLAYER_ATTACK_BLOCK`](rust/event-names.md#PLAYER_ATTACK_BLOCK) | 开始挖掘请求，早于破坏开始通知 | 可取消 | `_player` `x` `y` `z` `dim` `face` `block` |
| <span id="PlayerStartDestroyBlockEvent" data-reply="observe" data-side="bds"></span>`PlayerStartDestroyBlockEvent`<br><small>BDS</small> [`PLAYER_START_DESTROY_BLOCK`](rust/event-names.md#PLAYER_START_DESTROY_BLOCK) | 记录玩家开始挖掘，不可取消 | 只读 | `_player` `x` `y` `z` `dim` `face` |
| <span id="PlayerMineProgressEvent" data-reply="edit" data-side="both"></span>`PlayerMineProgressEvent`<br><small>BDS + 客户端</small> [`PLAYER_MINE_PROGRESS`](rust/event-names.md#PLAYER_MINE_PROGRESS) | 继续挖掘，仅在进度为零时绑定 | `action` → `bind_target` | `_player` `x` `y` `z` `dim` `face` `progress` |
| <span id="PlayerDestroyBlockEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerDestroyBlockEvent`<br>[`PLAYER_DESTROY_BLOCK`](rust/event-names.md#PLAYER_DESTROY_BLOCK) | 玩家破坏方块前 | 可取消 | `_player` `pos` |
| <span id="ActorDestroyBlockEvent" data-reply="cancel" data-side="bds"></span>`ActorDestroyBlockEvent`<br><small>BDS</small> [`ACTOR_DESTROY_BLOCK`](rust/event-names.md#ACTOR_DESTROY_BLOCK) | 生物移除方块前 | 可取消 | `x` `y` `z` `dim` `actor` `actorId` `block` |
| <span id="BlockDestroyEvent" data-reply="cancel" data-side="both"></span>`BlockDestroyEvent`<br><small>BDS + 客户端</small> [`BLOCK_DESTROY`](rust/event-names.md#BLOCK_DESTROY) | 任意来源移除方块，不提供归因 | 可取消 | `x` `y` `z` `dim` `block` `dropResources` |
| <span id="PlayerTryPlaceBlockEvent" data-reply="cancel" data-side="bds"></span>`PlayerTryPlaceBlockEvent`<br><small>BDS</small> [`PLAYER_TRY_PLACE_BLOCK`](rust/event-names.md#PLAYER_TRY_PLACE_BLOCK) | 尝试放置，含实际方块变体 | 可取消 | `_player` `x` `y` `z` `dim` `face` `block` |
| <span id="PlayerPlacingBlockEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerPlacingBlockEvent`<br>[`PLAYER_PLACING_BLOCK`](rust/event-names.md#PLAYER_PLACING_BLOCK) | 玩家放置方块前 | 可取消 | `_player` `pos` `face` `placedBlock` |
| <span id="PlayerPlacedBlockEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerPlacedBlockEvent`<br>[`PLAYER_PLACED_BLOCK`](rust/event-names.md#PLAYER_PLACED_BLOCK) | 玩家已放置方块 | 只读 | `_player` `pos` `face` `placedBlock` |
| <span id="PlacementCheckEvent" data-reply="edit" data-side="both"></span>`PlacementCheckEvent`<br><small>BDS + 客户端</small> [`PLACEMENT_CHECK`](rust/event-names.md#PLACEMENT_CHECK) | 覆盖放置判定 | `action` → `allow` `deny` `ignore_entities` `test_as_stone` | `x` `y` `z` `dim` `block` `face` `actor` |
| <span id="BlockChangedEvent" data-reply="observe" data-side="registry"></span>`ll::event::BlockChangedEvent`<br>[`BLOCK_CHANGED`](rust/event-names.md#BLOCK_CHANGED) | 世界中的方块已改变 | 只读 | `dim` `pos` `layer` `previousBlock` `newBlock` |
| <span id="BlockLootEvent" data-reply="edit" data-side="both"></span>`BlockLootEvent`<br><small>BDS + 客户端</small> [`BLOCK_LOOT`](rust/event-names.md#BLOCK_LOOT) | 生成方块掉落物前 | `action` → `self_item` `none` | `x` `y` `z` `dim` `block` `cause` |
| <span id="MovingBlockDropsEvent" data-reply="edit" data-side="both"></span>`MovingBlockDropsEvent`<br><small>BDS + 客户端</small> [`MOVING_BLOCK_DROPS`](rust/event-names.md#MOVING_BLOCK_DROPS) | 移动方块产生掉落前还原内容 | `action` → `unwrap` | `x` `y` `z` `dim` `block` |
| <span id="BlockFallEvent" data-reply="cancel" data-side="bds"></span>`BlockFallEvent`<br><small>BDS</small> [`BLOCK_FALL`](rust/event-names.md#BLOCK_FALL) | 失去支撑的方块开始下落前 | 可取消 | `x` `y` `z` `dim` `block` `creative` |
| <span id="FallingBlockTeleportEvent" data-reply="edit" data-side="both"></span>`FallingBlockTeleportEvent`<br><small>BDS + 客户端</small> [`FALLING_BLOCK_TELEPORT`](rust/event-names.md#FALLING_BLOCK_TELEPORT) | 下落方块传送前 | `action` → `keep_falling` | `actor` `x` `y` `z` `dim` `cause` |
| <span id="DragonEggTeleportEvent" data-reply="cancel" data-side="bds"></span>`DragonEggTeleportEvent`<br><small>BDS</small> [`DRAGON_EGG_TELEPORT`](rust/event-names.md#DRAGON_EGG_TELEPORT) | 龙蛋从该位置瞬移前 | 可取消 | `x` `y` `z` `dim` |
| <span id="LiquidFlowEvent" data-reply="cancel" data-side="bds"></span>`LiquidFlowEvent`<br><small>BDS</small> [`LIQUID_FLOW`](rust/event-names.md#LIQUID_FLOW) | 液体流入目标格前 | 可取消 | `x` `y` `z` `dim` `fromX` `fromY` `fromZ` `direction` `liquid` |
| <span id="FarmlandDecayEvent" data-reply="cancel" data-side="bds"></span>`FarmlandDecayEvent`<br><small>BDS</small> [`FARMLAND_DECAY`](rust/event-names.md#FARMLAND_DECAY) | 耕地被踩回泥土前 | 可取消 | `x` `y` `z` `dim` `fallDistance` `byPlayer` `actor` `_player?` |
| <span id="FireSpreadEvent" data-reply="cancel" data-side="registry"></span>`ll::event::FireSpreadEvent`<br>[`FIRE_SPREAD`](rust/event-names.md#FIRE_SPREAD) | 火焰蔓延前 | 可取消 | `dim` `pos` |
| <span id="SculkBlockGrowthEvent" data-reply="cancel" data-side="bds"></span>`SculkBlockGrowthEvent`<br><small>BDS</small> [`SCULK_BLOCK_GROWTH`](rust/event-names.md#SCULK_BLOCK_GROWTH) | 消耗幽匿电荷生长前 | 可取消 | `x` `y` `z` `dim` |

</div>

<div class="pier-event-group" markdown="1">

## 红石与自动化 {#machines}

| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |
|---|---|---|---|
| <span id="RedstoneUpdateEvent" data-reply="cancel" data-side="bds"></span>`RedstoneUpdateEvent`<br><small>BDS</small> [`REDSTONE_UPDATE`](rust/event-names.md#REDSTONE_UPDATE) | 电路更新或侦测器脉冲前 | 可取消 | `x` `y` `z` `dim` `strength` `isFirstTime` |
| <span id="PlayerStepOnPressurePlateEvent" data-reply="cancel" data-side="bds"></span>`PlayerStepOnPressurePlateEvent`<br><small>BDS</small> [`PLAYER_STEP_ON_PRESSURE_PLATE`](rust/event-names.md#PLAYER_STEP_ON_PRESSURE_PLATE) | 玩家触发压力板或绊线前 | 可取消 | `_player` `x` `y` `z` `dim` `kind` |
| <span id="ActorStepOnPressurePlateEvent" data-reply="cancel" data-side="bds"></span>`ActorStepOnPressurePlateEvent`<br><small>BDS</small> [`ACTOR_STEP_ON_PRESSURE_PLATE`](rust/event-names.md#ACTOR_STEP_ON_PRESSURE_PLATE) | 非玩家实体触发压力板或绊线前 | 可取消 | `actor` `actorId` `x` `y` `z` `dim` `kind` |
| <span id="PistonPushEvent" data-reply="cancel" data-side="bds"></span>`PistonPushEvent`<br><small>BDS</small> [`PISTON_PUSH`](rust/event-names.md#PISTON_PUSH) | 活塞推拉方块前 | 可取消 | `x` `y` `z` `dim` `facing` `attached` |
| <span id="PistonPartBreakEvent" data-reply="edit" data-side="both"></span>`PistonPartBreakEvent`<br><small>BDS + 客户端</small> [`PISTON_PART_BREAK`](rust/event-names.md#PISTON_PART_BREAK) | 活塞破坏成对方块时 | `action` → `drop_secondary` | `x` `y` `z` `dim` `block` `second` |
| <span id="PistonCollisionEvent" data-reply="edit" data-side="both"></span>`PistonCollisionEvent`<br><small>BDS + 客户端</small> [`PISTON_COLLISION`](rust/event-names.md#PISTON_COLLISION) | 移动方块推动实体前 | `action` → `preserve_axes` | `x` `y` `z` `dim` `block` `slime` |
| <span id="HopperSearchItemEvent" data-reply="cancel" data-side="bds"></span>`HopperSearchItemEvent`<br><small>BDS</small> [`HOPPER_SEARCH_ITEM`](rust/event-names.md#HOPPER_SEARCH_ITEM) | 漏斗吸入物品前 | 可取消 | `x` `y` `z` `dim` `minecart` `fromEntity` `item` `count` `slot` `face` |
| <span id="HopperPushOutEvent" data-reply="cancel" data-side="bds"></span>`HopperPushOutEvent`<br><small>BDS</small> [`HOPPER_PUSH_OUT`](rust/event-names.md#HOPPER_PUSH_OUT) | 漏斗推出物品前 | 可取消 | `x` `y` `z` `dim` `minecart` `fromEntity` `item` `count` `slot` `face` |
| <span id="HopperSlotWriteEvent" data-reply="edit" data-side="both"></span>`HopperSlotWriteEvent`<br><small>BDS + 客户端</small> [`HOPPER_SLOT_WRITE`](rust/event-names.md#HOPPER_SLOT_WRITE) | 漏斗写入目标槽位前 | `action` → `consume` | `x` `y` `z` `dim` `face` `slot` `count` `item` `custom_name` `display_name` |
| <span id="HopperTransferEvent" data-reply="observe" data-side="both"></span>`HopperTransferEvent`<br><small>BDS + 客户端</small> [`HOPPER_TRANSFER`](rust/event-names.md#HOPPER_TRANSFER) | 漏斗传输已完成 | 只读 | `x` `y` `z` `slot` `item` `count` `old_item` `old_count` |
| <span id="DispenseItemEvent" data-reply="cancel" data-side="bds"></span>`DispenseItemEvent`<br><small>BDS</small> [`DISPENSE_ITEM`](rust/event-names.md#DISPENSE_ITEM) | 发射器发射物品前 | 可取消 | `x` `y` `z` `dim` `item` `count` `slot` `face` |
| <span id="MachineItemCostEvent" data-reply="edit" data-side="both"></span>`MachineItemCostEvent`<br><small>BDS + 客户端</small> [`MACHINE_ITEM_COST`](rust/event-names.md#MACHINE_ITEM_COST) | 发射器或投掷器扣除物品前 | `action` → `keep` | `x` `y` `z` `dim` `slot` `count` `item` |
| <span id="CommandBlockExecuteEvent" data-reply="cancel" data-side="bds"></span>`CommandBlockExecuteEvent`<br><small>BDS</small> [`COMMAND_BLOCK_EXECUTE`](rust/event-names.md#COMMAND_BLOCK_EXECUTE) | 命令方块或命令矿车执行前 | 可取消 | `x` `y` `z` `dim` `command` `minecart` |

</div>

<div class="pier-event-group" markdown="1">

## 实体、爆炸与世界模拟 {#world}

| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |
|---|---|---|---|
| <span id="SpawningMobEvent" data-reply="cancel" data-side="registry"></span>`ll::event::SpawningMobEvent`<br>[`SPAWNING_MOB`](rust/event-names.md#SPAWNING_MOB) | 生成生物前 | 可取消<br>可改 `naturalSpawn` `surface` `fromSpawner` | `dim` `pos` `identifier` `_identifier` `spawner?` `naturalSpawn` `surface` `fromSpawner` |
| <span id="SpawnedMobEvent" data-reply="observe" data-side="registry"></span>`ll::event::SpawnedMobEvent`<br>[`SPAWNED_MOB`](rust/event-names.md#SPAWNED_MOB) | 生物已生成 | 只读 | `dim` `pos` `identifier` `_identifier` `mob?` `naturalSpawn` `surface` `fromSpawner` |
| <span id="ActorTransformEvent" data-reply="observe" data-side="bds"></span>`ActorTransformEvent`<br><small>BDS</small> [`ACTOR_TRANSFORM`](rust/event-names.md#ACTOR_TRANSFORM) | 实体已转换为另一实体 | 只读 | `x` `y` `z` `dim` `from` `fromId` `to` `toId` |
| <span id="ActorGetEffectEvent" data-reply="cancel" data-side="bds"></span>`ActorGetEffectEvent`<br><small>BDS</small> [`ACTOR_GET_EFFECT`](rust/event-names.md#ACTOR_GET_EFFECT) | 添加或刷新状态效果前 | 可取消 | `x` `y` `z` `dim` `actor` `actorId` `_player?` `effect` `effectId` `amplifier` `duration` `updated` |
| <span id="ActorRemoveEffectEvent" data-reply="observe" data-side="bds"></span>`ActorRemoveEffectEvent`<br><small>BDS</small> [`ACTOR_REMOVE_EFFECT`](rust/event-names.md#ACTOR_REMOVE_EFFECT) | 移除状态效果通知 | 只读 | `x` `y` `z` `dim` `actor` `actorId` `_player?` `effect` `effectId` `amplifier` `duration` |
| <span id="ExplosionEvent" data-reply="cancel" data-side="both"></span>`ExplosionEvent`<br><small>BDS + 客户端</small> [`EXPLOSION`](rust/event-names.md#EXPLOSION) | 整次爆炸前，包含伤害 | 可取消 | `x` `y` `z` `dim` `radius` `maxResistance` `fire` `breaksBlocks` `underwater` `sourceIsPlayer` `sourceId` `source` |
| <span id="ExplosionBlocksEvent" data-reply="cancel" data-side="bds"></span>`ExplosionBlocksEvent`<br><small>BDS</small> [`EXPLOSION_BLOCKS`](rust/event-names.md#EXPLOSION_BLOCKS) | 爆炸破坏方块阶段，检查 truncated | 可取消<br>可改 `keep` | `x` `y` `z` `dim` `radius` `sourceIsPlayer` `sourceId` `source` `count` `truncated` `blocks` |
| <span id="WitherDestroyEvent" data-reply="cancel" data-side="bds"></span>`WitherDestroyEvent`<br><small>BDS</small> [`WITHER_DESTROY`](rust/event-names.md#WITHER_DESTROY) | 凋灵破坏方块前 | 可取消 | `x` `y` `z` `dim` `range` `attackType` `witherId` |
| <span id="RespawnAnchorExplodeEvent" data-reply="cancel" data-side="bds"></span>`RespawnAnchorExplodeEvent`<br><small>BDS</small> [`RESPAWN_ANCHOR_EXPLODE`](rust/event-names.md#RESPAWN_ANCHOR_EXPLODE) | 重生锚爆炸前 | 可取消 | `x` `y` `z` `dim` `charge` |
| <span id="DragonRespawnEvent" data-reply="cancel" data-side="bds"></span>`DragonRespawnEvent`<br><small>BDS</small> [`DRAGON_RESPAWN`](rust/event-names.md#DRAGON_RESPAWN) | 末影龙重生前，不含首次生成 | 可取消 | `dim` |
| <span id="PortalCreateEvent" data-reply="cancel" data-side="bds"></span>`PortalCreateEvent`<br><small>BDS</small> [`PORTAL_CREATE`](rust/event-names.md#PORTAL_CREATE) | 框架形成下界传送门前 | 可取消 | `x` `y` `z` `dim` |
| <span id="PortalSpawnPigZombieEvent" data-reply="cancel" data-side="both"></span>`PortalSpawnPigZombieEvent`<br><small>BDS + 客户端</small> [`PORTAL_SPAWN_PIG_ZOMBIE`](rust/event-names.md#PORTAL_SPAWN_PIG_ZOMBIE) | 传送门生成僵尸猪灵前 | 可取消 | `x` `y` `z` `dim` `axis` |
| <span id="PortalSpawnRollEvent" data-reply="edit" data-side="both"></span>`PortalSpawnRollEvent`<br><small>BDS + 客户端</small> [`PORTAL_SPAWN_ROLL`](rust/event-names.md#PORTAL_SPAWN_ROLL) | 传送门刷怪判定成功 | `action` → `manual` | `x` `y` `z` `dim` `axis` |
| <span id="PortalTickFinishedEvent" data-reply="observe" data-side="both"></span>`PortalTickFinishedEvent`<br><small>BDS + 客户端</small> [`PORTAL_TICK_FINISHED`](rust/event-names.md#PORTAL_TICK_FINISHED) | 选择 manual 后的传送门刻结束 | 只读 | `x` `y` `z` `dim` `axis` |
| <span id="WeatherChangeEvent" data-reply="observe" data-side="bds"></span>`WeatherChangeEvent`<br><small>BDS</small> [`WEATHER_CHANGE`](rust/event-names.md#WEATHER_CHANGE) | 天气变化通知 | 只读 | `rainLevel` `rainTime` `lightningLevel` `lightningTime` |
| <span id="VillageAddedEvent" data-reply="observe" data-side="both"></span>`VillageAddedEvent`<br><small>BDS + 客户端</small> [`VILLAGE_ADDED`](rust/event-names.md#VILLAGE_ADDED) | 村庄已登记 | 只读 | `uuid` `dim` `restored` |
| <span id="VillageTickEvent" data-reply="observe" data-side="both"></span>`VillageTickEvent`<br><small>BDS + 客户端</small> [`VILLAGE_TICK`](rust/event-names.md#VILLAGE_TICK) | 村庄更新前 | 只读 | `uuid` `dim` `tick` |

</div>

<div class="pier-event-group" markdown="1">

## 服务器生命周期与刻 {#runtime}

| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |
|---|---|---|---|
| <span id="ServerStartedEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServerStartedEvent`<br>[`SERVER_STARTED`](rust/event-names.md#SERVER_STARTED) | 服务器已启动 | 只读 | `server` |
| <span id="ServerStoppingEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServerStoppingEvent`<br>[`SERVER_STOPPING`](rust/event-names.md#SERVER_STOPPING) | 服务器正在停止 | 只读 | `server` |
| <span id="ServerLevelTickEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServerLevelTickEvent`<br>[`SERVER_LEVEL_TICK`](rust/event-names.md#SERVER_LEVEL_TICK) | 服务端子刻执行前 | 只读 | `level` |
| <span id="ServerLevelTickEndEvent" data-reply="observe" data-side="both"></span>`ServerLevelTickEndEvent`<br><small>BDS + 客户端</small> [`SERVER_LEVEL_TICK_END`](rust/event-names.md#SERVER_LEVEL_TICK_END) | 世界模拟刻完成后 | 只读 | `tick` |
| <span id="ServiceRegisterEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServiceRegisterEvent` | LL 服务注册，非 Pier 服务 | 只读 | `eventId` |
| <span id="ServiceUnregisterEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServiceUnregisterEvent` | LL 服务注销 | 只读 | `eventId` |

</div>

<div class="pier-event-group" markdown="1">

## 仅客户端：输入、界面与世界 {#client}

| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |
|---|---|---|---|
| <span id="KeyInputEvent" data-reply="cancel" data-side="client"></span>`ll::event::KeyInputEvent`<br>[`KEY_INPUT`](rust/event-names.md#KEY_INPUT) | 处理按键前，0 松开、1 按下 | 可取消<br>可改 `keyCode` `action` | `keyCode` `action` |
| <span id="MouseInputEvent" data-reply="cancel" data-side="client"></span>`ll::event::MouseInputEvent` | 处理鼠标输入前 | 可取消<br>可改 `actionButtonId` `buttonData` `x` `y` `dx` `dy` | `actionButtonId` `buttonData` `x` `y` `dx` `dy` |
| <span id="BeforeUIRenderEvent" data-reply="cancel" data-side="client"></span>`ll::event::BeforeUIRenderEvent` | 界面渲染前 | 可取消 | `screenView` `uiRenderContext` |
| <span id="AfterUIRenderEvent" data-reply="observe" data-side="client"></span>`ll::event::AfterUIRenderEvent` | 界面已渲染 | 只读 | `screenView` `uiRenderContext` |
| <span id="ClientCommandRegisterEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientCommandRegisterEvent` | 客户端注册命令 | 只读 | `commandRegistry` |
| <span id="ClientStartJoinLevelEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientStartJoinLevelEvent` | 客户端开始进入世界 | 只读 | `self` `isJoiningLocalServer` `serverName` `worldName` |
| <span id="ClientCancelJoinLevelEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientCancelJoinLevelEvent` | 进入世界已取消 | 只读 | `self` |
| <span id="ClientJoinLevelEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientJoinLevelEvent` | 客户端已进入世界 | 只读 | `self` `player` |
| <span id="ClientExitLevelEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientExitLevelEvent` | 客户端离开世界 | 只读 | `self` |
| <span id="ClientLevelTickEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientLevelTickEvent` | 客户端世界刻 | 只读 | `level` |

</div>

<div class="pier-event-group" markdown="1">

## 基类，不作为独立订阅点 {#bases}

| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |
|---|---|---|---|
| <span id="PlayerLeftClickEvent" data-reply="base" data-side="registry"></span>`ll::event::PlayerLeftClickEvent`<br>[`PLAYER_LEFT_CLICK`](rust/event-names.md#PLAYER_LEFT_CLICK) | 改用攻击、破坏或挥手事件 | 基类 | `—` |
| <span id="PlayerRightClickEvent" data-reply="base" data-side="registry"></span>`ll::event::PlayerRightClickEvent`<br>[`PLAYER_RIGHT_CLICK`](rust/event-names.md#PLAYER_RIGHT_CLICK) | 改用方块交互、物品使用或放置前事件 | 基类 | `—` |

</div>

</div>

## 取消、动作与字段回写 {#reply}

先在控制台运行 `/pier events`，或用 [Go](go/events.md#ListEvents)、[Zig](zig/server.md#server.listEventsChecked)、[C++](cpp/events.md#list_events_checked)、[Rust](rust/event.md#fn.try_list) 枚举。若主机列出的 ID 含额外命名空间（如 `ll::event::player::PlayerChatEvent`），请复制运行时完整 ID。短名称只在后缀唯一时有效。枚举成功不保证钩子能安装，仍须检查订阅结果。

**选对阶段：** 拦截改模式用 `PlayerChangeGameModeEvent`，读取生效结果用 `PlayerModeChangedEvent`。阻止整次爆炸用 `ExplosionEvent`，只保护方块用 `ExplosionBlocksEvent`。字段后的 `?` 表示有条件出现，不是键名的一部分。表中只列主要键，读取前仍要检查 `partial`、`_unresolved` 和 `targetKnown`。

| 表中标记 | 写回的 SNBT 示例 | 边界 |
|---|---|---|
| 可取消 | `{cancelled:1b}` | `1b` 是字节。只对可取消的事件生效。只读通知应改拦截更早的事件。 |
| 可改 | `{message:"hello"}` | 只回写要修改的键。不要把 `_player`、`_source` 等补充数据写回引擎。 |
| `action` | `{action:"keep"}` | `PlayerKeepInventoryEvent` 仅保留本次死亡的背包，并不阻止死亡。`replace_stack` 还需 `replacement` 复合标签。 |
| `keep` | `{keep:[[1,64,2]]}` | `ExplosionBlocksEvent` 只保留指定坐标，取消优先。`truncated` 为 1 时不能把空列表当作没有受影响的方块。 |

跨维度时，在 `PlayerChangeDimensionEvent` 写 `to` 或完整的 `to_x`、`to_y`、`to_z`。`PlayerDimensionTransferEvent` 可拒绝最终准入，但不能更换维度，只有 `default_landing` 为真时能指定落点。`PlayerDimensionTransferAcceptedEvent` 不等于 `PlayerChangedDimensionEvent`。

## 四种语言订阅同一事件 {#subscribe}

下面的示例会**阻止所有玩家丢弃物品**，请仅在测试世界使用。初始化后在宿主允许的线程注册，优先级 `0` 最先、`4` 最后，默认 `2`。检查错误或空句柄，将监听器保存在模组实例里；禁用时退订，Rust 释放监听器即退订。C++ 示例假定已核对 ABI 和槽位，`PierStr` 按长度读取，写回函数和上下文只在回调期间有效，Zig 的 `ev.snbt` 也不能跨回调保留。

=== "Go"

    ```go
    func blockDrops() (*levilamina.Listener, error) {
        return levilamina.Subscribe("PlayerDropItemEvent", levilamina.PriorityNormal,
            func(ev *levilamina.Event) { ev.Cancel() })
    }
    ```

    [Subscribe](go/events.md#Subscribe) · [Event.Payload](go/events.md#Event.Payload) · [Event.Set](go/events.md#Event.Set) · [Listener.Unsubscribe](go/events.md#Listener.Unsubscribe)

=== "Zig"

    ```zig
    const ll = @import("levilamina");

    fn onDrop(ev: *const ll.Event) void {
        ev.cancel();
    }

    fn blockDrops() !ll.Listener {
        return ll.subscribe("PlayerDropItemEvent", .normal, onDrop);
    }
    ```

    [subscribe](zig/events.md#subscribe) · [Event.snbt](zig/events.md#Event) · [Event.writeBack](zig/events.md#Event.writeBack) · [Listener.unsubscribe](zig/events.md#Listener.unsubscribe)

=== "C++"

    ```cpp
    #include "sdk/abi.h"

    static void onDrop(void*, PierStr, PierStr, void* ctx, PierStrSink write) {
        constexpr char reply[] = "{cancelled:1b}";
        if (write) write(ctx, PierStr{reply, sizeof(reply) - 1});
    }

    PierListenerHandle blockDrops(const PierApi* api, PierModHandle mod) {
        constexpr char id[] = "PlayerDropItemEvent";
        return api->subscribe_event(mod, PierStr{id, sizeof(id) - 1}, 2, onDrop, nullptr);
    }
    ```

    [subscribe_event](cpp/events.md#subscribe_event) · [PierEventCb](cpp/events.md#PierEventCb) · [unsubscribe_event](cpp/events.md#unsubscribe_event)

=== "Rust"

    ```rust
    use levilamina::plugin::event::{self, names};

    let listener = event::subscribe(names::PLAYER_DROP_ITEM, |ev| {
        if let Err(err) = ev.cancel() {
            eprintln!("Cannot cancel drop: {err}");
        }
    })?;
    ```

    [subscribe](rust/event.md#fn.subscribe) · [Event::cancel](rust/event.md#Event.cancel) · [names](rust/event-names.md)
