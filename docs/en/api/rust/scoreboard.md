# levilamina::game::scoreboard

Objectives and participant scores on the server scoreboard.

## `Scoreboard` {#Scoreboard}

```rust
pub struct Scoreboard(/* private */);
```

The scoreboard facade. Zero sized.

- Implements: `Clone`, `Copy`, `Debug`

### `Scoreboard::get` {#Scoreboard.get}

```rust
pub fn get() -> Scoreboard
```

Returns a handle to the server scoreboard.

- Return type: `Scoreboard`

### `Scoreboard::add_objective` {#Scoreboard.add_objective}

```rust
pub fn add_objective(&self, name: &str, display_name: &str) -> Result<()>
```

Creates a dummy objective. It fails when one of that name already exists.

- Parameters:
    - name : `&str`
    - display_name : `&str`
- Return type: `Result<()>`
- Slots: [`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::remove_objective` {#Scoreboard.remove_objective}

```rust
pub fn remove_objective(&self, name: &str) -> Result<()>
```

Removes an objective by its identifier.

- Parameters:
    - name : `&str`
- Return type: `Result<()>`
- Slots: [`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::objectives` {#Scoreboard.objectives}

```rust
pub fn objectives(&self) -> Result<Vec<Objective>>
```

Lists the objectives currently registered on the server.

- Return type: `Result<Vec<Objective>>`
- Slots: [`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::score` {#Scoreboard.score}

```rust
pub fn score(&self, objective: &str, who: &str) -> Result<Option<i64>>
```

Returns `Ok(Some(0))` for a recorded zero and `Ok(None)` for a participant
without a score. Reading a missing objective returns an error.

- Parameters:
    - objective : `&str`
    - who : `&str`
- Return type: `Result<Option<i64>>`
- Slots: [`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::set_score` {#Scoreboard.set_score}

```rust
pub fn set_score(&self, objective: &str, who: &str, value: i64) -> Result<i64>
```

Sets it to `value` and returns the value after the write.

- Parameters:
    - objective : `&str`
    - who : `&str`
    - value : `i64`
- Return type: `Result<i64>`
- Slots: [`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::add_score` {#Scoreboard.add_score}

```rust
pub fn add_score(&self, objective: &str, who: &str, delta: i64) -> Result<i64>
```

Adds `delta` to a participant score and returns the resulting score.

- Parameters:
    - objective : `&str`
    - who : `&str`
    - delta : `i64`
- Return type: `Result<i64>`
- Slots: [`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::reduce_score` {#Scoreboard.reduce_score}

```rust
pub fn reduce_score(&self, objective: &str, who: &str, delta: i64) -> Result<i64>
```

Subtracts `delta` from a participant score and returns the resulting score.

- Parameters:
    - objective : `&str`
    - who : `&str`
    - delta : `i64`
- Return type: `Result<i64>`
- Slots: [`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::reset_score` {#Scoreboard.reset_score}

```rust
pub fn reset_score(&self, objective: &str, who: &str) -> Result<()>
```

Erases the score of this person on this objective, which is not setting it to 0.

- Parameters:
    - objective : `&str`
    - who : `&str`
- Return type: `Result<()>`
- Slots: [`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::set_display` {#Scoreboard.set_display}

```rust
pub fn set_display(&self, slot: DisplaySlot, objective: &str) -> Result<()>
```

Displays an objective in the selected scoreboard slot.

- Parameters:
    - slot : `DisplaySlot`
    - objective : `&str`
- Return type: `Result<()>`
- Slots: [`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

### `Scoreboard::clear_display` {#Scoreboard.clear_display}

```rust
pub fn clear_display(&self, slot: DisplaySlot) -> Result<()>
```

Clears the objective currently displayed in the selected slot.

- Parameters:
    - slot : `DisplaySlot`
- Return type: `Result<()>`
- Slots: [`scoreboard_op`](../cpp/scoreboard.md#scoreboard_op)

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

The display slot of a scoreboard.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`, `Eq`

### `DisplaySlot::as_str` {#DisplaySlot.as_str}

```rust
pub fn as_str(self) -> &'static str
```

The host dispatches on this string.

- Return type: `&'static str`

## `Objective` {#Objective}

```rust
pub struct Objective {
    /// Objective identifier used by scoreboard operations.
    pub name: String,
    /// Human-readable objective title.
    pub display_name: String,
}
```

One objective.

- Implements: `Debug`, `Clone`, `PartialEq`, `Eq`
