# levilamina::game::scoreboard · 计分板

管理服务端计分板上的计分项和参与者分数。

## `Scoreboard` {#Scoreboard}

```rust
pub struct Scoreboard(/* private */);
```

计分板门面。零大小。

- 实现的 trait：`Clone`、`Copy`、`Debug`

### `Scoreboard::get` {#Scoreboard.get}

```rust
pub fn get() -> Scoreboard
```

返回服务端记分板的句柄。

- 返回值类型：`Scoreboard`

### `Scoreboard::add_objective` {#Scoreboard.add_objective}

```rust
pub fn add_objective(&self, name: &str, display_name: &str) -> Result<()>
```

创建一个 dummy 计分项。同名的计分项已经存在时失败。

- 参数：
    - name : `&str`
    - display_name : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::remove_objective` {#Scoreboard.remove_objective}

```rust
pub fn remove_objective(&self, name: &str) -> Result<()>
```

按标识符移除记分项。

- 参数：
    - name : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::objectives` {#Scoreboard.objectives}

```rust
pub fn objectives(&self) -> Result<Vec<Objective>>
```

列出服务端当前注册的记分项。

- 返回值类型：`Result<Vec<Objective>>`
- 对应槽位：[`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::score` {#Scoreboard.score}

```rust
pub fn score(&self, objective: &str, who: &str) -> Result<Option<i64>>
```

已记录的零分返回 `Ok(Some(0))`，参与者在此计分项下没有分数时返回 `Ok(None)`。读取不存在的计分项会返回错误。

- 参数：
    - objective : `&str`
    - who : `&str`
- 返回值类型：`Result<Option<i64>>`
- 对应槽位：[`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::set_score` {#Scoreboard.set_score}

```rust
pub fn set_score(&self, objective: &str, who: &str, value: i64) -> Result<i64>
```

设为 `value`，返回写入以后的值。

- 参数：
    - objective : `&str`
    - who : `&str`
    - value : `i64`
- 返回值类型：`Result<i64>`
- 对应槽位：[`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::add_score` {#Scoreboard.add_score}

```rust
pub fn add_score(&self, objective: &str, who: &str, delta: i64) -> Result<i64>
```

给参与者的分数加上 `delta` 并返回更新后的分数。

- 参数：
    - objective : `&str`
    - who : `&str`
    - delta : `i64`
- 返回值类型：`Result<i64>`
- 对应槽位：[`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::reduce_score` {#Scoreboard.reduce_score}

```rust
pub fn reduce_score(&self, objective: &str, who: &str, delta: i64) -> Result<i64>
```

从参与者的分数中减去 `delta` 并返回更新后的分数。

- 参数：
    - objective : `&str`
    - who : `&str`
    - delta : `i64`
- 返回值类型：`Result<i64>`
- 对应槽位：[`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::reset_score` {#Scoreboard.reset_score}

```rust
pub fn reset_score(&self, objective: &str, who: &str) -> Result<()>
```

抹掉这个人在这个计分项上的分数，这和设为 0 是两回事。

- 参数：
    - objective : `&str`
    - who : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::set_display` {#Scoreboard.set_display}

```rust
pub fn set_display(&self, slot: DisplaySlot, objective: &str) -> Result<()>
```

在指定的记分板显示槽中显示一个记分项。

- 参数：
    - slot : `DisplaySlot`
    - objective : `&str`
- 返回值类型：`Result<()>`
- 对应槽位：[`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::clear_display` {#Scoreboard.clear_display}

```rust
pub fn clear_display(&self, slot: DisplaySlot) -> Result<()>
```

清除指定显示槽当前显示的记分项。

- 参数：
    - slot : `DisplaySlot`
- 返回值类型：`Result<()>`
- 对应槽位：[`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

## `DisplaySlot` {#DisplaySlot}

```rust
pub enum DisplaySlot {
        /// The sidebar shown beside the gameplay view.
        Sidebar,
        /// The player-list display slot.
        List,
        /// The score displayed below player names.
        BelowName,
}
```

计分板的显示位置。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `DisplaySlot::as_str` {#DisplaySlot.as_str}

```rust
pub fn as_str(self) -> &'static str
```

宿主按这个字符串分派。

- 返回值类型：`&'static str`

## `Objective` {#Objective}

```rust
pub struct Objective {
    /// Objective identifier used by scoreboard operations.
    pub name: String,
    /// Human-readable objective title.
    pub display_name: String,
}
```

一个计分项。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`
