# Go: Scoreboard

## Functions {#functions}

### `Scoreboard` {#Scoreboard}

```go
func Scoreboard(op int32, a, b string, n int64) (string, error)
```

Scoreboard preserves the original operation numbers and returns the operation's output.

- Parameters:
    - op : `int32`
    - a : `string`
    - b : `string`
    - n : `int64`
- Return type: `(string, error)`
- Slots: [`scoreboard_add_objective`](../cpp/scoreboard.md#scoreboard_add_objective), [`scoreboard_remove_objective`](../cpp/scoreboard.md#scoreboard_remove_objective), [`scoreboard_list_objectives`](../cpp/scoreboard.md#scoreboard_list_objectives), [`scoreboard_get_score`](../cpp/scoreboard.md#scoreboard_get_score), [`scoreboard_set_score`](../cpp/scoreboard.md#scoreboard_set_score), [`scoreboard_add_score`](../cpp/scoreboard.md#scoreboard_add_score), [`scoreboard_reduce_score`](../cpp/scoreboard.md#scoreboard_reduce_score), [`scoreboard_reset_score`](../cpp/scoreboard.md#scoreboard_reset_score), [`scoreboard_set_display`](../cpp/scoreboard.md#scoreboard_set_display), [`scoreboard_clear_display`](../cpp/scoreboard.md#scoreboard_clear_display)
