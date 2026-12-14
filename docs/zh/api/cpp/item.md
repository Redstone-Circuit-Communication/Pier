# 物品与容器

??? note "abi.h 里的分节说明"

    **§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）**

    **物品：附魔、匹配、NBT（专用函数）（`Item: enchants, matching, NBT (dedicated fns)`）**

    **让客户端重新同步容器（`Client-side container resync`）**

    `container_set_item`、`_clear`、`_add_item` 都经 `Container::setItem` 写入，它只修改服务器上的副本，不发送任何东西。客户端继续显示它最后收到的内容，所以批量重写（比如跨维度传送时换掉玩家的物品栏）看起来像什么都没发生，直到玩家点一下某个格子，强制重新同步。

    在一批写入之后调用一次这个槽位。要成批调用：它推送的是整个容器，在循环里每改一格调一次，只会发出大量数据包，没有任何好处。

    **追加：批量读写方块（`Appended: bulk block reads and writes`）**

    **宿主信息。线程安全。（`Host information. Thread-safe.`）**

    世界快照。服务器线程。成功的调用向 sink 写入一个 UTF-8 JSON 值。
    返回 false 表示世界或区块不可用，或参数无效。
    区块查询从不加载区块。快照与之后的世界变化无关。

## 槽位 {#slots}

### `item_get_num` {#item_get_num}

```c
bool (*item_get_num)(PierStr item_snbt, int32_t prop, double* out);
```

- 调用形式：`api->item_get_num(item_snbt, prop, out)`
- 参数：
    - item_snbt : `PierStr`
    - prop : `int32_t`
    - out : `double*`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 121 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Count`](../go/item.md#Item.Count)、[`Item.MaxStackSize`](../go/item.md#Item.MaxStackSize)、[`Item.AuxValue`](../go/item.md#Item.AuxValue)、[`Item.Id`](../go/item.md#Item.Id)、[`Item.Damage`](../go/item.md#Item.Damage)、[`Item.IsNull`](../go/item.md#Item.IsNull) 等，共 42 个
    - Zig：[`Item.count`](../zig/item.md#Item.count)、[`Item.maxStackSize`](../zig/item.md#Item.maxStackSize)、[`Item.auxValue`](../zig/item.md#Item.auxValue)、[`Item.id`](../zig/item.md#Item.id)、[`Item.damage`](../zig/item.md#Item.damage)、[`Item.isNull`](../zig/item.md#Item.isNull) 等，共 41 个

### `item_get_str` {#item_get_str}

```c
bool (*item_get_str)(PierStr item_snbt, int32_t prop, void* ctx, PierStrSink sink);
```

- 调用形式：`api->item_get_str(item_snbt, prop, ctx, sink)`
- 参数：
    - item_snbt : `PierStr`
    - prop : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 122 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.TypeName`](../go/item.md#Item.TypeName)、[`Item.Name`](../go/item.md#Item.Name)、[`Item.CustomName`](../go/item.md#Item.CustomName)、[`Item.RawNameId`](../go/item.md#Item.RawNameId)、[`Item.Lore`](../go/item.md#Item.Lore)、[`Item.CanDestroy`](../go/item.md#Item.CanDestroy) 等，共 12 个
    - Zig：[`Item.typeName`](../zig/item.md#Item.typeName)、[`Item.name`](../zig/item.md#Item.name)、[`Item.customName`](../zig/item.md#Item.customName)、[`Item.rawNameId`](../zig/item.md#Item.rawNameId)、[`Item.lore`](../zig/item.md#Item.lore)、[`Item.canDestroy`](../zig/item.md#Item.canDestroy) 等，共 11 个

### `item_set_custom_name` {#item_set_custom_name}

```c
bool (*item_set_custom_name)(PierStr item_snbt, PierStr name, void* ctx, PierStrSink out);
```

写出改成自定义名称 `name` 的 `item_snbt`。ItemStackBase::setCustomName。

- 调用形式：`api->item_set_custom_name(item_snbt, name, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - name : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 123 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemSetCustomName`](../go/raw.md#Raw.ItemSetCustomName)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_set_damage` {#item_set_damage}

```c
bool (*item_set_damage)(PierStr item_snbt, int32_t damage, void* ctx, PierStrSink out);
```

写出损耗值改为 `damage` 的 `item_snbt`。ItemStackBase::setDamageValue。

- 调用形式：`api->item_set_damage(item_snbt, damage, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - damage : `int32_t`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 124 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemSetDamage`](../go/raw.md#Raw.ItemSetDamage)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_set_count` {#item_set_count}

```c
bool (*item_set_count)(PierStr item_snbt, int32_t count, void* ctx, PierStrSink out);
```

写出堆叠数量改为 `count` 的 `item_snbt`。

- 调用形式：`api->item_set_count(item_snbt, count, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - count : `int32_t`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 125 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemSetCount`](../go/raw.md#Raw.ItemSetCount)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_set_lore` {#item_set_lore}

```c
bool (*item_set_lore)(PierStr item_snbt, PierStr lore_snbt, void* ctx, PierStrSink out);
```

写出说明文字改为 `lore_snbt` 的 `item_snbt`；`lore_snbt` 是由各行组成的 SNBT 列表，例如
 ["l1","l2"]。ItemStackBase::setCustomLore。

- 调用形式：`api->item_set_lore(item_snbt, lore_snbt, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - lore_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 126 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemSetLore`](../go/raw.md#Raw.ItemSetLore)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_set_unbreakable` {#item_set_unbreakable}

```c
bool (*item_set_unbreakable)(PierStr item_snbt, bool unbreakable, void* ctx, PierStrSink out);
```

写出设为不可破坏（或恢复可破坏）的 `item_snbt`。ItemStackBase::setUnbreakable。

- 调用形式：`api->item_set_unbreakable(item_snbt, unbreakable, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - unbreakable : `bool`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 127 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemSetUnbreakable`](../go/raw.md#Raw.ItemSetUnbreakable)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_hurt_and_break` {#item_hurt_and_break}

```c
bool (*item_hurt_and_break)(PierStr item_snbt, int32_t damage, void* ctx, PierStrSink out);
```

写出承受 `damage` 点磨损之后的 `item_snbt`。ItemStackBase::hurtAndBreak。

- 调用形式：`api->item_hurt_and_break(item_snbt, damage, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - damage : `int32_t`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 128 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemHurtAndBreak`](../go/raw.md#Raw.ItemHurtAndBreak)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_set_repair_cost` {#item_set_repair_cost}

```c
bool (*item_set_repair_cost)(PierStr item_snbt, int32_t cost, void* ctx, PierStrSink out);
```

写出铁砧修复花费改为 `cost` 的 `item_snbt`。ItemStackBase::setRepairCost。

- 调用形式：`api->item_set_repair_cost(item_snbt, cost, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - cost : `int32_t`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 129 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemSetRepairCost`](../go/raw.md#Raw.ItemSetRepairCost)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_add_enchant` {#item_add_enchant}

```c
bool (*item_add_enchant)(PierStr item_snbt, PierStr enchant, void* ctx, PierStrSink out);
```

写出加上附魔 `enchant`（写作 "name:level"）的 `item_snbt`。

- 调用形式：`api->item_add_enchant(item_snbt, enchant, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - enchant : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 130 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemAddEnchant`](../go/raw.md#Raw.ItemAddEnchant)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_remove_enchants` {#item_remove_enchants}

```c
bool (*item_remove_enchants)(PierStr item_snbt, void* ctx, PierStrSink out);
```

写出去掉所有附魔的 `item_snbt`。ItemStackBase::removeEnchants。

- 调用形式：`api->item_remove_enchants(item_snbt, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 131 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemRemoveEnchants`](../go/raw.md#Raw.ItemRemoveEnchants)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_clear_lore` {#item_clear_lore}

```c
bool (*item_clear_lore)(PierStr item_snbt, void* ctx, PierStrSink out);
```

写出去掉说明文字的 `item_snbt`。ItemStackBase::clearCustomLore。

- 调用形式：`api->item_clear_lore(item_snbt, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 132 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemClearLore`](../go/raw.md#Raw.ItemClearLore)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_reset_name` {#item_reset_name}

```c
bool (*item_reset_name)(PierStr item_snbt, void* ctx, PierStrSink out);
```

写出去掉自定义名称的 `item_snbt`。ItemStackBase::resetHoverName。

- 调用形式：`api->item_reset_name(item_snbt, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 133 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemResetName`](../go/raw.md#Raw.ItemResetName)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_set_can_destroy` {#item_set_can_destroy}

```c
bool (*item_set_can_destroy)(PierStr item_snbt, PierStr blocks_snbt, void* ctx, PierStrSink out);
```

写出只能破坏 `blocks_snbt` 中方块的 `item_snbt`；`blocks_snbt` 是方块名的 SNBT 列表。
 ItemStackBase::setCanDestroy。

- 调用形式：`api->item_set_can_destroy(item_snbt, blocks_snbt, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - blocks_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 134 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemSetCanDestroy`](../go/raw.md#Raw.ItemSetCanDestroy)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `item_set_can_place_on` {#item_set_can_place_on}

```c
bool (*item_set_can_place_on)(PierStr item_snbt, PierStr blocks_snbt, void* ctx, PierStrSink out);
```

写出只能放在 `blocks_snbt` 中方块上的 `item_snbt`；`blocks_snbt` 是方块名的 SNBT 列表。
 ItemStackBase::setCanPlaceOn。

- 调用形式：`api->item_set_can_place_on(item_snbt, blocks_snbt, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - blocks_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 135 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Transform`](../go/item.md#Item.Transform)、[`Raw.ItemSetCanPlaceOn`](../go/raw.md#Raw.ItemSetCanPlaceOn)
    - Zig：[`Item.transform`](../zig/item.md#Item.transform)、[`Item.withCustomName`](../zig/item.md#Item.withCustomName)、[`Item.withoutCustomName`](../zig/item.md#Item.withoutCustomName)、[`Item.withDamage`](../zig/item.md#Item.withDamage)、[`Item.withCount`](../zig/item.md#Item.withCount)、[`Item.withUnbreakable`](../zig/item.md#Item.withUnbreakable) 等，共 14 个

### `container_size` {#container_size}

```c
bool (*container_size)(PierContainerRef ref, int32_t* out);
```

- 调用形式：`api->container_size(ref, out)`
- 参数：
    - ref : `PierContainerRef`
    - out : `int32_t*`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 136 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Container.Size`](../go/item.md#Container.Size)、[`Raw.ContainerSize`](../go/raw.md#Raw.ContainerSize)
    - Zig：[`container.Container.size`](../zig/item.md#container.Container.size)

### `container_get_item` {#container_get_item}

```c
bool (*container_get_item)(PierContainerRef ref, int32_t slot, void* ctx, PierStrSink sink);
```

这一格的内容，以物品 SNBT 给出（空格子给出空气物品的 SNBT）。

- 调用形式：`api->container_get_item(ref, slot, ctx, sink)`
- 参数：
    - ref : `PierContainerRef`
    - slot : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 137 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Container.Item`](../go/item.md#Container.Item)、[`Raw.ContainerGetItem`](../go/raw.md#Raw.ContainerGetItem)
    - Zig：[`container.Container.item`](../zig/item.md#container.Container.item)

### `container_set_item` {#container_set_item}

```c
bool (*container_set_item)(PierContainerRef ref, int32_t slot, PierStr item_snbt);
```

- 调用形式：`api->container_set_item(ref, slot, item_snbt)`
- 参数：
    - ref : `PierContainerRef`
    - slot : `int32_t`
    - item_snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 138 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Container.SetItem`](../go/item.md#Container.SetItem)、[`Raw.ContainerSetItem`](../go/raw.md#Raw.ContainerSetItem)
    - Zig：[`container.Container.setItem`](../zig/item.md#container.Container.setItem)

### `container_add_item` {#container_add_item}

```c
bool (*container_add_item)(PierContainerRef ref, PierStr item_snbt);
```

- 调用形式：`api->container_add_item(ref, item_snbt)`
- 参数：
    - ref : `PierContainerRef`
    - item_snbt : `PierStr`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 139 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Container.AddItem`](../go/item.md#Container.AddItem)、[`Raw.ContainerAddItem`](../go/raw.md#Raw.ContainerAddItem)
    - Zig：[`container.Container.addItem`](../zig/item.md#container.Container.addItem)

### `container_remove_item` {#container_remove_item}

```c
bool (*container_remove_item)(PierContainerRef ref, int32_t slot, int32_t count);
```

- 调用形式：`api->container_remove_item(ref, slot, count)`
- 参数：
    - ref : `PierContainerRef`
    - slot : `int32_t`
    - count : `int32_t`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 140 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Container.RemoveItem`](../go/item.md#Container.RemoveItem)、[`Raw.ContainerRemoveItem`](../go/raw.md#Raw.ContainerRemoveItem)
    - Zig：[`container.Container.removeItem`](../zig/item.md#container.Container.removeItem)

### `container_clear` {#container_clear}

```c
bool (*container_clear)(PierContainerRef ref);
```

- 调用形式：`api->container_clear(ref)`
- 参数：
    - ref : `PierContainerRef`
- 返回值类型：`bool`
- 所在分节：§E 物品（SNBT 值对象）与容器（`§E items (SNBT value objects) & containers`）
- 表内序号：第 141 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Container.Clear`](../go/item.md#Container.Clear)、[`Raw.ContainerClear`](../go/raw.md#Raw.ContainerClear)
    - Zig：[`container.Container.clear`](../zig/item.md#container.Container.clear)

### `item_get_enchants` {#item_get_enchants}

```c
bool (*item_get_enchants)(PierStr item_snbt, void* ctx, PierStrSink sink);
```

SNBT `[{id, level},…]`

- 调用形式：`api->item_get_enchants(item_snbt, ctx, sink)`
- 参数：
    - item_snbt : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：物品：附魔、匹配、NBT（专用函数）（`Item: enchants, matching, NBT (dedicated fns)`）
- 表内序号：第 224 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Enchants`](../go/item.md#Item.Enchants)、[`Item.EnchantList`](../go/item.md#Item.EnchantList)、[`Raw.ItemGetEnchants`](../go/raw.md#Raw.ItemGetEnchants)
    - Zig：[`Item.enchants`](../zig/item.md#Item.enchants)

### `item_set_enchants` {#item_set_enchants}

```c
bool (*item_set_enchants)(PierStr item_snbt, PierStr enchants_snbt, void* ctx, PierStrSink out);
```

替换物品快照上的全部附魔。输入为 `[{id,level},…]`，可使用名称或数字 ID。每种附魔只能出现一次，等级须为原版支持的正整数。传入空列表会清空附魔，失败时不产生输出。

- 调用形式：`api->item_set_enchants(item_snbt, enchants_snbt, ctx, out)`
- 参数：
    - item_snbt : `PierStr`
    - enchants_snbt : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：物品：附魔、匹配、NBT（专用函数）（`Item: enchants, matching, NBT (dedicated fns)`）
- 表内序号：第 225 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.WithEnchants`](../go/item.md#Item.WithEnchants)、[`Raw.ItemSetEnchants`](../go/raw.md#Raw.ItemSetEnchants)
    - Zig：[`Item.withEnchants`](../zig/item.md#Item.withEnchants)

### `item_matches` {#item_matches}

```c
bool (*item_matches)(PierStr a, PierStr b);
```

调用 Bedrock 的 `matchesItem` 比较两份物品快照，忽略堆叠数量。快照不可读或两者不匹配时返回 false。仅可在服务端线程调用。

- 调用形式：`api->item_matches(a, b)`
- 参数：
    - a : `PierStr`
    - b : `PierStr`
- 返回值类型：`bool`
- 所在分节：物品：附魔、匹配、NBT（专用函数）（`Item: enchants, matching, NBT (dedicated fns)`）
- 表内序号：第 226 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.Matches`](../go/item.md#Item.Matches)、[`Raw.ItemMatches`](../go/raw.md#Raw.ItemMatches)
    - Zig：[`Item.matches`](../zig/item.md#Item.matches)

### `item_get_user_data` {#item_get_user_data}

```c
bool (*item_get_user_data)(PierStr item_snbt, void* ctx, PierStrSink sink);
```

- 调用形式：`api->item_get_user_data(item_snbt, ctx, sink)`
- 参数：
    - item_snbt : `PierStr`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：物品：附魔、匹配、NBT（专用函数）（`Item: enchants, matching, NBT (dedicated fns)`）
- 表内序号：第 227 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Item.UserDataSNBT`](../go/item.md#Item.UserDataSNBT)、[`Raw.ItemGetUserData`](../go/raw.md#Raw.ItemGetUserData)
    - Zig：[`Item.userDataSnbt`](../zig/item.md#Item.userDataSnbt)

### `container_refresh` {#container_refresh}

```c
bool (*container_refresh)(PierContainerRef ref);
```

把玩家自己的容器（`which` 为 0 到 3）重新发给它的主人。方块容器（`which == 4`）返回 false：箱子没有唯一的主人可以重发，正在看它的玩家由引擎自己的容器事务流程刷新。

- 调用形式：`api->container_refresh(ref)`
- 参数：
    - ref : `PierContainerRef`
- 返回值类型：`bool`
- 所在分节：让客户端重新同步容器（`Client-side container resync`）
- 表内序号：第 254 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Container.Refresh`](../go/item.md#Container.Refresh)、[`Raw.ContainerRefresh`](../go/raw.md#Raw.ContainerRefresh)
    - Zig：[`container.Container.refresh`](../zig/item.md#container.Container.refresh)

### `container_get_items` {#container_get_items}

```c
bool (*container_get_items)(PierContainerRef ref, void* ctx, PierSlotSink sink);
```

一次调用读出容器的每一格：输出回调按顺序对每一格收到 (槽位, 物品 SNBT)，空格子也在内，给的是空物品的快照。解析一次容器、跨一次 FFI，代替原来每一格各一次。容器解析不出来时返回 false。只能在服务器线程调用。

- 调用形式：`api->container_get_items(ref, ctx, sink)`
- 参数：
    - ref : `PierContainerRef`
    - ctx : `void*`
    - sink : `PierSlotSink`
- 返回值类型：`bool`
- 所在分节：追加：批量读写方块（`Appended: bulk block reads and writes`）
- 表内序号：第 291 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`ContainerItems`](../go/item.md#ContainerItems)、[`Container.Items`](../go/item.md#Container.Items)
    - Zig：[`container.Container.items`](../zig/item.md#container.Container.items)

### `item_mining_speed` {#item_mining_speed}

```c
bool (*item_mining_speed)(PierStr tool, PierStr stack, int32_t dim, int32_t x, int32_t y, int32_t z, float* speed);
```

在服务器线程使用给定的物品堆上下文，计算工具定义针对目标方块的挖掘速度。

- 调用形式：`api->item_mining_speed(tool, stack, dim, x, y, z, speed)`
- 参数：
    - tool : `PierStr`
    - stack : `PierStr`
    - dim : `int32_t`
    - x : `int32_t`
    - y : `int32_t`
    - z : `int32_t`
    - speed : `float*`
- 返回值类型：`bool`
- 所在分节：宿主信息。线程安全。（`Host information. Thread-safe.`）
- 表内序号：第 364 个槽位（从 0 数起）

## `PierItemNumProp` {#PierItemNumProp}

`item_get_num` 的键（查询的是从 SNBT 临时重建的 `ItemStack`）。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_IPROP_COUNT"></span>`PIER_IPROP_COUNT` | `0` | 取自 `ItemStackBase::mCount` |
| <span id="PIER_IPROP_MAX_STACK_SIZE"></span>`PIER_IPROP_MAX_STACK_SIZE` | `1` | 取自 `ItemStackBase::getMaxStackSize` |
| <span id="PIER_IPROP_AUX_VALUE"></span>`PIER_IPROP_AUX_VALUE` | `2` | 取自 `ItemStackBase::getAuxValue` |
| <span id="PIER_IPROP_ID"></span>`PIER_IPROP_ID` | `3` | 取自 `ItemStackBase::getId` |
| <span id="PIER_IPROP_DAMAGE"></span>`PIER_IPROP_DAMAGE` | `4` | 取自 `ItemStackBase::getDamageValue` |
| <span id="PIER_IPROP_IS_NULL"></span>`PIER_IPROP_IS_NULL` | `5` | 取自 `ItemStackBase::isNull` |
| <span id="PIER_IPROP_IS_BLOCK"></span>`PIER_IPROP_IS_BLOCK` | `6` | 取自 `ItemStackBase::isBlock` |
| <span id="PIER_IPROP_IS_ENCHANTED"></span>`PIER_IPROP_IS_ENCHANTED` | `7` | 取自 `ItemStackBase::isEnchanted` |
| <span id="PIER_IPROP_IS_ARMOR"></span>`PIER_IPROP_IS_ARMOR` | `8` | 取自 `ItemStackBase::isArmorItem` |
| <span id="PIER_IPROP_IS_DAMAGEABLE"></span>`PIER_IPROP_IS_DAMAGEABLE` | `9` | 取自 `ItemStackBase::isDamageableItem` |
| <span id="PIER_IPROP_IS_DAMAGED"></span>`PIER_IPROP_IS_DAMAGED` | `10` | 取自 `ItemStackBase::isDamaged` |
| <span id="PIER_IPROP_MAX_DAMAGE"></span>`PIER_IPROP_MAX_DAMAGE` | `11` | 取自 `ItemStackBase::getMaxDamage` |
| <span id="PIER_IPROP_IS_UNBREAKABLE"></span>`PIER_IPROP_IS_UNBREAKABLE` | `12` | 取自 `ItemStackBase::isUnbreakable` |
| <span id="PIER_IPROP_HAS_DURABILITY"></span>`PIER_IPROP_HAS_DURABILITY` | `13` | 取自 `ItemStackBase::hasDurability` |
| <span id="PIER_IPROP_IS_POTION"></span>`PIER_IPROP_IS_POTION` | `14` | 取自 `ItemStackBase::isPotionItem` |
| <span id="PIER_IPROP_IS_THROWABLE"></span>`PIER_IPROP_IS_THROWABLE` | `15` | 取自 `ItemStackBase::isThrowable` |
| <span id="PIER_IPROP_IS_FIRE_RESISTANT"></span>`PIER_IPROP_IS_FIRE_RESISTANT` | `16` | 取自 `ItemStackBase::isFireResistant` |
| <span id="PIER_IPROP_ATTACK_DAMAGE"></span>`PIER_IPROP_ATTACK_DAMAGE` | `17` | 取自 `ItemStackBase::getAttackDamage` |
| <span id="PIER_IPROP_REPAIR_COST"></span>`PIER_IPROP_REPAIR_COST` | `18` | 取自 `ItemStackBase::getBaseRepairCost` |
| <span id="PIER_IPROP_ENCHANT_VALUE"></span>`PIER_IPROP_ENCHANT_VALUE` | `19` | 取自 `ItemStackBase::getEnchantValue` |
| <span id="PIER_IPROP_IS_STACKABLE"></span>`PIER_IPROP_IS_STACKABLE` | `20` | 取自 `ItemStackBase::isStackable` |
| <span id="PIER_IPROP_IS_MUSIC_DISC"></span>`PIER_IPROP_IS_MUSIC_DISC` | `21` | 取自 `ItemStackBase::isMusicDiscItem` |
| <span id="PIER_IPROP_IS_OFFHAND"></span>`PIER_IPROP_IS_OFFHAND` | `22` | 取自 `ItemStackBase::isOffhandItem` |
| <span id="PIER_IPROP_USE_DURATION"></span>`PIER_IPROP_USE_DURATION` | `23` | 取自 `ItemStackBase::getMaxUseDuration` |
| <span id="PIER_IPROP_IS_GLINT"></span>`PIER_IPROP_IS_GLINT` | `24` | 取自 `ItemStackBase::isGlint` |
| <span id="PIER_IPROP_IS_BUNDLE"></span>`PIER_IPROP_IS_BUNDLE` | `25` | 取自 `ItemStackBase::isBundle` |
| <span id="PIER_IPROP_HAS_USER_DATA"></span>`PIER_IPROP_HAS_USER_DATA` | `26` | 取自 `ItemStackBase::hasUserData` |
| <span id="PIER_IPROP_HAS_CUSTOM_NAME"></span>`PIER_IPROP_HAS_CUSTOM_NAME` | `27` | 取自 `ItemStackBase::hasCustomHoverName` |
| <span id="PIER_IPROP_IS_FOOD"></span>`PIER_IPROP_IS_FOOD` | `28` | `Item::isFood` |
| <span id="PIER_IPROP_IS_DYEABLE"></span>`PIER_IPROP_IS_DYEABLE` | `29` | `Item::isDyeable` |
| <span id="PIER_IPROP_IS_HAND_EQUIPPED"></span>`PIER_IPROP_IS_HAND_EQUIPPED` | `30` | `Item::isHandEquipped` |
| <span id="PIER_IPROP_IS_LIQUID_CLIP"></span>`PIER_IPROP_IS_LIQUID_CLIP` | `31` | `Item::isLiquidClipItem` |
| <span id="PIER_IPROP_IS_STACKED_BY_DATA"></span>`PIER_IPROP_IS_STACKED_BY_DATA` | `32` | `Item::isStackedByData` |
| <span id="PIER_IPROP_COOLDOWN_DURATION"></span>`PIER_IPROP_COOLDOWN_DURATION` | `33` | `Item::getCooldownDuration`，单位为刻 |
| <span id="PIER_IPROP_IS_COMPONENT_BASED"></span>`PIER_IPROP_IS_COMPONENT_BASED` | `34` | `Item::isComponentBased` |
| <span id="PIER_IPROP_IS_HUMANOID_ARMOR"></span>`PIER_IPROP_IS_HUMANOID_ARMOR` | `35` | `Item::isHumanoidArmor` |
| <span id="PIER_IPROP_ARMOR_VALUE"></span>`PIER_IPROP_ARMOR_VALUE` | `36` | `Item::getArmorValue` |
| <span id="PIER_IPROP_CAN_BE_DEPLETED"></span>`PIER_IPROP_CAN_BE_DEPLETED` | `37` | `Item::canBeDepleted` |
| <span id="PIER_IPROP_IS_USEABLE"></span>`PIER_IPROP_IS_USEABLE` | `38` | `Item::isUseable` |
| <span id="PIER_IPROP_CAN_DESTROY_IN_CREATIVE"></span>`PIER_IPROP_CAN_DESTROY_IN_CREATIVE` | `39` | `Item::canDestroyInCreative` |
| <span id="PIER_IPROP_SHOWS_DURABILITY_IN_CREATIVE"></span>`PIER_IPROP_SHOWS_DURABILITY_IN_CREATIVE` | `40` | `Item::showsDurabilityInCreative` |

## `PierItemStrProp` {#PierItemStrProp}

`item_get_str` 的键。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_ISTR_TYPE_NAME"></span>`PIER_ISTR_TYPE_NAME` | `0` | 取自 `ItemStackBase::getTypeName`（形如 `"minecraft:apple"`） |
| <span id="PIER_ISTR_NAME"></span>`PIER_ISTR_NAME` | `1` | 取自 `ItemStackBase::getName`（显示名） |
| <span id="PIER_ISTR_CUSTOM_NAME"></span>`PIER_ISTR_CUSTOM_NAME` | `2` | 取自 `ItemStackBase::getCustomName` |
| <span id="PIER_ISTR_RAW_NAME_ID"></span>`PIER_ISTR_RAW_NAME_ID` | `3` | 取自 `ItemStackBase::getRawNameId` |
| <span id="PIER_ISTR_LORE"></span>`PIER_ISTR_LORE` | `4` | SNBT 列表 `["l1","l2"]`，取自 `ItemStackBase::getCustomLore` |
| <span id="PIER_ISTR_CAN_DESTROY"></span>`PIER_ISTR_CAN_DESTROY` | `5` | SNBT 列表 `["minecraft:stone",…]` |
| <span id="PIER_ISTR_CAN_PLACE_ON"></span>`PIER_ISTR_CAN_PLACE_ON` | `6` | SNBT 列表 |
| <span id="PIER_ISTR_USER_DATA"></span>`PIER_ISTR_USER_DATA` | `7` | 完整的 NBT 用户数据，以 SNBT 表示 |
| <span id="PIER_ISTR_HOVER_NAME"></span>`PIER_ISTR_HOVER_NAME` | `8` | 取自 `ItemStackBase::getHoverName` |
| <span id="PIER_ISTR_EFFECT_NAME"></span>`PIER_ISTR_EFFECT_NAME` | `9` | 取自 `ItemStackBase::getEffectName` |
| <span id="PIER_ISTR_COLOR"></span>`PIER_ISTR_COLOR` | `10` | SNBT `{r,g,b}`，取自 `ItemStackBase::getColor` |
