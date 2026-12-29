# levilamina::integrations::script · 脚本事件

脚本事件：行为包的脚本从服务器听到的内容。

行为包在 `system.afterEvents.scriptEventReceive` 里读取。反方向没有对应的槽位：脚本执行模组注册的命令（[`crate::plugin::command`](command.md)），模组先核对命令的来源，再决定是否相信它的内容。

## 函数 {#functions}

### `integrations::script::send` {#fn.send}

```rust
pub fn send(id: &str, message: &str) -> Result<u32>
```

以服务器的身份触发脚本事件 `id`（例如 `mypack:hello`），附带文字 `message`。所有行为包的脚本都能听到，来源类型是 `Server`。

文字原样送达。`/scriptevent` 触发的是同一个事件，但不能代替这里：它会展开文字里的选择器，而且没有开启作弊时会被拒绝。

返回引擎里有多少个脚本事件监听者收到了它。脚本引擎整个只算一个监听者，所有脚本共用，所以大于 0 不代表有脚本订阅了。需要确认的 mod，让自己的行为包回一句。

# 错误
服务端存档还没起来，或者 `id` 没有命名空间。只能在服务器线程调用。

- 参数：
    - id : `&str`
    - message : `&str`
- 返回值类型：`Result<u32>`
