## 取消、动作与字段回写 {#reply}

先在控制台运行 `/pier events`，或用 [Go](go/events.md#ListEvents)、[Zig](zig/server.md#server.listEventsChecked)、[C++](cpp/events.md#list_events_checked)、[Rust](rust/event.md#fn.try_list) 枚举。若主机列出的 ID 含额外命名空间（如 `ll::event::player::PlayerChatEvent`），请复制运行时完整 ID。短名称只在后缀唯一时有效。枚举成功不保证钩子能安装，仍须检查订阅结果。

**选对阶段：** 拦截改模式用 `PlayerChangeGameModeEvent`，读取生效结果用 `PlayerModeChangedEvent`。阻止整次爆炸用 `ExplosionEvent`，只保护方块用 `ExplosionBlocksEvent`。字段后的 `?` 表示有条件出现，不是键名的一部分。表中只列主要键，读取前仍要检查 `partial`、`_unresolved` 和 `targetKnown`。

| 表中标记 | 写回的 SNBT 示例 | 边界 |
|---|---|---|
| 可取消 | `{cancelled:1b}` | `1b` 是字节。只对可取消的事件生效。只读通知应改拦截更早的事件。 |
| 可改 | `{message:"hello"}` | 只回写要修改的键。不要把 `_player`、`_source` 等补充数据写回引擎。 |
| `action` | `{action:"keep"}` | `PlayerKeepInventoryEvent` 仅保留本次死亡的背包，并不阻止死亡。`replace_stack` 还需 `replacement` 复合标签。 |
| `keep` | `{keep:[[1,64,2]]}` | `ExplosionBlocksEvent` 只保留指定坐标，取消优先。`truncated` 为 1 时不能把空列表当作没有受影响的方块。 |

跨维度时，在 `PlayerChangeDimensionEvent` 写 `to` 或完整的 `to_x`、`to_y`、`to_z`。`PlayerDimensionTransferEvent` 可拒绝最终准入，但不能更换维度，只有 `default_landing` 为真时能指定落点。`PlayerDimensionTransferAcceptedEvent` 不等于 `PlayerChangedDimensionEvent`。

## 四种语言订阅同一事件 {#subscribe}

下面的示例会**阻止所有玩家丢弃物品**，请仅在测试世界使用。初始化后在宿主允许的线程注册，优先级 `0` 最先、`4` 最后，默认 `2`。检查错误或空句柄，将监听器保存在模组实例里；禁用时退订，Rust 释放监听器即退订。C++ 示例假定已核对 ABI 和槽位，`PierStr` 按长度读取，写回函数和上下文只在回调期间有效，Zig 的 `ev.snbt` 也不能跨回调保留。
