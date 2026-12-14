# 注册表

??? note "abi.h 里的分节说明"

    **注册表（`Registries`）**

## 槽位 {#slots}

### `registry_list` {#registry_list}

```c
bool (*registry_list)(int32_t kind, void* ctx, PierStrSink sink);
```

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

- 调用形式：`api->registry_list(kind, ctx, sink)`
- 参数：
    - kind : `int32_t`
    - ctx : `void*`
    - sink : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：注册表（`Registries`）
- 表内序号：第 297 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`RegistryList`](../go/registry.md#RegistryList)、[`Raw.RegistryList`](../go/raw.md#Raw.RegistryList)
    - Zig：[`registry.blocks`](../zig/registry.md#registry.blocks)、[`registry.items`](../zig/registry.md#registry.items)、[`registry.entities`](../zig/registry.md#registry.entities)、[`registry.commands`](../zig/registry.md#registry.commands)

## `PIER_REGISTRY_*` {#PIER_REGISTRY_BLOCKS-group}

`registry_list` 的种类：列出引擎的哪一个注册表。

| 名称 | 值 | 说明 |
|---|---|---|
| <span id="PIER_REGISTRY_BLOCKS"></span>`PIER_REGISTRY_BLOCKS` | `0` | 所有方块类型 |
| <span id="PIER_REGISTRY_ITEMS"></span>`PIER_REGISTRY_ITEMS` | `1` | 所有物品 |
| <span id="PIER_REGISTRY_ENTITIES"></span>`PIER_REGISTRY_ENTITIES` | `2` | 关卡知道的所有实体 |
| <span id="PIER_REGISTRY_COMMANDS"></span>`PIER_REGISTRY_COMMANDS` | `3` | 引擎注册表里的所有命令 |
