# 方块

??? note "abi.h 里的分节说明"

    **§D 方块与方块实体（`§D blocks & block entities`）**

    **实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）**

## 槽位 {#slots}

### `block_get_num` {#block_get_num}

```c
bool (*block_get_num)(int32_t dim, int32_t x, int32_t y, int32_t z, int32_t prop, double* out);
```

- 调用形式：`api->block_get_num(dim, x, y, z, prop, out)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - prop : `int32_t`
    - out : `double*`
- 返回值类型：`bool`
- 所在分节：§D 方块与方块实体（`§D blocks & block entities`）
- 表内序号：第 115 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.IsAir`](../go/block.md#BlockAt.IsAir)、[`BlockAt.Data`](../go/block.md#BlockAt.Data)、[`BlockAt.BlockItemId`](../go/block.md#BlockAt.BlockItemId)、[`BlockAt.IsCraftingBlock`](../go/block.md#BlockAt.IsCraftingBlock)、[`BlockAt.IsInteractiveBlock`](../go/block.md#BlockAt.IsInteractiveBlock)、[`BlockAt.HasBlockEntity`](../go/block.md#BlockAt.HasBlockEntity) 等，共 39 个
    - Zig：[`BlockAt.isAir`](../zig/block.md#BlockAt.isAir)、[`BlockAt.data`](../zig/block.md#BlockAt.data)、[`BlockAt.blockItemId`](../zig/block.md#BlockAt.blockItemId)、[`BlockAt.isCraftingBlock`](../zig/block.md#BlockAt.isCraftingBlock)、[`BlockAt.isInteractiveBlock`](../zig/block.md#BlockAt.isInteractiveBlock)、[`BlockAt.hasBlockEntity`](../zig/block.md#BlockAt.hasBlockEntity) 等，共 38 个

### `block_get_str` {#block_get_str}

```c
bool (*block_get_str)(int32_t dim, int32_t x, int32_t y, int32_t z, int32_t prop, void* ctx, PierStrSink sink);
```

- 调用形式：`api->block_get_str(dim, x, y, z, prop, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§D 方块与方块实体（`§D blocks & block entities`）
- 表内序号：第 116 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.TypeName`](../go/block.md#BlockAt.TypeName)、[`BlockAt.Snbt`](../go/block.md#BlockAt.Snbt)、[`BlockAt.DescriptionId`](../go/block.md#BlockAt.DescriptionId)、[`BlockAt.DebugString`](../go/block.md#BlockAt.DebugString)、[`BlockAt.Tags`](../go/block.md#BlockAt.Tags)、[`BlockAt.StateText`](../go/block.md#BlockAt.StateText) 等，共 10 个
    - Zig：[`BlockAt.typeName`](../zig/block.md#BlockAt.typeName)、[`BlockAt.snbt`](../zig/block.md#BlockAt.snbt)、[`BlockAt.descriptionId`](../zig/block.md#BlockAt.descriptionId)、[`BlockAt.debugString`](../zig/block.md#BlockAt.debugString)、[`BlockAt.tags`](../zig/block.md#BlockAt.tags)、[`BlockAt.state`](../zig/block.md#BlockAt.state) 等，共 9 个

### `block_has_tag` {#block_has_tag}

```c
bool (*block_has_tag)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr tag, void* ctx, PierStrSink out);
```

维度 `dim` 中 x, y, z 处的方块带有标签 `tag` 时写入 "1"，否则写入 "0"。Block::hasTag。

- 调用形式：`api->block_has_tag(dim, x, y, z, tag, ctx, out)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - tag : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§D 方块与方块实体（`§D blocks & block entities`）
- 表内序号：第 117 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.HasTag`](../go/block.md#BlockAt.HasTag)、[`Raw.BlockHasTag`](../go/raw.md#Raw.BlockHasTag)
    - Zig：[`BlockAt.hasTag`](../zig/block.md#BlockAt.hasTag)

### `block_break_with_drops` {#block_break_with_drops}

```c
bool (*block_break_with_drops)(int32_t dim, int32_t x, int32_t y, int32_t z);
```

连同掉落物破坏维度 `dim` 中 x, y, z 处的方块，和 /setblock 的 destroy 模式一样；没有破坏任何东西时
 返回 false。Level::destroyBlock。

- 调用形式：`api->block_break_with_drops(dim, x, y, z)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
- 返回值类型：`bool`
- 所在分节：§D 方块与方块实体（`§D blocks & block entities`）
- 表内序号：第 118 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.BreakWithDrops`](../go/block.md#BlockAt.BreakWithDrops)、[`Raw.BlockBreakWithDrops`](../go/raw.md#Raw.BlockBreakWithDrops)
    - Zig：[`BlockAt.breakWithDrops`](../zig/block.md#BlockAt.breakWithDrops)

### `block_as_item` {#block_as_item}

```c
bool (*block_as_item)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr options, void* ctx, PierStrSink out);
```

把维度 `dim` 中 x, y, z 处的方块写成物品 SNBT。`options` 为 "without_data" 时不包含其方块实体的数据。

- 调用形式：`api->block_as_item(dim, x, y, z, options, ctx, out)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - options : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§D 方块与方块实体（`§D blocks & block entities`）
- 表内序号：第 119 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.AsItem`](../go/block.md#BlockAt.AsItem)、[`Raw.BlockAsItem`](../go/raw.md#Raw.BlockAsItem)
    - Zig：[`BlockAt.asItem`](../zig/block.md#BlockAt.asItem)

### `block_entity_snbt` {#block_entity_snbt}

```c
bool (*block_entity_snbt)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

`BlockActor::save`（使用默认的 `SaveContext`）的结果，以 SNBT 给出；那个位置没有方块实体时返回 false。

- 调用形式：`api->block_entity_snbt(dim, x, y, z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§D 方块与方块实体（`§D blocks & block entities`）
- 表内序号：第 120 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.EntitySNBT`](../go/block.md#BlockAt.EntitySNBT)、[`Raw.BlockEntitySnbt`](../go/raw.md#Raw.BlockEntitySnbt)
    - Zig：[`BlockAt.blockEntity`](../zig/block.md#BlockAt.blockEntity)

### `block_get_state` {#block_get_state}

```c
bool (*block_get_state)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr state_name, void* ctx,
                        PierStrSink sink);
```

方块：读写状态、碰撞形状（专用函数）

- 调用形式：`api->block_get_state(dim, x, y, z, state_name, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - state_name : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 221 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.State`](../go/block.md#BlockAt.State)、[`BlockAt.GetState`](../go/block.md#BlockAt.GetState)、[`Raw.BlockGetState`](../go/raw.md#Raw.BlockGetState)
    - Zig：[`BlockAt.getState`](../zig/block.md#BlockAt.getState)、[`BlockAt.getStateValue`](../zig/block.md#BlockAt.getStateValue)

### `block_set_state` {#block_set_state}

```c
bool (*block_set_state)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr state_name, PierStr value);
```

- 调用形式：`api->block_set_state(dim, x, y, z, state_name, value)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - state_name : `PierStr`
    - value : `PierStr`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 222 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.SetState`](../go/block.md#BlockAt.SetState)、[`Raw.BlockSetState`](../go/raw.md#Raw.BlockSetState)
    - Zig：[`BlockAt.setStateValue`](../zig/block.md#BlockAt.setStateValue)

### `block_get_collision_shape` {#block_get_collision_shape}

```c
bool (*block_get_collision_shape)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

- 调用形式：`api->block_get_collision_shape(dim, x, y, z, ctx, sink)`
- 参数：
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：实体：关系、装备、效果、几何（专用函数）（`Actor: relationships, equipment, effects, geometry (dedicated fns)`）
- 表内序号：第 223 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`BlockAt.CollisionBox`](../go/block.md#BlockAt.CollisionBox)、[`Raw.BlockGetCollisionShape`](../go/raw.md#Raw.BlockGetCollisionShape)
    - Zig：[`BlockAt.collisionBox`](../zig/block.md#BlockAt.collisionBox)

## `PierBlockNumProp` {#PierBlockNumProp}

`block_get_num` 的键。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_BPROP_IS_AIR"></span>`PIER_BPROP_IS_AIR` | `0` | 取自 `Block::isAir` |
| <span id="PIER_BPROP_DATA"></span>`PIER_BPROP_DATA` | `1` | 取自 `Block::getData`（旧版的数据值） |
| <span id="PIER_BPROP_BLOCK_ITEM_ID"></span>`PIER_BPROP_BLOCK_ITEM_ID` | `2` | 取自 `Block::getBlockItemId` |
| <span id="PIER_BPROP_IS_CRAFTING_BLOCK"></span>`PIER_BPROP_IS_CRAFTING_BLOCK` | `3` | 取自 `Block::isCraftingBlock` |
| <span id="PIER_BPROP_IS_INTERACTIVE_BLOCK"></span>`PIER_BPROP_IS_INTERACTIVE_BLOCK` | `4` | 取自 `Block::isInteractiveBlock` |
| <span id="PIER_BPROP_HAS_BLOCK_ENTITY"></span>`PIER_BPROP_HAS_BLOCK_ENTITY` | `5` | `BlockSource::getBlockEntity(pos) != null` |
| <span id="PIER_BPROP_LIGHT"></span>`PIER_BPROP_LIGHT` | `6` | 取自 `Block::getLight` |
| <span id="PIER_BPROP_LIGHT_EMISSION"></span>`PIER_BPROP_LIGHT_EMISSION` | `7` | 取自 `Block::getLightEmission` |
| <span id="PIER_BPROP_DESTROY_SPEED"></span>`PIER_BPROP_DESTROY_SPEED` | `8` | 取自 `Block::getDestroySpeed` |
| <span id="PIER_BPROP_EXPLOSION_RESISTANCE"></span>`PIER_BPROP_EXPLOSION_RESISTANCE` | `9` | 取自 `Block::getExplosionResistance` |
| <span id="PIER_BPROP_FRICTION"></span>`PIER_BPROP_FRICTION` | `10` | 取自 `Block::getFriction` |
| <span id="PIER_BPROP_IS_CONTAINER"></span>`PIER_BPROP_IS_CONTAINER` | `11` | 取自 `Block::isContainerBlock` |
| <span id="PIER_BPROP_IS_DOOR"></span>`PIER_BPROP_IS_DOOR` | `12` | 读取 `BlockProperty::Door` 方块属性。 |
| <span id="PIER_BPROP_IS_FENCE"></span>`PIER_BPROP_IS_FENCE` | `13` | 取自 `Block::isFenceBlock` |
| <span id="PIER_BPROP_IS_RAIL"></span>`PIER_BPROP_IS_RAIL` | `14` | 取自 `Block::isRailBlock` |
| <span id="PIER_BPROP_IS_SLAB"></span>`PIER_BPROP_IS_SLAB` | `15` | 取自 `Block::isSlabBlock` |
| <span id="PIER_BPROP_IS_STAIR"></span>`PIER_BPROP_IS_STAIR` | `16` | 读取 `BlockProperty::Stair` 方块属性。 |
| <span id="PIER_BPROP_IS_WALL"></span>`PIER_BPROP_IS_WALL` | `17` | 取自 `Block::isWallBlock` |
| <span id="PIER_BPROP_IS_CROP"></span>`PIER_BPROP_IS_CROP` | `18` | 取自 `Block::isCropBlock` |
| <span id="PIER_BPROP_IS_UNBREAKABLE"></span>`PIER_BPROP_IS_UNBREAKABLE` | `19` | 取自 `Block::isUnbreakable` |
| <span id="PIER_BPROP_REDSTONE_SIGNAL"></span>`PIER_BPROP_REDSTONE_SIGNAL` | `20` | 取自 `Block::getDirectSignal` |
| <span id="PIER_BPROP_COMPARATOR_SIGNAL"></span>`PIER_BPROP_COMPARATOR_SIGNAL` | `21` | 取自 `Block::getComparatorSignal` |
| <span id="PIER_BPROP_IS_SIGNAL_SOURCE"></span>`PIER_BPROP_IS_SIGNAL_SOURCE` | `22` | 取自 `Block::isSignalSource` |
| <span id="PIER_BPROP_VARIANT"></span>`PIER_BPROP_VARIANT` | `23` | 取自 `Block::getVariant` |
| <span id="PIER_BPROP_BURN_ODDS"></span>`PIER_BPROP_BURN_ODDS` | `24` | 取自 `Block::getBurnOdds` |
| <span id="PIER_BPROP_FLAME_ODDS"></span>`PIER_BPROP_FLAME_ODDS` | `25` | 取自 `Block::getFlameOdds` |
| <span id="PIER_BPROP_BOUNCINESS"></span>`PIER_BPROP_BOUNCINESS` | `26` | 取自 `Block::getBounciness` |
| <span id="PIER_BPROP_IS_SOLID"></span>`PIER_BPROP_IS_SOLID` | `27` | 取自 `Block::isSolid` |
| <span id="PIER_BPROP_REQUIRES_TOOL"></span>`PIER_BPROP_REQUIRES_TOOL` | `28` | 取自 `Block::requiresCorrectToolForDrops` |
| <span id="PIER_BPROP_IS_THIN_FENCE"></span>`PIER_BPROP_IS_THIN_FENCE` | `29` | `BlockType::isThinFenceBlock` |
| <span id="PIER_BPROP_IS_LEVER"></span>`PIER_BPROP_IS_LEVER` | `30` | `BlockType::isLeverBlock` |
| <span id="PIER_BPROP_IS_STEM"></span>`PIER_BPROP_IS_STEM` | `31` | `BlockType::isStemBlock` |
| <span id="PIER_BPROP_CAN_INSTATICK"></span>`PIER_BPROP_CAN_INSTATICK` | `32` | `BlockType::canInstatick` |
| <span id="PIER_BPROP_MAP_COLOR"></span>`PIER_BPROP_MAP_COLOR` | `33` | `BlockType::getMapColor`，0xRRGGBB 形式 |
| <span id="PIER_BPROP_SUPPORTS_TOP"></span>`PIER_BPROP_SUPPORTS_TOP` | `34` | 顶面能否满足任意类型的方块支撑要求。 |
| <span id="PIER_BPROP_NETWORK_ID"></span>`PIER_BPROP_NETWORK_ID` | `35` | 当前方块状态组合的无符号网络 ID。 |
| <span id="PIER_BPROP_RAW_BRIGHTNESS"></span>`PIER_BPROP_RAW_BRIGHTNESS` | `36` | 计入当前天空变暗效果后的方块位置亮度。 |
| <span id="PIER_BPROP_HAS_COMPARATOR_SIGNAL"></span>`PIER_BPROP_HAS_COMPARATOR_SIGNAL` | `37` | 该方块是否向比较器提供输出。 |

## `PierBlockStrProp` {#PierBlockStrProp}

`block_get_str` 的键。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_BSTR_TYPE_NAME"></span>`PIER_BSTR_TYPE_NAME` | `0` | 取自 `Block::getTypeName` |
| <span id="PIER_BSTR_SNBT"></span>`PIER_BSTR_SNBT` | `1` | 取自 `Block::mSerializationId`，以 SNBT `{name,states,version}` 给出 |
| <span id="PIER_BSTR_DESCRIPTION_ID"></span>`PIER_BSTR_DESCRIPTION_ID` | `2` | 取自 `Block::getDescriptionId` |
| <span id="PIER_BSTR_DEBUG_STRING"></span>`PIER_BSTR_DEBUG_STRING` | `3` | 取自 `Block::toDebugString` |
| <span id="PIER_BSTR_TAGS"></span>`PIER_BSTR_TAGS` | `4` | 取自 `Block::mTags`，以 SNBT 字符串列表 `["a","b"]` 给出 |
| <span id="PIER_BSTR_STATE"></span>`PIER_BSTR_STATE` | `5` | SNBT `{state_name:value,…}`，全部方块状态 |
| <span id="PIER_BSTR_COLLISION_SHAPE"></span>`PIER_BSTR_COLLISION_SHAPE` | `6` | SNBT `[{min:[x,y,z],max:[x,y,z]},…]` |
| <span id="PIER_BSTR_OUTLINE_SHAPE"></span>`PIER_BSTR_OUTLINE_SHAPE` | `7` | SNBT `[{min,max}]`，渲染用的轮廓 |
| <span id="PIER_BSTR_DISPLAY_NAME"></span>`PIER_BSTR_DISPLAY_NAME` | `8` | 取自 `Block::getDisplayName` |
