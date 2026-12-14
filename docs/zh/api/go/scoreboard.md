# Go：计分板

## 函数 {#functions}

### `Scoreboard` {#Scoreboard}

```go
func Scoreboard(op int32, a, b string, n int64) (string, error)
```

沿用原有的操作编号，执行计分板操作并返回结果。

- 参数：
    - op : `int32`
    - a : `string`
    - b : `string`
    - n : `int64`
- 返回值类型：`(string, error)`
- 对应槽位：[`scoreboard_add_objective`](../cpp/scoreboard.md#scoreboard_add_objective)、[`scoreboard_remove_objective`](../cpp/scoreboard.md#scoreboard_remove_objective)、[`scoreboard_list_objectives`](../cpp/scoreboard.md#scoreboard_list_objectives)、[`scoreboard_get_score`](../cpp/scoreboard.md#scoreboard_get_score)、[`scoreboard_set_score`](../cpp/scoreboard.md#scoreboard_set_score)、[`scoreboard_add_score`](../cpp/scoreboard.md#scoreboard_add_score)、[`scoreboard_reduce_score`](../cpp/scoreboard.md#scoreboard_reduce_score)、[`scoreboard_reset_score`](../cpp/scoreboard.md#scoreboard_reset_score)、[`scoreboard_set_display`](../cpp/scoreboard.md#scoreboard_set_display)、[`scoreboard_clear_display`](../cpp/scoreboard.md#scoreboard_clear_display)
