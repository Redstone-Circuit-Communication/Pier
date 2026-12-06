# 事件

```rust
use levilamina::prelude::*;
use levilamina::plugin::event;

let listener = event::subscribe(names::PLAYER_CHAT, |ev| {
    let Ok(message) = ev.str_at("message") else { return };
    Logger::get().info(&format!("[chat] {message}"));
})?;
```

接住返回的 `Listener`；丢掉它就退订。

## 用常量，不要写字面量

`event::subscribe` 遇到未知或有歧义的 ID 会返回错误。使用 `names` 的常量可以在编译时发现拼写错误：

```rust
event::subscribe(names::PLAYER_CHAT, ...)     // 好
event::subscribe("PlayerChatEvent", ...)      // 能用，直到你哪天打错一个字母
```

每个常量都注明了这个事件能不能取消、载荷里有什么。`/pier events` 列出某个构建能解析的全部 id。

## 两类事件

**注册表事件**来自 LeviLamina，写全名 `ll::event::PlayerChatEvent`。唯一后缀也能解析，
但上游哪天加一个同名事件，后缀就有歧义了。

**合成事件**是 Pier 用原生 detour 造的，因为 LeviLamina 没有对应物。它们是裸名字，
比如 `BlockDestroyEvent`。一共 69 个，补的正是保护场景里要紧的那些缺口：
非玩家造成的方块破坏、爆炸、水流跨界、活塞伸进邻居地皮、跨界大箱子合并。

`names::ALL_SYNTHETIC` 是完整清单，方便做启动自检。

只监听 iListenAttentively 自己的事件时，开启 `ila`，等服务器启动完成后再取一次注册表快照。
同一份快照可用于多个订阅；服务器重载模组后重新获取。

```rust
use levilamina::{integrations::ila, prelude::*};

fn listen() -> Result<Option<Listener>> {
    ila::events()?.subscribe_if_present("ila::mc::RedstoneUpdateBeforeEvent", Priority::Normal, |ev| {
        Logger::get().info(ev.id());
    })
}
```

`Ok(None)` 表示快照里没有这个 ID，不会产生警告。记得保存返回的监听器。
要兼容没装 ILA 的服，可以直接订阅 Pier 的 `names::REDSTONE_UPDATE`，不需要任何 feature。

## 读载荷

载荷是 SNBT。类型化取值把「缺键」和「类型不符」分开，也把这两者和「值恰好是 0」分开：

```rust
let dim = ev.dim()?;                    // 宿主解析不出来时是 Err
let pos = ev.pos()?;                    // (x, y, z)
let who = ev.player();                  // Option<PlayerIdentity>
let n   = ev.i32_at("count")?;          // Err 里带键名和实际类型
let s   = ev.opt_str("reason");         // Option，用于「没有也没关系」
```

`ev.dim()` 会返回错误，这正是重点。一个把解析不到的维度读成 `0` 的土地保护模组，
会在主世界里拒绝、在别的所有地方放行，而且悄无声息。请处理那个错误——
**不知道的时候就拒绝**。

宿主在解析不了载荷的一部分时会注入 `_unresolved`。`ev.unresolved()` 返回那些字段名，
非空就说明载荷不完整。保护判定在这种时候应该拒绝，而不是猜。

## 取消

```rust
if should_block {
    ev.cancel()?;
}
```

`cancel()` 返回 `Result`，因为不是每个事件都能取消。不能取消的会说清楚，
并指出该拦哪一个：

```
event `PlayerStartDestroyBlockEvent` cannot be cancelled: emitted before origin only to
record who started mining which cell; use PlayerDestroyBlockEvent or BlockDestroyEvent
to block it
```

这里返回 `()` 会让保护模组以为自己拦住了。那种「以为」比崩溃更糟，因为崩溃看得见。

`Ok` 只表示取消位送达了宿主，不表示引擎停了。有几个钩点处在半更新状态，
宿主在那里根本不接受取消；适用的事件常量里写明了。

## 改载荷

```rust
ev.edit(|v| {
    v.insert("message", NbtValue::from("edited"));
});
```

只改一个字段时用 `ev.set("message", value)` 更省事。

写回是**差量**的：只有你真正碰过的键才写回去，所以两个模组挂同一个事件不会互相抹掉对方的修改。

## 让方块躲过爆炸

`ExplosionBlocksEvent` 在 `blocks` 里列出爆炸正要毁掉的方块。回复里可以用 `keep` 点名要拿掉的格子，
它是一个由 `[x, y, z]` 整数三元组组成的列表：

```rust
ev.set("keep", NbtValue::List(vec![
    NbtValue::List(vec![NbtValue::Int(10), NbtValue::Int(64), NbtValue::Int(-3)]),
]));
```

所有订阅者的格子合在一起保留，`cancel()` 的优先级高于它们。格子超过 16384 个时 `blocks` 为空、`truncated` 为 1，
决定不了的订阅者应当取消。

## 一次订一批

`Wiring` 把一批订阅攒起来，句柄也一起管：

```rust
let wiring = Wiring::new("my-mod")
    .on("chat", names::PLAYER_CHAT, |ev| { ... })
    .on("break", names::PLAYER_DESTROY_BLOCK, |ev| { ... })
    .at("explode", names::EXPLOSION, Priority::High, |ev| { ... })
    .arm()?;
```

`arm()` 是整体成败：任何一条订阅失败，它会把已经挂上的那些退订掉再返回错误。
**挂了一半的保护比没有更糟**——有些点拦得住有些拦不住，而且没人知道是哪些。
另一个选择是 `arm_lenient()`，适合可有可无的功能，失败的记录在 `failures()` 里。
