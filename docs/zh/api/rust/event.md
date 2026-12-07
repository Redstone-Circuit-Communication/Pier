# levilamina::plugin::event · 事件

事件：订阅、读取载荷、修改载荷、取消。

**缺少的键和值为 0 必须分开**

契约 §5.1 记录了一次领地保护绕过：自定义维度里的一个事件读不到 `dim`，使用方写了 `unwrap_or(0)`，把它当成主世界，结果放行了，日志里什么都没有。所以 [`Event`](event.md#Event) 提供带类型的访问方式，缺少键和类型不符是两种不同的错误。

它还识别 `_unresolved`，这是宿主解析不出事件来源时注入的标记。[`Event::dim`](event.md#Event.dim) 这类方法遇到它会返回 `Err`，保护判断因此会以拒绝收场，不会拿一个编出来的 0 继续往下走。

[`Wiring`](event.md#Wiring) 用来链式批量订阅，并把句柄放在一起保管。

## 函数 {#functions}

### `plugin::event::subscribe` {#fn.subscribe}

```rust
pub fn subscribe(
    id: &str,
    handler: impl Fn(&mut Event<'_>) + Send + Sync + 'static,
) -> Result<Listener>
```

订阅一个事件。回调必须实现 `Fn + Send + Sync`；闭包需要可变捕获状态时使用 `Mutex` 或原子类型。本次事件负载仍可通过 `&mut Event` 修改。

```rust
let l = event::subscribe(names::PLAYER_CHAT, |ev| {
    let Ok(msg) = ev.str_at("message") else { return };
    if !msg.contains("badword") { return; }
    // cancel() 返回 Result：拦不住的事件会说明原因，以及该去哪里拦。
    if let Err(e) = ev.cancel() {
        Logger::get().error(&format!("the chat filter did not take effect: {e}"));
    }
})?;
```

- 参数：
    - id : `&str`
    - handler : `impl Fn(&mut Event<'_>) + Send + Sync + 'static`
- 返回值类型：`Result<Listener>`
- 对应槽位：[`subscribe_event`](../cpp/events.md#subscribe_event)

### `plugin::event::subscribe_with` {#fn.subscribe_with}

```rust
pub fn subscribe_with(
    id: &str,
    priority: Priority,
    handler: impl Fn(&mut Event<'_>) + Send + Sync + 'static,
) -> Result<Listener>
```

按指定的优先级订阅。

- 参数：
    - id : `&str`
    - priority : `Priority`
    - handler : `impl Fn(&mut Event<'_>) + Send + Sync + 'static`
- 返回值类型：`Result<Listener>`
- 对应槽位：[`subscribe_event`](../cpp/events.md#subscribe_event)

### `plugin::event::list` {#fn.list}

```rust
pub fn list() -> Vec<String>
```

宿主知道的所有事件 id，来自注册表，加上所有合成事件。

事件名拼错时，读一读它比去猜强。

- 返回值类型：`Vec<String>`
- 对应槽位：[`list_events`](../cpp/events.md#list_events)

### `plugin::event::try_list` {#fn.try_list}

```rust
pub fn try_list() -> Result<Vec<String>>
```

列出已注册的 ID；宿主没有注册表枚举槽位时返回错误。多个事件源可能注册同一个 ID。

- 返回值类型：`Result<Vec<String>>`
- 对应槽位：[`list_events`](../cpp/events.md#list_events)

### `plugin::event::exists` {#fn.exists}

```rust
pub fn exists(id: &str) -> bool
```

这个宿主是否知道某个事件 id。

- 参数：
    - id : `&str`
- 返回值类型：`bool`
- 对应槽位：[`list_events`](../cpp/events.md#list_events)

## `Event` {#Event}

```rust
pub struct Event<'a> {
    // private fields
}
```

一次事件分发，也就是回调收到的东西。

它只在回调期间存在，不能保存下来，生命周期参数也会阻止这样做。

- 实现的 trait：`Debug`

### `Event::id` {#Event.id}

```rust
pub fn id(&self) -> &str
```

事件 id，例如 `"ll::event::player::PlayerChatEvent"`，或者合成事件 `"BlockDestroyEvent"`。

- 返回值类型：`&str`

### `Event::snbt` {#Event.snbt}

```rust
pub fn snbt(&self) -> &str
```

原始的载荷 SNBT。调试时最直接。

- 返回值类型：`&str`

### `Event::value` {#Event.value}

```rust
pub fn value(&mut self) -> Result<&NbtValue>
```

解析后的载荷。第一次调用时解析，之后复用。

- 返回值类型：`Result<&NbtValue>`

### `Event::value_opt` {#Event.value_opt}

```rust
pub fn value_opt(&mut self) -> Option<&NbtValue>
```

载荷解析不了时返回 `None`，不报错。给把解析不了的载荷当作没有事件的观察型监听器用。

- 返回值类型：`Option<&NbtValue>`

### `Event::str_at` {#Event.str_at}

```rust
pub fn str_at(&mut self, path: &str) -> Result<&str>
```

按路径读取一个字符串。缺少键和类型不符，都会在错误里写出键名。

- 参数：
    - path : `&str`
- 返回值类型：`Result<&str>`

### `Event::i64_at` {#Event.i64_at}

```rust
pub fn i64_at(&mut self, path: &str) -> Result<i64>
```

读取事件数据中的整数字段。字段缺失或类型不符时返回错误。

- 参数：
    - path : `&str`
- 返回值类型：`Result<i64>`

### `Event::i32_at` {#Event.i32_at}

```rust
pub fn i32_at(&mut self, path: &str) -> Result<i32>
```

读取事件数据中的整数字段，并检查其值是否在 `i32` 范围内。

- 参数：
    - path : `&str`
- 返回值类型：`Result<i32>`

### `Event::f64_at` {#Event.f64_at}

```rust
pub fn f64_at(&mut self, path: &str) -> Result<f64>
```

将事件数据中的数值字段读为 `f64`。

- 参数：
    - path : `&str`
- 返回值类型：`Result<f64>`

### `Event::bool_at` {#Event.bool_at}

```rust
pub fn bool_at(&mut self, path: &str) -> Result<bool>
```

读取事件数据中的布尔字段，并区分字段缺失和类型不符的错误。

- 参数：
    - path : `&str`
- 返回值类型：`Result<bool>`

### `Event::opt_str` {#Event.opt_str}

```rust
pub fn opt_str(&mut self, path: &str) -> Option<String>
```

宽松的写法：读不出来时返回 `None`，不说明原因。只用在读不到也无所谓的地方。

- 参数：
    - path : `&str`
- 返回值类型：`Option<String>`

### `Event::opt_i64` {#Event.opt_i64}

```rust
pub fn opt_i64(&mut self, path: &str) -> Option<i64>
```

读取可选整数字段。字段缺失或值无效时均返回 `None`。

- 参数：
    - path : `&str`
- 返回值类型：`Option<i64>`

### `Event::unresolved` {#Event.unresolved}

```rust
pub fn unresolved(&mut self) -> Vec<String>
```

宿主没能解析的字段列表，即 `_unresolved`。

事件里带着的实体既不是在线玩家、也不在运行时的实体表里时，宿主会把字段名记在这里。列表不为空表示载荷不完整，保护判断应当拒绝，不要去猜。载荷根本解析不了时，列表也是空的，`Self::check_complete` 不会把这种情况算作完整。

- 返回值类型：`Vec<String>`

### `Event::check_complete` {#Event.check_complete}

```rust
pub fn check_complete(&mut self) -> bool
```

检查载荷是否完整：解析成功，并且 `_unresolved` 为空。解析不了的载荷不算完整，因为里面什么都没能解析出来。

- 返回值类型：`bool`

### `Event::dim` {#Event.dim}

```rust
pub fn dim(&mut self) -> Result<i32>
```

事件发生在哪个维度。

读不出来时返回 `Err`。以前的设计让调用方写 `payload.i32_at("dim").unwrap_or(0)`，于是自定义维度（id 为 3 及以上）里的每个事件都被判定在主世界，在主世界拒绝、在别处放行的领地保护就这样被绕过了，日志里什么都没有。

- 返回值类型：`Result<i32>`

### `Event::player` {#Event.player}

```rust
pub fn player(&mut self) -> Option<PlayerIdentity>
```

事件里的玩家身份。

处理三种形状：合成事件的 `_player:{name,xuid,uuid}`，宿主补充的 `_player`，以及只带名字的旧事件。以前调用方得自己知道这些区别。

- 返回值类型：`Option<PlayerIdentity>`

### `Event::pos` {#Event.pos}

```rust
pub fn pos(&mut self) -> Result<(i32, i32, i32)>
```

从顶层的 `x`、`y`、`z`、`pos` 或交互目标 `blockPos` 读取整数方块坐标。顶层坐标优先，坐标不全、类型错误或超出 `i32` 范围时返回错误。

- 返回值类型：`Result<(i32, i32, i32)>`

### `Event::pos_f64` {#Event.pos_f64}

```rust
pub fn pos_f64(&mut self) -> Result<(f64, f64, f64)>
```

从顶层的 `x`、`y`、`z`、`pos` 或交互目标 `blockPos` 读取 `f64` 坐标。顶层坐标优先，坐标缺失或类型错误时返回错误。

- 返回值类型：`Result<(f64, f64, f64)>`

### `Event::can_cancel` {#Event.can_cancel}

```rust
pub fn can_cancel(&self) -> Option<bool>
```

这个事件能不能取消。

- `Some(true)`：能；
- `Some(false)`：不能，[`Event::cancel`](event.md#Event.cancel) 会返回 `Err`；
- `None`：不在表里，可能是第三方模组自己发出的事件，也可能是表还没跟上的上游新事件。这时 `cancel()` 照常写回，但没有人能替你确认它是否生效。

- 返回值类型：`Option<bool>`

### `Event::cancel` {#Event.cancel}

```rust
pub fn cancel(&mut self) -> Result<()>
```

取消这个事件。

不能取消的事件返回 `Err`，并说明应该去拦哪个事件，比如 `PlayerStartDestroyBlockEvent` 会指向 `PlayerDestroyBlockEvent`。如果返回 `()`，保护模组会以为自己拦住了，这种误会比崩溃更危险，因为崩溃至少看得见。

不在表里的事件（`can_cancel()` 为 `None`）不受阻拦：照常写回，返回 `Ok`。SDK 不假装知道自己不知道的事。

`Ok` 只表示取消位已经写回给宿主，并不表示引擎停下了：有些钩子点处于更新到一半的状态，宿主在那里根本不接受取消。这个边界只写在事件文档里。

- 返回值类型：`Result<()>`

### `Event::cancel_lenient` {#Event.cancel_lenient}

```rust
pub fn cancel_lenient(&mut self) -> bool
```

不管能不能取消，都去取消。

只有一种正当的用法：通用的转发或代理组件，事件 id 在运行时才知道，拦不住也只能接受。业务代码请用 [`Event::cancel`](event.md#Event.cancel)，并处理 `Err`。

- 返回值类型：`bool`

### `Event::uncancel` {#Event.uncancel}

```rust
pub fn uncancel(&mut self)
```

把 `cancelled` 写回 0，撤销之前的取消。

用于「先拦下、再判断、结果发现可以放行」的两段式决策。注意它只能撤销这个回调自己写的取消：别的模组在更早的优先级上做的取消撤销不了，宿主的事件总线也不允许把否决变回同意。

### `Event::choose_action` {#Event.choose_action}

```rust
pub fn choose_action(&mut self, action: &str)
```

选择该决策事件支持的动作。按监听优先级采用第一个非空动作。

- 参数：
    - action : `&str`

### `Event::set` {#Event.set}

```rust
pub fn set(&mut self, path: &str, value: NbtValue)
```

修改载荷里的一个字段。

写回的是差异：只有真正碰过的键会交还给宿主，没碰过的保持原样，所以同一个事件上的两个模组不会抹掉彼此的修改。

- 参数：
    - path : `&str`
    - value : `NbtValue`

### `Event::edit` {#Event.edit}

```rust
pub fn edit(&mut self, f: impl FnOnce(&mut NbtValue))
```

任意改写。闭包收到载荷的一份可变副本。

这是唯一会复制整个载荷的路径；[`Event::set`](event.md#Event.set) 和 [`Event::cancel`](event.md#Event.cancel) 只写它们碰过的键。

- 参数：
    - f : `impl FnOnce(&mut NbtValue)`

### `Event::used_stack` {#Event.used_stack}

```rust
pub fn used_stack(&mut self) -> Result<ItemStack>
```

从 [`names::PLAYER_USE_ITEM`](event-names.md#PLAYER_USE_ITEM)、[`names::PLAYER_INTERACT_BLOCK`](event-names.md#PLAYER_INTERACT_BLOCK) 或 [`names::PLAYER_ITEM_USE_START`](event-names.md#PLAYER_ITEM_USE_START) 读取这次操作实际使用的物品及其自定义数据。

- 返回值类型：`Result<ItemStack>`

### `Event::interaction_block` {#Event.interaction_block}

```rust
pub fn interaction_block(&mut self) -> Result<Option<InteractionBlock>>
```

读取 [`names::PLAYER_INTERACT_BLOCK`](event-names.md#PLAYER_INTERACT_BLOCK) 的目标方块。引擎没有传入方块时返回 `None`。

- 返回值类型：`Result<Option<InteractionBlock>>`

### `Event::spawned_mob` {#Event.spawned_mob}

```rust
pub fn spawned_mob(&mut self) -> Result<Option<Entity>>
```

读取 [`names::SPAWNED_MOB`](event-names.md#SPAWNED_MOB) 实际创建的实体。生成失败时返回 `Ok(None)`。

- 返回值类型：`Result<Option<Entity>>`

### `Event::replace_used_stack` {#Event.replace_used_stack}

```rust
pub fn replace_used_stack(&mut self, item: &ItemStack) -> Result<()>
```

在 [`names::PLAYER_ITEM_USE_FINISH`](event-names.md#PLAYER_ITEM_USE_FINISH) 中替换引擎返回的物品栈。宿主直接写回物品参数，不借用选中槽位。调用者提供非空物品栈，并自行更新来源槽位。

- 参数：
    - item : `&ItemStack`
- 返回值类型：`Result<()>`

### `Event::set_loaded_movement` {#Event.set_loaded_movement}

```rust
pub fn set_loaded_movement(&mut self, movement: LoadedMovement) -> Result<()>
```

直接在正在读档的玩家上恢复移动状态，无需查找尚未上线的玩家。仅用于 [`names::PLAYER_LOADED`](event-names.md#PLAYER_LOADED)。速度和时间倍率必须是非负有限数。

- 参数：
    - movement : `LoadedMovement`
- 返回值类型：`Result<()>`

## `Wiring` {#Wiring}

```rust
pub struct Wiring {
    // private fields
}
```

批量订阅，并把句柄放在一起保管。

比手动订阅多两点：订阅失败不会悄无声息，失败会记在 [`Wiring::failures`](event.md#Wiring.failures) 里，`arm()` 也可以整体失败；标签会写进日志，方便找到失败的那一项。

```rust
let wiring = Wiring::new("plots")
    .on(names::PLAYER_DESTROY_BLOCK, "protect-break", |ev| { ... })
    .at(names::PLAYER_DISCONNECT, Priority::Low, "forget", |ev| { ... })
    .arm()?;                       // 任何一项失败，整体都失败

// wiring 离开作用域时，全部订阅都会取消
```

- 实现的 trait：`Debug`

### `Wiring::new` {#Wiring.new}

```rust
pub fn new(owner: impl Into<String>) -> Wiring
```

创建归指定模组所有的事件订阅组。

- 参数：
    - owner : `impl Into<String>`
- 返回值类型：`Wiring`

### `Wiring::on` {#Wiring.on}

```rust
pub fn on(
        self,
        id: &str,
        tag: &str,
        handler: impl Fn(&mut Event<'_>) + Send + Sync + 'static,
    ) -> Wiring
```

以 Normal 优先级添加一个订阅。`tag` 只用于日志。

- 参数：
    - id : `&str`
    - tag : `&str`
    - handler : `impl Fn(&mut Event<'_>) + Send + Sync + 'static`
- 返回值类型：`Wiring`

### `Wiring::at` {#Wiring.at}

```rust
pub fn at(
        mut self,
        id: &str,
        priority: Priority,
        tag: &str,
        handler: impl Fn(&mut Event<'_>) + Send + Sync + 'static,
    ) -> Wiring
```

以指定的优先级添加一个订阅。

- 参数：
    - id : `&str`
    - priority : `Priority`
    - tag : `&str`
    - handler : `impl Fn(&mut Event<'_>) + Send + Sync + 'static`
- 返回值类型：`Wiring`

### `Wiring::arm` {#Wiring.arm}

```rust
pub fn arm(mut self) -> Result<Wiring>
```

执行订阅。任何一项失败都让整体失败，已经成功的会在返回前取消订阅，因为挂了一半的保护比没有保护更危险：有的点拦得住，有的拦不住，没有人知道是哪些。

- 返回值类型：`Result<Wiring>`
- 对应槽位：[`subscribe_event`](../cpp/events.md#subscribe_event)

### `Wiring::arm_lenient` {#Wiring.arm_lenient}

```rust
pub fn arm_lenient(mut self) -> Wiring
```

宽松的写法：失败的记录下来，成功的照常挂上。适合有了更好、没有也行的可选功能。

- 返回值类型：`Wiring`
- 对应槽位：[`subscribe_event`](../cpp/events.md#subscribe_event)

### `Wiring::failures` {#Wiring.failures}

```rust
pub fn failures(&self) -> &[(String, String)]
```

没有挂上的那些，形如 (标签, 原因)。

- 返回值类型：`&[(String, String)]`

### `Wiring::armed` {#Wiring.armed}

```rust
pub fn armed(&self) -> usize
```

挂上了多少个。

- 返回值类型：`usize`

### `Wiring::forget` {#Wiring.forget}

```rust
pub fn forget(mut self)
```

全部改为不自动取消订阅，一直存活到模组卸载。

## `PlayerIdentity` {#PlayerIdentity}

```rust
pub struct PlayerIdentity {
    /// Player display name at the time of the event.
    pub name: String,
    /// Xbox user identifier, when available.
    pub xuid: String,
    /// Engine UUID identifying the player.
    pub uuid: String,
}
```

事件里的玩家身份。

三个字段各有各的用处，不能混用：

- `xuid` 唯一且不可更改，是权限或经济判断唯一能用的键。离线模式下可能为空。
- `uuid` 同样稳定，适合用作存档的键。
- `name` 用于显示。玩家可以改显示名，宿主解析名字时，账号名对不上就会退回到显示名（见 `bridge::resolvePlayer`），所以不能拿它当身份。

- 实现的 trait：`Debug`、`Clone`、`Default`、`PartialEq`、`Eq`、`From`

### `PlayerIdentity::selector` {#PlayerIdentity.selector}

```rust
pub fn selector(&self) -> crate::game::selector::PlayerSel
```

返回可用于调用 API 的玩家选择器。优先使用经过身份验证的 XUID。离线模式下 XUID 为空时依次使用 UUID 和名称。退回到名称时，[`crate::game::selector::PlayerSel::is_stable`](player.md#PlayerSel.is_stable) 为假，因为选择器也可能匹配可更改的显示名。权限和经济操作应考虑这一点。参见 `selector` 模块。

- 返回值类型：`crate::game::selector::PlayerSel`

### `PlayerIdentity::is_identified` {#PlayerIdentity.is_identified}

```rust
pub fn is_identified(&self) -> bool
```

有没有可靠的身份，即 xuid 或 uuid。拿它当权限的键之前，先问一下这个。

- 返回值类型：`bool`

## `Listener` {#Listener}

```rust
pub struct Listener {
    // private fields
}
```

订阅句柄。丢弃它就会取消订阅。

[`Listener::forget`](event.md#Listener.forget) 让它一直存活到模组卸载。卸载时宿主会移除剩下的订阅，真的调用 `removeListener`，失败了会报告，不会不声不响。

- 实现的 trait：`Debug`、`Drop`

### `Listener::event_id` {#Listener.event_id}

```rust
pub fn event_id(&self) -> &str
```

所订阅的事件的 id。

- 返回值类型：`&str`

### `Listener::forget` {#Listener.forget}

```rust
pub fn forget(mut self)
```

放弃自动取消订阅。闭包随之泄漏，一直存活到进程结束。

## `Priority` {#Priority}

```rust
pub enum Priority {
        /// Runs before listeners at lower priorities.
        Highest = 0,
        /// Runs after `Highest` and before `Normal` listeners.
        High = 1,
        #[default]
        /// Default listener priority.
        Normal = 2,
        /// Runs after `Normal` listeners.
        Low = 3,
        /// Runs after listeners at all higher priorities.
        Lowest = 4,
}
```

分发的优先级。值越小越先运行，和 ABI 里的 0 到 4 对齐。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`、`PartialOrd`、`Ord`、`Default`

## `LoadedMovement` {#LoadedMovement}

```rust
pub struct LoadedMovement {
    /// Whether the player starts flying.
    pub flying: Option<bool>,
    /// Whether the player can move through blocks.
    pub no_clip: Option<bool>,
    /// Horizontal flight speed in Bedrock ability units.
    pub fly_speed: Option<f32>,
    /// Vertical flight speed in Bedrock ability units.
    pub vertical_fly_speed: Option<f32>,
    /// Client simulation scale to send to this player, without changing the server clock.
    pub time_scale: Option<f32>,
}
```

在玩家能力首次同步前恢复移动设置。`None` 保留该字段的值；各字段由优先级最高且设置了它的监听者决定。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Default`

## `InteractionBlock` {#InteractionBlock}

```rust
pub struct InteractionBlock {
    /// Namespaced block type identifier.
    pub type_name: String,
    /// Display name built by the engine for this permutation.
    pub display_name: String,
    /// Legacy variant of the interacted block.
    pub variant: i32,
}
```

监听器收到玩家交互事件时，从该次调用取得的目标方块信息。

- 实现的 trait：`Debug`、`Clone`、`PartialEq`、`Eq`

## `EventRef` {#EventRef}

```rust
pub type EventRef<'a> = Event<'a>;
```

早先的一代管它叫 `EventRef`。这个名字保留着，指向同一个类型。

## `EventPriority` {#EventPriority}

```rust
pub type EventPriority = Priority;
```

早期版本将此优先级类型命名为 `EventPriority`。
