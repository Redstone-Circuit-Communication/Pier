# 常见问题

## 能用哪些语言写模组？

任何能从 DLL 导出 C 函数的语言。Rust、Go、Zig 和 C++ 是官方绑定；新绑定要做的事情，[加一门语言](adding-a-language.md)里列全了。

## Pier 更新后要重新编译模组吗？

ABI 变化时需要重新编译。例如 Pier 26.60.1 和 26.60.2 的 BDS 版本相同，但 ABI 不同。
请在切换版本前阅读[升级步骤](compatibility.md)。

## 死亡事件里怎么拿到凶手？

从 `MobDieEvent` 或 `PlayerDieEvent` 的伤害来源里拿：`attackerUid` 是负责的实体（投射物伤害时是射手），
`attacker` 在它还存在时描述它。详见[事件载荷](event-payloads.md#谁杀了谁)。

## Pier 能停掉卡死服务器的模组吗？

能点名并重启服务器，但不能只停掉那一个模组。模组跑在服务器自己的线程上，没有办法把线程从持有锁的代码里拽出来而不让那些锁一直被占着。
[看门狗](configuration.md#watchdog)会记下是哪个模组，然后结束进程，由守护程序重启。

## Pier 能在客户端用吗？

可以。请安装客户端压缩包并使用针对客户端编译的模组。[bridge](bridge.md) 仅支持服务端。

## 怎么判断功能是否可用？

使用对应的能力查询接口，例如用 `md_is_available()` 判断自定义维度是否可用。
即使某个包没有编入宿主，[ABI 槽位](abi.md)也会指向桩函数，不能靠指针是否为空来判断。

## LeviLamina 的 C++ 插件能调用 Pier 模组吗？

通过 [bridge](bridge.md)：一个头文件，让原生插件不用链接 Pier 就能按名字调用 Pier 模组注册的服务。
