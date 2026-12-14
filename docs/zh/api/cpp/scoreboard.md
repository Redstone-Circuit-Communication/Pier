# 计分板

??? note "abi.h 里的分节说明"

    **§F 计分板（`§F scoreboard`）**

## 槽位 {#slots}

### `scoreboard_add_objective` {#scoreboard_add_objective}

```c
bool (*scoreboard_add_objective)(PierStr objective, PierStr display);
```

新增一个 dummy 类型的计分项 `objective`，显示名为 `display`。Scoreboard::addObjective。

- 调用形式：`api->scoreboard_add_objective(objective, display)`
- 参数：
    - objective : `PierStr`
    - display : `PierStr`
- 返回值类型：`bool`
- 所在分节：§F 计分板（`§F scoreboard`）
- 表内序号：第 142 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Scoreboard`](../go/scoreboard.md#Scoreboard)、[`Raw.ScoreboardAddObjective`](../go/raw.md#Raw.ScoreboardAddObjective)
    - Zig：[`scoreboard.addObjective`](../zig/scoreboard.md#scoreboard.addObjective)

### `scoreboard_remove_objective` {#scoreboard_remove_objective}

```c
bool (*scoreboard_remove_objective)(PierStr objective);
```

移除计分项 `objective`。Scoreboard::removeObjective。

- 调用形式：`api->scoreboard_remove_objective(objective)`
- 参数：
    - objective : `PierStr`
- 返回值类型：`bool`
- 所在分节：§F 计分板（`§F scoreboard`）
- 表内序号：第 143 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Scoreboard`](../go/scoreboard.md#Scoreboard)、[`Raw.ScoreboardRemoveObjective`](../go/raw.md#Raw.ScoreboardRemoveObjective)
    - Zig：[`scoreboard.removeObjective`](../zig/scoreboard.md#scoreboard.removeObjective)

### `scoreboard_list_objectives` {#scoreboard_list_objectives}

```c
bool (*scoreboard_list_objectives)(void* ctx, PierStrSink out);
```

把所有计分项写成 SNBT `[{name,display},…]`。Scoreboard::getObjectives。

- 调用形式：`api->scoreboard_list_objectives(ctx, out)`
- 参数：
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§F 计分板（`§F scoreboard`）
- 表内序号：第 144 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Scoreboard`](../go/scoreboard.md#Scoreboard)、[`Raw.ScoreboardListObjectives`](../go/raw.md#Raw.ScoreboardListObjectives)
    - Zig：[`scoreboard.objectives`](../zig/scoreboard.md#scoreboard.objectives)

### `scoreboard_get_score` {#scoreboard_get_score}

```c
bool (*scoreboard_get_score)(PierStr objective, PierStr name, void* ctx, PierStrSink out);
```

写入 `name`（玩家名或虚拟玩家名）在 `objective` 中的分数。Objective::getPlayerScore。

- 调用形式：`api->scoreboard_get_score(objective, name, ctx, out)`
- 参数：
    - objective : `PierStr`
    - name : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§F 计分板（`§F scoreboard`）
- 表内序号：第 145 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Scoreboard`](../go/scoreboard.md#Scoreboard)、[`Raw.ScoreboardGetScore`](../go/raw.md#Raw.ScoreboardGetScore)
    - Zig：[`scoreboard.score`](../zig/scoreboard.md#scoreboard.score)

### `scoreboard_set_score` {#scoreboard_set_score}

```c
bool (*scoreboard_set_score)(PierStr objective, PierStr name, int64_t value, void* ctx, PierStrSink out);
```

把 `name` 在 `objective` 中的分数设为 `value`，并写入新分数。

- 调用形式：`api->scoreboard_set_score(objective, name, value, ctx, out)`
- 参数：
    - objective : `PierStr`
    - name : `PierStr`
    - value : `int64_t`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§F 计分板（`§F scoreboard`）
- 表内序号：第 146 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Scoreboard`](../go/scoreboard.md#Scoreboard)、[`Raw.ScoreboardSetScore`](../go/raw.md#Raw.ScoreboardSetScore)
    - Zig：[`scoreboard.setScore`](../zig/scoreboard.md#scoreboard.setScore)

### `scoreboard_add_score` {#scoreboard_add_score}

```c
bool (*scoreboard_add_score)(PierStr objective, PierStr name, int64_t value, void* ctx, PierStrSink out);
```

给 `name` 在 `objective` 中的分数加上 `value`，并写入新分数。

- 调用形式：`api->scoreboard_add_score(objective, name, value, ctx, out)`
- 参数：
    - objective : `PierStr`
    - name : `PierStr`
    - value : `int64_t`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§F 计分板（`§F scoreboard`）
- 表内序号：第 147 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Scoreboard`](../go/scoreboard.md#Scoreboard)、[`Raw.ScoreboardAddScore`](../go/raw.md#Raw.ScoreboardAddScore)
    - Zig：[`scoreboard.addScore`](../zig/scoreboard.md#scoreboard.addScore)

### `scoreboard_reduce_score` {#scoreboard_reduce_score}

```c
bool (*scoreboard_reduce_score)(PierStr objective, PierStr name, int64_t value, void* ctx, PierStrSink out);
```

从 `name` 在 `objective` 中的分数里减去 `value`，并写入新分数。

- 调用形式：`api->scoreboard_reduce_score(objective, name, value, ctx, out)`
- 参数：
    - objective : `PierStr`
    - name : `PierStr`
    - value : `int64_t`
    - ctx : `void*`
    - out : `PierStrSink`
- 返回值类型：`bool`
- 所在分节：§F 计分板（`§F scoreboard`）
- 表内序号：第 148 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Scoreboard`](../go/scoreboard.md#Scoreboard)、[`Raw.ScoreboardReduceScore`](../go/raw.md#Raw.ScoreboardReduceScore)
    - Zig：[`scoreboard.reduceScore`](../zig/scoreboard.md#scoreboard.reduceScore)

### `scoreboard_reset_score` {#scoreboard_reset_score}

```c
bool (*scoreboard_reset_score)(PierStr objective, PierStr name);
```

从 `objective` 中删除 `name` 的分数。Scoreboard::resetPlayerScore。

- 调用形式：`api->scoreboard_reset_score(objective, name)`
- 参数：
    - objective : `PierStr`
    - name : `PierStr`
- 返回值类型：`bool`
- 所在分节：§F 计分板（`§F scoreboard`）
- 表内序号：第 149 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Scoreboard`](../go/scoreboard.md#Scoreboard)、[`Raw.ScoreboardResetScore`](../go/raw.md#Raw.ScoreboardResetScore)
    - Zig：[`scoreboard.resetScore`](../zig/scoreboard.md#scoreboard.resetScore)

### `scoreboard_set_display` {#scoreboard_set_display}

```c
bool (*scoreboard_set_display)(PierStr slot, PierStr objective);
```

在显示位置 `slot`（"sidebar"、"list" 或 "belowname"）显示 `objective`。

- 调用形式：`api->scoreboard_set_display(slot, objective)`
- 参数：
    - slot : `PierStr`
    - objective : `PierStr`
- 返回值类型：`bool`
- 所在分节：§F 计分板（`§F scoreboard`）
- 表内序号：第 150 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Scoreboard`](../go/scoreboard.md#Scoreboard)、[`Raw.ScoreboardSetDisplay`](../go/raw.md#Raw.ScoreboardSetDisplay)
    - Zig：[`scoreboard.setDisplay`](../zig/scoreboard.md#scoreboard.setDisplay)

### `scoreboard_clear_display` {#scoreboard_clear_display}

```c
bool (*scoreboard_clear_display)(PierStr slot);
```

清空显示位置 `slot`。

- 调用形式：`api->scoreboard_clear_display(slot)`
- 参数：
    - slot : `PierStr`
- 返回值类型：`bool`
- 所在分节：§F 计分板（`§F scoreboard`）
- 表内序号：第 151 个槽位（从 0 数起）
- 各绑定里的调用方：
    - Go：[`Scoreboard`](../go/scoreboard.md#Scoreboard)、[`Raw.ScoreboardClearDisplay`](../go/raw.md#Raw.ScoreboardClearDisplay)
    - Zig：[`scoreboard.clearDisplay`](../zig/scoreboard.md#scoreboard.clearDisplay)
