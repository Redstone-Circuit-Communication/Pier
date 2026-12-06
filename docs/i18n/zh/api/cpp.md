## fe131799b6

> Version string of the running game.

正在运行的游戏版本字符串。

## 41b8b8a8ec

> Network protocol of the running host, independent of the save.

正在运行的宿主所用的网络协议号。

## 194c12be54

> Network protocol last written to the save.

上次写入存档的网络协议号。

## b309f48312

> Game version of the running host as major.minor.patch.

正在运行的游戏版本，格式为 `major.minor.patch`。

## 7b09f62488

> ll::getLoaderVersion, the running LeviLamina

`ll::getLoaderVersion`，正在运行的 LeviLamina 版本

## 49593f4e09

> LevelData::mLevelName, the world name

`LevelData::mLevelName`，世界名

## c4cbf679d8

> LevelData::mIsHardcore, "1" or "0"

`LevelData::mIsHardcore`，"1" 或 "0"

## b17dbe7e2f

> LevelData::mWorldStartCount, how many times the world was opened

`LevelData::mWorldStartCount`，世界被打开过的次数

## c74587e286

> LevelData::mEducationFeaturesEnabled, "1" or "0"

`LevelData::mEducationFeaturesEnabled`，"1" 或 "0"

## 2e93ee55d1

> Decimal tick ID from the authoritative Level::getCurrentServerTick.

权威世界的 Level::getCurrentServerTick 返回的十进制刻编号。

## 78441d619e

> sys_utils::getSystemName

取自 `sys_utils::getSystemName`

## 799228fdb2

> sys_utils::getSystemVersion → string

取自 `sys_utils::getSystemVersion`，返回字符串

## b5e6b792dd

> sys_utils::getSystemLocaleCode

取自 `sys_utils::getSystemLocaleCode`

## 2f1099953b

> sys_utils::getLocalTime → SNBT {year,month,day,hour,minute,second,ms}

取自 `sys_utils::getLocalTime`，返回 SNBT `{year,month,day,hour,minute,second,ms}`

## 1216edd301

> the id of the server process

服务端进程的 id

## 851480bb97

> (G) Player::getPlayerGameType; write via player_set_gamemode

(G) `Player::getPlayerGameType`；写入用 `player_set_gamemode`

## 2823184b39

> (S) attribute Player::LEVEL()

(S) 属性 `Player::LEVEL()`

## 22f52257d5

> (S) attribute Player::EXPERIENCE() (progress 0..1)

(S) 属性 `Player::EXPERIENCE()`（经验条进度，0 到 1）

## a72aa8d2f9

> (S) attribute Player::HUNGER()

(S) 属性 `Player::HUNGER()`

## 63464f909e

> (S) attribute Player::SATURATION()

(S) 属性 `Player::SATURATION()`

## b6a0423e9d

> (S) attribute Player::EXHAUSTION()

(S) 属性 `Player::EXHAUSTION()`

## c00f6e728d

> (G) Player::getXpNeededForNextLevel

(G) `Player::getXpNeededForNextLevel`

## 7d1de3aa62

> (G) Player::getLuck

(G) `Player::getLuck`

## 8d91b1639d

> (G) Player::getSelectedItemSlot; set via PIER_PACT_SET_SELECTED_SLOT

(G) `Player::getSelectedItemSlot`；设置用 `PIER_PACT_SET_SELECTED_SLOT`

## 76a176b86c

> (G) Player::isOperator

(G) `Player::isOperator`

## 1715b41901

> (G) Player::canUseOperatorBlocks

(G) `Player::canUseOperatorBlocks`

## f2f511c3ae

> (G) Player::isFlying

(G) `Player::isFlying`

## 08eeb2ac2a

> (G) Player::canJump

(G) `Player::canJump`

## 31789c463f

> (G) Player::isEmoting

(G) `Player::isEmoting`

## 7be9b9c63b

> (G) Player feet inside the bounds of an ongoing raid

(G) 玩家的脚下位置是否落在进行中的袭击范围内。

## 58a480a207

> (G) Player::isHurt

(G) `Player::isHurt`

## d1e32c6147

> (G) Player::isScoping

(G) `Player::isScoping`

## 4905ef4618

> (G) Player::canSleep

(G) `Player::canSleep`

## c2dfa847ab

> (G) Player::hasRespawnPosition

(G) `Player::hasRespawnPosition`

## 7e32e6167c

> (G) Player::getClientSubId

(G) `Player::getClientSubId`

## 5d635bebac

> (G) Player::canUseAbility; the ability index is passed through the player_action GET path, see PIER_PACT_CAN_USE_ABILITY

(G) `Player::canUseAbility`；能力编号要经 `player_action` 的读取路径传入，见 `PIER_PACT_CAN_USE_ABILITY`

## bab1fe832b

> (G) Player::getDirection (0=S,1=W,2=N,3=E)

(G) `Player::getDirection`（0=南，1=西，2=北，3=东）

## d43dafb7c7

> (G) Player::getChunkRadius

(G) `Player::getChunkRadius`

## 7ad3aa9148

> (G) getNetworkStatus().mPing (ms)

(G) `getNetworkStatus().mPing`（毫秒）

## 37712bdf9a

> (G) Player::getPlatform

(G) `Player::getPlatform`

## 90775d85bb

> (G) Player::getEnchantmentSeed

(G) `Player::getEnchantmentSeed`

## f4f470fd2d

> (G) Player::isUsingItem

(G) `Player::isUsingItem`

## a070dac9e7

> (G) Player::isBlocking

(G) `Player::isBlocking`

## df858047b2

> (G) Player::isGliding

(G) `Player::isGliding`

## 8b8d184735

> (G) Player::isSwimming

(G) `Player::isSwimming`

## d5f28d8863

> (G) Player::getPlayerPermissionLevel

(G) `Player::getPlayerPermissionLevel`

## ead0f892a2

> (G) Player::getScore

(G) `Player::getScore`

## 475eb6b6a8

> (G) Actor::getFallDistance

(G) `Actor::getFallDistance`

## a201077dc3

> (G) Actor::isDead

(G) `Actor::isDead`

## 72dab0c24a

> (G) Player::hasDiedBefore

(G) `Player::hasDiedBefore`

## ca66b4be22

> (G) Actor::getDimensionId

(G) `Actor::getDimensionId`

## 4b81fb80cb

> (G) Player::isPlayerInitialized; 1 for a simulated player

(G) `Player::isPlayerInitialized`；模拟玩家读到 1

## 958eae409b

> (G) Player::isSleeping

(G) `Player::isSleeping`

## 5f443d960b

> (G) Actor::isSimulatedPlayer

(G) `Actor::isSimulatedPlayer`

## 8331aca61b

> (G) Player::getItemUseDuration, in ticks

(G) `Player::getItemUseDuration`，单位为刻

## b6a9f5e885

> (G) Player::getXpEarnedAtCurrentLevel

(G) `Player::getXpEarnedAtCurrentLevel`

## 8a1cdd53ea

> (G) Actor::canFly

(G) `Actor::canFly`

## 51cceb0401

> Player::getRealName

取自 `Player::getRealName`

## f447b7a21d

> Player::getUuid().asString()

取自 `Player::getUuid().asString()`

## 598288b0bd

> Player::getXuid

取自 `Player::getXuid`

## d3699a9e8d

> Player::getIPAndPort

取自 `Player::getIPAndPort`

## c0e083072a

> Player::getLocaleCode

取自 `Player::getLocaleCode`

## 4671625dbd

> Actor::getNameTag (display name)

取自 `Actor::getNameTag`（显示名）

## 8d800c1cb5

> SNBT {x,y,z} or "" if none

SNBT `{x,y,z}`；没有时为 `""`

## ac7b8aaa7d

> dimension id as string

维度 id，以字符串表示

## 182768fa3e

> SNBT {ping,avg_ping,packet_loss,max_ping}

SNBT `{ping,avg_ping,packet_loss,max_ping}`

## 98a0ba3875

> Player::getPlatformOnlineId

取自 `Player::getPlatformOnlineId`

## 9e78ebc095

> Expected respawn location as SNBT {x,y,z,dim}. Players without a personal respawn position use the world spawn. See PIER_PPROP_HAS_RESPAWN_POSITION.

以 SNBT `{x,y,z,dim}` 返回预计重生位置。玩家未设置个人重生点时使用世界出生点，见 `PIER_PPROP_HAS_RESPAWN_POSITION`。

## 237ea6a114

> Player::getSelectedItem as item SNBT

`Player::getSelectedItem`，物品 SNBT

## a57e64b3fa

> ConnectionRequest::getDeviceModel; fails for a player with no connection request

`ConnectionRequest::getDeviceModel`；没有连接请求的玩家读取失败

## 8c9e518c80

> a=AbilitiesIndex, b=0/1 (bool slots) or float (FlySpeed etc.). Restores PlayerPermissionLevel to its pre-write value afterwards: the engine's LayeredAbilities::setAbility is the "switch to custom permissions" path and pushes the player to Custom, and that level ships to the client inside UpdateAbilitiesPacket together with the ability layer. To change the level, use PIER_PACT_SET_PERMISSION_LEVEL. Refused (false) until the player has finished joining (Player::isPlayerInitialized): an ability written while the client is still loading desynchronizes until the player rejoins. Simulated players are exempt.

`a` 为 `AbilitiesIndex`，`b` 为 0 或 1（布尔类的能力）或者浮点数（`FlySpeed` 等）。写完以后会把 `PlayerPermissionLevel` 恢复成写之前的值：引擎的 `LayeredAbilities::setAbility` 走的是「切换到自定义权限」那条路，会把玩家推到 Custom，而这个等级会和能力层一起放进 `UpdateAbilitiesPacket` 发给客户端。要改权限等级，用 `PIER_PACT_SET_PERMISSION_LEVEL`。玩家加入完成之前（`Player::isPlayerInitialized`）调用会被拒绝，返回 false：客户端还在加载时写入的能力会一直不同步，直到玩家重新进入。模拟玩家不受这个限制。

## 1b7850483b

> a=AbilitiesIndex → out "0"/"1" Player::canUseAbility

`a` 为 `AbilitiesIndex`，输出 `"0"` 或 `"1"`，调用 `Player::canUseAbility`

## 6bfa068ca2

> a=slot Player::setSelectedSlot

`a` 为槽位，调用 `Player::setSelectedSlot`

## f01b0f3863

> sarg=item SNBT ItemStack::fromTag + Player::addAndRefresh

`sarg` 为物品 SNBT，经 `ItemStack::fromTag` 和 `Player::addAndRefresh` 给出

## 9dcd22cb9c

> a,b,c=pos, sarg=dim id (any registered dim); native Player::setRespawnPosition

`a`、`b`、`c` 为坐标，`sarg` 为维度 id（任何已注册的维度都可以）；原生调用 `Player::setRespawnPosition`

## df906e92c4

> native SetTitlePacket(Clear)

原生发送 `SetTitlePacket(Clear)`

## a9b201667d

> sarg=text, a=slot(0 title,1 subtitle,2 actionbar); native SetTitlePacket, text sent verbatim

`sarg` 为文本，`a` 为位置（0 主标题，1 副标题，2 动作栏）；原生发送 `SetTitlePacket`，文本原样发送

## 056066bfc3

> a=xp Player::addExperience

`a` 为经验值，调用 `Player::addExperience`

## 2c5f5274c9

> a=levels Player::addLevels

`a` 为等级数，调用 `Player::addLevels`

## 8c7329f8af

> sarg=item name, a=ticks Player::startItemCooldown

`sarg` 为物品名，`a` 为刻数，调用 `Player::startItemCooldown`

## ab7f6de715

> a=vehicle ActorUniqueID (lower 64b) Player::startRiding

`a` 为坐骑的 `ActorUniqueID`（低 64 位），调用 `Player::startRiding`

## 91662e1972

> Player::stopRiding

调用 `Player::stopRiding`

## dc799386e8

> a=target ActorUniqueID (lower 64b) Player::attack

`a` 为目标的 `ActorUniqueID`（低 64 位），调用 `Player::attack`

## 4517e7085a

> sarg=item SNBT, a=random(0/1) Player::drop

`sarg` 为物品 SNBT，`a` 为是否随机抛出（0 或 1），调用 `Player::drop`

## 8b07f436f7

> a=target ActorUniqueID Player::interact

`a` 为目标的 `ActorUniqueID`，调用 `Player::interact`

## ae755d1bcf

> sarg=item SNBT, a=duration Player::startUsingItem

`sarg` 为物品 SNBT，`a` 为持续时间，调用 `Player::startUsingItem`

## 32e2b2c443

> Player::stopUsingItem

调用 `Player::stopUsingItem`

## 3611818b2e

> a=radius Player::setChunkRadius

`a` 为半径，调用 `Player::setChunkRadius`

## a0dc9dfa21

> a=seed Player::setEnchantmentSeed

`a` 为种子，调用 `Player::setEnchantmentSeed`

## eb0d5de91d

> a=boss ActorUniqueID Player::registerTrackedBoss

`a` 为 Boss 的 `ActorUniqueID`，调用 `Player::registerTrackedBoss`

## 8b9b8dab49

> a=boss ActorUniqueID Player::unRegisterTrackedBoss

`a` 为 Boss 的 `ActorUniqueID`，调用 `Player::unRegisterTrackedBoss`

## f02608b089

> sarg=piece id Player::playEmote

`sarg` 为表情的 id，调用 `Player::playEmote`

## bf73e5301a

> Player::resendAllChunks

调用 `Player::resendAllChunks`

## cca59793e5

> Player::openInventory

调用 `Player::openInventory`

## 6fb999acb7

> sarg="obj\ntitle\nline…" per-player sidebar

`sarg` 为 `"obj\ntitle\nline…"`，只对这名玩家显示的侧边栏

## 57484db635

> sarg=objective RemoveObjectivePacket

`sarg` 为计分项，发送 `RemoveObjectivePacket`

## 4207203a16

> a=PlayerPermissionLevel (0 Visitor, 1 Member, 2 Operator, 3 Custom). LayeredAbilities::setPlayerPermissions plus UpdateAbilitiesPacket. The read side is PIER_PPROP_PERMISSION_LEVEL. Refused until the player has finished joining, like PIER_PACT_SET_ABILITY.

`a` 为 `PlayerPermissionLevel`（0 Visitor，1 Member，2 Operator，3 Custom）。调用 `LayeredAbilities::setPlayerPermissions` 并发送 `UpdateAbilitiesPacket`。读取一侧是 `PIER_PPROP_PERMISSION_LEVEL`。和 `PIER_PACT_SET_ABILITY` 一样，玩家加入完成之前调用会被拒绝。

## d7fb37ceb0

> a: non-zero wakes forcefully. Player::stopSleepInBed; false when not asleep

a：非零时强制唤醒。`Player::stopSleepInBed`；没在睡觉时返回 false

## 55cc751db1

> a: amount, positive. Player::causeFoodExhaustion

a：数量，必须为正。`Player::causeFoodExhaustion`

## ecd1813b40

> sarg: item SNBT. Player::eat, the food value of that item

sarg：物品 SNBT。`Player::eat`，按这个物品的食物值进食

## 13a1dc62b2

> Sends the current ability layers and permissions to this player.

向此玩家同步当前的能力层和权限。

## 113d1c8577

> a, b: integral main inventory slots. Applies the native exchange on the server. Refresh the inventory to send the contents to its owner.

a 和 b 是主库存槽位的整数下标。在服务端执行原生交换。刷新库存后，其所有者会收到新内容。

## 5c11ef561e

> a, b: integral main inventory slots. On a client host, sends a normal inventory transaction for the local player, using these slots as read from the selected player. Returns false without a local player or for a different player.

a 和 b 是主库存槽位的整数下标。在客户端宿主上，读取选定玩家的两个槽位，为本地玩家发送普通库存事务。找不到本地玩家或选定了其他玩家时返回 false。

## 6435f2ec13

> (G) Actor::getPosition().x (feet: getFeetPos for players; POS_* uses getPosition)

(G) `Actor::getPosition().x`（玩家的脚下位置要用 `getFeetPos`；`POS_*` 用的是 `getPosition`）

## 0413a3e656

> (G)

(G)

## 996de39ff5

> (G) Actor::getRotation().x

(G) `Actor::getRotation().x`

## 7c8804f6ca

> (G) Actor::getRotation().y

(G) `Actor::getRotation().y`

## 0e82e6df83

> (G) Actor::getHealth; heal/hurt via actions

(G) `Actor::getHealth`；治疗和伤害用动作完成

## c71f87a071

> (G) Actor::getMaxHealth

(G) `Actor::getMaxHealth`

## b0c3904e3c

> (G) Actor::isAlive

(G) `Actor::isAlive`

## 5cff7de3f3

> (G) Actor::isOnGround

(G) `Actor::isOnGround`

## bc5b3601b7

> (G) Actor::isInWater

(G) `Actor::isInWater`

## c0b1e6b87f

> (G) Actor::isInLava

(G) `Actor::isInLava`

## 690a646c2d

> (G) Actor::isOnFire

(G) `Actor::isOnFire`

## 602a2776da

> (G) Actor::isInvisible

(G) `Actor::isInvisible`

## c4a5b0f733

> (G) Actor::isSneaking

(G) `Actor::isSneaking`

## fa806ebc18

> (G) Actor::isBaby

(G) `Actor::isBaby`

## a171f97aec

> (G) Actor::isRiding

(G) `Actor::isRiding`

## 4d95faffa7

> (G) Actor::isTame

(G) `Actor::isTame`

## ce34d14c87

> (G) Actor::getSpeedInMetersPerSecond

(G) `Actor::getSpeedInMetersPerSecond`

## e6113d2816

> (G) Actor::getViewVector().x

(G) `Actor::getViewVector().x`

## 616be379ff

> (G) Actor::getViewVector().y

(G) `Actor::getViewVector().y`

## 7fe195ccac

> (G) Actor::getViewVector().z

(G) `Actor::getViewVector().z`

## 22c560766b

> (G) Actor::getVelocity().x

(G) `Actor::getVelocity().x`

## 28cc205fae

> (G) Actor::getVelocity().y

(G) `Actor::getVelocity().y`

## 98594d0954

> (G) Actor::getVelocity().z

(G) `Actor::getVelocity().z`

## e538b25388

> (G) Actor::getHeadPos().x

(G) `Actor::getHeadPos().x`

## 418994743b

> (G) Actor::getHeadPos().y

(G) `Actor::getHeadPos().y`

## 22568fdad5

> (G) Actor::getHeadPos().z

(G) `Actor::getHeadPos().z`

## 3d799915ac

> (G) Actor::getFeetPos().x

(G) `Actor::getFeetPos().x`

## b623725478

> (G) Actor::getFeetPos().y

(G) `Actor::getFeetPos().y`

## 99b111a459

> (G) Actor::getFeetPos().z

(G) `Actor::getFeetPos().z`

## 5e5a908f98

> (G) Actor::isPersistent

(G) `Actor::isPersistent`

## 51810650d4

> (G) Actor::isLeashed

(G) `Actor::isLeashed`

## 9ca57c068f

> (G) Actor::isInvulnerable

(G) `Actor::isInvulnerable`

## 4ac19ceb97

> (G) Actor::getVariant

(G) `Actor::getVariant`

## 3b58872217

> (G) Actor::getMarkVariant

(G) `Actor::getMarkVariant`

## f4fdd04b13

> (G) Actor::getScaleFactor

(G) `Actor::getScaleFactor`

## 4dfe0cfc46

> (G) Actor::getBrightness

(G) `Actor::getBrightness`

## 990dcc47ae

> (G) Actor::getRadius

(G) `Actor::getRadius`

## 84ae2a5e92

> (G) Actor::hasTotemEquipped

(G) `Actor::hasTotemEquipped`

## 659dab255e

> (G) Actor::isInRain

(G) `Actor::isInRain`

## cb9b96ab24

> (G) Actor::isInSnow

(G) `Actor::isInSnow`

## 7c4ff3804d

> (G) Actor::isInThunderstorm

(G) `Actor::isInThunderstorm`

## fe2861e156

> (G) Actor::isFrozen

(G) `Actor::isFrozen`

## 5cd0cda354

> (G) Actor::isInLove

(G) `Actor::isInLove`，返回实体是否处于繁殖状态。

## 14edd68f1a

> (G) Actor::getDeathTime

(G) `Actor::getDeathTime`

## 6fd08847b3

> (G) Actor::hasPassenger

(G) `Actor::hasPassenger`

## da6b8461a2

> Actor::isSprinting

`Actor::isSprinting`

## 67cfa137bd

> Actor::isSwimming

`Actor::isSwimming`

## ce23483d0a

> Actor::isSleeping

`Actor::isSleeping`

## f88e60a8de

> Actor::isSitting

`Actor::isSitting`

## f42d67a7a1

> Actor::isAngry

`Actor::isAngry`

## 4e3276bb9d

> Actor::getStrength

`Actor::getStrength`

## 4da86a66bb

> Actor::isPlayer

`Actor::isPlayer`

## 169d46dc1c

> Actor::isSimulatedPlayer

`Actor::isSimulatedPlayer`

## b46536f6c9

> Actor::getEntityTypeId, the bits of an entity entry of registry_list

`Actor::getEntityTypeId`，含义与 registry_list 实体条目中的类型位相同

## 9b8515284a

> Actor::canFly

`Actor::canFly`

## 652325203a

> Surface classification recorded by the spawner.

刷怪器记录的地表分类。

## 86e2171377

> Actor::getTypeName

取自 `Actor::getTypeName`

## c33ad607ea

> Actor::getNameTag

取自 `Actor::getNameTag`

## 50f6cd519b

> Only actors with synchronized Score data.

适用于具有同步 `Score` 字段的实体。

## c31d00855f

> Actor::getFilteredNameTag

取自 `Actor::getFilteredNameTag`

## de7c067759

> Actor::getTags as a JSON array of strings

`Actor::getTags`，字符串组成的 JSON 数组

## 874dffa9bc

> Actor::getOwnerId as a decimal actor id, -1 when it has none

`Actor::getOwnerId`，十进制的实体 id，没有主人时为 -1

## d0e5337fb7

> Actor::kill

调用 `Actor::kill`

## 6799e7fe89

> Actor::despawn

调用 `Actor::despawn`

## 6bc5fd4ef7

> a=amount Actor::heal

`a` 为治疗量，调用 `Actor::heal`

## bd3c5135ac

> a=seconds Actor::setOnFire

`a` 为秒数，调用 `Actor::setOnFire`

## 8be5696aba

> a,b,c=pos, sarg=dim ("0".."2") Actor::teleport

`a`、`b`、`c` 为坐标，`sarg` 为维度（`"0"` 到 `"2"`），调用 `Actor::teleport`

## 31a7c22e47

> sarg=name Actor::setNameTag

`sarg` 为名字，调用 `Actor::setNameTag`

## 0eac5d7ab7

> sarg=tag → out "0"/"1" Actor::addTag

`sarg` 为标签，输出 `"0"` 或 `"1"`，调用 `Actor::addTag`

## ff84723399

> sarg=tag → out "0"/"1" Actor::removeTag

`sarg` 为标签，输出 `"0"` 或 `"1"`，调用 `Actor::removeTag`

## dabf2173fd

> sarg=tag → out "0"/"1" Actor::hasTag

`sarg` 为标签，输出 `"0"` 或 `"1"`，调用 `Actor::hasTag`

## 141a0e8d05

> sarg=effect name, a=ticks, b=amplifier, c=visible(0/1) MobEffect::getByName + Actor::addEffect

`sarg` 为效果名，`a` 为刻数，`b` 为效果等级，`c` 为是否显示粒子（0 或 1），经 `MobEffect::getByName` 和 `Actor::addEffect` 完成

## 08bb4765c7

> sarg=effect name Actor::removeEffect(id)

`sarg` 为效果名，调用 `Actor::removeEffect(id)`

## 7943b90b3c

> Actor::removeAllEffects

调用 `Actor::removeAllEffects`

## c6b960afc3

> a=damage (generic damage source) Actor::hurt

`a` 为伤害值（通用伤害来源），调用 `Actor::hurt`

## 818af586a2

> sarg=attribute name ("minecraft:health"…) → out value

`sarg` 为属性名（`"minecraft:health"` 等），输出属性值

## 9fa6f51a72

> a=variant Actor::setVariant

`a` 为变种值，调用 `Actor::setVariant`

## c1caa72d1c

> a=variant Actor::setMarkVariant

`a` 为变种值，调用 `Actor::setMarkVariant`

## 35e46b3af0

> Actor::setPersistent

调用 `Actor::setPersistent`

## 726bc2a0b8

> a=holder ActorUniqueID Actor::setLeashHolder

`a` 为牵引者的 `ActorUniqueID`，调用 `Actor::setLeashHolder`

## 8b86736a41

> a=0/1 Actor::setInvisible

`a` 为 0 或 1，调用 `Actor::setInvisible`

## ea39f5a846

> a=0/1 Actor::setSneaking

`a` 为 0 或 1，调用 `Actor::setSneaking`

## 80eb29fa8c

> a=0/1 Actor::setNameTagVisible

`a` 为 0 或 1，调用 `Actor::setNameTagVisible`

## 403e4f7285

> a=target ActorUniqueID Actor::setTarget

`a` 为目标的 `ActorUniqueID`，调用 `Actor::setTarget`

## 89dcb51f3e

> a=owner ActorUniqueID Actor::setOwner

`a` 为主人的 `ActorUniqueID`，调用 `Actor::setOwner`

## f3fe535096

> a=damage Actor::burn

`a` 为伤害值，调用 `Actor::burn`

## af3eae60f2

> Actor::extinguishFire

调用 `Actor::extinguishFire`

## 232af31d8c

> a,b,c=vel Actor::setVelocity

`a`、`b`、`c` 为速度，调用 `Actor::setVelocity`

## 1e1ec74323

> a,b,c=impulse Actor::applyImpulse

`a`、`b`、`c` 为冲量，调用 `Actor::applyImpulse`

## dff31bf61f

> sarg=text; fails if the actor has no Score field

`sarg` 是计分文本。实体没有 `Score` 字段时返回失败。

## 70a6d8939a

> a=skin id Actor::setSkinID

`a` 为皮肤 id，调用 `Actor::setSkinID`

## c338856148

> a=strength Actor::setStrength

`a` 为强度，调用 `Actor::setStrength`

## 320b0bbfcc

> Actor::removeAllPassengers

调用 `Actor::removeAllPassengers`

## 91a842ba3d

> sarg=event name Actor::executeEvent

`sarg` 为事件名，调用 `Actor::executeEvent`

## 134fe1be74

> a=pitch b=yaw Actor::setRotationWrapped

`a` 为俯仰角，`b` 为偏航角，调用 `Actor::setRotationWrapped`

## 1b7dd272e4

> a: non-zero sits. Actor::setSitting

a：非零时坐下。`Actor::setSitting`

## 6a84adcca5

> sarg: the vehicle actor id in decimal, a: non-zero forces. Actor::startRiding

sarg：载具的十进制实体 id，a：非零时强制。`Actor::startRiding`

## 004fccb087

> sarg: attribute name, a: value. BaseAttributeMap::setCurrentValue

sarg：属性名，a：值。`BaseAttributeMap::setCurrentValue`

## 88ee6a78a9

> sarg: attribute name, a: maximum. BaseAttributeMap::setMaxValue

sarg：属性名，a：最大值。`BaseAttributeMap::setMaxValue`

## 3ed6fefa76

> sarg: attribute name, a: default. BaseAttributeMap::setDefaultValue

sarg：属性名，a：默认值。`BaseAttributeMap::setDefaultValue`

## 1f5073e503

> out: a JSON array of the attribute names this actor has, of the ones the attribute verbs know

out：这个实体拥有的属性名组成的 JSON 数组，限于属性动作认识的那些

## 4e2fb1a6bf

> sarg: attribute name; out: JSON {current, min, max, default}

sarg：属性名；out：JSON {current, min, max, default}

## 8f1aea6cbe

> Block::isAir

取自 `Block::isAir`

## b8c45f0dec

> Block::getData (legacy data value)

取自 `Block::getData`（旧版的数据值）

## 5c476745e3

> Block::getBlockItemId

取自 `Block::getBlockItemId`

## 15b8c1ebe0

> Block::isCraftingBlock

取自 `Block::isCraftingBlock`

## 81a566051d

> Block::isInteractiveBlock

取自 `Block::isInteractiveBlock`

## 0e434b7526

> BlockSource::getBlockEntity(pos) != null

`BlockSource::getBlockEntity(pos) != null`

## dcd454c4ca

> Block::getLight

取自 `Block::getLight`

## 2e23d5c14a

> Block::getLightEmission

取自 `Block::getLightEmission`

## 6e723ab7af

> Block::getDestroySpeed

取自 `Block::getDestroySpeed`

## 7155607ecf

> Block::getExplosionResistance

取自 `Block::getExplosionResistance`

## 8f8b59c8d2

> Block::getFriction

取自 `Block::getFriction`

## 3da6f55452

> Block::isContainerBlock

取自 `Block::isContainerBlock`

## 93700a9b84

> BlockProperty::Door

读取 `BlockProperty::Door` 方块属性。

## 69c5f48722

> Block::isFenceBlock

取自 `Block::isFenceBlock`

## ea876f642d

> Block::isRailBlock

取自 `Block::isRailBlock`

## 8718c1902c

> Block::isSlabBlock

取自 `Block::isSlabBlock`

## ac21cad374

> BlockProperty::Stair

读取 `BlockProperty::Stair` 方块属性。

## ea62c5f0ce

> Block::isWallBlock

取自 `Block::isWallBlock`

## 990a3fbfe2

> Block::isCropBlock

取自 `Block::isCropBlock`

## 35187fd9ea

> Block::isUnbreakable

取自 `Block::isUnbreakable`

## fa0f57528d

> Block::getDirectSignal

取自 `Block::getDirectSignal`

## 86f6b341f4

> Block::getComparatorSignal

取自 `Block::getComparatorSignal`

## 83a12d259c

> Block::isSignalSource

取自 `Block::isSignalSource`

## 071553658c

> Block::getVariant

取自 `Block::getVariant`

## ea16e84208

> Block::getBurnOdds

取自 `Block::getBurnOdds`

## e9cabae08f

> Block::getFlameOdds

取自 `Block::getFlameOdds`

## 3be0170272

> Block::getBounciness

取自 `Block::getBounciness`

## 348f187502

> Block::isSolid

取自 `Block::isSolid`

## d6155e90ee

> Block::requiresCorrectToolForDrops

取自 `Block::requiresCorrectToolForDrops`

## 851ed48d0b

> BlockType::isThinFenceBlock

`BlockType::isThinFenceBlock`

## 76223eef5d

> BlockType::isLeverBlock

`BlockType::isLeverBlock`

## 3caa44dc40

> BlockType::isStemBlock

`BlockType::isStemBlock`

## 231828fc28

> BlockType::canInstatick

`BlockType::canInstatick`

## f55e5c23fc

> BlockType::getMapColor as 0xRRGGBB

`BlockType::getMapColor`，0xRRGGBB 形式

## 1d50fe5c86

> Top face supplies any block support.

顶面能否满足任意类型的方块支撑要求。

## acf5103b35

> Unsigned network ID of the current block permutation.

当前方块状态组合的无符号网络 ID。

## abf32dacaf

> Cell brightness with the current sky darkening applied.

计入当前天空变暗效果后的方块位置亮度。

## f00552c885

> Whether the block provides comparator output.

该方块是否向比较器提供输出。

## 2e722f1422

> Block::getTypeName

取自 `Block::getTypeName`

## 410b999ce8

> Block::mSerializationId → SNBT {name,states,version}

取自 `Block::mSerializationId`，以 SNBT `{name,states,version}` 给出

## 673b5085d3

> Block::getDescriptionId

取自 `Block::getDescriptionId`

## 0ce026fd0f

> Block::toDebugString

取自 `Block::toDebugString`

## 6cd5716125

> Block::mTags → SNBT string list ["a","b"]

取自 `Block::mTags`，以 SNBT 字符串列表 `["a","b"]` 给出

## c28dee47a3

> SNBT {state_name:value,…} all block states

SNBT `{state_name:value,…}`，全部方块状态

## b1accbf99f

> SNBT [{min:[x,y,z],max:[x,y,z]},…]

SNBT `[{min:[x,y,z],max:[x,y,z]},…]`

## 6167051505

> SNBT [{min,max}] render outline

SNBT `[{min,max}]`，渲染用的轮廓

## 517f58f5f7

> Block::getDisplayName

取自 `Block::getDisplayName`

## 0c244dbf80

> sarg=tag → out "0"/"1" Block::hasTag

`sarg` 为标签，输出 `"0"` 或 `"1"`，调用 `Block::hasTag`

## 7afafb112c

> sarg=state name → out value string Block::getState

`sarg` 为状态名，输出状态值的字符串，调用 `Block::getState`

## 0196cf2b8c

> sarg=item SNBT → pop resource at pos Block::popResource

`sarg` 为物品 SNBT，在这个位置掉落该物品，调用 `Block::popResource`

## ecdae64b9f

> Item SNBT. sarg="without_data" omits block actor data.

物品的 SNBT。sarg 设为 without_data 可省略方块实体数据。

## 2801d0cd95

> ItemStackBase::mCount

取自 `ItemStackBase::mCount`

## ae85cc79b9

> ItemStackBase::getMaxStackSize

取自 `ItemStackBase::getMaxStackSize`

## 1fb3fadb19

> ItemStackBase::getAuxValue

取自 `ItemStackBase::getAuxValue`

## 4fdb6f5949

> ItemStackBase::getId

取自 `ItemStackBase::getId`

## 7a8b8047b2

> ItemStackBase::getDamageValue

取自 `ItemStackBase::getDamageValue`

## 8a3dc8400d

> ItemStackBase::isNull

取自 `ItemStackBase::isNull`

## 04851e1969

> ItemStackBase::isBlock

取自 `ItemStackBase::isBlock`

## 1a9e410828

> ItemStackBase::isEnchanted

取自 `ItemStackBase::isEnchanted`

## 260f284392

> ItemStackBase::isArmorItem

取自 `ItemStackBase::isArmorItem`

## ac9d8ad3b9

> ItemStackBase::isDamageableItem

取自 `ItemStackBase::isDamageableItem`

## b01d23452c

> ItemStackBase::isDamaged

取自 `ItemStackBase::isDamaged`

## d32cbc4561

> ItemStackBase::getMaxDamage

取自 `ItemStackBase::getMaxDamage`

## 4ed1f0e6df

> ItemStackBase::isUnbreakable

取自 `ItemStackBase::isUnbreakable`

## eff205c884

> ItemStackBase::hasDurability

取自 `ItemStackBase::hasDurability`

## 604e3fbfad

> ItemStackBase::isPotionItem

取自 `ItemStackBase::isPotionItem`

## 773606afc9

> ItemStackBase::isThrowable

取自 `ItemStackBase::isThrowable`

## 06ef1840d7

> ItemStackBase::isFireResistant

取自 `ItemStackBase::isFireResistant`

## 4674d985df

> ItemStackBase::getAttackDamage

取自 `ItemStackBase::getAttackDamage`

## b803756eb4

> ItemStackBase::getBaseRepairCost

取自 `ItemStackBase::getBaseRepairCost`

## 7b98dfb484

> ItemStackBase::getEnchantValue

取自 `ItemStackBase::getEnchantValue`

## c862596e1b

> ItemStackBase::isStackable

取自 `ItemStackBase::isStackable`

## 672e5cfa9f

> ItemStackBase::isMusicDiscItem

取自 `ItemStackBase::isMusicDiscItem`

## 1991c5749a

> ItemStackBase::isOffhandItem

取自 `ItemStackBase::isOffhandItem`

## 7866e9a673

> ItemStackBase::getMaxUseDuration

取自 `ItemStackBase::getMaxUseDuration`

## 3fa86f4c38

> ItemStackBase::isGlint

取自 `ItemStackBase::isGlint`

## 66df19d29f

> ItemStackBase::isBundle

取自 `ItemStackBase::isBundle`

## 07ae4c9f0e

> ItemStackBase::hasUserData

取自 `ItemStackBase::hasUserData`

## 03c75e4f3c

> ItemStackBase::hasCustomHoverName

取自 `ItemStackBase::hasCustomHoverName`

## a2b98f7493

> Item::isFood

`Item::isFood`

## c60b4dad3d

> Item::isDyeable

`Item::isDyeable`

## 2e331e5097

> Item::isHandEquipped

`Item::isHandEquipped`

## f6e415b3ae

> Item::isLiquidClipItem

`Item::isLiquidClipItem`

## 64c0e222be

> Item::isStackedByData

`Item::isStackedByData`

## 9da58547c2

> Item::getCooldownDuration, in ticks

`Item::getCooldownDuration`，单位为刻

## b4a6b61b89

> Item::isComponentBased

`Item::isComponentBased`

## d4750f6fea

> Item::isHumanoidArmor

`Item::isHumanoidArmor`

## d50beb9ac3

> Item::getArmorValue

`Item::getArmorValue`

## b0fe9d660c

> Item::canBeDepleted

`Item::canBeDepleted`

## 4fd3f3b5b1

> Item::isUseable

`Item::isUseable`

## 2699e86a7d

> Item::canDestroyInCreative

`Item::canDestroyInCreative`

## 8111fefeb7

> Item::showsDurabilityInCreative

`Item::showsDurabilityInCreative`

## 524f9e6b85

> ItemStackBase::getTypeName ("minecraft:apple")

取自 `ItemStackBase::getTypeName`（形如 `"minecraft:apple"`）

## 22569745e2

> ItemStackBase::getName (display)

取自 `ItemStackBase::getName`（显示名）

## f3717d0647

> ItemStackBase::getCustomName

取自 `ItemStackBase::getCustomName`

## 94f065ba53

> ItemStackBase::getRawNameId

取自 `ItemStackBase::getRawNameId`

## 73e03852a1

> SNBT list ["l1","l2"] ItemStackBase::getCustomLore

SNBT 列表 `["l1","l2"]`，取自 `ItemStackBase::getCustomLore`

## 0e9ae0d695

> SNBT list ["minecraft:stone",…]

SNBT 列表 `["minecraft:stone",…]`

## 1e87262139

> SNBT list

SNBT 列表

## 70def02daa

> full NBT user data as SNBT

完整的 NBT 用户数据，以 SNBT 表示

## 61d2b87c14

> ItemStackBase::getHoverName

取自 `ItemStackBase::getHoverName`

## 8e048829a2

> ItemStackBase::getEffectName

取自 `ItemStackBase::getEffectName`

## ed7911487b

> SNBT {r,g,b} ItemStackBase::getColor

SNBT `{r,g,b}`，取自 `ItemStackBase::getColor`

## 948f34fe93

> Actor::getFeetPos of the local player

本地玩家的 Actor::getFeetPos

## 0f04576cd3

> feet height, the same point get_player_position reports

脚下的高度，与 get_player_position 报告的是同一个点

## 46619cce5c

> Actor::getRotation, degrees; negative looks up

Actor::getRotation，单位为度；为负表示向上看

## 370a2d61a2

> Actor::getRotation, degrees

Actor::getRotation，单位为度

## 89245bda64

> Actor::getDimensionId of the local player

本地玩家的 Actor::getDimensionId

## 70edb954d4

> IClientInstance::getGuiScale

IClientInstance::getGuiScale

## 403c4c2d70

> IClientInstance::getServerPingTime

IClientInstance::getServerPingTime

## dcb4d2adce

> IClientInstance::isShowingMenu, 1 or 0

IClientInstance::isShowingMenu，1 或 0

## a03a4cf2ce

> IClientInstance::isShowingPauseScreen

IClientInstance::isShowingPauseScreen

## 9cf6c9fed8

> IClientInstance::isPlaying

IClientInstance::isPlaying

## 312b29181a

> IClientInstance::isInRealm

IClientInstance::isInRealm

## 751167b4cb

> IClientInstance::isInGameInputEnabled

IClientInstance::isInGameInputEnabled

## cc622ae65f

> Actor::getHealth of the local player

本地玩家的 `Actor::getHealth`

## 563806efb9

> Actor::getMaxHealth of the local player

本地玩家的 `Actor::getMaxHealth`

## de6376effd

> Actor::isOnGround of the local player

本地玩家的 `Actor::isOnGround`

## 53a0c4f91a

> Actor::isInWater of the local player

本地玩家的 `Actor::isInWater`

## 825c101b76

> Actor::isSneaking of the local player

本地玩家的 `Actor::isSneaking`

## 746ae10c4b

> Actor::isSprinting of the local player

本地玩家的 `Actor::isSprinting`

## 647a998180

> Actor::isSwimming of the local player

本地玩家的 `Actor::isSwimming`

## 72e8f8fe55

> Actor::isOnFire of the local player

本地玩家的 `Actor::isOnFire`

## 8ec6c81d4e

> Player::isFlying of the local player

本地玩家的 `Player::isFlying`

## 1ee55f58b0

> Player::getPlayerGameType of the local player

本地玩家的 `Player::getPlayerGameType`

## 885696a85c

> Player::getSelectedItemSlot of the local player

本地玩家的 `Player::getSelectedItemSlot`

## 9cf82afbcd

> Actor::getPosDelta of the local player, blocks per tick

本地玩家的 `Actor::getPosDelta`，单位为方块每刻

## 0509690b00

> Actor::getPosDelta, the vertical part

`Actor::getPosDelta` 的竖直分量

## b21cf8ae3a

> Actor::getPosDelta, the z part

`Actor::getPosDelta` 的 z 分量

## 063d628755

> Player::getXpNeededForNextLevel of the local player

本地玩家的 `Player::getXpNeededForNextLevel`

## d7d5fb2362

> IClientInstance::isLeavingGame

`IClientInstance::isLeavingGame`

## 8eaf693f91

> IClientInstance::isExitingLevel

`IClientInstance::isExitingLevel`

## 387ed61547

> IClientInstance::isInBedScreen

`IClientInstance::isInBedScreen`

## 70c83c19dc

> IClientInstance::isInDeathScreen

`IClientInstance::isInDeathScreen`

## da51ed1566

> IClientInstance::isShowingLoadingScreen

`IClientInstance::isShowingLoadingScreen`

## 6b66e93a7a

> IClientInstance::isShowingProgressScreen

`IClientInstance::isShowingProgressScreen`

## e642afdf83

> IClientInstance::isShowingWorldProgressScreen

`IClientInstance::isShowingWorldProgressScreen`

## 676c643498

> IClientInstance::isShowingDeathScreen

`IClientInstance::isShowingDeathScreen`

## 332c73c4ed

> IClientInstance::isShowingServerForm

`IClientInstance::isShowingServerForm`

## 015ac85cd8

> IClientInstance::isInWorldAndNotShowingAnyMenuScreens

`IClientInstance::isInWorldAndNotShowingAnyMenuScreens`

## b90117f378

> IClientInstance::isWorldActive

`IClientInstance::isWorldActive`

## 615b04fdc4

> IClientInstance::hasLevel

`IClientInstance::hasLevel`

## e08ae2021a

> IClientInstance::isPreGame

`IClientInstance::isPreGame`

## a1721027c5

> IClientInstance::isInMultiplayerGame

`IClientInstance::isInMultiplayerGame`

## fe6706d059

> IClientInstance::isMultiPlayerClient

`IClientInstance::isMultiPlayerClient`

## c356d1ffe9

> IClientInstance::isPrimaryLevelMultiplayer

`IClientInstance::isPrimaryLevelMultiplayer`

## 27839a7d64

> IClientInstance::isPrimaryLevelCrossPlatformMultiplayer

`IClientInstance::isPrimaryLevelCrossPlatformMultiplayer`

## 6c5e1163fc

> IClientInstance::isKeyboardEnabled

`IClientInstance::isKeyboardEnabled`

## 7c78264700

> IClientInstance::useController

`IClientInstance::useController`

## 30a5726d96

> IClientInstance::useTouchscreen

`IClientInstance::useTouchscreen`

## 7292970e68

> IClientInstance::getMouseGrabbed

`IClientInstance::getMouseGrabbed`

## a40e99f76e

> IClientInstance::currentInputModeIsMouseAndKeyboard

`IClientInstance::currentInputModeIsMouseAndKeyboard`

## e1107a1a91

> IClientInstance::hasConnectedController

`IClientInstance::hasConnectedController`

## b43818e3f3

> IClientInstance::getControllerId

`IClientInstance::getControllerId`

## b8a265040d

> IClientInstance::isTouchGameplayAllowed

`IClientInstance::isTouchGameplayAllowed`

## 0bac2acbb7

> IClientInstance::isSplitScreenActive

`IClientInstance::isSplitScreenActive`

## 7b9f8d0d03

> IClientInstance::getSplitScreenCount

`IClientInstance::getSplitScreenCount`

## b5e6f2c1c0

> IClientInstance::getGuiScaleOffset

`IClientInstance::getGuiScaleOffset`

## 1c0c6acd75

> IClientInstance::isEduMode

`IClientInstance::isEduMode`

## 6076815ef5

> IClientInstance::isPlayerInEditor

`IClientInstance::isPlayerInEditor`

## dd620239fe

> IClientInstance::isReadyToRender

`IClientInstance::isReadyToRender`

## c1ded4b14c

> IClientInstance::isFullVanillaPackOnStack

`IClientInstance::isFullVanillaPackOnStack`

## 7a14598c38

> IClientInstance::getServerConnectionTime

`IClientInstance::getServerConnectionTime`

## fb5a836d07

> IClientInstance::getRemoteServerTimeMs

`IClientInstance::getRemoteServerTimeMs`

## db569fe7f2

> IClientInstance::getRemoteServerNetworkTimeMs

`IClientInstance::getRemoteServerNetworkTimeMs`

## 6962e8c34d

> IClientInstance::getFrameAlpha, how far the frame is between two ticks

`IClientInstance::getFrameAlpha`，当前帧处在两刻之间的位置

## 4ca7933dd2

> IClientInstance::getGameUpdateDurationInSeconds

`IClientInstance::getGameUpdateDurationInSeconds`

## eda9106dd0

> IClientInstance::isPrimaryClient

`IClientInstance::isPrimaryClient`

## 6e48f16856

> IClientInstance::getUserId

`IClientInstance::getUserId`

## 6231149cc6

> IClientInstance::isGamePlayTipsEnabled

`IClientInstance::isGamePlayTipsEnabled`

## bfa2a84656

> IClientInstance::hasCommands

`IClientInstance::hasCommands`

## b5a181302a

> IClientInstance::getScreenName, as client_get_screen_name

IClientInstance::getScreenName，与 client_get_screen_name 相同

## 5f0bb9195e

> IClientInstance::getTopScreenName

IClientInstance::getTopScreenName

## 9c081818dd

> IClientInstance::getPlatformId

`IClientInstance::getPlatformId`

## 5d784b3632

> IClientInstance::getPlatformOnlineId

`IClientInstance::getPlatformOnlineId`

## db8cb0cff1

> Player::getXuid of the local player; fails outside a world

本地玩家的 `Player::getXuid`；不在世界里时失败

## e9922a679c

> Player::getUuid of the local player in its canonical form

本地玩家的 `Player::getUuid`，规范字符串形式

## e4a970fe7f

> Actor::getNameTag of the local player

本地玩家的 `Actor::getNameTag`

## 0c1cdcd9db

> AppPlatform::getClipboardText, the system clipboard

`AppPlatform::getClipboardText`，系统剪贴板

## f029888805

> sarg: text. GuiData::displayClientMessage

sarg：文本。GuiData::displayClientMessage

## ce0e500882

> sarg: text. GuiData::setTitle is not exported by the client target.

sarg 为文本。当前客户端目标未导出 GuiData::setTitle，因此该动作返回 false。

## c01cb76c72

> sarg: text. GuiData::setSubtitle is not exported by the client target.

sarg 为文本。当前客户端目标未导出 GuiData::setSubtitle，因此该动作返回 false。

## 0bde63d220

> sarg: text. GuiData::setActionBarMessage

sarg：文本。GuiData::setActionBarMessage

## e8442fbe42

> sarg: text. GuiData::showTipMessage is not exported by the client target.

sarg 为文本。当前客户端目标未导出 GuiData::showTipMessage，因此该动作返回 false。

## 884340bffa

> sarg: sound name, a: volume, b: pitch. IClientInstance::playUI

sarg：音效名，a：音量，b：音调。IClientInstance::playUI

## 543ffc9f54

> IClientInstance::grabMouse

IClientInstance::grabMouse

## 2188d077cd

> IClientInstance::releaseMouse

IClientInstance::releaseMouse

## 9c33efd527

> a: non-zero disables game input. IClientInstance::setDisableInput

a：非零时禁用游戏输入。IClientInstance::setDisableInput

## dff6f73464

> IClientInstance::requestLeaveGame(true, false): leaves the world for the menus, asynchronously

IClientInstance::requestLeaveGame(true, false)：离开世界回到菜单，异步完成

## e465aec1b2

> sarg: message, optionally followed by subtitle after a newline. GuiData::showPopupNotice is not exported by the client target.

sarg 为消息，可在换行后附加副标题。当前客户端目标未导出 GuiData::showPopupNotice，因此该动作返回 false。

## 89a5b914e2

> sarg: text. GuiData::displayDevConsoleMessage is not exported by the client target.

sarg 为文本。当前客户端目标未导出 GuiData::displayDevConsoleMessage，因此该动作返回 false。

## a84fd30eda

> a: non-zero suspends input. IClientInstance::setSuspendInput

a：非零时暂停输入。`IClientInstance::setSuspendInput`

## 819e4f9978

> a: non-zero suspends movement input. IClientInstance::setSuspendDirectionalInput

a：非零时暂停移动输入。`IClientInstance::setSuspendDirectionalInput`

## 868c2e53cf

> a: non-zero enables. IClientInstance::setInGameInputEnabled

a：非零时启用。`IClientInstance::setInGameInputEnabled`

## 23d8f34587

> a: non-zero when the mouse was lost. IClientInstance::refocusMouse

a：鼠标丢失时为非零。`IClientInstance::refocusMouse`

## d2055d40e1

> IClientInstance::muteAudio

`IClientInstance::muteAudio`

## 9960d2d925

> IClientInstance::unMuteAudio

`IClientInstance::unMuteAudio`

## 5806e70574

> IClientInstance::fadeOutMusic

`IClientInstance::fadeOutMusic`

## c807f227aa

> a: the offset. IClientInstance::setGuiScaleOffset

a：偏移量。`IClientInstance::setGuiScaleOffset`

## f8739d40c4

> IClientInstance::resetPlayerMovement

`IClientInstance::resetPlayerMovement`

## b723aaf07a

> IClientInstance::tryPushLeaveGameScreen

`IClientInstance::tryPushLeaveGameScreen`

## 414873609f

> IClientInstance::openContentLogHistory

`IClientInstance::openContentLogHistory`

## f7cbce14d3

> sarg: text, empty allowed. AppPlatform::setClipboard

sarg：文本，可以为空。`AppPlatform::setClipboard`

## c52a859c42

> sarg: the topic, empty allowed. IClientInstance::navigateToHowToPlayScreen

sarg：主题，可以为空。`IClientInstance::navigateToHowToPlayScreen`

## b5838fcf85

> sarg: command requested by the local player.

sarg：本地玩家请求执行的命令。

## 86b16f4019

> Log a message through the mod's own LeviLamina logger.
> level: -1=Off, 0=Fatal, 1=Error, 2=Warn, 3=Info, 4=Debug, 5=Trace
> (mirrors ll::io::LogLevel). Thread-safe.

通过模组自己的 LeviLamina 日志器写一条日志。`level`：-1=Off，0=Fatal，1=Error，2=Warn，3=Info，4=Debug，5=Trace（对应 `ll::io::LogLevel`）。线程安全。

## 1de24a7072

> Current gaming status: 0=Default, 1=Starting, 2=Running, 3=Stopping
> (mirrors ll::GamingStatus). Thread-safe.

当前的运行状态：0=Default，1=Starting，2=Running，3=Stopping（对应 `ll::GamingStatus`）。线程安全。

## a3af02ef9d

> Drop a task scheduled by this mod if it has not run yet. Returns true
> if a pending task was actually dropped. Safe to call from any thread
> and from inside another task. Cancelling leaks `user` for the same
> reason as above, so prefer letting short tasks run.

这个模组排的某个任务如果还没运行，就把它丢掉。真的丢掉了一个待执行的任务时返回 true。可以从任何线程调用，也可以在另一个任务里调用。取消同样会泄漏 `user`，原因和上面一样，所以短任务最好让它跑完。

## fd067b65d1

> Number of tasks this mod still has pending. Intended for a mod to
> assert it has drained its own work in on_disable / on_unload, which is
> a precondition for being marked "reload_safe" in its manifest.

这个模组还有多少个待执行的任务。供模组在 `on_disable` / `on_unload` 里确认自己的工作已经清空，这是在清单里标记 `"reload_safe"` 的前提。

## 7bc41b5832

> Remove a listener previously returned by subscribe_event. Server thread only.

移除之前由 `subscribe_event` 返回的监听器。只能在服务器线程调用。

## df875e344a

> Enumerate all currently registered event ids. Server thread only.

列出当前已注册的所有事件 id。只能在服务器线程调用。

## 54ef17a294

> values_snbt = {values:[["name",1L],…]}  → tryRegisterRuntimeEnum.

`values_snbt` 形如 `{values:[["name",1L],…]}`，交给 `tryRegisterRuntimeEnum`。

## 87be740417

> values_snbt = {values:["a","b"]}         → tryRegisterSoftEnum.

`values_snbt` 形如 `{values:["a","b"]}`，交给 `tryRegisterSoftEnum`。

## d23e53f319

> op: 0=set 1=add 2=remove.

`op`：0=设置，1=添加，2=移除。

## 3ae5e56124

> Current server tick (the tickID from Level::getCurrentTick()).
> Returns 0 when the level is not ready. Server thread only.

当前的服务器刻（`Level::getCurrentTick()` 里的 tickID）。世界还没就绪时返回 0。只能在服务器线程调用。

## 53a15efb73

> Wall-clock period of the last frame in seconds (mTickDeltaTime; 0.05 at 20
> TPS). It includes the sleep the server inserts to hold 20 Hz, so it is not
> the time spent computing a tick and its reciprocal is not a tick rate: it
> is one noisy sample of the frame rate. For TPS and MSPT use get_tps and
> get_mspt. Returns -1.0 if unavailable. Server thread only.

上一帧实际经过的时间，单位秒（`mTickDeltaTime`；20 TPS 时是 0.05）。它包含服务器为维持 20 Hz 插入的休眠，所以它和计算一刻所花的时间是两回事，它的倒数也不能当刻率用：它只是帧率的一个带噪声的样本。要 TPS 和 MSPT，请用 `get_tps` 和 `get_mspt`。取不到时返回 -1.0。只能在服务器线程调用。

## 4f4dce85f1

> Number of currently connected players
> (Level::getActivePlayerCount()). Server thread only.

当前连接的玩家数（`Level::getActivePlayerCount()`）。只能在服务器线程调用。

## 9d27574ed7

> Whether the simulation is currently paused
> (Level::getSimPaused()). Server thread only.

模拟当前是否暂停（`Level::getSimPaused()`）。只能在服务器线程调用。

## b0de256497

> System info: THREAD-SAFE (plain OS calls).

系统信息：线程安全（只是普通的操作系统调用）。

## 7df1d8ae0e

> Tick control (additive, gated by struct_size). Backed by a bridge-owned
> detour on Level::tick, installed lazily on the first control call and
> left in place (idle cost: one predictable branch per frame — a control
> call can arrive from a command handler that is executing INSIDE the
> tick, where unpatching would not be safe). Server thread only.
> While frozen, mobs/blocks/redstone/time stop; players can still move
> and chat (movement is client-authoritative, network runs outside the
> level tick).

控制刻的推进（追加的槽位，受 `struct_size` 约束）。实现方式是 bridge 在 `Level::tick` 上挂一个钩子：第一次调用控制接口时才安装，装上以后一直留着，空闲时每帧多一次可以预测的分支。一直留着的原因是，控制调用可能来自正在刻**内部**执行的命令处理函数，在那里卸下钩子并不安全。只能在服务器线程调用。

冻结期间，生物、方块、红石和时间都停下；玩家仍然可以移动和聊天，因为移动由客户端决定，网络在关卡的刻之外运行。

## 920c69e041

> Only while frozen: queue exactly n extra frames. False if not frozen or n == 0.

只在冻结时有效：额外排入正好 n 帧。没有冻结或 n == 0 时返回 false。

## fded4d79ae

> 0 < factor <= 100. Fractional = slow motion (accumulator), 1.0 restores normal.

0 < factor <= 100。小数表示慢动作（用累加器实现），1.0 恢复正常。

## d709a2ca4f

> Arm a window of `ticks` level ticks (1..12000). False if 0, too big, or already sampling.

开启一个长度为 `ticks` 个关卡刻（1 到 12000）的采样窗口。为 0、太大，或者已经在采样时返回 false。

## e5accbd927

> Ticks per second over the last `window_seconds` (1..60, clipped) of wall
> clock: the number of Level::tick calls that really ran divided by elapsed
> time. Stays correct under the tick warp (reads above 20), the tick freeze
> (reads 0) and lag (reads below 20). Returns -1.0 before the first frame
> has been sampled. Server thread only.

最近 `window_seconds` 秒（1 到 60，超出会被截断）的实际时间里，每秒运行的刻数：真正运行过的 `Level::tick` 次数除以经过的时间。刻加速时（读数高于 20）、刻冻结时（读数为 0）和卡顿时（读数低于 20）都是准确的。第一帧还没采样时返回 -1.0。只能在服务器线程调用。

## 2664acb4ba

> Milliseconds spent inside Level::tick per tick, averaged over the last
> `window_seconds` (1..60, clipped). This is the time the server computes,
> excluding the idle sleep between frames; a healthy server reads a few
> milliseconds and only approaches 50 when saturated. Returns -1.0 when no
> tick ran in the window. Server thread only.

最近 `window_seconds` 秒（1 到 60，超出范围会被截断）里，每一刻在 `Level::tick` 内花费的毫秒数的平均值。这是服务器计算所用的时间，不含帧与帧之间空闲的休眠；健康的服务器读数是几毫秒，只有满负荷时才接近 50。窗口内一刻都没有运行时返回 -1.0。只能在服务器线程调用。

## b6a05e0d36

> Returns the mods root directory path, such as "C:\BDS\mods" on Windows.
> This is the directory where LeviLamina loads mods from (ll::mod::getModsRoot()).
> Returns false for a null sink.

返回模组根目录路径，如 Windows 上的 "C:\BDS\mods"。这是 LeviLamina 加载模组的目录（ll::mod::getModsRoot()）。回调为空时返回 false。

## 267b8a8b69

> Enumerates all currently loaded pier mods. For each mod, calls sink with SNBT
> containing {name:"mod_name",version:"1.0.0",dir:"C:/BDS/mods/mod_name"}.
> Returns false for a null sink.

枚举当前所有已加载的 Pier 子模组。对每个模组调用回调，传入 SNBT 格式的信息：{name:"mod_name",version:"1.0.0",dir:"C:/BDS/mods/mod_name"}。回调为空时返回 false。

## 4beae98fac

> Sets the engine simulation multiplier. Zero stops simulation time. The pause switch is
> independent.

设置引擎模拟倍率。零表示停止模拟时间推进，暂停开关独立生效。

## 812044c92f

> Sets the engine simulation pause switch.

设置引擎模拟的暂停开关。

## b9f10375e7

> Replaces the simulation timer stepping count with a positive number of ticks.

将模拟计时器的剩余步数设置为指定的正整数刻数。

## 40824cf3c5

> Starts a profile window with per-tick times, chunk and queue attribution, actor names and
> subsystem totals. Consumes the same report as profile_take.

开始采样每刻时长、区块及队列耗时、实体名称与子系统总耗时。通过同一个 profile_take 槽读取结果。

## 52beb5d9cb

> Overrides the maximum entries drained per block queue call. A nonnegative limit has one
> owner. Pass -1 to restore vanilla or unload the owner.

覆盖每次排空方块队列的最大条目数。非负上限只允许一个模组持有；传入 -1 或卸载持有者可恢复原版设置。

## 518a1d0478

> Last server tick duration recorded by the engine profiler, in nanoseconds.

引擎性能分析器记录的上一次服务器刻时长，单位为纳秒。

## 0749856980

> Starts detailed sampling for 1 to 12000 server ticks. A busy sampler or an invalid window
> returns false. If omit_first_chunk_spawn is true, the first spawner call in each sampled
> chunk tick is skipped and block work is timed from that call to the next queue drain.
> Normal spawning resumes at the end of the window or on caller unload. A completed
> report includes queue_peaks with dim, x, z and entries for the first pending block.
> Read the result with profile_take on the server thread.

在服务端采样 1 到 12000 个游戏刻。采样器繁忙或窗口长度无效时返回 false。omit_first_chunk_spawn 为 true 时，每个采样区块每刻跳过第一次刷怪调用，并从此处计时到下一次队列处理。窗口结束或调用方卸载后恢复正常刷怪。报告中的 queue_peaks 按队首方块所在维度和区块给出 dim、x、z 和峰值 entries。在服务端线程调用 profile_take 读取结果。

## a29dac0e3f

> Releases an owned engine registration. In-flight callbacks may complete. Returns false
> for an unknown ID.

释放调用方持有的引擎注册。已开始的回调可以完成；未知 ID 返回 false。

## 8a3bf6f866

> Reads both native cache entry limits. Returns false when the host cannot identify both
> limits.

读取两种原生缓存的条目上限。宿主无法识别任一阈值时返回 false。

## dddef77095

> Overrides both limits together. Restore releases the owner and reinstates the previous
> limits. Returns false for unavailable limits, a conflicting owner or an invalid
> request.

同时覆盖两种缓存容量。恢复时释放所有权并写回原值。阈值不可用、所有权冲突或参数无效时返回 false。

## de2a3ce48f

> Sets a finite nonnegative backlog threshold or restores the owned override. Unload
> releases ownership. Returns false if the pool or ownership is unavailable.

设置有限的非负积压阈值，或恢复调用方持有的覆盖。卸载会释放所有权。工作池或所有权不可用时返回 false。

## 1f1fd30605

> Lists entity tracker keys as JSON pairs of map ID and actor ID. Returns false without
> a server level or sink.

以 JSON 数组列出实体追踪键，每项为地图 ID 和实体 ID。没有服务端世界或接收回调时返回 false。

## df20755f8d

> Removes matching entity tracker keys through the map data manager. With single_map
> set, searches only map_id. Returns the count removed or -1 when the level is
> unavailable.

通过地图管理器移除匹配的实体追踪键。single_map 为真时只检查 map_id。返回移除数，世界不可用时返回 -1。

## 1688a0352b

> Spawn a particle effect at a world coordinate. Used to outline a
> selection box edge-by-edge. Server thread only. Returns false if the
> level/dimension is not ready.
> dimension   : 0 = overworld, 1 = nether, 2 = the end.
> effect_name : e.g. "minecraft:basic_flame_particle" or
> "minecraft:redstone_wire_dust_particle".

在一个世界坐标上生成粒子效果，可以用来逐条边地勾出选区的轮廓。只能在服务器线程调用。世界或维度还没就绪时返回 false。

- `dimension`：0 为主世界，1 为下界，2 为末地。
- `effect_name`：例如 `"minecraft:basic_flame_particle"` 或 `"minecraft:redstone_wire_dust_particle"`。

## 13337e25e2

> Place a block natively (BlockSource::setBlock, DEFAULT update flags).
> block_spec = "minecraft:stone" / "stone" (default state) or a full
> {name,states,...} SNBT. Unknown names fail instead of placing a placeholder.

原生放置方块（`BlockSource::setBlock`，默认的更新标志）。`block_spec` 可以是 `"minecraft:stone"` 或 `"stone"`（使用默认状态），也可以是完整的 `{name,states,...}` SNBT。名字认不出来时调用失败，不会放一个占位方块。

## abfee0cf26

> World time (Level::getTime).

世界时间（`Level::getTime`）。

## fbe2d388ac

> Set world time natively (Level::setTime).

原生设置世界时间（`Level::setTime`）。

## 33fba40aa8

> 0=clear 1=rain 2=thunder, native (Level::updateWeather).

0=晴，1=雨，2=雷雨，原生调用（`Level::updateWeather`）。

## 7894ad1f1f

> Level::explode. source may be 0 (no source actor).

调用 `Level::explode`。`source` 可以为 0，表示没有来源实体。

## bad8569811

> Server / world-level settings.

服务器和世界级别的设置。

## dee116820d

> out sink receives SNBT {type:"bool"|"int"|"float", value:…}; false if unknown rule.

输出回调收到 SNBT `{type:"bool"|"int"|"float", value:…}`；规则不存在时返回 false。

## 8265d4506c

> Per-player particle packet (additive, gated by struct_size).
> Sends a SpawnParticleEffectPacket ONLY to the resolved player
> (Player::sendNetworkPacket) instead of Level::spawnParticleEffect's
> dimension-wide broadcast — other clients never receive it.
> `dimension` is the vanilla dimension id carried in the packet; pass the
> dimension the coordinates refer to (normally the player's own — clients
> don't render particles for another dimension).
> False if the player is offline / can't be resolved.

只给一名玩家发送粒子包（追加的槽位，受 `struct_size` 约束）。`SpawnParticleEffectPacket` **只**发给解析出来的那名玩家（`Player::sendNetworkPacket`）；`Level::spawnParticleEffect` 会向整个维度广播，这里其他客户端收不到这个包。`dimension` 是包里带的原版维度 id，传坐标所在的维度，通常就是这名玩家所在的维度，因为客户端不渲染别的维度的粒子。玩家不在线或解析不到时返回 false。

## 921d42d3e2

> Enumerate villages in a dimension. Each: {uuid, center:[x,y,z],
> bounds:{min,max}, poi_count}.

列出一个维度里的村庄。每一项是 `{uuid, center:[x,y,z], bounds:{min,max}, poi_count}`。

## cd5f7ba518

> Hardcoded spawn areas (nether fortress / witch hut / ocean monument /
> pillager outpost) whose chunks intersect a radius around (x,y,z). Each:
> {type, bounds:{min,max}}. Only LOADED chunks are inspected — a
> read-only query never force-loads.

以 (x,y,z) 为中心的一个半径内，所在区块与之相交的硬编码生成区：下界要塞、女巫小屋、海底神殿、掠夺者前哨站。每一项是 `{type, bounds:{min,max}}`。只检查**已加载**的区块，这个只读查询从不强制加载区块。

## 9b074132b3

> Level: biome, spawn, save, weather, path, sleep (dedicated fns)

关卡：生物群系、出生点、保存、天气、寻路、睡眠（专用函数）

## 61e4bd6ad5

> SNBT {sleeping, total_players, active_sleeping}

SNBT `{sleeping, total_players, active_sleeping}`

## 2a863c90df

> Preview a route without moving the actor. SNBT {nodes:[{x,y,z},…],
> reached:1b/0b}; partial or empty routes report false in reached.
> The slot itself returns false for actors without navigation.

预览路径，实体保持原位。返回的 SNBT 形如 `{nodes:[{x,y,z},…],reached:1b/0b}`。路径为空或未到达目标时 `reached` 为假。实体没有导航能力时，槽位返回 `false`。

## 971e8da709

> Delete the persisted keys of one unloaded chunk. Returns the number of
> deleted keys, zero for an absent chunk, or -1 if the chunk is loaded
> or storage is unavailable.

删除指定维度中一个已卸载区块的存档键，返回删除的键数。区块没有存档键时返回 `0`，区块仍在内存中或存储不可用时返回 `-1`。

## e9bc7eeebc

> Report each full binary save key for one chunk and dimension. The
> view is borrowed for the duration of the sink call. Returns the number
> of keys reported, or -1 if the save layer is unavailable.

逐项返回指定维度和区块的完整二进制存档键。键的数据只在当次回调中有效。返回已报告的键数，存储不可用时返回 `-1`。

## 76bb521743

> Read the liquid layer. The sink receives a block name such as
> "minecraft:water"; an empty layer gives air.

读取液体层。输出回调收到一个方块名，例如 `"minecraft:water"`；这一层为空时给出空气。

## 8f6f3ea6ba

> Write the liquid layer. block_spec takes a bare block name or full SNBT;
> write "minecraft:air" to clear it. update_flags is as in
> edit_set_block_nbt: bit 1 notifies neighbours, bit 2 syncs the client.

写入液体层。`block_spec` 可以是单纯的方块名，也可以是完整的 SNBT；写入 `"minecraft:air"` 就是清空。`update_flags` 的含义和 `edit_set_block_nbt` 一样：第 1 位通知相邻方块，第 2 位同步给客户端。

## 03fc18fc5d

> Reads one PIER_WPROP_* value of dimension `dim` into *out. Returns false, leaving *out
> alone, for an unknown key, a null `out`, a dimension that does not exist, or a level
> that is not ready. A custom dimension not built yet is built by this call, the same as
> a block read from it would build it.

把维度 `dim` 的一个 PIER_WPROP_* 值读入 *out。键未知、`out` 为空、维度不存在、或者 level 尚未就绪时返回 false，*out 保持不变。尚未构建的自定义维度会由这个调用构建，就像从它读取一个方块时会构建它一样。

## 6b6f3a6e1b

> The next scheduled or random block ticks in a loaded chunk, in heap order, including removed
> entries. Each JSON entry has pos, block, due, priority and removed.

按堆中顺序读取已加载区块的计划刻或随机刻，包括待移除条目。每个 JSON 条目包含 pos、block、due、priority 和 removed。

## 0ab221354f

> Structure spawn positions and structure-piece boxes in one loaded chunk. The JSON fields are
> spawn_positions and pieces. Box corners are inclusive block coordinates.

读取已加载区块中的结构刷怪点和结构片段包围盒。JSON 字段为 spawn_positions 和 pieces；包围盒两端坐标均包含在内。

## 077ffca107

> The live circuit component at a loaded block, or JSON null for no component. Includes its
> flags, upstream sources and associated positions.

读取已加载方块的红石元件、标志、上游信号源和关联位置。没有元件时返回 JSON null。

## 47a1a5bbc7

> Block positions of the active redstone components in one loaded chunk.

已加载区块内活动红石元件的方块坐标。

## 0958131ddc

> One village by UUID, or JSON null if it no longer exists. Contains raid_bounds, dwellers and
> points_of_interest including owner links.

按 UUID 查询村庄；村庄已消失时返回 JSON null。结果含 raid_bounds、dwellers 及带认领者信息的 points_of_interest。

## 45fec3c91e

> The portal manager records as an array of {dimension, pos, span, x_step, z_step}.

传送门管理器记录的数组，各项含 dimension、pos、span、x_step 和 z_step。

## 51c19d52c1

> Refreshes natural spawning counters for a loaded chunk and sinks one JSON snapshot with
> surface and underground counts and caps.

刷新已加载区块周边的自然刷怪计数，回调一次返回含地表和地下计数及上限的 JSON 快照。

## 530d60efd1

> Evaluates biome spawn rules at this ground block. Sinks JSON null for a column without a
> matching spawn floor.

在指定地面评估生物群系刷怪规则。该列没有匹配的刷怪地面时向回调传入 JSON null。

## e088e41234

> Creates a group from a JSON array of line, box, arrow, cylinder or text primitives. Zero
> indicates failure. The calling mod owns the group.

用线、盒、箭头、圆柱或文字图元的 JSON 数组建组。零表示失败。图组归调用模组所有。

## e948a133c3

> Removes a geometry group owned by the caller and all of its primitives. Remaining groups
> are removed on mod unload.

移除调用方持有的图组及全部图元。卸载模组时会清理剩余图组。

## 5183ab86bf

> Starts or stops collecting completed Nether and End decoration passes for this mod.
> Worker threads only record owned data. Stopping discards unread passes.

为当前模组开始或停止收集下界与末地的装饰批次。工作线程仅记录拥有独立生命周期的数据。停止时丢弃未读批次。

## 4aeed4b1c0

> Drains completed decoration batches as one JSON array on the server thread. Each includes
> dimension, chunk, saved neighbors and feature placements in order. After 4096 unread
> passes, a failed read discards the incomplete window and collection resumes.

在服务器线程一次取走已完成的装饰批次，返回一个 JSON 数组。每项含维度、区块、邻区块保存状态和按序记录的地物。积压超过 4096 批时读取失败，丢弃不完整窗口后继续收集。

## 8928dcc896

> Reads the storage-backed saved flag without loading or generating the chunk.

读取存储中的区块保存状态，不加载或生成区块。

## 83b62c7bdd

> Attempts an explicit natural herd at or below a loaded block. Applies biome, herd and
> density rules without the natural player-distance exclusion. Returns the identifiers of
> spawned mobs.

在指定的已加载方块或其下方尝试自然刷群。应用生物群系、群组和密度规则，不检查自然刷怪的玩家距离限制。返回实际生成的生物标识列表。

## 0e41813ef4

> Overrides the natural global spawning limit after each mob-count update. Pass -1 or
> unload the owner to restore the vanilla budget.

在每次生物计数更新后覆盖全局自然刷怪上限。传入 -1 或卸载持有者可恢复原版限额。

## dd39b0f4ad

> Spawns one mob above a loaded floor position with the natural-spawn flag. The engine's
> aquatic spawn pools use the block corner. Other pools use a 0.49 offset on X and Z.
> Returns the new actor ID through out or false if the mob cannot be created.

在已加载的地面上方以自然生成标志生成一只生物。引擎的水生刷怪池使用方块角坐标，其他刷怪池在 X 和 Z 上各偏移 0.49。成功时向 out 写入新实体 ID，无法生成时返回假。

## 30170bf04a

> Lists the [x,y,z] positions returned by the block source for a world-space search box.
> The engine can include positions outside the box from the same chunks. Its order is kept
> and preserved entities are excluded. The synchronous sink receives an array, empty for no
> matches. Returns false for an unloaded dimension, invalid bounds or an absent sink.

列出方块源按世界坐标包围盒查到的 [x,y,z] 坐标。结果保留引擎顺序，可能包含同一区块内位于盒外的坐标，不含保留的方块实体。同步回调收到一个数组，无匹配项时数组为空。维度未加载、边界无效或缺少回调时返回 false。

## 05e34ecdc5

> Collects every completed decoration pass for this mod until drained or stopped.
> Retained memory grows with pending passes. Read them with decoration_take and stop with
> decoration_watch(mod, false). Returns false if this mod already has a watch.

为当前模组保留每个已完成的装饰批次，直到读取或停止监听。内存随未读批次增长。用 decoration_take 读取，调用 decoration_watch(mod, false) 停止。模组已有监听时返回 false。

## 94efcc06ef

> Write a block from serialized NBT ({name,states,version}, i.e. the
> shape get_block produces).

用序列化的 NBT 写入一个方块，格式是 `{name,states,version}`，也就是 `get_block` 给出的形状。

## 4eed9ed490

> Write a block from a name + optional partial states. An empty
> states_snbt means all-default states; the version is taken from the
> default state on the loader side — the caller must not supply one.

用方块名加上可选的部分状态写入一个方块。`states_snbt` 为空表示全部用默认状态；版本号取自加载器一侧的默认状态，调用方不能自己提供。

## 0d4f184c87

> Write a block entity's NBT back (BlockActor::load). The cell must
> already hold the matching block.

把一个方块实体的 NBT 写回去（`BlockActor::load`）。这一格里必须已经是对应的方块。

## fb4036ae24

> Spawn an entity from full NBT (the inverse of actor_snapshot). When
> use_pos is true, (x,y,z) overrides the Pos tag; the UniqueID is
> reassigned by the engine and returned via out.

用完整 NBT 生成实体，与 `actor_snapshot` 配套使用。`use_pos` 为真时，`(x,y,z)` 覆盖 `Pos`。引擎为新实体分配唯一 ID，并通过 `out` 返回。

## c916e1276f

> Ray trace yielding the BLOCK coordinate and hit face:
> {type, block:[x,y,z], facing, pos:[x,y,z], entity}. Type is 0 for a block,
> 1 for an actor, 2 for an out-of-range actor, or 3 for a miss. On block hits, new hosts
> also supply block_name.

返回命中方块格和面的射线检测：{type, block:[x,y,z], facing, pos:[x,y,z], entity}。type 为 0 表示方块，1 表示实体，2 表示实体超出范围，3 表示未命中。新宿主在命中方块时还会返回 block_name。

## 4b2c1e22db

> Fills a box with one block. block_spec is a bare name such as
> "minecraft:stone" or full SNBT; it is resolved once for the whole box.
> update_flags is as in edit_set_block_nbt: bit 1 notifies neighbours, bit
> 2 syncs the client; 0 is the fastest and leaves the client to catch up on
> the next chunk send. Returns the number of cells written, or -1 if the
> dimension is not ready, the spec does not resolve, or the box exceeds
> 2^24 cells. Server thread only.

用同一种方块填满一个长方体。`block_spec` 可以是 `"minecraft:stone"` 这样的方块名，也可以是完整的 SNBT，整个长方体只解析一次。`update_flags` 的含义和 `edit_set_block_nbt` 一样：第 1 位通知相邻方块，第 2 位同步给客户端；传 0 最快，客户端要等下一次发送区块时才看到变化。返回写入的格子数；维度没有准备好、`block_spec` 解析不出来，或者长方体超过 2^24 个格子时返回 -1。只能在服务器线程调用。

## 12f529352a

> Replaces the block at a loaded position and retains its compatible block actor. Refuses
> an incompatible replacement before changing the cell.

替换已加载位置的方块并保留兼容的方块实体。不兼容时会在修改原方块前拒绝操作。

## a29df2041e

> Look up a connected player's feet position and dimension by name.
> Used to pick selection corners from where the player is standing.
> Server thread only.

按名字查找一名已连接玩家的脚下位置和所在维度。用于根据玩家站的位置选取选区的角。只能在服务器线程调用。

## 24023099cb

> One SNBT per online player: {name,xuid,uuid,dim,x,y,z}.

每个在线玩家一段 SNBT：`{name,xuid,uuid,dim,x,y,z}`。

## 42478ae521

> Resolve a player selector to their ActorUniqueID (bridges into the actor_* API).

把玩家选择器解析成这名玩家的 `ActorUniqueID`，由此接到 `actor_*` 这组接口上。

## 1ae092e853

> sendMessage to every online player.

对每个在线玩家调用 `sendMessage`。

## 22a42d6015

> 0=survival 1=creative 2=adventure 6=spectator, native (Player::setPlayerGameType).

0=生存，1=创造，2=冒险，6=旁观，原生调用（`Player::setPlayerGameType`）。

## 906b4069f2

> Teleport natively (Actor::teleport). Custom dimensions (id >= 3) are allowed;
> the dimension bridge must produce an engine instance whose id matches, or the
> call fails instead of sending the player into a mismatched dimension.

原生传送（`Actor::teleport`）。可以传送到自定义维度（id >= 3），但维度桥接必须产出 id 一致的引擎实例；对不上时调用失败，不会把玩家送进一个对不上的维度。

## e98e8b57e1

> Send a message of a specific TextPacketType to one player (additive,
> gated by struct_size). `type` is a TextPacketType value:
> 0 Raw · 1 Chat · 2 Translate · 3 Popup · 4 JukeboxPopup · 5 Tip ·
> 6 SystemMessage · 7 Whisper · 8 Announcement · 9 TextObjectWhisper ·
> 10 TextObject · 11 TextObjectAnnouncement.
> Out-of-range falls back to Raw. Single-string body (like LSE tell): the
> author/param kinds (Chat/Whisper/Translate) arrive as plain text.
> plain `player_send_message` remains the Raw/Chat convenience path.

给一名玩家发送指定 `TextPacketType` 的消息（追加的槽位，受 `struct_size` 约束）。`type` 是 `TextPacketType` 的值：0 Raw · 1 Chat · 2 Translate · 3 Popup · 4 JukeboxPopup · 5 Tip · 6 SystemMessage · 7 Whisper · 8 Announcement · 9 TextObjectWhisper · 10 TextObject · 11 TextObjectAnnouncement。超出范围时按 Raw 处理。消息体只有一个字符串（和 LSE 的 tell 一样）：需要作者或参数的类型（Chat、Whisper、Translate）收到的是纯文本。普通的 `player_send_message` 仍然是发 Raw 或 Chat 消息的便捷路径。

## b09f2c42bc

> Player: equipment, cooldown, network (dedicated fns)

玩家：装备、冷却、网络（专用函数）

## f1d91d625c

> All equipment as SNBT: [{slot, item_snbt},…] slot: 0=mainhand 1=offhand 2-5=armor

全部装备，以 SNBT `[{slot, item_snbt},…]` 给出。`slot`：0 为主手，1 为副手，2 到 5 为盔甲。

## 0dd94c881c

> Ticks remaining for an item cooldown (-1 if not on cooldown / player offline).

一个物品的冷却还剩多少刻（不在冷却中或者玩家不在线时为 -1）。

## 0b0c03fece

> Sends one SimTimeScale level event to the selected player. The server timer and abilities
> are unchanged.

向选中玩家发送一次 SimTimeScale 世界事件，不改变服务器计时器或玩家能力。

## 297f697f85

> Sends a client-only game mode. Pass -1 to restore the authoritative mode and
> resynchronize abilities.

仅改变客户端显示的游戏模式。传入 -1 恢复服务端模式并重新同步玩家能力。

## f6f6c6e6dd

> Shows a client-only replica of the source to the viewer with fresh identities, current
> appearance and skin. Returns a mod-owned handle, zero on failure.

向观察者显示仅存在于其客户端的玩家替身。替身使用新的身份标识，并带有来源玩家的外观和皮肤。返回归模组所有的句柄，失败返回零。

## 697f103fbc

> Removes a replica created by this mod. A disconnected viewer also releases the handle.

移除由当前模组创建的替身。观察者离线时也会释放其句柄。

## 13e7b0daba

> Full Actor::save NBT as SNBT.

完整的 `Actor::save` NBT，以 SNBT 给出。

## e53d32b71f

> Spawn a mob (Spawner::spawnMob); on success *out = its ActorUniqueID.

生成一个生物（`Spawner::spawnMob`）；成功时 `*out` 是它的 `ActorUniqueID`。

## 3dee7721fb

> Actor: relationships, equipment, effects, geometry (dedicated fns)

实体：关系、装备、效果、几何（专用函数）

## 4efeeac9b6

> slot: 0=mainhand 1=offhand 2=helmet 3=chestplate 4=leggings 5=boots

`slot`：0=主手，1=副手，2=头盔，3=胸甲，4=护腿，5=靴子

## 2cd3873d1b

> SNBT [{id, ticks, amplifier, visible},…]

SNBT `[{id, ticks, amplifier, visible},…]`

## 831e54ba61

> flag_index: ActorFlags enum value (0-based).

`flag_index`：`ActorFlags` 枚举的值（从 0 开始）。

## 34316648be

> SNBT {type:"entity"|"block"|"none", pos:[x,y,z], entity_id?, block_name?}

SNBT `{type:"entity"|"block"|"none", pos:[x,y,z], entity_id?, block_name?}`

## f9a657f015

> SNBT {min:[x,y,z], max:[x,y,z]}

SNBT `{min:[x,y,z], max:[x,y,z]}`

## 6dfceb0fb1

> Traces the actor's line of sight against blocks whose material is not liquid.
> When include_actors is true, actors can be hit before the first matching block.
> Returns the same hit record as edit_trace_ray. A miss is a successful query.
> Server thread; returns false for a missing actor or sink, or an invalid distance.

沿实体视线检测非液体材质的方块。include_actors 为真时也可先命中前方的实体。返回结构与 edit_trace_ray 相同；未命中仍是成功的查询。在服务端线程调用。实体或回调不存在或距离无效时返回 false。

## 265ef68060

> §D blocks & block entities

§D 方块与方块实体

## d61f0ab2cf

> BlockActor::save (with default SaveContext) as SNBT; false if none there.

`BlockActor::save`（使用默认的 `SaveContext`）的结果，以 SNBT 给出；那个位置没有方块实体时返回 false。

## 1f2268a2d2

> Block: state get/set, collision shape (dedicated fns)

方块：读写状态、碰撞形状（专用函数）

## 072acab6d4

> §E items (SNBT value objects) & containers

§E 物品（SNBT 值对象）与容器

## 35bbb3d128

> Rebuild → mutate → serialize; out receives the NEW item SNBT.

先重建物品，再修改，最后序列化；`out` 收到的是**新的**物品 SNBT。

## b085129470

> Slot content as item SNBT (empty slots yield the air item's SNBT).

这一格的内容，以物品 SNBT 给出（空格子给出空气物品的 SNBT）。

## c98d6f72d8

> SNBT [{id, level},…]

SNBT `[{id, level},…]`

## 0399d46b69

> Replace the enchantments on a snapshot. Input is [{id,level},…], with
> unique names or numeric IDs and positive vanilla levels. An empty list
> clears the set. On failure no output is emitted.

替换物品快照上的全部附魔。输入为 `[{id,level},…]`，可使用名称或数字 ID。每种附魔只能出现一次，等级须为原版支持的正整数。传入空列表会清空附魔，失败时不产生输出。

## c3fb8d13fb

> Compares two item snapshots with Bedrock's matchesItem, ignoring stack count. Returns
> false for an unreadable snapshot or a mismatch. Server thread only.

调用 Bedrock 的 `matchesItem` 比较两份物品快照，忽略堆叠数量。快照不可读或两者不匹配时返回 false。仅可在服务端线程调用。

## f03854d0e5

> Resend a player-owned container (which 0..3) to its owner. Returns
> false for block containers (which == 4) — a chest has no single owner
> to resend to; its viewers are refreshed by the engine's own container
> transaction path.

把玩家自己的容器（`which` 为 0 到 3）重新发给它的主人。方块容器（`which == 4`）返回 false：箱子没有唯一的主人可以重发，正在看它的玩家由引擎自己的容器事务流程刷新。

## 4692eaf9f0

> §F scoreboard

§F 计分板

## 5e9ba1160a

> KvDb: THREAD-SAFE (internal mutex). Paths are confined to the mod's
> own data directory; ".." and absolute paths are rejected. Handles are
> owned by the loader and force-closed (with a warning) at mod unload.

KvDb：线程安全（内部有互斥锁）。路径限定在模组自己的数据目录里，带 `..` 的路径和绝对路径会被拒绝。句柄归加载器所有，模组卸载时会被强制关闭，并记一条警告。

## 4b087e8e46

> Opens a database under this mod's data directory for the current world. Returns NULL
> without an active local world or when the relative path cannot be opened. The caller
> closes the handle with kvdb_close. Call from the server thread.

在当前世界分配给此模组的数据目录中打开数据库。没有本地世界或无法打开指定的相对路径时返回 NULL。请在服务端线程调用，用 kvdb_close 关闭句柄。

## 72a367bd82

> Formats a live tag for display in chat, with engine colors and indentation. Server thread.
> source 0 reads block serialization, 1 reads its block entity at (dim,x,y,z), 2 saves actor,
> and 3 saves that player's selected item. Only block sources use the coordinates.
> path is a JSON array of compound keys (strings) and list indices (unsigned integers);
> [] selects the whole tag. The synchronous sink receives the text once. Returns false for
> an unavailable source, a missing or invalid path, a failed save or an absent sink.

在服务端线程按引擎的聊天栏颜色和缩进显示实时标签。source 为 0 时读取方块序列化数据，1 读取该处的方块实体，2 保存指定实体，3 保存指定玩家当前选中的物品。只有前两种使用 (dim,x,y,z)。path 是 JSON 数组：字符串代表复合标签键，无符号整数代表列表下标，[] 代表根标签。同步回调接收一次文本；来源不可用、路径缺失或无效、保存失败或缺少回调时返回 false。

## 6e6b5896c0

> Balance. Returns -1 on failure (empty xuid, database error, or absent
> backend); a real balance is never negative, so < 0 means "cannot say".
> Note that it opens an account at the configured default for an unseen
> xuid, so this is not a side-effect-free read.

余额。失败时返回 -1（xuid 为空、数据库出错，或者后端不在）；真实的余额不会是负数，所以小于 0 表示「说不出来」。注意：遇到没见过的 xuid，它会按配置的默认值开一个账户，所以这次读取是有副作用的。

## b053527a18

> Set to money, which is a target balance rather than a delta.

把余额设为 `money`。它是目标余额，不是差额。

## 706695ba1b

> An empty from or to means created from or destroyed into nothing. What the
> payee receives is reduced by pay_tax (see above). from == to fails.

`from` 或 `to` 为空，表示钱是凭空生出的，或者转出后就消失了。收款方收到的金额会按 `pay_tax` 扣减（见上面的说明）。`from == to` 会失败。

## 630bb6aeb0

> Raw per-connection packet send (additive, gated by struct_size) — the
> generic primitive spawn_particle_for derives from.
> `packet_id` is a MinecraftPacketIds value; `body`/`body_len` is the
> packet's wire-format body for the CURRENT game version. The bridge
> deserializes it into a real packet object (MinecraftPackets::createPacket
> + Packet::read) and delivers it to the resolved player's connection only.
> False if: player offline, unknown/unconstructible id, body fails to
> parse, or bytes are left over after parsing (wrong shape for this
> version). ESCAPE HATCH: the wire format is version-specific and is the
> caller's responsibility; prefer typed entries when one exists.

按连接发送原始数据包（追加的槽位，受 `struct_size` 约束），`spawn_particle_for` 就是在它之上实现的。`packet_id` 是 `MinecraftPacketIds` 的值；`body`/`body_len` 是这个数据包在**当前**游戏版本下的线上格式。bridge 把它反序列化成真正的数据包对象（`MinecraftPackets::createPacket` 加 `Packet::read`），只发给解析出来的那名玩家的连接。

以下情况返回 false：玩家不在线；id 不认识或构造不出来；包体解析失败；解析完以后还剩字节（形状不符合这个版本）。这是一个**逃生口**：线上格式随版本变化，正确与否由调用方负责；有带类型的接口时请优先用那些。

## da1929bdaf

> Unregister. Safe to call from inside the callback.

注销。在回调内部调用也是安全的。

## 25d2efb84e

> Simulated ("fake") players (additive, gated by struct_size).
> sim_spawn creates a real ServerPlayer with that name — every existing
> per-player entry (teleport, health, inventory, kick,…) works on it via
> the usual name selector. sim_do multiplexes the simulate* verb family:
> the action vocabulary grows bridge-side without new table slots
> (verbs: despawn stop jump attack interact use_item drop respawn
> move_to navigate_to look_at destroy_block destroy_look stop_destroy
> interact_block sneak fly chat — args as SNBT, see docs). Gated on
> isSimulatedPlayer(): a real player can never be puppeted. False on
> unknown verb, malformed args, offline/non-sim target.

模拟（「假」）玩家（追加的槽位，受 `struct_size` 约束）。`sim_spawn` 用那个名字创建一个真正的 `ServerPlayer`，现有的每一个按玩家操作的接口（传送、生命值、物品栏、踢出……）都能通过普通的名字选择器作用在它身上。`sim_do` 复用 `simulate*` 这一族动作：动作的种类在 bridge 一侧增加，不需要新的表槽位（动作有 `despawn stop jump attack interact use_item drop respawn move_to navigate_to look_at destroy_block destroy_look stop_destroy interact_block sneak fly chat`，参数用 SNBT，见文档）。以 `isSimulatedPlayer()` 把关：真实玩家永远不会被操纵。动作不认识、参数格式不对、目标不在线或者不是模拟玩家时返回 false。

## aaa89bc904

> True if the selector resolves to a live simulated player. Lets a mod
> re-validate a bot after a restart (the SimulatedPlayer persists in the
> world, but in-memory handles don't).

选择器能解析到一个活着的模拟玩家时返回 true。模组可以借此在重启后重新确认一个机器人：`SimulatedPlayer` 会保存在世界里，内存里的句柄不会。

## ac9c845d0a

> Enumerate the names of all live simulated players (sink receives each
> name). Rebuild a handle from a name to drive a bot that outlived the
> session that spawned it.

列出所有活着的模拟玩家的名字（输出回调逐个收到名字）。用名字重建句柄，就能操纵一个比生成它的那次会话活得更久的机器人。

## 44f82a7038

> Local player's name via ll::service::getClientInstance()->getLocalPlayer().
> sink receives the name, or the call returns false if not in a level.

通过 `ll::service::getClientInstance()->getLocalPlayer()` 取本地玩家的名字。输出回调收到名字；不在世界里时调用返回 false。

## ce3f942694

> True when the client is inside a level (a world is loaded).

客户端在世界里（已经加载了一个世界）时为 true。

## aa86631249

> Current screen name through IClientInstance::getScreenName, such as
> "hud_screen" or "pause_screen". Returns false, sinking nothing, before the
> client has an instance. PIER_CSTR_TOP_SCREEN_NAME of client_get_str reads the
> topmost screen of the stack instead.

通过 IClientInstance::getScreenName 读取当前界面名，例如 "hud_screen" 或 "pause_screen"。客户端还没有实例时返回 false，sink 不会被调用。client_get_str 的 PIER_CSTR_TOP_SCREEN_NAME 读取的则是界面栈最顶层的界面。

## b18a8760c8

> Unregister a key binding: this mod's handler stops firing and the handle
> is freed. The ll::input::KeyHandle itself is not destroyed, since the key
> registry keeps one key per name and offers no removal; registering the
> same name again reuses that key.

取消一个按键绑定：这个模组的处理函数不再触发，句柄被释放。`ll::input::KeyHandle` 本身不会被销毁，因为按键注册表每个名字只保留一个按键，也没有提供删除的办法；用同一个名字再注册时会复用那个按键。

## cf861ab141

> Currently assigned key codes (may differ from defaults if remapped).
> sink receives a JSON-style array string "[1,2,3]".

当前分配的按键码（被玩家重新映射过时可能和默认值不同）。输出回调收到一个 JSON 风格的数组字符串 `"[1,2,3]"`。

## 9df0db347e

> Reads one PIER_CPROP_* value into *out. Returns false, leaving *out alone, for an
> unknown key, a null `out`, a client that has no instance yet, or a key about the
> local player while the client is not in a world. A flag reads 1 or 0.

把一个 PIER_CPROP_* 值读入 *out。键未知、`out` 为空、客户端还没有实例、或者客户端不在世界里时读取关于本地玩家的键，都返回 false，*out 保持不变。布尔类的值读出 1 或 0。

## 366fd49883

> Reads one PIER_CSTR_* value through `sink`, called once. Returns false, sinking
> nothing, for an unknown key, a null sink, or a client that has no instance yet.

通过 `sink` 读取一个 PIER_CSTR_* 值，sink 只调用一次。键未知、sink 为空、或者客户端还没有实例时返回 false，sink 不会被调用。

## 6bf9af48ef

> Performs one PIER_CACT_* verb on this client. Returns false for an unknown verb, a
> text verb given empty text, or a client that has no instance yet. The text verbs
> need the HUD, which exists once a world is loaded, and return false before that.
> True means the call reached the engine, which reports nothing back.

在这个客户端上执行一个 PIER_CACT_* 动作。动作未知、文本类动作给了空文本、或者客户端还没有实例时返回 false。文本类动作需要 HUD，HUD 在世界加载后才存在，之前一律返回 false。返回 true 表示调用到达了引擎，引擎不会回报任何结果。

## b7486e54ee

> Feeds the name of every binding ll::input::KeyRegistry holds to `sink`, one call
> each, whichever mod registered it. Returns false only for a null sink.

把 ll::input::KeyRegistry 中每个绑定的名字逐个交给 `sink`，每个名字调用一次，不论是哪个模组注册的。只有 sink 为空时返回 false。

## 978cb77fe5

> Reads one option by its options.txt key through `sink`, called once. Returns false,
> sinking nothing, for an unknown key, a null sink, or a client that has no instance
> yet.

按 options.txt 里的键通过 `sink` 读取一个选项，sink 只调用一次。键未知、sink 为空、或者客户端还没有实例时返回 false，sink 不会被调用。

## d191c2718b

> Writes the option that stores `key`, passing `value` to Option::load, the parser
> options.txt is read with. Returns false for an unknown key or a client that has no
> instance yet. Option::canModify has no client export, so the setter cannot check
> whether an option is locked. The engine keeps what it can parse and reports nothing,
> so a caller that needs to know reads the key back. The host does not write options.txt.

写入保存着 key 的选项，把 value 交给 Option::load，也就是读取 options.txt 时使用的解析器。键不存在或客户端尚未初始化时返回 false。当前客户端目标未导出 Option::canModify，因此无法检查选项是否被锁定。引擎会保留能解析的内容但不报告结果；需要确认时请再读取该键。宿主不会自行写入 options.txt。

## ab315941a3

> Uses the local client registry with the arguments and return value of
> register_command_enum. Client thread.

使用本地客户端注册器，参数和返回值与 register_command_enum 相同。在客户端线程调用。

## 150a5c4b94

> Uses the local client registry with the arguments and return value of
> register_command_soft_enum. Client thread.

使用本地客户端注册器，参数和返回值与 register_command_soft_enum 相同。在客户端线程调用。

## 66bcf49cef

> Uses the local client registry with the arguments and return value of
> update_command_soft_enum. Client thread.

使用本地客户端注册器，参数和返回值与 update_command_soft_enum 相同。在客户端线程调用。

## 7834bf4d7a

> The Actor object of a loaded actor.

已加载实体的 Actor 对象。

## ecbbfd870b

> Whether native_detour is on, so the other native_* slots can answer. Logs
> nothing.

native_detour 是否打开，即其他 native_* 槽位能否响应。不写日志。

## 5ebcf531a2

> Removes a detour this mod installed. PIER_NATIVE_NOT_FOUND for an id this mod does
> not hold, one already removed included. PIER_NATIVE_FAILED when the engine-side
> removal fails; the detour then stays recorded and is tried again at unload.

移除这个模组安装的一个 detour。id 不属于这个模组（包括已经移除过的）时返回 PIER_NATIVE_NOT_FOUND。引擎侧移除失败时返回 PIER_NATIVE_FAILED，这个 detour 仍保留在记录中，卸载时会再试一次。

## 6acc1822b4

> Whether this host can register custom dimensions. NULL when pier-dimensions
> was not built in. Filled in, it answers from a probe of the engine's dimension
> definition table, so it can be false on an engine whose layout this build does
> not match; the answer is cached after the first call that can make it.

这个宿主能不能注册自定义维度。没有编入 pier-dimensions 时这个槽位是 NULL。有这个槽位时，它的回答来自对引擎维度定义表的一次探测，所以在内存布局和这次构建对不上的引擎上可能回答 false；第一次能给出回答之后，结果会被缓存。

## 37cdf4baa5

> Read back a rule. `outAllow` is only written when the dimension has an
> explicit entry for that rule; returns false otherwise. A rule number this
> host does not know is answered false as well, and md_set_dimension_rule
> ignores one, so a binding newer than the host cannot tell "not set" from
> "not supported" here.

读回一条规则。只有这个维度对这条规则有显式设置时才写入 `outAllow`，否则返回 false。宿主不认识的规则编号也回答 false，而 `md_set_dimension_rule` 会忽略这样的编号，所以比宿主新的绑定在这里分不清「没有设置」和「不支持」。

## 4a7f7fe7e5

> Drop every rule for a dimension (used when a world is deleted).

删除一个维度的所有规则（删除世界时使用）。

## f544eeff56

> What a pack asks for, without registering anything: the sink receives one
> JSON document, the same shape `pier-pack inspect` prints:
> {"ok":true,"kind":"template","pack":"...","sha256":"...","name":"...",
> "biome":"...","height":{"min":-512,"max":320,"fixed":false},
> "params":[{"name":"plot_size","kind":"free","default":64,"min":4,
> "max":512,"step":1},
> {"name":"wall_style","kind":"choice","default":0,"choices":[0,1]},
> {"name":"plot_depth","kind":"derived"},
> {"name":"size","kind":"fixed","value":256}],
> "roles":[{"name":"floor","default":"minecraft:grass_block"}],
> "zones":["interior","border","road"],
> "constraints":["..."], "shapes":23, "picks":1,
> "voxels":[{"size":[5,4,3],"palette":5}], "confine":true}
> A mod builds its form from "params": free is a slider, choice a list, fixed a
> read-only value, derived is not shown. On a refusal the sink receives
> {"ok":false,"status":<code>,"problems":["..."]} and the code is returned.
> Returns 0 or a PIER_PACK_* code. Server thread only.

查看一个包要求什么，不注册任何东西。输出回调收到一个 JSON 文档，形状和 `pier-pack inspect` 打印的一样：

```text
{"ok":true,"kind":"template","pack":"...","sha256":"...","name":"...",
"biome":"...","height":{"min":-512,"max":320,"fixed":false},
"params":[{"name":"plot_size","kind":"free","default":64,"min":4,
"max":512,"step":1},
{"name":"wall_style","kind":"choice","default":0,"choices":[0,1]},
{"name":"plot_depth","kind":"derived"},
{"name":"size","kind":"fixed","value":256}],
"roles":[{"name":"floor","default":"minecraft:grass_block"}],
"zones":["interior","border","road"],
"constraints":["..."], "shapes":23, "picks":1,
"voxels":[{"size":[5,4,3],"palette":5}], "confine":true}
```

模组按 `"params"` 构造表单：`free` 用滑块，`choice` 用列表，`fixed` 是只读的值，`derived` 不显示。被拒绝时，输出回调收到 `{"ok":false,"status":<code>,"problems":["..."]}`，并返回这个代码。返回 0 或某个 `PIER_PACK_*` 代码。只能在服务器线程调用。

## 312cf5f379

> Drop one of this mod's subscriptions. Scoped to the caller — a mod
> cannot unsubscribe another mod. Returns true if one was removed.
> Safe to call from inside a callback (including one's own).

删除这个模组的一个订阅。只作用于调用方自己，一个模组不能取消另一个模组的订阅。真的删除了一个订阅时返回 true。在回调内部（包括自己的回调里）调用也是安全的。

## 3bc29e4ad6

> Deliver `payload` to every *other* mod subscribed to `topic`. Returns
> how many subscribers actually ran (0 is normal — nobody is listening).
> Return values from subscribers are ignored.

把 `payload` 投递给订阅了 `topic` 的每一个**其他**模组。返回实际运行了多少个订阅者（0 是正常的，表示没有人在听）。订阅者的返回值被忽略。

## d376cfc739

> As above, but collects the veto bit: returns true when any
> subscriber returned true. Every subscriber still runs — no
> short-circuit — so observers see a consistent stream whether or not an
> earlier one refused. `out_delivered` may be NULL.

同上，但会收集否决位：任何一个订阅者返回 true，就返回 true。每个订阅者照样都会运行，不会提前结束，所以无论前面有没有订阅者拒绝，观察者看到的都是一样完整的消息流。`out_delivered` 可以为 NULL。

## ad491da260

> How many subscribers a topic has right now, across all mods. Intended
> for skipping the cost of building a payload nobody will read.

一个主题当前有多少订阅者，所有模组加在一起。用来在没人会读的时候，省掉构造载荷的开销。

## 78d1309208

> Drop one of this mod's registrations. Scoped to the caller — a mod
> cannot unregister another mod's service.

删除这个模组的一项注册。只作用于调用方自己，一个模组不能注销另一个模组的服务。

## 2ac274009a

> Call `name` with `request`; the provider's answer arrives through
> `reply`. Returns one of PIER_SERVICE_*. A mod cannot call its own
> service (it has a direct function call, and self-calls are the least
> legible loop shape).

用 `request` 调用名为 `name` 的服务，提供方的回答通过 `reply` 送回。返回某个 `PIER_SERVICE_*`。模组不能调用自己的服务：它可以直接调用自己的函数，而自己调用自己是最难看清的一种循环。

## 71ba076366

> Every registered service as a JSON array of `{"name":…,"mod":…}`.
> For diagnostics and for a caller deciding whether to build a request
> nobody can answer.

所有已注册的服务，以 JSON 数组给出，每一项是 `{"name":…,"mod":…}`。用于诊断，也方便调用方在构造请求之前先确认有没有人能回答。

## 1831114b12

> Withdraw a lane owned by this mod. Calls release for every outstanding
> lease and clears the liveness flag, so a consumer's next check sees the
> lane gone instead of jumping through a dead pointer.

撤回这个模组拥有的一个快速通道。对每一个还没归还的租约调用 `release`，并清除存活标记，这样使用方下一次检查就会发现通道已经没了，不会再通过一个失效的指针跳转。

## fea482ce7e

> Return a lease. Only a lease held by this mod. Returns false when the
> provider is already gone, since the loader has called release for it by
> then and calling again would be a double free.

归还一个租约，只能是这个模组持有的租约。提供方已经不在时返回 false：那时加载器已经替它调用过 `release`，再调用一次就是重复释放。

## 00ce97d68b

> Every lane, as a JSON array:
> [{"name":…,"mod":…,"fingerprint":"0x…","protocol":1,"leases":N,"alive":true}]

所有快速通道，以 JSON 数组给出：`[{"name":…,"mod":…,"fingerprint":"0x…","protocol":1,"leases":N,"alive":true}]`

## 547a24c081

> Pier ABI — sdk/abi.h (ABI v2)
>
> This header is the product: the sole contract between the C++ host
> (pier-host plus the capability packages) and an SDK written in any language.
> The reference mirror is the pier-sys-rs crate under bindings/, hand-written with no
> bindgen, which doubles as readable annotation for this file.
>
> This file must parse as C. Consumers are "any language", so it uses C11 only:
> no std::string_view, no enum class, no nested types. The C++ convenience
> wrappers (PierStr to string_view and back) live in pier-support, not here; a
> language-specific type in the contract forces every other language to guess
> that type's layout. CI compiles this file once as C11 and once as C++20.
>
> Rules for changing this file. These are the only versioning rules anywhere.
>   1. Append at the end of PierApi only. Never reorder, remove, or change the
>      signature of an existing slot. Appending does NOT bump PIER_ABI_VERSION.
>   2. After appending, update every SDK mirror slot for slot; the
>      sys-mirrors-abi check enforces the ordering.
>   3. Only a non-append change (reorder, removal, signature change) advances
>      PIER_ABI_VERSION and PIER_ABI_MIN_SUPPORTED, both to the same number.
>
> Appending does not bump the version because the version answers "which
> already-compiled mods still load". An appended slot invalidates no old mod:
> the old table is a byte-identical prefix of the new one, and an old mod can
> never reach the new slot. Bumping for it would announce an incompatibility
> that does not exist. Each direction has its own gate instead: a new host with
> an old mod is covered by the version range (see PIER_ABI_MIN_SUPPORTED); an
> old host with a new mod is covered by the mod comparing struct_size slot by
> slot, reporting "host lacks this capability" for the one call that overruns.
>
> The layout is identical across all build targets. PierApi carries no
> conditional compilation: slots for client-only and dimension capabilities are
> always present in the layout and are simply NULL when that package was not
> built into the host. "Capability present" means "slot is non-NULL", and the
> SDK reports "host does not provide X" from that. This buys three things:
> mirrors need no conditional compilation, a cross-target mismatch cannot call
> the wrong slot, and the struct has exactly one append point, the end.
>
> Conventions for the whole file; per-slot comments record only the exceptions.
>   - Strings are UTF-8 (ptr, len) views and are NOT guaranteed NUL-terminated.
>   - A string passed into a callback is owned by the caller and valid only for
>     that call; copy it to keep it.
>   - A mod hands strings out through a sink callback within the current call
>     frame. Ownership never crosses the boundary: this ABI has no "returns a
>     pointer the other side must free".
>   - Threading: unless a slot says otherwise, call only on the server thread.
>     log, gaming_status, schedule and schedule_after are thread-safe. Every
>     callback (event, command, scheduled task) fires on the server thread.
>   - No address of an engine object or engine function crosses this boundary.
>     The native_* group is the one exception, off unless the operator turns it
>     on; its section below says what a caller then answers for.

**Pier ABI：sdk/abi.h（ABI v2）**

这个头文件就是产品本身：它是 C++ 宿主（pier-host 加上各个能力包）和任何语言写的 SDK 之间唯一的契约。参照的镜像是 bindings/ 下的 pier-sys-rs crate，手写，没有用 bindgen，它也可以当作这个文件的一份可读注解。

这个文件必须能当 C 解析。使用它的是「任何语言」，所以它只用 C11：没有 `std::string_view`，没有 `enum class`，没有嵌套类型。C++ 的便利封装（`PierStr` 和 `string_view` 互相转换）放在 pier-support 里，不在这里；契约里一旦出现某种语言特有的类型，其他所有语言都得去猜那个类型的内存布局。CI 会把这个文件按 C11 和 C++20 各编译一次。

修改这个文件的规则，整个项目里只有这几条版本规则：

1. 只能在 `PierApi` 的末尾追加。不能调整已有槽位的顺序，不能删除，不能改签名。追加**不**提升 `PIER_ABI_VERSION`。
2. 追加之后，逐个槽位更新所有 SDK 镜像；`sys-mirrors-abi` 检查会核对顺序。
3. 只有非追加的改动（调整顺序、删除、改签名）才提升 `PIER_ABI_VERSION` 和 `PIER_ABI_MIN_SUPPORTED`，两者提升到同一个数。

追加不提升版本，因为版本号回答的问题是「哪些已经编译好的模组还能加载」。追加的槽位不会让任何旧模组失效：旧表是新表逐字节相同的前缀，旧模组也永远够不着新槽位。为追加提升版本，等于宣布一个并不存在的不兼容。两个方向各有各的关卡：新宿主配旧模组，由版本范围把关（见 `PIER_ABI_MIN_SUPPORTED`）；旧宿主配新模组，由模组逐个槽位比较 `struct_size` 把关，对超出表长的那一次调用报告「宿主缺少这项能力」。

所有构建目标上的内存布局都一样。`PierApi` 里没有条件编译：仅客户端的能力和维度能力对应的槽位始终在布局里，宿主没有编入那个包时，槽位就是 NULL。「有这项能力」的意思就是「槽位不为 NULL」，SDK 据此报告「宿主没有提供 X」。这样做换来三点：镜像不需要条件编译；目标不匹配时不会调到错的槽位；结构体只有一个追加点，就是末尾。

整个文件通用的约定，每个槽位的注释只记录例外：

- 字符串是 UTF-8 的 (ptr, len) 视图，**不**保证以 NUL 结尾。
- 传进回调的字符串归调用方所有，只在这次调用期间有效；要保留就复制一份。
- 模组在当前调用帧内通过输出回调把字符串交出去。所有权从不跨越边界：这个 ABI 里没有「返回一个指针，由另一边释放」的写法。
- 线程：除非槽位另有说明，只能在服务器线程调用。`log`、`gaming_status`、`schedule` 和 `schedule_after` 是线程安全的。所有回调（事件、命令、定时任务）都在服务器线程上触发。
- 引擎对象或引擎函数的地址不会跨过这条边界。native_* 这一组是唯一的例外，默认关闭，由服主打开；下面它那一节写明了调用方此时要为哪些事负责。

## 92aa109203

> World reads (scan)

读取世界（扫描）

## 95c6deda90

> Per-domain payload types

各个领域的数据类型

## 34691157fc

> Cross-mod event bus FFI types
> A mod cannot hand another mod a function pointer: `ModHost::unload`
> calls FreeLibrary, so the publisher would be left holding a pointer into an
> unmapped dylib. The loader therefore owns the subscription table, with the
> same weak_ptr + ticket discipline as Forms.cpp and the mod-scoped scheduler.
>
> The loader never parses `payload` — it is opaque UTF-8 (JSON, SNBT, or
> anything else the two mods agree on). Keeping the loader format-agnostic is
> deliberate: the alternative is a schema that every publisher has to satisfy
> and that the loader has to version.
>
> Topics are plain strings; namespace them (`plot:enter`, not `enter`).

**跨模组事件总线的 FFI 类型**

一个模组不能把函数指针交给另一个模组：`ModHost::unload` 会调用 `FreeLibrary`，发布方手里就会留下一个指向已卸载 dylib 的指针。所以订阅表由加载器持有，做法和 Forms.cpp、按模组归属的调度器一样，用 `weak_ptr` 加票据。

加载器从不解析 `payload`：它是不透明的 UTF-8，可以是 JSON、SNBT，或者两个模组约定的任何格式。加载器不关心格式是有意的，另一种做法是定一套每个发布方都要满足、加载器还得维护版本的格式规范。

主题就是普通的字符串，请加上命名空间：写 `plot:enter`，不要写 `enter`。

## c076447e45

> Same-toolchain fast lane
>
> bus and service are both "(name, UTF-8 payload) -> UTF-8 payload". That shape
> is the cross-language common denominator: a mod in any language can speak it.
> The price is a serialization round trip per call, with all type information
> lost inside the string.
>
> This lane serves one special case: both sides built by the same toolchain, so
> the C-layout function tables in the two dynamic libraries are byte-identical
> and pointers can be handed over directly.
>
> The loader owns the name -> lane table (exclusive, like service), validates
> the fingerprint, issues and collects leases, and holds a liveness flag that it
> clears the moment the provider goes away. It does not interpret a single byte
> of data or vtable; both pointers are opaque to it, exactly like a bus payload.
>
> The loader has to be involved because ModHost::unload calls FreeLibrary. The
> provider's memory can stay alive by reference counting, but its code section
> is unmapped, so the consumer's function pointer becomes a use-after-free. The
> crash then lands in the consumer, with nothing in the log pointing at the mod
> that just left. Hence:
>   1. alive points at one cell on the loader's own heap and is never freed
>      (lanes number in the dozens, so this leaks a few dozen uint32). The
>      loader writes 0 when the provider goes away, and the consumer reads the
>      cell before each call: one plain atomic read, no FFI, no lock. That is
>      what "fast" means here, the loader runs no code on the hot path.
>   2. When the provider goes away, the loader calls release for every
>      outstanding lease before FreeLibrary, so the provider frees its own
>      objects inside its own dylib with its own allocator.
>
> Most native languages have no stable ABI. The same contract type compiled
> twice into two cdylibs can end up with different field order when compiler
> metadata differs, and that is silent memory corruption rather than a crash.
> So the check is a fingerprint, not a version number: compiler version, target
> triple, contract name and version, and the type identity, size and alignment
> of the function table, all folded into one u64. Any difference yields a
> different fingerprint, lane_acquire returns PIER_LANE_FINGERPRINT, and not a
> single pointer is handed over.
>
> The failure mode is "slow" (the consumer falls back to the service channel),
> never undefined behavior. That property is the entire reason this lane is
> allowed to exist.
>
> The host compares fingerprints for equality and never interprets them; it has
> to be that way, or "add one more item to the fingerprint" would become an ABI
> change.

**同工具链快速通道**

总线和服务都是「(名字, UTF-8 载荷) -> UTF-8 载荷」这个形状。这是各种语言都能用的公共形状，任何语言写的模组都能用它通信。代价是每次调用都要序列化一个来回，类型信息全部埋在字符串里。

快速通道只服务一种特殊情况：两边由同一个工具链构建，两个动态库里按 C 布局的函数表逐字节相同，指针可以直接交过去。

加载器持有「名字 -> 通道」的表（和服务一样是独占的），核对指纹，发放和回收租约，并持有一个存活标记，提供方一离开就把它清零。数据和函数表它一个字节都不解读，两个指针对它都是不透明的，和总线的载荷一样。

加载器必须参与，是因为 `ModHost::unload` 会调用 `FreeLibrary`。提供方的内存可以靠引用计数继续存在，但它的代码段会被卸载，使用方手里的函数指针就成了释放后使用。崩溃会发生在使用方那里，日志里没有任何内容指向刚刚离开的那个模组。因此：

1. `alive` 指向加载器自己堆上的一个单元，永不释放（通道只有几十个，泄漏的是几十个 `uint32`）。提供方离开时加载器在里面写 0，使用方每次调用前先读这个单元：一次普通的原子读，没有 FFI，没有锁。这里说的「快」就是指热路径上加载器不运行任何代码。
2. 提供方离开时，加载器在 `FreeLibrary` 之前对每一个还没归还的租约调用 `release`，让提供方在自己的 dylib 里、用自己的分配器释放自己的对象。

大多数原生语言没有稳定的 ABI。同一个契约类型编译进两个 cdylib，编译器元数据不同时字段顺序可能不同，结果是没有任何报错的内存损坏，连崩溃都没有。所以检查用的是指纹，不用版本号：编译器版本、目标三元组、契约的名字和版本，以及函数表的类型标识、大小和对齐，全部折叠成一个 u64。任何一项不同，指纹就不同，`lane_acquire` 返回 `PIER_LANE_FINGERPRINT`，一个指针都不交出去。

失败时的结果是「变慢」（使用方退回到服务通道），永远不会是未定义行为。这个通道之所以被允许存在，正是因为这一点。

宿主只比较指纹是否相等，从不解读指纹的内容；必须这样，否则「在指纹里多加一项」就会变成一次 ABI 改动。

## f5ef710847

> Packet interception FFI types
> Used by packet_hook_register / packet_conn_hook_register. See the block
> comment on those fields in PierApi for the full contract.

**数据包拦截的 FFI 类型**

供 `packet_hook_register` 和 `packet_conn_hook_register` 使用。完整的约定见 `PierApi` 里这两个字段上方的注释。

## b3ba7ad032

> FFI types for the client capability group. The type declarations are always
> present (they take no layout); whether the capability is available is decided
> by whether the client_* slots in PierApi are NULL.

客户端能力组的 FFI 类型。这些类型声明始终存在（它们不占布局）；能力是否可用，看 `PierApi` 里的 `client_*` 槽位是不是 NULL。

## 65037458af

> Native escape hatch
>
> Every other slot in this file hands over names and ids, and the host looks the object
> up again on each call. The native_* slots are the exception: they hand over raw
> addresses of engine functions and engine objects, and they install native detours.
> They exist for an engine call this table does not wrap, made by a mod that knows the
> engine's own API and LeviLamina's.
>
> The host checks nothing about what a mod does with an address. The caller answers for
> the signature and calling convention of a function, the layout of an object on this
> exact engine build, the thread it calls on, and the lifetime of every object it was
> handed. A pointer from native_player stays valid while that player is online, and
> nothing here tells the mod when the player leaves. No exception and no other
> unwinding may cross an engine function or a detour.
>
> The group is off unless config.json of the host sets "native_detour": true. While it
> is off, every native_* slot except native_enabled returns PIER_NATIVE_DISABLED and
> writes no output, and the host logs once per mod, to that mod's logger, which setting
> to change. One switch covers the whole group, because an engine object's address
> reaches the same memory a detour does.

原生逃生口

本文件中其他所有槽位交出的都是名字和 id，宿主每次调用时都重新查找对象。native_* 槽位是例外：它们交出引擎函数和引擎对象的原始地址，并安装原生 detour。它们用于调用函数表没有封装的引擎功能，调用者是了解引擎和 LeviLamina 自身 API 的模组。

模组拿地址做什么，宿主一概不检查。函数的签名和调用约定、对象在这个确切引擎版本上的布局、调用所在的线程、以及拿到的每个对象的生命周期，都由调用方负责。native_player 给出的指针在那名玩家在线期间有效，玩家离开时这里没有任何东西会通知模组。任何异常或其他形式的展开都不能穿过引擎函数或 detour。

除非宿主的 config.json 设置了 "native_detour": true，这一组都处于关闭状态。关闭时，除 native_enabled 外的每个 native_* 槽位都返回 PIER_NATIVE_DISABLED，不写任何输出，宿主会为每个模组在它自己的日志里写一次该改哪个设置。整组共用一个开关，因为引擎对象的地址能触及的内存和 detour 一样。

## b63d5fdd47

> Property and action keys. APPEND-ONLY: never renumber or remove. Unknown
> values make the call return false; a safe SDK layer maps that to an
> "unsupported" error, which is the forward-compatibility negotiation.

属性和动作的键。**只能追加**：不能重新编号，也不能删除。不认识的值会让调用返回 false；安全的 SDK 层把它转成「不支持」的错误，向前兼容就是这样协商的。

## d9a930e073

> the core slots, present since ABI v1

核心槽位，从 ABI v1 起就有

## 3729149211

> Append tail, struct_size-gated.

末尾追加区，受 `struct_size` 约束

## e15fe3af21

> The struct's only append point. SDK mirrors declare every field
> unconditionally, with no cfg or ifdef branches, because the layout is the
> same on every target.
>
> Mod-scoped scheduling.
> `schedule` / `schedule_after` above take a bare callback with no owner.
> That is a use-after-free waiting to happen: a mod that schedules a task
> and is then unloaded leaves the executor holding a function pointer into
> a freed dylib. These replacements attribute each task to a mod, so the
> loader can drop still-pending tasks when that mod goes away — the same
> weak_ptr + ticket discipline the form callbacks already use.
>
> The old slots remain (ABI is additive) and still work. The loader now
> attributes them by the callback's module (address to DLL) and drops
> pending tasks at unload; mods should still prefer the owned slots below,
> because attribution by address cannot see a callback that lives in a
> different module.

结构体唯一的追加点。SDK 镜像无条件地声明每一个字段，不写 cfg 或 ifdef 分支，因为所有目标上的布局都一样。

**按模组归属的调度。** 上面的 `schedule` / `schedule_after` 接收的是没有主人的裸回调。模组排了一个任务然后被卸载，执行器手里就留着一个指向已释放 dylib 的函数指针，任务一执行就是释放后使用。下面这些替代的槽位把每个任务记在某个模组名下，这个模组离开时，加载器可以丢掉它还没执行的任务；做法和表单回调已经在用的一样，用 `weak_ptr` 加票据。

旧槽位仍然保留（ABI 只追加），也照样能用。加载器现在按回调所在的模块（由地址找到 DLL）给它们归属，卸载时丢掉还没执行的任务。模组仍然应当优先使用下面这些带归属的槽位，因为按地址归属看不到放在另一个模块里的回调。

## 5f2c95c594

> Host information. Thread-safe.

宿主信息。线程安全。

## 8c75627da7

>
> World snapshots. Server thread. A successful call sinks one UTF-8 JSON value.
> False indicates an unavailable world or chunk, invalid arguments, or a null sink.
> Chunk queries never load a chunk. The snapshot is independent of later world changes.

在服务器线程读取世界快照。成功时回调一次，返回一个 UTF-8 JSON 值；世界或区块不可用、参数无效或回调为空时返回假。区块查询不会触发加载，快照独立于后续世界变化。

## 47a9d09bbc

> sizeof(PierApi), filled in by the host from the table it compiled. This is
>  the whole basis of forward compatibility: the SDK compares against it at
>  every non-core slot's call site.

`sizeof(PierApi)`，由宿主按它编译时的表填入。向前兼容完全建立在它上面：SDK 在每个非核心槽位的调用处都拿它来比较。

## d11a3d6699

> Equals the host's PIER_ABI_VERSION.

等于宿主的 `PIER_ABI_VERSION`。

## b1c271941e

> Bitwise OR of PIER_FLAG_*. Bit 0 means a client build.

`PIER_FLAG_*` 的按位或。第 0 位表示客户端构建。

## d6795847ac

> Reserved, always 0. Rounds the header out to 16 bytes and leaves room for
>  future header scalars.

保留，始终为 0。它把表头凑成 16 字节，也为以后的表头标量留出位置。

## 51e0e86a5f

> Queue a task onto the server thread ASAP. Thread-safe.

把一个任务排到服务器线程上，尽快执行。线程安全。

## 6c6b67058a

> Queue a task onto the server thread after `delay_ms`. Thread-safe.

把一个任务排到服务器线程上，`delay_ms` 毫秒后执行。线程安全。

## 0a4066e7d8

> Run `cb(user)` on the server (or client) thread ASAP, owned by `mod`.
>  Thread-safe. Returns a task id (>0), or 0 if the task was rejected.
>  If `mod` unloads before the task runs, the task is dropped and `cb` is
>  never called — `user` is then leaked by design, because the only code
>  that could free it lives in the dylib that just went away.

在服务器（或客户端）线程上尽快运行 `cb(user)`，任务归 `mod` 所有。线程安全。返回任务 id（大于 0），任务被拒绝时返回 0。如果 `mod` 在任务运行之前卸载，任务会被丢弃，`cb` 永远不会被调用；这时 `user` 会泄漏，这是有意的，因为唯一能释放它的代码就在刚刚离开的那个 dylib 里。

## a74c54e829

> As above, delayed by `delay_ms`. Thread-safe. Returns a task id (>0),
>  or 0 if rejected. The timer itself is not cancelled on unload — it
>  still expires — but the task is dropped when it does, so nothing calls
>  into the freed dylib.

同上，延迟 `delay_ms` 毫秒。线程安全。返回任务 id（大于 0），被拒绝时返回 0。卸载时计时器本身不会取消，它照样会到期，但到期时任务被丢弃，所以不会有调用进入已释放的 dylib。

## 9b75878de9

> Queues a mod-owned task on the current dedicated or integrated server thread. Callable
> from either game thread. Returns zero if no local server exists. The ticket can be
> canceled with schedule_cancel, and cannot execute in a later server instance.

将属于模组的任务排入当前专用服务器或集成服务器的线程。客户端或服务端游戏线程均可调用。没有本地服务器时返回零。可用 schedule_cancel 取消任务。任务仅在提交时的服务器实例上执行。

## 2b1dad4a7f

> See "Rules for changing this file" in the file header. Appending a slot does
>  not touch this.

见文件头的「修改这个文件的规则」。追加槽位不改动它。

## 5528783d1a

> Oldest mod ABI the host accepts. Moves only on a non-append change, and then
>  to the same number as PIER_ABI_VERSION. It is the switch for "a table older
>  than this is no longer a prefix of mine".

宿主接受的最旧的模组 ABI。只在非追加的改动时才变，而且变到和 `PIER_ABI_VERSION` 相同的数。它是「比这更旧的表已经不是我的前缀」的开关。

## f9c23c6afb

> The only entry symbol a mod must export. The host looks for this name alone
>  and refuses to load with an explicit error if it is missing; there is no
>  fallback and no historical alias.

模组唯一必须导出的入口符号。宿主只找这个名字，找不到就拒绝加载，并给出明确的错误；没有退路，也没有历史别名。

## 2b50f1e4c8

> What to write in front of a pier_main definition so the name is actually exported.
>
>  Naming the symbol is not the same as exporting it. A Windows DLL exports nothing
>  unless asked, so a plainly declared pier_main compiles, links, and then fails to
>  load with "does not export pier_main". An ELF build exports it by default, which
>  makes this a mistake a test on one platform cannot catch for the other.
>
>      PIER_MAIN_EXPORT bool pier_main(const PierApi* api, PierModHandle self,
>                                      PierModVTable* out_vtable) { ... }
>
>  The macro carries the C linkage as well, so the definition needs no separate
>  extern block. An SDK that emits the entry point from a macro of its own does not
>  need this one.

要让 `pier_main` 这个名字真的被导出，定义前面要写的东西。

给符号起名和导出它是两件事。Windows 的 DLL 不要求就什么都不导出，所以直接声明的 `pier_main` 能编译、能链接，加载时却报「does not export pier_main」。ELF 构建默认会导出，所以在一个平台上的测试发现不了另一个平台上的这个错误。

```c
PIER_MAIN_EXPORT bool pier_main(const PierApi* api, PierModHandle self,
                                PierModVTable* out_vtable) { ... }
```

这个宏同时带上了 C 链接方式，所以定义不需要再单独写 extern 块。用自己的宏生成入口点的 SDK 不需要这个宏。

## 75077ca648

> Bits for PierApi.host_flags and PierModVTable.mod_flags. Bit 0 must match on
>  both sides or the host refuses to load and says why: a server host cannot
>  load a client-built mod, and vice versa. All other bits are reserved and must
>  currently be 0.

`PierApi.host_flags` 和 `PierModVTable.mod_flags` 的位。第 0 位两边必须一致，否则宿主拒绝加载并说明原因：服务器宿主不能加载为客户端构建的模组，反过来也一样。其他位都是保留位，目前必须为 0。

## 6607872627

> Opaque handle to the HostedMod instance managed by the loader.

指向加载器管理的 `HostedMod` 实例的不透明句柄。

## 78a783cc2a

> Generic "run this" callback.

通用的「执行这个」回调。

## df04615d2d

>
> Filled in by the mod inside pier_main. instance is the mod's own opaque
> pointer; the three callbacks may be NULL, which counts as always succeeding.
> This struct follows the same append rules as PierApi: with struct_size, new
> lifecycle callbacks can be added at the tail without a version bump, and the
> host calls one only if it can reach it.
>
> out_vtable points at no fewer than 512 zeroed bytes, so a mod writes the whole
> struct it compiled even when the host's is shorter. The host reads only the
> prefix it knows and accepts any struct_size that covers on_unload.

由模组在 `pier_main` 里填写。`instance` 是模组自己的不透明指针；三个回调都可以是 NULL，NULL 视为总是成功。这个结构体和 `PierApi` 遵守同样的追加规则：有了 `struct_size`，新的生命周期回调可以追加在末尾而不提升版本，宿主只调用它够得着的回调。

`out_vtable` 指向至少 512 个清零的字节，所以即使宿主的结构体更短，模组也可以写入它编译时的整个结构体。宿主只读取它认识的前缀，接受任何覆盖到 `on_unload` 的 `struct_size`。

## 8ad0886d2d

>
> The single symbol every mod must export:
>
>   bool pier_main(const PierApi* api, PierModHandle self,
>                     PierModVTable* out_vtable);
>
> Called once on the server thread while the mod is being loaded.
> Return false to abort loading.
>
> Neither this nor any callback a mod hands the host may unwind back into it:
> an exception, a panic or any other unwinding has to be stopped at the mod's own
> boundary. A callback that holds the thread past the host's watchdog limit is
> named in the log, and past the hang limit the host ends the process.

每个模组都必须导出的唯一符号：

```c
bool pier_main(const PierApi* api, PierModHandle self,
               PierModVTable* out_vtable);
```

模组加载时，在服务器线程上调用一次。返回 false 会中止加载。

无论是它，还是模组交给宿主的任何回调，都不能把栈展开带回宿主：异常、panic 或其他任何形式的展开，都必须在模组自己的边界上截住。一个回调占住线程超过宿主看门狗的告警时限时，日志里会点名；超过卡死的时限，宿主会结束进程。

## b5a95ed6a5

>
> Subscribe to a LeviLamina event by id (server thread only).
>   event_id : full id, e.g. "ll::event::PlayerChatEvent". If no exact
>              match exists, the loader falls back to a unique suffix
>              match ("PlayerChatEvent" works if unambiguous).
>   priority : 0..4 (Highest..Lowest), 2 = Normal
>              (mirrors ll::event::EventPriority).
> Returns NULL on failure (unknown/ambiguous id).

按 id 订阅一个 LeviLamina 事件（只能在服务器线程调用）。

- `event_id`：完整的 id，例如 `"ll::event::PlayerChatEvent"`。没有完全匹配时，加载器退回到唯一的后缀匹配，不产生歧义时写 `"PlayerChatEvent"` 也可以。
- `priority`：0 到 4（Highest 到 Lowest），2 为 Normal（对应 `ll::event::EventPriority`）。

失败（id 不认识或有歧义）时返回 NULL。

## f7e43dd096

> Opaque handle to an event listener.

事件监听器的不透明句柄。

## 89ea697ab2

>
> Event callback.
>   event_id : the full event id this listener fired for.
>   snbt     : event data serialized as SNBT (CompoundTag). For cancellable
>              events it contains a `cancelled` byte field.
>   write_ctx / write_back : to mutate the event (e.g. cancel it, edit the
>              chat message), call write_back(write_ctx, new_snbt) with the
>              modified SNBT before returning. The loader deserializes it
>              back into the event. Calling it zero times leaves the event
>              untouched; the last call wins.

事件回调。

- `event_id`：这个监听器响应的事件的完整 id。
- `snbt`：序列化成 SNBT（`CompoundTag`）的事件数据。可取消的事件里有一个 `cancelled` 字节字段。
- `write_ctx` / `write_back`：要修改事件（比如取消它、改聊天内容），在返回之前调用 `write_back(write_ctx, new_snbt)`，传入改过的 SNBT，加载器会把它反序列化回事件里。一次都不调用，事件保持原样；调用多次，以最后一次为准。

## 235cb1a775

> §H parameterized commands & enums

§H 带参数的命令与枚举

## c180b1b162

>
> Execute a command as the server console (permission: Owner) and collect
> its output. Server thread only. Returns false if the level is not ready.

以服务器控制台的身份（权限：Owner）执行一条命令，并收集它的输出。只能在服务器线程调用。世界还没就绪时返回 false。

## d6ec8c7453

>
> Register a custom command `/name [args: raw text]`.
>   permission: 0=Any,1=GameDirectors,2=Admin,3=Host,4=Owner
>               (mirrors CommandPermissionLevel).
> Call during on_enable, on the server thread. The command stays
> registered for the lifetime of the server (Bedrock cannot unregister
> commands); callbacks for disabled mods are muted by the loader.

注册一条自定义命令 `/name [args: 原始文本]`。

- `permission`：0=Any，1=GameDirectors，2=Admin，3=Host，4=Owner（对应 `CommandPermissionLevel`）。

在 `on_enable` 里、在服务器线程上调用。命令在服务器整个运行期间都保持注册（基岩版不能注销命令）；被禁用的模组，它的回调由加载器屏蔽。

## 3af2286d47

>
> Like register_command, but with typed overloads. overloads_snbt:
>   {overloads:[[{name:"target",kind:"player",optional:0b},…],…]}
> kinds: int|bool|float|string|enum|soft_enum|actor|player|block_pos|vec3|
>        raw_text|message|json|item|block_name|effect|actor_type|command|
>        relative_float|file_path|dimension (enum/soft_enum also need "enum":"Name").
> A dimension yields its numeric ID. A literal uses kind "text" and a "text" field.
> The callback's `args` receives the parse result as SNBT
>   {overload:N, args:{<name>:…}}   and `origin_name` becomes origin SNBT
>   {name,type,dim,x,y,z}.

像 register_command 一样注册命令，但使用类型化重载。overloads_snbt 形如 {overloads:[[{name:"target",kind:"player",optional:0b},…],…]}。可选种类：int、bool、float、string、enum、soft_enum、actor、player、block_pos、vec3、raw_text、message、json、item、block_name、effect、actor_type、command、relative_float、file_path、dimension。枚举还需提供 "enum":"Name"。dimension 返回维度的数值 ID；固定词使用 kind:"text" 及 "text" 字段。回调的 `args` 是解析后的 SNBT {overload:N,args:{<name>:…}}，`origin_name` 是命令来源的 SNBT {name,type,dim,x,y,z}。

## c3457574bf

>
> Custom command callback.
>   args        : raw text following the command name (may be empty).
>   origin_name : display name of the command origin (player name / "Server").
>   out_success / out_error : call any number of times to emit output lines.

自定义命令的回调。

- `args`：命令名后面的原始文本，可能为空。
- `origin_name`：命令来源的显示名（玩家名或 `"Server"`）。
- `out_success` / `out_error`：每调用一次输出一行，次数不限。

## 91296667bf

> Output sink for execute_command: full command output + success flag.

`execute_command` 的输出回调：完整的命令输出，加上是否成功的标志。

## 04799c5d3f

> §I NBT binary, KvDb (thread-safe), system & server info

§I 二进制 NBT、KvDb（线程安全）、系统与服务器信息

## c9043454e6

> Appended: tick statistics

追加：刻的统计

## e4f5de8e98

>
> Per-subsystem MSPT profiler (additive, gated by struct_size). Backed by
> five timing detours (Level/Dimension tick, redstone, chunk block ticks,
> block entities), installed lazily on the first profile_begin and left
> in place. One sampling window at a time. Server thread only.

按子系统统计 MSPT 的分析器（追加的槽位，受 `struct_size` 约束）。实现是五个计时钩子（Level 和 Dimension 的刻、红石、区块的方块刻、方块实体），第一次调用 `profile_begin` 时才安装，之后一直留着。同一时间只有一个采样窗口。只能在服务器线程调用。

## 504edf4073

>
> Poll for the finished report. False while sampling / nothing armed;
> true exactly once per window, sinking one SNBT report:
> {ticks:N, buckets:{level_tick:{us,calls}, dimension_tick:{…}, redstone:{…},
>  chunk_blocks:{…}, block_entities:{…}}}. Bucket times are INCLUSIVE
> (nested subsystems), report side by side, don't sum.
>
> chunk_blocks is the drain of a chunk's pending block-tick queues, both the
> scheduled and the random one, summed over every chunk. Work a chunk does
> around that drain is outside the bucket, so the number is a floor on block
> ticking and not the whole of it. calls counts queue drains, of which a
> ticking chunk contributes two, not one.

取回已经完成的报告。还在采样或者没有开启窗口时返回 false；每个窗口正好返回一次 true，并通过输出回调给出一份 SNBT 报告：

```text
{ticks:N, buckets:{level_tick:{us,calls}, dimension_tick:{…}, redstone:{…},
 chunk_blocks:{…}, block_entities:{…}}}
```

各个桶的时间是**包含**关系（子系统之间有嵌套），请并排对照着看，不要相加。

`chunk_blocks` 统计的是清空区块待处理方块刻队列的时间，计划刻和随机刻两个队列都算，所有区块加在一起。区块在清空队列前后做的其他工作不在这个桶里，所以这个数是方块刻耗时的下限，并非全部。`calls` 统计的是清空队列的次数，一个正在运行刻的区块贡献两次。

## dce07ca2f3

> Reads the engine simulation timer scale and remaining stepping ticks on the server
> thread.

在服务器线程读取引擎模拟计时器的倍率和剩余步数。

## a289470de6

> Claims one engine interception point until unlisten or unload. Zero means unavailable
> or busy. Each point has one owner. Unhandled calls use the engine. Point, input and
> decision types are 1 push (PierEnginePush, bool allow), 2 visibility
> (PierVisibilityQuery, float override), 3 circuit (PierCircuitLink, bool keep), 4
> recipients (PierPacketRecipient, bool include), 5 networking (uint64_t policy identity,
> bool defer within this batch), 6 player iteration (PierPlayerIteration, bool use
> validated snapshot), 7 chunk choice (PierChunkChoice, PierChunkSelection), 8 random
> tick (PierRandomTickAccess, no decision), 9 publication (PierPublishedChunk, bool
> park), 10 waypoint group (PierWaypointGroup, bool run), 11 waypoint style
> (PierWaypointView, PierWaypointStyle), 12 locator (PierLocatorPair, bool skip), and 13
> frame (PierFrameBoundary, no decision). Native engine threads may invoke callbacks
> concurrently. Use only the borrowed operations off the server thread.

独占注册一个引擎介入点，直到释放或模组卸载。零表示忙碌或不可用，未处理的调用使用原版行为。点位 1 为推挤（输入 PierEnginePush，返回是否放行），2 为可见度（PierVisibilityQuery，浮点覆盖值），3 为电路（PierCircuitLink，是否保留），4 为广播收件人（PierPacketRecipient，是否纳入），5 为网络更新（uint64_t 策略标识，是否延迟），6 为玩家迭代（PierPlayerIteration，是否采用快照），7 为区块选择（PierChunkChoice，输出 PierChunkSelection），8 为随机刻（PierRandomTickAccess，无输出），9 为区块发布（PierPublishedChunk，是否暂存），10 为路标组（PierWaypointGroup，是否运行），11 为路标样式（PierWaypointView，输出 PierWaypointStyle），12 为定位配对（PierLocatorPair，是否跳过），13 为帧边界（PierFrameBoundary，无输出）。多个引擎线程可能同时调用。服务端线程之外只使用回调借用的操作。

## 4e64361aed

> Reads the async worker pool backlog threshold in seconds. Returns false without a live
> pool.

读取异步工作池的积压等待阈值，单位为秒。工作池不可用时返回 false。

## 2e3843b667

> World-space coordinates carried by engine callbacks.

引擎回调中的世界坐标。

## 343bdc8d0f

> Horizontal chunk coordinates.

水平方向的区块坐标。

## 0ce1344b0e

> Integer block coordinates.

整数方块坐标。

## e458254975

> An entity push. With vector_push set, delta is the applied impulse. Otherwise other is valid.

一次实体推挤。vector_push 为真时 delta 是冲量，否则 other 标识另一个实体。

## ee0a1cbf1c

> A visibility query. result is negative before lookup and holds the native answer afterward.

可见度查询。查询前 result 为负数，原版计算完成后为计算结果。

## b3fd833ca5

> A pending circuit update and an associated component at target.

一个待更新电路以及位于 target 的关联组件。

## b2df090bd7

> A potential packet recipient. Excluded players are omitted before this callback.

一个候选数据包收件人。回调前已排除原调用指定的玩家。

## c435254dfd

> One player iteration or count. dimension is used only during iteration.

玩家遍历或计数请求。仅遍历时使用 dimension。

## a6bde14868

> A chunk choice. Source identifies a live source and may be reused after world shutdown.
> copy_keys writes up to capacity positions and returns the live map size. next_index draws
> from the native generator. Call either function only within this callback on its thread.

一次区块选择。source 标识存活的区块源，世界关闭后标识可能被复用。copy_keys 最多写入 capacity 个坐标，返回当前映射大小。next_index 从原生生成器取数。两者只可在本次回调的线程上使用。

## 5ff4c6f9c5

> action 0 retains engine selection, 1 returns an empty result, 2 resolves a loaded chunk.

action 为 0 时使用原版选择，为 1 时返回空结果，为 2 时按坐标查找已加载区块。

## ef5ec94b8f

> One local block index to prefetch. index packs x, z and y in three four-bit fields.

一个预取目标。index 用三个四位字段依次编码 x、z 和 y。

## 2110bb9d32

> A chunk after its spawn callback. The seed is sampled without advancing it. prefetch reads
> the supplied local indices in stages. Both the context and function expire on return.

刷怪回调完成后的区块。读取种子不会推进生成器。prefetch 分阶段读取指定的局部索引；上下文和函数仅在本次回调内有效。

## 8529c990d0

> A publisher's live or parked chunk. state 0 is outside the view, 1 loading, 2 sendable.

发布器中的活动或暂存区块。state 为 0 表示不在视图内，1 表示正在加载，2 表示可以发送。

## 53268b18be

> The manager's current locator bar and whether a live player still needs a waypoint.

管理器当前的定位栏状态，以及是否有存活玩家尚无路标。

## 79a7fdef6b

> One distance band and its native icon size. A missing upper bound leaves the band open.

一个距离区间及其原生图标尺寸。没有上界时区间向上开放。

## d847fb9f95

> A waypoint update for one viewer. Textures are borrowed during the callback.

针对一个观察者的路标更新。纹理列表只在回调期间有效。

## 88c6b88c1d

> action 0 preserves native behavior, 1 clears the texture, 2 selects index. When handled,
> visibility is applied and the selected texture supplies the icon size.

action 为 0 时使用原版更新，为 1 时清除纹理，为 2 时选择 index 对应的纹理。接管更新后写入可见性，图标尺寸来自所选纹理。

## 40e8c4ee61

> kind 0 has no entry, 1 is a hidden entry, 2 contains a position.

kind 为 0 表示无记录，1 表示已隐藏，2 表示包含位置。

## 802f8c584f

> Locator phases are 0 check, 1 hide, 2 hide complete and 3 gameplay user removed.
> The last two carry no callable context. For a pair, should_send runs the native movement
> test and run calls the native action once with an isolated sent-position entry. It restores
> the original sent map before returning the new entry. All pointers expire on return.

定位阶段 0 为检查，1 为隐藏，2 为全部隐藏完毕，3 为游戏用户离开。后两个阶段没有可调用的上下文。配对期间，should_send 执行原版移动判断，run 在隔离的已发送位置窗口中执行一次原版操作并返回新记录，随后恢复原映射。所有指针只在回调期间有效。

## ef909712eb

> Frame boundaries use a monotonic clock. phase 0 starts an update, 1 starts a world tick,
> 2 completes it and 3 ends the update. A frame with zero ticks has only phases 0 and 3.

帧边界使用单调时钟。phase 为 0 时开始更新，1 时开始世界刻，2 时完成世界刻，3 时结束更新。没有世界刻的帧只产生 0 和 3。

## 5c2278f6af

> Synchronous engine callback. Input and decision types are selected by engine_listen.
> All objects and nested functions are borrowed for the dynamic extent of this call.

同步引擎回调。engine_listen 的点位决定输入和输出类型。所有对象和嵌套操作只在本次回调期间有效。

## 6c02af8e33

> server_info_str keys.

`server_info_str` 的键。

## 979f5a8239

> Appended

追加

## 5a16be3996

> §A world read/write & clock

§A 世界的读写与时钟

## 0ac8a2cd1b

> §C actors (players resolve here too, via player_resolve)

§C 实体（玩家也可以经 `player_resolve` 解析到这里）

## 6741517677

> Same-toolchain fast lane, appended and struct_size-gated.

同工具链快速通道，追加的槽位，受 `struct_size` 约束

## d8c00f0e54

> Five slots appended without touching PIER_ABI_VERSION: a pure append is
> not a version change, and struct_size is the precise gate.
>
> Both directions hold. A new loader running an old mod: the old table is a
> byte-identical prefix of the new one, the mod cannot reach these five
> slots, and it works unchanged. A new mod on an old loader: SDK runtime
> init compares struct_size, finds the loader's table shorter than the one
> it was compiled against, and refuses to load. That is the right outcome,
> since a mod that reads the lane_publish cell on a loader without it would
> read out of bounds.
>
> In short: the version number tracks "semantics changed", struct_size
> tracks "the table grew". This change is only the latter.
>
> See the long comment at PierLaneDesc above. In one line: service is the
> cross-language (name, JSON) -> JSON channel, while this is a direct
> function-table call that holds only when both sides were built by the same
> toolchain; a fingerprint mismatch yields no pointer and the consumer falls
> back to service.
>
> Server thread only.

追加了五个槽位，没有改动 `PIER_ABI_VERSION`：单纯的追加不算版本变化，`struct_size` 才是准确的关卡。

两个方向都成立。新加载器运行旧模组：旧表是新表逐字节相同的前缀，模组够不着这五个槽位，照常工作。新模组配旧加载器：SDK 运行时初始化时比较 `struct_size`，发现加载器的表比它编译时用的短，于是拒绝加载。这是正确的结果，因为在没有 `lane_publish` 的加载器上读那个单元会越界。

简单地说：版本号记录「语义变了」，`struct_size` 记录「表变长了」。这次改动只属于后者。

见上面 `PierLaneDesc` 处的长注释。一句话概括：服务是跨语言的 (名字, JSON) -> JSON 通道；快速通道直接调用函数表，只在两边由同一个工具链构建时成立；指纹对不上时一个指针都不交出，使用方退回到服务通道。

只能在服务器线程调用。

## e60f4c4704

> Appended slots. Added at the tail only, guarded by struct_size.

追加的槽位。只加在末尾，由 `struct_size` 把关

## 8bf3a0a846

>
> Removing an actor and healing one already exist as actor_action's
> AACT_DESPAWN and AACT_HEAL. A separate slot would do the same job twice,
> and two implementations eventually drift.
>
>
> Actor enumeration already exists as list_actors (everything in a dimension,
> with type names); combined with actor_get_num for positions it filters to a
> box. An actors_in_box slot would do the same job twice, and two
> implementations eventually drift.

移除实体和治疗实体已经由 `actor_action` 的 `AACT_DESPAWN` 和 `AACT_HEAL` 提供。再单独加一个槽位就是同一件事做两遍，两份实现时间一长就会出现差异。

列出实体已经有 `list_actors`（一个维度里的全部实体，带类型名）；配合 `actor_get_num` 读取坐标，就能筛出一个长方体里的实体。再加一个 `actors_in_box` 槽位也是同一件事做两遍，两份实现时间一长就会出现差异。

## 4ed9f6e5a2

> Appended: the liquid layer (waterlogged blocks).

追加：液体层（含水方块）

## 2397ceb50c

>
> In Bedrock, waterlogging is not a block state but a second block in the
> same cell: stairs, fences or coral in the main layer and water in the
> liquid layer. get_block and set_block see the main layer only, so copying
> and pasting waterlogged stairs loses all the water: the main layer is
> exactly right and the other layer is missing.
>
> These two slots expose the liquid layer. An empty layer reads back as
> "minecraft:air".

基岩版的含水用的是同一格里的第二个方块，没有对应的方块状态：主层放楼梯、栅栏或珊瑚，液体层放水。`get_block` 和 `set_block` 只看得到主层，所以复制、粘贴含水楼梯会丢掉所有的水：主层完全正确，另一层没了。

这两个槽位用来读写液体层。空的液体层读出来是 `"minecraft:air"`。

## 35d2e8856a

> Appended: bulk block reads and writes

追加：批量读写方块

## f1c42efc37

> World state readers. Server thread only.

世界状态读取。只能在服务端线程调用。

## 84397bbbc1

>
> Scan a cuboid region, corners inclusive (order-independent). For every
> cell in the box, blocks_sink is called with the block name + full SNBT.
> For every entity whose position lies within the box, entities_sink is
> called with the containing cell and the entity's SNBT. Both sinks run
> synchronously within this call; nothing is retained afterwards.
> Server thread only. Returns false if the level/dimension is not ready.

扫描一个长方体区域，两个角都包含在内，顺序不限。长方体里的每一格调用一次 `blocks_sink`，传入方块名和完整的 SNBT；位置落在长方体里的每个实体调用一次 `entities_sink`，传入它所在的格子和它的 SNBT。两个回调都在这次调用里同步执行，调用结束后什么都不保留。只能在服务器线程调用。世界或维度还没就绪时返回 false。

## 5f06367e3f

> Read one block: sink called once with (x,y,z, type name, full SNBT).

读取一个方块：输出回调被调用一次，传入 (x,y,z, 类型名, 完整的 SNBT)。

## f735ab32f3

> Level::getDifficulty

取自 `Level::getDifficulty`

## 627bd9a371

> native Level::setDifficulty

原生调用 `Level::setDifficulty`

## 046f78ca75

> Level::getLevelSeed64

取自 `Level::getLevelSeed64`

## 381a72dfba

> /gamerule

等同于 `/gamerule`

## f0ecb76b7a

>
> Read-only world-data queries (additive, gated by struct_size). Both
> stream one SNBT object per result through the sink; observational only.
> Server thread only.

只读的世界数据查询（追加的槽位，受 `struct_size` 约束）。两个槽位都通过输出回调逐个给出结果，每个结果一个 SNBT 对象；只观察，不做修改。只能在服务器线程调用。

## f6b7c0a8e3

>
> Are the chunks covering [min..max] currently loaded in memory?
>
> Companion to level_delete_chunk_keys: erasing save keys only works on
> unloaded chunks, since a loaded one lives in memory and writes the deleted
> keys back verbatim on unload, while the erase itself "succeeds" and
> reports a positive key count. Without this slot a caller can only guess
> from "nobody is nearby", and guessing wrong fails silently.
>
> @return 1 if all are loaded, 0 if at least one is not, -1 if the dimension
>         is unavailable.
>
> Pure append: PIER_ABI_VERSION is unchanged, struct_size is the gate.

覆盖 [min..max] 的区块当前是否都已加载到内存里。

这是 `level_delete_chunk_keys` 的配套槽位：删除存档键只对未加载的区块有效。已加载的区块活在内存里，卸载时会把删掉的键原样写回，而删除本身显示「成功」，还报告了一个正数的键数。没有这个槽位，调用方只能凭「附近没人」去猜，猜错了也不会有任何提示。

返回 1 表示全部已加载，0 表示至少有一个没加载，维度不可用时返回 -1。

纯追加：`PIER_ABI_VERSION` 不变，由 `struct_size` 把关。

## 6688f12d55

>
> Delete one chunk-category key, verbatim.
>
> Companion to level_chunk_keys. The key's content is not interpreted:
> whatever is passed is what gets deleted, which is exactly why it is safe,
> since it need not understand the subchunk format.

原样删除一个区块类的键。

这是 `level_chunk_keys` 的配套槽位。键的内容不会被解读：传进来什么就删除什么。它安全也正是因为这一点，它不需要理解子区块的格式。

## 5bcc2aa08f

>
> Set the biome over an area.
>
> Applied per whole column, so no y is taken: setBiome3d works per y, but
> Bedrock stores biomes per column. biome is a biome name such as
> "minecraft:plains".
>
> Returns how many columns were set. 0 means none were, either because the
> chunks are not loaded or because the name was not recognized.

设置一片区域的生物群系。

按整列设置，所以不接收 y：`setBiome3d` 按 y 设置，但基岩版按列存储生物群系。`biome` 是生物群系名，例如 `"minecraft:plains"`。

返回设置了多少列。返回 0 表示一列都没设置，原因可能是区块没有加载，也可能是名字认不出来。

## d8eef8bcff

>
> As scan_region for blocks, but each distinct block state is serialized
> once through the palette sink and every cell reports only an index. A
> region of one million stone cells costs one SNBT serialization instead
> of one million. Entities are not covered; use scan_region with a null
> block sink for those. The same 2^24-cell limit applies. Server thread
> only. Returns false if the dimension is not ready or the region is too
> large.

和 `scan_region` 扫描方块的部分一样，但每种不同的方块状态只通过调色板回调序列化一次，每一格只报告一个索引。一百万格石头的区域只需要序列化一次 SNBT，不用一百万次。不包括实体；要实体请用 `scan_region`，方块回调传空。同样有 2^24 格的上限。只能在服务器线程调用。维度没有就绪或者区域太大时返回 false。

## 62de770c4b

> Replaces the seven natural spawning caps for one side of a dimension. Fractional engine
> caps are preserved. Refused while a mod owns an override for this pool.

替换一个维度中某一刷怪池的七项自然刷怪上限，保留浮点精度。若有模组持有该池的覆盖设置，拒绝写入。

## d0b2981514

> Applies selected entries of a seven-float spawning pool on dimension initialization and
> immediately if already loaded. Each bit selects one category. A zero mask restores the
> original caps, as does unloading the owning mod. A different owner is refused.

指定七项浮点刷怪上限中的部分项目，在维度初始化时应用；维度已加载时立即生效。掩码每一位选择一个类别。零掩码或卸载持有模组会恢复原值，其他模组不能接管。

## 633e40d86b

> world_get_num keys, read from the Weather object of one dimension. APPEND-ONLY.

world_get_num 的键，读自一个维度的 Weather 对象。只能追加。

## b17e6a6ad4

> Weather::mRainLevel, 0 for none to 1 for full rain

`Weather::mRainLevel`，0 表示无雨，1 表示满雨

## 900f9ee1e2

> Weather::mTargetRainLevel, the level rain moves toward

`Weather::mTargetRainLevel`，降雨正在趋向的强度

## c6c4fc0abc

> Weather::mLightningLevel, 0 for none to 1 for a storm

`Weather::mLightningLevel`，0 表示无雷暴，1 表示雷暴

## 115022ab0c

> Weather::mTargetLightningLevel

`Weather::mTargetLightningLevel`

## 161f281e8e

> Weather::mFogLevel

`Weather::mFogLevel`

## 04cb3e7b3b

> Weather::mSkyFlashTime, ticks left of a lightning flash

`Weather::mSkyFlashTime`，闪电闪光剩余的刻数

## 48b90f927e

> Weather::mTick

`Weather::mTick`

## 0d89f2f2de

> Bulk world editing, appended and struct_size-gated.

批量编辑世界，追加的槽位，受 `struct_size` 约束

## b9e041eb1c

> Native write paths that bypass the console-command route used by
> set_block (`execute in <dim> run setblock…`). With these, block
> states come from structured NBT instead of command-string splicing,
> block entities can be written back, and entities can be respawned from
> saved NBT — all via existing engine entry points.
>
> update_flags is a bitmask: 1 = notify neighbours, 2 = sync client,
> 3 = both (equivalent to /setblock), 0 = neither (fastest for bulk
> fills, but the caller must resync afterwards). Server thread only.

原生的写入路径，绕开 `set_block` 所用的控制台命令那条路（`execute in <dim> run setblock…`）。有了这些槽位，方块状态来自结构化的 NBT，不用拼接命令字符串；方块实体可以写回；实体可以从保存的 NBT 重新生成。全部通过引擎现有的入口完成。

`update_flags` 是一个位掩码：1 = 通知相邻方块，2 = 同步给客户端，3 = 两者都要（等同于 `/setblock`），0 = 都不要（批量填充最快，但调用方之后必须自己重新同步）。只能在服务器线程调用。

## 7991a1c406

>
> Writes many cells in one call. palette holds palette_count block specs,
> each resolved once; every cell names one by index. A cell whose index is
> out of range, or whose block did not resolve, is skipped and counted in
> the return value's complement. Returns the number of cells written, or -1
> if the dimension is not ready or a pointer is null with a non-zero count.
> Server thread only.

一次调用写入很多格。`palette` 里有 `palette_count` 个方块描述，每个只解析一次；每一格用索引指定其中一个。索引越界或方块解析失败的格子会被跳过，它们的数量就是总格数减去返回值。返回写入的格子数；维度没有就绪，或者数量不为零而指针为空时返回 -1。只能在服务器线程调用。

## c415da035f

> §B player management

§B 玩家管理

## a116f7255e

> Titles

标题

## 9be44b0e4c

> `PACT_SET_TITLE` (player_action opcode 6) reaches the client by running
> the console command `title "<name>" title <text>`. Three things are
> wrong with that and none of them are theoretical:
>   - the text is pasted into a command line unquoted, so a plot named
>     `He said "hi"` truncates the command;
>   - `title`'s text parameter is a `message`, which expands selectors —
>     a plot named `@e` is a command injection, not a name;
>   - `/title` has no way to set fade/stay for the same call, so timing is
>     whatever the client last stored.
> This slot builds a real SetTitlePacket instead. No wire format crosses
> the FFI (the packet is constructed field-by-field on this side), so it
> survives protocol bumps the way `spawn_particle_for` does.
>
> `type` is SetTitlePacketPayload::TitleType:
>   0 Clear · 1 Reset · 2 Title · 3 Subtitle · 4 Actionbar · 5 Times
> The TextObject variants (6..8) need a ResolvedTextObject and are refused.
> `text` is ignored for Clear/Reset/Times.
>
> Durations are in TICKS. For 2/3/4, when all three are >= 0 a Times
> packet is sent first so the timing is deterministic rather than
> inherited from whatever the client last stored; pass -1 for all three to
> keep the client's current timing. Mixing (-1 with >=0) is refused rather
> than guessed at — a half-specified duration set has no sane meaning.
> Server thread only.

`PACT_SET_TITLE`（`player_action` 的第 6 号操作）是通过执行控制台命令 `title "<name>" title <text>` 送到客户端的。这样做有三个问题，三个都会真的发生：

- 文本不加引号就拼进命令行，名叫 `He said "hi"` 的地皮会把命令截断；
- `title` 的文本参数类型是 `message`，会展开选择器，名叫 `@e` 的地皮就成了一次命令注入；
- `/title` 没法在同一次调用里设置淡入和停留时间，计时用的是客户端上一次存下的值。

这个槽位改为构造一个真正的 `SetTitlePacket`。没有任何线上格式跨过 FFI（数据包在这一侧逐个字段构造），所以它和 `spawn_particle_for` 一样，协议升级以后照样能用。

`type` 是 `SetTitlePacketPayload::TitleType`：0 Clear · 1 Reset · 2 Title · 3 Subtitle · 4 Actionbar · 5 Times。TextObject 的几种变体（6 到 8）需要 `ResolvedTextObject`，会被拒绝。Clear、Reset、Times 忽略 `text`。

时长的单位是**刻**。对 2、3、4，三个时长都 >= 0 时会先发一个 Times 包，计时是确定的，不沿用客户端上一次存下的值；三个都传 -1 则保留客户端当前的计时。混着传（有的是 -1，有的 >= 0）会被拒绝，不去猜：只指定一部分的时长没有合理的含义。只能在服务器线程调用。

## 958c15a214

> Commands as a player

以玩家身份执行命令

## a9ef8ef453

> The four *_get_num slots share one convention. The return is whether the host has
>  an answer, and *out is the answer; a false leaves *out untouched.
>
>  False and "the value is zero" are different results and a caller must not collapse
>  them (contract §5.2). False has two causes it does not distinguish: the subject was
>  not found, and the property is one this engine version does not expose. Neither is
>  an error the host logs, because a caller polling a property it cannot read would
>  fill the log with it; the list of properties that always answer false on a given
>  version is in CHANGELOG.md under the release.

四个 `*_get_num` 槽位遵守同一个约定。返回值表示宿主有没有答案，`*out` 是答案；返回 false 时 `*out` 不会被改动。

false 和「值为零」是两种结果，调用方不能把它们合成一种（契约 §5.2）。false 有两个原因，宿主不加区分：对象没找到，或者这个属性在当前引擎版本上取不到。这两种情况宿主都不记日志，因为调用方轮询一个读不到的属性会把日志写满；在某个版本上总是回答 false 的属性，列在 CHANGELOG.md 里那个版本的条目下。

## dfe1b76240

>
> This player's connection id — the same number packet interceptors see
> in the packet context.
>
> A packet callback has only conn_id, not a player, so per-player rewriting
> of outbound packets is impossible without this: locking the sky color
> needs the dimension of the person on that connection, which needs to know
> who they are.
>
> The alternative is to periodically send packets that override the
> server's, and that is wrong: the server sends real time while the mod
> sends locked time, the two kinds interleave, and the client's sky flickers
> between them. Rewriting is correct, and rewriting needs this slot.
>
> @return the connection id; 0 if the player is offline or their network
>         identifier is unavailable.
>
> Pure append: PIER_ABI_VERSION is unchanged, struct_size is the gate.

这名玩家的连接 id，和数据包拦截器在数据包上下文里看到的是同一个数。

数据包回调手里只有 `conn_id`，没有玩家，所以没有这个槽位就没法按玩家改写发出的数据包。比如锁定天空的颜色，需要知道这个连接上的人在哪个维度，也就需要知道这个人是谁。

另一种做法是定时发包覆盖服务器发出的包，这样做是错的：服务器发的是真实时间，模组发的是锁定的时间，两种包交错到达，客户端的天空就在两者之间闪烁。正确的做法是改写，而改写需要这个槽位。

返回连接 id；玩家不在线，或者拿不到它的网络标识时返回 0。

纯追加：`PIER_ABI_VERSION` 不变，由 `struct_size` 把关。

## e30bfe9e66

> Runs one command as an online player and collects what it printed through `sink`, the
>  way execute_command does for the console. Server thread only.
>
>  The player is the origin of the command: `@s` is the player, relative coordinates
>  are the player's position, and the permission level the engine sees is the player's
>  own, not the console's. `cmd` is the command without the slash; one leading slash
>  is accepted and dropped, since that is how a player types it.
>
>  `sink` is called once, with the success flag and the output text, whether the
>  command succeeded or the engine refused it; a null `sink` discards the output.
>  Returns false, and sinks nothing, when the player is not online or the level is
>  not ready: the host did not run the command, which is not the same as the command
>  failing.

以一个在线玩家的身份运行一条命令，并通过 `sink` 收集它输出的内容，做法和 `execute_command` 对控制台所做的一样。只能在服务器线程调用。

命令的来源是这个玩家：`@s` 是他，相对坐标是他的位置，引擎看到的权限等级是他自己的，不是控制台的。`cmd` 是不带斜杠的命令；开头的一个斜杠会被接受并去掉，因为玩家就是这样输入的。

`sink` 只调用一次，带着成功标志和输出文字，命令成功或被引擎拒绝都一样；`sink` 为空则丢弃输出。玩家不在线或世界还没就绪时返回 false，并且不调用 `sink`：这表示宿主没有运行命令，和命令执行失败不是一回事。

## 52f789bb05

> player_get_num / player_set_num keys. (G)=get-only, (S)=settable.

`player_get_num` / `player_set_num` 的键。(G) 表示只能读，(S) 表示可以写。

## b4d90fec58

> player_get_str keys.

`player_get_str` 的键。

## 2cf86b033c

>
> player_action verbs.  Args are (sarg, a, b, c); unused args are ignored.
> `out` (when non-NULL) receives a result string where noted.

`player_action` 的动作。参数是 (sarg, a, b, c)，用不到的参数会被忽略。注明了有结果的动作，`out`（不为 NULL 时）会收到一个结果字符串。

## d9af4d1d26

> Enumerate live actors; dim = -1 for all dimensions.

列出活着的实体；`dim` 为 -1 表示所有维度。

## 5ef9bd9ddf

> actor_get_num / actor_set_num keys. (S)=settable via actor_set_num.

`actor_get_num` / `actor_set_num` 的键。(S) 表示可以用 `actor_set_num` 写入。

## 3923d9ca63

> actor_get_str keys.

`actor_get_str` 的键。

## c8718ede66

> actor_action verbs. Args (sarg, a, b, c); `out` receives a result where noted.

`actor_action` 的动作。参数是 (sarg, a, b, c)；注明了有结果的动作，`out` 会收到结果。

## 15f2d7b1c0

> block_get_num keys.

`block_get_num` 的键。

## 631683cb52

> block_get_str keys.

`block_get_str` 的键。

## c30c77f60d

> block_action verbs.

`block_action` 的动作。

## 75316f8574

> Item: enchants, matching, NBT (dedicated fns)

物品：附魔、匹配、NBT（专用函数）

## 3c32ead52c

> Client-side container resync

让客户端重新同步容器

## fe549dbf5b

> `container_set_item` / `_clear` / `_add_item` all write through
> `Container::setItem`, which mutates the server's copy and sends nothing.
> The client keeps rendering whatever it last received, so a bulk rewrite
> (swapping a player's inventory on a cross-dimension teleport, say) looks
> like it did nothing until the player clicks a slot and forces a resync.
>
> Call this once after a batch of writes. Batching matters: this pushes
> the whole container, so calling it per-slot inside a loop is a packet
> storm for no benefit.

`container_set_item`、`_clear`、`_add_item` 都经 `Container::setItem` 写入，它只修改服务器上的副本，不发送任何东西。客户端继续显示它最后收到的内容，所以批量重写（比如跨维度传送时换掉玩家的物品栏）看起来像什么都没发生，直到玩家点一下某个格子，强制重新同步。

在一批写入之后调用一次这个槽位。要成批调用：它推送的是整个容器，在循环里每改一格调一次，只会发出大量数据包，没有任何好处。

## 019cc23042

>
> Every slot of a container in one call: the sink receives (slot, item SNBT)
> for each slot in order, empty slots included as an empty-item snapshot.
> One container resolution and one FFI crossing replace one of each per
> slot. Returns false if the container cannot be resolved. Server thread
> only.

一次调用读出容器的每一格：输出回调按顺序对每一格收到 (槽位, 物品 SNBT)，空格子也在内，给的是空物品的快照。解析一次容器、跨一次 FFI，代替原来每一格各一次。容器解析不出来时返回 false。只能在服务器线程调用。

## 4ab2fafe82

> Evaluates the tool definition against a concrete block and the supplied stack context on
> the server thread.

在服务器线程使用给定的物品堆上下文，计算工具定义针对目标方块的挖掘速度。

## 8d7018d118

> item_get_num keys (query a transient ItemStack rebuilt from SNBT).

`item_get_num` 的键（查询的是从 SNBT 临时重建的 `ItemStack`）。

## 4708fbf029

> item_get_str keys.

`item_get_str` 的键。

## b664ff1ee5

> item_transform ops: rebuild → mutate → serialize back (out = new SNBT).

`item_transform` 的操作：重建，修改，再序列化回去（`out` 收到新的 SNBT）。

## 2e099944a6

> sarg=name             ItemStackBase::setCustomName

`sarg` 为名字，调用 `ItemStackBase::setCustomName`

## 01fb168fdd

> narg=damage           ItemStackBase::setDamageValue

`narg` 为损耗值，调用 `ItemStackBase::setDamageValue`

## df0b238669

> narg=count            ItemStackBase::mCount

`narg` 为数量，写入 `ItemStackBase::mCount`

## c80e1bfcdc

> sarg=SNBT list ["l1","l2"]  ItemStackBase::setCustomLore

`sarg` 为 SNBT 列表 `["l1","l2"]`，调用 `ItemStackBase::setCustomLore`

## d2c776b519

> narg=0/1               ItemStackBase::setUnbreakable

`narg` 为 0 或 1，调用 `ItemStackBase::setUnbreakable`

## bcd1a19bf7

> narg=damage            ItemStackBase::hurtAndBreak

`narg` 为伤害值，调用 `ItemStackBase::hurtAndBreak`

## 1707cb5fd7

> narg=cost              ItemStackBase::setRepairCost

`narg` 为修复花费，调用 `ItemStackBase::setRepairCost`

## f2823cd6e1

> sarg="name:level"      saveEnchantsToUserData

`sarg` 为 `"name:level"`，经 `saveEnchantsToUserData` 写入

## 1f3d5a7eaa

> ItemStackBase::removeEnchants

调用 `ItemStackBase::removeEnchants`

## 6e5f27976c

> ItemStackBase::clearCustomLore

调用 `ItemStackBase::clearCustomLore`

## 7433556860

> ItemStackBase::resetHoverName

调用 `ItemStackBase::resetHoverName`

## e7117ba668

> sarg=SNBT list         ItemStackBase::setCanDestroy

`sarg` 为 SNBT 列表，调用 `ItemStackBase::setCanDestroy`

## 67a43c2495

> sarg=SNBT list         ItemStackBase::setCanPlaceOn

`sarg` 为 SNBT 列表，调用 `ItemStackBase::setCanPlaceOn`

## fc99e5aa46

> scoreboard_op verbs (args a=objective/slot, b=target, n=value).

`scoreboard_op` 的操作（参数：`a` 为计分项或显示位置，`b` 为目标，`n` 为数值）。

## 812fc52058

> a=name, b=display name → out "1"      Scoreboard::addObjective("dummy")

`a` 为名字，`b` 为显示名，输出 `"1"`，调用 `Scoreboard::addObjective("dummy")`

## 2e4a035028

> a=name                                Scoreboard::removeObjective

`a` 为名字，调用 `Scoreboard::removeObjective`

## 73575eed6f

> → out SNBT [{name,display},…]        Scoreboard::getObjectives

输出 SNBT `[{name,display},…]`，取自 `Scoreboard::getObjectives`

## d43de0e105

> a=objective, b=fake-player name → out value  Objective::getPlayerScore

`a` 为计分项，`b` 为虚拟玩家名，输出分数，取自 `Objective::getPlayerScore`

## 68466897b0

> a=objective, b=name, n=value          Scoreboard::modifyPlayerScore(Set)

`a` 为计分项，`b` 为名字，`n` 为数值，调用 `Scoreboard::modifyPlayerScore(Set)`

## da28cd7abb

> a=objective, b=name, n=value         … (Add)

`a` 为计分项，`b` 为名字，`n` 为数值，同上（Add）

## 8434709098

> a=objective, b=name, n=value         … (Subtract)

`a` 为计分项，`b` 为名字，`n` 为数值，同上（Subtract）

## 17c1e8453c

> a=objective, b=name                   Scoreboard::resetPlayerScore

`a` 为计分项，`b` 为名字，调用 `Scoreboard::resetPlayerScore`

## 24aeb81194

> a=slot("sidebar"/"list"/"belowname"), b=objective  setDisplayObjective

`a` 为显示位置（`"sidebar"`、`"list"` 或 `"belowname"`），`b` 为计分项，调用 `setDisplayObjective`

## b3251fe78a

> a=slot                                clearDisplayObjective

`a` 为显示位置，调用 `clearDisplayObjective`

## cb94d29fb7

> §G forms (async result callback)

§G 表单（异步的结果回调）

## bd63a6d867

>
> kind: 0=SimpleForm 1=CustomForm 2=ModalForm. form_snbt describes the
> form (see docs/api/gui). The callback fires once, on the server thread,
> and is muted if the mod is disabled before the player responds.

`kind`：0=SimpleForm，1=CustomForm，2=ModalForm。`form_snbt` 描述表单（见 docs/api/gui）。回调只触发一次，在服务器线程上；如果玩家回应之前模组被禁用了，回调会被屏蔽。

## 306913a099

>
> Form result callback. Invoked ONCE on the server thread when the player
> responds (or the form is cancelled). result_snbt:
>   cancelled       : {cancelled:1b, reason:N}
>   SimpleForm      : {button:N}
>   CustomForm      : {values:{<name>: string|double|int64…}}
>   ModalForm       : {button:"upper"|"lower"}
> Muted (never called) if the mod is disabled before the player responds.

表单的结果回调。玩家回应（或者表单被取消）时，在服务器线程上调用**一次**。`result_snbt` 的形状：

```text
cancelled       : {cancelled:1b, reason:N}
SimpleForm      : {button:N}
CustomForm      : {values:{<name>: string|double|int64…}}
ModalForm       : {button:"upper"|"lower"}
```

如果玩家回应之前模组被禁用了，回调会被屏蔽，不会被调用。

## e565d5cca4

> fmt: 0=disk little-endian, 1=network.

`fmt`：0=磁盘格式（小端），1=网络格式。

## ae9e3131d1

> Raw byte sink (binary NBT). Bytes valid only within the call frame.

原始字节的输出回调（二进制 NBT）。字节只在当前调用帧内有效。

## 9d9718825f

> Key/value sink (kvdb_iter). Views valid only within the call frame.

键值对的输出回调（`kvdb_iter`）。两个视图只在当前调用帧内有效。

## 6444adf4b1

> Opaque handle to an open key-value database owned by the loader.

指向一个已打开的键值数据库的不透明句柄，数据库归加载器所有。

## 59b3b9c503

> Money (appended)

经济（追加）

## 534a40d9e1

>
> Backed by LegacyMoney, which is delay-loaded. The whole family degrades
> rather than crashing when the backend is absent or disabled, returning
> each slot's failure value. The semantics below come from LegacyMoney's
> source, not from guesswork:
>
>   - Amounts are always non-negative. val < 0 is rejected by the backend
>     itself (the first check in LLMoney_Trans), and a negative set_money
>     fails because the balance cannot be reduced to that target.
>   - trans_money rejects from == to and applies the backend's configured
>     pay_tax: the payee receives val - val * pay_tax, not val. To hand
>     over the full amount, use add and reduce separately.
>   - set_money's money is a target balance; the backend turns it into a
>     single transfer internally.

由 LegacyMoney 提供，它是延迟加载的。后端不在或被禁用时，这一组槽位整体降级，不会崩溃，各自返回失败值。下面的语义取自 LegacyMoney 的源码，没有一条是猜的：

- 金额总是非负的。`val < 0` 由后端自己拒绝（`LLMoney_Trans` 的第一项检查）；`set_money` 传负数会失败，因为余额不可能减到那个目标值。
- `trans_money` 拒绝 `from == to`，并按后端配置的 `pay_tax` 扣税：收款方收到的是 `val - val * pay_tax`，不是 `val`。要转出全额，请分别加钱和减钱。
- `set_money` 的 `money` 是目标余额；后端在内部把它变成一笔转账。

## 9102e82c2b

> Register a before callback, which may veto. Several mods may each register
>  one without overwriting the others, and registering the same function
>  pointer twice is idempotent. The loader attributes each callback to its
>  module and removes it when that mod unloads; LegacyMoney itself has no
>  unregister interface, so this bookkeeping is the loader's. A callback
>  outside every loaded pier mod cannot be attributed: that is logged at
>  registration, and such a callback stays until the process exits. Registration
>  does not require the backend to be ready yet: the loader installs the
>  forwarding trampoline once it becomes available.

注册一个变动前的回调，它可以否决这次变动。多个模组可以各注册一个，互不覆盖；同一个函数指针注册两次只算一次。加载器把每个回调记在它所在的模块名下，那个模组卸载时就移除它；LegacyMoney 自己没有注销接口，所以这份记录由加载器负责。不在任何已加载的 Pier 模组里的回调无法归属：注册时会记一条日志，这样的回调一直留到进程退出。注册时不要求后端已经就绪：后端可用以后，加载器才装上转发用的跳板函数。

## f9846790c2

> As above, but invoked after the change has happened; the return value is
>  ignored.

同上，但在变动发生之后调用；返回值会被忽略。

## 14b66a8d8e

>
> legacymoney event callback. Return false to veto the change; only the before
> callback's return value is honoured, an after callback's is ignored.
>
> from and to are less obvious than their names suggest. This is LegacyMoney's
> own shape, forwarded as-is rather than "corrected":
>
>   - PIER_MONEY_TRANS: from is the payer, to the payee, both non-empty.
>   - PIER_MONEY_ADD / REDUCE / SET: from is always the empty string and to is
>     the xuid being operated on, including for REDUCE, where the money is
>     taken from to. To learn whose balance changed, always read to.
>
> value is the delta for ADD, REDUCE and TRANS, and the target balance (not a
> delta) for SET.
>
> Every mod's callback is invoked; an earlier veto does not skip the rest, so
> the outcome does not depend on registration order. The change is vetoed if
> any callback returns false.

LegacyMoney 的事件回调。返回 false 否决这次变动；只有变动前回调的返回值有效，变动后回调的返回值会被忽略。

`from` 和 `to` 的含义没有名字看起来那么直白。这是 LegacyMoney 自己的形状，原样转发，没有做「修正」：

- `PIER_MONEY_TRANS`：`from` 是付款方，`to` 是收款方，两者都不为空。
- `PIER_MONEY_ADD` / `REDUCE` / `SET`：`from` 总是空字符串，`to` 是被操作的 xuid；`REDUCE` 也是这样，钱是从 `to` 那里扣的。想知道谁的余额变了，一律读 `to`。

`value` 在 ADD、REDUCE 和 TRANS 时是变化量，在 SET 时是目标余额（不是变化量）。

每个模组的回调都会被调用；前面的否决不会跳过后面的回调，所以结果和注册顺序无关。只要有一个回调返回 false，这次变动就被否决。

## 072476257f

> legacymoney event types, used by the server-side economy capability.

LegacyMoney 的事件类型，供服务器侧的经济能力使用。

## 6acb2f37b2

> Packet interception, appended and struct_size-gated.

数据包拦截，追加的槽位，受 `struct_size` 约束

## 0db279fd23

> Raw wire-format interception in both directions. This is the primitive
> `send_packet` could not provide: it observes and rewrites bytes that
> already exist, instead of manufacturing new ones.
>
> Delivery unit is exactly ONE packet — the leading unsigned-varint
> header followed by the packet body. Batching and compression live
> further down the peer chain (BatchedNetworkPeer splits inbound batches
> and re-batches outbound ones), so a callback never sees a batch and
> never has to produce a length prefix.
>
> The bridge decodes the header: `packet_id` is its low 10 bits,
> `sender_sub_id` / `target_sub_id` the two 2-bit fields above it, and
> `body`/`body_len` point PAST the header. A REPLACE verdict supplies a
> new BODY only; the bridge re-encodes the header from `edit`, so a
> rewrite never reproduces varint framing and packet-id remapping is a
> field assignment rather than a byte-surgery exercise.
>
> Dispatch chains: with several subscribers, each one sees the output of
> the previous, in registration order. The first DROP wins and the rest
> are skipped. Subscriber lists are snapshotted before dispatch, so a
> callback may register or unregister (including itself) safely.
>
> Threading — read this before touching game state. Inbound callbacks run
> wherever the connection is pumped and outbound ones wherever the send
> originates. In practice that is the server thread, but async flush
> means it is not guaranteed. Treat these as "not necessarily the game
> thread": a handler stays short, guards its own state, and routes anything
> that touches the world through `schedule`.
>
> Detours install lazily on the first subscriber and are never unpatched
> (an unsubscribe can arrive from inside the hooked function). With no
> subscribers the hook bodies fast-path straight to origin.

双向拦截原始的线上格式。这是 `send_packet` 做不到的：它观察并改写已经存在的字节，不制造新的字节。

传递的单位正好是**一个**数据包：开头是无符号变长整数的包头，后面跟着包体。分批和压缩在对端链更下层（`BatchedNetworkPeer` 拆开收到的批次，把发出的包重新分批），所以回调永远看不到一批数据包，也永远不需要自己写长度前缀。

bridge 负责解码包头：`packet_id` 是它的低 10 位，`sender_sub_id` / `target_sub_id` 是再往上的两个 2 位字段，`body`/`body_len` 指向包头**之后**的位置。REPLACE 只提供新的**包体**；bridge 根据 `edit` 重新编码包头，所以改写时不需要重新拼变长整数的帧，改数据包 id 也只是给一个字段赋值，不需要去改字节。

分发是链式的：有多个订阅者时，按注册顺序，每一个看到的是前一个的输出。第一个 DROP 生效，后面的被跳过。分发前会给订阅者列表拍一个快照，所以回调里可以安全地注册或注销（包括注销自己）。

线程：碰游戏状态之前请先读这一段。收到的包，回调在连接被泵送的地方运行；发出的包，回调在发送发起的地方运行。实际上通常是服务器线程，但有异步刷新，所以并不保证。请把它们当作「不一定在游戏线程上」：处理函数要短，自己保护自己的状态，凡是碰世界的操作都通过 `schedule` 转过去。

钩子在出现第一个订阅者时才安装，之后永不卸下（注销可能发生在被钩住的函数内部）。没有订阅者时，钩子函数直接快速转到原函数。

## 95ff807957

> Appended: packet interception filtered by id

追加：按 id 过滤的数据包拦截

## 26084fddd7

>
> Register a raw packet interceptor.
> `dir_mask` is PIER_PKT_MASK_INBOUND | PIER_PKT_MASK_OUTBOUND (a
> zero mask registers nothing and returns NULL). Returns NULL on failure.

注册一个原始数据包拦截器。`dir_mask` 是 `PIER_PKT_MASK_INBOUND | PIER_PKT_MASK_OUTBOUND` 的组合（为 0 时什么都不注册，返回 NULL）。失败时返回 NULL。

## 1c7a347ae3

>
> Register a connection open/close observer. Returns NULL on failure.
> The close notification is the only reliable signal for dropping
> per-connection state: a connection that never finishes the login
> handshake never becomes a Player, so no player event covers it.

注册一个观察连接打开和关闭的回调。失败时返回 NULL。关闭通知是丢弃按连接保存的状态时唯一可靠的信号：没有完成登录握手的连接永远不会成为 Player，任何玩家事件都覆盖不到它。

## 54e03a8d79

>
> As packet_hook_register, but the callback fires only for the listed packet
> ids (MinecraftPacketIds values, 0..1023). packet_hook_register subscribes
> to every id and therefore costs one callback per packet in that direction,
> chunk data included; a mod watching a few ids should use this slot, since
> a packet no subscriber listed is passed through before any lock is taken.
> An empty list, or one whose ids are all out of range, is refused. The same
> unregister slot applies. Any thread.

和 `packet_hook_register` 一样，但回调只对列出的数据包 id（`MinecraftPacketIds` 的值，0 到 1023）触发。`packet_hook_register` 订阅所有 id，那个方向上每个数据包都要调用一次回调，区块数据也算在内；只关心几个 id 的模组应当用这个槽位，因为没有任何订阅者列出的数据包，会在加锁之前直接放行。列表为空，或者所有 id 都超出范围时会被拒绝。注销用同一个槽位。可以在任何线程调用。

## 0d7f808993

>
> One intercepted packet. Every pointer inside is borrowed and valid only for
> the duration of the callback. Anything kept past it must be copied.

一个被拦截的数据包。里面的每个指针都是借来的，只在回调期间有效。回调之后还要用的东西必须复制一份。

## fb02923ce7

>
> Mutable header fields, pre-filled from the event. Assignments here only take
> effect when the callback returns PIER_PKT_REPLACE.

可以修改的包头字段，预先填好了事件里的值。只有回调返回 `PIER_PKT_REPLACE` 时，这里的赋值才生效。

## 963db0b9f8

> Drop via packet_hook_unregister / packet_conn_hook_unregister.

用 `packet_hook_unregister` / `packet_conn_hook_unregister` 释放。

## 6590543bfa

>
> Packet interceptor. To rewrite, call `replace(replace_ctx, bytes, len)` with
> the NEW BODY (header excluded) and return PIER_PKT_REPLACE. Calling
> `replace` more than once keeps the last body; returning REPLACE without ever
> calling it means "empty body".

数据包拦截器。要改写，就用**新的包体**（不含包头）调用 `replace(replace_ctx, bytes, len)`，并返回 `PIER_PKT_REPLACE`。多次调用 `replace`，以最后一次的包体为准；返回 REPLACE 却一次都没调用 `replace`，表示「包体为空」。

## feb8c43372

> Connection lifecycle: `opened` is true on accept, false on close.

连接的生命周期：接受连接时 `opened` 为 true，关闭时为 false。

## 1cac9ac44d

> PierPacketEvent::direction, and the bit positions used by dir_mask.

`PierPacketEvent::direction` 的取值，也是 `dir_mask` 用到的位的位置。

## 8c3b8a3e0b

> client -> server

客户端 -> 服务器

## 4e578ac34d

> server -> client

服务器 -> 客户端

## ddc15f6889

> PierPacketCb return value. Anything else is treated as PASS.

`PierPacketCb` 的返回值。其他任何值都按 PASS 处理。

## 03f439eb1d

> forward unchanged; `replace` output ignored

原样转发；`replace` 的输出被忽略

## ddabbbeb94

> forward the body handed to `replace`

转发交给 `replace` 的包体

## d76a2cbcca

> swallow the packet entirely

整个吞掉这个数据包

## 047faf9566

> Capability group: client (client_*). All NULL on a server host.

能力组：客户端（`client_*`）。在服务器宿主上全部为 NULL

## 68b6f31df3

> Two capability groups follow, client and dimensions. They are unconditionally
> present in the layout; when the capability package was not built into the
> host, their slots are NULL (see the file header). New slots still go at the
> real end of the struct, never inside a capability group.
>
> Every callback fires on the client thread.

后面是两个能力组：客户端和维度。它们在布局里无条件存在；宿主没有编入对应的能力包时，它们的槽位为 NULL（见文件头）。新槽位仍然加在结构体真正的末尾，永远不加在能力组中间。

所有回调都在客户端线程上触发。

## e31aa963d4

> Client capability group, continued. NULL on a server host, like client_* above;

客户端能力组（续）。和上面的 client_* 一样，在服务端宿主上为 NULL；

## 1bd9e4d0a3

> these sit here because a slot only ever goes at the end. Client thread only.

放在这里是因为槽位只会追加在末尾。只能在客户端线程调用。

## 57332c8a0b

> Client capability group, options. NULL on a server host. Client thread only. An

客户端能力组：选项。在服务端宿主上为 NULL，只能在客户端线程调用。

## 821113f214

> option is addressed by the key options.txt stores it under, and its value travels in
> the text form options.txt holds. The engine declares no names for OptionID, so each
> call walks the ids the registry reports valid.

选项用 options.txt 保存它时所用的键来指定，值以 options.txt 中的文本形式传递。引擎没有为 OptionID 声明任何名字，所以每次调用都会遍历注册表报告为有效的那些 id。

## 00d773eb9a

> Register a key binding via ll::input::KeyRegistry::getOrCreateKey.
>  Returns NULL on failure. The handle is owned by the caller; drop with
>  client_unregister_key. down_cb/up_cb fire on the client thread.

通过 `ll::input::KeyRegistry::getOrCreateKey` 注册一个按键绑定。失败时返回 NULL。句柄归调用方所有，用 `client_unregister_key` 释放。`down_cb`/`up_cb` 在客户端线程上触发。

## 1f2d00c389

> Feeds every option to `sink`, one (key, value) pair each, as Option::save writes
>  them. An option that stores several keys, such as one value per input mode, feeds
>  each. Returns false for a null sink or a client that has no instance yet.

把每个选项逐个交给 `sink`，每个 (key, value) 对调用一次，内容与 Option::save 写出的相同。保存多个键的选项（例如每种输入方式各一个值）会把每个键都交出来。sink 为空或者客户端还没有实例时返回 false。

## 8e8465e27e

> Uses the local client registry with the arguments and return value of
> register_command. Client thread.

使用本地客户端注册器，参数和返回值与 register_command 相同。在客户端线程调用。

## bfb0d8c16b

> Uses the local client registry with the arguments and return value of
> register_command_ex. Client thread.

使用本地客户端注册器，参数和返回值与 register_command_ex 相同。在客户端线程调用。

## 6281a3d563

> Opaque handle to a registered key binding owned by the loader's
> ll::input::KeyRegistry. Drop via client_unregister_key.

指向一个已注册按键绑定的不透明句柄，绑定归加载器的 `ll::input::KeyRegistry` 所有。用 `client_unregister_key` 释放。

## 8f0562c34a

> Key action: 0 = released (up), 1 = pressed (down).
> Mirrors ll::event::KeyInputEvent::Action.

按键动作：0 = 松开（up），1 = 按下（down）。对应 `ll::event::KeyInputEvent::Action`。

## 2fe30a04f9

> Focus impact level: 0=Neutral 1=ActivateFocus 2=DeactivateFocus.
> Mirrors ::FocusImpact.

焦点影响级别：0=Neutral，1=ActivateFocus，2=DeactivateFocus。对应 `::FocusImpact`。

## 695caeac6d

> Callback for key press/release events. Runs on the client thread.
>  user   — pointer passed to client_register_key
>  action — 0=released 1=pressed (see PierKeyAction)
>  impact — current focus impact (see PierFocusImpact)

按键按下和松开事件的回调，在客户端线程上运行。

- `user`：传给 `client_register_key` 的指针
- `action`：0=松开，1=按下（见 `PierKeyAction`）
- `impact`：当前的焦点影响（见 `PierFocusImpact`）

## fca60a126e

> client_get_num keys. Each value is read from this client's own state, so on a
>  remote server it describes what this client sees. APPEND-ONLY, like every key
>  enumeration in this file; an unknown key makes the call return false. Keys 0 to 5
>  and 13 to 27 read the local player and fail while the client is not in a world.

client_get_num 的键。每个值都读自这个客户端自身的状态，所以连接远程服务器时，它描述的是这个客户端看到的情况。只能追加，和本文件中所有键枚举一样；未知的键会让调用返回 false。键 0 到 5 以及 13 到 27 读取本地玩家，客户端不在世界里时会失败。

## ae1d444dbb

> client_get_str keys.

client_get_str 的键。

## 2b7b932bf9

> client_action verbs. Args are (sarg, a, b, c); unused args are ignored. The text
>  verbs write to this client's HUD only and send nothing to a server.

client_action 的动作。参数为 (sarg, a, b, c)，用不到的参数会被忽略。文本类动作只写到这个客户端的 HUD，不会向服务器发送任何东西。

## 1828f6f93e

> Native escape hatch (native_*); its section near the top of this file is the

原生逃生口（native_*）；契约是本文件靠前位置它的那一节。

## b370db2a30

> contract. Filled on every host. While config.json leaves native_detour off, each
> slot but native_enabled answers PIER_NATIVE_DISABLED. Call them on the thread the
> host calls the mod on: the server thread, or the client thread on a client host.
> Every `out` is set to NULL or 0 first and written on PIER_NATIVE_OK only.

每个宿主都会填充这一组。config.json 没有打开 native_detour 时，除 native_enabled 外的每个槽位都返回 PIER_NATIVE_DISABLED。请在宿主调用模组的那个线程上调用它们：服务端线程，或者客户端宿主上的客户端线程。每个 `out` 都会先被置为 NULL 或 0，只有返回 PIER_NATIVE_OK 时才写入结果。

## 11cd88a752

> The address of an engine function by its decorated symbol name, through the
>  host's own resolution, ll::memory::SymbolView::resolve.

按修饰后的符号名得到一个引擎函数的地址，使用宿主自己的解析，即 ll::memory::SymbolView::resolve。

## 011fc2557f

> The first match of a byte pattern in the engine executable. `pattern` is tokens
>  separated by spaces, each two hexadecimal digits or a wildcard written "?" or
>  "??", such as "48 8B ?? 08". A token of any other shape refuses the call; it is
>  never read as a byte.

字节特征码在引擎可执行文件中的第一个匹配。`pattern` 是用空格分隔的记号，每个记号是两位十六进制数，或者写作 "?" 或 "??" 的通配符，例如 "48 8B ?? 08"。出现其他形状的记号时拒绝调用，绝不会把它当作一个字节来读。

## 23e5aad742

> An export of a module already loaded into the process, through GetModuleHandle
>  and GetProcAddress. An empty `module` names the engine executable. LeviLamina's
>  own API is reached this way, as an export of LeviLamina.dll under its decorated
>  name. The host never loads a module for this call.

进程中已加载模块的一个导出，通过 GetModuleHandle 和 GetProcAddress 取得。`module` 为空表示引擎可执行文件。LeviLamina 自身的 API 就通过这种方式取得，它是 LeviLamina.dll 以修饰名导出的符号。这个调用绝不会让宿主加载模块。

## 9ea709a261

> The address of one engine service object, `kind` a PIER_NATIVE_OBJ_* value.
>  PIER_NATIVE_NOT_FOUND while the object does not exist, as the level before a world
>  loads, and for a client-only kind on a server host.

一个引擎服务对象的地址，`kind` 取 PIER_NATIVE_OBJ_* 之一。对象不存在时（例如世界加载前的 level），以及在服务端宿主上请求仅客户端的种类时，返回 PIER_NATIVE_NOT_FOUND。

## 94ce4cb404

> The Player object of an online player, resolved like every other selector.

在线玩家的 Player 对象，解析方式和其他选择器相同。

## 6cd73b96f2

> The Dimension object of a dimension id, custom dimensions included. A custom
>  dimension the engine has not built yet is built by this call, the same as a block
>  write into it would build it.

维度 id 对应的 Dimension 对象，包括自定义维度。引擎尚未构建的自定义维度会由这个调用构建，就像向它写入一个方块时会构建它一样。

## 100baac881

> The BlockSource of a dimension id, under the same rule as native_dimension.

维度 id 对应的 BlockSource，规则与 native_dimension 相同。

## 39cf1a14c9

> Installs a native detour on `target` through ll::memory::hook.
>
>  `detour` must have the exact signature and calling convention of `target`, which
>  the host cannot check. `priority` is 0 highest to 400 lowest with 200 normal, the
>  values of ll::memory::HookPriority; a value outside 0..400 refuses the call. On
>  PIER_NATIVE_OK *out_original receives the address through which the detour calls
>  the next detour or the engine, and *out_id the id native_hook_remove takes.
>
>  The host records which mod installed what. When a mod unloads, every detour it
>  still holds is removed before its dll is unmapped. A call already running inside
>  a detour on another thread is not waited for, so a mod unloaded at runtime removes
>  its detours itself first or keeps them off other threads. One (target, detour)
>  pair installs once; a second install of the same pair is refused.

通过 ll::memory::hook 在 `target` 上安装一个原生 detour。

`detour` 必须与 `target` 的签名和调用约定完全一致，宿主无法检查这一点。`priority` 从最高的 0 到最低的 400，200 为普通，取值与 ll::memory::HookPriority 相同；超出 0..400 的值会被拒绝。返回 PIER_NATIVE_OK 时，*out_original 得到 detour 用来调用下一个 detour 或引擎的地址，*out_id 得到 native_hook_remove 使用的 id。

宿主会记录哪个模组安装了什么。模组卸载时，它仍持有的每个 detour 都会在它的 dll 被卸载前移除。已经在其他线程上进入 detour 的调用不会被等待，因此运行时会被卸载的模组要么先自行移除 detour，要么不让 detour 在其他线程上运行。同一对 (target, detour) 只能安装一次，第二次安装会被拒绝。

## 80145d7f29

> native_object kinds.

native_object 的种类。

## d759d6c356

> ll::service::getMinecraft

ll::service::getMinecraft

## 89e520e5c3

> ll::service::getLevel

ll::service::getLevel

## a8cc2f38c1

> ll::service::getServerNetworkHandler

ll::service::getServerNetworkHandler

## 5d773d63d1

> ll::service::getServerInstance

ll::service::getServerInstance

## c6f3f6a0ef

> ll::service::getCommandRegistry

ll::service::getCommandRegistry

## a385783509

> ll::service::getNetworkSystem

ll::service::getNetworkSystem

## 224a8d1cb8

> ll::service::getDBStorage

ll::service::getDBStorage

## a5b5afde75

> ll::service::getClientInstance, client hosts

ll::service::getClientInstance，仅客户端宿主

## bd1bb17e50

> ll::service::getMultiPlayerLevel, client hosts:
> the level the client renders

ll::service::getMultiPlayerLevel，仅客户端宿主：客户端渲染的那个 level

## d2fd74cc79

> native_* return codes.

native_* 的返回码。

## 341d812f70

> done; the outputs are written

完成；输出已写入

## 6312473ea0

> config.json of the host does not set native_detour to true

宿主的 config.json 没有把 native_detour 设为 true

## 4e857cd386

> no such symbol, pattern match, export, object or actor now

目前没有这样的符号、特征码匹配、导出、对象或实体

## f03cccfb84

> a null or malformed argument, an unknown kind, a foreign id

参数为空或格式错误、种类未知、或者 id 不属于这个模组

## 61b87c541e

> the engine-side call failed: a detour that did not install

引擎侧的调用失败：例如 detour 没能安装

## a2117b399a

> Capability group: custom dimensions (md_*). All NULL when pier-dimensions

能力组：自定义维度（`md_*`），宿主没有编入 pier-dimensions 时全部为 NULL

## 2257e43e02

> was not built into the host.

宿主没有编入 pier-dimensions 时，这一组槽位全部为 NULL。

## 65fbb4374f

> Plot-boundary confinement

地皮边界的约束

## 4bf7be6be7

> Backing store for PIER_DIMRULE_PISTON_CROSS_CELL and
> PIER_DIMRULE_ENTITY_CROSS_CELL. Those two rules ask "are these two
> columns in the same plot?", and the answer needs the grid geometry plus
> the merge markers. The question is asked from
> `PistonBlockActor::_checkAttachedBlocks` and `Actor::move` — engine tick
> paths, hundreds of calls a second — so the data is pushed here once and
> read natively rather than queried back across the FFI.
>
> The ownership rule implemented on the loader side mirrors the plugin's
> own `owning_plot`: a seam between two merged plots counts as plot, a
> junction counts as plot only when all four surrounding edges are merged.
> Divergence does not show up as "one column judged wrong" — it shows up as
> an owner who can place a block by hand on their merged plot but whose
> piston refuses to push there. Server thread only.

为 `PIER_DIMRULE_PISTON_CROSS_CELL` 和 `PIER_DIMRULE_ENTITY_CROSS_CELL` 提供数据。这两条规则要回答「这两列在不在同一块地皮里」，答案需要网格的几何形状，再加上合并标记。这个问题是在 `PistonBlockActor::_checkAttachedBlocks` 和 `Actor::move` 里提出的，都在引擎的刻路径上，每秒几百次调用，所以数据一次推送到这里，在原生代码里读取，不跨 FFI 回头查询。

加载器一侧实现的归属规则和插件自己的 `owning_plot` 一致：两块已合并的地皮之间的接缝算地皮；交叉口只有四周的边都合并了才算地皮。两边规则不一致时，表现出来的不会是「某一列判断错了」：地皮主人能在自己合并后的地皮上手动放方块，活塞却拒绝推到那里。只能在服务器线程调用。

## 189263b8ab

> Dimensions whose terrain belongs to the mod

地形归模组所有的维度

## 11f9e459e1

>
> The three vanilla generators and the void are the engine's own, and this host
> serves them because they cost it nothing to serve. Everything past that -- a
> layer stack, a grid of plots, a noise field, a binary terrain format and the
> code that reads it -- is a mod's, and this host does not want to know its shape.
> These two slots are the whole of what it needs to know.

三种原版生成器和虚空是引擎自己的，宿主提供它们，是因为提供它们几乎没有代价。除此之外的一切，比如层叠的地层、地皮网格、噪声场、二进制的地形格式和读取它的代码，都属于模组，宿主不想知道它们的形状。这两个槽位就是宿主需要知道的全部。

## 259622a805

> Per-dimension rules, consulted by the loader's own hooks.
>
>  Why this exists instead of gamerules: Bedrock gamerules are
>  server-wide. Setting `doMobSpawning=false` to quiet a creative plot
>  world also stops spawning in the survival world. These flags are
>  checked inside hooks on the actual call sites (Spawner::spawnMob,
>  Level::explode, ...), so they really are per-dimension.
>
>  `rule` is one of PierDimRule. Setting a rule on a dimension the
>  loader doesn't know about is harmless — the tables are keyed by raw
>  dimension id and consulted only when that id shows up in a hook.
>
>  Dimensions with no entry are left completely alone: the hooks fall
>  through to origin(), so vanilla dimensions keep vanilla behavior
>  without the caller having to opt out.

按维度设置的规则，由加载器自己的钩子查询。

为什么不用游戏规则：基岩版的游戏规则对整个服务器生效。为了让创造模式的地皮世界安静一点而设置 `doMobSpawning=false`，生存世界也会停止生成生物。这些标志在实际调用处的钩子里检查（`Spawner::spawnMob`、`Level::explode` 等），所以真正是按维度生效的。

`rule` 是 `PierDimRule` 中的一个。给加载器不知道的维度设置规则没有坏处：规则表按原始的维度 id 索引，只在钩子里出现那个 id 时才查。

没有设置任何规则的维度完全不受影响：钩子直接调用 `origin()`，原版维度保持原版行为，调用方不需要专门排除它们。

## bc2778bb87

> Resolve a dimension name to its id. Returns -1 if not found.
>
>  Only returns an id for names that are ACTUALLY registered: unknown
>  names yield -1, never VanillaDimensions::Undefined() (whose numeric
>  value is mutated at runtime and looks like a valid id).
>
>  This is rarely the right call. `md_add_dimension` and
>  `md_add_dimension_pack` are idempotent, so re-registering the same name
>  on a later boot returns the same persisted id, and a caller registers
>  unconditionally at startup instead of probing first.

把维度名解析成维度 id。找不到时返回 -1。

只对**真正**注册过的名字返回 id：不认识的名字得到 -1，永远不会得到 `VanillaDimensions::Undefined()`（它的数值会在运行时被修改，看起来像一个有效的 id）。

很少需要用到这个调用。`md_add_dimension` 和 `md_add_dimension_pack` 是幂等的，以后启动时用同一个名字重新注册，会返回同一个持久化的 id，所以调用方在启动时无条件注册就行，不必先探测。

## f363f18302

> Replace a dimension's merge markers wholesale. `entries` is `count`
>  triples `(x, z, mask)`, i.e. `count * 3` int32s; `mask` is a bitset of
>  1=north, 2=east, 4=south, 8=west matching the plugin's `merged[]`
>  indices. Only plots that actually carry a marker need to be sent.
>
>  Wholesale, not incremental: incremental requires both sides to agree
>  forever on what is currently in the table, and `unlink` clears the
>  neighbour before storing itself — a failure in between leaves the two
>  views apart with no way back. Replacing pulls them into agreement on
>  every push. The grid comes from the template pack's CONF section at
>  md_add_dimension_pack; a push for a dimension without one is dropped with
>  a warning. Cell geometry, which the mod side must match: with
>  period = cell + gap, a column at world (x, z) is inside a cell when
>  mod(x,period) < cell && mod(z,period) < cell.

整体替换一个维度的合并标记。`entries` 是 `count` 个三元组 `(x, z, mask)`，也就是 `count * 3` 个 int32；`mask` 是位集合，1=北，2=东，4=南，8=西，和插件的 `merged[]` 下标对应。只需要发送确实带有标记的地皮。

整体替换，不做增量：增量要求两边永远对表里现有的内容达成一致，而 `unlink` 会先清掉邻居再保存自己，两步之间出错，两边的视图就分开了，而且没有办法恢复。整体替换让每一次推送都把两边拉回一致。网格来自 `md_add_dimension_pack` 时模板包的 CONF 段；对没有网格的维度推送会被丢弃，并记一条警告。模组一侧必须对上的单元几何是：令 `period = cell + gap`，世界坐标 (x, z) 处的一列在单元内，当且仅当 `mod(x,period) < cell && mod(z,period) < cell`。

## 5cdd9e1e6a

>
> List every registered custom dimension as a JSON array:
> [{"name":"plot_world","dim":1000,"snbt":"{…}"}].
>
> Without this slot the md_* family can only be queried by name
> (md_get_dimension_id), so a caller must already know the name. A world
> manager taking over an existing save would then be blind to dimensions
> created by a previous plugin: they sit in dimension_config.json, they are
> alive in the engine, players can teleport into them, and the manager's
> table has no row for them. The consequence is not a short listing but
> dimensions governed by no rules at all, plus the risk that a newly created
> world is assigned a number that collides with one of them, leaving two
> worlds sharing a dimension id.
>
> name comes from the config file key, dim is the engine-assigned and
> persisted number, and snbt is the verbatim generation parameters (a plot
> world gives {layout:{…},seed:N}, a simple world {generatorType:Flat,
> seed:N}) for the caller to interpret.
>
> The sink is invoked ONCE PER DIMENSION, each with one JSON object -- not
> once with an array. Contrast lane_list above, which hands over a single
> JSON array. Both shapes exist in this table; each slot says which.
>
> The callback is not invoked at all when md_is_available() is false.

以 JSON 数组列出所有已注册的自定义维度：`[{"name":"plot_world","dim":1000,"snbt":"{…}"}]`。

没有这个槽位，`md_*` 这一组只能按名字查询（`md_get_dimension_id`），调用方必须事先知道名字。接管一个现有存档的世界管理器，就看不到以前的插件创建的维度：它们写在 dimension_config.json 里，在引擎里活着，玩家能传送进去，管理器的表里却没有它们。后果比列表少几行严重：这些维度不受任何规则约束，新建的世界还可能分到一个和它们冲突的编号，两个世界共用一个维度 id。

`name` 来自配置文件的键，`dim` 是引擎分配并持久化的编号，`snbt` 是原样的生成参数（地皮世界给出 `{layout:{…},seed:N}`，简单世界给出 `{generatorType:Flat,seed:N}`），由调用方解读。

输出回调**每个维度调用一次**，每次一个 JSON 对象，并不是调用一次给一个数组。对比上面的 `lane_list`，它交出的是一个 JSON 数组。这张表里两种形状都有，每个槽位都会写明是哪一种。

`md_is_available()` 为 false 时，回调一次都不会被调用。

## 9f83fa31e6

> Add a custom dimension with a native terrain from one declarative spec.
>
>  `spec_snbt` is a CompoundTag SNBT string:
>    {seed:123,
>     height:{min:-64,max:320},            optional, both multiples of 16
>     sky:{client:"overworld"|"nether"|"end", skylight:true, weather:true,
>          time:12000},                       optional, 0..23999
>     sky.time holds this dimension at one tick of day and leaves every other
>     dimension on the level clock. A nether or end client sky has no day cycle to
>     begin with, so the field only changes what an overworld sky shows.
>     terrain:{kind:"native",
>              generator:"overworld"|"nether"|"end"|"flat"|"void",
>              biome:"minecraft:plains"}       biome is read for void only
>
>  The three vanilla generators carry their structures (villages, fortresses, end
>  cities); what differs from the vanilla dimension is the seed, the height and
>  the sky.
>
>  `sky.client` is what the client is told in DimensionDefinition: nether and
>  end skies have no day/night, which is how those dimensions lock time. It is
>  independent of the server-side generator.
>
>  A terrain of kind template or volume is refused here with -1: those go through
>  md_add_dimension_pack, which verifies the pack before the spec is stored. A
>  height not on a subchunk boundary or a generator name the host does not know
>  refuses the same way; nothing falls back to a "close enough" generator, because
>  the spec is persisted with the dimension and terrain generated from a wrong
>  spec cannot be regenerated.
>
>  Idempotent by name. Returns dim id (>=3) or -1.

用一份声明式的描述，添加一个使用原生地形的自定义维度。

`spec_snbt` 是一个 `CompoundTag` 的 SNBT 字符串：

```text
{seed:123,
 height:{min:-64,max:320},            可选，上下限都是 16 的倍数
 sky:{client:"overworld"|"nether"|"end", skylight:true, weather:true,
      time:12000},                       可选，0 到 23999
 terrain:{kind:"native",
          generator:"overworld"|"nether"|"end"|"flat"|"void",
          biome:"minecraft:plains"}       biome 只在 void 时读取
```

`sky.time` 把这个维度固定在一天中的某一刻，其他维度仍然跟着关卡时钟走。下界和末地的客户端天空本来就没有昼夜循环，所以这个字段只影响主世界天空显示的内容。

三种原版生成器带有它们的结构（村庄、要塞、末地城）；和原版维度不同的是种子、高度和天空。

`sky.client` 是在 `DimensionDefinition` 里告诉客户端的天空：下界和末地的天空没有昼夜，那两个维度就是这样锁定时间的。它和服务器一侧的生成器互相独立。

`kind` 为 template 或 volume 的地形在这里会被拒绝，返回 -1：它们要走 `md_add_dimension_pack`，那里会先校验地形包，再保存描述。高度不在子区块边界上，或者生成器的名字宿主不认识，也同样拒绝；不会退回到一个「差不多」的生成器，因为描述会和维度一起持久化，按错误描述生成的地形没法重新生成。

按名字幂等。返回维度 id（>=3）或 -1。

## 98f597daea

> Add a custom dimension whose terrain is a terrain pack: a directory with a
>  config file and a binary built by tools/pier-pack. `config_path` names the
>  config relative to the server root, forward slashes, no ".." and not
>  absolute; the binary is named inside the config relative to it.
>
>  The host reads four keys of the config and nothing else:
>    {"pier_terrain":1, "type":"template"|"volume",
>     "binary":"terrain.ptpl", "sha256":"<64 hex digits>"}
>  Anything else in the file belongs to the mod (a title, a description, a
>  preview) and the host never looks at it.
>
>  `spec_snbt` has the shape of md_add_dimension with a pack terrain:
>    terrain:{kind:"template"|"volume",
>             params:{plot_size:64, road_width:7},   template parameters, ints
>             roles:{floor:"minecraft:stone"}}        template role overrides
>  A parameter the pack marks fixed cannot be given another value; one it marks
>  derived cannot be given at all; a free one must lie in its range and on its
>  step; a choice one must be one of its choices. A role not in the pack, or a
>  block that is not registered, refuses. The pack's own constraints are checked
>  with the bound values and a failing one refuses with its message in the log.
>
>  Three sources are compared before anything is stored: spec terrain.kind, the
>  config's type, and the binary's magic, and the binary must hash to the config's
>  sha256. The stored spec then holds the path, that hash, every bound parameter
>  and the role overrides, so the terrain is regenerable from the save alone.
>
>  On a later boot the stored spec wins: the same name returns the same id, the
>  parameters given now are ignored with a warning if they differ, and a config
>  whose sha256 is no longer the stored one refuses with
>  PIER_PACK_STORED_MISMATCH, since terrain from a different binary cannot
>  continue a world. Editing a pack means a new world or a new name.
>
>  A template pack with a CONF section registers the cell grid for the
>  confinement rules from the same mount that produced the terrain, so the two
>  can never disagree; md_set_plot_merges then applies.
>
>  Returns dim id (>=3), or one of the PIER_PACK_* codes below, all negative.

添加一个地形来自地形包的自定义维度。地形包是一个目录，里面有一个配置文件和一个由 tools/pier-pack 构建的二进制文件。`config_path` 指定配置文件，相对于服务器根目录，用正斜杠，不能有 `..`，也不能是绝对路径；二进制文件的名字写在配置里，相对于配置文件。

宿主只读配置里的四个键，别的都不看：

```text
{"pier_terrain":1, "type":"template"|"volume",
 "binary":"terrain.ptpl", "sha256":"<64 位十六进制数>"}
```

文件里的其他内容都属于模组（标题、描述、预览图），宿主从不读取。

`spec_snbt` 和 `md_add_dimension` 的形状一样，地形部分换成地形包：

```text
terrain:{kind:"template"|"volume",
         params:{plot_size:64, road_width:7},   模板参数，整数
         roles:{floor:"minecraft:stone"}}        模板角色的替换
```

地形包标记为 fixed 的参数不能给别的值；标记为 derived 的参数根本不能给；free 的参数必须在范围内并落在步长上；choice 的参数必须是选项之一。地形包里没有的角色，或者没有注册的方块，都会被拒绝。地形包自己的约束会用绑定后的值检查，不满足的约束会拒绝注册，并把它的消息写进日志。

保存任何东西之前，要比较三个来源：描述里的 `terrain.kind`、配置里的 `type`、二进制文件的魔数，而且二进制文件的哈希必须等于配置里的 `sha256`。保存下来的描述包含路径、这个哈希、每一个绑定的参数和角色替换，所以只凭存档就能重新生成地形。

以后启动时，保存下来的描述优先：同一个名字返回同一个 id；这次给的参数如果不同，会被忽略，并记一条警告；配置的 `sha256` 不再是保存的那个时，以 `PIER_PACK_STORED_MISMATCH` 拒绝，因为另一个二进制生成的地形不能接着一个已有的世界用。修改地形包，就意味着新建世界，或者换一个名字。

带 CONF 段的模板包会用生成地形的同一次挂载，为约束规则注册单元网格，所以两者永远一致；之后可以用 `md_set_plot_merges`。

返回维度 id（>=3），或者下面某个 `PIER_PACK_*` 代码，这些代码都是负数。

## 5e313f1e3b

> Retire a custom dimension: drop it from dimension_config.json, from the host's
>  own tables and from the dimension factory, so nothing registers it on the next
>  boot and it stops appearing in md_list_dimensions.
>
>  This is not a delete. The chunks the dimension wrote are still in the save, the
>  engine still holds the id it was given for this session, and a player standing
>  in it is not moved. What ends is the host's willingness to register the name
>  again from its own config.
>
>  The id is not returned to the pool. A retired name registered again is a new
>  dimension and gets a fresh id, which leaves the old chunks orphaned on disk and
>  costs space. Handing the number back instead would point the new dimension at
>  the terrain of the old one, and nothing about that is recoverable, so the
>  cheaper mistake is the one this makes.
>
>  True while the name was known and has been retired, false when the host had no
>  such dimension, which is also what a second call reports.

让一个自定义维度退役：把它从 dimension_config.json、宿主自己的表和维度工厂里去掉，下次启动时没有任何东西会注册它，它也不再出现在 `md_list_dimensions` 里。

这不是删除。这个维度写下的区块还在存档里，引擎在这次会话里仍然持有分给它的 id，站在里面的玩家也不会被移走。结束的只是宿主从自己的配置里再次注册这个名字的做法。

id 不会退回到池里。退役的名字再次注册时是一个新维度，会分到新的 id，旧区块留在磁盘上，没有任何维度引用，白占空间。如果把编号交还出去，新维度就会指向旧维度的地形，那样什么都恢复不了，所以这里选的是代价更小的那个错误。

名字已知并且已经退役时返回 true；宿主没有这个维度时返回 false，第二次调用报告的也是 false。

## 9b6d71dcab

> Register a dimension the calling mod fills itself.
>
>  `spec_snbt` is the shape of md_add_dimension without its terrain section:
>
>      {seed:<u32>,
>       height:{min:<int>,max:<int>},        multiples of 16, inside the world range
>       sky:{client:"overworld"|"nether"|"end", skylight:<bool>, weather:<bool>,
>            time:<0..23999, optional>}}
>
>  A terrain section here is refused: this host does not read one, and accepting a
>  field it ignores is how a spec comes to describe a world nobody generates.
>
>  `material_palette` and `biome_palette` are newline-separated names. Material
>  index 0 must be air and is what an untouched column holds. Every name is resolved
>  once, here: a name outside the block or biome registry refuses the registration
>  rather than becoming a hole in the terrain later.
>
>  `fn` is called on chunk worker threads; the contract is on PierGenerateChunkFn
>  and is not the usual one. `user` is passed back untouched and is never read.
>
>  The dimension, its id and its spec are persisted exactly as md_add_dimension
>  persists them, so it comes back on the next boot -- but the terrain does not
>  until the same mod registers it again. A dimension whose mod is gone loads as a
>  void, keeps its chunks and says so once.
>
>  Idempotent by name. Returns dim id (>=3) or -1.

注册一个地形由调用方模组自己填充的维度。

`spec_snbt` 是去掉 terrain 段的 `md_add_dimension` 的形状：

```text
{seed:<u32>,
 height:{min:<int>,max:<int>},        16 的倍数，在世界范围之内
 sky:{client:"overworld"|"nether"|"end", skylight:<bool>, weather:<bool>,
      time:<0..23999，可选>}}
```

这里带 terrain 段会被拒绝：宿主不读它，而接受一个会被忽略的字段，描述就会写着一个没有人生成的世界。

`material_palette` 和 `biome_palette` 是用换行分隔的名字。材料索引 0 必须是空气，没有动过的列里就是它。每个名字都在这里解析一次：方块或生物群系注册表里没有的名字会让注册失败，不会留到以后变成地形里的一个空洞。

`fn` 在区块工作线程上被调用；它的约定写在 `PierGenerateChunkFn` 上，和通常的约定不一样。`user` 原样传回，宿主从不读取。

维度、它的 id 和它的描述都像 `md_add_dimension` 那样持久化，所以下次启动时它会回来，但地形要等同一个模组再次注册它才会回来。模组已经不在的维度会作为虚空加载，保留它的区块，并提示一次。

按名字幂等。返回维度 id（>=3）或 -1。

## 9e3946b091

> Give a generated dimension the cell geometry its confinement rules use.
>
>  PIER_DIMRULE_PISTON_CROSS_CELL and PIER_DIMRULE_ENTITY_CROSS_CELL ask whether two
>  positions are in the same cell, and that needs the grid. The geometry belongs to
>  whatever the mod generated, so the mod states it; the hooks stay here because
>  they are engine hooks. `cell` and `gap` are in blocks, `cell` positive; a gap of
>  zero means the cells touch. Passing cell 0 removes the geometry and with it any
>  answer the two rules could give.
>
>  Returns false when the id is not a dimension this host registered.

给一个生成式维度设置约束规则所用的单元几何。

`PIER_DIMRULE_PISTON_CROSS_CELL` 和 `PIER_DIMRULE_ENTITY_CROSS_CELL` 要判断两个位置是否在同一个单元里，这需要网格。几何属于模组生成的东西，所以由模组来声明；钩子留在宿主这边，因为它们是引擎钩子。`cell` 和 `gap` 以方块为单位，`cell` 为正数；`gap` 为 0 表示单元彼此相接。`cell` 传 0 会移除几何，这两条规则也就不再给出任何回答。

id 不是这个宿主注册的维度时返回 false。

## 69f9a45eb8

>
> One chunk asked of a mod that supplies its own terrain.
>
> `out_materials` is 256 * height entries, indexed (x * 16 + z) * height + y, y counted
> up from `min_y`. `out_biomes` is 256 entries, one per column. Both hold indices into
> the palettes given at registration; index 0 of the material palette is air. The host
> owns both buffers and reuses them, so a callback writes and keeps nothing.
>
> The host resolves the indices to blocks and biomes once, at registration. That is why
> the terrain never crosses this boundary as block names: a chunk is 98k lookups, and
> doing them per chunk is the difference between a generator and a stall.

向自己提供地形的模组请求的一个区块。

`out_materials` 有 `256 * height` 项，下标是 `(x * 16 + z) * height + y`，y 从 `min_y` 往上数。`out_biomes` 有 256 项，每列一项。两者存的都是注册时给出的调色板里的索引；材料调色板的索引 0 是空气。两个缓冲区归宿主所有，会被重复使用，所以回调只写入，什么都不保留。

宿主在注册时把索引一次性解析成方块和生物群系。地形从不以方块名的形式跨过这条边界，原因就在这里：一个区块要查 9.8 万次，每个区块都这样查一遍，生成器就成了卡顿的来源。

## 1ee80fb806

>
> Fills one chunk. Non-zero means filled; zero means the mod could not, and the host
> writes air and says so once per dimension.
>
> THREADING, and this one is the opposite of the rest of this file: the host calls this
> on its CHUNK WORKER THREADS, several at once, for different chunks of the same
> dimension. The host serializes nothing.
>
>   - It must be safe to run concurrently with itself.
>   - It must give the same answer for the same (dim_id, chunk_x, chunk_z) forever:
>     chunks are generated once and saved, and a neighbour generated later from a
>     different answer leaves a seam that no later edit can remove.
>   - It must not call any other slot on this API. Every one of them is written for the
>     server thread, and a call from here reaches a state nothing is holding a lock on.
>   - It must not throw across the boundary.
>
> A generator that reads only what registration handed it satisfies all four. One that
> consults live world state satisfies none of them.

填充一个区块。返回非零表示已经填好；返回零表示模组填不了，宿主会写入空气，并且每个维度只提示一次。

**线程**，这一条和这个文件里的其他内容正好相反：宿主在它的**区块工作线程**上调用这个函数，同时可能有好几个，分别处理同一个维度的不同区块。宿主不做任何串行化。

- 它必须能和自己并发运行。
- 对同一个 (dim_id, chunk_x, chunk_z)，它必须永远给出同样的结果：区块生成一次就保存下来，以后生成的邻居如果用的是另一个结果，就会留下一条以后怎么编辑都去不掉的接缝。
- 它不能调用这个 API 上的任何其他槽位。那些槽位都是为服务器线程写的，从这里调用，会碰到一份没有任何人加锁保护的状态。
- 它不能让异常跨过边界。

只读取注册时交给它的数据的生成器，这四条都满足。查询实时世界状态的生成器，一条都不满足。

## 70cdc4c4f2

>
> Palette sink for scan_region_indexed: invoked once per distinct block state
> met in the region, before the first cell that uses it. Indices count from 0
> in the order of first appearance and are valid for that one call only.
>   name : block type name, e.g. "minecraft:stone".
>   snbt : full block serialization (name + states + version) as SNBT.

`scan_region_indexed` 的调色板回调：区域里遇到的每一种不同的方块状态调用一次，在第一个用到它的格子之前调用。索引按第一次出现的顺序从 0 开始计数，只在那一次调用内有效。

- `name`：方块类型名，例如 `"minecraft:stone"`。
- `snbt`：完整的方块序列化（名字、状态和版本），以 SNBT 表示。

## d2ae7a2e9c

> Cell sink for scan_region_indexed: one call per cell with its palette index.

`scan_region_indexed` 的格子回调：每一格调用一次，传入它的调色板索引。

## 9467504984

> One cell of edit_set_blocks: a position and an index into the palette the
>  same call passes.

`edit_set_blocks` 的一格：一个位置，加上同一次调用传入的调色板里的索引。

## 3bb8d1beb6

> Per-dimension behavior rules for md_set_dimension_rule.
>
>  These are deliberately NOT a mirror of any engine enum: they name things
>  the loader intercepts itself. Values are ABI — append only, never renumber.

`md_set_dimension_rule` 用的按维度行为规则。

它们有意**不**对应任何引擎枚举：它们命名的是加载器自己拦截的东西。取值属于 ABI，只能追加，不能重新编号。

## 637ebc44e7

> natural hostile spawns

敌对生物的自然生成

## 5eac866607

> natural passive spawns

友好生物的自然生成

## 742b9874b8

> spawns from mob spawners

刷怪笼的生成

## d4d96a32e9

> explosions damaging terrain

爆炸破坏地形

## 373153c76f

> fire spreading to neighbours

火焰向相邻方块蔓延

## 3d8606781e

> mobs changing blocks

生物改变方块

## 8f30e5aabb

> projectile spawns

生成弹射物

## ebf39f365e

> pistons moving blocks

活塞推动方块

## d463295cd5

> water/lava spreading

水和岩浆的流动扩散

## 45488b0a3c

> farmland trampled back to dirt

耕地被踩回泥土

## 11c73a2f21

> mounting boats/minecarts/animals

骑上船、矿车或动物

## 7deb3d919a

> The same value under the spelling a plot world uses. Both names are permanent:
> removing one is a deletion, which §2.2 makes advance both version numbers.

同一个值，用的是地皮世界的叫法。两个名字都是永久的：删掉其中一个就是一次删除，按 §2.2 要同时提升两个版本号。

## 51d4c5a950

> RETIRED since 26.20.3, use PIER_DIMRULE_PISTON_CROSS_CELL

从 26.20.3 起退役，请用 `PIER_DIMRULE_PISTON_CROSS_CELL`

## 67863c658a

> RETIRED since 26.20.3, use PIER_DIMRULE_ENTITY_CROSS_CELL

从 26.20.3 起退役，请用 `PIER_DIMRULE_ENTITY_CROSS_CELL`

## 981740a88d

> Return codes of md_add_dimension_pack and md_pack_inspect. A dimension id is
>  never negative, so a caller tells the two apart by sign.

`md_add_dimension_pack` 和 `md_pack_inspect` 的返回码。维度 id 从不为负，所以调用方靠正负号区分两者。

## 45184a9640

> absolute, contains "..", or leaves the server root

是绝对路径、含有 `..`，或者跑出了服务器根目录

## c0e86de4eb

> the config file cannot be opened

配置文件打不开

## 9fa6f7acc1

> not JSON, or a required key missing or malformed

不是 JSON，或者缺少某个必需的键，或者键的格式不对

## f60d75ba25

> the binary named by the config cannot be opened

配置里指定的二进制文件打不开

## 3cc896fcb6

> a section fails its hash or an index is out of range

某一段的哈希对不上，或者某个索引越界

## 11ccdd87ef

> spec kind, config type and binary magic disagree

描述里的 kind、配置里的 type 和二进制文件的魔数三者对不上

## 549d23dc4a

> the binary does not hash to the config's sha256

二进制文件的哈希和配置里的 sha256 不一致

## 53812573ba

> a pack kind or format version this host does not serve

这个宿主不支持的包类型或格式版本

## 35c6abe423

> a parameter or role outside what the pack allows

某个参数或角色超出了地形包允许的范围

## 0b1dc2263c

> a constraint of the pack fails with these values

用这些值检查时，地形包的某条约束不满足

## b95583c677

> the dimension height does not fit the pack

维度的高度和地形包不匹配

## fe865ea54b

> the name exists with another binary or terrain kind

这个名字已经存在，用的是另一个二进制文件或另一种地形

## 354b9a2cc1

> the spec could not be read or has no pack terrain

描述读不出来，或者里面没有地形包类的地形

## e288ffb6b2

> another host refusal; the log has the reason

宿主的其他拒绝；原因写在日志里

## 9e76f27da1

> Cross-mod event bus

跨模组事件总线

## 922e3a6a82

> See PierBusCb above for why the loader owns the table instead of mods
> exchanging pointers. All four are thread-safe; callbacks run on the
> publishing thread.
>
> A mod does not receive its own publishes. Two reasons: a mod that
> wants to notify itself has a direct function call available, and
> self-delivery is the one loop shape that no depth limit can distinguish
> from legitimate work. Cross-mod loops (A publishes → B's handler
> publishes → A's handler publishes →…) are caught by a depth cap
> instead; hitting it drops the innermost publish and logs once.

加载器为什么自己持有订阅表、不让模组之间交换指针，见上面的 `PierBusCb`。这四个槽位都是线程安全的；回调在发布方的线程上运行。

模组收不到自己发布的消息。原因有两个：想通知自己的模组可以直接调用自己的函数；而自己投递给自己，是唯一一种任何深度上限都分不清它和正常工作的循环。跨模组的循环（A 发布 → B 的处理函数发布 → A 的处理函数发布 → ……）由深度上限截住：碰到上限时，最内层的那次发布被丢弃，并记一次日志。

## f18a6d3fcd

> Cross-mod service registry (query-style calls)

跨模组服务注册表（查询式调用）

## ab9ded2fc2

> The bus is one-way broadcast; this is request/response. The shapes differ
> on every axis, which is why they are separate tables rather than one:
>
>   - providers per name: bus any / service exactly one
>   - nobody registered:  bus normal / service an error the caller handles
>   - return value:       bus none / service the entire point
>   - ordering:           bus undefined and must not matter / service n/a
>
> Registration is EXCLUSIVE. Two mods answering `plot:can` is not "both
> run" — it is an ambiguous answer with no way for the caller to pick, so
> the second registrar is refused loudly. Silent last-wins would make the
> answer depend on mod load order, which nobody controls and which changes
> when an unrelated mod is installed.
>
> Ownership follows the same weak_ptr + ticket discipline as the bus and
> the forms: the loader keeps the table, and the call path revalidates the
> provider immediately before crossing into its dylib.
>
> Synchronous, on the caller's thread, no timeout. A provider that blocks
> blocks the server thread exactly like any other callback; returning
> "timed out" while the callback kept running would hand the caller a wrong
> answer AND leave the provider running.

总线是单向广播；服务是请求和响应。两者在每个方面的形状都不同，所以分成两张表，没有合成一张：

- 每个名字的提供方：总线任意多个；服务恰好一个
- 没人注册时：总线一切正常；服务是调用方要处理的错误
- 返回值：总线没有；服务的全部意义就在返回值
- 顺序：总线没有定义，也不能依赖；服务不涉及

注册是**独占**的。两个模组都回答 `plot:can`，得到的是一个有歧义的答案，调用方没办法选，所以第二个注册的会被明确拒绝。如果悄悄地以最后一个为准，答案就取决于模组的加载顺序，而加载顺序没有人控制，装一个不相干的模组都可能改变它。

归属的做法和总线、表单一样，用 `weak_ptr` 加票据：加载器持有表，调用路径在进入提供方的 dylib 之前，立刻重新确认提供方还在。

同步执行，在调用方的线程上，没有超时。提供方阻塞时，和其他任何回调一样阻塞服务器线程；如果回调还在运行就返回「超时」，调用方拿到的是一个错误的答案，提供方也照样还在运行。

## bbcbca9bfe

> Subscribe `mod` to `topic`. Returns a subscription id (>0), or 0 if the
>  topic is empty/oversized, the callback is null, or the mod is unknown.
>  Subscriptions are dropped automatically when the mod unloads.

让 `mod` 订阅 `topic`。返回订阅 id（大于 0）；主题为空或过长、回调为空，或者模组不认识时返回 0。模组卸载时，订阅会自动删除。

## fb14e23ab0

> Register `mod` as the provider of `name`. Returns a registration id
>  (>0), or 0 if the name is empty/oversized/already taken, the callback is
>  null, or the mod is unknown. Dropped automatically on unload.

把 `mod` 注册为 `name` 的提供方。返回注册 id（大于 0）；名字为空、过长或者已被占用，回调为空，或者模组不认识时返回 0。卸载时自动删除。

## eaf4423a2d

> Publish a lane. Exclusive, same discipline as service_register: if the name
>  is taken, return 0 and name the incumbent in the log. Returns a publish
>  id (> 0), withdrawn automatically at unload.

发布一个快速通道。和 `service_register` 一样是独占的：名字已被占用时返回 0，并在日志里写出现在占着这个名字的模组。返回发布 id（大于 0），卸载时自动撤回。

## e976c3c58d

> Acquire a lane. want_fingerprint must be the value the consumer computed
>  itself.
>
>  0 is not a valid fingerprint and always yields PIER_LANE_FINGERPRINT.
>  It must not mean "skip the check": this call hands over raw vtable and
>  data pointers, which the consumer then calls through its own table
>  offsets, so skipping the check is type confusion. To inspect which lanes
>  exist and what their fingerprints are, use lane_list, which hands over
>  no pointers at all.
>
>  Returns a PIER_LANE_* value. After a successful acquire, lane_release is
>  mandatory, or the provider's state stays retained.

获取一个快速通道。`want_fingerprint` 必须是使用方自己算出来的值。

0 不是有效的指纹，总是得到 `PIER_LANE_FINGERPRINT`。它不能表示「跳过检查」：这个调用交出的是原始的函数表指针和数据指针，使用方随后按自己的表偏移去调用，跳过检查就是类型混淆。要查看有哪些通道、它们的指纹是什么，请用 `lane_list`，它不交出任何指针。

返回一个 `PIER_LANE_*` 值。获取成功以后必须调用 `lane_release`，否则提供方的状态会一直被保留。

## bc245ee1ea

> Who is calling the service callback that is running right now.
>
>  A service callback receives a request and nothing about its sender, so a provider
>  that keys anything on a name inside the request (an owner, an acting player) is
>  trusting the request to tell the truth. This slot lets the provider ask the host
>  instead: inside a PierServiceCb, the sink receives the manifest name of the mod
>  whose service_call is on the stack. Calls nest, and the innermost one is reported.
>
>  Outside a callback, or when the call came without a mod handle, the sink is not
>  called at all; a provider then knows it cannot attribute the request rather than
>  attributing it to an empty name. Reads a thread-local, so any thread; a callback
>  that hops threads loses the attribution, which is the correct answer there.

正在运行的这个服务回调，是谁调用的。

服务回调只收到请求，不知道发送方是谁，所以按请求里的某个名字（所有者、执行操作的玩家）做判断的提供方，等于相信请求说的是实话。这个槽位让提供方可以改为去问宿主：在 `PierServiceCb` 里，输出回调收到调用栈上那次 `service_call` 所属模组的清单名。调用会嵌套，报告的是最内层的那一次。

在回调之外，或者调用没有带模组句柄时，输出回调一次都不会被调用；提供方由此知道它无法确定请求来自谁，不会把请求算到一个空名字头上。它读的是线程局部变量，所以可以在任何线程调用；回调换了线程就会丢掉归属，在那种情况下这正是正确的回答。

## d949a2f39b

> Lane protocol version. Kept separate from PIER_ABI_VERSION: the lane shape
>  evolves independently, and a mismatch is handled differently (reject this one
>  lane, not the whole mod).

快速通道的协议版本。和 `PIER_ABI_VERSION` 分开：通道的形状独立演进，不匹配时的处理也不一样（只拒绝这一条通道，不拒绝整个模组）。

## 5df087b74f

>
> Subscriber callback. `topic` and `payload` are borrowed for the duration of
> the call. Anything kept past it must be copied.
>
> The return value is a veto, and only for `bus_publish_vetoable`:
>   true  = "refuse this",
>   false = "no opinion".
> It is ignored entirely by `bus_publish`. There is deliberately no way to
> turn a refusal back into an approval: a subscriber can only tighten, never
> loosen. Letting one mod override another's refusal means the *last*
> subscriber to run decides, and subscriber order is not something either mod
> controls.
>
> Called on the thread that published. Never called after the owning mod is
> unloaded or while it is disabled.

订阅者回调。`topic` 和 `payload` 在调用期间是借来的，调用之后还要用的东西必须复制一份。

返回值是否决，只对 `bus_publish_vetoable` 有效：

- true = 「拒绝这件事」
- false = 「没有意见」

`bus_publish` 完全忽略返回值。有意没有提供把拒绝变回同意的办法：订阅者只能收紧，永远不能放松。如果允许一个模组推翻另一个模组的拒绝，那就是**最后**运行的订阅者说了算，而订阅者的顺序，两个模组都控制不了。

在发布消息的那个线程上调用。所属模组卸载以后，或者被禁用期间，永远不会被调用。

## faaf8208cc

>
> Provider callback for the cross-mod service registry (query-style calls,
> as opposed to the bus's one-way broadcast).
>
> Write the answer through `reply(ctx, ...)` — exactly once — and return true.
> Return false to report failure; anything written first is handed to the
> caller as the error text, which is what makes "no such plot" and "the
> database is down" distinguishable at the call site.
>
> `request` and `reply` are opaque UTF-8 the two mods agree on out of band. The
> loader never looks inside either.
>
> Runs synchronously on the CALLING thread, inside `service_call`. Never called
> after the providing mod is unloaded. It IS still called while the provider is
> merely disabled: `service_call` deliberately does not consult isEnabled()
> (see Services.cpp) because LeviLamina enables mods only after every on_load
> has run, and a service that is unreachable during that window breaks every
> consumer that resolves it in its own on_load.

跨模组服务注册表的提供方回调（查询式调用，和总线的单向广播不同）。

通过 `reply(ctx, ...)` 写入回答，正好一次，然后返回 true。返回 false 表示失败；在此之前写入的内容会作为错误文本交给调用方，所以调用处能分清「没有这块地皮」和「数据库挂了」。

`request` 和 `reply` 是两个模组在别处约定好的不透明 UTF-8。加载器从不查看里面的内容。

在**调用方**的线程上、在 `service_call` 内部同步运行。提供方模组卸载以后永远不会被调用。提供方只是被禁用时**仍然**会被调用：`service_call` 有意不检查 `isEnabled()`（见 Services.cpp），因为 LeviLamina 要等所有的 `on_load` 都运行完才启用模组，服务如果在这段时间里够不着，每一个在自己的 `on_load` 里解析它的使用方都会出问题。

## de0ff16f36

>
> Reference-count hooks, executed inside the provider's own dylib.
>
> The loader calls them from lane_acquire and lane_release, and calls release
> for every outstanding lease when the provider unloads or calls
> lane_unpublish. Publishing itself does not hold a count: the loader never
> calls release for the data handed to lane_publish, and the provider reclaims
> that itself after unpublishing.
>
> These must not call back into the loader (any lane_* slot); that self-
> deadlocks. A typical implementation is one atomic increment or decrement on
> the provider's own refcount, touching no lock.

引用计数的钩子，在提供方自己的 dylib 里执行。

加载器在 `lane_acquire` 和 `lane_release` 里调用它们；提供方卸载或者调用 `lane_unpublish` 时，加载器对每一个还没归还的租约调用 `release`。发布本身不占一个计数：加载器从不为交给 `lane_publish` 的数据调用 `release`，提供方在撤回之后自己回收它。

它们不能回头调用加载器（任何 `lane_*` 槽位），那样会自己锁死自己。典型的实现是对提供方自己的引用计数做一次原子加或减，不碰任何锁。

## bba1859ab2

> How a provider describes a lane when publishing it. Every field is filled in
>  by the provider; the loader only carries it.

提供方发布快速通道时用来描述它的结构。每个字段都由提供方填写，加载器只负责传递。

## 71b36896f9

> What lane_acquire produces.

`lane_acquire` 产出的结果。

## e5f9beca26

> service_call return codes.

`service_call` 的返回码。

## f4d52155f2

> provider ran and wrote a reply

提供方运行了，并写了回答

## b6302cb636

> nobody provides this name (or is disabled/unloaded)

没有模组提供这个名字（或者提供方已被禁用、已卸载）

## 160d6a8758

> provider returned false; reply holds its message

提供方返回了 false；回答里是它的错误信息

## c3c3359c52

> bad name, self-call, or call-depth limit

名字不合法、调用了自己，或者超过了调用深度上限

## c3d7543156

> lane_acquire return values.

`lane_acquire` 的返回值。

## ce51fe80db

> acquired; out is filled in

获取成功；`out` 已经填好

## 8d357470b9

> nobody published this name (that mod is not installed)

没有模组发布这个名字（那个模组没有安装）

## c81e1f3afc

> published, but the fingerprint differs; degrade, hand over nothing

已经发布，但指纹不同；降级处理，什么都不交出

## d38e635392

> bad name, self-acquire, provider disabled, or protocol mismatch

名字不合法、获取了自己的通道、提供方被禁用，或者协议不匹配

## 103d9f3f36

> Registries

注册表

## 3ce518e013

> Lists one of the engine's registries through `sink`, one JSON object per entry, in
>  no particular order. `kind` is a PIER_REGISTRY_* value.
>
>  A block entry carries the type name, the creative category as the engine numbers
>  it, whether the type is solid, vanilla, a container, a signal source, a fence, a
>  rail, a slab, a wall or a crop, whether it holds a block entity, the bare-hand
>  destroy speed of its default state (negative for a block nothing breaks), its
>  explosion resistance, the light it emits and its description id.
>
>  An item entry carries the full name, the base rarity (0 common to 3 epic), the
>  maximum stack size, the creative category and whether commands hide it.
>
>  An entity entry carries the identifier, whether it has a spawn egg, whether it is
>  summonable, whether an experiment gates it, and the engine's actor type number,
>  whose bits say whether it is a mob, a monster, an animal or a water animal.
>
>  A command entry carries the name, the description, the permission level as the engine
>  numbers it (0 any, 1 game directors, 2 admin, 3 host, 4 owner, 5 internal), the raw
>  flag bits, whether the command is hidden from players, and the aliases that resolve
>  to it. Every registered command is listed, whichever mod registered it.
>
>  What a listing contains is the running game's own content, so a mod that picks
>  "a random block" or "a random rare item" decides by rules over it rather than by a
>  list it maintains. Returns false for an unknown kind, a null sink, or a registry
>  that does not exist yet; nothing is sunk then.

通过 `sink` 列出引擎的某一个注册表，每一项一个 JSON 对象，顺序不定。`kind` 是某个 `PIER_REGISTRY_*` 值。

方块的每一项包含：类型名；引擎给的创造模式分类编号；这个类型是否是实心的、原版的、容器、信号源、栅栏、铁轨、台阶、墙或作物；是否带有方块实体；默认状态下徒手挖掘的速度（什么都挖不动的方块为负数）；爆炸抗性；发出的光照；以及描述 id。

物品的每一项包含：完整的名字；基础稀有度（0 普通到 3 史诗）；最大堆叠数；创造模式分类；以及命令是否隐藏它。

实体的每一项包含：标识符；是否有刷怪蛋；是否可以召唤；是否受实验性玩法控制；以及引擎的实体类型编号，编号的各个位表示它是不是生物、怪物、动物或水生动物。

命令的每一项包含：名字；描述；引擎给的权限等级编号（0 `Any`、1 `GameDirectors`、2 `Admin`、3 `Host`、4 `Owner`、5 `Internal`）；原始的标志位；这条命令是否对玩家隐藏；以及指向它的别名。注册表里的每一条命令都会列出，不论是哪个模组注册的。

列出的是正在运行的游戏自己的内容，所以要挑「一个随机方块」或者「一个随机稀有物品」的模组，可以按规则从里面挑，不必自己维护一份列表。`kind` 不认识、`sink` 为空，或者注册表还不存在时返回 false，这时什么都不会输出。

## d2a5d86be8

> registry_list kinds: which of the engine's registries to list.

`registry_list` 的种类：列出引擎的哪一个注册表。

## c9d0817f82

> every block type

所有方块类型

## 463e8173c8

> every item

所有物品

## f3a747d722

> every actor the level knows

关卡知道的所有实体

## 69dd5a99e4

> every command the engine's registry holds

引擎注册表里的所有命令

## fe3df06a55

>
> UTF-8 string view. An explicit {pointer, length} struct, not an alias for any
> language's string type: the layout is defined by this declaration alone and
> does not depend on either side's standard library. The zero-copy conversion
> to and from std::string_view lives in pier-support.

UTF-8 字符串视图。它是一个显式的 {指针, 长度} 结构体，没有用任何语言的字符串类型做别名：它的布局只由这一份声明决定，不依赖任何一侧的标准库。和 `std::string_view` 之间的零拷贝转换放在 pier-support 里。

## 5a0b3d1ddf

> Generic string sink: receives a string within the current call frame.

通用的字符串输出回调：在当前调用帧内收到一个字符串。

## 148be29421

> A player's feet position + dimension. `found` is false if no such player.

一名玩家的脚下位置加上所在维度。没有这名玩家时 `found` 为 false。

## 05511ab07d

>
> Block sink: invoked once per cell during scan_region.
>   x, y, z : the cell's world coordinates.
>   name    : block type name, e.g. "minecraft:redstone_wire".
>   snbt    : full block serialization (name + states + version) as SNBT.

方块回调：`scan_region` 期间每一格调用一次。

- `x, y, z`：这一格的世界坐标。
- `name`：方块类型名，例如 `"minecraft:redstone_wire"`。
- `snbt`：完整的方块序列化（名字、状态和版本），以 SNBT 表示。

## c7a08df6d5

>
> Entity sink: invoked once per entity whose position falls inside the region.
>   x, y, z : the block cell that contains the entity (floor of its position).
>   type    : entity type name, e.g. "minecraft:creeper".
>   snbt    : the entity's serialized NBT (Actor::save) as SNBT.

实体回调：位置落在区域里的每个实体调用一次。

- `x, y, z`：包含这个实体的方块格（它的位置向下取整）。
- `type`：实体类型名，例如 `"minecraft:creeper"`。
- `snbt`：这个实体序列化后的 NBT（`Actor::save`），以 SNBT 表示。

## f87aa348b6

> Slot sink for container_get_items: one call per slot, in slot order.

`container_get_items` 的槽位回调：每个槽位调用一次，按槽位的顺序。

## 7bca517113

>
> Player selector — the identifier half of the "handles are identifiers,
> not pointers" rule. Resolved against the live player list on every call.
>   kind: 0 = name (getRealName, falling back to getNameTag),
>         1 = xuid, 2 = uuid (canonical string form).

玩家选择器，是「句柄用标识符，不用指针」这条规则里标识符的那一半。每次调用都对照当前的在线玩家列表重新解析。

- `kind`：0 = 名字（`getRealName`，对不上时退回 `getNameTag`），1 = xuid，2 = uuid（标准的字符串形式）。

## 69147c172a

> ActorUniqueID raw value. 0 / negative-invalid never resolves.

`ActorUniqueID` 的原始值。0 和负数是无效值，永远解析不到。

## 4e5e2e46a6

>
> Container reference — "owner + which container".
>   which: 0=inventory 1=ender_chest 2=armor 3=offhand 4=block container.
>   player: valid for which 0..3.   dim/x/y/z: valid for which == 4.

容器引用，即「所有者 + 哪一个容器」。

- `which`：0=物品栏，1=末影箱，2=盔甲，3=副手，4=方块容器。
- `player`：`which` 为 0 到 3 时有效。`dim`/`x`/`y`/`z`：`which == 4` 时有效。

## eec3a9b631

> Actor sink (list_actors).

实体回调（`list_actors`）。
