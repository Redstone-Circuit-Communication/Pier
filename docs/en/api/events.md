# Event reference

**150 event entries**, plus two click base types. Go, Zig and C++ use the ID on the first line. Rust can also use the `names::` constant on the second line. Follow a constant for event-specific notes. IDs starting with `ll::event::` belong to LL; bare names are Pier hooks. Pier labels show which builds compile each hook, not whether it is enabled.

[Examples in four languages](#subscribe) · [Cancellation and edits](#reply) · [Payloads and missing fields](../guide/event-payloads.md) · [Client only](#client)

Run `/pier events` to verify availability. A trailing `?` marks an optional key, not part of its name.

<div class="pier-events" markdown="1">

<div class="pier-event-group" markdown="1">

## Session, chat and commands {#session}

| Subscription ID / Rust constant | When | Reply | Key SNBT fields |
|---|---|---|---|
| <span id="PlayerConnectEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerConnectEvent`<br>[`PLAYER_CONNECT`](rust/event-names.md#PLAYER_CONNECT) | Connection request | Cancel | `_player` `networkIdentifier` `connectionRequest` |
| <span id="PlayerJoinEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerJoinEvent`<br>[`PLAYER_JOIN`](rust/event-names.md#PLAYER_JOIN) | Before joining; veto refuses entry | Cancel | `_player` |
| <span id="PlayerLoadedEvent" data-reply="edit" data-side="both"></span>`PlayerLoadedEvent`<br><small>BDS + client</small> [`PLAYER_LOADED`](rust/event-names.md#PLAYER_LOADED) | Saved state loaded, before control returns | Edit `loadFlying` `loadNoClip` `loadFlySpeed` `loadVerticalFlySpeed` `loadTimeScale` | `_player` `dim` `mode` |
| <span id="PlayerDisconnectEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerDisconnectEvent`<br>[`PLAYER_DISCONNECT`](rust/event-names.md#PLAYER_DISCONNECT) | Player leaving | Observe | `_player` |
| <span id="PlayerChatEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerChatEvent`<br>[`PLAYER_CHAT`](rust/event-names.md#PLAYER_CHAT) | Before chat delivery | Cancel<br>Edit `message` | `_player` `message` |
| <span id="ExecutingCommandEvent" data-reply="cancel" data-side="registry"></span>`ll::event::ExecutingCommandEvent`<br>[`EXECUTING_COMMAND`](rust/event-names.md#EXECUTING_COMMAND) | Before dispatching a player command | Cancel | `_player` `name` `command` `verb` `cancelled` |
| <span id="ExecutedCommandEvent" data-reply="observe" data-side="registry"></span>`ll::event::ExecutedCommandEvent`<br>[`EXECUTED_COMMAND`](rust/event-names.md#EXECUTED_COMMAND) | After dispatching a player command | Observe | `_player` `name` `command` `verb` `cancelled` |
| <span id="ServerCommandRegisterEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServerCommandRegisterEvent` | Server command registration | Observe | `commandRegistry` `isClientHostedServer` |
| <span id="ConsoleOutputtingEvent" data-reply="cancel" data-side="registry"></span>`ll::event::ConsoleOutputtingEvent` | Before console output | Cancel<br>Edit `message` | `message` |
| <span id="ConsoleOutputtedEvent" data-reply="observe" data-side="registry"></span>`ll::event::ConsoleOutputtedEvent` | Console output result | Observe | `message` `cancelled` |
| <span id="PlayerChangePermEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerChangePermEvent`<br>[`PLAYER_CHANGE_PERM`](rust/event-names.md#PLAYER_CHANGE_PERM) | Before changing player permissions | Cancel<br>Edit `permission` | `_player` `permission` |
| <span id="PlayerAddExperienceEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerAddExperienceEvent`<br>[`PLAYER_ADD_EXPERIENCE`](rust/event-names.md#PLAYER_ADD_EXPERIENCE) | Before granting experience | Cancel<br>Edit `experience` | `_player` `experience` |
| <span id="ScoreChangedEvent" data-reply="observe" data-side="bds"></span>`ScoreChangedEvent`<br><small>BDS</small> [`SCORE_CHANGED`](rust/event-names.md#SCORE_CHANGED) | Score has changed | Observe | `objective` `displayName` `score` `kind` `name` `entityId` `_player?` |
| <span id="PlayerChangeGameModeEvent" data-reply="cancel" data-side="both"></span>`PlayerChangeGameModeEvent`<br><small>BDS + client</small> [`PLAYER_CHANGE_GAME_MODE`](rust/event-names.md#PLAYER_CHANGE_GAME_MODE) | Before a game mode change | Cancel | `_player` `x` `y` `z` `dim` `from` `to` |
| <span id="PlayerModeChangedEvent" data-reply="observe" data-side="both"></span>`PlayerModeChangedEvent`<br><small>BDS + client</small> [`PLAYER_MODE_CHANGED`](rust/event-names.md#PLAYER_MODE_CHANGED) | Game mode applied | Observe | `_player` `dim` `mode` |

</div>

<div class="pier-event-group" markdown="1">

## Movement, input and dimensions {#movement}

| Subscription ID / Rust constant | When | Reply | Key SNBT fields |
|---|---|---|---|
| <span id="PlayerInputEvent" data-reply="cancel" data-side="both"></span>`PlayerInputEvent`<br><small>BDS + client</small> [`PLAYER_INPUT`](rust/event-names.md#PLAYER_INPUT) | Before handling an input packet | Cancel | `_player` `dim` |
| <span id="PlayerStateInputEvent" data-reply="cancel" data-side="bds"></span>`PlayerStateInputEvent`<br><small>BDS</small> [`PLAYER_STATE_INPUT`](rust/event-names.md#PLAYER_STATE_INPUT) | Before handling a gameplay packet, not loading acknowledgements | Cancel | `_player` `dim` `packet` |
| <span id="PlayerJumpEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerJumpEvent`<br>[`PLAYER_JUMP`](rust/event-names.md#PLAYER_JUMP) | Before a jump | Cancel | `_player` `fromPosition` `toPosition` |
| <span id="PlayerSneakingEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerSneakingEvent`<br>[`PLAYER_SNEAKING`](rust/event-names.md#PLAYER_SNEAKING) | Starting to sneak | Cancel | `_player` |
| <span id="PlayerSneakedEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerSneakedEvent`<br>[`PLAYER_SNEAKED`](rust/event-names.md#PLAYER_SNEAKED) | Ending sneak | Cancel | `_player` |
| <span id="PlayerSprintingEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerSprintingEvent`<br>[`PLAYER_SPRINTING`](rust/event-names.md#PLAYER_SPRINTING) | Starting a sprint | Observe | `_player` |
| <span id="PlayerSprintedEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerSprintedEvent`<br>[`PLAYER_SPRINTED`](rust/event-names.md#PLAYER_SPRINTED) | Ending a sprint | Observe | `_player` |
| <span id="PlayerRideEvent" data-reply="cancel" data-side="bds"></span>`PlayerRideEvent`<br><small>BDS</small> [`PLAYER_RIDE`](rust/event-names.md#PLAYER_RIDE) | Player mounting a vehicle | Cancel | `_player` `x` `y` `z` `dim` `vehicle` `vehicleId` |
| <span id="ActorRideEvent" data-reply="cancel" data-side="bds"></span>`ActorRideEvent`<br><small>BDS</small> [`ACTOR_RIDE`](rust/event-names.md#ACTOR_RIDE) | Non-player mounting a vehicle | Cancel | `passenger` `passengerId` `x` `y` `z` `dim` `vehicle` `vehicleId` |
| <span id="PlayerPushEntityEvent" data-reply="cancel" data-side="bds"></span>`PlayerPushEntityEvent`<br><small>BDS</small> [`PLAYER_PUSH_ENTITY`](rust/event-names.md#PLAYER_PUSH_ENTITY) | Player pushing an actor | Cancel | `_player` `x` `y` `z` `dim` `target` |
| <span id="PlayerSleepEvent" data-reply="cancel" data-side="bds"></span>`PlayerSleepEvent`<br><small>BDS</small> [`PLAYER_SLEEP`](rust/event-names.md#PLAYER_SLEEP) | Before entering a bed | Cancel | `_player` `x` `y` `z` `dim` |
| <span id="PlayerStopSleepEvent" data-reply="observe" data-side="bds"></span>`PlayerStopSleepEvent`<br><small>BDS</small> [`PLAYER_STOP_SLEEP`](rust/event-names.md#PLAYER_STOP_SLEEP) | Leaving a bed | Observe | `_player` `x` `y` `z` `dim` `forceful` `updateLevelList` |
| <span id="PlayerPortalCheckEvent" data-reply="cancel" data-side="both"></span>`PlayerPortalCheckEvent`<br><small>BDS + client</small> [`PLAYER_PORTAL_CHECK`](rust/event-names.md#PLAYER_PORTAL_CHECK) | Before checking portal eligibility | Cancel | `_player` `dim` |
| <span id="PlayerChangeDimensionEvent" data-reply="cancel" data-side="bds"></span>`PlayerChangeDimensionEvent`<br><small>BDS</small> [`PLAYER_CHANGE_DIMENSION`](rust/event-names.md#PLAYER_CHANGE_DIMENSION) | Before transfer; redirect here | Cancel<br>Edit `to` `to_x` `to_y` `to_z` | `_player` `from` `from_x` `from_y` `from_z` `to` `to_x` `to_y` `to_z` `use_portal` `default_landing` `respawn` |
| <span id="PlayerDimensionTransferEvent" data-reply="cancel" data-side="bds"></span>`PlayerDimensionTransferEvent`<br><small>BDS</small> [`PLAYER_DIMENSION_TRANSFER`](rust/event-names.md#PLAYER_DIMENSION_TRANSFER) | Final admission after redirects; only adjust a default portal landing | Cancel<br>Edit `to_x` `to_y` `to_z` | `_player` `from` `from_x` `from_y` `from_z` `to` `to_x` `to_y` `to_z` `use_portal` `default_landing` `respawn` |
| <span id="PlayerDimensionTransferAcceptedEvent" data-reply="observe" data-side="bds"></span>`PlayerDimensionTransferAcceptedEvent`<br><small>BDS</small> [`PLAYER_DIMENSION_TRANSFER_ACCEPTED`](rust/event-names.md#PLAYER_DIMENSION_TRANSFER_ACCEPTED) | Transfer queued or accepted, not necessarily complete | Observe | `_player` `from` `from_x` `from_y` `from_z` `to` `to_x` `to_y` `to_z` `use_portal` `default_landing` `respawn` |
| <span id="PlayerChangedDimensionEvent" data-reply="observe" data-side="bds"></span>`PlayerChangedDimensionEvent`<br><small>BDS</small> [`PLAYER_CHANGED_DIMENSION`](rust/event-names.md#PLAYER_CHANGED_DIMENSION) | Player arrived in target dimension | Observe | `_player` `from` `to` |
| <span id="ActorChangeDimensionEvent" data-reply="cancel" data-side="bds"></span>`ActorChangeDimensionEvent`<br><small>BDS</small> [`ACTOR_CHANGE_DIMENSION`](rust/event-names.md#ACTOR_CHANGE_DIMENSION) | Non-player crossing dimensions | Cancel | `actor` `actorId` `x` `y` `z` `dim` `from` `to` |

</div>

<div class="pier-event-group" markdown="1">

## Combat, death and projectiles {#combat}

| Subscription ID / Rust constant | When | Reply | Key SNBT fields |
|---|---|---|---|
| <span id="PlayerSwingEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerSwingEvent`<br>[`PLAYER_SWING`](rust/event-names.md#PLAYER_SWING) | Arm swing animation | Observe | `_player` |
| <span id="PlayerAttackEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerAttackEvent`<br>[`PLAYER_ATTACK`](rust/event-names.md#PLAYER_ATTACK) | Before attacking | Cancel | `_player` `target` `cause` |
| <span id="PlayerAttackTargetEvent" data-reply="cancel" data-side="bds"></span>`PlayerAttackTargetEvent`<br><small>BDS</small> [`PLAYER_ATTACK_TARGET`](rust/event-names.md#PLAYER_ATTACK_TARGET) | Attack with target identity; check targetKnown | Cancel | `_player` `x` `y` `z` `dim` `target` `targetId?` `targetIsPlayer` `targetKnown` `cause` |
| <span id="ActorHurtEvent" data-reply="cancel" data-side="registry"></span>`ll::event::ActorHurtEvent`<br>[`ACTOR_HURT`](rust/event-names.md#ACTOR_HURT) | Before applying damage | Cancel<br>Edit `damage` | `self` `_player?` `source` `_source` `damage` |
| <span id="PlayerHurtResultEvent" data-reply="observe" data-side="both"></span>`PlayerHurtResultEvent`<br><small>BDS + client</small> [`PLAYER_HURT_RESULT`](rust/event-names.md#PLAYER_HURT_RESULT) | Damage processed, even if health did not change | Observe | `_player` `dim` `damage` |
| <span id="PlayerTotemCheckEvent" data-reply="edit" data-side="both"></span>`PlayerTotemCheckEvent`<br><small>BDS + client</small> [`PLAYER_TOTEM_CHECK`](rust/event-names.md#PLAYER_TOTEM_CHECK) | Override the totem check after handling the stack | `action` → `consumed` `skip` | `_player` `dim` |
| <span id="PlayerConsumeTotemEvent" data-reply="cancel" data-side="bds"></span>`PlayerConsumeTotemEvent`<br><small>BDS</small> [`PLAYER_CONSUME_TOTEM`](rust/event-names.md#PLAYER_CONSUME_TOTEM) | Before totem consumption | Cancel | `_player` `x` `y` `z` `dim` |
| <span id="PlayerDeathProtectionEvent" data-reply="edit" data-side="bds"></span>`PlayerDeathProtectionEvent`<br><small>BDS</small> [`PLAYER_DEATH_PROTECTION`](rust/event-names.md#PLAYER_DEATH_PROTECTION) | Lethal hit without an equipped totem or vanilla rescue; skip if already claimed | `action` → `protect` | `_player` `x` `y` `z` `dim` `cause` `cancelled?` |
| <span id="PlayerKeepInventoryEvent" data-reply="edit" data-side="bds"></span>`PlayerKeepInventoryEvent`<br><small>BDS</small> [`PLAYER_KEEP_INVENTORY`](rust/event-names.md#PLAYER_KEEP_INVENTORY) | Settle one death without changing the gamerule | `action` → `keep` | `_player` `dim` |
| <span id="PlayerDieEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerDieEvent`<br>[`PLAYER_DIE`](rust/event-names.md#PLAYER_DIE) | Player died; block damage instead | Observe | `_player` `source` `_source` |
| <span id="MobDieEvent" data-reply="observe" data-side="registry"></span>`ll::event::MobDieEvent`<br>[`MOB_DIE`](rust/event-names.md#MOB_DIE) | Mob died | Observe | `self` `_self` `source` `_source` |
| <span id="PlayerRespawnEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerRespawnEvent`<br>[`PLAYER_RESPAWN`](rust/event-names.md#PLAYER_RESPAWN) | Player respawn | Observe | `_player` |
| <span id="PlayerSpawnProjectileEvent" data-reply="cancel" data-side="bds"></span>`PlayerSpawnProjectileEvent`<br><small>BDS</small> [`PLAYER_SPAWN_PROJECTILE`](rust/event-names.md#PLAYER_SPAWN_PROJECTILE) | Before a player launches a projectile | Cancel | `_player` `x` `y` `z` `dim` `projectile` |
| <span id="ProjectileCreatedEvent" data-reply="observe" data-side="bds"></span>`ProjectileCreatedEvent`<br><small>BDS</small> [`PROJECTILE_CREATED`](rust/event-names.md#PROJECTILE_CREATED) | Projectile created | Observe | `x` `y` `z` `dim` `projectile` `projectileId` `spawner?` `spawnerId?` `_player?` |
| <span id="ProjectileHitEntityEvent" data-reply="observe" data-side="bds"></span>`ProjectileHitEntityEvent`<br><small>BDS</small> [`PROJECTILE_HIT_ENTITY`](rust/event-names.md#PROJECTILE_HIT_ENTITY) | Projectile hit an actor | Observe | `x` `y` `z` `dim` `projectile` `projectileId` `target` `targetId` `targetIsPlayer` |
| <span id="ProjectileHitBlockEvent" data-reply="observe" data-side="bds"></span>`ProjectileHitBlockEvent`<br><small>BDS</small> [`PROJECTILE_HIT_BLOCK`](rust/event-names.md#PROJECTILE_HIT_BLOCK) | Projectile hit a block | Observe | `x` `y` `z` `dim` `projectile` `projectileId` `block` |
| <span id="PlayerTakeEntityEvent" data-reply="cancel" data-side="bds"></span>`PlayerTakeEntityEvent`<br><small>BDS</small> [`PLAYER_TAKE_ENTITY`](rust/event-names.md#PLAYER_TAKE_ENTITY) | Player taking an arrow or other actor | Cancel | `_player` `x` `y` `z` `dim` `entity` `entityId` `isItemActor` `item` |
| <span id="PlayerPullFishingHookEvent" data-reply="cancel" data-side="bds"></span>`PlayerPullFishingHookEvent`<br><small>BDS</small> [`PLAYER_PULL_FISHING_HOOK`](rust/event-names.md#PLAYER_PULL_FISHING_HOOK) | Reeling in a fishing hook | Cancel | `_player` `x` `y` `z` `dim` `pulled` `pulledId` `pulledIsPlayer` `item` |

</div>

<div class="pier-event-group" markdown="1">

## Items and inventory {#items}

| Subscription ID / Rust constant | When | Reply | Key SNBT fields |
|---|---|---|---|
| <span id="PlayerUseItemEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerUseItemEvent`<br>[`PLAYER_USE_ITEM`](rust/event-names.md#PLAYER_USE_ITEM) | Before using an item | Cancel | `_player` `item` |
| <span id="PlayerItemUseStartEvent" data-reply="cancel" data-side="both"></span>`PlayerItemUseStartEvent`<br><small>BDS + client</small> [`PLAYER_ITEM_USE_START`](rust/event-names.md#PLAYER_ITEM_USE_START) | Before server consumption | Cancel | `_player` `dim` `item` `slot` `method` `consume` `stack?` |
| <span id="PlayerItemUseFinishEvent" data-reply="edit" data-side="both"></span>`PlayerItemUseFinishEvent`<br><small>BDS + client</small> [`PLAYER_ITEM_USE_FINISH`](rust/event-names.md#PLAYER_ITEM_USE_FINISH) | After use; replacement requires a stack compound | `action` → `refill_from_slot` `replace_stack` | `_player` `dim` `item` `slot` `method` `consume` `remaining` `empty` |
| <span id="PlayerUseItemCompleteEvent" data-reply="observe" data-side="bds"></span>`PlayerUseItemCompleteEvent`<br><small>BDS</small> [`PLAYER_USE_ITEM_COMPLETE`](rust/event-names.md#PLAYER_USE_ITEM_COMPLETE) | Completed use, e.g. food or a potion | Observe | `_player` `dim` `item` `count` |
| <span id="PlayerChangeSlotEvent" data-reply="observe" data-side="bds"></span>`PlayerChangeSlotEvent`<br><small>BDS</small> [`PLAYER_CHANGE_SLOT`](rust/event-names.md#PLAYER_CHANGE_SLOT) | Selected hotbar slot changed | Observe | `_player` `dim` `from` `to` `item` |
| <span id="PlayerOpenInventoryEvent" data-reply="cancel" data-side="bds"></span>`PlayerOpenInventoryEvent`<br><small>BDS</small> [`PLAYER_OPEN_INVENTORY`](rust/event-names.md#PLAYER_OPEN_INVENTORY) | Before opening personal inventory | Cancel | `_player` `x` `y` `z` `dim` |
| <span id="PlayerRequestItemActionEvent" data-reply="cancel" data-side="bds"></span>`PlayerRequestItemActionEvent`<br><small>BDS</small> [`PLAYER_REQUEST_ITEM_ACTION`](rust/event-names.md#PLAYER_REQUEST_ITEM_ACTION) | Before each stack request action | Cancel | `_player` `x` `y` `z` `dim` `action` `actionName` `amount` `srcContainer` `srcSlot` `dstContainer` `dstSlot` |
| <span id="PlayerInventoryChangeEvent" data-reply="observe" data-side="bds"></span>`PlayerInventoryChangeEvent`<br><small>BDS</small> [`PLAYER_INVENTORY_CHANGE`](rust/event-names.md#PLAYER_INVENTORY_CHANGE) | Inventory slot already updated | Observe | `_player` `x` `y` `z` `dim` `slot` `oldItem` `oldCount` `newItem` `newCount` `forceBalanced` |
| <span id="PlayerSetArmorEvent" data-reply="cancel" data-side="bds"></span>`PlayerSetArmorEvent`<br><small>BDS</small> [`PLAYER_SET_ARMOR`](rust/event-names.md#PLAYER_SET_ARMOR) | Before changing an armor slot | Cancel | `_player` `x` `y` `z` `dim` `slot` `item` `count` |
| <span id="PlayerPickUpItemEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerPickUpItemEvent`<br>[`PLAYER_PICK_UP_ITEM`](rust/event-names.md#PLAYER_PICK_UP_ITEM) | Before a player picks up an item | Cancel<br>Edit `orgCount` `favoredSlot` | `_player` `item` `orgCount` `favoredSlot` |
| <span id="ActorPickupItemEvent" data-reply="cancel" data-side="bds"></span>`ActorPickupItemEvent`<br><small>BDS</small> [`ACTOR_PICKUP_ITEM`](rust/event-names.md#ACTOR_PICKUP_ITEM) | Actor or player picking up a dropped item | Cancel | `actor` `actorId` `x` `y` `z` `dim` `item` `itemId` `_player?` |
| <span id="PlayerDropItemEvent" data-reply="cancel" data-side="bds"></span>`PlayerDropItemEvent`<br><small>BDS</small> [`PLAYER_DROP_ITEM`](rust/event-names.md#PLAYER_DROP_ITEM) | Before dropping by hand or through inventory | Cancel | `_player` `x` `y` `z` `dim` `item` `randomly` `viaInventoryUi` |
| <span id="PlayerDroppedStackEvent" data-reply="observe" data-side="both"></span>`PlayerDroppedStackEvent`<br><small>BDS + client</small> [`PLAYER_DROPPED_STACK`](rust/event-names.md#PLAYER_DROPPED_STACK) | Successful drop with full item data | Observe | `_player` `dim` `stack` `randomly` |
| <span id="SpawnItemActorEvent" data-reply="cancel" data-side="bds"></span>`SpawnItemActorEvent`<br><small>BDS</small> [`SPAWN_ITEM_ACTOR`](rust/event-names.md#SPAWN_ITEM_ACTOR) | Before creating a dropped item entity | Cancel | `x` `y` `z` `dim` `item` `count` `throwTime` `sourceIsPlayer` `source` |
| <span id="PlayerPickBlockEvent" data-reply="cancel" data-side="both"></span>`PlayerPickBlockEvent`<br><small>BDS + client</small> [`PLAYER_PICK_BLOCK`](rust/event-names.md#PLAYER_PICK_BLOCK) | Server receives a pick-block request | Cancel | `_player` `x` `y` `z` `dim` `with_data` |

</div>

<div class="pier-event-group" markdown="1">

## Interactions and containers {#interaction}

| Subscription ID / Rust constant | When | Reply | Key SNBT fields |
|---|---|---|---|
| <span id="PlayerInteractBlockEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerInteractBlockEvent`<br>[`PLAYER_INTERACT_BLOCK`](rust/event-names.md#PLAYER_INTERACT_BLOCK) | Player right-clicks a block | Cancel | `_player` `item` `blockPos` `face` `clickPos` `block` |
| <span id="PlayerUseItemOnEvent" data-reply="cancel" data-side="bds"></span>`PlayerUseItemOnEvent`<br><small>BDS</small> [`PLAYER_USE_ITEM_ON`](rust/event-names.md#PLAYER_USE_ITEM_ON) | Use an item on a block | Cancel | `_player` `x` `y` `z` `dim` `face` `isFirstEvent` `item` |
| <span id="BlockInteractedEvent" data-reply="cancel" data-side="bds"></span>`BlockInteractedEvent`<br><small>BDS</small> [`BLOCK_INTERACTED`](rust/event-names.md#BLOCK_INTERACTED) | Door, lever or other block interaction | Cancel | `_player` `x` `y` `z` `dim` `face` `block` |
| <span id="PlayerInteractEntityEvent" data-reply="cancel" data-side="bds"></span>`PlayerInteractEntityEvent`<br><small>BDS</small> [`PLAYER_INTERACT_ENTITY`](rust/event-names.md#PLAYER_INTERACT_ENTITY) | Trade, feed or otherwise interact | Cancel | `_player` `x` `y` `z` `dim` `target` `targetId?` `targetKnown` `targetIsPlayer` `item` |
| <span id="ArmorStandSwapItemEvent" data-reply="cancel" data-side="bds"></span>`ArmorStandSwapItemEvent`<br><small>BDS</small> [`ARMOR_STAND_SWAP_ITEM`](rust/event-names.md#ARMOR_STAND_SWAP_ITEM) | Swap armor stand equipment | Cancel | `_player` `x` `y` `z` `dim` `slot` `standId` |
| <span id="PlayerAttackItemFrameEvent" data-reply="cancel" data-side="bds"></span>`PlayerAttackItemFrameEvent`<br><small>BDS</small> [`PLAYER_ATTACK_ITEM_FRAME`](rust/event-names.md#PLAYER_ATTACK_ITEM_FRAME) | Remove an item from a frame | Cancel | `_player` `x` `y` `z` `dim` |
| <span id="PlayerOperatedItemFrameEvent" data-reply="cancel" data-side="bds"></span>`PlayerOperatedItemFrameEvent`<br><small>BDS</small> [`PLAYER_OPERATED_ITEM_FRAME`](rust/event-names.md#PLAYER_OPERATED_ITEM_FRAME) | Rotate an item in a frame | Cancel | `_player` `x` `y` `z` `dim` |
| <span id="PlayerEditSignEvent" data-reply="cancel" data-side="bds"></span>`PlayerEditSignEvent`<br><small>BDS</small> [`PLAYER_EDIT_SIGN`](rust/event-names.md#PLAYER_EDIT_SIGN) | Edit an existing sign | Cancel | `_player` `x` `y` `z` `dim` |
| <span id="PlayerOpenContainerEvent" data-reply="cancel" data-side="bds"></span>`PlayerOpenContainerEvent`<br><small>BDS</small> [`PLAYER_OPEN_CONTAINER`](rust/event-names.md#PLAYER_OPEN_CONTAINER) | Before opening a container block | Cancel | `_player` `x` `y` `z` `dim` `containerType` `container` `block` |
| <span id="PlayerOpenContainerScreenEvent" data-reply="cancel" data-side="bds"></span>`PlayerOpenContainerScreenEvent`<br><small>BDS</small> [`PLAYER_OPEN_CONTAINER_SCREEN`](rust/event-names.md#PLAYER_OPEN_CONTAINER_SCREEN) | Before a container UI opens, including actor-owned inventories | Cancel | `_player` `x` `y` `z` `dim` `owner` `ownerX?` `ownerY?` `ownerZ?` `ownerId?` `ownerType?` |
| <span id="PlayerCloseContainerEvent" data-reply="observe" data-side="bds"></span>`PlayerCloseContainerEvent`<br><small>BDS</small> [`PLAYER_CLOSE_CONTAINER`](rust/event-names.md#PLAYER_CLOSE_CONTAINER) | Container is closing | Observe | `_player` `x` `y` `z` `dim` `block` |
| <span id="ContainerChangeEvent" data-reply="observe" data-side="bds"></span>`ContainerChangeEvent`<br><small>BDS</small> [`CONTAINER_CHANGE`](rust/event-names.md#CONTAINER_CHANGE) | Container slot updated | Observe | `x` `y` `z` `dim` `slot` `oldItem` `oldCount` `newItem` `newCount` |
| <span id="ChestPairEvent" data-reply="cancel" data-side="bds"></span>`ChestPairEvent`<br><small>BDS</small> [`CHEST_PAIR`](rust/event-names.md#CHEST_PAIR) | Before joining two chests | Cancel | `x` `y` `z` `dim` `otherX` `otherY` `otherZ` |
| <span id="ChestOpenCheckEvent" data-reply="edit" data-side="both"></span>`ChestOpenCheckEvent`<br><small>BDS + client</small> [`CHEST_OPEN_CHECK`](rust/event-names.md#CHEST_OPEN_CHECK) | Override the chest lid test | `action` → `allow` `deny` | `x` `y` `z` `dim` `allowed` `_player?` |
| <span id="PlayerUseBucketPlaceEvent" data-reply="cancel" data-side="bds"></span>`PlayerUseBucketPlaceEvent`<br><small>BDS</small> [`PLAYER_USE_BUCKET_PLACE`](rust/event-names.md#PLAYER_USE_BUCKET_PLACE) | Bucket releases liquid | Cancel | `x` `y` `z` `dim` `face` `item` `block` `byPlayer` `_player?` |
| <span id="PlayerUseBucketTakeEvent" data-reply="cancel" data-side="bds"></span>`PlayerUseBucketTakeEvent`<br><small>BDS</small> [`PLAYER_USE_BUCKET_TAKE`](rust/event-names.md#PLAYER_USE_BUCKET_TAKE) | Bucket collects liquid or powder snow | Cancel | `x` `y` `z` `dim` `face` `item` `block` `byPlayer` `_player?` |
| <span id="PlayerUseRespawnAnchorEvent" data-reply="cancel" data-side="bds"></span>`PlayerUseRespawnAnchorEvent`<br><small>BDS</small> [`PLAYER_USE_RESPAWN_ANCHOR`](rust/event-names.md#PLAYER_USE_RESPAWN_ANCHOR) | Use a respawn anchor | Cancel | `_player` `x` `y` `z` `dim` `charge` |
| <span id="NpcCommandEvent" data-reply="cancel" data-side="bds"></span>`NpcCommandEvent`<br><small>BDS</small> [`NPC_COMMAND`](rust/event-names.md#NPC_COMMAND) | NPC about to run a command | Cancel | `x` `y` `z` `dim` `npc` `npcId` `actionIndex` `scene` `command` `_player?` |

</div>

<div class="pier-event-group" markdown="1">

## Mining, placement and block changes {#blocks}

| Subscription ID / Rust constant | When | Reply | Key SNBT fields |
|---|---|---|---|
| <span id="PlayerAttackBlockEvent" data-reply="cancel" data-side="bds"></span>`PlayerAttackBlockEvent`<br><small>BDS</small> [`PLAYER_ATTACK_BLOCK`](rust/event-names.md#PLAYER_ATTACK_BLOCK) | First hit, before the game mode handles mining | Cancel | `_player` `x` `y` `z` `dim` `face` `block` |
| <span id="PlayerStartDestroyBlockEvent" data-reply="observe" data-side="bds"></span>`PlayerStartDestroyBlockEvent`<br><small>BDS</small> [`PLAYER_START_DESTROY_BLOCK`](rust/event-names.md#PLAYER_START_DESTROY_BLOCK) | Mining started; observe only | Observe | `_player` `x` `y` `z` `dim` `face` |
| <span id="PlayerMineProgressEvent" data-reply="edit" data-side="both"></span>`PlayerMineProgressEvent`<br><small>BDS + client</small> [`PLAYER_MINE_PROGRESS`](rust/event-names.md#PLAYER_MINE_PROGRESS) | Continue mining; bind only at zero progress | `action` → `bind_target` | `_player` `x` `y` `z` `dim` `face` `progress` |
| <span id="PlayerDestroyBlockEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerDestroyBlockEvent`<br>[`PLAYER_DESTROY_BLOCK`](rust/event-names.md#PLAYER_DESTROY_BLOCK) | Player breaking a block | Cancel | `_player` `pos` |
| <span id="ActorDestroyBlockEvent" data-reply="cancel" data-side="bds"></span>`ActorDestroyBlockEvent`<br><small>BDS</small> [`ACTOR_DESTROY_BLOCK`](rust/event-names.md#ACTOR_DESTROY_BLOCK) | Mob about to remove a block | Cancel | `x` `y` `z` `dim` `actor` `actorId` `block` |
| <span id="BlockDestroyEvent" data-reply="cancel" data-side="both"></span>`BlockDestroyEvent`<br><small>BDS + client</small> [`BLOCK_DESTROY`](rust/event-names.md#BLOCK_DESTROY) | Cell removal from any source; no actor attribution | Cancel | `x` `y` `z` `dim` `block` `dropResources` |
| <span id="PlayerTryPlaceBlockEvent" data-reply="cancel" data-side="bds"></span>`PlayerTryPlaceBlockEvent`<br><small>BDS</small> [`PLAYER_TRY_PLACE_BLOCK`](rust/event-names.md#PLAYER_TRY_PLACE_BLOCK) | Placement attempt with actual block variant | Cancel | `_player` `x` `y` `z` `dim` `face` `block` |
| <span id="PlayerPlacingBlockEvent" data-reply="cancel" data-side="registry"></span>`ll::event::PlayerPlacingBlockEvent`<br>[`PLAYER_PLACING_BLOCK`](rust/event-names.md#PLAYER_PLACING_BLOCK) | Before a player places a block | Cancel | `_player` `pos` `face` `placedBlock` |
| <span id="PlayerPlacedBlockEvent" data-reply="observe" data-side="registry"></span>`ll::event::PlayerPlacedBlockEvent`<br>[`PLAYER_PLACED_BLOCK`](rust/event-names.md#PLAYER_PLACED_BLOCK) | Block already placed | Observe | `_player` `pos` `face` `placedBlock` |
| <span id="PlacementCheckEvent" data-reply="edit" data-side="both"></span>`PlacementCheckEvent`<br><small>BDS + client</small> [`PLACEMENT_CHECK`](rust/event-names.md#PLACEMENT_CHECK) | Override the placement test | `action` → `allow` `deny` `ignore_entities` `test_as_stone` | `x` `y` `z` `dim` `block` `face` `actor` |
| <span id="BlockChangedEvent" data-reply="observe" data-side="registry"></span>`ll::event::BlockChangedEvent`<br>[`BLOCK_CHANGED`](rust/event-names.md#BLOCK_CHANGED) | World block changed | Observe | `dim` `pos` `layer` `previousBlock` `newBlock` |
| <span id="BlockLootEvent" data-reply="edit" data-side="both"></span>`BlockLootEvent`<br><small>BDS + client</small> [`BLOCK_LOOT`](rust/event-names.md#BLOCK_LOOT) | Choose block drops | `action` → `self_item` `none` | `x` `y` `z` `dim` `block` `cause` |
| <span id="MovingBlockDropsEvent" data-reply="edit" data-side="both"></span>`MovingBlockDropsEvent`<br><small>BDS + client</small> [`MOVING_BLOCK_DROPS`](rust/event-names.md#MOVING_BLOCK_DROPS) | Unwrap a moving block before drops | `action` → `unwrap` | `x` `y` `z` `dim` `block` |
| <span id="BlockFallEvent" data-reply="cancel" data-side="bds"></span>`BlockFallEvent`<br><small>BDS</small> [`BLOCK_FALL`](rust/event-names.md#BLOCK_FALL) | Unsupported block about to fall | Cancel | `x` `y` `z` `dim` `block` `creative` |
| <span id="FallingBlockTeleportEvent" data-reply="edit" data-side="both"></span>`FallingBlockTeleportEvent`<br><small>BDS + client</small> [`FALLING_BLOCK_TELEPORT`](rust/event-names.md#FALLING_BLOCK_TELEPORT) | Falling block about to teleport | `action` → `keep_falling` | `actor` `x` `y` `z` `dim` `cause` |
| <span id="DragonEggTeleportEvent" data-reply="cancel" data-side="bds"></span>`DragonEggTeleportEvent`<br><small>BDS</small> [`DRAGON_EGG_TELEPORT`](rust/event-names.md#DRAGON_EGG_TELEPORT) | Dragon egg moving from this cell | Cancel | `x` `y` `z` `dim` |
| <span id="LiquidFlowEvent" data-reply="cancel" data-side="bds"></span>`LiquidFlowEvent`<br><small>BDS</small> [`LIQUID_FLOW`](rust/event-names.md#LIQUID_FLOW) | Liquid entering a destination cell | Cancel | `x` `y` `z` `dim` `fromX` `fromY` `fromZ` `direction` `liquid` |
| <span id="FarmlandDecayEvent" data-reply="cancel" data-side="bds"></span>`FarmlandDecayEvent`<br><small>BDS</small> [`FARMLAND_DECAY`](rust/event-names.md#FARMLAND_DECAY) | Farmland turning back into dirt | Cancel | `x` `y` `z` `dim` `fallDistance` `byPlayer` `actor` `_player?` |
| <span id="FireSpreadEvent" data-reply="cancel" data-side="registry"></span>`ll::event::FireSpreadEvent`<br>[`FIRE_SPREAD`](rust/event-names.md#FIRE_SPREAD) | Fire spreading to a block | Cancel | `dim` `pos` |
| <span id="SculkBlockGrowthEvent" data-reply="cancel" data-side="bds"></span>`SculkBlockGrowthEvent`<br><small>BDS</small> [`SCULK_BLOCK_GROWTH`](rust/event-names.md#SCULK_BLOCK_GROWTH) | Sculk charge spent on growth | Cancel | `x` `y` `z` `dim` |

</div>

<div class="pier-event-group" markdown="1">

## Redstone and automation {#machines}

| Subscription ID / Rust constant | When | Reply | Key SNBT fields |
|---|---|---|---|
| <span id="RedstoneUpdateEvent" data-reply="cancel" data-side="bds"></span>`RedstoneUpdateEvent`<br><small>BDS</small> [`REDSTONE_UPDATE`](rust/event-names.md#REDSTONE_UPDATE) | Circuit update or observer pulse | Cancel | `x` `y` `z` `dim` `strength` `isFirstTime` |
| <span id="PlayerStepOnPressurePlateEvent" data-reply="cancel" data-side="bds"></span>`PlayerStepOnPressurePlateEvent`<br><small>BDS</small> [`PLAYER_STEP_ON_PRESSURE_PLATE`](rust/event-names.md#PLAYER_STEP_ON_PRESSURE_PLATE) | Player triggers a plate or tripwire | Cancel | `_player` `x` `y` `z` `dim` `kind` |
| <span id="ActorStepOnPressurePlateEvent" data-reply="cancel" data-side="bds"></span>`ActorStepOnPressurePlateEvent`<br><small>BDS</small> [`ACTOR_STEP_ON_PRESSURE_PLATE`](rust/event-names.md#ACTOR_STEP_ON_PRESSURE_PLATE) | Non-player triggers a plate or tripwire | Cancel | `actor` `actorId` `x` `y` `z` `dim` `kind` |
| <span id="PistonPushEvent" data-reply="cancel" data-side="bds"></span>`PistonPushEvent`<br><small>BDS</small> [`PISTON_PUSH`](rust/event-names.md#PISTON_PUSH) | Piston extending or retracting | Cancel | `x` `y` `z` `dim` `facing` `attached` |
| <span id="PistonPartBreakEvent" data-reply="edit" data-side="both"></span>`PistonPartBreakEvent`<br><small>BDS + client</small> [`PISTON_PART_BREAK`](rust/event-names.md#PISTON_PART_BREAK) | Piston breaking a paired block | `action` → `drop_secondary` | `x` `y` `z` `dim` `block` `second` |
| <span id="PistonCollisionEvent" data-reply="edit" data-side="both"></span>`PistonCollisionEvent`<br><small>BDS + client</small> [`PISTON_COLLISION`](rust/event-names.md#PISTON_COLLISION) | Moving block pushing actors | `action` → `preserve_axes` | `x` `y` `z` `dim` `block` `slime` |
| <span id="HopperSearchItemEvent" data-reply="cancel" data-side="bds"></span>`HopperSearchItemEvent`<br><small>BDS</small> [`HOPPER_SEARCH_ITEM`](rust/event-names.md#HOPPER_SEARCH_ITEM) | Before a hopper pulls an item | Cancel | `x` `y` `z` `dim` `minecart` `fromEntity` `item` `count` `slot` `face` |
| <span id="HopperPushOutEvent" data-reply="cancel" data-side="bds"></span>`HopperPushOutEvent`<br><small>BDS</small> [`HOPPER_PUSH_OUT`](rust/event-names.md#HOPPER_PUSH_OUT) | Before a hopper pushes an item | Cancel | `x` `y` `z` `dim` `minecart` `fromEntity` `item` `count` `slot` `face` |
| <span id="HopperSlotWriteEvent" data-reply="edit" data-side="both"></span>`HopperSlotWriteEvent`<br><small>BDS + client</small> [`HOPPER_SLOT_WRITE`](rust/event-names.md#HOPPER_SLOT_WRITE) | Before the destination slot write | `action` → `consume` | `x` `y` `z` `dim` `face` `slot` `count` `item` `custom_name` `display_name` |
| <span id="HopperTransferEvent" data-reply="observe" data-side="both"></span>`HopperTransferEvent`<br><small>BDS + client</small> [`HOPPER_TRANSFER`](rust/event-names.md#HOPPER_TRANSFER) | Transfer completed | Observe | `x` `y` `z` `slot` `item` `count` `old_item` `old_count` |
| <span id="DispenseItemEvent" data-reply="cancel" data-side="bds"></span>`DispenseItemEvent`<br><small>BDS</small> [`DISPENSE_ITEM`](rust/event-names.md#DISPENSE_ITEM) | Before an item is dispensed | Cancel | `x` `y` `z` `dim` `item` `count` `slot` `face` |
| <span id="MachineItemCostEvent" data-reply="edit" data-side="both"></span>`MachineItemCostEvent`<br><small>BDS + client</small> [`MACHINE_ITEM_COST`](rust/event-names.md#MACHINE_ITEM_COST) | Dispenser or dropper consumes a stack | `action` → `keep` | `x` `y` `z` `dim` `slot` `count` `item` |
| <span id="CommandBlockExecuteEvent" data-reply="cancel" data-side="bds"></span>`CommandBlockExecuteEvent`<br><small>BDS</small> [`COMMAND_BLOCK_EXECUTE`](rust/event-names.md#COMMAND_BLOCK_EXECUTE) | Command block or minecart executing | Cancel | `x` `y` `z` `dim` `command` `minecart` |

</div>

<div class="pier-event-group" markdown="1">

## Entities, explosions and world simulation {#world}

| Subscription ID / Rust constant | When | Reply | Key SNBT fields |
|---|---|---|---|
| <span id="SpawningMobEvent" data-reply="cancel" data-side="registry"></span>`ll::event::SpawningMobEvent`<br>[`SPAWNING_MOB`](rust/event-names.md#SPAWNING_MOB) | Before spawning a mob | Cancel<br>Edit `naturalSpawn` `surface` `fromSpawner` | `dim` `pos` `identifier` `_identifier` `spawner?` `naturalSpawn` `surface` `fromSpawner` |
| <span id="SpawnedMobEvent" data-reply="observe" data-side="registry"></span>`ll::event::SpawnedMobEvent`<br>[`SPAWNED_MOB`](rust/event-names.md#SPAWNED_MOB) | Mob spawned | Observe | `dim` `pos` `identifier` `_identifier` `mob?` `naturalSpawn` `surface` `fromSpawner` |
| <span id="ActorTransformEvent" data-reply="observe" data-side="bds"></span>`ActorTransformEvent`<br><small>BDS</small> [`ACTOR_TRANSFORM`](rust/event-names.md#ACTOR_TRANSFORM) | Actor replaced by another | Observe | `x` `y` `z` `dim` `from` `fromId` `to` `toId` |
| <span id="ActorGetEffectEvent" data-reply="cancel" data-side="bds"></span>`ActorGetEffectEvent`<br><small>BDS</small> [`ACTOR_GET_EFFECT`](rust/event-names.md#ACTOR_GET_EFFECT) | Effect applied or renewed | Cancel | `x` `y` `z` `dim` `actor` `actorId` `_player?` `effect` `effectId` `amplifier` `duration` `updated` |
| <span id="ActorRemoveEffectEvent" data-reply="observe" data-side="bds"></span>`ActorRemoveEffectEvent`<br><small>BDS</small> [`ACTOR_REMOVE_EFFECT`](rust/event-names.md#ACTOR_REMOVE_EFFECT) | Effect removal notification | Observe | `x` `y` `z` `dim` `actor` `actorId` `_player?` `effect` `effectId` `amplifier` `duration` |
| <span id="ExplosionEvent" data-reply="cancel" data-side="both"></span>`ExplosionEvent`<br><small>BDS + client</small> [`EXPLOSION`](rust/event-names.md#EXPLOSION) | Before the entire explosion, including damage | Cancel | `x` `y` `z` `dim` `radius` `maxResistance` `fire` `breaksBlocks` `underwater` `sourceIsPlayer` `sourceId` `source` |
| <span id="ExplosionBlocksEvent" data-reply="cancel" data-side="bds"></span>`ExplosionBlocksEvent`<br><small>BDS</small> [`EXPLOSION_BLOCKS`](rust/event-names.md#EXPLOSION_BLOCKS) | Block destruction phase only; inspect truncated | Cancel<br>Edit `keep` | `x` `y` `z` `dim` `radius` `sourceIsPlayer` `sourceId` `source` `count` `truncated` `blocks` |
| <span id="WitherDestroyEvent" data-reply="cancel" data-side="bds"></span>`WitherDestroyEvent`<br><small>BDS</small> [`WITHER_DESTROY`](rust/event-names.md#WITHER_DESTROY) | Wither destroying blocks | Cancel | `x` `y` `z` `dim` `range` `attackType` `witherId` |
| <span id="RespawnAnchorExplodeEvent" data-reply="cancel" data-side="bds"></span>`RespawnAnchorExplodeEvent`<br><small>BDS</small> [`RESPAWN_ANCHOR_EXPLODE`](rust/event-names.md#RESPAWN_ANCHOR_EXPLODE) | Before a respawn anchor explodes | Cancel | `x` `y` `z` `dim` `charge` |
| <span id="DragonRespawnEvent" data-reply="cancel" data-side="bds"></span>`DragonRespawnEvent`<br><small>BDS</small> [`DRAGON_RESPAWN`](rust/event-names.md#DRAGON_RESPAWN) | Ender dragon respawn, not initial spawn | Cancel | `dim` |
| <span id="PortalCreateEvent" data-reply="cancel" data-side="bds"></span>`PortalCreateEvent`<br><small>BDS</small> [`PORTAL_CREATE`](rust/event-names.md#PORTAL_CREATE) | Frame becoming a Nether portal | Cancel | `x` `y` `z` `dim` |
| <span id="PortalSpawnPigZombieEvent" data-reply="cancel" data-side="both"></span>`PortalSpawnPigZombieEvent`<br><small>BDS + client</small> [`PORTAL_SPAWN_PIG_ZOMBIE`](rust/event-names.md#PORTAL_SPAWN_PIG_ZOMBIE) | Portal spawning a zombified piglin | Cancel | `x` `y` `z` `dim` `axis` |
| <span id="PortalSpawnRollEvent" data-reply="edit" data-side="both"></span>`PortalSpawnRollEvent`<br><small>BDS + client</small> [`PORTAL_SPAWN_ROLL`](rust/event-names.md#PORTAL_SPAWN_ROLL) | Portal spawn roll succeeded | `action` → `manual` | `x` `y` `z` `dim` `axis` |
| <span id="PortalTickFinishedEvent" data-reply="observe" data-side="both"></span>`PortalTickFinishedEvent`<br><small>BDS + client</small> [`PORTAL_TICK_FINISHED`](rust/event-names.md#PORTAL_TICK_FINISHED) | End of portal tick after manual selection | Observe | `x` `y` `z` `dim` `axis` |
| <span id="WeatherChangeEvent" data-reply="observe" data-side="bds"></span>`WeatherChangeEvent`<br><small>BDS</small> [`WEATHER_CHANGE`](rust/event-names.md#WEATHER_CHANGE) | Weather change notification | Observe | `rainLevel` `rainTime` `lightningLevel` `lightningTime` |
| <span id="VillageAddedEvent" data-reply="observe" data-side="both"></span>`VillageAddedEvent`<br><small>BDS + client</small> [`VILLAGE_ADDED`](rust/event-names.md#VILLAGE_ADDED) | Village registered | Observe | `uuid` `dim` `restored` |
| <span id="VillageTickEvent" data-reply="observe" data-side="both"></span>`VillageTickEvent`<br><small>BDS + client</small> [`VILLAGE_TICK`](rust/event-names.md#VILLAGE_TICK) | Before a village update | Observe | `uuid` `dim` `tick` |

</div>

<div class="pier-event-group" markdown="1">

## Server lifecycle and ticks {#runtime}

| Subscription ID / Rust constant | When | Reply | Key SNBT fields |
|---|---|---|---|
| <span id="ServerStartedEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServerStartedEvent`<br>[`SERVER_STARTED`](rust/event-names.md#SERVER_STARTED) | Server started | Observe | `server` |
| <span id="ServerStoppingEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServerStoppingEvent`<br>[`SERVER_STOPPING`](rust/event-names.md#SERVER_STOPPING) | Server shutting down | Observe | `server` |
| <span id="ServerLevelTickEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServerLevelTickEvent`<br>[`SERVER_LEVEL_TICK`](rust/event-names.md#SERVER_LEVEL_TICK) | Before the server sub-tick | Observe | `level` |
| <span id="ServerLevelTickEndEvent" data-reply="observe" data-side="both"></span>`ServerLevelTickEndEvent`<br><small>BDS + client</small> [`SERVER_LEVEL_TICK_END`](rust/event-names.md#SERVER_LEVEL_TICK_END) | After a completed simulation tick | Observe | `tick` |
| <span id="ServiceRegisterEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServiceRegisterEvent` | LL service registered, not a Pier service | Observe | `eventId` |
| <span id="ServiceUnregisterEvent" data-reply="observe" data-side="registry"></span>`ll::event::ServiceUnregisterEvent` | LL service removed | Observe | `eventId` |

</div>

<div class="pier-event-group" markdown="1">

## Client only: input, UI and worlds {#client}

| Subscription ID / Rust constant | When | Reply | Key SNBT fields |
|---|---|---|---|
| <span id="KeyInputEvent" data-reply="cancel" data-side="client"></span>`ll::event::KeyInputEvent`<br>[`KEY_INPUT`](rust/event-names.md#KEY_INPUT) | Before key handling; 0 up, 1 down | Cancel<br>Edit `keyCode` `action` | `keyCode` `action` |
| <span id="MouseInputEvent" data-reply="cancel" data-side="client"></span>`ll::event::MouseInputEvent` | Before mouse handling | Cancel<br>Edit `actionButtonId` `buttonData` `x` `y` `dx` `dy` | `actionButtonId` `buttonData` `x` `y` `dx` `dy` |
| <span id="BeforeUIRenderEvent" data-reply="cancel" data-side="client"></span>`ll::event::BeforeUIRenderEvent` | Before rendering the UI | Cancel | `screenView` `uiRenderContext` |
| <span id="AfterUIRenderEvent" data-reply="observe" data-side="client"></span>`ll::event::AfterUIRenderEvent` | UI frame rendered | Observe | `screenView` `uiRenderContext` |
| <span id="ClientCommandRegisterEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientCommandRegisterEvent` | Client command registration | Observe | `commandRegistry` |
| <span id="ClientStartJoinLevelEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientStartJoinLevelEvent` | Client begins joining a world | Observe | `self` `isJoiningLocalServer` `serverName` `worldName` |
| <span id="ClientCancelJoinLevelEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientCancelJoinLevelEvent` | Joining was cancelled | Observe | `self` |
| <span id="ClientJoinLevelEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientJoinLevelEvent` | Client joined a world | Observe | `self` `player` |
| <span id="ClientExitLevelEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientExitLevelEvent` | Client left a world | Observe | `self` |
| <span id="ClientLevelTickEvent" data-reply="observe" data-side="client"></span>`ll::event::ClientLevelTickEvent` | Client world tick | Observe | `level` |

</div>

<div class="pier-event-group" markdown="1">

## Base types, not standalone subscriptions {#bases}

| Subscription ID / Rust constant | When | Reply | Key SNBT fields |
|---|---|---|---|
| <span id="PlayerLeftClickEvent" data-reply="base" data-side="registry"></span>`ll::event::PlayerLeftClickEvent`<br>[`PLAYER_LEFT_CLICK`](rust/event-names.md#PLAYER_LEFT_CLICK) | Use PlayerAttackEvent, PlayerDestroyBlockEvent or PlayerSwingEvent | Base type | `—` |
| <span id="PlayerRightClickEvent" data-reply="base" data-side="registry"></span>`ll::event::PlayerRightClickEvent`<br>[`PLAYER_RIGHT_CLICK`](rust/event-names.md#PLAYER_RIGHT_CLICK) | Use PlayerInteractBlockEvent, PlayerUseItemEvent or PlayerPlacingBlockEvent | Base type | `—` |

</div>

</div>

## Cancellation, actions and field edits {#reply}

Run `/pier events` or enumerate with [Go](go/events.md#ListEvents), [Zig](zig/server.md#server.listEventsChecked), [C++](cpp/events.md#list_events_checked) or [Rust](rust/event.md#fn.try_list). If the host lists an extra namespace such as `ll::event::player::PlayerChatEvent`, copy the full runtime ID. A suffix works only when unique. Always check the subscription result: enumeration does not install the hook.

**Choose the right phase:** veto `PlayerChangeGameModeEvent`, observe `PlayerModeChangedEvent`. Block an entire explosion with `ExplosionEvent`, or protect just the blocks with `ExplosionBlocksEvent`. A trailing `?` marks a conditional field and is not part of the key. These are key fields, not every possible value. Check `partial`, `_unresolved` and `targetKnown` before relying on a payload.

| Reply | Example SNBT | Limits |
|---|---|---|
| Cancel | `{cancelled:1b}` | `1b` is a byte. Only cancellable events accept this. Intercept an earlier stage for read-only notifications. |
| Edit | `{message:"hello"}` | Send only the keys to change. Never write enriched fields such as `_player` and `_source` back to the engine. |
| `action` | `{action:"keep"}` | On `PlayerKeepInventoryEvent`, retain inventory for this death only, without preventing death. `replace_stack` requires a `replacement` compound. |
| `keep` | `{keep:[[1,64,2]]}` | On `ExplosionBlocksEvent`, protect these cells. Cancellation wins. If `truncated` is 1, an empty list does not mean no blocks are affected. |

Redirect a dimension change in `PlayerChangeDimensionEvent` with `to` or all three of `to_x`, `to_y`, `to_z`. `PlayerDimensionTransferEvent` can veto admission but cannot change dimension. A landing override is valid only for `default_landing`. `PlayerDimensionTransferAcceptedEvent` is not arrival; wait for `PlayerChangedDimensionEvent`.

## Subscribe in four languages {#subscribe}

These examples **block every player drop**. Use a test world. Register on the appropriate host thread after initialization. Priority runs from `0` first to `4` last, with `2` normal. Check errors or null handles, retain the listener on the mod instance and unsubscribe on disable. Dropping a Rust listener unsubscribes. The C++ example assumes ABI and slot checks have passed. Read `PierStr` by length. The write sink and context, as well as Zig's `ev.snbt`, are valid only during the callback.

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
