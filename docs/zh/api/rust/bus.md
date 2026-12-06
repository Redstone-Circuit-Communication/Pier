# levilamina::integrations::bus · 事件总线

跨模组事件总线：广播消息，不返回结果。

与 [`crate::integrations::service`](service.md) 互补：总线是一对多、无返回值且不保证顺序；服务是一对一、返回结果，并独占名称。

# 发布方不会收到自己发布的消息

模组不会收到自己发布的消息。通知自身应直接调用函数；向自身发布是深度上限无法识别的唯一环路。A 调用 B 再回到 A 的跨模组环路会由深度上限捕获；触及上限时，最内层发布会被丢弃并记录日志。

# 所有回调都可并发，且在发布线程上执行

因此回调不能直接访问世界状态；需要回到服务器线程时，应使用 `Host::schedule`。同一个处理器可能在多个发布线程上并发运行，因此回调类型要求 `Fn + Send + Sync`；捕获的共享状态应使用内部可变性。

## 函数 {#functions}

### `integrations::bus::subscribe` {#fn.subscribe}

```rust
pub fn subscribe(
    topic: &str,
    handler: impl Fn(&str, &str) -> bool + Send + Sync + 'static,
) -> Result<Subscription>
```

订阅一个主题。

回调返回 `true` 表示否决，只有 [`publish_vetoable`](bus.md#fn.publish_vetoable) 会读它；普通的 [`publish`](bus.md#fn.publish) 忽略返回值。

- 参数：
    - topic : `&str`
    - handler : `impl Fn(&str, &str) -> bool + Send + Sync + 'static,`
- 返回值类型：`Result<Subscription>`
- 对应槽位：[`bus_subscribe`](../cpp/crossmod.md#bus_subscribe)

### `integrations::bus::publish` {#fn.publish}

```rust
pub fn publish(topic: &str, payload: &str) -> Result<u32>
```

广播。返回实际运行了多少个订阅者，0 是正常结果，表示没有人在听。

- 参数：
    - topic : `&str`
    - payload : `&str`
- 返回值类型：`Result<u32>`
- 对应槽位：[`bus_publish`](../cpp/crossmod.md#bus_publish)

### `integrations::bus::publish_vetoable` {#fn.publish_vetoable}

```rust
pub fn publish_vetoable(topic: &str, payload: &str) -> Result<Vetoable>
```

广播，并收集否决位。

- 参数：
    - topic : `&str`
    - payload : `&str`
- 返回值类型：`Result<Vetoable>`
- 对应槽位：[`bus_publish_vetoable`](../cpp/crossmod.md#bus_publish_vetoable)

### `integrations::bus::subscriber_count` {#fn.subscriber_count}

```rust
pub fn subscriber_count(topic: &str) -> u32
```

这个主题当前有多少订阅者，所有模组加在一起。

用来在没人会读的时候，省掉拼装载荷的开销。

- 参数：
    - topic : `&str`
- 返回值类型：`u32`
- 对应槽位：[`bus_subscriber_count`](../cpp/crossmod.md#bus_subscriber_count)、[`bus_subscriber_count`](../cpp/crossmod.md#bus_subscriber_count)

## `Subscription` {#Subscription}

```rust
pub struct Subscription {
    // private fields
}
```

一个订阅。丢弃它就会取消订阅。

[`Subscription::forget`](bus.md#Subscription.forget) 让它一直存活到模组卸载，那时由宿主清掉。

- 实现的 trait：`Drop`、`Debug`

### `Subscription::id` {#Subscription.id}

```rust
pub fn id(&self) -> u64
```

返回宿主为此订阅分配的标识符。

- 返回值类型：`u64`

### `Subscription::topic` {#Subscription.topic}

```rust
pub fn topic(&self) -> &str
```

返回此订阅监听的主题。

- 返回值类型：`&str`

### `Subscription::forget` {#Subscription.forget}

```rust
pub fn forget(mut self)
```

保留订阅，直至宿主卸载此模组。调用此方法将跳过句柄析构时的退订操作。

## `Vetoable` {#Vetoable}

```rust
pub struct Vetoable {
    /// A subscriber cast a veto.
    pub vetoed: bool,
    /// How many subscribers really ran. There is no short circuit: even after a veto the
    /// later observers still receive it, so they see a consistent stream.
    pub delivered: u32,
}
```

一次可否决广播的结果。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`、`Eq`
