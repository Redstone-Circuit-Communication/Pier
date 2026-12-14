# Scoreboard

??? note "Section notes in abi.h"

    **§F scoreboard**

## Slots {#slots}

### `scoreboard_add_objective` {#scoreboard_add_objective}

```c
bool (*scoreboard_add_objective)(PierStr objective, PierStr display);
```

Adds a dummy objective `objective` shown as `display`. `Scoreboard::addObjective`.

- Call: `api->scoreboard_add_objective(objective, display)`
- Parameters:
    - objective : `PierStr`
    - display : `PierStr`
- Return type: `bool`
- Section of abi.h: §F scoreboard
- Position in the table: slot 142, counting from 0
- Callers in each binding:
    - Go: [`Scoreboard`](../go/scoreboard.md#Scoreboard), [`Raw.ScoreboardAddObjective`](../go/raw.md#Raw.ScoreboardAddObjective)
    - Zig: [`scoreboard.addObjective`](../zig/scoreboard.md#scoreboard.addObjective)

### `scoreboard_remove_objective` {#scoreboard_remove_objective}

```c
bool (*scoreboard_remove_objective)(PierStr objective);
```

Removes objective `objective`. `Scoreboard::removeObjective`.

- Call: `api->scoreboard_remove_objective(objective)`
- Parameters:
    - objective : `PierStr`
- Return type: `bool`
- Section of abi.h: §F scoreboard
- Position in the table: slot 143, counting from 0
- Callers in each binding:
    - Go: [`Scoreboard`](../go/scoreboard.md#Scoreboard), [`Raw.ScoreboardRemoveObjective`](../go/raw.md#Raw.ScoreboardRemoveObjective)
    - Zig: [`scoreboard.removeObjective`](../zig/scoreboard.md#scoreboard.removeObjective)

### `scoreboard_list_objectives` {#scoreboard_list_objectives}

```c
bool (*scoreboard_list_objectives)(void* ctx, PierStrSink out);
```

Writes the objectives as SNBT `[{name,display},…]`. `Scoreboard::getObjectives`.

- Call: `api->scoreboard_list_objectives(ctx, out)`
- Parameters:
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §F scoreboard
- Position in the table: slot 144, counting from 0
- Callers in each binding:
    - Go: [`Scoreboard`](../go/scoreboard.md#Scoreboard), [`Raw.ScoreboardListObjectives`](../go/raw.md#Raw.ScoreboardListObjectives)
    - Zig: [`scoreboard.objectives`](../zig/scoreboard.md#scoreboard.objectives)

### `scoreboard_get_score` {#scoreboard_get_score}

```c
bool (*scoreboard_get_score)(PierStr objective, PierStr name, void* ctx, PierStrSink out);
```

Writes the score of `name`, a player or fake player name, in `objective`. `Objective::getPlayerScore`.

- Call: `api->scoreboard_get_score(objective, name, ctx, out)`
- Parameters:
    - objective : `PierStr`
    - name : `PierStr`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §F scoreboard
- Position in the table: slot 145, counting from 0
- Callers in each binding:
    - Go: [`Scoreboard`](../go/scoreboard.md#Scoreboard), [`Raw.ScoreboardGetScore`](../go/raw.md#Raw.ScoreboardGetScore)
    - Zig: [`scoreboard.score`](../zig/scoreboard.md#scoreboard.score)

### `scoreboard_set_score` {#scoreboard_set_score}

```c
bool (*scoreboard_set_score)(PierStr objective, PierStr name, int64_t value, void* ctx, PierStrSink out);
```

Sets the score of `name` in `objective` to `value` and writes the new score.

- Call: `api->scoreboard_set_score(objective, name, value, ctx, out)`
- Parameters:
    - objective : `PierStr`
    - name : `PierStr`
    - value : `int64_t`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §F scoreboard
- Position in the table: slot 146, counting from 0
- Callers in each binding:
    - Go: [`Scoreboard`](../go/scoreboard.md#Scoreboard), [`Raw.ScoreboardSetScore`](../go/raw.md#Raw.ScoreboardSetScore)
    - Zig: [`scoreboard.setScore`](../zig/scoreboard.md#scoreboard.setScore)

### `scoreboard_add_score` {#scoreboard_add_score}

```c
bool (*scoreboard_add_score)(PierStr objective, PierStr name, int64_t value, void* ctx, PierStrSink out);
```

Adds `value` to the score of `name` in `objective` and writes the new score.

- Call: `api->scoreboard_add_score(objective, name, value, ctx, out)`
- Parameters:
    - objective : `PierStr`
    - name : `PierStr`
    - value : `int64_t`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §F scoreboard
- Position in the table: slot 147, counting from 0
- Callers in each binding:
    - Go: [`Scoreboard`](../go/scoreboard.md#Scoreboard), [`Raw.ScoreboardAddScore`](../go/raw.md#Raw.ScoreboardAddScore)
    - Zig: [`scoreboard.addScore`](../zig/scoreboard.md#scoreboard.addScore)

### `scoreboard_reduce_score` {#scoreboard_reduce_score}

```c
bool (*scoreboard_reduce_score)(PierStr objective, PierStr name, int64_t value, void* ctx, PierStrSink out);
```

Takes `value` from the score of `name` in `objective` and writes the new score.

- Call: `api->scoreboard_reduce_score(objective, name, value, ctx, out)`
- Parameters:
    - objective : `PierStr`
    - name : `PierStr`
    - value : `int64_t`
    - ctx : `void*`
    - out : `PierStrSink`
- Return type: `bool`
- Section of abi.h: §F scoreboard
- Position in the table: slot 148, counting from 0
- Callers in each binding:
    - Go: [`Scoreboard`](../go/scoreboard.md#Scoreboard), [`Raw.ScoreboardReduceScore`](../go/raw.md#Raw.ScoreboardReduceScore)
    - Zig: [`scoreboard.reduceScore`](../zig/scoreboard.md#scoreboard.reduceScore)

### `scoreboard_reset_score` {#scoreboard_reset_score}

```c
bool (*scoreboard_reset_score)(PierStr objective, PierStr name);
```

Removes the score of `name` from `objective`. `Scoreboard::resetPlayerScore`.

- Call: `api->scoreboard_reset_score(objective, name)`
- Parameters:
    - objective : `PierStr`
    - name : `PierStr`
- Return type: `bool`
- Section of abi.h: §F scoreboard
- Position in the table: slot 149, counting from 0
- Callers in each binding:
    - Go: [`Scoreboard`](../go/scoreboard.md#Scoreboard), [`Raw.ScoreboardResetScore`](../go/raw.md#Raw.ScoreboardResetScore)
    - Zig: [`scoreboard.resetScore`](../zig/scoreboard.md#scoreboard.resetScore)

### `scoreboard_set_display` {#scoreboard_set_display}

```c
bool (*scoreboard_set_display)(PierStr slot, PierStr objective);
```

Shows `objective` in display slot `slot`: "sidebar", "list" or "belowname".

- Call: `api->scoreboard_set_display(slot, objective)`
- Parameters:
    - slot : `PierStr`
    - objective : `PierStr`
- Return type: `bool`
- Section of abi.h: §F scoreboard
- Position in the table: slot 150, counting from 0
- Callers in each binding:
    - Go: [`Scoreboard`](../go/scoreboard.md#Scoreboard), [`Raw.ScoreboardSetDisplay`](../go/raw.md#Raw.ScoreboardSetDisplay)
    - Zig: [`scoreboard.setDisplay`](../zig/scoreboard.md#scoreboard.setDisplay)

### `scoreboard_clear_display` {#scoreboard_clear_display}

```c
bool (*scoreboard_clear_display)(PierStr slot);
```

Clears display slot `slot`.

- Call: `api->scoreboard_clear_display(slot)`
- Parameters:
    - slot : `PierStr`
- Return type: `bool`
- Section of abi.h: §F scoreboard
- Position in the table: slot 151, counting from 0
- Callers in each binding:
    - Go: [`Scoreboard`](../go/scoreboard.md#Scoreboard), [`Raw.ScoreboardClearDisplay`](../go/raw.md#Raw.ScoreboardClearDisplay)
    - Zig: [`scoreboard.clearDisplay`](../zig/scoreboard.md#scoreboard.clearDisplay)
