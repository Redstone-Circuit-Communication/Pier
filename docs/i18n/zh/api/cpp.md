## 315dcf48bd

>  One player's locator bar, before the engine puts the other players on it.

一个玩家的定位栏，在引擎把其他玩家放上去之前。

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

## 66b034f25a

> (G) Player::getSelectedItemSlot; set via player_set_selected_slot

（G）Player::getSelectedItemSlot；写入用 player_set_selected_slot。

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

## d82cf3ff78

> (G) Player::canUseAbility needs an ability index: use player_can_use_ability

（G）Player::canUseAbility 需要能力编号：请用 player_can_use_ability。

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

## 6d86997c1e

> (G) the PIER_INPUT_* categories the server has locked, bit n for category n; write via player_set_input_lock

（只读）服务器锁住的 PIER_INPUT_* 分组，第 n 位对应分组 n；用 player_set_input_lock 写入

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

## c3b08f181b

> raw player spawn point, empty if absent; not the world fallback

玩家自己的原始重生点，没有时为空；不是世界的后备出生点。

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

## b72f78341d

> Serialized item id of the local player's main hand; empty for no item

本地玩家主手物品的序列化标识，空手时为空字符串。

## 719adc831f

> Latest client block hit as decimal x y z separated by spaces; empty on a miss or entity

客户端最近一次命中的方块坐标，以空格分隔的十进制 x y z 表示。未命中或命中实体时为空字符串。

## fdee370496

> World camera as space-separated eye, right, up, forward triples and horizontal and vertical projection scales

以空格分隔的世界相机数据：视点、右、上、前方向各三个分量，以及水平和垂直投影倍率。

## e5763f4b27

> Cell adjacent to the targeted block face as x y z; empty on a miss or entity

命中方块面相邻格的 x y z 坐标；未命中或命中实体时为空字符串。

## 57518ba675

> Code of the language the game is shown in, such as zh_CN; fails before it has one

游戏界面用的语言的代码，如 zh_CN；游戏还没选定语言时读不到

## 86b16f4019

> Log a message through the mod's own LeviLamina logger.
> level: -1=Off, 0=Fatal, 1=Error, 2=Warn, 3=Info, 4=Debug, 5=Trace
> (mirrors ll::io::LogLevel). Thread-safe.

通过模组自己的 LeviLamina 日志器写一条日志。`level`：-1=Off，0=Fatal，1=Error，2=Warn，3=Info，4=Debug，5=Trace（对应 `ll::io::LogLevel`）。线程安全。

## 1de24a7072

> Current gaming status: 0=Default, 1=Starting, 2=Running, 3=Stopping
> (mirrors ll::GamingStatus). Thread-safe.

当前的运行状态：0=Default，1=Starting，2=Running，3=Stopping（对应 `ll::GamingStatus`）。线程安全。

## a1f2c25754

> Drop a task scheduled by this mod if it has not run yet. Returns true
> if a pending task was actually dropped, and its `release` is called
> before this returns. Safe to call from any thread and from inside
> another task.

丢弃本 mod 安排的、尚未运行的任务。确实丢弃了一个待运行任务时返回 true，
 并在返回之前调用它的 `release`。可以在任何线程、也可以在另一个任务内部调用。

## fd067b65d1

> Number of tasks this mod still has pending. Intended for a mod to
> assert it has drained its own work in on_disable / on_unload, which is
> a precondition for being marked "reload_safe" in its manifest.

这个模组还有多少个待执行的任务。供模组在 `on_disable` / `on_unload` 里确认自己的工作已经清空，这是在清单里标记 `"reload_safe"` 的前提。

## 99d457e94b

> The fingerprint of this host's PierApi cut to its first `table_size` bytes, computed as
> PIER_ABI_TABLE_LAYOUT is; 0 when that is not where the released table or a slot added
> to it ends. A mod that was built against added slots asks for its own sizeof(PierApi)
> at load, after struct_size and before it calls one of them, and refuses the host unless
> the answer is its PIER_ABI_TABLE_LAYOUT. Thread-safe.

把这个宿主的 PierApi 截到前 `table_size` 个字节，按 `PIER_ABI_TABLE_LAYOUT` 的算法得到的指纹；如果那个位置既不是发布时的表尾，也不是后来追加的某个槽位的末尾，返回 0。照着追加过的槽位编译的 mod，在加载时先检查 `struct_size`，再用自己的 `sizeof(PierApi)` 来问，答案不是自己的 `PIER_ABI_TABLE_LAYOUT` 就拒绝这个宿主，然后才能调用追加的槽位。线程安全。

## 7bc41b5832

> Remove a listener previously returned by subscribe_event. Server thread only.

移除之前由 `subscribe_event` 返回的监听器。只能在服务器线程调用。

## df875e344a

> Enumerate all currently registered event ids. Server thread only.

列出当前已注册的所有事件 id。只能在服务器线程调用。

## 45d988849d

> Enumerate event IDs on the server thread. False means enumeration did not finish;
> discard even IDs already delivered to the sink. An empty successful list is valid.

在服务器线程上枚举事件 ID。返回 false 表示枚举没有完成，即使已经交给 sink 的 ID 也要丢弃。
成功返回的空列表是有效的。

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

## 8ef2a1343c

> Returns the mods root directory path, such as "C:\BDS\mods" on Windows.
> This is the directory where LeviLamina loads mods from (ll::mod::getModsRoot()).

返回 mods 根目录的路径，例如 Windows 上的 "C:\BDS\mods"。
 LeviLamina 就是从这个目录加载 mod 的（ll::mod::getModsRoot()）。

## 5579cb9829

> Enumerates all currently loaded pier mods. For each mod, calls sink with SNBT
> containing {name:"mod_name",version:"1.0.0",dir:"C:/BDS/mods/mod_name"}.

枚举当前已加载的所有 pier mod。对每个 mod，用 SNBT
 {name:"mod_name",version:"1.0.0",dir:"C:/BDS/mods/mod_name"} 调用一次 sink。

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

## a514e9c63e

> Sinks one directory of `mod`, a PIER_DIR_* value, as LeviLamina keeps it for that mod:
> where its manifest is, and its data, config and lang directories under it. A mod
> finds its files here and never builds the path from a folder name, which LeviLamina
> has changed before. The directory may not exist yet; the mod creates it. False for an
> unknown `which` or a handle that is not a loaded mod.

输出 `mod` 的某个目录（一个 PIER_DIR_* 值），按 LeviLamina 为这个 mod 保存的位置：清单所在的目录，
 以及其下的 data、config、lang 目录。mod 在这里找自己的文件，从不按文件夹名拼路径——LeviLamina 改过这个名字。
 目录可能还不存在，由 mod 自己创建。`which` 未知或句柄不是已加载的 mod 时返回 false。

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

## b9a41fdd84

> Sets a game rule, named in any case, for the server and its clients. `value` is true or
> false, a number, or a word the rule has for one of its numbers, as playerWaypoints has
> off and everyone. False for an unknown rule and for a value the rule does not take.

设置一条游戏规则，对服务器和所有客户端生效，规则名不分大小写。`value` 可以是 true 或 false、一个数字，或者规则给某个数字起的名字，例如 playerWaypoints 有 off 和 everyone。规则不存在，或者规则不接受这个值时返回 false。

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

## d34b7f5a17

> Reads one PIER_WPROP_* value of dimension `dim` into *out. Returns false, leaving *out
> alone, for an unknown key, a dimension that does not exist, or a level
> that is not ready. A custom dimension not built yet is built by this call, the same as
> a block read from it would build it.

把维度 `dim` 的一个 PIER_WPROP_* 值读进 *out。键未知、维度不存在或关卡尚未就绪时返回 false，
 *out 不变。还没构建的自定义维度会被这次调用构建，和从中读取一个方块时一样。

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

## ae6a599c44

> Installs or replaces a data-only native natural-spawn candidate profile for one
> dimension. The profile selects canonical entity identifiers already present in
> Bedrock's biome spawn tables; their behavior-pack MobSpawnRules remain native and
> continue to evaluate brightness, height, fluids, blocks, distance, difficulty,
> world age and entity-specific conditions. Bedrock then performs placement, space,
> collision, density, herd, cap and spawn-event processing. The optional rules object
> adds cheap profile gates for brightness, height and surface/fluid kind. An empty
> payload removes this mod-owned profile; {entries:[]} suppresses natural candidates
> in the dimension. Server thread only. Released automatically on mod unload.

为一个维度安装或替换纯数据的原生自然刷怪候选配置。只能选择 Bedrock 群系刷怪表中已有的实体标识符；行为包的 `MobSpawnRules` 仍由引擎检查亮度、高度、流体、方块、距离、难度、世界年龄及实体特有条件。随后的放置、空间、碰撞、密度、成群数量、上限和生成事件也由 Bedrock 处理。可选的 `rules` 对亮度、高度及地表或流体类别再加一层筛选。空字符串移除本插件的配置；`{entries:[]}` 禁止此维度的自然候选。仅限服务端线程；插件卸载时自动释放。

## 49b8b73104

> Keeps the chunks that cover the block columns min to max of a dimension loaded and
> ticking, whether or not a player is near, until chunk_release or until the mod
> unloads. Nothing of it is saved with the world, so a server that stops in between
> leaves nothing behind, which an area of /tickingarea does. The chunks load over the
> next ticks and level_chunks_loaded says when they are there. Returns the hold, or 0 for
> a dimension that is not there, corners the wrong way round, or a side longer than 255
> chunks. Server thread only.

让覆盖 min 到 max 这些方块列的区块保持加载并计算，不管附近有没有玩家，直到调用 chunk_release 或者模组卸载。这件事不会随世界存档，所以服务器中途停止也不会留下什么，而 `/tickingarea` 的常加载区域会留下。区块在之后几刻内陆续加载，用 level_chunks_loaded 查询是否已经加载完。返回这次保持的编号；维度不存在、两个角的顺序颠倒，或者某一边超过 255 个区块时返回 0。只能在服务器线程调用。

## de82ef330c

> Ends a hold; the chunks unload as they would have without it. False for one that is not
> the calling mod's or has ended. Server thread only.

结束一次保持，区块按没有它时那样卸载。编号不属于调用方，或者已经结束时返回 false。只能在服务器线程调用。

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

## 26ad376d99

> Stops everything inside a box until region_release, or until the mod unloads or the
> world closes: neighbor updates, scheduled and random ticks, block entities, redstone,
> entities, liquids, pistons and explosions from outside, hoppers beside it. Pending
> ticks keep their distance and run out after the release.
> Players can still build and break inside, and commands, scripts and mods can write; no
> update follows from it. A lever can be turned and takes effect at the release. Players
> and what they ride move freely. Corners are inclusive, up to 1024 blocks a side.
> Returns the hold, or 0 for a dimension that is not ready, corners the wrong way round,
> a longer side, or hooks this version does not allow. Server thread only.

停住一块区域里的一切，直到调用 region_release、模组卸载或世界关闭：邻居更新、计划刻和随机刻、方块实体、红石、实体、从外面来的液体、活塞和爆炸，以及旁边的漏斗。还没执行的计划刻保持彼此的间隔，解除之后再依次执行。

玩家仍然可以在里面建造和破坏，命令、脚本和模组也可以写入，但都不会引发更新。拉杆可以拨动，解除时才生效。玩家和玩家骑乘的东西照常移动。两个角都包含在内，每边最多 1024 格。

返回这次冻结的编号。维度没准备好、两个角的大小颠倒、某一边太长，或者这个版本装不上所需的钩子时返回 0。只能在服务端线程调用。

## 6d8c1f1907

> Ends a hold with one of the next two ticks, the one on the beat redstone was stopped
> on. False for one that is not the calling mod's or is ending already. Thread-safe.

解除一次冻结。会在接下来两刻中的某一刻生效，也就是和红石停住时同一拍的那一刻。编号不属于调用它的模组，或者正在解除时返回 false。线程安全。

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

## 8f04553ecd

> Sets ability `ability` (an AbilitiesIndex) to `value`: 0 or 1 for an on/off ability, the
> number for FlySpeed and the other values. The engine's LayeredAbilities::setAbility moves
> the player to the Custom permission level, which ships to the client with the ability layer,
> so the level is put back to what it was; player_set_permission_level changes the level.
> While the player is in a loading screen, at join or after a dimension change, the engine
> sets a server-only LoadingScreen layer that denies build, mine, doors, containers and
> both attacks; a value written for one of those is stored and applies once the engine
> removes the layer, and player_can_use_ability answers from the layer until then. A
> dedicated server writes at any time. The client build refuses a write until the player
> has finished joining (Player::isPlayerInitialized); simulated players are exempt.

把能力 `ability`（一个 AbilitiesIndex）设为 `value`：开关类能力写 0 或 1，FlySpeed 等数值类写数值。引擎的 LayeredAbilities::setAbility 会把玩家切到 Custom 权限等级，这个等级随能力层一起发给客户端，所以写完会把等级放回原来的值；改等级用 player_set_permission_level。玩家处在加载画面时（进服或换维度之后），引擎会在服务端挂一个只在服务端生效的 LoadingScreen 层，禁止建造、挖掘、门和开关、容器以及两种攻击；这时写这几位会先存下，等引擎撤掉这一层后生效，在那之前 player_can_use_ability 按这一层回答。专用服务器任何时候都可以写。客户端构建在玩家完成进入（Player::isPlayerInitialized）之前拒绝写入；模拟玩家不受限制。

## 2f0e6faa2e

> Writes "1" when the player may use ability `ability` (an AbilitiesIndex), else "0".
> Player::canUseAbility.

玩家可以使用能力 `ability`（一个 AbilitiesIndex）时写入 "1"，否则写入 "0"。Player::canUseAbility。

## 285bb54ba5

> Selects hotbar slot `slot`. Player::setSelectedSlot.

选中快捷栏槽位 `slot`。Player::setSelectedSlot。

## 9cc44c13b7

> Exchanges main inventory slots `from` and `to` on the server; refresh the inventory to send
> the contents to its owner.

在服务器上交换主物品栏的槽位 `from` 和 `to`；刷新物品栏才会把内容发给玩家。

## e4d465af1c

> On a client host, asks the server to exchange main inventory slots `from` and `to` of the
> local player through a normal inventory transaction. False without a local player, or when
> `sel` is another player.

在客户端宿主上，通过一次正常的物品栏事务，请求服务器交换本地玩家主物品栏的槽位 `from` 和 `to`。
 没有本地玩家，或 `sel` 是其他玩家时返回 false。

## e689492fc1

> Gives the item `item_snbt` to the player. ItemStack::fromTag, then Player::addAndRefresh.

把物品 `item_snbt` 给玩家。先 ItemStack::fromTag，再 Player::addAndRefresh。

## 598fb342de

> Sets the player's respawn point to x, y, z in dimension `dim`, any registered dimension.
> Player::setRespawnPosition.

把玩家的重生点设为维度 `dim`（任何已注册维度）中的 x, y, z。Player::setRespawnPosition。

## 41b4b4d796

> Clears the player's own respawn point (bed, anchor or command), so the world's spawn
> applies.

清除玩家自己的重生点（床、重生锚或命令设置的），改用世界的出生点。

## 1f320f0010

> Restores an exact personal respawn point from `spawn_snbt`, `{dim,x,y,z,bx,by,bz}` as
> PIER_PSTR_PERSONAL_SPAWN reads it.

从 `spawn_snbt` 恢复精确的个人重生点，格式为 PIER_PSTR_PERSONAL_SPAWN 读出的 `{dim,x,y,z,bx,by,bz}`。

## 73893a8f0b

> True when the player has no external container open and nothing in a temporary UI slot, such
> as the cursor. Changes nothing.

玩家没有打开外部容器、临时 UI 槽位（例如光标）里也没有物品时为 true。不做任何改动。

## a748676ef2

> True when the engine is not holding back this player's saves for a dimension transfer.

引擎没有因为维度转移而暂缓保存这名玩家时为 true。

## 36601c0f4d

> True when player_checkpoint can run for this player now: an authenticated player on a server
> whose level storage is open. Changes nothing.

player_checkpoint 现在能为这名玩家执行时为 true：已认证的玩家，且服务器的关卡存储已打开。
 不做任何改动。

## 943adb79be

> Saves this online player and confirms that the saved record carries the actor tag `tag`.
> Server thread only.

保存这名在线玩家，并确认保存的记录带有实体标签 `tag`。只能在服务器线程调用。

## a61eaa16ee

> Clears the title on the player's screen with a SetTitlePacket.

用 SetTitlePacket 清除玩家屏幕上的标题。

## 454acfb813

> Shows `text` in title slot `slot`: 0 title, 1 subtitle, 2 action bar. The text goes in a
> SetTitlePacket as written.

在标题槽位 `slot` 显示 `text`：0 标题，1 副标题，2 动作栏。文本原样放进 SetTitlePacket。

## 89c8bdf520

> Adds `xp` experience points. Player::addExperience.

增加 `xp` 点经验。Player::addExperience。

## e216ecc5f2

> Adds `levels` experience levels; a negative value takes them away. Player::addLevels.

增加 `levels` 级经验等级；负数则扣除。Player::addLevels。

## c109d478ba

> Mounts the player on actor `vehicle`. Player::startRiding.

让玩家骑上实体 `vehicle`。Player::startRiding。

## 11ce71ceaf

> Dismounts the player. Player::stopRiding.

让玩家下坐骑。Player::stopRiding。

## 1db1238a2a

> Makes the player attack actor `target`. Player::attack.

让玩家攻击实体 `target`。Player::attack。

## 506ff64858

> Drops the item `item_snbt` from the player, thrown in a random direction when `randomly`.
> Player::drop.

让玩家丢出物品 `item_snbt`，`randomly` 时朝随机方向抛出。Player::drop。

## 6220e45842

> Makes the player interact with actor `target`, as a right click does. Player::interact.

让玩家与实体 `target` 交互，相当于右键。Player::interact。

## 3696677e8d

> Starts using the item `item_snbt` for `duration` ticks. Player::startUsingItem.

开始使用物品 `item_snbt`，持续 `duration` tick。Player::startUsingItem。

## 69677e8bb3

> Stops using the item in use. Player::stopUsingItem.

停止使用正在使用的物品。Player::stopUsingItem。

## d44f6b69a7

> Sets the player's chunk view radius to `radius`. Player::setChunkRadius.

把玩家的区块视距设为 `radius`。Player::setChunkRadius。

## e4452d22f0

> Sets the seed of the player's enchanting table offers. Player::setEnchantmentSeed.

设置玩家附魔台选项的种子。Player::setEnchantmentSeed。

## 2b6b228059

> Shows the boss bar of actor `boss` to the player. Player::registerTrackedBoss.

向玩家显示实体 `boss` 的 Boss 血条。Player::registerTrackedBoss。

## f7cdf9e47b

> Hides the boss bar of actor `boss` from the player. Player::unRegisterTrackedBoss.

对玩家隐藏实体 `boss` 的 Boss 血条。Player::unRegisterTrackedBoss。

## 245722ade7

> Plays the emote with piece id `piece_id`. Player::playEmote.

播放部件 id 为 `piece_id` 的表情。Player::playEmote。

## 2b2196a121

> Sends every chunk around the player again. Player::resendAllChunks.

把玩家周围的所有区块重新发送一遍。Player::resendAllChunks。

## 90f3d593ef

> Opens the player's inventory screen. Player::openInventory.

打开玩家的物品栏界面。Player::openInventory。

## d58eae90c7

> Shows a sidebar to this player alone. `spec` is the objective name, the title and then one
> line per row, separated by line breaks.

只向这名玩家显示一个侧边栏。`spec` 依次是计分项名、标题，然后每行一条，用换行分隔。

## ae61c4c0c4

> Removes the sidebar objective `objective` that player_sidebar_set showed to this player.

移除 player_sidebar_set 向这名玩家显示的侧边栏计分项 `objective`。

## 7272fd4a9b

> Wakes the player, forcefully when `forceful`; false when the player is not asleep.
> Player::stopSleepInBed.

叫醒玩家，`forceful` 时强制叫醒；玩家没在睡觉时返回 false。Player::stopSleepInBed。

## 775444e741

> Adds `amount` food exhaustion; `amount` is positive. Player::causeFoodExhaustion.

增加 `amount` 点饥饿消耗，`amount` 为正数。Player::causeFoodExhaustion。

## 13a1dc62b2

> Sends the current ability layers and permissions to this player.

向此玩家同步当前的能力层和权限。

## 5b9fac3294

> Feeds the player the food value of the item `item_snbt`. Player::eat.

让玩家获得物品 `item_snbt` 的食物值。Player::eat。

## 7cf003de14

> Sets the permission level: 0 Visitor, 1 Member, 2 Operator, 3 Custom.
> LayeredAbilities::setPlayerPermissions, then an UpdateAbilitiesPacket;
> PIER_PPROP_PERMISSION_LEVEL reads it. Refused on the client build until the player has
> finished joining, like player_set_ability.

设置权限等级：0 Visitor、1 Member、2 Operator、3 Custom。先 LayeredAbilities::setPlayerPermissions，再发一个 UpdateAbilitiesPacket；PIER_PPROP_PERMISSION_LEVEL 读取它。客户端构建在玩家完成进入之前拒绝，和 player_set_ability 一样。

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

## 1cb3203f9f

> Shows block `block` (an id such as "minecraft:barrier") at x y z of the player's
> dimension to this player alone; the world and every other player keep the real block.
> An empty `block` shows the real block again. The client keeps what it was shown until
> that block changes or its chunk is sent again, so a caller that moves a shown block
> restores the old place. False for a player offline, an unknown id, or a packet this
> version builds differently. Server thread only.

只对这个玩家，在他所在维度的 x y z 处显示方块 `block`（如 "minecraft:barrier" 这样的 id）；世界本身和其他玩家
 看到的仍是真实方块。`block` 为空时重新显示真实方块。客户端会一直显示收到的方块，直到那个方块变化或所在区块
 被重新发送，所以挪动显示位置的调用方要把旧位置恢复回来。玩家不在线、id 未知、或本版本构造的数据包格式不同时
 返回 false。仅限服务器线程。

## e7d5ca5bb4

> Locks or frees one group of the player's own inputs, a PIER_INPUT_* value, as
> /inputpermission does. The server keeps the lock and tells the client. An input that
> two locked groups share stays locked until both are free. PIER_PPROP_INPUT_LOCKS reads
> what is locked. False for a player offline or an unknown group. Server thread only.

锁住或放开玩家自己的一组输入（PIER_INPUT_* 的值），效果与 /inputpermission 相同。锁由服务器保管，并告知客户端。两组输入都包含的动作，要等两组都放开才会放开。用 PIER_PPROP_INPUT_LOCKS 读取哪些被锁住。玩家不在线或者分组未知时返回 false。只能在服务器线程调用。

## 13e7b0daba

> Full Actor::save NBT as SNBT.

完整的 `Actor::save` NBT，以 SNBT 给出。

## 140f8557e4

> Kills the actor. Actor::kill.

杀死实体。Actor::kill。

## f55ad18597

> Removes the actor without killing it, so it drops nothing. Actor::despawn.

移除实体而不杀死它，所以不会掉落任何东西。Actor::despawn。

## 2d61c6521e

> Heals the actor by `amount`. Actor::heal.

为实体恢复 `amount` 点生命。Actor::heal。

## 62f53a310a

> Sets the actor on fire for `seconds` seconds. Actor::setOnFire.

让实体着火 `seconds` 秒。Actor::setOnFire。

## 1c2728eaf5

> Moves the actor to x, y, z in dimension `dim`, any registered dimension. Actor::teleport.

把实体移到维度 `dim`（任何已注册维度）中的 x, y, z。Actor::teleport。

## cec83fd57c

> Sets the actor's name tag to `name`. Actor::setNameTag.

把实体的名牌设为 `name`。Actor::setNameTag。

## 3256668a30

> Adds tag `tag`; writes "1" when the set of tags changed, else "0". Actor::addTag.

添加标签 `tag`；标签集合有变化时写入 "1"，否则写入 "0"。Actor::addTag。

## cafde8d28b

> Removes tag `tag`; writes "1" when the set of tags changed, else "0". Actor::removeTag.

移除标签 `tag`；标签集合有变化时写入 "1"，否则写入 "0"。Actor::removeTag。

## 474f3bb600

> Writes "1" when the actor has tag `tag`, else "0". Actor::hasTag.

实体带有标签 `tag` 时写入 "1"，否则写入 "0"。Actor::hasTag。

## fbc4637d25

> Gives the actor the effect named `effect` for `ticks` ticks at `amplifier`, with particles
> when `visible`. MobEffect::getByName, then Actor::addEffect.

给实体施加名为 `effect` 的效果，持续 `ticks` tick，等级为 `amplifier`，`visible` 时显示粒子。
 先 MobEffect::getByName，再 Actor::addEffect。

## 81c9843b4f

> Removes the effect named `effect`. Actor::removeEffect.

移除名为 `effect` 的效果。Actor::removeEffect。

## 9edeb8d585

> Removes every effect. Actor::removeAllEffects.

移除所有效果。Actor::removeAllEffects。

## 2036bafbe3

> Deals `damage` to the actor from a generic damage source. Actor::hurt.

以通用伤害来源对实体造成 `damage` 点伤害。Actor::hurt。

## 0ef165a086

> Writes the current value of the attribute named `name`, such as "minecraft:health".

写入名为 `name` 的属性（例如 "minecraft:health"）的当前值。

## 2c2dd13efc

> Writes the attribute named `name` as JSON `{current, min, max, default}`.

把名为 `name` 的属性写成 JSON `{current, min, max, default}`。

## 9151d49114

> Sets the actor's variant. Actor::setVariant.

设置实体的变种。Actor::setVariant。

## 24537fa982

> Sets the actor's mark variant. Actor::setMarkVariant.

设置实体的标记变种。Actor::setMarkVariant。

## 2f9beb1f4d

> Keeps the actor from despawning. Actor::setPersistent.

让实体不会自然消失。Actor::setPersistent。

## 03b23cf31e

> Leashes the actor to actor `holder`. Actor::setLeashHolder.

用拴绳把实体拴到实体 `holder` 上。Actor::setLeashHolder。

## b2d39993c4

> Makes the actor invisible, or visible again. Actor::setInvisible.

让实体隐身，或恢复可见。Actor::setInvisible。

## 3937bee457

> Makes the actor sneak, or stand. Actor::setSneaking.

让实体潜行，或站起。Actor::setSneaking。

## 564c5a3fee

> Shows the actor's name tag, or hides it. Actor::setNameTagVisible.

显示或隐藏实体的名牌。Actor::setNameTagVisible。

## 459df72d2e

> Sets the actor's target to actor `target`. Actor::setTarget.

把实体的目标设为实体 `target`。Actor::setTarget。

## 471c2c6f96

> Sets the actor's owner to actor `owner`. Actor::setOwner.

把实体的主人设为实体 `owner`。Actor::setOwner。

## 1bedaaa2fc

> Deals `damage` fire damage. Actor::burn.

造成 `damage` 点火焰伤害。Actor::burn。

## a479be5a6c

> Puts out the fire on the actor. Actor::extinguishFire.

扑灭实体身上的火。Actor::extinguishFire。

## 30c1b655f0

> Sets the velocity to x, y, z in blocks per tick. Actor::setVelocity.

把速度设为 x, y, z（每 tick 的方块数）。Actor::setVelocity。

## 8c100cd553

> Adds the impulse x, y, z to the velocity. Actor::applyImpulse.

把冲量 x, y, z 加到速度上。Actor::applyImpulse。

## 611205d3c4

> Sets the text shown under the actor's name; false when the actor has no score tag.

设置显示在实体名字下方的文本；实体没有分数标签时返回 false。

## fb3437bf17

> Sets the actor's skin id. Actor::setSkinID.

设置实体的皮肤 id。Actor::setSkinID。

## c71c0a7c6a

> Sets the actor's strength. Actor::setStrength.

设置实体的强度。Actor::setStrength。

## 2e31ce1441

> Dismounts everything riding the actor. Actor::removeAllPassengers.

让骑在实体上的所有东西下来。Actor::removeAllPassengers。

## 1841478694

> Fires the entity event named `event` on the actor. Actor::executeEvent.

在实体上触发名为 `event` 的实体事件。Actor::executeEvent。

## 4e6824c259

> Makes the actor sit, or stand. Actor::setSitting.

让实体坐下，或站起。Actor::setSitting。

## 3613fce33b

> Mounts the actor on actor `vehicle_id`; with `force` it mounts even where the vehicle has no
> free seat. Actor::startRiding.

让实体骑上实体 `vehicle_id`；有 `force` 时即使坐骑没有空位也会骑上。Actor::startRiding。

## 032e0e72ea

> Sets the current value of the attribute named `name`. BaseAttributeMap::setCurrentValue.

设置名为 `name` 的属性的当前值。BaseAttributeMap::setCurrentValue。

## 2867dcad6d

> Sets the maximum of the attribute named `name`. BaseAttributeMap::setMaxValue.

设置名为 `name` 的属性的最大值。BaseAttributeMap::setMaxValue。

## 89e7486fac

> Sets the default value of the attribute named `name`. BaseAttributeMap::setDefaultValue.

设置名为 `name` 的属性的默认值。BaseAttributeMap::setDefaultValue。

## 75056cbeb3

> Writes a JSON array of the names of the attributes this actor has, among the ones the
> attribute slots know.

写入一个 JSON 数组，列出这个实体拥有的、属性槽位认识的那些属性的名字。

## a27c927e35

> Sets the actor's rotation to `pitch` and `yaw` in degrees. Actor::setRotationWrapped.

把实体的朝向设为俯仰角 `pitch` 和偏航角 `yaw`（单位为度）。Actor::setRotationWrapped。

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

## 07434a619e

> Keeps projectiles that rest in a block, such as arrows and tridents, where they were
> saved when their chunk loads. The engine's first collision pass pushes an embedded one
> out of its block, and it falls. Only one whose block is still there is put back.
> Off by default, and on while any mod asks for it. A mod's request ends with it or with
> `enabled` false. False if a hook could not be installed. Thread-safe.

让扎在方块里的弹射物（例如箭和三叉戟）在所在区块加载时留在存档时的位置。引擎的第一次碰撞会把嵌在方块里的弹射物推出来，它随后就掉下去了。只有扎着的那个方块还在时才会放回去。

默认关闭，只要有一个模组要求就生效。模组卸载，或者把 `enabled` 设为 false，本模组的要求就结束。钩子装不上时返回 false。线程安全。

## bc19cef3ce

> Puts a projectile to rest in the block its StuckToBlockPos names, as an arrow or a
> trident rests that has hit it. One that edit_spawn_entity_nbt makes from a saved one is
> pushed out of its block by the engine's collision pass and falls; this call, in the
> same tick, puts it back. x, y, z is where it rests and hit_* the point it struck, both
> world coordinates within that block. Nothing of the hit happens again.
> False for an actor that is not a projectile or is moving, for points outside the block,
> and for a block that is air or not loaded. Server thread only.

让弹射物停在它的 StuckToBlockPos 所指的方块上，就像箭或三叉戟射中之后停在那里一样。edit_spawn_entity_nbt 由存档数据生成的弹射物，会被引擎的碰撞处理挤出方块，然后掉落；在同一刻调用它，就能放回去。x、y、z 是它停的位置，hit_* 是它击中的点，都是世界坐标，都要在那个方块之内。击中时发生的事不会再发生一次。实体不是弹射物或者正在运动、有一个点在方块之外、方块是空气或没有加载时返回 false。只能在服务端线程调用。

## 265ef68060

> §D blocks & block entities

§D 方块与方块实体

## d371b974bd

> Writes "1" when the block at x, y, z in `dim` has tag `tag`, else "0". Block::hasTag.

维度 `dim` 中 x, y, z 处的方块带有标签 `tag` 时写入 "1"，否则写入 "0"。Block::hasTag。

## 668b661589

> Breaks the block at x, y, z in `dim` with its drops, as /setblock does in destroy mode;
> false when nothing was broken. Level::destroyBlock.

连同掉落物破坏维度 `dim` 中 x, y, z 处的方块，和 /setblock 的 destroy 模式一样；没有破坏任何东西时
 返回 false。Level::destroyBlock。

## 43d254749e

> Writes the block at x, y, z in `dim` as item SNBT. `options` "without_data" leaves out the
> data of its block actor.

把维度 `dim` 中 x, y, z 处的方块写成物品 SNBT。`options` 为 "without_data" 时不包含其方块实体的数据。

## d61f0ab2cf

> BlockActor::save (with default SaveContext) as SNBT; false if none there.

`BlockActor::save`（使用默认的 `SaveContext`）的结果，以 SNBT 给出；那个位置没有方块实体时返回 false。

## 1f2268a2d2

> Block: state get/set, collision shape (dedicated fns)

方块：读写状态、碰撞形状（专用函数）

## 072acab6d4

> §E items (SNBT value objects) & containers

§E 物品（SNBT 值对象）与容器

## 5c74420a5c

> Writes `item_snbt` with the custom name `name`. ItemStackBase::setCustomName.

写出改成自定义名称 `name` 的 `item_snbt`。ItemStackBase::setCustomName。

## e785aa00c1

> Writes `item_snbt` with damage `damage`. ItemStackBase::setDamageValue.

写出损耗值改为 `damage` 的 `item_snbt`。ItemStackBase::setDamageValue。

## 7edde9121a

> Writes `item_snbt` with stack size `count`.

写出堆叠数量改为 `count` 的 `item_snbt`。

## ba15b8ba3d

> Writes `item_snbt` with the lore `lore_snbt`, an SNBT list of lines such as ["l1","l2"].
> ItemStackBase::setCustomLore.

写出说明文字改为 `lore_snbt` 的 `item_snbt`；`lore_snbt` 是由各行组成的 SNBT 列表，例如
 ["l1","l2"]。ItemStackBase::setCustomLore。

## 56e65701e3

> Writes `item_snbt` made unbreakable, or breakable again. ItemStackBase::setUnbreakable.

写出设为不可破坏（或恢复可破坏）的 `item_snbt`。ItemStackBase::setUnbreakable。

## 11541f32d5

> Writes `item_snbt` after `damage` points of wear. ItemStackBase::hurtAndBreak.

写出承受 `damage` 点磨损之后的 `item_snbt`。ItemStackBase::hurtAndBreak。

## 15a8a24db4

> Writes `item_snbt` with anvil repair cost `cost`. ItemStackBase::setRepairCost.

写出铁砧修复花费改为 `cost` 的 `item_snbt`。ItemStackBase::setRepairCost。

## 63e65390e3

> Writes `item_snbt` with the enchantment `enchant`, written "name:level".

写出加上附魔 `enchant`（写作 "name:level"）的 `item_snbt`。

## f9ae4c8481

> Writes `item_snbt` without its enchantments. ItemStackBase::removeEnchants.

写出去掉所有附魔的 `item_snbt`。ItemStackBase::removeEnchants。

## 8870e979d4

> Writes `item_snbt` without its lore. ItemStackBase::clearCustomLore.

写出去掉说明文字的 `item_snbt`。ItemStackBase::clearCustomLore。

## d18f60ed30

> Writes `item_snbt` without its custom name. ItemStackBase::resetHoverName.

写出去掉自定义名称的 `item_snbt`。ItemStackBase::resetHoverName。

## 1b65dc49f2

> Writes `item_snbt` that may break only the blocks in `blocks_snbt`, an SNBT list of names.
> ItemStackBase::setCanDestroy.

写出只能破坏 `blocks_snbt` 中方块的 `item_snbt`；`blocks_snbt` 是方块名的 SNBT 列表。
 ItemStackBase::setCanDestroy。

## dad6119390

> Writes `item_snbt` that may be placed only on the blocks in `blocks_snbt`, an SNBT list of
> names. ItemStackBase::setCanPlaceOn.

写出只能放在 `blocks_snbt` 中方块上的 `item_snbt`；`blocks_snbt` 是方块名的 SNBT 列表。
 ItemStackBase::setCanPlaceOn。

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

## 09bff53b41

> Adds a dummy objective `objective` shown as `display`. Scoreboard::addObjective.

新增一个 dummy 类型的计分项 `objective`，显示名为 `display`。Scoreboard::addObjective。

## bade00c331

> Removes objective `objective`. Scoreboard::removeObjective.

移除计分项 `objective`。Scoreboard::removeObjective。

## 99d087daf2

> Writes the objectives as SNBT `[{name,display},…]`. Scoreboard::getObjectives.

把所有计分项写成 SNBT `[{name,display},…]`。Scoreboard::getObjectives。

## 793c473cac

> Writes the score of `name`, a player or fake player name, in `objective`.
> Objective::getPlayerScore.

写入 `name`（玩家名或虚拟玩家名）在 `objective` 中的分数。Objective::getPlayerScore。

## ce63ab513c

> Sets the score of `name` in `objective` to `value` and writes the new score.

把 `name` 在 `objective` 中的分数设为 `value`，并写入新分数。

## 44b1eec375

> Adds `value` to the score of `name` in `objective` and writes the new score.

给 `name` 在 `objective` 中的分数加上 `value`，并写入新分数。

## 6586cc287e

> Takes `value` from the score of `name` in `objective` and writes the new score.

从 `name` 在 `objective` 中的分数里减去 `value`，并写入新分数。

## 0df8fb5021

> Removes the score of `name` from `objective`. Scoreboard::resetPlayerScore.

从 `objective` 中删除 `name` 的分数。Scoreboard::resetPlayerScore。

## 63e8052e17

> Shows `objective` in display slot `slot`: "sidebar", "list" or "belowname".

在显示位置 `slot`（"sidebar"、"list" 或 "belowname"）显示 `objective`。

## 974fe0a0df

> Clears display slot `slot`.

清空显示位置 `slot`。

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

## dacbbf2df4

> Formats a live tag for display in chat, with engine colors and indentation. Server thread.
> source 0 reads block serialization, 1 reads its block entity at (dim,x,y,z), 2 saves actor,
> and 3 saves that player's selected item. Only block sources use the coordinates.
> path is a JSON array of compound keys (strings) and list indices (unsigned integers);
> [] selects the whole tag. The synchronous sink receives the text once. Returns false for
> an unavailable source, a missing or invalid path, or a failed save.

把一个实时的标签格式化成可在聊天里显示的文本，带引擎的颜色和缩进。服务器线程。source 为 0 读方块的
 序列化，1 读 (dim,x,y,z) 处的方块实体，2 保存实体，3 保存那名玩家选中的物品。只有方块来源使用坐标。
 path 是由复合键（字符串）和列表下标（无符号整数）组成的 JSON 数组；[] 表示整个标签。同步的 sink
 只收到一次文本。来源不可用、路径缺失或无效、保存失败时返回 false。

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

## 51bc239b2b

> Reads one PIER_CPROP_* value into *out. Returns false, leaving *out alone, for an
> unknown key, a client that has no instance yet, or a key about the
> local player while the client is not in a world. A flag reads 1 or 0.

把一个 PIER_CPROP_* 值读进 *out。键未知、客户端还没有实例，或者询问本地玩家相关的键而客户端不在世界里
 时，返回 false，*out 不变。标志读为 1 或 0。

## d6edb4442a

> Reads one PIER_CSTR_* value through `sink`, called once. Returns false, sinking
> nothing, for an unknown key or a client that has no instance yet.

通过 `sink` 读出一个 PIER_CSTR_* 值，sink 只调用一次。键未知或客户端还没有实例时返回 false，
 不写入任何内容。

## 11acfbe876

> Shows `message` in the chat of the local player. GuiData::displayClientMessage.

在本地玩家的聊天中显示 `message`。GuiData::displayClientMessage。

## a03eec0554

> Shows `message` above the hotbar. GuiData::setActionBarMessage.

在快捷栏上方显示 `message`。GuiData::setActionBarMessage。

## cb7ecd0c66

> Runs `command` as the local player typed it.

像本地玩家亲手输入一样执行 `command`。

## ff8b5b35fd

> Plays the interface sound named `sound` at `volume` and `pitch`. IClientInstance::playUI.

以 `volume` 和 `pitch` 播放名为 `sound` 的界面音效。IClientInstance::playUI。

## f7069322fd

> Captures the mouse for the game. IClientInstance::grabMouse.

让游戏捕获鼠标。IClientInstance::grabMouse。

## 557379f2c0

> Releases the mouse to the screen. IClientInstance::releaseMouse.

把鼠标释放给界面。IClientInstance::releaseMouse。

## 349b7c4ce4

> Disables game input, or enables it again. IClientInstance::setDisableInput.

禁用游戏输入，或重新启用。IClientInstance::setDisableInput。

## c456412ba1

> Leaves the world for the menus, asynchronously. IClientInstance::requestLeaveGame.

离开世界回到菜单，异步进行。IClientInstance::requestLeaveGame。

## fc632b5979

> Suspends input, or resumes it. IClientInstance::setSuspendInput.

暂停输入，或恢复。IClientInstance::setSuspendInput。

## a53e4de763

> Suspends movement input, or resumes it. IClientInstance::setSuspendDirectionalInput.

暂停移动输入，或恢复。IClientInstance::setSuspendDirectionalInput。

## 79ea88232f

> Enables in-game input, or disables it. IClientInstance::setInGameInputEnabled.

启用游戏内输入，或禁用。IClientInstance::setInGameInputEnabled。

## 5653c6d825

> Refocuses the mouse; `value` says whether focus was lost. IClientInstance::refocusMouse.

重新聚焦鼠标；`value` 表示焦点是否曾丢失。IClientInstance::refocusMouse。

## 63f035769e

> Mutes the game's audio. IClientInstance::muteAudio.

把游戏音频静音。IClientInstance::muteAudio。

## 7322d96a02

> Unmutes the game's audio. IClientInstance::unMuteAudio.

取消游戏音频静音。IClientInstance::unMuteAudio。

## fa77e46051

> Fades the music out. IClientInstance::fadeOutMusic.

让音乐淡出。IClientInstance::fadeOutMusic。

## 2076773373

> Sets the interface scale offset. IClientInstance::setGuiScaleOffset.

设置界面缩放偏移。IClientInstance::setGuiScaleOffset。

## dea915daf2

> Resets the local player's movement input. IClientInstance::resetPlayerMovement.

重置本地玩家的移动输入。IClientInstance::resetPlayerMovement。

## e18bcc3cef

> Opens the leave-game screen. IClientInstance::tryPushLeaveGameScreen.

打开离开游戏的界面。IClientInstance::tryPushLeaveGameScreen。

## 39aaf4b12a

> Opens the content log history. IClientInstance::openContentLogHistory.

打开内容日志历史。IClientInstance::openContentLogHistory。

## 84bfc15047

> Opens the How to Play screen at `topic`, or at its start when `topic` is empty.
> IClientInstance::navigateToHowToPlayScreen.

打开“游戏指南”界面并定位到 `topic`；`topic` 为空时定位到开头。
 IClientInstance::navigateToHowToPlayScreen。

## 3741ae646e

> Puts `message` on the clipboard; an empty message empties it. AppPlatform::setClipboard.

把 `message` 放进剪贴板；空消息会清空剪贴板。AppPlatform::setClipboard。

## c4c768fd10

> Feeds the name of every binding ll::input::KeyRegistry holds to `sink`, one call
> each, whichever mod registered it.

把 ll::input::KeyRegistry 中每个按键绑定的名字交给 `sink`，每个一次，不管是哪个 mod 注册的。

## 43a4cea372

> Reads one option by its options.txt key through `sink`, called once. Returns false,
> sinking nothing, for an unknown key or a client that has no instance
> yet.

通过 `sink` 读出 options.txt 中某个键的选项值，sink 只调用一次。键未知或客户端还没有实例时
 返回 false，不写入任何内容。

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

## 0534ec1291

> Invalidates the handle immediately. The client reclaims the texture on a render pass.
> False for a stale or foreign surface. Unloading a mod also removes all its surfaces.

句柄立即失效，客户端在渲染时回收纹理。句柄已失效或不属于调用方时返回 false。卸载模组时也会移除它的所有画面。

## 68a142239c

> Opens an empty game screen named "pier_screen" over the current one, for the surfaces
> a mod creates on that name. The game frees the mouse, stops the player's input and
> draws the world behind, as it does for screens of its own; a surface over hud_screen
> with the mouse released by hand has the game take it back every frame.
> While it is the top screen, client_get_screen_name reads "pier_screen". Escape closes
> it unless the mod cancels the key, and so does leaving the world.
> False if another mod has it open or the client has no screen yet. Client thread.

在当前界面上打开一个名为 "pier_screen" 的空白游戏界面，用来承载模组在这个名字上创建的浮层。游戏会像对待自己的界面那样放开鼠标、停止接收玩家的操作，并在后面画出世界。如果只是在 hud_screen 上放一个浮层再手动放开鼠标，游戏每一帧都会把鼠标抓回去。

它位于最上层时，client_get_screen_name 读到的是 "pier_screen"。按 Esc 会关闭它，除非模组拦下了这个键；离开世界也会关闭它。

别的模组已经打开了它，或者客户端还没有界面时返回 false。在客户端线程调用。

## a95409a5f7

> Closes it. False if the calling mod does not have it open. Client thread.

关闭它。调用的模组没有打开它时返回 false。在客户端线程调用。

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

## 1d32669a62

> Suspends or resumes a custom dimension. A suspended dimension is not ticked:
> Dimension::tick and Dimension::tickRedstone return before the engine runs them, so
> nothing in it moves, grows, spawns or computes a circuit, and the chunks nobody
> holds go to the chunk garbage collector. The dimension object, its saved data and
> its id stay, and resuming clears the flag. A player inside stands in a frozen
> world: keeping players out, and resuming before one enters, is the caller's job.
> A suspension belongs to the mod that set it, another mod cannot lift it, and it is
> lifted when that mod unloads. Returns false when dim is not a custom dimension of
> this host, when another mod holds the suspension, or when the hooks cannot be
> installed. Server thread only.

暂停或恢复一个自定义维度。暂停的维度不会被 tick：Dimension::tick 和 Dimension::tickRedstone 在引擎
 执行前就返回，所以里面什么都不动、不生长、不刷怪、不计算红石电路，没人持有的区块交给区块垃圾回收。
 维度对象、它的存档数据和 id 都保留，恢复时清除标志。里面的玩家会站在一个冻结的世界里：把玩家挡在
 外面、在有人进入之前恢复，是调用方的责任。暂停属于设置它的 mod，其他 mod 不能解除，该 mod 卸载时
 自动解除。dim 不是此宿主的自定义维度、另一个 mod 持有暂停，或钩子无法安装时返回 false。
 只能在服务器线程调用。

## fe1970a315

> 1 when the custom dimension is suspended, 0 when it runs, -1 when dim is not a
> custom dimension of this host.

自定义维度处于暂停时为 1，运行时为 0，dim 不是此宿主的自定义维度时为 -1。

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

## 9037eb5ab2

> Return a lease. Only a lease held by this mod. Returns false when the
> provider is already gone, since the loader has called release for it by
> then and calling again would be a double free. Callable from any thread,
> like lane_acquire.

归还一份租约。只能归还本 mod 持有的租约。提供方已经不在时返回 false：那时加载器已经替它调用过
 release，再调用一次就是重复释放。和 lane_acquire 一样，任何线程都可以调用。

## 00ce97d68b

> Every lane, as a JSON array:
> [{"name":…,"mod":…,"fingerprint":"0x…","protocol":1,"leases":N,"alive":true}]

所有快速通道，以 JSON 数组给出：`[{"name":…,"mod":…,"fingerprint":"0x…","protocol":1,"leases":N,"alive":true}]`

## 1f7cea962d

> As service_call, but resolves name and checks the provider's manifest name and
> registration ID under the same lock. A stale or mismatched endpoint is NOT_FOUND.

与 service_call 相同，但在同一把锁内解析名字，并核对提供方的清单名和注册 ID。端点过期或不匹配时
 返回 NOT_FOUND。

## ab2e1780a0

> Raises the script event `id` with the text `message` as the server: the scripts of
> every behavior pack hear it in system.afterEvents.scriptEventReceive, with the source
> type Server. `id` carries a namespace, as in "mypack:hello". `message` arrives as it
> was given; /scriptevent, which raises the same event, expands selectors in it and is
> refused while cheats are off.
> Returns how many of the engine's listeners for script events were given it, and -1
> without a server level or for an id without a namespace. The script engine is one such
> listener for all scripts together, so the number does not say that any script
> subscribed: a mod that has to know has its pack answer. Server thread only.

以服务器的身份触发脚本事件 `id`，附带文字 `message`：所有行为包的脚本都能在 system.afterEvents.scriptEventReceive 里听到，来源类型是 Server。`id` 要带命名空间，例如 "mypack:hello"。`message` 原样送达；/scriptevent 触发的是同一个事件，但会展开文字里的选择器，而且没有开启作弊时会被拒绝。
返回引擎里有多少个脚本事件监听者收到了它；没有服务端存档，或者 id 没有命名空间时是 -1。脚本引擎整个只算一个监听者，所有脚本共用，所以这个数不代表有脚本订阅了：需要确认的 mod，让自己的行为包回一句。只能在服务器线程调用。

## 20d5e43595

> Pier ABI — sdk/abi.h (ABI v3)
>
> This header is the product: the sole contract between the C++ host
> (pier-host plus the capability packages) and an SDK written in any language.
> The reference mirror is the pier-sys-rs crate under bindings/, generated from this
> file without bindgen; its source reads as an annotated copy of this file.
>
> This file must parse as C. Consumers are "any language", so it uses C11 only:
> no std::string_view, no enum class, no nested types. The C++ convenience
> wrappers (PierStr to string_view and back) live in pier-support, not here; a
> language-specific type in the contract forces every other language to guess
> that type's layout. CI compiles this file once as C11 and once as C++20.
>
> Rules for changing this file. These are the only versioning rules anywhere.
>   1. While PIER_ABI_VERSION stays the same, PierApi only grows, and only at its
>      end. Adding a slot there does not advance the version. Removing a released
>      slot, moving it or giving it another signature does.
>   2. The binding mirrors and their layout tests are generated from this file,
>      and so is the table of stubs the host fills empty slots with
>      (tools/gen-abi-stubs.py); CI fails when any of them is stale.
>
> A mod loads on every host of its own ABI version whose table begins with the one
> the mod was built against. That is checked once, at load, together with no slot
> being NULL, and after it no call tests a slot. So a mod keeps loading, unchanged,
> on every later Pier of its version, and one that was built against a longer table
> than the host's is refused.
>
> The layout is identical across all build targets. PierApi carries no
> conditional compilation: slots for client-only and dimension capabilities are
> always present, and a slot whose package was not built into this host points at
> a generated stub that answers its declared failure value (zero, false or NULL,
> or for a signed status slot the status that means unavailable). Whether a
> capability is there is asked through its own query slot (md_is_available,
> native_enabled) or the client bit of host_flags.
>
> One verb is one slot with typed parameters. A slot that takes a verb number and
> generic arguments makes every verb decode and range-check its arguments, and
> every binding encode them again.
>
> Conventions for the whole file; per-slot comments record only the exceptions.
>   - A sink, callback or output pointer a slot takes is never NULL; a slot does not
>     test it. Where NULL means something (an optional result), the slot says so.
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

Pier ABI — sdk/abi.h（ABI v3）

这个头文件就是产品本身：C++ 宿主（pier-host 加各能力包）与任何语言编写的 SDK 之间唯一的契约。
参考镜像是 bindings/ 下的 pier-sys-rs crate，它由本文件生成（不用 bindgen），其源码可以当作
本文件的带注释副本来读。

本文件必须能按 C 解析。使用方是“任何语言”，所以只用 C11：不用 std::string_view、不用
enum class、不用嵌套类型。C++ 的便捷包装（PierStr 与 string_view 互转）放在 pier-support，
不在这里；契约里出现某种语言特有的类型，会迫使其他所有语言去猜那个类型的布局。CI 会把本文件
分别按 C11 和 C++20 各编译一次。

修改本文件的规则。整个项目只有这里定义版本规则。
  1. PIER_ABI_VERSION 不变时，PierApi 只会变长，而且只在末尾变长。在末尾新增槽位不推进版本；
     删除、移动已发布的槽位，或者改它的签名，才推进版本。
  2. 各绑定的镜像及其布局测试由本文件生成，宿主用来填补空槽位的桩函数表也是
     （tools/gen-abi-stubs.py）；任何一个过期，CI 都会失败。

只要宿主的 ABI 版本相同，而且它的函数表以 mod 编译时用的那张表开头，mod 就能加载。这一点和“没有为 NULL
的槽位”一起，在加载时检查一次，此后任何调用都不再检查槽位。所以 mod 不用改动，就能在同一版本之后的每个 Pier
上加载；照着比宿主更长的表编译的 mod 会被拒绝。

所有构建目标的布局都相同。PierApi 不含条件编译：仅客户端的槽位和维度能力的槽位始终存在；
所属能力包没有编进这个宿主的槽位，指向一个生成的桩函数，它按声明的失败值作答（零、false 或 NULL；
有符号的状态槽位返回表示“不可用”的那个状态）。某项能力在不在，
通过它自己的查询槽位（md_is_available、native_enabled）或 host_flags 的客户端位来问。

一个动作对应一个带类型参数的槽位。如果一个槽位接收动作编号和通用参数，每个动作都要自己解码并
检查参数范围，每个绑定也都要再编码一遍。

适用于整个文件的约定；各槽位的注释只记录例外。
  - 槽位接收的回调、sink 或输出指针永远不为 NULL，槽位不检查它们。NULL 有含义的地方
    （可选结果），槽位会说明。
  - 字符串是 UTF-8 的（ptr, len）视图，**不**保证以 NUL 结尾。
  - 传入回调的字符串归调用方所有，只在那次调用内有效；要保留就复制。
  - mod 通过 sink 回调在当前调用帧内交出字符串。所有权从不跨越边界：本 ABI 没有
    “返回一个需要对方释放的指针”这种做法。
  - 线程：除非槽位另有说明，只在服务器线程调用。log、gaming_status、schedule 和
    schedule_after 是线程安全的。所有回调（事件、命令、定时任务）都在服务器线程触发。
  - 引擎对象或引擎函数的地址都不跨越这个边界。native_* 组是唯一的例外，默认关闭，
    由运维者开启；它的小节说明调用方此时要为什么负责。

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

## 48c592f146

> FFI types for the client capability group. The type declarations are always
> present (they take no layout); whether the capability is available is told by
> the client bit of PierApi.host_flags.

客户端能力组的 FFI 类型。这些类型声明始终存在（不占布局）；能力是否可用，由 PierApi.host_flags 的客户端位表明。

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

## 2352696252

>
> World snapshots. Server thread. A successful call sinks one UTF-8 JSON value.
> False indicates an unavailable world or chunk, or invalid arguments.
> Chunk queries never load a chunk. The snapshot is independent of later world changes.

世界快照。服务器线程。成功的调用向 sink 写入一个 UTF-8 JSON 值。
返回 false 表示世界或区块不可用，或参数无效。
区块查询从不加载区块。快照与之后的世界变化无关。

## bece0fb0a1

> Added since ABI v3 was released.

ABI v3 发布之后追加的槽位

## db2e4995ab

> A host whose table ends before one of these refuses a mod that was built
> against it.

宿主的函数表如果在其中某个槽位之前就结束了，会拒绝照着它编译的 mod。

## eb02d9bfad

> sizeof(PierApi), filled in by the host from the table it compiled. A mod
>  compares it at load with the length it was built against and refuses a
>  shorter table: the slots past its end are not there.

`sizeof(PierApi)`，由宿主按它编译时的表填入。mod 在加载时拿它和自己编译时的长度比较，表更短就拒绝：表尾之后的槽位并不存在。

## d11a3d6699

> Equals the host's PIER_ABI_VERSION.

等于宿主的 `PIER_ABI_VERSION`。

## b1c271941e

> Bitwise OR of PIER_FLAG_*. Bit 0 means a client build.

`PIER_FLAG_*` 的按位或。第 0 位表示客户端构建。

## 7c900f101c

> PIER_ABI_LAYOUT of the host. A mod compares it with its own at load.

宿主的 PIER_ABI_LAYOUT。mod 加载时拿它和自己的比较。

## 51e0e86a5f

> Queue a task onto the server thread ASAP. Thread-safe.

把一个任务排到服务器线程上，尽快执行。线程安全。

## 6c6b67058a

> Queue a task onto the server thread after `delay_ms`. Thread-safe.

把一个任务排到服务器线程上，`delay_ms` 毫秒后执行。线程安全。

## 1798c24413

> Run `cb(user)` on the server (or client) thread ASAP, owned by `mod`.
>  Thread-safe. Returns a task id (>0), or 0 if the task was rejected, in
>  which case neither function is called and `user` stays the caller's.
>  An accepted task calls exactly one of `cb` and `release` with `user`,
>  once, while the mod is still loaded: `release` when the task is
>  cancelled, muted because the mod is disabled, or dropped at unload,
>  before the dylib goes. `release` may be NULL.

在服务器（或客户端）线程上尽快运行 `cb(user)`，归属 `mod`。线程安全。返回任务 id（>0）；
 任务被拒绝时返回 0，此时两个函数都不会被调用，`user` 仍归调用方所有。
 被接受的任务会在 mod 仍然加载时、以 `user` 恰好调用 `cb` 或 `release` 之一一次：任务被取消、
 因 mod 已禁用而被静音、或在卸载时被丢弃时调用 `release`，都发生在动态库卸下之前。`release` 可以为 NULL。

## acc63afc7e

> As above, delayed by `delay_ms`. Thread-safe. Returns a task id (>0),
>  or 0 if rejected.

与上面相同，但延迟 `delay_ms`。线程安全。返回任务 id（>0），被拒绝时返回 0。

## 9b75878de9

> Queues a mod-owned task on the current dedicated or integrated server thread. Callable
> from either game thread. Returns zero if no local server exists. The ticket can be
> canceled with schedule_cancel, and cannot execute in a later server instance.

将属于模组的任务排入当前专用服务器或集成服务器的线程。客户端或服务端游戏线程均可调用。没有本地服务器时返回零。可用 schedule_cancel 取消任务。任务仅在提交时的服务器实例上执行。

## 238930f7c4

> See "Rules for changing this file" in the file header. A mod loads only on a host of
>  exactly this version.

见文件头的“修改本文件的规则”。mod 只能在版本完全相同的宿主上加载。

## f9c23c6afb

> The only entry symbol a mod must export. The host looks for this name alone
>  and refuses to load with an explicit error if it is missing; there is no
>  fallback and no historical alias.

模组唯一必须导出的入口符号。宿主只找这个名字，找不到就拒绝加载，并给出明确的错误；没有退路，也没有历史别名。

## f7bc29dcb9

> What to write in front of a pier_main_v3 definition so the name is actually exported.
>
>  Naming the symbol is not the same as exporting it. A Windows DLL exports nothing
>  unless asked, so a plainly declared pier_main_v3 compiles, links, and then fails to
>  load with "does not export pier_main_v3". An ELF build exports it by default, which
>  makes this a mistake a test on one platform cannot catch for the other.
>
>      PIER_MAIN_EXPORT bool pier_main_v3(const PierApi* api, PierModHandle self,
>                                      PierModVTable* out_vtable) { ... }
>
>  The macro carries the C linkage as well, so the definition needs no separate
>  extern block. An SDK that emits the entry point from a macro of its own does not
>  need this one.

将 `PIER_MAIN_EXPORT` 放在 `pier_main_v3` 定义前，确保符号不仅被定义而且被导出。Windows DLL 默认不会导出普通函数。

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

## e431fc89aa

> Optional ownership release, called once after the last callback.

可空的清理函数；所有回调停止后调用一次。

## 0b02ef7b87

>
> Filled in by the mod inside pier_main_v3. instance is the mod's own opaque
> pointer; the three callbacks may be NULL, which counts as always succeeding.
> This struct follows the same append rules as PierApi: with struct_size, new
> lifecycle callbacks can be added at the tail without a version bump, and the
> host calls one only if it can reach it.
>
> out_vtable points at no fewer than 512 zeroed bytes, so a mod writes the whole
> struct it compiled even when the host's is shorter. The host reads only the
> prefix it knows and accepts any struct_size that covers on_unload.

模组在 `pier_main_v3` 返回前写入的生命周期函数表。宿主根据 `struct_size` 和 ABI 版本读取，而不是假定结构体与当前 SDK 等长。

## 363ebaf2b4

>
> The single symbol every mod must export:
>
>   bool pier_main_v3(const PierApi* api, PierModHandle self,
>                     PierModVTable* out_vtable);
>
> Called once on the server thread while the mod is being loaded.
> Return false to abort loading.
>
> Neither this nor any callback a mod hands the host may unwind back into it:
> an exception, a panic or any other unwinding has to be stopped at the mod's own
> boundary. A callback that holds the thread past the host's watchdog limit is
> named in the log, and past the hang limit the host ends the process.

必须导出 `bool pier_main_v3(const PierApi*, PierModHandle, PierModVTable*)`。服务器线程加载时调用一次，返回 false 拒绝加载。入口和回调均不得让异常越过 ABI；耗时过长会触发宿主看门狗。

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

## dff7a1f386

> The calling mod's own directories. Thread-safe.

调用方 mod 自己的目录。线程安全。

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

## 4235aa6075

> Claims one engine interception point until unlisten or unload. Zero means unavailable
> or busy. Each point has one owner. Unhandled calls use the engine. Point, input and
> decision types are 1 push (PierEnginePush, bool allow), 2 visibility
> (PierVisibilityQuery, float override), 3 circuit (PierCircuitLink, bool keep), 4
> recipients (PierPacketRecipient, bool include), 5 networking (uint64_t policy identity,
> bool defer within this batch), 6 player iteration (PierPlayerIteration, bool use
> validated snapshot), 7 chunk choice (PierChunkChoice, PierChunkSelection), 8 random
> tick (PierRandomTickAccess, no decision), 9 publication (PierPublishedChunk, bool
> park), 10 waypoint group (PierWaypointGroup, bool run), 11 waypoint style
> (PierWaypointView, PierWaypointStyle), 12 locator (PierLocatorPair, bool skip), 13
> frame (PierFrameBoundary, no decision), and 14 locator bar (PierLocatorBar, bool shown:
> whether the other players are on this player's bar, which holds what the rule
> playerWaypoints says until the callback changes it). Native engine threads may invoke
> callbacks concurrently. Use only the borrowed operations off the server thread.

独占注册一个引擎介入点，直到释放或模组卸载。零表示忙碌或不可用，未处理的调用使用原版行为。点位 1 为推挤（输入 PierEnginePush，返回是否放行），2 为可见度（PierVisibilityQuery，浮点覆盖值），3 为电路（PierCircuitLink，是否保留），4 为广播收件人（PierPacketRecipient，是否纳入），5 为网络更新（uint64_t 策略标识，是否延迟），6 为玩家迭代（PierPlayerIteration，是否采用快照），7 为区块选择（PierChunkChoice，输出 PierChunkSelection），8 为随机刻（PierRandomTickAccess，无输出），9 为区块发布（PierPublishedChunk，是否暂存），10 为路标组（PierWaypointGroup，是否运行），11 为路标样式（PierWaypointView，输出 PierWaypointStyle），12 为定位配对（PierLocatorPair，是否跳过），13 为帧边界（PierFrameBoundary，无输出），14 为定位栏（PierLocatorBar，输出其他玩家是否出现在这个玩家的定位栏上，回调改动之前是规则 playerWaypoints 的值）。多个引擎线程可能同时调用。服务端线程之外只使用回调借用的操作。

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

## 33a654ef44

> mod_dir: which directory of the mod.

mod_dir：要哪一个目录。

## b1e657cc3e

> the directory its manifest and dll are in

清单和 dll 所在的目录

## a63934cace

> what the mod writes and keeps

mod 写入并保存的内容

## 7b0df72e9d

> what the operator edits

运维者编辑的内容

## cc06b068bc

> its wording files

它的文本（语言）文件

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

## 8139038c26

> More slots. Removing an actor and healing one are actor_despawn and actor_heal;

更多槽位。移除实体和治疗实体分别是 actor_despawn 和 actor_heal；

## e7119bda9a

>  a second slot for either would do the same job twice, and two implementations
>  eventually drift.
>
>
> Actor enumeration already exists as list_actors (everything in a dimension,
> with type names); combined with actor_get_num for positions it filters to a
> box. An actors_in_box slot would do the same job twice, and two
> implementations eventually drift.

再为它们各开一个槽位就是同一件事做两遍，两份实现迟早会出现差异。

实体枚举已经有 list_actors（一个维度里的全部实体，带类型名）；再配合 actor_get_num 取位置，
就能筛出一个范围内的实体。actors_in_box 槽位同样是同一件事做两遍，两份实现迟早会出现差异。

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

## 486ce101b0

> Like scan_region_indexed, but for layer 1, skipping empty (air) cells.
> Non-empty entries carry the full serialization tag including liquid depth.
> The caller must ensure the region is loaded.

与 scan_region_indexed 类似，只扫描第二层并跳过空气。非空格子包含液体深度等完整序列化数据。调用方必须确认区域已加载。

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

## b812b09e4b

> What set_block does for one block and its default state, for block
> states and block entities as NBT, for whole regions, and for entities
> respawned from saved NBT.
>
> update_flags is a bitmask: 1 = notify neighbours, 2 = sync client,
> 3 = both (equivalent to /setblock), 0 = neither (fastest for bulk
> fills, but the caller must resync afterwards). Server thread only.

set_block 用默认状态写一个方块；这里补上用 NBT 写方块状态和方块实体、写整片区域，以及按保存的 NBT 重新生成实体。

update_flags 是位掩码：1 = 通知相邻方块，2 = 同步给客户端，3 = 两者都做（相当于 /setblock），0 = 都不做（批量填充最快，但调用方之后必须自己重新同步）。只能在服务器线程调用。

## 7991a1c406

>
> Writes many cells in one call. palette holds palette_count block specs,
> each resolved once; every cell names one by index. A cell whose index is
> out of range, or whose block did not resolve, is skipped and counted in
> the return value's complement. Returns the number of cells written, or -1
> if the dimension is not ready or a pointer is null with a non-zero count.
> Server thread only.

一次调用写入很多格。`palette` 里有 `palette_count` 个方块描述，每个只解析一次；每一格用索引指定其中一个。索引越界或方块解析失败的格子会被跳过，它们的数量就是总格数减去返回值。返回写入的格子数；维度没有就绪，或者数量不为零而指针为空时返回 -1。只能在服务器线程调用。

## d6fbcfd59a

> What the redstone inside a box remembers and no block state shows: the delay lines of
>  repeaters, what comparators have measured, burnout counters, pulses, power levels and
>  the block ticks still pending. Little-endian NBT, one root compound. The caller keeps
>  it as it is and hands it to edit_place with a copy of the same box, at any position.
>  Take it in the same tick as the blocks. Corners are inclusive.
>  False for a dimension that is not ready, a chunk that is not loaded, or a box of more
>  than 2^20 cells. Server thread only.

一块区域里红石记着、而方块状态看不出来的内容：中继器的延迟队列、比较器量到的数值、烧毁计数、脉冲、信号强度，以及还没执行的方块计划刻。格式是小端 NBT，一个根 compound。调用方原样保存，放置同一块区域的副本时交给 edit_place，放在哪里都可以。要和方块在同一刻读取。两个角都包含在内。

维度没准备好、有区块没加载，或者区域超过 2^20 格时返回 false。只能在服务端线程调用。

## e55234094c

> Puts a saved box down as it was saved and keeps it that way while it settles.
>  Placing a block runs its own code, which can change what was written: a redstone wire
>  comes out dark. Every cell is read back and corrected, then the redstone gets the
>  state it was saved with, or without a snapshot the one its blocks show. Clients get
>  each block entity together with its block, so an extended piston is never drawn
>  retracted.
>  For hold_ticks the box refuses every change, a player's and a command's too, and
>  what a player tried is shown to them as it still is. Entities inside stand still. What
>  gets past that is put back, at the latest when the time is over. A placement that
>  reaches into one still held ends the older hold first.
>  Nothing is written unless the whole request can be read. A successful call sinks one
>  JSON object of counts: written (cells changed), corrected (cells the placing code had
>  altered), wrong (blocks that still differ), components (redstone given its saved
>  state), derived (redstone set from its blocks), unmatched (saved redstone with no
>  counterpart), ticks, block_entities and without_entity. Beside them stand altered, the
>  corrected cells by block name; restless, the derived redstone by block name that will
>  change at once, as it was running when saved or gets power from outside; and memory,
>  which is "saved", "none" or "unreadable" for the snapshot.
>  False with the reason in the log for a dimension that is not ready, a chunk that is
>  not loaded, an unknown block, a box of more than 2^20 cells or past the height limits,
>  or a call from inside a redstone update. Server thread only.

把存下来的一块区域按保存时的样子放下，并在它稳定之前一直保持那个样子。

放置方块时会执行方块自己的代码，它可能改掉刚写进去的内容，例如红石粉放下去是灭的。每一格都会读回来改正，然后把红石恢复成保存时的状态；没有快照时，恢复成方块所显示的状态。客户端会同时收到方块和它的方块实体数据，所以伸出的活塞不会先画成缩回的样子。

在 hold_ticks 期间，区域会拒绝任何改动，包括玩家和命令的；玩家试图改动的地方，会重新发给他实际的样子。里面的实体保持不动。漏过去的改动会被改回来，最迟在时间结束时。新的放置如果和还在保持中的旧放置重叠，旧的那次会先结束。

请求没有全部读懂之前不会写入任何内容。成功时向 sink 交出一个 JSON 对象，里面是各项计数：written（改动的格数）、corrected（被放置代码改掉又改回来的格数）、wrong（仍然不一致的方块数）、components（恢复了保存状态的红石元件）、derived（按方块状态推算的红石元件）、unmatched（存档里有、世界里找不到对应的红石元件）、ticks、block_entities 和 without_entity。另外还有 altered，即改回来的格子按方块名统计；restless，即推算的元件里马上就会变的那些，按方块名统计，它们保存时正在运行，或者由区域外供电；以及 memory，表示快照的情况，取值是 "saved"、"none" 或 "unreadable"。

维度没准备好、有区块没加载、有不认识的方块、区域超过 2^20 格或超出高度限制，或者是在红石更新的过程中调用时，返回 false，原因写在日志里。只能在服务端线程调用。

## c387724da9

> The block entity of one cell of a PierPlacement, as SNBT.

PierPlacement 中某一格的方块实体，SNBT 格式。

## a3e3c7b25c

>
> What edit_place puts down: a saved box of blocks whose lowest corner comes to x, y, z.
> Cells count as in a Bedrock structure file, (x * size_y + y) * size_z + z from the lowest
> corner of the box as it was saved.
>   struct_size    : sizeof(PierPlacement) in the caller's build. The host reads fields past
>                    it as zero, so later ones can be added at the end.
>   palette        : block specs, as edit_set_blocks takes them.
>   cells          : two palette indices per cell, the block and then the block sharing its
>                    cell, such as water. -1 leaves the block that is there; a cell with a
>                    block of its own and -1 beside it loses the water it had.
>   block_entities : coordinates inside the SNBT are replaced by those of the cell. Any
>                    other position in it has to be the one it has in the new place.
>   redstone       : bytes of redstone_snapshot for a box of this size, or empty.
>   hold_ticks     : how long nothing may change the box afterwards, 0 to 1200 game ticks.
>   notify         : tells the blocks on both sides of the box's faces about each other once
>                    that time is over. Without it nothing beside the box is updated.
>   rotation       : quarter turns, clockwise seen from above, 0 to 3. Sizes, cells and the
>                    rest are given as saved; the host turns them, blocks included, as the
>                    game does with a structure it loads. An odd turn swaps the box's x and z.

edit_place 要放下的内容：一块存下来的方块区域，放下后最低角在 x、y、z。格子的顺序和基岩版结构文件相同，从保存时的最低角算起，下标是 `(x * size_y + y) * size_z + z`。

- `struct_size`：调用方编译时的 sizeof(PierPlacement)。宿主把超出它的字段当作零，以后可以在末尾加新字段。
- `palette`：方块描述，写法和 edit_set_blocks 相同。
- `cells`：每格两个调色板下标，先是方块，再是和它同处一格的方块，例如水。-1 表示保留原来的内容；一格有自己的方块而旁边是 -1 时，原有的水会被清掉。
- `block_entities`：SNBT 里的坐标会换成这一格的坐标。里面若还有别的坐标，要填放下之后的位置。
- `redstone`：redstone_snapshot 对同样大小的区域返回的字节，也可以为空。
- `hold_ticks`：放下之后多久之内不允许任何改动，0 到 1200 游戏刻。
- `notify`：这段时间结束后，让区域表面内外两侧的方块互相通知一次。不设置时，区域旁边不会有任何更新。
- `rotation`：转几个 90 度，俯视顺时针，0 到 3。尺寸、格子和其余内容都按保存时的样子给，由宿主来转，方块的朝向也一起转，和游戏加载结构时一样。转奇数次时，区域的 x 和 z 互换。

## c415da035f

> §B player management

§B 玩家管理

## a116f7255e

> Titles

标题

## 182d6a1fb4

> The old title verb of the player reached the client by running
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

## 59caafcb06

> player_set_input_lock: which of the player's own inputs, as the engine groups them.

player_set_input_lock：玩家自己的哪一组输入，按引擎的分组。

## 8a4b1b9207

> 4 to 8 together

4 到 8 合在一起

## a593f59c2b

> flying down as well

也包括飞行时下降

## 032fc3cb4c

> flying up as well

也包括飞行时上升

## d9af4d1d26

> Enumerate live actors; dim = -1 for all dimensions.

列出活着的实体；`dim` 为 -1 表示所有维度。

## 5ef9bd9ddf

> actor_get_num / actor_set_num keys. (S)=settable via actor_set_num.

`actor_get_num` / `actor_set_num` 的键。(S) 表示可以用 `actor_set_num` 写入。

## 3923d9ca63

> actor_get_str keys.

`actor_get_str` 的键。

## 15f2d7b1c0

> block_get_num keys.

`block_get_num` 的键。

## 631683cb52

> block_get_str keys.

`block_get_str` 的键。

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

## 4692eaf9f0

> §F scoreboard

§F 计分板

## cb94d29fb7

> §G forms (async result callback)

§G 表单（异步的结果回调）

## 809794228b

>
> kind: 0=SimpleForm 1=CustomForm 2=ModalForm. form_snbt describes the
> form (see docs/api/gui). An accepted form calls exactly one of `cb` and
> `release` with `user`, once, while the mod is still loaded: `cb` with the
> answer, on the server thread, or `release` when the answer will never be
> delivered (the mod was disabled or is unloading). `release` may be NULL.
> A refused form (false) calls neither, and `user` stays the caller's.

kind：0=SimpleForm 1=CustomForm 2=ModalForm。form_snbt 描述表单（见 docs/api/gui）。
被接受的表单会在 mod 仍然加载时、以 `user` 恰好调用 `cb` 或 `release` 之一一次：在服务器线程上用答复
调用 `cb`，或在答复永远不会送达时（mod 已禁用或正在卸载）调用 `release`。`release` 可以为 NULL。
被拒绝的表单（返回 false）两者都不调用，`user` 仍归调用方所有。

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

## f9ac01534c

> The saved form of something live as little-endian NBT, one root compound, straight from
>  the engine. Text loses what is not text, such as the raw bytes of a storage key.
>  `source` counts as in nbt_display: 0 the block at (dimension, x, y, z), 1 its block
>  entity, 2 the actor `id`, 3 the item that player has selected; and 4 the block that
>  shares the cell, such as water. Actor sources ignore the coordinates, block sources `id`.
>  False for a source that is not there or a chunk that is not loaded. Server thread only.

把一个活着的对象按存档格式取出来，格式是小端 NBT，一个根 compound，直接来自引擎。转成文本会丢掉不是文本的内容，例如存储键里的原始字节。

`source` 的编号和 nbt_display 相同：0 是 (dimension, x, y, z) 处的方块，1 是它的方块实体，2 是实体 `id`，3 是这名玩家选中的物品；另外 4 是和方块同处一格的那个方块，例如水。取实体时忽略坐标，取方块时忽略 `id`。

对象不存在，或者区块没有加载时返回 false。只能在服务端线程调用。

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

## 9c0c69a5bf

> The client and dimension groups have fixed positions on both targets.
> If a package is omitted, the host fills its slots with typed stubs.
>
> Every callback fires on the client thread.

客户端和维度两个能力组在两端的表中位置固定。如果未编入某个包，宿主用签名匹配的桩函数填充其槽位。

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

## 3cd55b14ab

> Feeds every option to `sink`, one (key, value) pair each, as Option::save writes
>  them. An option that stores several keys, such as one value per input mode, feeds
>  each. Returns false for a client that has no instance yet.

把每个选项交给 `sink`，每次一对（键, 值），与 Option::save 写出的一致。一个选项存多个键时
 （例如每种输入方式一个值），每个键都会交出。客户端还没有实例时返回 false。

## 8e8465e27e

> Uses the local client registry with the arguments and return value of
> register_command. Client thread.

使用本地客户端注册器，参数和返回值与 register_command 相同。在客户端线程调用。

## bfb0d8c16b

> Uses the local client registry with the arguments and return value of
> register_command_ex. Client thread.

使用本地客户端注册器，参数和返回值与 register_command_ex 相同。在客户端线程调用。

## 7bc9641c87

> Creates a mod-owned image overlay on a named client screen, e.g. start_screen or
> hud_screen. Returns zero on failure. Only visible, interactive surfaces under the
> free cursor consume mouse buttons and wheel, never gameplay with the mouse grabbed.
> All surface operations are thread-safe. Only the client thread touches textures.

在指定的客户端界面（如 start_screen 或 hud_screen）上创建归本模组所有的图片叠层，失败时返回 0。
只有光标自由移动且落在可见、可交互的画面上时，叠层才会拦截鼠标按键和滚轮；游戏锁定鼠标时不会拦截。
所有画面操作都可以跨线程调用，只有客户端线程会操作纹理。

## 111e469684

> Queues placement, layer and flags for the next render. Thread-safe. Dimensions must
> be finite and positive. Hiding drops pointer capture without discarding the image.

提交位置、尺寸、层级和标志，在下一次渲染时应用。线程安全。宽高必须是有限正数。隐藏画面会释放指针捕获，但保留图片。

## f13f3847e3

> Copies one complete image before returning. Thread-safe. A newer submission may
> replace an undrawn one. Each dimension must be in 1..4096. Returns false on invalid
> input or wrong ownership. Success queues the image, not a guarantee of presentation.

返回前复制完整的一帧图片。线程安全。新帧可以替换尚未绘制的帧。宽、高分别限于 1 到 4096。
参数无效或画面不属于调用方时返回 false。成功仅表示已接收图片，不保证该帧一定会显示。

## 5dabedd99b

> Pops the oldest pointer event. Consecutive moves coalesce. False if none is pending
> or the caller does not own the surface. Thread-safe.

取出队首指针事件，连续的移动事件会合并。没有待处理事件或画面不属于调用方时返回 false。线程安全。

## 2bbf49fdfc

> The last matching view's logical size and physical pixels per GUI unit. Thread-safe.
> False before the first matching view or if the caller does not own the surface.

返回最近一次匹配的视图的逻辑宽高，以及每个界面单位对应的物理像素数。线程安全。
尚未遇到匹配的视图或画面不属于调用方时返回 false。

## 1de92b82f8

> Lines in the world, drawn by the game along with everything else in it. An image over the
>  screen is a frame or more behind the camera and in front of every block; these lines stay
>  where they are however fast the view turns, and blocks hide them.
>  Each call replaces the set `set` of the calling mod, a number the mod picks, and a count
>  of 0 removes it. The lines are copied and stay until then or until the mod unloads. They
>  show while the local player is in `dimension`, below every menu and the HUD.
>  At most 16384 lines in a set. False for more, for a coordinate or width out of range, and
>  where the game does not have the step they are drawn in. Client thread only.

世界里的线，由游戏和世界里的其他东西一起画。贴在屏幕上的图片比镜头慢一帧以上，也总在所有方块前面；这些线不管镜头转多快都待在原处，会被方块挡住。每次调用替换调用者编号为 `set` 的那一组线，编号由模组自己定，数量给 0 就是去掉这一组。线会被复制下来，一直留到被替换或者模组卸载。本地玩家在 `dimension` 这个维度时才显示，在所有菜单和 HUD 的下面。一组最多 16384 条。超过上限、坐标或粗细超出范围，或者游戏里没有画线要用的那一步时，返回 false。只能在客户端线程调用。

## 629e832883

>
> One straight line of client_world_lines, in world coordinates.
>   color        : 0xRRGGBB. Lines have no transparency.
>   width        : thickness of what is in sight, up to 16. It counts pixels of a screen 1080
>                  pixels high and grows with taller ones.
>   hidden_width : thickness of what blocks hide. 0 leaves it hidden, as with any other thing
>                  in the world; a thin one lets a box be followed through a wall.
>   reserved     : 0.

client_world_lines 的一条直线，用世界坐标。
  color        : 0xRRGGBB，线没有透明度。
  width        : 看得见的部分有多粗，最大 16。按 1080 像素高的屏幕算，屏幕更高就跟着变粗。
  hidden_width : 被方块挡住的部分有多粗。0 就是挡住了就看不见，和世界里的其他东西一样；给一个细的，隔着墙也能看出一个框的位置。
  reserved     : 0。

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

## a82ef10d38

> Position and size in logical GUI units from the upper left. Higher layers draw later;
> at equal layers the most recently created surface is on top. Flags are a bit mask.
> Hit testing uses the whole rectangle, including transparent pixels.

位置从左上角算起，位置和尺寸都用界面逻辑单位。层级越高越晚绘制；同层中最后创建的画面在最上方。
flags 是位掩码。整个矩形都参与命中测试，包括完全透明的像素。

## b99df9cf44

> Top-down sRGB pixels with straight alpha unless marked premultiplied. Stride is the
> distance in bytes between rows, at least width * 4. Length must cover the last row,
> not its padding. The producer's frame_id is echoed on events for the drawn image.

从上到下排列的 sRGB 像素，除非格式标明预乘，否则使用非预乘透明度。stride 是相邻两行起点的字节间距，至少为 width * 4。
length 必须覆盖最后一行的像素，不必包含该行尾部的填充。事件中的 frame_id 取自实际绘制的那一帧，由提交方指定。

## 0d727f33cc

> Image pixels, not GUI units. Captured drags can go outside the image. Button is
> 1 left, 2 right, 3 middle, 4 back, 5 forward, otherwise zero. Wheel is signed.
> CANCEL resets all held buttons, for example when the screen changes or the queue fills.

坐标单位是图片像素，不是界面逻辑单位。捕获指针后拖动可超出图片边界。button 的 1 到 5 依次表示左键、右键、中键、后退键、前进键，其他情况为 0。
wheel 带符号。收到 CANCEL 时应清除所有按下状态，例如切换界面或事件队列已满时。

## fca60a126e

> client_get_num keys. Each value is read from this client's own state, so on a
>  remote server it describes what this client sees. APPEND-ONLY, like every key
>  enumeration in this file; an unknown key makes the call return false. Keys 0 to 5
>  and 13 to 27 read the local player and fail while the client is not in a world.

client_get_num 的键。每个值都读自这个客户端自身的状态，所以连接远程服务器时，它描述的是这个客户端看到的情况。只能追加，和本文件中所有键枚举一样；未知的键会让调用返回 false。键 0 到 5 以及 13 到 27 读取本地玩家，客户端不在世界里时会失败。

## ae1d444dbb

> client_get_str keys.

client_get_str 的键。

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

## fcefc6a090

> Resolve a dimension name to its id. Returns -1 if not found.
>
>  Only returns an id for names that are ACTUALLY registered: unknown
>  names yield -1, never VanillaDimensions::Undefined() (whose numeric
>  value is mutated at runtime and looks like a valid id).
>
>  This is rarely the right call. `md_add_dimension` and
>  `md_add_dimension_generated` are idempotent, so re-registering the same name
>  on a later boot returns the same persisted id, and a caller registers
>  unconditionally at startup instead of probing first.

解析实际注册的维度 ID，未找到返回 -1。通常直接在启动时注册同名同配方即可，不必先查询。

## 53c5d13fac

> Replace a dimension's merge markers wholesale. `entries` is `count`
>  triples `(x, z, mask)`, i.e. `count * 3` int32s; `mask` is a bitset of
>  1=north, 2=east, 4=south, 8=west matching the plugin's `merged[]`
>  indices. Only plots that actually carry a marker need to be sent.
>
>  Wholesale, not incremental: incremental requires both sides to agree
>  forever on what is currently in the table, and `unlink` clears the
>  neighbour before storing itself — a failure in between leaves the two
>  views apart with no way back. Replacing pulls them into agreement on
>  every push. The plugin supplies the grid via
>  md_set_dimension_cells; a push for a dimension without one is dropped with
>  a warning. Cell geometry, which the mod side must match: with
>  period = cell + gap, a column at world (x, z) is inside a cell when
>  mod(x,period) < cell && mod(z,period) < cell.

整体替换合并标记。输入是 `count` 组三元组 `(x,z,mask)`；先用 `md_set_dimension_cells` 设置网格。周期为 cell+gap；两个坐标对周期取非负余数均小于 cell 才在地块内。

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

## efa8492164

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
>  Use md_add_dimension_generated for plugin-defined terrain.
>
>  Idempotent by name. Returns dim id (>=3) or -1.

注册原版地形。SNBT 描述 seed、子区块对齐的高度、天空和 `terrain:{kind:"native",generator:"overworld"|"nether"|"end"|"flat"|"void"}`；天空可独立于生成器。成功返回维度 ID，失败返回 -1。需要回调时使用 `md_add_dimension_generated`。

## 6f9b49e4a6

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
>  Returns one of PIER_RETIRE_*. Only PIER_RETIRE_OK changed anything; every other
>  answer leaves the config, the tables and the factory as they were, so a caller
>  that owns data about the dimension keeps it.

注销一个自定义维度：把它从 dimension_config.json、宿主自己的表和维度工厂中去掉，下次启动不会再注册，
 md_list_dimensions 里也不再出现。

 这不是删除。维度写下的区块仍在存档里，引擎仍持有本次会话分给它的 id，站在里面的玩家也不会被移走。
 结束的只是宿主按自己的配置再次注册这个名字的意愿。

 id 不会归还。注销后再次注册的名字是一个新维度，拿到新的 id，旧区块因此留在磁盘上成为孤儿、占用空间。
 反过来把编号还回去，会让新维度指向旧维度的地形，而那是无法挽回的，所以这里选择代价更小的错误。

 返回 PIER_RETIRE_* 之一。只有 PIER_RETIRE_OK 改动了东西；其他结果都让配置、表和工厂保持原样，
 拥有该维度数据的调用方应当保留这些数据。

## 71659955f7

> Register a dimension the calling mod fills itself.
>
>  `spec_snbt` is the shape of md_add_dimension without its terrain section:
>
>      {seed:<u32>,
>       height:{min:<int>,max:<int>},        multiples of 16, inside the world range
>       sky:{client:"overworld"|"nether"|"end", skylight:<bool>, weather:<bool>,
>            time:<0..23999, optional>}}
>
>  For native structure blueprints use terrain:{kind:"supplied",structures:[{id,
>  spacing,y,tiles:[{x,y,z,template}]}]}. spacing is 1..1024 chunks; start chunks
>  are integer multiples on both axes. Tile offsets are blocks relative to the
>  start chunk's NW corner and base Y. Each Bedrock template compound fits one
>  chunk horizontally and the dimension height; its chunk offset is within 32
>  chunks on each axis. Blocks and block entities are supported, not actors.
>  An optional long terrain.chest_loot_seed seeds each template Chest that has a
>  LootTable string but no LootTableSeed. The table must resolve to native pools
>  at registration and Items must be absent or empty. At placement the host mixes
>  the supplied base seed, dimension name, table path and absolute block position.
>  An explicit int LootTableSeed keeps its native behavior. Saved chests are not reseeded.
>  Templates are compiled at registration, not stored in the dimension config.
>  A live generator cannot change its structures until the next server start.
>
>  Alternatively give terrain:{kind:"native",generator:"nether",post_process:1b,
>  structures:0b} for a callback after native decoration (overworld, nether, end).
>  structures defaults to true. Unlisted blocks are preserved on an overlay.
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
>  until a provider registers again. Generation never requests neighbouring chunks.
>  A material may be a namespaced block or single-line block-state SNBT.
>  On success the host calls optional release(user) once, on replacement,
>  retirement or teardown before unloading the DLL, after all fills finish.
>  On failure the caller retains user. Release must not throw or call host slots.
>
>  Idempotent by name. Returns dim id (>=3) or -1.

注册由调用插件生成的维度。

`spec_snbt` 采用 `md_add_dimension` 的配方格式，未指定 `terrain` 时由插件生成地形：

    {seed:<u32>,
     height:{min:<int>,max:<int>},
     sky:{client:"overworld"|"nether"|"end", skylight:<bool>, weather:<bool>,
          time:<可选，0..23999>}}

高度须为 16 的整数倍且在世界高度范围内。原生结构使用 `terrain:{kind:"supplied",structures:[{id,spacing,y,tiles:[{x,y,z,template}]}]}`。`spacing` 为 1 到 1024 个区块，两个区块坐标均为其整数倍的位置是起点。模板偏移量以方块为单位，相对起点区块西北角及基准高度 `y`。每个 Bedrock 模板的水平方向须完全落在一个区块内，垂直方向不得超出维度高度，其所在区块的水平偏移在两个方向上都不得超过 32 个区块。支持方块和方块实体，不支持随模板放置生物。模板在注册时编译，不写入维度配置；正在使用的生成器不能热替换结构，须重启服务器。

`terrain.chest_loot_seed` 是可选的 64 位长整型。模板的 `Chest` 包含 `LootTable` 而未指定 `LootTableSeed` 时，奖励表须在注册时能解析为原生奖池，`Items` 必须不存在或为空。放置时，宿主把基础种子、维度名称、奖励表路径和箱子的世界坐标合成该箱子的种子。显式的整型 `LootTableSeed` 保留原生语义；已有箱子不会重新设种。

也可以用 `terrain:{kind:"native",generator:"nether",post_process:1b,structures:0b}` 在原版装饰后调用回调，适用于主世界、下界和末地。`structures` 默认为真；叠加模式保留未修改的方块。

`material_palette` 和 `biome_palette` 都是以换行分隔的名称列表。方块索引 0 必须是空气，未写入的列保持空气。名称在注册时按方块或群系注册表一次性解析；任何未知名称都会让注册失败。方块可以写带命名空间的名称或单行方块状态 SNBT。

`fn` 在区块工作线程执行，约束见 `PierGenerateChunkFn`。`user` 原样回传，宿主不会读取。维度、ID 和配方按 `md_add_dimension` 的规则持久化；下次启动后需要提供方重新注册才能继续生成地形。生成不会请求相邻区块。

成功后，回调被替换、维度退役或 DLL 卸载前，宿主等正在进行的生成结束，再调用可选的 `release(user)` 一次。失败时 `user` 仍归调用方。`release` 不得抛异常或调用宿主槽位。

按名称幂等；返回维度 ID（至少为 3），失败返回 -1。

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

## 9442f333e9

>
> Fills one chunk. Non-zero means filled; zero means the mod could not, and the host
> discards all output: a supplied chunk is empty for now and is not saved, so that it is
> asked for again when it is next loaded; an overlay keeps the native one.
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

并发生成一个区块。返回非零表示完成；返回 0 时丢弃插件输出：由插件供给地形的区块这次留空、不存盘，下次加载时重新生成；叠加在原版地形上的区块保持原样。相同维度、区块坐标与种子必须给出相同结果。只允许用当前请求的借用操作，不得访问其他宿主槽位，也不得让异常越过 ABI。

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

## d2fd74cc79

> native_* return codes.

native_* 的返回码。

## 3e9017a8c8

> retired: dropped from the config, the tables and the factory

已注销：已从配置、表和工厂中去掉

## a166b18daf

> the host has no dimension of this name; also a second call

宿主没有这个名字的维度；第二次调用也是这个结果

## 6e74c598ed

> its id could not be confirmed against the config

无法对照配置确认它的 id

## a8a40062f0

> dimension_config.json could not be written

无法写入 dimension_config.json

## 5ae6a2eeee

> this host was built without the dimension capability

这个宿主构建时没有维度能力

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

## 538e283df7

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
>
>  Threading: callable from any thread. The loader serializes its lane table
>  behind one lock, so a lease may be acquired on the server thread and used
>  and returned from a chunk worker thread. The provider's retain and release
>  hooks then run on that thread too.

获取一个通道。want_fingerprint 必须是消费方自己算出的值。

 0 不是有效的指纹，总是得到 PIER_LANE_FINGERPRINT。它不能表示“跳过检查”：这个调用交出的是原始的
 vtable 和数据指针，消费方随后按自己的表偏移去调用，跳过检查就是类型混淆。要查看有哪些通道、它们的
 指纹是什么，用 lane_list，它不交出任何指针。

 返回一个 PIER_LANE_* 值。获取成功后必须调用 lane_release，否则提供方的状态会一直被保留。

 线程：任何线程都可以调用。加载器用一把锁串行化它的通道表，所以租约可以在服务器线程获取，
 在区块工作线程上使用和归还。提供方的 retain 和 release 钩子也会在那个线程上运行。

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

## cc54fb9862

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
> Runs synchronously on the CALLING thread, inside `service_call`. A provider
> answers in two phases: while it loads, before it was first enabled, since
> LeviLamina enables mods only after every on_load has run and a consumer may
> resolve a service in its own on_load; and while it is enabled. Once it has
> been disabled, or is unloading, a call answers PIER_SERVICE_NOT_FOUND
> without calling it.

跨 mod 服务注册表的提供方回调（查询式调用，区别于总线的单向广播）。

通过 `reply(ctx, ...)` 写入答复——恰好一次——并返回 true。返回 false 表示失败；之前写入的内容会作为
错误文本交给调用方，这样“没有这个地块”和“数据库挂了”在调用处才能区分开。

`request` 和 `reply` 是两个 mod 私下约定的不透明 UTF-8，加载器从不查看其内容。

在调用方线程上、于 `service_call` 内同步运行。提供方在两个阶段会应答：加载期间、首次启用之前——
因为 LeviLamina 要等所有 on_load 都跑完才启用 mod，而消费方可能在自己的 on_load 中解析服务；以及启用期间。
一旦被禁用过或正在卸载，调用直接返回 PIER_SERVICE_NOT_FOUND，不会调用它。

## f4d66686a9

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
> the provider's own refcount, touching no lock. They may run on any thread:
> lane_acquire and lane_release are callable from any thread.

引用计数钩子，在提供方自己的动态库中执行。加载器在 lane_acquire 和 lane_release 中调用它们；提供方
 卸载或调用 lane_unpublish 时，会为每个未归还的租约调用 release。发布本身不持有计数：加载器从不为交给
 lane_publish 的数据调用 release，提供方在取消发布后自己回收。它们不能回调加载器（任何 lane_* 槽位），
 否则会自锁。典型的实现是对提供方自己的引用计数做一次原子加或减，不碰任何锁。它们可能在任何线程上
 运行：lane_acquire 和 lane_release 可以在任何线程调用。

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

## ee0c6eb415

> nobody provides it now: absent, disabled or unloading

现在没有人提供：不存在、已禁用或正在卸载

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

## 0a32c30c56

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
>  list it maintains. Returns false for an unknown kind or a registry
>  that does not exist yet; nothing is sunk then.

通过 `sink` 列出引擎的某个注册表，每个条目一个 JSON 对象，顺序不定。`kind` 是一个
 PIER_REGISTRY_* 值。

 方块条目包含：类型名、引擎编号的创造模式分类、该类型是否为固体、原版、容器、信号源、栅栏、铁轨、
 台阶、墙或作物，是否持有方块实体，默认状态下徒手破坏的速度（没有东西能破坏的方块为负数）、
 爆炸抗性、发出的光照，以及描述 id。

 物品条目包含：完整名称、基础稀有度（0 普通到 3 史诗）、最大堆叠数量、创造模式分类，以及命令是否
 隐藏它。

 实体条目包含：标识符、是否有刷怪蛋、能否召唤、是否受实验性玩法限制，以及引擎的实体类型编号，
 其中的位说明它是否为生物、怪物、动物或水生动物。

 命令条目包含：名称、描述、引擎编号的权限等级（0 any、1 game directors、2 admin、3 host、4 owner、
 5 internal）、原始标志位、命令是否对玩家隐藏，以及能解析到它的别名。所有已注册的命令都会列出，
 不管是哪个 mod 注册的。

 列表内容是正在运行的游戏自己的内容，所以 mod 要挑“随便一个方块”或“随便一个稀有物品”时，
 按规则从中选取，而不是自己维护一份列表。kind 未知或注册表尚不存在时返回 false，此时不写入任何内容。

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

