# Items and containers

??? note "Section notes in abi.h"

    **§E items (SNBT value objects) & containers**

    **Item: enchants, matching, NBT (dedicated fns)**

    **Client-side container resync**

    `container_set_item` / `_clear` / `_add_item` all write through `Container::setItem`, which mutates the server's copy and sends nothing. The client keeps rendering whatever it last received, so a bulk rewrite (swapping a player's inventory on a cross-dimension teleport, say) looks like it did nothing until the player clicks a slot and forces a resync.

    Call this once after a batch of writes. Batching matters: this pushes the whole container, so calling it per-slot inside a loop is a packet storm for no benefit.

    **Appended: bulk block reads and writes**

    **Host information. Thread-safe.**

    World snapshots. Server thread. A successful call sinks one UTF-8 JSON value. False indicates an unavailable world or chunk, or invalid arguments. Chunk queries never load a chunk. The snapshot is independent of later world changes.

## Slots {#slots}

### `item_get_num` {#item_get_num}

```c
bool (*item_get_num)(PierStr item_snbt, int32_t prop, double* out);
```

- Call: `api->item_get_num(item_snbt, prop, out)`
- Parameters:
    - item_snbt : `PierStr`
    - prop : `int32_t`
    - out : `double*`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 121, counting from 0
- Callers in each binding:
    - Go: [`Item.Count`](../go/item.md#Item.Count), [`Item.MaxStackSize`](../go/item.md#Item.MaxStackSize), [`Item.AuxValue`](../go/item.md#Item.AuxValue), [`Item.Id`](../go/item.md#Item.Id), [`Item.Damage`](../go/item.md#Item.Damage), [`Item.IsNull`](../go/item.md#Item.IsNull) and more, 42 in all
    - Zig: [`Item.count`](../zig/item.md#Item.count), [`Item.maxStackSize`](../zig/item.md#Item.maxStackSize), [`Item.auxValue`](../zig/item.md#Item.auxValue), [`Item.id`](../zig/item.md#Item.id), [`Item.damage`](../zig/item.md#Item.damage), [`Item.isNull`](../zig/item.md#Item.isNull) and more, 41 in all

### `item_get_str` {#item_get_str}

```c
bool (*item_get_str)(PierStr item_snbt, int32_t prop, void* ctx, PierStrSink sink);
```

- Call: `api->item_get_str(item_snbt, prop, ctx, sink)`
- Parameters:
    - item_snbt : `PierStr`
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 122, counting from 0
- Callers in each binding:
    - Go: [`Item.TypeName`](../go/item.md#Item.TypeName), [`Item.Name`](../go/item.md#Item.Name), [`Item.CustomName`](../go/item.md#Item.CustomName), [`Item.RawNameId`](../go/item.md#Item.RawNameId), [`Item.Lore`](../go/item.md#Item.Lore), [`Item.CanDestroy`](../go/item.md#Item.CanDestroy) and more, 12 in all
    - Zig: [`Item.typeName`](../zig/item.md#Item.typeName), [`Item.name`](../zig/item.md#Item.name), [`Item.customName`](../zig/item.md#Item.customName), [`Item.rawNameId`](../zig/item.md#Item.rawNameId), [`Item.lore`](../zig/item.md#Item.lore), [`Item.canDestroy`](../zig/item.md#Item.canDestroy) and more, 11 in all

### `item_set_custom_name` {#item_set_custom_name}

```c
bool (*item_set_custom_name)(PierStr item_snbt, PierStr name, void* ctx, PierStrSink out);
```

Writes `item_snbt` with the custom name `name`. `ItemStackBase::setCustomName`.

- Call: `api->item_set_custom_name(item_snbt, name, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - name : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 123, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemSetCustomName`](../go/raw.md#Raw.ItemSetCustomName)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_set_damage` {#item_set_damage}

```c
bool (*item_set_damage)(PierStr item_snbt, int32_t damage, void* ctx, PierStrSink out);
```

Writes `item_snbt` with damage `damage`. `ItemStackBase::setDamageValue`.

- Call: `api->item_set_damage(item_snbt, damage, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - damage : `int32_t`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 124, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemSetDamage`](../go/raw.md#Raw.ItemSetDamage)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_set_count` {#item_set_count}

```c
bool (*item_set_count)(PierStr item_snbt, int32_t count, void* ctx, PierStrSink out);
```

Writes `item_snbt` with stack size `count`.

- Call: `api->item_set_count(item_snbt, count, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - count : `int32_t`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 125, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemSetCount`](../go/raw.md#Raw.ItemSetCount)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_set_lore` {#item_set_lore}

```c
bool (*item_set_lore)(PierStr item_snbt, PierStr lore_snbt, void* ctx, PierStrSink out);
```

Writes `item_snbt` with the lore `lore_snbt`, an SNBT list of lines such as \["l1","l2"\]. `ItemStackBase::setCustomLore`.

- Call: `api->item_set_lore(item_snbt, lore_snbt, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - lore_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 126, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemSetLore`](../go/raw.md#Raw.ItemSetLore)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_set_unbreakable` {#item_set_unbreakable}

```c
bool (*item_set_unbreakable)(PierStr item_snbt, bool unbreakable, void* ctx, PierStrSink out);
```

Writes `item_snbt` made unbreakable, or breakable again. `ItemStackBase::setUnbreakable`.

- Call: `api->item_set_unbreakable(item_snbt, unbreakable, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - unbreakable : `bool`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 127, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemSetUnbreakable`](../go/raw.md#Raw.ItemSetUnbreakable)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_hurt_and_break` {#item_hurt_and_break}

```c
bool (*item_hurt_and_break)(PierStr item_snbt, int32_t damage, void* ctx, PierStrSink out);
```

Writes `item_snbt` after `damage` points of wear. `ItemStackBase::hurtAndBreak`.

- Call: `api->item_hurt_and_break(item_snbt, damage, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - damage : `int32_t`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 128, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemHurtAndBreak`](../go/raw.md#Raw.ItemHurtAndBreak)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_set_repair_cost` {#item_set_repair_cost}

```c
bool (*item_set_repair_cost)(PierStr item_snbt, int32_t cost, void* ctx, PierStrSink out);
```

Writes `item_snbt` with anvil repair cost `cost`. `ItemStackBase::setRepairCost`.

- Call: `api->item_set_repair_cost(item_snbt, cost, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - cost : `int32_t`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 129, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemSetRepairCost`](../go/raw.md#Raw.ItemSetRepairCost)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_add_enchant` {#item_add_enchant}

```c
bool (*item_add_enchant)(PierStr item_snbt, PierStr enchant, void* ctx, PierStrSink out);
```

Writes `item_snbt` with the enchantment `enchant`, written "name:level".

- Call: `api->item_add_enchant(item_snbt, enchant, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - enchant : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 130, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemAddEnchant`](../go/raw.md#Raw.ItemAddEnchant)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_remove_enchants` {#item_remove_enchants}

```c
bool (*item_remove_enchants)(PierStr item_snbt, void* ctx, PierStrSink out);
```

Writes `item_snbt` without its enchantments. `ItemStackBase::removeEnchants`.

- Call: `api->item_remove_enchants(item_snbt, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 131, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemRemoveEnchants`](../go/raw.md#Raw.ItemRemoveEnchants)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_clear_lore` {#item_clear_lore}

```c
bool (*item_clear_lore)(PierStr item_snbt, void* ctx, PierStrSink out);
```

Writes `item_snbt` without its lore. `ItemStackBase::clearCustomLore`.

- Call: `api->item_clear_lore(item_snbt, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 132, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemClearLore`](../go/raw.md#Raw.ItemClearLore)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_reset_name` {#item_reset_name}

```c
bool (*item_reset_name)(PierStr item_snbt, void* ctx, PierStrSink out);
```

Writes `item_snbt` without its custom name. `ItemStackBase::resetHoverName`.

- Call: `api->item_reset_name(item_snbt, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 133, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemResetName`](../go/raw.md#Raw.ItemResetName)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_set_can_destroy` {#item_set_can_destroy}

```c
bool (*item_set_can_destroy)(PierStr item_snbt, PierStr blocks_snbt, void* ctx, PierStrSink out);
```

Writes `item_snbt` that may break only the blocks in `blocks_snbt`, an SNBT list of names. `ItemStackBase::setCanDestroy`.

- Call: `api->item_set_can_destroy(item_snbt, blocks_snbt, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - blocks_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 134, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemSetCanDestroy`](../go/raw.md#Raw.ItemSetCanDestroy)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `item_set_can_place_on` {#item_set_can_place_on}

```c
bool (*item_set_can_place_on)(PierStr item_snbt, PierStr blocks_snbt, void* ctx, PierStrSink out);
```

Writes `item_snbt` that may be placed only on the blocks in `blocks_snbt`, an SNBT list of names. `ItemStackBase::setCanPlaceOn`.

- Call: `api->item_set_can_place_on(item_snbt, blocks_snbt, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - blocks_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 135, counting from 0
- Callers in each binding:
    - Go: [`Item.Transform`](../go/item.md#Item.Transform), [`Raw.ItemSetCanPlaceOn`](../go/raw.md#Raw.ItemSetCanPlaceOn)
    - Zig: [`Item.transform`](../zig/item.md#Item.transform), [`Item.withCustomName`](../zig/item.md#Item.withCustomName), [`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName), [`Item.withDamage`](../zig/item.md#Item.withDamage), [`Item.withCount`](../zig/item.md#Item.withCount), [`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) and more, 14 in all

### `container_size` {#container_size}

```c
bool (*container_size)(PierContainerRef ref, int32_t* out);
```

- Call: `api->container_size(ref, out)`
- Parameters:
    - ref : `PierContainerRef`
    - out : `int32_t*`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 136, counting from 0
- Callers in each binding:
    - Go: [`Container.Size`](../go/item.md#Container.Size), [`Raw.ContainerSize`](../go/raw.md#Raw.ContainerSize)
    - Zig: [`container.Container.size`](../zig/item.md#container.Container.size)

### `container_get_item` {#container_get_item}

```c
bool (*container_get_item)(PierContainerRef ref, int32_t slot, void* ctx, PierStrSink sink);
```

Slot content as item SNBT (empty slots yield the air item's SNBT).

- Call: `api->container_get_item(ref, slot, ctx, sink)`
- Parameters:
    - ref : `PierContainerRef`
    - slot : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 137, counting from 0
- Callers in each binding:
    - Go: [`Container.Item`](../go/item.md#Container.Item), [`Raw.ContainerGetItem`](../go/raw.md#Raw.ContainerGetItem)
    - Zig: [`container.Container.item`](../zig/item.md#container.Container.item)

### `container_set_item` {#container_set_item}

```c
bool (*container_set_item)(PierContainerRef ref, int32_t slot, PierStr item_snbt);
```

- Call: `api->container_set_item(ref, slot, item_snbt)`
- Parameters:
    - ref : `PierContainerRef`
    - slot : `int32_t`
    - item_snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 138, counting from 0
- Callers in each binding:
    - Go: [`Container.SetItem`](../go/item.md#Container.SetItem), [`Raw.ContainerSetItem`](../go/raw.md#Raw.ContainerSetItem)
    - Zig: [`container.Container.setItem`](../zig/item.md#container.Container.setItem)

### `container_add_item` {#container_add_item}

```c
bool (*container_add_item)(PierContainerRef ref, PierStr item_snbt);
```

- Call: `api->container_add_item(ref, item_snbt)`
- Parameters:
    - ref : `PierContainerRef`
    - item_snbt : `PierStr`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 139, counting from 0
- Callers in each binding:
    - Go: [`Container.AddItem`](../go/item.md#Container.AddItem), [`Raw.ContainerAddItem`](../go/raw.md#Raw.ContainerAddItem)
    - Zig: [`container.Container.addItem`](../zig/item.md#container.Container.addItem)

### `container_remove_item` {#container_remove_item}

```c
bool (*container_remove_item)(PierContainerRef ref, int32_t slot, int32_t count);
```

- Call: `api->container_remove_item(ref, slot, count)`
- Parameters:
    - ref : `PierContainerRef`
    - slot : `int32_t`
    - count : `int32_t`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 140, counting from 0
- Callers in each binding:
    - Go: [`Container.RemoveItem`](../go/item.md#Container.RemoveItem), [`Raw.ContainerRemoveItem`](../go/raw.md#Raw.ContainerRemoveItem)
    - Zig: [`container.Container.removeItem`](../zig/item.md#container.Container.removeItem)

### `container_clear` {#container_clear}

```c
bool (*container_clear)(PierContainerRef ref);
```

- Call: `api->container_clear(ref)`
- Parameters:
    - ref : `PierContainerRef`
- Return type: `bool`
- Section of abi.h: §E items (SNBT value objects) & containers
- Position in the table: slot 141, counting from 0
- Callers in each binding:
    - Go: [`Container.Clear`](../go/item.md#Container.Clear), [`Raw.ContainerClear`](../go/raw.md#Raw.ContainerClear)
    - Zig: [`container.Container.clear`](../zig/item.md#container.Container.clear)

### `item_get_enchants` {#item_get_enchants}

```c
bool (*item_get_enchants)(PierStr item_snbt, void* ctx, PierStrSink sink);
```

SNBT \[{id, level},…\]

- Call: `api->item_get_enchants(item_snbt, ctx, sink)`
- Parameters:
    - item_snbt : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Item: enchants, matching, NBT (dedicated fns)
- Position in the table: slot 224, counting from 0
- Callers in each binding:
    - Go: [`Item.Enchants`](../go/item.md#Item.Enchants), [`Item.EnchantList`](../go/item.md#Item.EnchantList), [`Raw.ItemGetEnchants`](../go/raw.md#Raw.ItemGetEnchants)
    - Zig: [`Item.enchants`](../zig/item.md#Item.enchants)

### `item_set_enchants` {#item_set_enchants}

```c
bool (*item_set_enchants)(PierStr item_snbt, PierStr enchants_snbt, void* ctx, PierStrSink out);
```

Replace the enchantments on a snapshot. Input is \[{id,level},…\], with unique names or numeric IDs and positive vanilla levels. An empty list clears the set. On failure no output is emitted.

- Call: `api->item_set_enchants(item_snbt, enchants_snbt, ctx, out)`
- Parameters:
    - item_snbt : `PierStr`
    - enchants_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Item: enchants, matching, NBT (dedicated fns)
- Position in the table: slot 225, counting from 0
- Callers in each binding:
    - Go: [`Item.WithEnchants`](../go/item.md#Item.WithEnchants), [`Raw.ItemSetEnchants`](../go/raw.md#Raw.ItemSetEnchants)
    - Zig: [`Item.withEnchants`](../zig/item.md#Item.withEnchants)

### `item_matches` {#item_matches}

```c
bool (*item_matches)(PierStr a, PierStr b);
```

Compares two item snapshots with Bedrock's matchesItem, ignoring stack count. Returns false for an unreadable snapshot or a mismatch. Server thread only.

- Call: `api->item_matches(a, b)`
- Parameters:
    - a : `PierStr`
    - b : `PierStr`
- Return type: `bool`
- Section of abi.h: Item: enchants, matching, NBT (dedicated fns)
- Position in the table: slot 226, counting from 0
- Callers in each binding:
    - Go: [`Item.Matches`](../go/item.md#Item.Matches), [`Raw.ItemMatches`](../go/raw.md#Raw.ItemMatches)
    - Zig: [`Item.matches`](../zig/item.md#Item.matches)

### `item_get_user_data` {#item_get_user_data}

```c
bool (*item_get_user_data)(PierStr item_snbt, void* ctx, PierStrSink sink);
```

- Call: `api->item_get_user_data(item_snbt, ctx, sink)`
- Parameters:
    - item_snbt : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- Return type: `bool`
- Section of abi.h: Item: enchants, matching, NBT (dedicated fns)
- Position in the table: slot 227, counting from 0
- Callers in each binding:
    - Go: [`Item.UserDataSNBT`](../go/item.md#Item.UserDataSNBT), [`Raw.ItemGetUserData`](../go/raw.md#Raw.ItemGetUserData)
    - Zig: [`Item.userDataSnbt`](../zig/item.md#Item.userDataSnbt)

### `container_refresh` {#container_refresh}

```c
bool (*container_refresh)(PierContainerRef ref);
```

Resend a player-owned container (which 0..3) to its owner. Returns false for block containers (which == 4) — a chest has no single owner to resend to; its viewers are refreshed by the engine's own container transaction path.

- Call: `api->container_refresh(ref)`
- Parameters:
    - ref : `PierContainerRef`
- Return type: `bool`
- Section of abi.h: Client-side container resync
- Position in the table: slot 254, counting from 0
- Callers in each binding:
    - Go: [`Container.Refresh`](../go/item.md#Container.Refresh), [`Raw.ContainerRefresh`](../go/raw.md#Raw.ContainerRefresh)
    - Zig: [`container.Container.refresh`](../zig/item.md#container.Container.refresh)

### `container_get_items` {#container_get_items}

```c
bool (*container_get_items)(PierContainerRef ref, void* ctx, PierSlotSink sink);
```

Every slot of a container in one call: the sink receives (slot, item SNBT) for each slot in order, empty slots included as an empty-item snapshot. One container resolution and one FFI crossing replace one of each per slot. Returns false if the container cannot be resolved. Server thread only.

- Call: `api->container_get_items(ref, ctx, sink)`
- Parameters:
    - ref : `PierContainerRef`
    - ctx : `void*`
    - sink : `PierSlotSink`
- Return type: `bool`
- Section of abi.h: Appended: bulk block reads and writes
- Position in the table: slot 291, counting from 0
- Callers in each binding:
    - Go: [`ContainerItems`](../go/item.md#ContainerItems), [`Container.Items`](../go/item.md#Container.Items)
    - Zig: [`container.Container.items`](../zig/item.md#container.Container.items)

### `item_mining_speed` {#item_mining_speed}

```c
bool (*item_mining_speed)(PierStr tool, PierStr stack, int32_t dim, int32_t x, int32_t y, int32_t z, float* speed);
```

Evaluates the tool definition against a concrete block and the supplied stack context on the server thread.

- Call: `api->item_mining_speed(tool, stack, dim, x, y, z, speed)`
- Parameters:
    - tool : `PierStr`
    - stack : `PierStr`
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - speed : `float*`
- Return type: `bool`
- Section of abi.h: Host information. Thread-safe.
- Position in the table: slot 364, counting from 0

## `PierItemNumProp` {#PierItemNumProp}

`item_get_num` keys (query a transient ItemStack rebuilt from SNBT).

| Name | Value | Description |
|---|---|---|
| <span id="PIER_IPROP_COUNT"></span>`PIER_IPROP_COUNT` | `0` | `ItemStackBase::mCount` |
| <span id="PIER_IPROP_MAX_STACK_SIZE"></span>`PIER_IPROP_MAX_STACK_SIZE` | `1` | `ItemStackBase::getMaxStackSize` |
| <span id="PIER_IPROP_AUX_VALUE"></span>`PIER_IPROP_AUX_VALUE` | `2` | `ItemStackBase::getAuxValue` |
| <span id="PIER_IPROP_ID"></span>`PIER_IPROP_ID` | `3` | `ItemStackBase::getId` |
| <span id="PIER_IPROP_DAMAGE"></span>`PIER_IPROP_DAMAGE` | `4` | `ItemStackBase::getDamageValue` |
| <span id="PIER_IPROP_IS_NULL"></span>`PIER_IPROP_IS_NULL` | `5` | `ItemStackBase::isNull` |
| <span id="PIER_IPROP_IS_BLOCK"></span>`PIER_IPROP_IS_BLOCK` | `6` | `ItemStackBase::isBlock` |
| <span id="PIER_IPROP_IS_ENCHANTED"></span>`PIER_IPROP_IS_ENCHANTED` | `7` | `ItemStackBase::isEnchanted` |
| <span id="PIER_IPROP_IS_ARMOR"></span>`PIER_IPROP_IS_ARMOR` | `8` | `ItemStackBase::isArmorItem` |
| <span id="PIER_IPROP_IS_DAMAGEABLE"></span>`PIER_IPROP_IS_DAMAGEABLE` | `9` | `ItemStackBase::isDamageableItem` |
| <span id="PIER_IPROP_IS_DAMAGED"></span>`PIER_IPROP_IS_DAMAGED` | `10` | `ItemStackBase::isDamaged` |
| <span id="PIER_IPROP_MAX_DAMAGE"></span>`PIER_IPROP_MAX_DAMAGE` | `11` | `ItemStackBase::getMaxDamage` |
| <span id="PIER_IPROP_IS_UNBREAKABLE"></span>`PIER_IPROP_IS_UNBREAKABLE` | `12` | `ItemStackBase::isUnbreakable` |
| <span id="PIER_IPROP_HAS_DURABILITY"></span>`PIER_IPROP_HAS_DURABILITY` | `13` | `ItemStackBase::hasDurability` |
| <span id="PIER_IPROP_IS_POTION"></span>`PIER_IPROP_IS_POTION` | `14` | `ItemStackBase::isPotionItem` |
| <span id="PIER_IPROP_IS_THROWABLE"></span>`PIER_IPROP_IS_THROWABLE` | `15` | `ItemStackBase::isThrowable` |
| <span id="PIER_IPROP_IS_FIRE_RESISTANT"></span>`PIER_IPROP_IS_FIRE_RESISTANT` | `16` | `ItemStackBase::isFireResistant` |
| <span id="PIER_IPROP_ATTACK_DAMAGE"></span>`PIER_IPROP_ATTACK_DAMAGE` | `17` | `ItemStackBase::getAttackDamage` |
| <span id="PIER_IPROP_REPAIR_COST"></span>`PIER_IPROP_REPAIR_COST` | `18` | `ItemStackBase::getBaseRepairCost` |
| <span id="PIER_IPROP_ENCHANT_VALUE"></span>`PIER_IPROP_ENCHANT_VALUE` | `19` | `ItemStackBase::getEnchantValue` |
| <span id="PIER_IPROP_IS_STACKABLE"></span>`PIER_IPROP_IS_STACKABLE` | `20` | `ItemStackBase::isStackable` |
| <span id="PIER_IPROP_IS_MUSIC_DISC"></span>`PIER_IPROP_IS_MUSIC_DISC` | `21` | `ItemStackBase::isMusicDiscItem` |
| <span id="PIER_IPROP_IS_OFFHAND"></span>`PIER_IPROP_IS_OFFHAND` | `22` | `ItemStackBase::isOffhandItem` |
| <span id="PIER_IPROP_USE_DURATION"></span>`PIER_IPROP_USE_DURATION` | `23` | `ItemStackBase::getMaxUseDuration` |
| <span id="PIER_IPROP_IS_GLINT"></span>`PIER_IPROP_IS_GLINT` | `24` | `ItemStackBase::isGlint` |
| <span id="PIER_IPROP_IS_BUNDLE"></span>`PIER_IPROP_IS_BUNDLE` | `25` | `ItemStackBase::isBundle` |
| <span id="PIER_IPROP_HAS_USER_DATA"></span>`PIER_IPROP_HAS_USER_DATA` | `26` | `ItemStackBase::hasUserData` |
| <span id="PIER_IPROP_HAS_CUSTOM_NAME"></span>`PIER_IPROP_HAS_CUSTOM_NAME` | `27` | `ItemStackBase::hasCustomHoverName` |
| <span id="PIER_IPROP_IS_FOOD"></span>`PIER_IPROP_IS_FOOD` | `28` | `Item::isFood` |
| <span id="PIER_IPROP_IS_DYEABLE"></span>`PIER_IPROP_IS_DYEABLE` | `29` | `Item::isDyeable` |
| <span id="PIER_IPROP_IS_HAND_EQUIPPED"></span>`PIER_IPROP_IS_HAND_EQUIPPED` | `30` | `Item::isHandEquipped` |
| <span id="PIER_IPROP_IS_LIQUID_CLIP"></span>`PIER_IPROP_IS_LIQUID_CLIP` | `31` | `Item::isLiquidClipItem` |
| <span id="PIER_IPROP_IS_STACKED_BY_DATA"></span>`PIER_IPROP_IS_STACKED_BY_DATA` | `32` | `Item::isStackedByData` |
| <span id="PIER_IPROP_COOLDOWN_DURATION"></span>`PIER_IPROP_COOLDOWN_DURATION` | `33` | `Item::getCooldownDuration`, in ticks |
| <span id="PIER_IPROP_IS_COMPONENT_BASED"></span>`PIER_IPROP_IS_COMPONENT_BASED` | `34` | `Item::isComponentBased` |
| <span id="PIER_IPROP_IS_HUMANOID_ARMOR"></span>`PIER_IPROP_IS_HUMANOID_ARMOR` | `35` | `Item::isHumanoidArmor` |
| <span id="PIER_IPROP_ARMOR_VALUE"></span>`PIER_IPROP_ARMOR_VALUE` | `36` | `Item::getArmorValue` |
| <span id="PIER_IPROP_CAN_BE_DEPLETED"></span>`PIER_IPROP_CAN_BE_DEPLETED` | `37` | `Item::canBeDepleted` |
| <span id="PIER_IPROP_IS_USEABLE"></span>`PIER_IPROP_IS_USEABLE` | `38` | `Item::isUseable` |
| <span id="PIER_IPROP_CAN_DESTROY_IN_CREATIVE"></span>`PIER_IPROP_CAN_DESTROY_IN_CREATIVE` | `39` | `Item::canDestroyInCreative` |
| <span id="PIER_IPROP_SHOWS_DURABILITY_IN_CREATIVE"></span>`PIER_IPROP_SHOWS_DURABILITY_IN_CREATIVE` | `40` | `Item::showsDurabilityInCreative` |

## `PierItemStrProp` {#PierItemStrProp}

`item_get_str` keys.

| Name | Value | Description |
|---|---|---|
| <span id="PIER_ISTR_TYPE_NAME"></span>`PIER_ISTR_TYPE_NAME` | `0` | `ItemStackBase::getTypeName` ("minecraft:apple") |
| <span id="PIER_ISTR_NAME"></span>`PIER_ISTR_NAME` | `1` | `ItemStackBase::getName` (display) |
| <span id="PIER_ISTR_CUSTOM_NAME"></span>`PIER_ISTR_CUSTOM_NAME` | `2` | `ItemStackBase::getCustomName` |
| <span id="PIER_ISTR_RAW_NAME_ID"></span>`PIER_ISTR_RAW_NAME_ID` | `3` | `ItemStackBase::getRawNameId` |
| <span id="PIER_ISTR_LORE"></span>`PIER_ISTR_LORE` | `4` | SNBT list \["l1","l2"\] `ItemStackBase::getCustomLore` |
| <span id="PIER_ISTR_CAN_DESTROY"></span>`PIER_ISTR_CAN_DESTROY` | `5` | SNBT list \["minecraft:stone",…\] |
| <span id="PIER_ISTR_CAN_PLACE_ON"></span>`PIER_ISTR_CAN_PLACE_ON` | `6` | SNBT list |
| <span id="PIER_ISTR_USER_DATA"></span>`PIER_ISTR_USER_DATA` | `7` | full NBT user data as SNBT |
| <span id="PIER_ISTR_HOVER_NAME"></span>`PIER_ISTR_HOVER_NAME` | `8` | `ItemStackBase::getHoverName` |
| <span id="PIER_ISTR_EFFECT_NAME"></span>`PIER_ISTR_EFFECT_NAME` | `9` | `ItemStackBase::getEffectName` |
| <span id="PIER_ISTR_COLOR"></span>`PIER_ISTR_COLOR` | `10` | SNBT {r,g,b} `ItemStackBase::getColor` |
