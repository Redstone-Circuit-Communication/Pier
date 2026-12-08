# levilamina::data::nbt · NBT

NBT 值是跨越边界传递结构化数据的载体。

Pier ABI 不传递结构体。事件负载、表单、物品、方块状态、实体快照、命令参数、服务请求和响应都使用 SNBT 字符串，因此从 SNBT 中读取字段是模组代码最常见的操作之一。

访问器分为两类，含义不同：

* `opt_*` 返回 `Option`：有值时交给调用方自行处理其余情况。
* `get_*` 返回 `Result`：缺少键与类型不匹配是不同错误，错误信息包含键名和实际类型。权限、地块保护或经济判断等保护决策应使用这一类，并在 `Err` 时拒绝操作。 [`crate::plugin::event`](event.md) 说明了把两种情况合并处理会造成什么后果。

## 函数 {#functions}

### `data::nbt::binary::to_binary` {#fn.to_binary}

```rust
pub fn to_binary(snbt: &str, fmt: NbtFormat) -> Result<Vec<u8>>
```

把 SNBT 文本转成二进制。

- 参数：
    - snbt : `&str`
    - fmt : `NbtFormat`
- 返回值类型：`Result<Vec<u8>>`
- 对应槽位：[`nbt_snbt_to_binary`](../cpp/data.md#nbt_snbt_to_binary)

### `data::nbt::binary::from_binary` {#fn.from_binary}

```rust
pub fn from_binary(data: &[u8], fmt: NbtFormat) -> Result<String>
```

把二进制转成 SNBT 文本。

- 参数：
    - data : `&[u8]`
    - fmt : `NbtFormat`
- 返回值类型：`Result<String>`
- 对应槽位：[`nbt_binary_to_snbt`](../cpp/data.md#nbt_binary_to_snbt)

## `NbtValue` {#NbtValue}

```rust
pub enum NbtValue {
        /// A signed 8-bit integer tag.
        Byte(i8),
        /// A signed 16-bit integer tag.
        Short(i16),
        /// A signed 32-bit integer tag.
        Int(i32),
        /// A signed 64-bit integer tag.
        Long(i64),
        /// A 32-bit floating-point tag.
        Float(f32),
        /// A 64-bit floating-point tag.
        Double(f64),
        /// A UTF-8 string tag.
        String(String),
        /// An ordered list of NBT values.
        List(Vec<NbtValue>),
        /// A map of named child tags.
        Compound(BTreeMap<String, NbtValue>),
        /// A packed array of signed bytes.
        ByteArray(Vec<i8>),
        /// A packed array of 32-bit integers.
        IntArray(Vec<i32>),
        /// A packed array of 64-bit integers.
        LongArray(Vec<i64>),
}
```

一个 NBT 值。各个变体和基岩版的标签类型一一对应。

变体的集合和早先的一代相同，所以现有的代码不用改就能编译。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`> From`、`CommandValue`、`Display`、`From`

### `NbtValue::compound` {#NbtValue.compound}

```rust
pub fn compound() -> NbtValue
```

一个空的复合标签。

- 返回值类型：`NbtValue`

### `NbtValue::obj` {#NbtValue.obj}

```rust
pub fn obj<K, I>(entries: I) -> NbtValue
    where
        K: Into<String>,
        I: IntoIterator<Item = (K, NbtValue)>,
```

直接用键值对构造一个复合标签。

```rust
let v = NbtValue::obj([
    ("x", 10.into()),
    ("name", "stone".into()),
]);
```

- 参数：
    - entries : `I`
- 返回值类型：`NbtValue`

### `NbtValue::list` {#NbtValue.list}

```rust
pub fn list<I: IntoIterator<Item = NbtValue>>(items: I) -> NbtValue
```

用一串值构造一个列表。

- 参数：
    - items : `I`
- 返回值类型：`NbtValue`

### `NbtValue::vec3` {#NbtValue.vec3}

```rust
pub fn vec3(x: f64, y: f64, z: f64) -> NbtValue
```

形如 `[x, y, z]` 的 double 列表，载荷里的坐标就是这个形状。

- 参数：
    - x : `f64`
    - y : `f64`
    - z : `f64`
- 返回值类型：`NbtValue`

### `NbtValue::parse` {#NbtValue.parse}

```rust
pub fn parse(text: &str) -> std::result::Result<NbtValue, ParseError>
```

解析一段 SNBT。

- 参数：
    - text : `&str`
- 返回值类型：`std::result::Result<NbtValue, ParseError>`

### `NbtValue::to_snbt` {#NbtValue.to_snbt}

```rust
pub fn to_snbt(&self) -> String
```

序列化成 SNBT。浮点数总是带 `d` 或 `f` 后缀，byte 带 `b`，long 带 `L`。没有后缀的话，另一边会把 `100.0` 读成 Int，写进去一个 double、读回来却失败，根源就在这里。

- 返回值类型：`String`

### `NbtValue::type_name` {#NbtValue.type_name}

```rust
pub fn type_name(&self) -> &'static str
```

这个值的类型名，只用在错误消息里。

- 返回值类型：`&'static str`

### `NbtValue::as_i64` {#NbtValue.as_i64}

```rust
pub fn as_i64(&self) -> Option<i64>
```

把任意整数类型转成 i64。浮点数不转换，因为 `3.7` 悄悄变成 `3` 会带来 bug。

- 返回值类型：`Option<i64>`

### `NbtValue::as_i32` {#NbtValue.as_i32}

```rust
pub fn as_i32(&self) -> Option<i32>
```

同上，收窄成 i32。超出范围时返回 `None`，不截断。

- 返回值类型：`Option<i32>`

### `NbtValue::as_f64` {#NbtValue.as_f64}

```rust
pub fn as_f64(&self) -> Option<f64>
```

把任意数值类型转成 f64，包括整数。

- 返回值类型：`Option<f64>`

### `NbtValue::as_bool` {#NbtValue.as_bool}

```rust
pub fn as_bool(&self) -> Option<bool>
```

布尔值。SNBT 里的布尔值是 `1b` 或 `0b`，所以接受任意整数类型，非零即为真。

- 返回值类型：`Option<bool>`

### `NbtValue::as_str` {#NbtValue.as_str}

```rust
pub fn as_str(&self) -> Option<&str>
```

将字符串标签作为字符串返回，其他类型返回 `None`。

- 返回值类型：`Option<&str>`

### `NbtValue::as_list` {#NbtValue.as_list}

```rust
pub fn as_list(&self) -> Option<&[NbtValue]>
```

返回对列表的借用，其他类型返回 `None`。

- 返回值类型：`Option<&[NbtValue]>`

### `NbtValue::as_compound` {#NbtValue.as_compound}

```rust
pub fn as_compound(&self) -> Option<&BTreeMap<String, NbtValue>>
```

返回对复合标签的借用，其他类型返回 `None`。

- 返回值类型：`Option<&BTreeMap<String, NbtValue>>`

### `NbtValue::as_compound_mut` {#NbtValue.as_compound_mut}

```rust
pub fn as_compound_mut(&mut self) -> Option<&mut BTreeMap<String, NbtValue>>
```

返回对复合标签的可变借用，其他类型返回 `None`。

- 返回值类型：`Option<&mut BTreeMap<String, NbtValue>>`

### `NbtValue::as_vec3` {#NbtValue.as_vec3}

```rust
pub fn as_vec3(&self) -> Option<(f64, f64, f64)>
```

把 `[x, y, z]` 列表转成三元组。宿主表示坐标就用这个形状，比如 `edit_trace_ray` 的 `pos` 和 `block`，`actor_get_aabb` 的 `min` 和 `max`。

- 返回值类型：`Option<(f64, f64, f64)>`

### `NbtValue::as_block_pos` {#NbtValue.as_block_pos}

```rust
pub fn as_block_pos(&self) -> Option<(i32, i32, i32)>
```

同上，但用整数，用于方块坐标。

- 返回值类型：`Option<(i32, i32, i32)>`

### `NbtValue::is_compound` {#NbtValue.is_compound}

```rust
pub fn is_compound(&self) -> bool
```

判断此值是否为复合标签。

- 返回值类型：`bool`

### `NbtValue::is_list` {#NbtValue.is_list}

```rust
pub fn is_list(&self) -> bool
```

判断此值是否为列表标签。

- 返回值类型：`bool`

### `NbtValue::get` {#NbtValue.get}

```rust
pub fn get(&self, key: &str) -> Option<&NbtValue>
```

读取一个直接的子键。

- 参数：
    - key : `&str`
- 返回值类型：`Option<&NbtValue>`

### `NbtValue::get_mut` {#NbtValue.get_mut}

```rust
pub fn get_mut(&mut self, key: &str) -> Option<&mut NbtValue>
```

若此值为复合标签且包含指定的直接子键，则返回该子项的可变引用。

- 参数：
    - key : `&str`
- 返回值类型：`Option<&mut NbtValue>`

### `NbtValue::index` {#NbtValue.index}

```rust
pub fn index(&self, i: usize) -> Option<&NbtValue>
```

读取列表的第 i 项。

- 参数：
    - i : `usize`
- 返回值类型：`Option<&NbtValue>`

### `NbtValue::insert` {#NbtValue.insert}

```rust
pub fn insert(&mut self, key: impl Into<String>, value: NbtValue) -> bool
```

写入一个键。这个值不是复合标签时返回 false，永远不会悄悄把它变成复合标签。

- 参数：
    - key : `impl Into<String>`
    - value : `NbtValue`
- 返回值类型：`bool`

### `NbtValue::remove` {#NbtValue.remove}

```rust
pub fn remove(&mut self, key: &str) -> Option<NbtValue>
```

移除指定的直接子键并返回其值。键缺失或当前值不是复合标签时返回 `None`。

- 参数：
    - key : `&str`
- 返回值类型：`Option<NbtValue>`

### `NbtValue::contains` {#NbtValue.contains}

```rust
pub fn contains(&self, key: &str) -> bool
```

判断复合标签是否包含指定的直接子键。

- 参数：
    - key : `&str`
- 返回值类型：`bool`

### `NbtValue::path` {#NbtValue.path}

```rust
pub fn path(&self, dotted: &str) -> Option<&NbtValue>
```

用点分隔、带数组下标的路径，例如 `"a.b[2].c"`。

早先的一代只支持纯粹的点，读一个碰撞箱 min 的 y 要写三行。

- 参数：
    - dotted : `&str`
- 返回值类型：`Option<&NbtValue>`

### `NbtValue::require` {#NbtValue.require}

```rust
pub fn require(&self, path: &str) -> NbtResult<&NbtValue>
```

按路径读取。缺少值时得到 `Missing`，里面带着完整的路径名。

- 参数：
    - path : `&str`
- 返回值类型：`NbtResult<&NbtValue>`

### `NbtValue::get_i64` {#NbtValue.get_i64}

```rust
pub fn get_i64(&self, path: &str) -> NbtResult<i64>
```

读取一个整数。缺少键得到 `Missing`，类型不符得到 `WrongType`。它从不拿 0 来充数。

- 参数：
    - path : `&str`
- 返回值类型：`NbtResult<i64>`

### `NbtValue::get_i32` {#NbtValue.get_i32}

```rust
pub fn get_i32(&self, path: &str) -> NbtResult<i32>
```

读取 `path` 处的整数，并检查值是否在 `i32` 范围内。

- 参数：
    - path : `&str`
- 返回值类型：`NbtResult<i32>`

### `NbtValue::get_f64` {#NbtValue.get_f64}

```rust
pub fn get_f64(&self, path: &str) -> NbtResult<f64>
```

将 `path` 处的数值标签读为 `f64`。

- 参数：
    - path : `&str`
- 返回值类型：`NbtResult<f64>`

### `NbtValue::get_bool` {#NbtValue.get_bool}

```rust
pub fn get_bool(&self, path: &str) -> NbtResult<bool>
```

将 `path` 处的 NBT 整数读为布尔值。零为 `false`，非零为 `true`。

- 参数：
    - path : `&str`
- 返回值类型：`NbtResult<bool>`

### `NbtValue::get_str` {#NbtValue.get_str}

```rust
pub fn get_str(&self, path: &str) -> NbtResult<&str>
```

读取 `path` 处的字符串标签。

- 参数：
    - path : `&str`
- 返回值类型：`NbtResult<&str>`

### `NbtValue::get_list` {#NbtValue.get_list}

```rust
pub fn get_list(&self, path: &str) -> NbtResult<&[NbtValue]>
```

读取 `path` 处的列表标签。

- 参数：
    - path : `&str`
- 返回值类型：`NbtResult<&[NbtValue]>`

### `NbtValue::get_vec3` {#NbtValue.get_vec3}

```rust
pub fn get_vec3(&self, path: &str) -> NbtResult<(f64, f64, f64)>
```

将 `path` 处包含三个数字的列表读为 `(x, y, z)` 坐标。

- 参数：
    - path : `&str`
- 返回值类型：`NbtResult<(f64, f64, f64)>`

### `NbtValue::get_block_pos` {#NbtValue.get_block_pos}

```rust
pub fn get_block_pos(&self, path: &str) -> NbtResult<(i32, i32, i32)>
```

将 `path` 处包含三个整数的列表读为方块坐标。

- 参数：
    - path : `&str`
- 返回值类型：`NbtResult<(i32, i32, i32)>`

### `NbtValue::opt_i64` {#NbtValue.opt_i64}

```rust
pub fn opt_i64(&self, path: &str) -> Option<i64>
```

读取 `path` 处的整数标签。标签缺失、类型不是整数或路径无法索引时返回 `None`。

- 参数：
    - path : `&str`
- 返回值类型：`Option<i64>`

### `NbtValue::opt_i32` {#NbtValue.opt_i32}

```rust
pub fn opt_i32(&self, path: &str) -> Option<i32>
```

将 `path` 处的整数标签读为 `i32`。缺失、类型不符或溢出时返回 `None`。

- 参数：
    - path : `&str`
- 返回值类型：`Option<i32>`

### `NbtValue::opt_f64` {#NbtValue.opt_f64}

```rust
pub fn opt_f64(&self, path: &str) -> Option<f64>
```

将 `path` 处的数值标签读为 `f64`，无法读取时返回 `None`。

- 参数：
    - path : `&str`
- 返回值类型：`Option<f64>`

### `NbtValue::opt_bool` {#NbtValue.opt_bool}

```rust
pub fn opt_bool(&self, path: &str) -> Option<bool>
```

将 `path` 处的整数读为布尔值，无法读取时返回 `None`。

- 参数：
    - path : `&str`
- 返回值类型：`Option<bool>`

### `NbtValue::opt_str` {#NbtValue.opt_str}

```rust
pub fn opt_str(&self, path: &str) -> Option<&str>
```

读取 `path` 处的字符串，无法读取时返回 `None`。

- 参数：
    - path : `&str`
- 返回值类型：`Option<&str>`

### `NbtValue::first_str` {#NbtValue.first_str}

```rust
pub fn first_str(&self, paths: &[&str]) -> Option<&str>
```

按顺序尝试几条路径，返回第一个存在的字符串。

有这个方法的原因很具体：同一个概念在不同事件里的键名不一样，`player`、`_player.name` 或 `name`，业务代码已经在写这个循环了。

- 参数：
    - paths : `&[&str]`
- 返回值类型：`Option<&str>`

### `NbtValue::to_json` {#NbtValue.to_json}

```rust
pub fn to_json(&self) -> serde_json::Value
```

转成 `serde_json::Value`。类型后缀的信息会丢失，因为 JSON 不区分 byte 和 long，所以这条路适合保存、记日志和发给网页，不适合再转回来交给宿主。

- 返回值类型：`serde_json::Value`

### `NbtValue::from_json` {#NbtValue.from_json}

```rust
pub fn from_json(v: &serde_json::Value) -> NbtValue
```

从 `serde_json::Value` 转换。整数变成 `Long`，浮点数变成 `Double`，这是不丢信息的选择。更窄的类型要手工构造。

- 参数：
    - v : `&serde_json::Value`
- 返回值类型：`NbtValue`

### `NbtValue::to_binary` {#NbtValue.to_binary}

```rust
pub fn to_binary(&self, fmt: NbtFormat) -> Result<Vec<u8>>
```

把这棵树编码成二进制 NBT。

- 参数：
    - fmt : `NbtFormat`
- 返回值类型：`Result<Vec<u8>>`
- 对应槽位：[`nbt_snbt_to_binary`](../cpp/data.md#nbt_snbt_to_binary)

### `NbtValue::from_binary` {#NbtValue.from_binary}

```rust
pub fn from_binary(data: &[u8], fmt: NbtFormat) -> Result<NbtValue>
```

从二进制 NBT 解码出一棵树。

- 参数：
    - data : `&[u8]`
    - fmt : `NbtFormat`
- 返回值类型：`Result<NbtValue>`
- 对应槽位：[`nbt_binary_to_snbt`](../cpp/data.md#nbt_binary_to_snbt)

## `NbtFormat` {#NbtFormat}

```rust
pub enum NbtFormat {
        /// The little-endian form used in a save.
        LittleEndian = 0,
        /// The variable-length encoding used on the network.
        Network = 1,
}
```

二进制 NBT 的两种编码。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`

### `NbtFormat::as_i32` {#NbtFormat.as_i32}

```rust
pub fn as_i32(self) -> i32
```

返回宿主 ABI 使用的编码值。

- 返回值类型：`i32`

## `NbtPathPart` {#NbtPathPart}

```rust
pub enum NbtPathPart<'a> {
        /// A literal compound key, including any dots or brackets in its name.
        Key(&'a str),
        /// A zero-based list index.
        Index(usize),
}
```

从复合标签或列表选择子标签的一步。空路径选取根标签。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`、`serde::Serialize`

## `NbtError` {#NbtError}

```rust
pub enum NbtError {
        /// The key is simply not there.
        Missing {
            /// The key path that could not be found.
            path: String,
        },
        /// The key is there with a type other than the one requested.
        WrongType {
            /// The path whose value had the wrong tag type.
            path: String,
            /// The expected type.
            want: &'static str,
            /// The actual type found at `path`.
            got: &'static str,
        },
        /// Reading a key on something that is not a compound tag, or an index on something that is
        /// not a list.
        NotIndexable {
            /// The parent path that is not a compound or list.
            path: String,
            /// The actual type found at `path`.
            got: &'static str,
        },
}
```

读取失败的原因。缺少键和类型不符是两回事，不能都合成 `None`。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Display`、`Error`

## `NbtResult` {#NbtResult}

```rust
pub type NbtResult<T> = std::result::Result<T, NbtError>;
```

一次读取的结果。

## `ParseError` {#ParseError}

```rust
pub struct ParseError {
    /// Byte offset of the first character that could not be parsed.
    pub at: usize,
    /// Human-readable reason parsing failed.
    pub what: String,
}
```

解析失败。`at` 是出错处的字节偏移。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Display`、`Error`

## 宏 {#macros}

### `nbt!` {#macro.nbt}

```rust
nbt! ([B; $($n:expr),* $(,)?])
nbt! ([I; $($n:expr),* $(,)?])
nbt! ([L; $($n:expr),* $(,)?])
nbt! ([$($v:tt),* $(,)?])
nbt! ({$($k:tt : $v:tt),* $(,)?})
nbt! ([$($items:tt)+])
nbt! ({$($fields:tt)+})
nbt! ($value:expr)
```

用复合标签、列表和 Rust 表达式构造 `NbtValue`。动态键写在圆括号里。叶子值通过 `Into<NbtValue>` 转换，`bool`、`i32` 和 `i64` 分别生成 Byte、Int 和 Long 标签。`[B; ...]`、`[I; ...]`、`[L; ...]` 生成对应的数组标签。基岩版列表中的元素须使用同一种标签类型。默认 features 即可使用。

```
use levilamina::{nbt, NbtValue};
let floor = 7;
let tag = nbt!({"rules": {"surface": true, "y": floor + 1}, "offset": [0, -1, 2]});
assert_eq!(tag.path("rules.surface"), Some(&NbtValue::Byte(1)));
assert_eq!(tag.get_i32("rules.y"), Ok(8));
```
