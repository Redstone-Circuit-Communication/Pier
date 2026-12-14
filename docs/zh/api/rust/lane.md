# levilamina::integrations::lane · 快速通道

同工具链模组之间的快速通道：直接调用函数表，不经过 JSON。

它与 [`crate::integrations::service`](service.md) 的分工是：service 提供跨语言的 `(name, JSON) -> JSON` 通道，兼容面广；lane 传递原始数据和 vtable 指针，仅保证同工具链构建的两端兼容。指纹不匹配时不会提供指针，调用方应退回 service。

调用方必须计算指纹，且 `0` 无效：该槽位会原样传递 vtable，使用方按自己的类型布局解释它；跳过检查会造成类型混淆。`0` 会被视为任何调用方都可连接。 [`list`](dimensions.md#fn.list) 只列出现有 lane，不传递任何指针。

获取 lane 后，每次调用的使用规则见 [`Lane::with`](lane.md#Lane.with)。

## 函数 {#functions}

### `integrations::lane::acquire` {#fn.acquire}

```rust
pub fn acquire<C: LaneContract>() -> std::result::Result<Lane<C>, LaneError>
```

获取 `C` 所声明快速通道的类型化租约。通道不可用、缺失、拒绝访问或构建指纹不同时返回错误。

- 返回值类型：`std::result::Result<Lane<C>, LaneError>`

### `integrations::lane::acquire_named` {#fn.acquire_named}

```rust
pub fn acquire_named<C: LaneContract>(name: &str) -> std::result::Result<Lane<C>, LaneError>
```

获取以 `name` 而非 `C::NAME` 发布的契约 `C` 的通道。

 同一个契约可以用不同名字发布多次：每个提供世界生成器的 mod 都用自己的名字发布同一个
 生成器契约，消费方在运行时才知道这些名字。指纹检查与 [`acquire`](lane.md#fn.acquire) 相同。

- 参数：
    - name : `&str`
- 返回值类型：`std::result::Result<Lane<C>, LaneError>`

### `integrations::lane::guard` {#fn.guard}

```rust
pub fn guard<R>(fallback: R, f: impl FnOnce() -> R) -> R
```

截住快速通道回调里的 panic。

发布方的表函数都是 `extern "C"`，panic 跨过 `extern "C"` 边界是未定义行为。每个表函数的第一行都应该是它。里面运行的是这个模组自己的业务代码，出 panic 的可能性和别处一样，但在这里后果要严重得多：调用方是另一个模组，它的栈帧就在栈上。

发生 panic 时，返回 `fallback` 并记录日志。`fallback` 必须是这个表函数表示「答不上来」的值，不能是表示「否」的值：把 panic 当成一个明确的否定回答，等于让一个 bug 替业务逻辑做了决定。

- 参数：
    - fallback : `R`
    - f : `impl FnOnce() -> R`
- 返回值类型：`R`

### `integrations::lane::publish` {#fn.publish}

```rust
pub unsafe fn publish<C: LaneContract>(
    data: *mut c_void,
    vtable: *const C::Table,
    retain: Option<sys::PierLaneRefFn>,
    release: Option<sys::PierLaneRefFn>,
) -> Result<Publication>
```

发布一个快速通道。

**安全性**

调用方必须保证：

- `data` 和 `vtable` 在这个通道撤回之前一直有效。宿主一个字节都不解读，也不复制任何东西，只比较是否相等并标记存活；
- `vtable` 确实指向按 C 布局的表 `C::Table`，它的形状和 `C::FINGERPRINT` 一致；
- `retain` 和 `release` 不回头调用任何 `lane_*` 槽位，否则会自己锁死自己。

- 参数：
    - data : `*mut c_void`
    - vtable : `*const C::Table`
    - retain : `Option<sys::PierLaneRefFn>`
    - release : `Option<sys::PierLaneRefFn>`
- 返回值类型：`Result<Publication>`

### `integrations::lane::publish_named` {#fn.publish_named}

```rust
pub unsafe fn publish_named<C: LaneContract>(
    name: &str,
    data: *mut c_void,
    vtable: *const C::Table,
    retain: Option<sys::PierLaneRefFn>,
    release: Option<sys::PierLaneRefFn>,
) -> Result<Publication>
```

以 `name` 而非 `C::NAME` 发布契约 `C` 的通道；见 [`acquire_named`](lane.md#fn.acquire_named)。

 # Safety

 与 [`publish`](bus.md#fn.publish) 相同。

- 参数：
    - name : `&str`
    - data : `*mut c_void`
    - vtable : `*const C::Table`
    - retain : `Option<sys::PierLaneRefFn>`
    - release : `Option<sys::PierLaneRefFn>`
- 返回值类型：`Result<Publication>`

### `integrations::lane::list` {#fn.list}

```rust
pub fn list() -> Vec<LaneInfo>
```

所有快速通道。它不交出任何指针，所以适合先看看有什么。

- 返回值类型：`Vec<LaneInfo>`

### `integrations::lane::collect_strings` {#fn.collect_strings}

```rust
pub fn collect_strings(call: impl FnOnce(*mut c_void, LaneStrSink) -> u32) -> Vec<String>
```

把一次经过 [`LaneStrSink`](lane.md#LaneStrSink) 的快速通道调用收集成 `Vec<String>`。

不是 UTF-8 的条目会被跳过，并记一条警告，不会让整批作废：另一边可能是用别的语言写的，一条坏数据不应该让整个查询答不上来。

- 参数：
    - call : `impl FnOnce(*mut c_void, LaneStrSink) -> u32`
- 返回值类型：`Vec<String>`

### `integrations::lane::list_json` {#fn.list_json}

```rust
pub fn list_json() -> String
```

快速通道列表的原始 JSON，不做解析。

用于 [`list`](dimensions.md#fn.list) 解析不了，或者宿主加了这一层不认识的字段的时候。

- 返回值类型：`String`

## `Lane` {#Lane}

```rust
pub struct Lane<C: LaneContract> {
    // private fields
}
```

一个已获取的通道。释放它即归还租约。

 通道是 `Send + Sync`，所以一份租约可以与宿主不在其上执行回调的线程共享，例如调用生成维度
 地形源的区块工作线程。[`Lane::with`](lane.md#Lane.with) 只碰宿主的存活标志和忙计数（都是原子量）以及表本身；
 `Drop` 调用 `lane_release`，宿主会在自己的锁后串行化它，并允许在任何线程上调用。
 表里的函数在其他线程上能做什么由契约决定：跨线程共享的契约要声明它的函数是线程安全的。

- 实现的 trait：`Debug`、`Drop`、`Send`、`Sync`

### `Lane::is_alive` {#Lane.is_alive}

```rust
pub fn is_alive(&self) -> bool
```

提供方是否还在。

用 `Acquire` 读取：写入方用的是 release 存储，而 relaxed 读取和它之间不建立任何 happens-before 关系。

- 返回值类型：`bool`

### `Lane::fingerprint` {#Lane.fingerprint}

```rust
pub fn fingerprint(&self) -> u64
```

返回获取此租约时已验证的提供方指纹。

- 返回值类型：`u64`

### `Lane::with` {#Lane.with}

```rust
pub fn with<R>(&self, f: impl FnOnce(&C::Table, LaneData) -> R) -> Option<R>
```

在提供方内部运行一段代码。提供方已经不在时返回 `None`。

进入时 `busy` 加一，离开时减一，它不为零时宿主拒绝卸载提供方，所以你的栈帧还在里面的时候，`FreeLibrary` 不会把代码卸掉。它要在读取存活标记**之前**加一：反过来的顺序会留下一个计数为零的窗口，退役流程在这个窗口里通过了否决、卸载了 dylib，而这次调用已经在进入的路上了。

闭包收到的是 [`LaneData`](lane.md#LaneData)，不是裸的 `*mut c_void`，因为通道表里每个函数的第一个参数都是 `LaneData`，也就是另一边的 self；交出裸指针的话，调用方在每个调用处都得自己包一层。

- 参数：
    - f : `impl FnOnce(&C::Table, LaneData) -> R`
- 返回值类型：`Option<R>`

## `Publication` {#Publication}

```rust
pub struct Publication {
    // private fields
}
```

一次发布。丢弃它就会撤回通道。

- 实现的 trait：`Debug`、`Drop`

### `Publication::id` {#Publication.id}

```rust
pub fn id(&self) -> u64
```

返回宿主的租约标识符。

- 返回值类型：`u64`

### `Publication::forget` {#Publication.forget}

```rust
pub fn forget(mut self)
```

销毁此守卫后保持通道发布。所属模组卸载时，宿主会撤回该通道。

## `LaneStr` {#LaneStr}

```rust
pub struct LaneStr {
    /// Pointer to the first UTF-8 byte, or null for an empty span.
    pub ptr: *const u8,
    /// Number of bytes, not characters.
    pub len: usize,
}
```

通过快速通道传递的一段 UTF-8 文本。

指针有效多久由生产方决定，通常只在一次调用期间有效（契约 §3）。接收方要保留就得复制出来。

- 实现的 trait：`Clone`、`Copy`、`Debug`

### `LaneStr::new` {#LaneStr.new}

```rust
pub fn new(s: &str) -> LaneStr
```

借用一个 `&str`。结果的生命周期不受类型系统跟踪，这是跨 ABI 边界的代价，所以它只该用在构造完立刻传进去的地方。

- 参数：
    - s : `&str`
- 返回值类型：`LaneStr`

### `LaneStr::try_as_str` {#LaneStr.try_as_str}

```rust
pub unsafe fn try_as_str<'a>(&self) -> Option<&'a str>
```

当作 `&str` 读取。

内容不是合法的 UTF-8 时返回 `None`，不走 `from_utf8_unchecked`：另一边可能是用别的语言写的，那种语言的字符串不一定通得过这项检查。

**安全性**

`ptr` 和 `len` 描述的内存此刻必须仍然有效。

- 返回值类型：`Option<&'a str>`

## `LaneSlice` {#LaneSlice}

```rust
pub struct LaneSlice<T> {
    /// Pointer to the first element, or null for an empty slice.
    pub ptr: *const T,
    /// Number of elements, not bytes.
    pub len: usize,
}
```

通过快速通道传递的一段连续的同类型元素。

- 实现的 trait：`Clone`、`Copy`、`Debug`

### `LaneSlice::new` {#LaneSlice.new}

```rust
pub fn new(v: &[T]) -> LaneSlice<T>
```

为 `v` 创建借用视图。在通道调用返回前，须保持 `v` 存活。

- 参数：
    - v : `&[T]`
- 返回值类型：`LaneSlice<T>`

### `LaneSlice::as_slice` {#LaneSlice.as_slice}

```rust
pub unsafe fn as_slice<'a>(&self) -> &'a [T]
```

**安全性**

`ptr` 和 `len` 描述的内存此刻必须仍然有效，并且里面确实是 `T`。

- 返回值类型：`&'a [T]`

## `LaneError` {#LaneError}

```rust
pub enum LaneError {
        /// Nobody publishes this name, because the mod is not installed.
        NotFound {
            /// Name of the lane that has no active publisher.
            name: String,
        },
        /// It is published with a different fingerprint. Fall back to service and pass no pointer.
        Fingerprint {
            /// Name of the lane whose contract did not match.
            name: String,
            /// Fingerprint published by the provider.
            theirs: u64,
            /// Fingerprint required by the consumer.
            ours: u64,
        },
        /// The name is invalid, the lane is its own, the provider is disabled, or the protocol
        /// version does not match.
        Refused {
            /// Name of the lane the host refused to acquire.
            name: String,
        },
        /// The host offers no fast-lane capability.
        Unavailable,
}
```

获取快速通道失败的原因。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`Display`、`Error`

### `LaneError::advice` {#LaneError.advice}

```rust
pub fn advice(&self) -> String
```

一句话说明该怎么办。这句话写进日志，不写进枚举名（契约 §5.3）。

- 返回值类型：`String`

## `LaneContract` {#LaneContract}

```rust
pub trait LaneContract { /* ... */ }
```

一份快速通道契约：两边约定好的函数表形状。

表的形状一变，`FINGERPRINT` 就必须跟着变，包括字段顺序、参数类型和调用约定。两边引用同一份契约定义，也就是同一个 crate 的同一个版本时，指纹自动对得上。手抄一个相同的常量是错的，而它防的正是这种做法。

## `LaneInfo` {#LaneInfo}

```rust
pub struct LaneInfo {
    /// Published lane name.
    pub name: String,
    #[serde(rename = "mod")]
    #[serde(default)]
    /// Name of the mod that published the lane.
    pub owner: String,
    /// The host gives it as a `"0x..."` string.
    #[serde(default)]
    pub fingerprint: String,
    #[serde(default)]
    /// Lane protocol version.
    pub protocol: u32,
    #[serde(default)]
    /// Number of active consumers holding a lease.
    pub leases: u32,
    #[serde(default)]
    /// Whether the provider currently accepts calls.
    pub alive: bool,
}
```

已发布通道的注册记录。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`、`serde::Deserialize`

## `LaneData` {#LaneData}

```rust
pub struct LaneData(pub *mut c_void);
```

通道函数的不透明上下文指针。

它包了一层，没有直接用 `*mut c_void`，这样契约里的表签名读起来就是：这个参数是那一边的 self。

- 实现的 trait：`Clone`、`Copy`、`Debug`

## `LaneStrSink` {#LaneStrSink}

```rust
pub type LaneStrSink = unsafe extern "C" fn(ctx: *mut c_void, item: LaneStr);
```

生产方每输出一项、接收方就复制出来的回调形状。
