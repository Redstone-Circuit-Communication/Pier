# levilamina::integrations::ila · ILA 事件

iListenAttentively（ILA）注册的事件。需要启用 Cargo feature `ila`（别名 `lia`）。Pier 自己的事件名和监听器不依赖此 feature，也不要求安装 ILA。

## 函数 {#functions}

### `integrations::ila::events` {#fn.events}

```rust
pub fn events() -> Result<IlaEvents>
```

读取事件注册表快照。应在服务器完成启动后调用，重载模组后重新读取。没有 ILA 时快照不含 ILA 事件；宿主不支持枚举注册表则返回错误。

- 返回值类型：`Result<IlaEvents>`
- 对应槽位：[`list_events`](../cpp/events.md#list_events)

## `IlaEvents` {#IlaEvents}

```rust
pub struct IlaEvents {
    // private fields
}
```

ILA 事件 ID 的快照，也包含与 Pier 事件提供方重名的 ID。

- 实现的 trait：`Debug`、`Default`

### `IlaEvents::ids` {#IlaEvents.ids}

```rust
pub fn ids(&self) -> impl ExactSizeIterator<Item = &str>
```

按顺序列出完整的 ILA ID，同一个 ID 由多个事件源注册时只列一次。

- 返回值类型：`impl ExactSizeIterator<Item = &str>`

### `IlaEvents::subscribe_if_present` {#IlaEvents.subscribe_if_present}

```rust
pub fn subscribe_if_present(
        &self,
        id: &str,
        priority: Priority,
        handler: impl Fn(&mut Event<'_>) + Send + Sync + 'static,
    ) -> Result<Option<Listener>>
```

按完整的 `ila::` ID 订阅。快照里没有这个 ID 时直接返回 `Ok(None)`，不请求宿主订阅，也不记录可选依赖缺失的告警。保留返回的监听器才能持续接收事件。若有同名的裸 ID 则拒绝订阅：Pier 会先匹配事件提供方，可能发送不同的载荷；注册表也没有标明哪些裸 ID 属于事件提供方。

- 参数：
    - id : `&str`
    - priority : `Priority`
    - handler : `impl Fn(&mut Event<'_>) + Send + Sync + 'static`
- 返回值类型：`Result<Option<Listener>>`
- 对应槽位：[`subscribe_event`](../cpp/events.md#subscribe_event)
