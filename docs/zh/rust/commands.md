# 命令

## 原始文本

```rust
use levilamina::plugin::command::{self, CommandPermission};

command::register("hello", "Say hello", CommandPermission::Any, |inv| {
    let who = if inv.raw().is_empty() {
        inv.origin().name
    } else {
        inv.raw().to_owned()
    };
    inv.success(&format!("Hello, {who}!"));
})?;
```

`inv.raw()` 是 `/hello` 之后的全部内容，由你自己解析。

## 类型化 overload

把参数声明出来，引擎就会替你解析和补全，玩家在客户端能看到参数提示：

```rust
use levilamina::plugin::command::{self, CommandPermission, ParamType};

command::builder("plot", "Plot management", CommandPermission::Any)
    .overload(|o| {
        o.required("action", ParamType::String)
            .optional("target", ParamType::Player)
    })
    .register(|inv| {
        match inv.arg_str("action").unwrap_or("") {
            "claim" => inv.success("claimed"),
            "info" => inv.success("..."),
            _ => inv.error("unrecognized subcommand"),
        }
    })?;
```

`arg_str`、`arg_i64`、`arg_f64`、`arg_bool` 按名字取参数，`arg` 给出原始的 `NbtValue`。
没填的可选参数读出来是 `None`。

至少要有一个 overload。一个都没有的 builder 会被拒绝，并提示改用 `command::register`，
而不是丢下一个光秃秃的注册失败让人猜。

## 用派生宏定义类型化命令树（可选 feature）

在 pier-rs 上启用 macros feature，就能用结构体字段声明命令及其类型化参数。普通参数类型会自动识别；枚举字段使用 #[command(choices)]；无法识别的结构体字段会成为嵌套子命令。子命令词默认取字段名，也可以用 rename 修改。

~~~toml
[dependencies]
levilamina = { package = "pier-rs", version = "3", features = ["macros"] }
~~~

~~~rust
use levilamina::plugin::command::types;
use levilamina::{Command, CommandEnum};

#[derive(CommandEnum)]
enum Action {
    Claim,
    Info,
}

#[derive(Command)]
struct Rate {
    #[command(required)]
    score: i32,
}

#[derive(Command)]
#[command(name = "plot", description = "Plot management", permission = Any, terminal)]
struct Plot {
    #[command(choices)]
    action: Action,
    #[command(optional)]
    target: Option<types::Player>,
    rate: Rate,
}

Plot::register(|args, inv| {
    if let Some(rate) = args.rate {
        inv.success(&format!("rating: {}", rate.score));
    } else {
        match args.action {
            Action::Claim => inv.success("claimed"),
            Action::Info => inv.success("plot information"),
        }
    }
})?;
~~~

Plot::register 会生成 overload，并把参数解码成拥有所有权的结构体。嵌套结构体字段在生成的参数树中是可选分支；只有选择了对应分支才会有它的字段。terminal 选项还会注册父级路径本身。嵌套结构体也可单独使用 `#[command(terminal)]`（无需填写命令名），让该节点本身和它的子节点都可执行。内置的 types::Player 保存选择器匹配到的全部玩家，不是单个玩家。自定义结构体字段可用 #[command(subcommand)] 强制视为子命令；实现了 `plugin::command::CommandValue` 的自定义类型可用 `#[command(argument)]` 指定为参数。相同名称和取值的静态枚举在模组重载时可以安全地重复注册。

## 同一层的词用一个枚举

参数相同的并列子命令放进同一个枚举参数，而不是每个词一个 `text` 字面量。客户端把每个
overload 列成单独的一行：三个字面量看起来是三条互不相干的命令，一个枚举看起来是一条
带选项的命令，也就是 `/plot <menu|help|status>`：

```rust
command::register_enum("plot_simple", &[("menu", 0), ("help", 1), ("status", 2)])?;
command::builder("plot", "Plots", CommandPermission::Any)
    .overload(|o| o.required_enum("simple", ParamType::Enum, "plot_simple"))
    // 后面跟着自己参数的词才用字面量。
    .overload(|o| o.text("verb", "rate").required("score", ParamType::Int))
    .register(handler)?;
```

处理函数从承载它的那个参数里读这个词。每个词只注册一次；控制台通过所有权限检查，
它做不到的只是必须有玩家的事，这种命令要直接说明，而不是当成控制台没有权限来拒绝。
规则见 CONTRACT.md 6.1。

## 成功和失败是两条通道

```rust
inv.success("done");
inv.error("that plot is not yours");
```

客户端给它们不同的颜色，命令方块也读得出区别。**失败的命令不能走成功通道。**

## 注册是单向的

基岩版无法移除命令。你注册的命令活到服务器停止；模组被停用期间宿主把回调静音，
重新启用就恢复。

两个后果：

- 没有 `unregister`，也没有 drop 即注销的句柄。
- 在 `on_enable` 里注册必须能承受跑第二遍。同名重注册只是换回调，这部分本来就安全。

**改了形状**的重注册会被拒绝：基岩版的命令一旦建好就改不了。报错会说重启服务器
以采用新声明。

## origin 是名字，不是身份

```rust
let origin = inv.origin();
origin.name      // 玩家名，或者控制台
origin.kind      // CommandOriginType：0 是玩家，7 是专用服务器控制台
origin.at        // Option，控制台没有位置
```

权限判定用 `kind` 加上你自己的玩家表。名字会走显示名回退，所以它不是身份。
为什么这很要紧，见 [错误与日志](errors.md#身份)。
