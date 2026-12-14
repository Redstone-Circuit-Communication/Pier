# Blocks

??? note "Section notes in abi.h"

    **§D blocks & block entities**

    **Actor: relationships, equipment, effects, geometry (dedicated fns)**

## Slots {#slots}

### `block_get_num` {#block_get_num}

```c
bool (*block_get_num)(int32_t dim, int32_t x, int32_t y, int32_t z, int32_t prop, double* out);
```

- Call: `api->block_get_num(dim, x, y, z, prop, out)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - prop : `int32_t`
    - out : `double*`
- Return type: `bool`
- Section of abi.h: §D blocks & block entities
- Position in the table: slot 115, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.IsAir`](../go/block.md#BlockAt.IsAir), [`BlockAt.Data`](../go/block.md#BlockAt.Data), [`BlockAt.BlockItemId`](../go/block.md#BlockAt.BlockItemId), [`BlockAt.IsCraftingBlock`](../go/block.md#BlockAt.IsCraftingBlock), [`BlockAt.IsInteractiveBlock`](../go/block.md#BlockAt.IsInteractiveBlock), [`BlockAt.HasBlockEntity`](../go/block.md#BlockAt.HasBlockEntity) and more, 39 in all
    - Zig: [`BlockAt.isAir`](../zig/block.md#BlockAt.isAir), [`BlockAt.data`](../zig/block.md#BlockAt.data), [`BlockAt.blockItemId`](../zig/block.md#BlockAt.blockItemId), [`BlockAt.isCraftingBlock`](../zig/block.md#BlockAt.isCraftingBlock), [`BlockAt.isInteractiveBlock`](../zig/block.md#BlockAt.isInteractiveBlock), [`BlockAt.hasBlockEntity`](../zig/block.md#BlockAt.hasBlockEntity) and more, 38 in all

### `block_get_str` {#block_get_str}

```c
bool (*block_get_str)(int32_t dim, int32_t x, int32_t y, int32_t z, int32_t prop, void* ctx, PierStrSink sink);
```

- Call: `api->block_get_str(dim, x, y, z, prop, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §D blocks & block entities
- Position in the table: slot 116, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.TypeName`](../go/block.md#BlockAt.TypeName), [`BlockAt.Snbt`](../go/block.md#BlockAt.Snbt), [`BlockAt.DescriptionId`](../go/block.md#BlockAt.DescriptionId), [`BlockAt.DebugString`](../go/block.md#BlockAt.DebugString), [`BlockAt.Tags`](../go/block.md#BlockAt.Tags), [`BlockAt.StateText`](../go/block.md#BlockAt.StateText) and more, 10 in all
    - Zig: [`BlockAt.typeName`](../zig/block.md#BlockAt.typeName), [`BlockAt.snbt`](../zig/block.md#BlockAt.snbt), [`BlockAt.descriptionId`](../zig/block.md#BlockAt.descriptionId), [`BlockAt.debugString`](../zig/block.md#BlockAt.debugString), [`BlockAt.tags`](../zig/block.md#BlockAt.tags), [`BlockAt.state`](../zig/block.md#BlockAt.state) and more, 9 in all

### `block_has_tag` {#block_has_tag}

```c
bool (*block_has_tag)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr tag, void* ctx, PierStrSink out);
```

Writes "1" when the block at x, y, z in `dim` has tag `tag`, else "0". `Block::hasTag`.

- Call: `api->block_has_tag(dim, x, y, z, tag, ctx, out)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - tag : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §D blocks & block entities
- Position in the table: slot 117, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.HasTag`](../go/block.md#BlockAt.HasTag), [`Raw.BlockHasTag`](../go/raw.md#Raw.BlockHasTag)
    - Zig: [`BlockAt.hasTag`](../zig/block.md#BlockAt.hasTag)

### `block_break_with_drops` {#block_break_with_drops}

```c
bool (*block_break_with_drops)(int32_t dim, int32_t x, int32_t y, int32_t z);
```

Breaks the block at x, y, z in `dim` with its drops, as /setblock does in destroy mode; false when nothing was broken. `Level::destroyBlock`.

- Call: `api->block_break_with_drops(dim, x, y, z)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
- Return type: `bool`
- Section of abi.h: §D blocks & block entities
- Position in the table: slot 118, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.BreakWithDrops`](../go/block.md#BlockAt.BreakWithDrops), [`Raw.BlockBreakWithDrops`](../go/raw.md#Raw.BlockBreakWithDrops)
    - Zig: [`BlockAt.breakWithDrops`](../zig/block.md#BlockAt.breakWithDrops)

### `block_as_item` {#block_as_item}

```c
bool (*block_as_item)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr options, void* ctx, PierStrSink out);
```

Writes the block at x, y, z in `dim` as item SNBT. `options` "`without_data`" leaves out the data of its block actor.

- Call: `api->block_as_item(dim, x, y, z, options, ctx, out)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - options : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §D blocks & block entities
- Position in the table: slot 119, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.AsItem`](../go/block.md#BlockAt.AsItem), [`Raw.BlockAsItem`](../go/raw.md#Raw.BlockAsItem)
    - Zig: [`BlockAt.asItem`](../zig/block.md#BlockAt.asItem)

### `block_entity_snbt` {#block_entity_snbt}

```c
bool (*block_entity_snbt)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

`BlockActor::save` (with default SaveContext) as SNBT; false if none there.

- Call: `api->block_entity_snbt(dim, x, y, z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §D blocks & block entities
- Position in the table: slot 120, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.EntitySNBT`](../go/block.md#BlockAt.EntitySNBT), [`Raw.BlockEntitySnbt`](../go/raw.md#Raw.BlockEntitySnbt)
    - Zig: [`BlockAt.blockEntity`](../zig/block.md#BlockAt.blockEntity)

### `block_get_state` {#block_get_state}

```c
bool (*block_get_state)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr state_name, void* ctx,
                        PierStrSink sink);
```

Block: state get/set, collision shape (dedicated fns)

- Call: `api->block_get_state(dim, x, y, z, state_name, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - state_name : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 221, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.State`](../go/block.md#BlockAt.State), [`BlockAt.GetState`](../go/block.md#BlockAt.GetState), [`Raw.BlockGetState`](../go/raw.md#Raw.BlockGetState)
    - Zig: [`BlockAt.getState`](../zig/block.md#BlockAt.getState), [`BlockAt.getStateValue`](../zig/block.md#BlockAt.getStateValue)

### `block_set_state` {#block_set_state}

```c
bool (*block_set_state)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr state_name, PierStr value);
```

- Call: `api->block_set_state(dim, x, y, z, state_name, value)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - state_name : `PierStr`
    - value : `PierStr`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 222, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.SetState`](../go/block.md#BlockAt.SetState), [`Raw.BlockSetState`](../go/raw.md#Raw.BlockSetState)
    - Zig: [`BlockAt.setStateValue`](../zig/block.md#BlockAt.setStateValue)

### `block_get_collision_shape` {#block_get_collision_shape}

```c
bool (*block_get_collision_shape)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
```

- Call: `api->block_get_collision_shape(dim, x, y, z, ctx, sink)`
- Parameters:
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Actor: relationships, equipment, effects, geometry (dedicated fns)
- Position in the table: slot 223, counting from 0
- Callers in each binding:
    - Go: [`BlockAt.CollisionBox`](../go/block.md#BlockAt.CollisionBox), [`Raw.BlockGetCollisionShape`](../go/raw.md#Raw.BlockGetCollisionShape)
    - Zig: [`BlockAt.collisionBox`](../zig/block.md#BlockAt.collisionBox)

## `PierBlockNumProp` {#PierBlockNumProp}

`block_get_num` keys.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_BPROP_IS_AIR"></span>`PIER_BPROP_IS_AIR` | `0` | `Block::isAir` |
| <span id="PIER_BPROP_DATA"></span>`PIER_BPROP_DATA` | `1` | `Block::getData` (legacy data value) |
| <span id="PIER_BPROP_BLOCK_ITEM_ID"></span>`PIER_BPROP_BLOCK_ITEM_ID` | `2` | `Block::getBlockItemId` |
| <span id="PIER_BPROP_IS_CRAFTING_BLOCK"></span>`PIER_BPROP_IS_CRAFTING_BLOCK` | `3` | `Block::isCraftingBlock` |
| <span id="PIER_BPROP_IS_INTERACTIVE_BLOCK"></span>`PIER_BPROP_IS_INTERACTIVE_BLOCK` | `4` | `Block::isInteractiveBlock` |
| <span id="PIER_BPROP_HAS_BLOCK_ENTITY"></span>`PIER_BPROP_HAS_BLOCK_ENTITY` | `5` | `BlockSource::getBlockEntity`(pos) != null |
| <span id="PIER_BPROP_LIGHT"></span>`PIER_BPROP_LIGHT` | `6` | `Block::getLight` |
| <span id="PIER_BPROP_LIGHT_EMISSION"></span>`PIER_BPROP_LIGHT_EMISSION` | `7` | `Block::getLightEmission` |
| <span id="PIER_BPROP_DESTROY_SPEED"></span>`PIER_BPROP_DESTROY_SPEED` | `8` | `Block::getDestroySpeed` |
| <span id="PIER_BPROP_EXPLOSION_RESISTANCE"></span>`PIER_BPROP_EXPLOSION_RESISTANCE` | `9` | `Block::getExplosionResistance` |
| <span id="PIER_BPROP_FRICTION"></span>`PIER_BPROP_FRICTION` | `10` | `Block::getFriction` |
| <span id="PIER_BPROP_IS_CONTAINER"></span>`PIER_BPROP_IS_CONTAINER` | `11` | `Block::isContainerBlock` |
| <span id="PIER_BPROP_IS_DOOR"></span>`PIER_BPROP_IS_DOOR` | `12` | `BlockProperty::Door` |
| <span id="PIER_BPROP_IS_FENCE"></span>`PIER_BPROP_IS_FENCE` | `13` | `Block::isFenceBlock` |
| <span id="PIER_BPROP_IS_RAIL"></span>`PIER_BPROP_IS_RAIL` | `14` | `Block::isRailBlock` |
| <span id="PIER_BPROP_IS_SLAB"></span>`PIER_BPROP_IS_SLAB` | `15` | `Block::isSlabBlock` |
| <span id="PIER_BPROP_IS_STAIR"></span>`PIER_BPROP_IS_STAIR` | `16` | `BlockProperty::Stair` |
| <span id="PIER_BPROP_IS_WALL"></span>`PIER_BPROP_IS_WALL` | `17` | `Block::isWallBlock` |
| <span id="PIER_BPROP_IS_CROP"></span>`PIER_BPROP_IS_CROP` | `18` | `Block::isCropBlock` |
| <span id="PIER_BPROP_IS_UNBREAKABLE"></span>`PIER_BPROP_IS_UNBREAKABLE` | `19` | `Block::isUnbreakable` |
| <span id="PIER_BPROP_REDSTONE_SIGNAL"></span>`PIER_BPROP_REDSTONE_SIGNAL` | `20` | `Block::getDirectSignal` |
| <span id="PIER_BPROP_COMPARATOR_SIGNAL"></span>`PIER_BPROP_COMPARATOR_SIGNAL` | `21` | `Block::getComparatorSignal` |
| <span id="PIER_BPROP_IS_SIGNAL_SOURCE"></span>`PIER_BPROP_IS_SIGNAL_SOURCE` | `22` | `Block::isSignalSource` |
| <span id="PIER_BPROP_VARIANT"></span>`PIER_BPROP_VARIANT` | `23` | `Block::getVariant` |
| <span id="PIER_BPROP_BURN_ODDS"></span>`PIER_BPROP_BURN_ODDS` | `24` | `Block::getBurnOdds` |
| <span id="PIER_BPROP_FLAME_ODDS"></span>`PIER_BPROP_FLAME_ODDS` | `25` | `Block::getFlameOdds` |
| <span id="PIER_BPROP_BOUNCINESS"></span>`PIER_BPROP_BOUNCINESS` | `26` | `Block::getBounciness` |
| <span id="PIER_BPROP_IS_SOLID"></span>`PIER_BPROP_IS_SOLID` | `27` | `Block::isSolid` |
| <span id="PIER_BPROP_REQUIRES_TOOL"></span>`PIER_BPROP_REQUIRES_TOOL` | `28` | `Block::requiresCorrectToolForDrops` |
| <span id="PIER_BPROP_IS_THIN_FENCE"></span>`PIER_BPROP_IS_THIN_FENCE` | `29` | `BlockType::isThinFenceBlock` |
| <span id="PIER_BPROP_IS_LEVER"></span>`PIER_BPROP_IS_LEVER` | `30` | `BlockType::isLeverBlock` |
| <span id="PIER_BPROP_IS_STEM"></span>`PIER_BPROP_IS_STEM` | `31` | `BlockType::isStemBlock` |
| <span id="PIER_BPROP_CAN_INSTATICK"></span>`PIER_BPROP_CAN_INSTATICK` | `32` | `BlockType::canInstatick` |
| <span id="PIER_BPROP_MAP_COLOR"></span>`PIER_BPROP_MAP_COLOR` | `33` | `BlockType::getMapColor` as 0xRRGGBB |
| <span id="PIER_BPROP_SUPPORTS_TOP"></span>`PIER_BPROP_SUPPORTS_TOP` | `34` | Top face supplies any block support. |
| <span id="PIER_BPROP_NETWORK_ID"></span>`PIER_BPROP_NETWORK_ID` | `35` | Unsigned network ID of the current block permutation. |
| <span id="PIER_BPROP_RAW_BRIGHTNESS"></span>`PIER_BPROP_RAW_BRIGHTNESS` | `36` | Cell brightness with the current sky darkening applied. |
| <span id="PIER_BPROP_HAS_COMPARATOR_SIGNAL"></span>`PIER_BPROP_HAS_COMPARATOR_SIGNAL` | `37` | Whether the block provides comparator output. |

## `PierBlockStrProp` {#PierBlockStrProp}

`block_get_str` keys.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_BSTR_TYPE_NAME"></span>`PIER_BSTR_TYPE_NAME` | `0` | `Block::getTypeName` |
| <span id="PIER_BSTR_SNBT"></span>`PIER_BSTR_SNBT` | `1` | `Block::mSerializationId` → SNBT {name,states,version} |
| <span id="PIER_BSTR_DESCRIPTION_ID"></span>`PIER_BSTR_DESCRIPTION_ID` | `2` | `Block::getDescriptionId` |
| <span id="PIER_BSTR_DEBUG_STRING"></span>`PIER_BSTR_DEBUG_STRING` | `3` | `Block::toDebugString` |
| <span id="PIER_BSTR_TAGS"></span>`PIER_BSTR_TAGS` | `4` | `Block::mTags` → SNBT string list \["a","b"\] |
| <span id="PIER_BSTR_STATE"></span>`PIER_BSTR_STATE` | `5` | SNBT {`state_name`:value,…} all block states |
| <span id="PIER_BSTR_COLLISION_SHAPE"></span>`PIER_BSTR_COLLISION_SHAPE` | `6` | SNBT \[{min:\[x,y,z\],max:\[x,y,z\]},…\] |
| <span id="PIER_BSTR_OUTLINE_SHAPE"></span>`PIER_BSTR_OUTLINE_SHAPE` | `7` | SNBT \[{min,max}\] render outline |
| <span id="PIER_BSTR_DISPLAY_NAME"></span>`PIER_BSTR_DISPLAY_NAME` | `8` | `Block::getDisplayName` |
