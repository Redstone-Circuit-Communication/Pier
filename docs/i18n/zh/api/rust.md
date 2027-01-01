## eb5abf5884

>  Rust bindings for LeviLamina mods. Import [`prelude`] and use [`register_mod!`] to expose a mod.
>
>  [`game`] provides players, entities, items and worlds. [`plugin`] registers event listeners,
>  commands and interfaces. [`runtime`] provides lifecycle, host access, logging and scheduling.
>  [`integrations`] connects mods and optional backends. [`data`] contains value types and NBT.
>  The raw ABI is available through [`sys`].

为 LeviLamina 模组提供 Rust 绑定。导入 [`prelude`]，使用 [`register_mod!`] 导出模组入口。

[`game`] 提供玩家、实体、物品和世界接口。[`plugin`] 用于注册事件监听器、命令和界面。[`runtime`] 提供生命周期、宿主、日志和调度接口。[`integrations`] 用于连接其他模组和可选后端。[`data`] 提供值类型和 NBT。原始 ABI 位于 [`sys`]。

## 915f1c464a

> One `use levilamina::prelude::*;` brings in what writing a mod needs most.

一句 `use levilamina::prelude::*;` 就能引入写模组最常用的东西。

## 578d319cf7

>  Shared data types and structured values used throughout the binding.
>
>  [`types`] contains the common game and host value types; [`nbt`] owns SNBT parsing, writing,
>  and the host-backed binary conversion.

供所有 API 模块共用的数据类型和结构化值。

[`types`] 集中放置通用的游戏及宿主值类型；[`nbt`] 负责 SNBT 解析、写入，以及经宿主转换二进制 NBT。

## 8f6756107d

>  Game-facing APIs for blocks, entities, items, players, dimensions, and the world.
>
>  These modules describe game state and operations. Host lifecycle and cross-mod services live
>  under [`crate::runtime`] and [`crate::integrations`].

面向游戏状态的 API，涵盖方块、实体、物品、玩家、维度和世界。

这些模块描述游戏状态及其操作。宿主生命周期和跨模组服务分别位于 [`crate::runtime`] 与 [`crate::integrations`]。

## 301ce2b989

>  Synchronous engine decisions, frame timing, and reversible server settings.
>  Install listeners on the server thread. A callback runs on the engine thread that made the
>  call: use its borrowed operations and thread-safe state, and schedule other game work.

在服务端线程安装监听。同步引擎回调在发起调用的引擎线程执行，可使用回调借用的操作和线程安全的状态，其余游戏操作应调度到目标线程。本模块也提供整帧计时和可恢复的设置。

## f5f1d88e62

>  Selects a position, an empty result or native behavior at the engine lookup site.

在引擎选择随机区块时返回一个坐标、空结果或原版选择方式。

## b730695308

>  Borrows the chunk's storage after spawning and before its random tick reads.

在刷怪回调完成后、随机刻读取方块前借用当前区块的存储。

## 28b17afea5

>  Parks matching queue entries and rechecks them on chunk loads and view changes.
>  Releasing the hook restores parked entries to surviving publishers.

暂存回调选中的发布队列条目，在区块加载和视图变化时重新检查。释放监听会将节点放回仍然存活的发布器。

## 0c91490c1a

>  Sends the original packet once to the selected subclients. Unclassifiable players use native routing.

将原始数据包一次发送给选中的子客户端。遇到无法分类的玩家时使用原版广播。

## a9e871063e

>  Selects validated weak-player snapshots for engine callers when the callback returns true.

回调返回 true 时，引擎使用每次访问时都校验弱引用的玩家快照。

## 4757a87a42

>  Return false to skip an unnecessary native waypoint group update.

返回 false 可跳过不必要的原版路标组更新。

## 0d3118ea56

>  Answers for each player whether the others are on their locator bar.
>
>  The rule `playerWaypoints` is one for the whole server. Returning `false` here takes the
>  other players off this one bar, and `true` puts them on it. Waypoints a script added stay.

逐个玩家决定其他玩家是否出现在他的定位栏上。

规则 `playerWaypoints` 对整个服务器只有一个值。这里返回 `false`，就把其他玩家从这一个玩家的定位栏上去掉；返回 `true` 就放上去。脚本添加的路标不受影响。

## e3d8bb98f1

>  Selects the texture and visibility of each updated waypoint.

为每个正在更新的路标选择纹理和可见性。

## 6cb66168a8

>  Return true to suppress a native pair action. An explicitly run action is never run twice.

返回 true 会跳过原版配对操作。回调显式执行过的操作只执行一次。

## eca3d3ca0e

>  Reads both entry limits from this engine build.

读取当前引擎中的两种区块缓存容量。

## 38d04dd294

>  Reads the async worker pool's current backlog threshold.

读取异步工作池的积压等待阈值。

## 9f8c2c1d01

>  Applies positive entry limits to both chunk caches until the guard is released.

在守卫释放前，将两种区块缓存的条目上限设为指定正整数。

## bccfb5f5cf

>  Sets the async worker backlog threshold until the guard is released. Zero is valid.

在守卫释放前设置异步工作池的等待阈值，可设为零。

## 435dfb6bb4

>  Lists entity trackers across saved maps; an empty world returns an empty list.

列出存档地图中的实体追踪器。没有记录时返回空列表。

## 2ff8f92b2d

>  Removes this actor's trackers from one map, or from all maps when map is None.

移除指定实体在给定地图上的追踪器。地图为 None 时遍历所有地图。

## 754ef6367b

>  Filters both push overloads. Return true to run the engine implementation.

过滤向量和实体两种推挤。返回 true 允许引擎继续执行。

## d2a4c4414c

>  Looks up a visibility fraction before ray tracing and records the answer on a miss.
>  Return None for native evaluation. Fractions outside zero through one are ignored.

在射线计算前查询可见比例缓存，未命中时记录原版结果。返回 None 或零到一以外的数值会执行原版计算。

## c2a8a9c55f

>  Retains the circuit associations for which the callback returns true.

在待更新电路的关联表中保留回调返回 true 的条目。

## f5ed7c959f

>  Returns true to defer a policy update to the end of the outer player network batch.
>  Each deferred policy runs once; calls outside the batch retain their original timing.

返回 true 将该排序策略的更新延迟到最外层玩家网络批次末尾。每个延迟策略执行一次，批次外仍在原时机执行。

## 3b757b6c41

>  Observes whole server frames, including work before, between and after world ticks.

观察整个服务端帧，包括世界刻之前、多个世界刻之间以及最后一刻之后的工作。

## 3d179010f3

>  A native pair action with an optional isolated sent-position entry.

一次原生定位配对操作，可借用单独的已发送位置记录。

## aea7e74b9a

>  Identity of the sender that owns these cached pairs.

拥有这些配对缓存的发送器标识。

## 32f5f8fb79

>  Viewer and observed actor IDs, in that order.

依次返回观察者和被观察实体的 ID。

## 4e3e513561

>  Viewer and observed dimensions. The second is absent without observed data.

观察者和被观察者所在的维度。缺少被观察者记录时第二项为空。

## 6d9f0790f9

>  Whether the observed player is a spectator, if its record exists.

返回被观察者的旁观状态。缺少记录时为空。

## c04bad9d7f

>  Whether the observed record contains a current position.

被观察者记录是否含有当前位置。

## 7ec60015dd

>  Whether the engine would send a position for the supplied previous entry.

按给定的上一条记录，询问引擎是否需要发送位置更新。

## e4ece3f963

>  Runs the native action once and returns its updated isolated record.

执行一次原版操作并返回隔离窗口中的新记录。

## 860e76bc3d

>  A chunk source and its random generator, borrowed for one lookup.

借用一次查找所用的区块源和原生随机生成器。

## b82625e8be

>  Source identity. Discard cached identities when the level closes.

区块源的标识。世界关闭时应清除缓存的标识。

## c68780addd

>  Number of keys in the live map.

当前区块映射的键数。

## f376c254f8

>  Whether the source contains no keys.

当前区块映射是否为空。

## 6617dbf391

>  Draws an index from the engine's random generator; an empty map consumes nothing.

用原生随机生成器抽取索引。空映射不会消耗随机数。

## 608929a7c8

>  Copies the live key set, without retaining native chunk references.

复制当前坐标键，不持有原生区块引用。

## 40c8f23fc1

>  The random tick loop's seed, vertical extent, and prefetch operation for one chunk.

随机刻循环使用的种子、垂直范围，以及针对本区块的预取操作。

## 2dd61723bf

>  Current seed. Reading it does not advance the engine generator.

读取当前种子，保持引擎生成器的位置。

## a060f6f79d

>  Number of subchunks through the highest nonempty layer.

从底部到最高非空层的子区块数。

## c187bf8968

>  Current positive random tick speed.

当前正值随机刻速度。

## 47a7fdeafc

>  Prefetches up to 256 (subchunk, local index) pairs; invalid indices are skipped.

预取最多 256 组子区块和局部索引。跳过越界索引。

## 8e11cccece

>  A waypoint and its engine texture bands, borrowed during the style callback.

在样式回调中借用当前路标及其原生纹理区间。

## af37dd5400

>  ID of the viewing player.

观察者的玩家 ID。

## ce5f37119b

>  Distance from the viewer to the waypoint.

观察者到路标的距离。

## a1adf17f8f

>  Engine-calculated visibility for this viewer.

引擎为该观察者计算的路标可见性。

## c63fae5e83

>  Iterates bands in native selection order.

按原版选择顺序遍历纹理区间。

## cea9178cee

>  Owns one interception point. Release it to resume native behavior.

持有一个引擎介入点。释放后恢复原版行为。

## 15c46267df

>  Releases the registration. A callback already in progress may finish.

释放注册。已开始的回调可以执行完毕。

## 1e32ea4b43

>  Holds one exclusive engine setting and restores its previous value when released.

独占一项引擎设置，释放时恢复之前的值。

## 6ebf1295f2

>  Restores the owned setting. Fails if another writer changed it or the pool disappeared.

恢复设置。如果有其他写入者改动了它，或工作池已消失，则返回错误。

## 50fce5041d

>  A horizontal chunk position in the source dimension.

区块源所在维度中的水平区块坐标。

## b8f08ea90f

>  What the engine should return from its random chunk lookup.

引擎随机区块查找应返回的结果。

## 59bde1c9d7

>  Current availability of a published chunk in the player's view source.

发布队列中的区块在玩家视图中的可用状态。

## 7a0e7bd449

>  One publisher queue entry considered for parking or restoration.

发布器正在检查是否应暂存或恢复的一条队列记录。

## 2b3b81e68c

>  One candidate subclient for an entity packet broadcast. The excluded player is never offered.

某实体广播的一个候选子客户端。原调用明确排除的玩家不会进入回调。

## 8145b67629

>  A request from the engine to count active players or visit players in one dimension.

引擎请求统计活跃玩家，或遍历某维度的玩家。

## 96c4482e24

>  A check of the vanilla locator bar's player waypoint group.

原版定位栏对玩家路标组的一次检查。

## f26b3a8536

>  A waypoint texture band; the upper distance is exclusive.

路标的一个纹理距离区间，上界不包含在区间内。

## cb1d6708d4

>  A texture choice and visibility override. The host dirties changed fields only.

纹理及可见性的选择。宿主只标记实际改变的字段。

## c3f4794ca0

>  Previous position recorded for a particular viewer and observed player.

指定观察者与被观察者之间记录的上一次位置。

## 914048ea03

>  The pair and lifecycle notifications of a locator sender.

定位发送器的玩家配对与生命周期通知。

## 7a3447dae5

>  The two entry limits used by the dedicated server's chunk caches.

专用服务器上两种区块缓存的条目上限。

## 838c62a993

>  One saved map and its tracked actor.

一个存档地图标识及其追踪的实体。

## 5e54aeb49f

>  The two native push overloads. Actor IDs are valid for mobs as well as players.

原生推挤的两个重载。实体 ID 同时适用于生物与玩家。

## d1fc7475a7

>  Coordinates and bounds of one native exposure query.

原生可见比例查询的坐标和包围盒。

## fb4afe32b9

>  An association visited for a pending circuit update.

处理待更新电路时访问的一条组件关联。

## 4f5f6d96b9

>  A boundary inside one server Minecraft update, including catch-up ticks.

一次服务端 Minecraft 更新中的边界，包括追赶进度时执行的世界刻。

## d6e5f5594f

>  The identity, boundary and monotonic timestamp of a server update.

服务端更新的标识、阶段及单调时间戳。

## e8afb558a3

>  APIs for communicating with other mods and optional host capabilities.
>
>  Use [`service`] for request/reply contracts, [`bus`] for notifications, and [`lane`] for
>  versioned high-throughput exchanges. [`script`] speaks to the scripts of behavior packs. The
>  remaining modules expose host-backed persistence, economy, and native interop.

与其他模组通信，以及使用宿主可选能力的接口。

请求与答复式的契约用 [`service`]，通知用 [`bus`]，带版本的高吞吐交换用 [`lane`]。[`script`] 向行为包的脚本说话。其余子模块提供由宿主支持的持久化、经济和原生互操作。

## 068cc429d5

>  Mod-author features that register behavior with the host.
>
>  This includes [`event`] listeners, [`command`] registration, [`gui`] forms, [`packet`] hooks,
>  and client-only input APIs.

向宿主注册行为的模组开发 API。

包括 [`event`] 监听器、[`command`] 注册、[`gui`] 表单、[`packet`] 拦截器和仅客户端可用的输入 API。

## 5c83a228db

>  Mod lifecycle and host services that are independent of game state.
>
>  [`context::ModContext`] is supplied to a mod during loading; [`host::Host`] and
>  [`server::Server`] provide access to process and server state. Logging, errors, registration,
>  and task identifiers are re-exported here from the private runtime implementation.

与游戏状态无关的模组生命周期和宿主服务。

加载时宿主会提供 [`context::ModContext`]；[`host::Host`] 和 [`server::Server`] 分别访问进程级与服务器级状态。日志、错误、注册入口和任务 ID 从私有 runtime 实现统一再导出。

## 43b54a9dc7

>  A lightweight handle to this mod's host logger.

本模组在宿主中的轻量日志句柄。

## 88f2cf254a

>  Returns a logger handle for this mod.

获取本模组的日志句柄。

## 55b23e0d6c

>  Sends `msg` to the host logger at `level`.

按 `level` 指定的级别将 `msg` 写入宿主日志。

## 45b15f53f8

>  Logs `msg` at [`LogLevel::Fatal`].

以 [`LogLevel::Fatal`] 级别记录 `msg`。

## 02bde6e8b8

>  Logs `msg` at [`LogLevel::Error`].

以 [`LogLevel::Error`] 级别记录 `msg`。

## 19f626e97f

>  Logs `msg` at [`LogLevel::Warn`].

以 [`LogLevel::Warn`] 级别记录 `msg`。

## 6d247c2a31

>  Logs `msg` at [`LogLevel::Info`].

以 [`LogLevel::Info`] 级别记录 `msg`。

## 9512bc1dec

>  Logs `msg` at [`LogLevel::Debug`].

以 [`LogLevel::Debug`] 级别记录 `msg`。

## 330cfedfba

>  Logs `msg` at [`LogLevel::Trace`].

以 [`LogLevel::Trace`] 级别记录 `msg`。

## 41e708231b

>  The context handed to a mod's lifecycle callbacks.
>
>  It carries no state of its own, since the real state lives in `RUNTIME`. It exists to
>  give the facades one common entry point, and to make a signature such as
>  `on_load(ctx)` read sensibly.

交给模组生命周期回调的上下文。

它自己不带任何状态，真正的状态在 `RUNTIME` 里。它的存在是为了给各个门面一个共同的入口，也让 `on_load(ctx)` 这样的签名读起来自然。

## 776fabf964

>  Returns the logger associated with this mod.

获取与本模组关联的日志记录器。

## daee979f98

>  Capabilities at the host and system level: the run stage, scheduling, executing
>  commands and the protocol version.

宿主和系统层面的能力：运行阶段、调度、执行命令和协议版本。

## 83324e7f7c

>  The packet facade.

数据包门面。

## d046aa325c

>  The world facade.

世界门面。

## 5ed0dac114

>  Server runtime control: freezing and warping ticks, and performance sampling.

服务器运行时的控制：冻结和加速刻，以及性能采样。

## d7c050b430

>  Whether the host was built for the client target.
>
>  Rarely needed, since a mod loaded onto the wrong target is refused by the host during
>  the handshake. It exists so that one source can make a small behavioral distinction
>  between the two targets without a compile-time feature.

宿主是不是为客户端目标构建的。

很少需要用到：模组被加载到错误的目标上时，宿主会在握手时拒绝它。它的用处是让同一份源码不靠编译期特性，就能在两个目标之间做一点行为上的区分。

## 3768d270b5

>  The ABI version and table length of the host. For diagnostics: reporting that a pier is
>  too old for a feature only tells someone how far to upgrade when these two numbers come
>  with it.

宿主的 ABI 版本和表长。用于诊断：报告「pier 太旧，不支持某个功能」时，附上这两个数，看的人才知道要升级到什么程度。

## 1181cc65f3

>  One Pier mod.
>
>  `Send` is what makes `ModSlot<T>`, a `Mutex<Option<T>>`, genuinely `Sync`: a lifecycle
>  callback may be entered on a different thread, since the host allows `unload` and a
>  cross-mod service call to come from another thread.

一个 Pier 模组。

`Send` 让 `ModSlot<T>`（一个 `Mutex<Option<T>>`）真正满足 `Sync`：生命周期回调可能在另一个线程上进入，因为宿主允许 `unload` 和跨模组的服务调用来自别的线程。

## ed543cab54

>  Load. An `Err` makes the host treat loading as failed and roll back, with the teardown
>  steps running as usual.

加载。返回 `Err` 时，宿主把这次加载视为失败并回滚，拆除的步骤照常运行。

## 3310bf98dc

>  Called when the host enables the mod. The default implementation does nothing.
>  Returning `Err` reports the lifecycle callback as failed to the host.

宿主启用模组时调用。默认实现不执行操作。返回 `Err` 会向宿主报告启用失败。

## 1026ac5af6

>  Called when the host disables the mod. The default implementation does nothing.
>  Returning `Err` reports the lifecycle callback as failed to the host.

宿主禁用模组时调用。默认实现不执行操作。返回 `Err` 会向宿主报告禁用失败。

## 79a4011323

>  Called before the mod instance is dropped. The default implementation does nothing.
>  Returning `Err` reports the lifecycle callback as failed to the host.

销毁模组实例前调用。默认实现不执行操作。返回 `Err` 会向宿主报告卸载回调失败。

## 350fd54a15

>  The ticket of a scheduled task.

一个定时任务的票据。

## 3af323f71a

>  Returns whether this ID refers to a scheduled task rather than [`TaskId::NONE`].

判断此 ID 是否指向已调度的任务。[`TaskId::NONE`] 返回 `false`。

## d7dc11c975

>  Returns the underlying host task ID.

返回宿主分配的原始任务 ID。

## d0c9380d10

>  Why one ABI call failed. The message is meant for a human and can go straight into a
>  log.

一次 ABI 调用失败的原因。消息是写给人看的，可以直接记进日志。

## b7c0019c5a

>  Creates an error by formatting `msg` into its human-readable message.

将 `msg` 格式化为人类可读的消息并创建错误。

## d72db0ba5e

>  The crate-wide result type, using [`Error`] for failures.

本库通用的结果类型，失败时返回 [`Error`]。

## 91522ed55c

>  Mirrors `ll::io::LogLevel`. The values are part of the ABI.

对应 `ll::io::LogLevel`。取值属于 ABI。

## a46008241d

>  Generates the `pier_main_v3` entry point. Written once per mod.
>
>  ```ignore
>  struct MyMod;
>  impl LeviMod for MyMod { /* ... */ }
>  levilamina::register_mod!(MyMod);
>  ```

生成 `pier_main_v3` 入口。每个插件调用一次，例如 `levilamina::register_mod!(MyMod);`。

## 9120af6e55

>  Players: addressed by selector and resolved again on every call.
>
>  # Only an xuid may be used as a key
>
>  When `PlayerSel::Name` matches no account name on the host side it falls back to the display
>  name, which another mod can change. A player setting their display name to the account name of
>  an offline player redirects every by-name call onto themselves. Permission, economy and
>  ownership decisions all use [`Player::by_xuid`]; see the module documentation of [`crate::game::selector`].
>
>  # A player is an actor too
>
>  [`Player::as_entity`] goes through `player_resolve` for an `ActorUniqueID`, after which the
>  whole of [`crate::game::entity::Entity`] applies. The two APIs are complementary: player-specific
>  things such as inventory, ability bits, titles and kicking are here, and actor-general ones such
>  as health, teleporting and tags are there.

玩家由选择器寻址，并在每次调用时重新解析。

# 只能用 xuid 作为身份键

当 `PlayerSel::Name` 在宿主侧找不到账户名时，会退回到可被其他模组修改的显示名。玩家把显示名改成某个离线玩家的账户名，就能把所有按名称进行的调用重定向到自己。权限、经济和所有权判断都使用 [`Player::by_xuid`]；原因见 [`crate::game::selector`] 的模块说明。

# 玩家也是实体

[`Player::as_entity`] 通过 `player_resolve` 获取 `ActorUniqueID`，随后即可使用完整的 [`crate::game::entity::Entity`] API。两组 API 互为补充：库存、能力位、称号和踢出等玩家专属功能在这里，生命值、传送和标签等实体通用功能则在实体 API 中。

## 674670c8ad

>  The name of a dimension in command text, for `execute in <sel> run ...`.
>
>  The three vanilla dimensions have fixed names. The name of a custom dimension, with an
>  id of 3 or above, comes from [`crate::game::dimensions::list`], so that branch crosses the
>  ABI once and is slower than the three vanilla ones.
>
>  A `None` means the dimension has no usable selector: the id is negative, or it was
>  never registered.
>  `dim.to_string()` must not be used as a fallback: `execute in 3` is not a valid command,
>  the assembled command fails on the engine side, and the failure message shows nothing
>  about the cause being here.

命令文本中使用的维度名称，例如 `execute in <sel> run ...`。

三个原版维度使用固定名称。自定义维度（ID 大于等于 3）的名称来自 [`crate::game::dimensions::list`]，因此会多经过一次 ABI 调用，速度也慢于原版维度分支。

返回 `None` 表示该维度没有可用的选择器：ID 为负数，或维度尚未注册。
不能用 `dim.to_string()` 作为回退：`execute in 3` 不是有效命令，最终只会让引擎侧组装的命令失败，而且错误信息也无法说明问题出在这里。

## 5728b33325

>  One player. It holds a selector and no pointer.

一名玩家。它只存着选择器，不存指针。

## 1f7d9ccb52

>  By name. This goes through the display-name fallback, so identity uses
>  [`Player::by_xuid`].

按名字指定。这会经过显示名的回退，所以认人要用 [`Player::by_xuid`]。

## f932bf9597

>  By xuid: unique, unforgeable and unchangeable by the player.

按 xuid 指定：唯一，伪造不了，玩家自己也改不了。

## 602229dcb7

>  Creates a player selector from the engine UUID.

使用引擎 UUID 创建玩家选择器。

## 039cc36ab5

>  Creates a player handle from an existing selector.

使用已有的选择器创建玩家句柄。

## 7d97ec91d7

>  Returns the selector used by this player handle.

返回此玩家句柄使用的选择器。

## cdc58c947d

>  The list of online players.
>
>  The host sends one SNBT record per player. Invalid records are skipped with a warning.
>  An empty list can also mean that the player API is unavailable.

在线玩家列表。

宿主为每个玩家发送一条 SNBT 记录。解析失败的记录会被跳过并记一条警告。玩家接口不可用时也会返回空列表。

## 9f16382f4c

>  Sends one message to every online player.

给每个在线玩家发送一条消息。

## e0fe60b987

>  Whether this selector currently matches an online player.

判断此选择器当前是否匹配一名在线玩家。

## 80678c1a30

>  Uses it as an actor, giving the full set of [`Entity`] capabilities.

把玩家当作实体使用，获得 [`Entity`] 的全部能力。

## 03d7657c1a

>  Reads a `PIER_PPROP_*` numeric property.

读取一个 `PIER_PPROP_*` 数值属性。

## 3da275aabf

>  Writes a `PIER_PPROP_*` numeric property. Only the ones marked (S) are writable.

写入一个 `PIER_PPROP_*` 数值属性。只有标着 (S) 的才能写。

## fd067f62d7

>  Reads a `PIER_PSTR_*` string property.

读取一个 `PIER_PSTR_*` 字符串属性。

## 9d9abb9b16

>  The position of the last death. Never having died gives `Ok(None)`, since the host
>  sends an empty string.

上一次死亡的位置。从来没死过时返回 `Ok(None)`，因为宿主给的是空字符串。

## 91411ad37e

>  Returns the player game mode.

返回玩家的游戏模式。

## 2d137ae50f

>  Returns the player permission level.

返回玩家的权限等级。

## 918a32602b

>  Sets the player experience level.

设置玩家的经验等级。

## c736695361

>  The experience bar progress, from 0 to 1.

经验条的进度，从 0 到 1。

## e1325bfadf

>  Sets the player hunger value.

设置玩家的饥饿值。

## bd1fc6f786

>  Sets the player saturation value.

设置玩家的饱和度。

## f1e58e7b72

>  Sets the player exhaustion value.

设置玩家的消耗度。

## 80c9b9f9cc

>  The position. It goes through a dedicated slot rather than a property number, because
>  one call gives all three axes plus the dimension, while a player may have moved between
>  three separate property calls.

位置。它走的是专用的槽位，没有用属性编号：一次调用就拿到三个坐标和维度，分三次读属性的话，玩家可能在两次调用之间移动了。

## 837ff10ef4

>  The network status in detail.

详细的网络状态。

## 3fed960b81

>  The connection id of this player, the same number a packet interceptor sees.
>
>  A 0 means offline or no network identity available. On the ABI 0 is not a valid
>  connection id, so this reports it truthfully as an `Err` rather than handing over a 0.

这名玩家的连接 id，和数据包拦截器看到的是同一个数。

0 表示不在线，或者拿不到网络标识。在 ABI 上 0 不是有效的连接 id，所以这里如实地把它报告成 `Err`，不交出一个 0。

## 6a90b2fd17

>  Sends the client a simulation time multiplier. Send 1.0 to restore normal time.
>  Flight speed is a separate floating-point player ability.

向此客户端发送模拟时间倍率。传入 1.0 恢复正常速度。飞行速度是独立的浮点型玩家能力。

## 6ffb568306

>  Disconnects the player with the supplied reason.

断开玩家连接，并发送给定原因。

## 0f7800a5d5

>  Runs `cmd` with this player's permissions and returns the command output. Server thread only.
>
>  `@s` selects the player and relative coordinates use the player's position. One leading
>  slash is accepted. LeviLamina executes this call directly through its command registrar.
>  The `ExecutingCommandEvent` and `ExecutedCommandEvent` listeners observe player input
>  through the server command dispatcher. They do not receive calls to this method.
>
>  Returns an error if the host lacks the operation, the player or level is unavailable,
>  or the command fails. Command failures include the output returned by the engine.

在服务器线程以该玩家的权限运行 `cmd`，返回命令输出。

`@s` 选中该玩家，相对坐标以玩家位置为准。命令开头可以带一个斜杠。这个方法直接调用 LeviLamina 的命令注册器。`ExecutingCommandEvent` 和 `ExecutedCommandEvent` 监听服务器从玩家输入接收的命令，调用这个方法时不会触发它们。

宿主缺少此接口、找不到玩家或世界、命令执行失败时返回错误。执行失败的错误信息包含引擎返回的输出。

## aa23d8220c

>  Locks or frees one group of the player's own inputs, as `/inputpermission` does.
>
>  The server keeps the lock and tells the client. An input that two locked groups share,
>  such as jumping in [`InputGroup::Jump`] and [`InputGroup::Movement`], stays locked until
>  both are free.

锁住或放开玩家自己的一组输入，效果与 `/inputpermission` 相同。

锁由服务器保管，并告知客户端。两组输入都包含的动作，例如 [`InputGroup::Jump`] 和 [`InputGroup::Movement`] 都包含跳跃，要等两组都放开才会放开。

## c772e77a8a

>  Whether this group of inputs is locked for the player.

这个玩家的这组输入是否被锁住。

## bcb331f8d6

>  Sets the player game mode.

设置玩家的游戏模式。

## e2fc461deb

>  Teleports. A custom dimension, with an id of 3 or above, goes through here too, and
>  when the dimension bridge cannot build a matching instance the host fails rather than
>  dropping the person into a mismatched dimension.

传送。id 为 3 及以上的自定义维度也走这里；维度桥接构造不出对得上的实例时，宿主会让调用失败，不会把人丢进一个对不上的维度。

## 3f43e74ab8

>  Sets one ability bit.
>
>  Passing a boolean ability where a floating-point one belongs raises no error and is
>  simply written under the other interpretation, so [`Ability::is_float`] stops it first.

设置一个能力位。

在浮点类的能力上传布尔值不会报错，只会按另一种解释写进去，所以 [`Ability::is_float`] 会先把它拦下来。

## b72a3079f6

>  Sets an ability bit by index, for when the host is newer than this layer and has extra
>  bits.

按下标设置能力位，用于宿主比这一层新、多出了能力位的情况。

## 6f41c19622

>  Returns whether the player is currently permitted to use the given ability.

判断玩家当前是否获准使用指定能力。

## 4ccb4a7c6e

>  Sets the player permission level.

设置玩家的权限等级。

## 1fa8da56dd

>  Wakes a sleeping player; an `Err` when the player is not asleep.

唤醒正在睡觉的玩家；玩家没在睡觉时返回 `Err`。

## 608313e8f8

>  Adds food exhaustion, which the engine turns into lost saturation and hunger.

增加食物消耗值，引擎会把它换算成饱和度和饥饿值的损失。

## e14763e346

>  Feeds the player the food value of an item, given as item SNBT.

按一个物品（以物品 SNBT 给出）的食物值让玩家进食。

## 97d36e715d

>  Selects a hotbar slot by its zero-based index.

根据从零开始的索引选择快捷栏槽位。

## 2acd1885d3

>  Gives the player a copy of the item snapshot.

将物品快照的副本交给玩家。

## 60dcfe214f

>  Sets the player respawn point in the specified dimension.

在指定维度设置玩家的重生点。

## feb4fa4295

>  Removes a personal respawn point so normal world spawn selection applies.

删除个人重生点，让重生位置回到世界的常规选择。

## f5072a179d

>  Restores an exact personal bed, anchor, or command spawn from [`Self::personal_spawn_pos`].

恢复由 [`Self::personal_spawn_pos`] 读出的精确个人重生点（床、重生锚或命令设置的）。

## 7f66f98fe4

>  Checks that temporary UI slots are empty and no external container is open.
>  Does not close a container, discard a cursor item, or modify any slot.

检查临时 UI 槽位为空且没有打开外部容器。
 不会关闭容器、丢弃光标上的物品或修改任何槽位。

## 330d73898e

>  Checks whether this host provides the player-state checkpoint operations.

检查此宿主是否提供玩家状态检查点的操作。

## 93c0ccd96a

>  Checks that the engine is no longer suspending this player's saves for a transfer.

检查引擎是否已不再因维度转移而暂停此玩家的存档。

## 75fe702b19

>  Checks that the server can checkpoint this authenticated player without mutating the saved record.

检查服务器能否为这名已认证玩家做检查点，而不改动已保存的记录。

## 7dda1df46c

>  Persists this player and verifies an existing actor tag in the saved player record.
>  Server thread only. A refusal leaves the caller responsible for any pending write.

保存此玩家，并在已保存的玩家记录里核对一个已有的实体标签。
 只能在服务器线程调用。被拒绝时，挂起的写入由调用方负责。

## ff58f20a13

>  Adds the specified amount of experience points.

增加指定数量的经验点数。

## d72de592d4

>  Adds the specified number of experience levels.

增加指定的经验等级数。

## e14193d523

>  Sets the chunk-view radius requested for this player.

设置为此玩家请求的区块可视半径。

## 84ecf5d8ff

>  Sets the seed used for this player's enchantment offers.

设置为此玩家生成附魔选项时使用的种子。

## 135b4b7e32

>  Plays the emote identified by its animation piece ID.

按动作片段 ID 播放表情动作。

## fe01a14145

>  Requests that the client receive its visible chunks again.

请求向客户端重新发送当前可见的区块。

## edaf5d509d

>  Opens the player inventory on the client.

在客户端打开玩家物品栏。

## 1c082b3e93

>  Mounts the player on the specified vehicle entity.

让玩家骑上指定的载具实体。

## d81c1ad449

>  Dismounts the player from the current vehicle.

让玩家离开当前载具。

## 3e39dc5e66

>  Makes the player attack the target entity.

让玩家攻击目标实体。

## c24ca7b2b9

>  Makes the player interact with the target entity.

让玩家与目标实体交互。

## 6eec913d80

>  Drops the item snapshot, optionally using the engine's randomized drop behavior.

掉落物品快照，可选用引擎的随机抛出方式。

## 03f7ab5f36

>  A per-player sidebar. `lines` runs from top to bottom.

只对这名玩家显示的侧边栏。`lines` 从上到下排列。

## 6273b04b38

>  Clears this player's sidebar for the named objective.

清除此玩家侧边栏中指定的记分项。

## e25b863b83

>  Sends `msg` to the player using the default text packet type.
>
>  Returns an error if the player is offline or the host cannot send the message.

使用默认文本数据包向玩家发送 `msg`。玩家离线或宿主无法发送消息时返回错误。

## 59f7c9f3bc

>  Sends one with a given `TextPacketType`.

按指定的 `TextPacketType` 发送一条消息。

## 1a73114681

>  Sends one title.
>
>  It goes through a real `SetTitlePacket` and not an assembled `/title` command, which
>  would paste the text into a command line verbatim and turn a plot whose name contains a
>  quote or an `@e` into a command injection.
>
>  A given `times` sends a Times packet first so the timing is definite, and omitting it
>  reuses the durations the client stored last. The three durations cannot be given in
>  part, a combination the host refuses outright.

发送一个标题。

它通过真正的 `SetTitlePacket` 发送，没有拼 `/title` 命令：拼命令会把文本原样塞进命令行，名字里带引号或者 `@e` 的地皮就成了一次命令注入。

给了 `times` 时会先发一个 Times 包，计时是确定的；省略它则沿用客户端上一次存下的时长。三个时长不能只给一部分，那样的组合宿主会直接拒绝。

## 57a664bf2e

>  Sets the player's main title, reusing the client's current title timings.

设置玩家的主标题，沿用客户端当前的标题显示时间。

## ab8fd883e0

>  Sets the player's subtitle, reusing the client's current title timings.

设置玩家的副标题，沿用客户端当前的标题显示时间。

## 1a8fcb034c

>  Sets the player's action-bar text, reusing the client's current title timings.

设置玩家的动作栏文字，沿用客户端当前的标题显示时间。

## 5e33d33406

>  Clears the player's current title and subtitle.

清除玩家当前的主标题和副标题。

## 71b6425b73

>  Spawns a particle for this one player only.
>
>  Unlike `World::spawn_particle`, nobody else sees it, since that one broadcasts across
>  the whole dimension. Something like a selection highlight has to use this one, otherwise
>  the whole server sees it.

只为这一名玩家生成粒子。

`World::spawn_particle` 会向整个维度广播，这个则只有这名玩家看得到。选区高亮这类东西必须用这个，否则全服务器都看得到。

## 8cb670e647

>  Pushes a raw packet onto the connection of this player.
>
>  An escape hatch: `body` is the wire format of the current game version and has to
>  follow every version change, which is the caller's responsibility. A named entry point
>  is preferred wherever one exists.

把一个原始数据包推到这名玩家的连接上。

这是一个逃生口：`body` 是当前游戏版本的线上格式，每次版本变化都要跟着改，这由调用方负责。有命名的接口时，请优先用那些。

## fa76fef9db

>  Shows `block` (an id such as `"minecraft:barrier"`) at `x y z` of the player's dimension
>  to this player alone, or the real block again with `None`. The world and every other
>  player keep the real block. The client keeps what it was shown until that block changes
>  or its chunk is sent again, so a caller that moves a shown block restores the old place.

只对这个玩家，在他所在维度的 `x y z` 处显示 `block`（如 `"minecraft:barrier"` 这样的 id），传 `None` 则重新显示真实方块。
 世界本身和其他玩家看到的仍是真实方块。客户端会一直显示收到的方块，直到那个方块变化或所在区块被重新发送，
 所以挪动显示位置的调用方要把旧位置恢复回来。

## ca7cfd640f

>  Returns a handle to the player's main inventory.

返回玩家主物品栏的句柄。

## 4128d09593

>  Returns a handle to the player's ender chest storage.

返回玩家末影箱的存储句柄。

## d93720b31a

>  Returns a handle to the player's armor slots.

返回玩家盔甲槽的句柄。

## 20bad933d4

>  Returns a handle to the player's one-slot off-hand container.

返回玩家单槽副手容器的句柄。

## abeae426ae

>  The item in the off hand. An empty hand gives the air item and is not an error.

副手里的物品。空手给出的是空气物品，不算错误。

## bc742ab839

>  Writes the off hand. Remember [`Container::refresh`] afterwards, otherwise the client
>  keeps showing the old item.

写入副手。之后记得调用 [`Container::refresh`]，否则客户端会一直显示旧的物品。

## 027a4ebd10

>  Formats the selected inventory item's saved NBT for chat, preserving the original tag types.

按聊天栏样式显示当前选中物品的存档 NBT，保留原始标签类型。

## 6eb6ea0359

>  Saves the selected inventory item as little-endian NBT on the server thread.

在服务端线程上把选中的物品保存成小端 NBT。

## 3af217a10d

>  The item in hand.

手里拿着的物品。

## 29edb71f32

>  One inventory slot.

物品栏的某一格。

## 76920dc1d8

>  Replaces one inventory slot with `item`.
>
>  Call [`Container::refresh`] after writing if the client must immediately see the change.

使用 `item` 替换一个物品栏槽位的内容。若客户端需要立即显示改动，写入后调用 [`Container::refresh`]。

## c6ced66d40

>  Exchanges two main inventory slots on the server. Call [`Container::refresh`] to update the client.
>  Identical slot indices succeed. An invalid slot or a client-side player returns an error.

在服务端交换主库存中的两个槽位。调用 [`Container::refresh`] 将结果同步给客户端。两个下标相同时成功。槽位无效或玩家来自客户端世界时返回错误。

## 171225f345

>  Sends a normal two-slot swap transaction for the local player on a client host.
>  Equal items need no packet. A dedicated host, a different player or an invalid slot returns an error.

在客户端宿主上为本地玩家发送普通的双槽交换事务。物品相同时无需发包。专用服务器、另一个玩家或无效槽位均返回错误。

## 03fdd5d449

>  The full equipment set. For the `slot` numbering see [`crate::data::types::EquipSlot`].

完整的装备集合。`slot` 的编号见 [`crate::data::types::EquipSlot`]。

## be99440f5c

>  How many ticks of cooldown one item has left.
>
>  On the ABI a -1 means both not on cooldown and the player being offline. It is handed
>  over unchanged and stated rather than guessed at on the caller's behalf
>  (contract §5.2). Telling them apart starts with
>  [`Player::is_online`].

某个物品的冷却还剩多少刻。

在 ABI 上，-1 同时表示不在冷却中和玩家不在线。这里原样交出，并把这一点写明，不替调用方去猜（契约 §5.2）。要区分这两种情况，先调用 [`Player::is_online`]。

## 311e20e83b

>  Starts using `item` in the main hand for `duration_ticks` game ticks.

在主手中开始使用 `item`，持续 `duration_ticks` 个游戏刻。

## c6a523f932

>  Releases the item the player is currently using.

松开玩家当前正在使用的物品。

## 59707beae2

>  Starts an item cooldown for `ticks` game ticks.
>
>  Returns an error if the player is offline or the host does not recognize `item_name`.

为物品设置持续 `ticks` 个游戏刻的冷却。玩家离线或宿主无法识别 `item_name` 时返回错误。

## ff8155b615

>  The account name.

账号名。

## 9343f3295c

>  `address:port`. IPv6 has the same shape, so it must not be split on the last colon.

`地址:端口`。IPv6 也是这个形状，所以不能按最后一个冒号去切分。

## cd8eb05691

>  Returns the expected respawn location as SNBT with fields `x`, `y`, `z` and `dim`.
>  A player without a personal spawn uses the world spawn. See [`Player::has_respawn_position`].

以含 `x`、`y`、`z`、`dim` 字段的 SNBT 返回预计重生位置。玩家未设置个人重生点时返回世界出生点。参见 [`Player::has_respawn_position`]。

## 5af55fbce2

>  The name shown above the head, which can be changed. An identity decision uses
>  [`Player::xuid`].

显示在头顶上的名字，可以被修改。认人要用 [`Player::xuid`]。

## 60268ba6ec

>  The experience level.

经验等级。

## c724d24084

>  The progress of the experience bar, from 0 to 1. It is not the accumulated experience.

经验条的进度，从 0 到 1。它表示的并非累计的经验值。

## eb3d492f7a

>  The saturation; hunger only starts dropping once it is spent.

饱和度；它耗尽以后饥饿值才开始下降。

## acdf7a0ca2

>  The exhaustion; filling one unit costs a point of saturation.

消耗度；每攒满一个单位，扣掉一点饱和度。

## 52bfa53b9d

>  How much experience remains to the next level.

距离下一级还差多少经验。

## 6a14e2bfe7

>  The `score` pseudo-objective of the scoreboard, not any custom objective.

计分板上的 `score` 伪计分项，和任何自定义的计分项无关。

## 25afff51f0

>  The view distance the client requested, in chunks.

客户端请求的视距，单位是区块。

## 6c6b0f5d70

>  The value of `BuildPlatform`, not an operating system name.

`BuildPlatform` 的值，并非操作系统的名字。

## 18633b6064

>  The facing: 0 is south, 1 west, 2 north and 3 east.

朝向：0 南，1 西，2 北，3 东。

## 19b37d7656

>  The round-trip latency in milliseconds. For the detail see [`Player::network_status`].

往返延迟，单位毫秒。详细情况见 [`Player::network_status`]。

## e5594d4356

>  Listed as an operator in `permissions.json`. Not the same thing as
>  [`Player::permission_level`], which can change at runtime.

在 `permissions.json` 里被列为管理员。它和 [`Player::permission_level`] 是两回事，后者在运行时可能改变。

## dfac2d4613

>  Returns whether the player's feet are inside an ongoing village raid in the current dimension.

判断玩家的脚下位置是否落在当前维度一场进行中的村庄袭击范围内。

## d2491bc7d4

>  Currently inside the invulnerability frames after taking damage.

正处在受伤后的无敌帧里。

## bb78af420c

>  Returns whether the active item is using the spyglass animation.

返回玩家当前使用的物品是否正在播放望远镜使用动画。

## 40f98dd298

>  Returns whether a personal respawn position is set.

返回玩家是否设置了个人重生点。

## d2f55c91d7

>  Has died at least once in this save.

在这个存档里至少死过一次。

## 0cfd8aeda7

>  The client has finished joining. On the client build an ability write is refused until
>  then; a dedicated server takes it at any time. A simulated player has no client and
>  always answers true.

客户端已经完成进入。客户端构建在此之前拒绝写能力；专用服务器任何时候都接受写入。模拟玩家没有客户端，总是回答 true。

## 154505e5cb

>  The item in the selected hotbar slot, as item SNBT.

快捷栏中选中的那一格里的物品，物品 SNBT 形式。

## ba50ae1dc6

>  The device model the client reported when it connected.

客户端连接时报告的设备型号。

## d6edd299ce

>  Exact personal respawn point as SNBT `{dim,x,y,z,bx,by,bz}`. Empty if unset.

精确的个人重生点，SNBT 形式 `{dim,x,y,z,bx,by,bz}`；未设置时为空。

## 8e80b1ee30

>  Changes only the mode displayed by this client. `None` restores its authoritative mode and abilities.

仅改变此客户端显示的游戏模式。传入 `None` 恢复服务端模式并同步能力。

## d9c4905f8b

>  Sends the current server-side ability layers and permissions to this client.

向此客户端同步玩家当前在服务端的能力层和权限。

## 455805e5b2

>  Shows this viewer a client-only copy of `source`, including its skin, equipment and position.

向观察者显示仅在其客户端存在的玩家替身，沿用来源玩家的皮肤、装备和位置。

## d38f8f9a3e

>  How to point at a player.

怎样指定一名玩家。

## 3dae13b718

>  Creates a selector by name. Name selectors may match a mutable display name.

按名称创建选择器。名称可能匹配玩家可更改的显示名。

## 3a348814e4

>  Creates a selector by XUID, the preferred key for persistent player identity.

按 XUID 创建选择器。持久保存玩家身份时优先使用此标识。

## 8bae08e5ae

>  Creates a selector by UUID in its canonical string form.

使用标准字符串格式的 UUID 创建选择器。

## 49dec52213

>  The underlying `kind` value, 0, 1 or 2, aligned with `abi.h`.

底层的 `kind` 值，0、1 或 2，和 `abi.h` 对齐。

## ada5f36d02

>  Returns the name, XUID, or UUID stored in this selector.

返回选择器中保存的名称、XUID 或 UUID。

## 03084bdd8d

>  Whether this selector is a reliable identity, meaning an xuid or a uuid.
>
>  A permission, economy or ownership decision receiving `false` should take care; see
>  the module documentation.

这个选择器是不是可靠的身份，也就是 xuid 或 uuid。

权限、经济或归属的判断拿到 `false` 时要当心；见模块文档。

## 602a69fd92

>  An emptiness check: an empty selector resolves to nobody, and finding that early beats
>  seeing an inexplicable `false` at the call site.

检查是否为空：空的选择器解析不到任何人，早点发现，好过在调用处看到一个莫名其妙的 `false`。

## 68ab8a37cf

>  One entry `list_players` reports.
>
>  `dimension` and `pos` are `Option` and not bare values. The host omits those keys when
>  the level is not ready, or while that player is midway through a dimension change, and
>  filling them with 0 would say they are at the origin of the overworld. The land
>  protection bypass contract §5.1 records has exactly that shape: an event in a custom
>  dimension could not read `dim`, the consumer wrote `unwrap_or(0)`, and everything was
>  allowed as the overworld.
>
>  A caller that wants a fallback writes `.unwrap_or(0)` itself, and is then the one
>  answerable for that default.

`list_players` 报告的一项。

`dimension` 和 `pos` 是 `Option`，没有用裸值。世界还没就绪，或者这名玩家正在换维度时，宿主会省略这两个键，而填 0 就等于说他在主世界的原点。契约 §5.1 记录的领地保护绕过就是这个形状：自定义维度里的一个事件读不到 `dim`，使用方写了 `unwrap_or(0)`，结果一切都被当成主世界放行了。

想要默认值的调用方自己写 `.unwrap_or(0)`，这个默认值的后果也由它自己负责。

## 461fc9902f

>  Builds a stable selector from an xuid. An empty xuid, on an offline-mode server, falls
>  back to the name and says so, so a caller knows the key is unreliable.

用 xuid 构造一个稳定的选择器。离线模式的服务器上 xuid 为空，这时退回到名字，并且会表明这一点，调用方由此知道这个键靠不住。

## 32b43e90b0

>  A client-only player model. Dropping the handle removes the replica from the viewer's world.

客户端玩家模型。释放句柄会从观察者的世界中移除替身。

## 8ad9b2b557

>  Removes the replica now. Can be retried when the host reports a failure.

立即移除替身。宿主报告失败时可重试。

## 83f2cca6bb

>  The network status of a player, from `PIER_PSTR_NETWORK_STATUS`.

一名玩家的网络状态，取自 `PIER_PSTR_NETWORK_STATUS`。

## 29379ae316

>  Actors: everything addressed by an `ActorUniqueID`, players included.
>
>  # An id is an identity and not a pointer
>
>  An [`Entity`] holds one `i64`. The host looks the live table up again on every call, so
>  an `Entity` value can be kept across ticks: once the actor dies a call returns `Err`
>  rather than jumping into freed memory. The cost is one lookup per call, so a hot path
>  caches the result itself.
>
>  # A player passes through here to use actor capabilities
>
>  `Player::as_entity()` goes through `player_resolve` for the id. The reverse does not
>  hold: an actor id is not necessarily a player, and there is no slot resolving an id back
>  into a selector.

实体：所有用 `ActorUniqueID` 指定的东西，玩家也包括在内。

**id 是身份，不是指针**

一个 [`Entity`] 只存一个 `i64`。宿主每次调用都重新查一遍活动实体表，所以 `Entity` 值可以跨刻保存：实体死掉以后，调用返回 `Err`，不会跳进已经释放的内存。代价是每次调用一次查找，所以热路径要自己缓存结果。

**玩家要经过这里才能用实体的能力**

`Player::as_entity()` 经 `player_resolve` 取得 id。反过来不成立：一个实体 id 不一定是玩家，也没有槽位能把 id 解析回选择器。

## 28f3dcf33c

>  One actor. A zero-cost wrapper around an `ActorUniqueID`.

一个实体。`ActorUniqueID` 的零开销包装。

## 2d046a96ff

>  Formats this actor's saved NBT for chat. Pass `&[]` for the whole tag.

按聊天栏样式显示实体的存档 NBT。传入 `&[]` 显示整个标签。

## 965cefc493

>  Creates a handle for a runtime actor identifier without checking that it is loaded.

按运行时实体 ID 创建句柄，创建时不检查该实体是否已加载。

## b0d2b59eeb

>  Returns the runtime actor identifier.

返回运行时实体 ID。

## 8290d4e735

>  Enumerates live actors. A `dim` of `None` spans every dimension.
>
>  This slot has no failure bit and reports nothing while the level is not ready, so an
>  empty table means either that the dimension holds no actor or that the level has not
>  come up, and a caller tells them apart with `Host::gaming_status()`.

列出活着的实体。`dim` 为 `None` 时覆盖所有维度。

这个槽位没有失败位，世界没就绪时什么都不报告，所以表为空，既可能是这个维度里没有实体，也可能是世界还没起来；调用方用 `Host::gaming_status()` 区分两者。

## f863b3fbff

>  Whether this id still points at a live actor.
>
>  The criterion is whether the type name can be read: every actor that resolves has one,
>  and one that does not makes `actor_get_str` return false.

这个 id 是否仍然指向一个活着的实体。

判断依据是能不能读到类型名：每个能解析到的实体都有类型名，解析不到的会让 `actor_get_str` 返回 false。

## fdc25525b4

>  Saves the live actor directly to little-endian NBT on the server thread, without an SNBT conversion.

在服务端线程上将实体直接保存为小端 NBT，不经 SNBT 转换。

## 9a80e8a832

>  Reads the current actor save data as an NBT compound.

以 NBT 复合标签读取实体当前的存档数据。

## 969e331364

>  Reads a `PIER_APROP_*` numeric property.

读取一个 `PIER_APROP_*` 数值属性。

## 867d460fa8

>  Reads a `PIER_ASTR_*` string property.

读取一个 `PIER_ASTR_*` 字符串属性。

## ac96f429b5

>  The position, from `Actor::getPosition`. For the feet coordinate of a player see
>  [`Entity::feet_pos`].

位置，取自 `Actor::getPosition`。玩家的脚下坐标见 [`Entity::feet_pos`]。

## 2eea84e82d

>  Returns the actor position at its feet in world coordinates.

返回实体脚部的世界坐标。

## 8202f1211d

>  Returns the actor head position in world coordinates.

返回实体头部的世界坐标。

## a291faba38

>  Returns the actor velocity as `(x, y, z)` components.

以 `(x, y, z)` 分量返回实体速度。

## 0fb0a93df1

>  The unit vector of the line of sight.

视线方向的单位向量。

## 4404769c8f

>  `(pitch, yaw)`.

`(pitch, yaw)`，即俯仰角和偏航角。

## 38a51fc579

>  Kills this entity.

杀死此实体。

## 2b0b245096

>  Removes this entity without applying the kill action.

直接移除此实体，跳过击杀操作。

## 7cd4779a7f

>  Removes all status effects from this entity.

移除此实体的所有状态效果。

## 4346559044

>  Stops this entity from burning.

熄灭此实体身上的火。

## 0521d696f3

>  Dismounts every passenger riding this entity.

让骑乘此实体的所有乘客下车。

## 35b9fea60e

>  Restores the specified amount of health.

恢复指定数量的生命值。

## 9baa550fd6

>  Applies the specified amount of ordinary damage.

造成指定数值的普通伤害。

## 4a3622180c

>  Applies fire damage without setting a burn duration.

造成火焰伤害，不设置燃烧时长。

## cb6869ad9e

>  Sets how long this entity burns, in seconds.

按秒设置实体的燃烧时长。

## 86181fc8a2

>  Teleports elsewhere within the same dimension.

在同一个维度内传送到别处。

## ada9bc3fa6

>  Teleports into a given dimension. A custom dimension, with an id of 3 or above, goes
>  through here too. A cross-dimension move can be asynchronous; `Ok` acknowledges
>  submission. Re-resolve the actor and read its actual dimension and position to confirm arrival.

传送到指定维度。自定义维度（id 为 3 及以上）也走这里。跨维度移动可能是异步的，
 `Ok` 只表示已提交。要确认到达，请重新解析实体并读取它实际所在的维度和位置。

## 4d6827eb1a

>  Puts a projectile to rest in the block its `StuckToBlockPos` names, the way an arrow or a
>  trident rests that has hit it. `pos` is where it rests and `hit` the point it struck, both
>  in world coordinates within that block.
>
>  One spawned from a saved one is pushed out of its block and falls. Call this in the same
>  tick as [`World::spawn_entity_nbt`](crate::World::spawn_entity_nbt) and it stays. Nothing
>  of the hit happens again.
>
>  # Errors
>  The actor is not a projectile or is moving, a point lies outside the block, or the block
>  is air or not loaded.

让弹射物停在它的 `StuckToBlockPos` 所指的方块上，就像箭或三叉戟射中之后停在那里一样。`pos` 是它停的位置，`hit` 是它击中的点，都是世界坐标，都要在那个方块之内。

由存档数据生成的弹射物会被挤出方块，然后掉落。在 [`World::spawn_entity_nbt`](crate::World::spawn_entity_nbt) 的同一刻调用它，弹射物就留在原位。击中时发生的事不会再发生一次。

# Errors
这个实体不是弹射物或者正在运动，有一个点在方块之外，或者那个方块是空气、没有加载。

## 6bf7149550

>  Sets the entity rotation using pitch and yaw angles.

通过俯仰角和偏航角设置实体朝向。

## 320bf1c88d

>  The tags the entity carries, the ones `/tag` lists.

实体带有的标签，也就是 `/tag` 列出的那些。

## 29f586bc39

>  The id of the entity's owner, or -1 when it has none.

实体主人的 id，没有主人时为 -1。

## 28660f29ee

>  Sets whether this entity is sitting.

设置实体是否坐下。

## 102914a589

>  Mounts this entity on `vehicle`; `force` mounts it where the vehicle has no free seat.

让这个实体骑上 `vehicle`；`force` 为真时即使载具没有空位也会骑上。

## 59e551df04

>  The current, minimum, maximum and default value of one attribute, by a name such as
>  `"minecraft:health"` or `"minecraft:movement"`.

按名字（例如 `"minecraft:health"` 或 `"minecraft:movement"`）读取一个属性的当前值、最小值、最大值和默认值。

## 6ccd07209c

>  Sets the current value of a named attribute, such as `minecraft:health`.

设置指定属性的当前值，例如 `minecraft:health`。

## c3caee44e3

>  Sets the maximum value of a named attribute.

设置指定属性的最大值。

## 78bd1c8994

>  Sets the default value of a named attribute.

设置指定属性的默认值。

## 959a9e23b0

>  The names of the attributes the entity has, of the ones the attribute calls can name.

这个实体拥有的属性的名字，限于属性相关调用能叫出名字的那些。

## 02b2ec9926

>  Replaces the entity velocity with the supplied `(x, y, z)` components.

使用给定的 `(x, y, z)` 分量替换实体速度。

## 2650aa75be

>  Adds an impulse with the supplied `(x, y, z)` components.

按给定的 `(x, y, z)` 分量向实体施加冲量。

## f82196fe00

>  Sets the text displayed above the entity.

设置实体上方显示的名称。

## a8374bb1f7

>  Shows or hides the name tag above the entity.

显示或隐藏实体上方的名称标签。

## fd0ecd05b1

>  Sets the line below the name tag. Returns an error if the entity has no score field.

设置实体名称下方的计分文本。实体没有计分字段时返回错误。

## cf4f5c8b86

>  Adds a tag and reports whether the tag set changed.

添加标签，并返回标签集合是否发生变化。

## cf25664c22

>  Removes a tag and reports whether the tag set changed.

移除标签，并返回标签集合是否发生变化。

## 59476e43cd

>  Returns whether the entity currently has the given tag.

判断实体当前是否具有指定标签。

## 59a7d09731

>  Adds one status effect.

添加一个状态效果。

## d4117794ec

>  Removes the named status effect from the entity.

移除实体身上指定的状态效果。

## 17dd0ee35a

>  Reads the current value of one attribute, named as `minecraft:health` is.

读取一个属性的当前值，属性名的写法和 `minecraft:health` 一样。

## 59b067f1ab

>  Sets the entity variant value used by its type.

设置此实体类型使用的变种值。

## 4cc7a981aa

>  Sets the entity mark-variant value used by its type.

设置此实体类型使用的花纹变种值。

## 256bf096d9

>  Marks the entity as persistent so it is not removed by normal despawn rules.

将实体标为持久存在，使其免于常规自然消失。

## ac99680b2c

>  Sets whether the entity is invisible.

设置实体是否隐形。

## c6e3dc7823

>  Sets whether the entity is sneaking.

设置实体是否潜行。

## ee759806e8

>  Sets the numeric skin identifier in the entity metadata.

设置实体元数据中的数值皮肤 ID。

## b4c7c24910

>  Sets the entity strength value used by its type.

设置此实体类型使用的力量值。

## 5090decb1f

>  Sets this entity's current target.

设置此实体的当前目标。

## 8a15f02a1b

>  Sets the owning entity.

设置拥有此实体的实体。

## 7debea5563

>  Sets the entity holding this entity's leash.

设置牵引此实体的拴绳持有者。

## 8ed5d915cf

>  Runs a named entity event defined by the entity type.

运行实体类型定义的指定名称的实体事件。

## a4bbace764

>  The name shown above the head.

显示在头顶上的名字。

## 6065ece933

>  The line below the name, or an error if the entity has no score field.

读取名称下方的计分文本。实体没有计分字段时返回错误。

## 03fe650716

>  The name after profanity filtering.

经过脏话过滤以后的名字。

## ccd98129de

>  The current movement speed, in blocks per tick.

当前的移动速度，单位是方块每刻。

## c8704e0dfe

>  How many blocks the current fall has covered, used to compute fall damage on landing.

这一次下落已经落了多少格，着地时用来计算摔落伤害。

## 3122862ce6

>  The size scale, where 1.0 is the original size.

体型缩放，1.0 是原始大小。

## 131f635f4f

>  The `variant` data value, whose meaning differs per actor kind.

`variant` 数据值，含义随实体种类而不同。

## 02c20c8180

>  The `mark_variant` data value, a different numbering from [`Entity::variant`].

`mark_variant` 数据值，编号和 [`Entity::variant`] 是两套。

## e34b057b78

>  How many ticks of the death animation have played.

死亡动画已经播放了多少刻。

## 70c517d88b

>  It is not despawned for being too far from a player.

不会因为离玩家太远而被清除。

## d1bb1dbc8b

>  Returns whether the entity has reached full freezing strength in powder snow.

返回实体在细雪中的冻结程度是否已达到上限。

## fd994a1d8f

>  In the breeding state.

处在繁殖状态。

## 20ec535f95

>  Holding a totem of undying in a hand or the off hand.

主手或副手拿着不死图腾。

## 157ad474c3

>  The engine's actor type number, whose bits tell a mob, a monster and an animal apart.

引擎的实体类型编号，它的位可以区分生物、怪物和动物。

## b44dd794ab

>  Whether the spawner classified this actor as a surface mob.

刷怪器是否将该实体归为地表生物。

## fc9e030fb6

>  The vehicle being ridden. Riding nothing gives `Ok(None)` and only a missing slot is
>  an `Err`.

正在骑乘的载具。什么都没骑时返回 `Ok(None)`，只有缺少槽位才是 `Err`。

## bea4241b02

>  Returns the first passenger reported for this actor, or `None` if it has no passenger.

返回引擎报告的第一名乘客。没有乘客时返回 `None`。

## 5c806e9083

>  Returns the actor's owner, or `None` when the host reports no owner.

返回实体的所有者。宿主报告没有所有者时返回 `None`。

## e729ce4fd4

>  Returns the actor's current attack target, or `None` when it has no target.

返回实体的当前攻击目标。没有目标时返回 `None`。

## 59a35ee35b

>  The distance between two actors. The host returns a failure across dimensions.

两个实体之间的距离。跨维度时宿主返回失败。

## e2ee1d15b2

>  The bounding box.

碰撞箱。

## 6438121ec1

>  Clones one to a given position.

在指定的位置复制出一个。

## 5b31981024

>  Reads the item equipped in `slot`. An empty slot is returned as an air item.

读取 `slot` 中装备的物品。空槽返回空气物品。

## 16aa80c2db

>  Replaces the item equipped in `slot`.
>
>  Returns an error if the actor no longer exists or the item data is rejected.

替换 `slot` 中装备的物品。实体已消失或物品数据被拒绝时返回错误。

## 37fad71a78

>  Every status effect on it.

身上的全部状态效果。

## c78e18f7fe

>  Reads one bit of `ActorFlags`.
>
>  On the ABI this slot collapses the actor being gone and the bit being false into the
>  same `false`, the shape contract §5.2 opposes. That signature is already released, so
>  this only states it truthfully.
>  Call [`Entity::exists`] first when the two must be told apart.

读取 `ActorFlags` 的一位。

在 ABI 上，这个槽位把「实体不在了」和「这一位为 false」合成了同一个 `false`，这正是契约 §5.2 反对的形状。这个签名已经发布，所以这里只是如实写明。需要区分两者时，先调用 [`Entity::exists`]。

## bff92d4043

>  Sets one `ActorFlags` bit by its numeric index.
>
>  The host rejects an unknown or read-only flag and an actor that no longer exists.

按数值索引设置 `ActorFlags` 中的一位。标志未知、只读或实体已消失时，宿主会拒绝写入。

## a4ce03e46b

>  Traces this actor's line of sight. A hit includes its exact position and either
>  the actor ID or the block cell, face and name. A miss returns `RayHit::None`.

沿实体视线投射射线。命中时返回精确坐标以及实体 ID 或方块坐标、面和名称；未命中返回 `RayHit::None`。

## 8c9ddcfb5a

>  Traces the same ray as [`Entity::trace_ray`], including the exact block cell and face.

与 [`Entity::trace_ray`] 投射同一条射线，包含准确的方块格和命中面。

## b4eedaa096

>  Traces through liquid materials to the first block behind them. Set `include_actors`
>  to also consider actors along the ray. Returns `RayHit::None` on a miss.

穿过液体材质寻找后方的第一个方块。将 `include_actors` 设为真还会检测沿途的实体。未命中返回 `RayHit::None`。

## 5272cad18d

>  One status effect.

一个状态效果。

## 70c44c5bb3

>  The axis-aligned bounding box of an actor.

实体的轴对齐碰撞箱。

## 8506c3ca44

>  One entry `list_actors` reports.

`list_actors` 报告的一项。

## 8d7c305240

>  The world: reads and writes at the level layer, covering time, weather, difficulty,
>  game rules, biomes and chunks.
>
>  The boundary with [`crate::runtime::host`] is whether something speaks about the host or the
>  world. The server stage, scheduling and executing a command belong to the host and hold
>  for another game; time, weather and chunks belong to the world.
>
>  The switches of the level itself are here, changing things inside the world is in
>  `edit`, and assembling commands is in `commands`.

世界 API：在关卡层读取和写入时间、天气、难度、游戏规则、生物群系及区块。

[`crate::runtime::host`] 与 [`crate::game::world`] 的边界在于它们描述的对象：服务器阶段、任务调度和执行命令属于宿主，在其他游戏中也成立；时间、天气和区块则属于世界。

关卡本身的开关在这里；改变世界内容的操作在 `edit`，组装命令的操作在 `commands`。

## 558279aaa8

>  Cuts a cuboid along y into slices, each within [`MAX_FILL_VOLUME`].
>
>  Along y rather than along the longest edge: the cost of a `/fill` lies mostly in how
>  many chunks it spans, and the cells of one y column are necessarily in the same chunk.

把一个长方体沿 y 切成若干片，每一片都在 [`MAX_FILL_VOLUME`] 以内。

沿 y 切，不沿最长的边切：`/fill` 的开销主要在于跨了多少个区块，而同一个 y 列上的格子一定在同一个区块里。

## 29e3b186bf

>  Whether the name of a ticking area is valid.
>
>  The engine accepts `A-Z a-z 0-9 _` only. A name containing a space or a non-ASCII
>  character makes `/tickingarea add` parse the name as the next argument, and the error
>  it reports has nothing to do with the name.

常加载区域的名字是否合法。

引擎只接受 `A-Z a-z 0-9 _`。名字里有空格或非 ASCII 字符时，`/tickingarea add` 会把名字解析成下一个参数，报出来的错误和名字毫无关系。

## 7f074fe781

>  A zero-sized handle to the current server world. It does not own or extend the world lifetime.

当前服务端世界的零大小句柄。世界由宿主管理，句柄不会延长其生命周期。

## 7e88220d62

>  Returns a handle to the current server world.

返回当前服务端世界的句柄。

## 60d3927fbe

>  Returns the current world time in engine ticks.

以游戏刻返回当前世界时间。

## e715d7c152

>  Sets the world time in engine ticks.

按游戏刻设置世界时间。

## f64d3bf21e

>  Sets the world weather.

设置世界天气。

## 8d001ce445

>  Sets the level and the remaining duration, in ticks, of rain and of lightning
>  individually.
>
>  Finer than [`World::set_weather`], which has three settings, this can do light rain for
>  three minutes.

分别设置降雨和闪电的强度，以及各自剩余的持续时间（单位刻）。

比只有三档的 [`World::set_weather`] 更细，可以做到「下三分钟的小雨」。

## cdb2c8bd10

>  Returns the current world difficulty.

返回当前世界难度。

## bc82ddef4e

>  Sets the world difficulty.

设置世界难度。

## 9703e99bf4

>  Returns the world seed.

返回世界种子。

## 3753e5b719

>  Reads one game rule. An unrecognized rule name is an `Err` and not some default value.

读取一条游戏规则。规则名认不出来时返回 `Err`，不会给某个默认值。

## da594440ce

>  Sets a game rule, named in any case, for the server and its clients.
>
>  The value is `true` or `false`, a number, or a word the rule has for one of its numbers,
>  as `playerWaypoints` has `off` and `everyone`; which one is up to the rule.

设置一条游戏规则，对服务器和所有客户端生效，规则名不分大小写。

值可以是 `true` 或 `false`、一个数字，或者规则给某个数字起的名字，例如 `playerWaypoints` 有 `off` 和 `everyone`；接受哪一种由规则决定。

## e46a62f962

>  Returns the world's default spawn block coordinate.

返回世界默认出生点的方块坐标。

## 5e7d726543

>  Sets the world's default spawn block coordinate.

设置世界默认出生点的方块坐标。

## dacfbe73b6

>  Saves to disk immediately.

立即保存到磁盘。

## 67a88b734a

>  Returns the current player counts used by the world sleep check.

返回世界判定能否跳过夜晚时使用的各项玩家人数。

## ff1072b387

>  Returns the biome identifier at a block coordinate in the given dimension.

返回指定维度中一个方块坐标处的生物群系标识符。

## 8675caac51

>  Sets the biome of a region, column by column.
>
>  It takes no y. `setBiome3d` works per y while Bedrock stores a biome per column, and
>  taking a y would suggest layers can be set separately. It returns how many columns were
>  set, and 0 means none were, because the chunks are not loaded or the biome name is
>  unrecognized, rather than being set with nothing changing.

按列设置一片区域的生物群系。

不接收 y。`setBiome3d` 按 y 设置，而基岩版按列存储生物群系，接收 y 会让人以为可以分层设置。返回设置了多少列；返回 0 表示一列都没设置，原因是区块没加载或者生物群系名认不出来，不会出现设置了却没有变化的情况。

## 1a1e9e8b3e

>  The villages in one dimension, and `Err` for a host without the villages slot, which
>  an empty list would hide.

一个维度里的村庄；宿主没有 villages 槽位时返回 `Err`，空列表会把这一点掩盖掉。

## 02a206d77a

> use try_villages: this answers an empty list when the host has no villages slot

请用 `try_villages`：宿主没有 villages 槽位时，这个函数回答的是空列表

## 5c3cd24e7f

>  The villages in one dimension, and an empty list when the host cannot list them.

一个维度里的村庄；宿主列不出来时返回空列表。

## f1f230144e

>  The hardcoded generation areas in the loaded chunks within a radius.
>
>  Only loaded chunks are examined, since a read-only query should not force chunks to
>  load. An empty result therefore means either that there are none nearby or that the
>  nearby chunks are not loaded; a host without the slot is an `Err`.

一个半径内已加载区块里的硬编码生成区。

只检查已加载的区块，因为只读查询不应该强制加载区块。所以结果为空，可能是附近没有，也可能是附近的区块没加载；宿主没有这个槽位时返回 `Err`。

## a664a0e1aa

> use try_structures_near: this answers an empty list when the host has no structures slot

请用 `try_structures_near`：宿主没有 structures 槽位时，这个函数回答的是空列表

## cabd3afd53

>  As [`Self::try_structures_near`], with an empty list when the host cannot answer.

和 [`Self::try_structures_near`] 一样，但宿主答不上来时返回空列表。

## 966dc6166a

>  Whether every chunk covered by `[min..max]` is in memory.
>
>  This has to be asked before deleting a save key: a loaded chunk has a copy in memory
>  and writes the key just deleted straight back on unload, while the deletion itself
>  succeeded and reported a positive number.

覆盖 `[min..max]` 的每个区块是否都在内存里。

删除存档键之前必须先问这个：已加载的区块在内存里有一份副本，卸载时会把刚删掉的键直接写回去，而删除本身显示成功，还报告了一个正数。

## 7ed8fdaff0

>  Deletes every save key of a chunk, so the engine regenerates it from the generator on
>  the next load.
>
>  The chunk must be unloaded first; see [`World::chunks_loaded`]. Getting a chunk
>  unloaded is the caller's business, since who is nearby and when unloading is possible
>  needs domain knowledge this layer should not have.
>
>  It returns how many keys were deleted. A 0 is a normal result and means that chunk was
>  never generated.

删除一个区块的所有存档键，下次加载时引擎会用生成器重新生成它。

区块必须先卸载；见 [`World::chunks_loaded`]。让区块卸载是调用方的事，因为谁在附近、什么时候能卸载，需要这一层不该有的领域知识。

返回删除了多少个键。返回 0 是正常结果，表示这个区块从来没有生成过。

## 3db39ece36

>  Lists every save key of a chunk.
>
>  A key is binary and contains zero bytes, so it is a `Vec<u8>` and not a `String`: a
>  UTF-8 conversion would corrupt it into a key that cannot be deleted.

列出一个区块的所有存档键。

键是二进制的，里面有零字节，所以类型是 `Vec<u8>`，没有用 `String`：转成 UTF-8 会把它损坏成一个删不掉的键。

## fc2fd60fc2

>  Deletes one save key byte for byte. The content is not interpreted and what is passed
>  is what is deleted.

逐字节删除一个存档键。内容不会被解读，传进来什么就删除什么。

## 426377a7b7

>  One weather value of a dimension by its `PIER_WPROP_*` key.

按 `PIER_WPROP_*` 键读取一个维度的一项天气值。

## 69761afcb4

>  The rain level of a dimension, 0 for none to 1 for full rain.

一个维度的降雨强度，0 表示无雨，1 表示满雨。

## af89a89920

>  Returns the target rain intensity for the given dimension.

返回指定维度的目标降雨强度。

## a90ef4d55d

>  The lightning level of a dimension, 0 for none to 1 for a storm.

一个维度的雷暴强度，0 表示无雷暴，1 表示雷暴。

## bd1f0ee664

>  Returns the target lightning intensity for the given dimension.

返回指定维度的目标雷电强度。

## 0b063e4ae3

>  Returns the current fog intensity for the given dimension.

返回指定维度的当前雾强度。

## 8749060ce1

>  Returns the remaining sky-flash time for the given dimension.

返回指定维度中天空闪光的剩余时间。

## f22cb1f1b3

> use fill_region: it takes the region whole and returns the cells it wrote

改用 fill_region：它一次处理整个区域，并返回写入了多少格

## 71948cef82

>  Fills a region with one block, in slices of at most [`MAX_FILL_VOLUME`] cells, and
>  returns how many slices there were.
>
>  `block` is a bare name or SNBT, as for [`World::fill_region`]. A failure partway stops
>  there and returns `Err` rather than continuing.

用一种方块填充区域，每一片最多 [`MAX_FILL_VOLUME`] 格，返回一共分了几片。

`block` 是方块名或 SNBT，与 [`World::fill_region`] 相同。中途失败会停在那里并返回 `Err`，不会继续。

## f6a5a74963

> it runs /tickingarea; use hold_chunks, which ends with the mod and is not saved

它会执行 /tickingarea；改用 hold_chunks，它随模组结束，也不会存档

## 80a6be2721

>  Creates a ticking area.
>
>  A ticking area belongs to the save, survives a restart and belongs to no mod, so it is
>  not removed automatically when a mod unloads and needs
>  [`World::remove_ticking_area`].

创建一个常加载区域。

常加载区域属于存档，重启后仍然存在，也不属于任何模组，所以模组卸载时不会自动移除，需要调用 [`World::remove_ticking_area`]。

## 36cec4e66b

>  Removes the named ticking area from `dim`.
>
>  Names must be non-empty ASCII letters, digits, or underscores.

从 `dim` 移除指定名称的常加载区域。名称须非空，且只能包含 ASCII 字母、数字或下划线。

## 8b2e4535a1

>  Lists the ticking area names of one dimension.
>
>  The engine output is prose meant for a human, split here on commas and whitespace. The
>  format follows the version, so failing to split returns an empty table rather than an
>  error, and the raw output is in the log.

列出一个维度里的常加载区域名。

引擎的输出是写给人看的文字，这里按逗号和空白切分。格式随版本变化，所以切分失败时返回空表、不报错，原始输出会写进日志。

## e36a78c30e

>  Reads whether chunk storage has a saved record, including for unloaded chunks.

查询区块存储中是否有已保存的记录，也可查询未加载区块。

## 2ccda415a1

>  Scans a region and collects every block and actor into memory.
>
>  A large region uses [`World::scan_with`] instead, since the memory this function uses
>  is proportional to the cell count.

扫描一片区域，把每个方块和实体都收集到内存里。

大区域请改用 [`World::scan_with`]，因为这个函数用的内存和格子数成正比。

## a93f4148d7

>  A streaming scan: the callback runs once per entry the host sinks and nothing is
>  accumulated.
>
>  Both callbacks run synchronously during this call, the pointers the host passes become
>  invalid the moment it returns, and a callback therefore receives an already copied
>  `String` (contract §3).

流式扫描：宿主每输出一项，回调就运行一次，什么都不积累。

两个回调都在这次调用期间同步运行，宿主传来的指针在调用返回的那一刻就失效了，所以回调收到的是已经复制好的 `String`（契约 §3）。

## 4bf4a86e19

>  Scans the blocks of a region into a palette plus cells.
>
>  The host serializes each distinct block state once and reports every cell as an
>  index, so a large region costs a few strings instead of two per cell; this is the
>  form for copying, saving and diffing regions. Entities are not included; use
>  [`World::scan`] with the entity half for those. The same 2^24-cell limit applies.

把一片区域的方块扫描成调色板加格子。

宿主把每种不同的方块状态只序列化一次，每一格只报告一个索引，所以大区域只需要几个字符串，用不着每格两个；复制、保存和比较区域都用这种形式。不包括实体，实体请用 [`World::scan`] 的实体那一半。同样有 2^24 格的上限。

## 4cc437da94

>  Scans only non-air cells on layer 1 (e.g. waterlogging). Entries include
>  complete states and version. Its palette is independent of the main layer.

只扫描第二层（例如含水方块中的水）非空气的格子。每项包含完整状态和版本，调色板独立于主层。

## 7af49dc18e

>  Fills a box with one block. `spec` is a bare name such as `minecraft:stone` or full
>  SNBT, resolved once for the whole box. `update_flags` is as in
>  [`crate::Block::set_nbt`]: `BlockUpdate::NONE` is the fastest and leaves the client to
>  catch up on the next chunk send. Returns the number of cells written.
>
>  One call replaces a loop over `set_block`, which cost an FFI call, a dimension lookup
>  and a spec parse per cell.

用一种方块填满一个长方体。`spec` 可以是 `minecraft:stone` 这样的方块名，也可以是完整的 SNBT，整个长方体只解析一次。`update_flags` 和 [`crate::Block::set_nbt`] 的一样：`BlockUpdate::NONE` 最快，客户端要等下一次发送区块时才更新。返回写入的格子数。

一次调用就代替了对 `set_block` 的循环，后者每一格都要一次 FFI 调用、一次维度查找和一次描述解析。

## c2672f9137

>  Writes many cells in one call. Each entry of `palette` is a block spec resolved once,
>  and each cell names one by index. Returns the number of cells written; a cell whose
>  index is out of range or whose spec did not resolve is skipped, so a result below
>  `cells.len()` means some were.
>
>  Pasting an [`IndexedScan`] is `set_blocks(dim, &scan.palette_specs(), &scan.cells, BlockUpdate::NONE)`.

一次调用写入很多格。`palette` 的每一项是一个只解析一次的方块描述，每一格用索引指定其中一项。返回写入的格子数；索引越界或者描述解析不出来的格子会被跳过，所以结果小于 `cells.len()` 就表示有格子被跳过了。

粘贴一个 [`IndexedScan`] 就是 `set_blocks(dim, &scan.palette_specs(), &scan.cells, BlockUpdate::NONE)`。

## ce556fc6df

>  Keeps projectiles that rest in a block, such as arrows and tridents, where they were
>  saved when their chunk loads.
>
>  The engine's first collision pass pushes an embedded one out of its block, and it falls.
>  Only one whose block is still there is put back. Off by default, and on while any mod asks
>  for it; `false` or unloading ends only this mod's request. May be called before a level
>  exists.
>
>  # Errors
>  A hook could not be installed, or the mod is unloading.

让扎在方块里的弹射物（例如箭和三叉戟）在所在区块加载时留在存档时的位置。

引擎的第一次碰撞会把嵌在方块里的弹射物推出来，它随后就掉下去了。只有扎着的那个方块还在时才会放回去。默认关闭，只要有一个模组要求就生效；传 `false` 或卸载只结束本模组的要求。没有世界时也可以调用。

# 错误
钩子装不上，或者模组正在卸载时返回错误。

## aaed0e8b4d

>  Spawns a mob of type `type_name` at the given world coordinates in `dim`.
>
>  Returns the new entity handle, or an error that says what stood in the way: the
>  dimension, the chunk, a type no active behavior pack defines, or the spawner itself.

在 `dim` 的给定世界坐标生成一只类型为 `type_name` 的生物。

成功时返回新实体的句柄；失败时返回的错误会说明卡在哪里：维度、区块、没有启用的行为包定义这个类型，还是刷怪器本身。

## 75f0085c39

>  Spawns an actor from full NBT, the inverse of [`Entity::snapshot`].
>
>  A given `pos` overrides the `Pos` inside the NBT. The engine allocates a new UniqueID,
>  so the id from the save is not reused.

用完整的 NBT 生成一个实体，是 [`Entity::snapshot`] 的反向操作。

给了 `pos` 时会覆盖 NBT 里的 `Pos`。引擎会分配新的 UniqueID，不会沿用存档里的 id。

## 9e3af47869

>  Detonates. A `source` of `None` means there is no source actor.

引爆。`source` 为 `None` 表示没有来源实体。

## 1f0a102a92

>  A particle visible across the whole dimension. Showing it to one person only uses
>  [`crate::game::player::Player::spawn_particle`].

向整个维度中的玩家显示粒子。只向某个玩家显示时使用 [`crate::game::player::Player::spawn_particle`]。

## c4b9954ccd

>  Previews a route without moving the actor. `nodes` contains block positions;
>  `reached` is false if navigation stopped short of the requested cell.
>  Actors without navigation return an error.

预览前往目标方块的路径。`nodes` 包含沿途的方块坐标，未到达目标方块时 `reached` 为假。实体没有导航能力时返回错误。

## 55be24437c

>  Keeps the chunks that cover the block columns `from` to `to`, both as `(x, z)` and
>  inclusive, loaded and ticking whether or not a player is near.
>
>  They load over the next ticks; [`World::chunks_loaded`] says when they are there.
>
>  # Errors
>  For a dimension that is not there and for a side longer than 255 chunks.

让覆盖 `from` 到 `to`（都写作 `(x, z)`，两端都包含）这些方块列的区块保持加载并计算，不管附近有没有玩家。

区块在之后几刻内陆续加载，[`World::chunks_loaded`] 可以查询是否已经加载完。

# 错误
维度不存在，或者某一边超过 255 个区块时返回错误。

## c3833f2282

>  Stops everything inside `bounds`: neighbor updates, scheduled and random ticks, block
>  entities, redstone, entities, liquids, pistons and explosions from outside, and hoppers
>  beside it. Pending ticks keep their distance and run out afterwards.
>
>  Players can still build and break inside, and commands, scripts and mods can write; no
>  update follows from it. A lever can be turned and takes effect at the end. Players and
>  what they ride move freely.
>
>  # Errors
>  For a dimension that is not ready, a side longer than 1024 blocks, and hooks this
>  version of the game does not allow. Server thread only.

停住 `bounds` 里的一切：邻居更新、计划刻和随机刻、方块实体、红石、实体、从外面来的液体、活塞和爆炸，以及旁边的漏斗。还没执行的计划刻保持彼此的间隔，解除之后再依次执行。

玩家仍然可以在里面建造和破坏，命令、脚本和模组也可以写入，但都不会引发更新。拉杆可以拨动，解除时才生效。玩家和玩家骑乘的东西照常移动。

# 错误
维度没准备好、某一边超过 1024 格，或者这个版本的游戏装不上所需的钩子时返回错误。只能在服务端线程调用。

## 5cebd725b0

>  Lists the live block entity positions the engine finds for the box, in engine order.
>  The engine may include other positions in the same chunks. Filter the list for exact bounds.
>  Returns an empty list for no matches, or an error for invalid bounds or an unloaded dimension.

按引擎顺序列出查到的活动方块实体坐标。结果可能包含同一区块内位于包围盒外的坐标；需要精确范围时请自行筛选。无匹配项时返回空列表，边界无效或维度未加载时返回错误。

## b42c263300

>  Reads the next-tick heap without advancing it. Sort by `(due, priority)` for display.

读取下一批待处理刻的堆，不推进队列。展示时可按 `(due, priority)` 排序。

## ea5ace76d1

>  Reads hardcoded spawn positions and structure-piece boxes without loading the chunk.

读取区块内的硬编码刷怪点与结构片段包围盒，不触发区块加载。

## 26551c776c

>  Lists positions of active redstone components in a loaded chunk.

列出已加载区块中活动红石元件的位置。

## 8e2426284c

>  Reads a component and its graph links. A loaded block without a component yields `Ok(None)`.

读取元件及其连接。区块已加载但该位置没有元件时返回 `Ok(None)`。

## 097774e347

>  Reads village centers and bounds at engine precision, including on hosts with only the original village slot.

按引擎精度读取村庄中心与边界，也支持只提供原村庄槽位的宿主。

## ddf8b4738b

>  Reads residents, POI bindings and raid bounds. A village that has disappeared yields `Ok(None)`.

读取村民、兴趣点绑定和袭击边界。村庄已消失时返回 `Ok(None)`。

## 1775807913

>  Lists the live portal manager records across all dimensions.

列出传送门管理器中各维度的现有记录。

## b5d5ca0c02

>  Puts a saved box down as it was saved and keeps it that way while it settles.
>
>  Placing a block runs its own code, which can change what was written: a redstone wire
>  comes out dark. The host corrects every cell afterwards, gives redstone its saved inner
>  state and shows clients each block entity together with its block. For `hold_ticks` it
>  refuses every change inside, a player's too, and entities there stand still.
>
>  # Errors
>  The dimension is not ready, a chunk is not loaded, a block is unknown, or the box is too
>  large or past the height limits. The reason is in the log, and nothing was written.

把存下来的一块区域按保存时的样子放下，并在它稳定之前一直保持那个样子。

放置方块时会执行方块自己的代码，它可能改掉刚写进去的内容，例如红石粉放下去是灭的。宿主随后逐格改正，把红石的内部状态恢复成保存时的，并让客户端同时收到方块和它的方块实体数据。在 `hold_ticks` 期间，区域内的任何改动都会被拒绝，玩家的也一样，里面的实体保持不动。

# 错误
维度没准备好、有区块没加载、有不认识的方块，或者区域太大、超出高度限制时返回错误。原因写在日志里，此时什么都没有写入。

## 0c78fc07c3

>  Reads what the redstone in a box remembers and no block state shows: delay lines,
>  burnout counters, pulses, power levels and pending block ticks.
>
>  Take it in the same tick as the blocks, keep the bytes as they are and pass them to
>  [`World::place`] with a copy of the same box, at any position.
>
>  # Errors
>  The dimension is not ready, a chunk is not loaded, or the box has more than
>  [`MAX_PLACE_CELLS`] cells.

读取一块区域里红石记着、而方块状态看不出来的内容：延迟队列、烧毁计数、脉冲、信号强度，以及还没执行的计划刻。

要和方块在同一刻读取。返回的字节原样保存，放置同一块区域的副本时交给 [`World::place`]，放在哪里都可以。

# 错误
维度没准备好、有区块没加载，或者区域超过 [`MAX_PLACE_CELLS`] 格时返回错误。

## fcb97d1c2c

>  Overrides the global natural spawn budget. `None` restores vanilla. The host releases the override on unload.

覆盖全局自然刷怪限额。传入 `None` 或卸载持有该设置的模组可恢复原版行为。

## 46df4a410a

>  Installs a data-only native natural-spawn candidate profile for one dimension.
>
>  The profile selects canonical entity identifiers already present in Bedrock's biome
>  spawn tables. Their behavior-pack spawn rules stay in the native engine, so brightness,
>  height, fluids, blocks, distance, difficulty, world age, placement, collision, density,
>  herd, caps and spawn events do not cross the Rust ABI on each attempt. The optional
>  `rules` object adds profile gates for brightness, height and surface/fluid kind.
>
>  Pass an empty string to remove this mod-owned profile. `{entries:[]}` suppresses natural
>  candidates in the dimension. The entity must have native spawn rules in the behavior pack;
>  this API does not construct unavailable Bedrock `MobSpawnRules` objects in Rust.

为指定维度设置原生自然刷怪候选列表。配置只引用 Bedrock 群系刷怪表中已有的实体标识符：行为包里的生成规则仍由引擎执行。亮度、高度、流体、方块、距离、难度、世界年龄、放置、碰撞、密度、群体数量、上限和生成事件都不需要每次跨 Rust ABI。可选的 `rules` 对亮度、高度及地表或流体类别再加一层筛选。

传空字符串移除本插件的配置；传 `{entries:[]}` 会禁止此维度的自然候选。实体必须在行为包中有原生刷怪规则；这个接口不会在 Rust 中构造 `MobSpawnRules`。

## 3fa4304a5a

>  Spawns one mob of the requested type above a loaded floor using natural-spawn placement.
>  Bedrock offsets land mobs towards the block center and places aquatic mobs at the corner.

在已加载的地面上方自然生成指定种类的一只生物。引擎按刷怪类别决定落点：陆生生物向方块中心偏移，水生类别位于块角。

## 54b26a2db0

>  Attempts a natural herd at an explicit floor or below an air block. Empty means no mobs passed the rules.
>  `global_cap` is the caller's configured population limit (vanilla uses 200).

在指定地面或空气方块下方尝试自然生成一群生物。空列表表示没有生物通过刷怪规则。`global_cap` 是调用方配置的种群上限，原版为 200。

## 62433b6f43

>  Refreshes and reads both natural spawning pools around a loaded chunk.

刷新并读取已加载区块周围的地表、地下两个刷怪池。

## 6d1b82bfda

>  Evaluates natural spawning rules at a ground block. `None` means it is not a spawn floor.

在地面方块评估自然刷怪规则。如果该位置不是刷怪地面，返回 `None`。

## c068676d12

>  Overrides selected spawning categories, including in dimensions not yet initialized.
>  A `None` entry keeps the original category limit. Removing all overrides or unloading the mod restores the pool.

覆盖指定的刷怪分类上限，尚未初始化的维度同样生效。None 保留该分类原值；移除全部覆盖或卸载模组会还原该刷怪池。

## 46129db4c6

>  Replaces one dimension's seven category caps. Read the previous caps through [`Self::spawn_density`].

替换一个维度中某一刷怪池的七项分类上限。可先通过 `spawn_density` 读取原值。

## 28a5b533fe

>  The result of one [`World::scan_indexed`]: every distinct block state once, and one
>  small cell per position. A region of a million stone cells holds one `String` pair here
>  where [`Scan`] holds two million.

一次 [`World::scan_indexed`] 的结果：每种不同的方块状态一份，每个位置一个小格子。一百万格石头的区域，在这里只有一对 `String`，在 [`Scan`] 里则有两百万个。

## b524530613

>  The palette entry of a cell.

一个格子对应的调色板条目。

## ea21c911ae

>  The palette as block specs, the shape [`World::set_blocks`] takes.

把调色板转成方块描述，也就是 [`World::set_blocks`] 接收的形状。

## ae69cb9111

>  Cells that are not air, by palette name.
>  Counts scanned cells whose block is not air.

按方块调色板名称统计扫描范围内非空气方块的格数。

## a2470e4c4b

>  The result of one scan.

一次扫描的结果。

## 0ac51783f1

>  Indexes a block by coordinate.
>
>  It rebuilds a table on every call, so it does not belong in a loop, where it is O(n^2).
>  Repeated lookups keep the returned value. The ABI does not guarantee the traversal
>  order of the sink, so a position cannot be computed from an index.

按坐标索引方块。

每次调用都会重建一张表，所以不该放在循环里，那样是 O(n^2)。要反复查询，就保存返回的值。ABI 不保证输出回调的遍历顺序，所以不能从下标推算位置。

## ca2f801502

>  Counts scanned blocks that are not air.

统计扫描范围内非空气方块的数量。

## 467728f862

>  How many actors fell inside this region.

有多少实体落在这片区域里。

## 76917484cd

>  Collects decoration data for this mod until dropped. Drain it regularly on the server thread.

为当前模组持续收集区块装饰数据，直到句柄释放。请在服务器线程定期取走结果。

## 5c6da835f6

>  Starts an independent stream. One stream per mod can be active.

开始独立收集。每个模组同一时间可持有一个收集流。

## ff4cfb0693

>  Retains all completed passes until [`Self::take`] or drop, including large generation bursts.
>  Drain on the server thread each tick to release the memory held by unread passes.

保留所有已完成的装饰批次，包括集中生成的大量区块，直到调用 [`Self::take`] 或释放监听。可在服务端线程每刻取走一次，释放未读取批次占用的内存。

## f1b2e202fe

>  Drains the completed passes since the last read. Generation continues while consumers process them.
>  A watch created with [`Self::start`] reports an error and resets its window after 4096 unread
>  passes are exceeded. [`Self::start_lossless`] retains them all.

取走上次读取以来已完成的装饰批次；处理结果时世界仍可继续生成。通过 [`Self::start`] 创建的监听积压超过 4096 个未读批次时会报错并重置窗口。[`Self::start_lossless`] 会保留全部批次。

## 186a40c3a6

>  One actor that fell inside the region during a scan.

扫描时落在区域里的一个实体。

## 7b09e97f8b

>  One distinct block state met by [`World::scan_indexed`].

[`World::scan_indexed`] 遇到的一种不同的方块状态。

## 12cf0cfd3d

>  One cell of [`World::scan_indexed`] or [`World::set_blocks`]: a position and an index
>  into the palette that travels with it.

[`World::scan_indexed`] 或 [`World::set_blocks`] 的一格：一个位置，加上随它一起传递的调色板里的索引。

## e1e2821c4b

>  One village.

一个村庄。

## 1294856559

>  One hardcoded generation area: a stronghold, a witch hut, an ocean monument or a
>  pillager outpost.

一个硬编码生成区：要塞、女巫小屋、海底神殿或掠夺者前哨站。

## 9262e49ce7

>  The value of one game rule.

一条游戏规则的值。

## ec0cd9eb9f

>  The sleep status, from `level_get_sleep_status`.

睡眠状态，取自 `level_get_sleep_status`。

## 2f6bcb50d2

>  A cuboid in whole cells, as `(min, max)`.

以整格表示的长方体，写作 `(min, max)`。

## 0412715e73

>  Input to a feature placement in one decoration pass, in execution order.

一次装饰过程中按执行顺序记录的地物放置输入。

## 38463f6994

>  One position visited by the scattered ore feature's random walk.

散布矿石地物随机游走访问的一个位置。

## 2e847cb7fb

>  One completed generator call. Several passes may refer to the same chunk.

一次已完成的生成器调用。同一区块可能有多批记录。

## 9bcaa3d233

>  Chunks that stay loaded and ticking while this value lives.
>
>  Dropping it lets them unload as they would have without it, and so does unloading the mod.
>  Nothing is saved with the world. Server thread only, dropping it included.

这个值存在期间，其中的区块一直保持加载并计算。

丢弃它，区块就按没有它时那样卸载；模组卸载时也一样。这件事不会随世界存档。只能在服务器线程使用，丢弃也一样。

## 207a210ba2

>  A box of blocks in which nothing updates while this value lives.
>
>  Dropping it lets everything run on from where it stood, and so does unloading the mod or
>  closing the world. It may be dropped on any thread.

这个值存在期间，其中的方块区域不会有任何更新。

丢弃它之后，里面的一切从停住的地方继续；卸载模组或关闭世界也会解除。可以在任何线程上丢弃。

## 5c3b233bb4

>  The two independent block queues maintained by each loaded chunk.

每个已加载区块独立维护的两种方块刻队列。

## 366f1f8d6b

>  One pending entry, including entries marked for removal by the engine.

一个待处理的条目。引擎已标记待移除的条目也会返回。

## dc0a9b667f

>  Structure metadata stored in a loaded chunk.

保存在已加载区块内的结构元数据。

## 233db2c5e6

>  An incoming link in the engine's redstone circuit graph.

引擎红石电路图中指向此元件的一条连接。

## 2578b4897a

>  Live circuit state at one position, including the graph used to propagate power.

一个位置的实时红石元件状态，包括用于传播信号的连接。

## 2ed1813b36

>  Summary of one loaded village, preserving the engine's fractional coordinates.

已加载村庄的摘要，保留引擎坐标的小数部分。

## 3f17fa7ec9

>  A resident in one of the four village role tables.

村庄四张角色表之一中的住民条目。

## bd80426986

>  One claimed or unclaimed POI entry. A shared POI can appear under multiple actors.

已认领或未认领的兴趣点。由多个实体共享的兴趣点可能出现多次。

## c2d4081cf2

>  Details read from one village on demand.

按需读取的单个村庄详情。

## a15bcc7c58

>  One record maintained by the portal manager.

传送门管理器维护的一条记录。

## 48af8e984f

>  A saved box of blocks for [`World::place`].
>
>  Cells count as in a Bedrock structure file: `(x * size.1 + y) * size.2 + z` from the lowest
>  corner of the box as it was saved.

交给 [`World::place`] 的一块存下来的区域。

格子的顺序和基岩版结构文件相同：从保存时的最低角算起，下标是 `(x * size.1 + y) * size.2 + z`。

## cd2613bc1f

>  What [`World::place`] did.

[`World::place`] 做了什么。

## 5c801a7fbe

>  Counters for one side of the chunk spawning pool.

地表或地下刷怪池的一组计数。

## c4766eb481

>  Density counters refreshed for one loaded chunk.

针对一个已加载区块刷新的刷怪密度计数。

## d0c0ef15a9

>  A biome spawn rule which passed the environmental checks.

一条通过环境检查的生物群系刷怪规则。

## 42ad5d042a

>  Conditions evaluated at a specific spawn floor.

在指定刷怪地面上评估的条件。

## de30bd9517

>  The volume cap of one `/fill` command, which [`split_box`] cuts by.
>
>  Exceeding it fails the whole command: not a few cells short, but not one cell filled.
>  [`World::fill_region`] takes up to 2^24 cells at once.

一条 `/fill` 命令的体积上限，[`split_box`] 按它切分。

超出时整条命令失败：不是少填几格，而是一格都不填。[`World::fill_region`] 一次最多接受 2^24 格。

## 3774b0338b

>  The most cells one [`World::place`] or [`World::redstone_snapshot`] takes.

一次 [`World::place`] 或 [`World::redstone_snapshot`] 最多处理的格数。

## 77589f4614

>  The longest a placement can be held afterwards, in game ticks.

放置之后最多能保持多久，单位是游戏刻。

## 71e8209f95

>  Blocks: a cell addressed by a dimension plus a coordinate.
>
>  # There are two write paths, and the native one is the default
>
>  [`Block::set`] goes through `set_block`, meaning `BlockSource::setBlock`, and takes a name or
>  full SNBT. [`Block::set_states`] and [`Block::set_nbt`] go through `edit_*` and add a
>  [`crate::data::types::BlockUpdate`] letting the caller decide whether to notify neighbors and synchronize the
>  client. Turning both off during a bulk fill is an order of magnitude faster, at the cost of
>  resynchronizing afterwards.
>
>  # A waterlogged block needs the liquid layer
>
>  Waterlogging in Bedrock is not a block state but a second block in the same cell: the main layer
>  is the stair and the liquid layer is the water. [`Block::name`] sees only the main layer, so
>  copying and pasting a waterlogged stair loses the water entirely: the main layer is exact and
>  the water is gone. Moving the water with it means reading and writing [`Block::extra`].

方块以维度和坐标定位。

[`Block::set`] 接受名称或完整 SNBT，经过 `set_block` 调用引擎的 `BlockSource::setBlock`。[`Block::set_states`] 和 [`Block::set_nbt`] 通过 `edit_*` 写入，可用 [`crate::data::types::BlockUpdate`] 选择是否通知邻居及同步客户端。批量填充时同时关闭两项可获得数量级的提速，完成后需自行同步。

基岩版将含水方块的水保存在同一格的液体层。含水楼梯的主层是楼梯，液体层是水。[`Block::name`] 仅读取主层。复制和粘贴时还须用 [`Block::extra`] 读写液体层，才能保留水。

## 1064ab1e91

>  One cell in the world.

世界里的一格。

## c165e8b25a

>  Creates a handle for the block at `(x, y, z)` in `dim`.
>
>  This only stores the location; it does not check that the dimension or block exists.

为 `dim` 中 `(x, y, z)` 处的方块创建句柄。这里只保存位置，不检查维度或方块是否存在。

## f91f3b5fa0

>  Creates a handle for the block at `pos` in `dim`.
>
>  This only stores the location; it does not check that the dimension or block exists.

为 `dim` 中 `pos` 处的方块创建句柄。这里只保存位置，不检查维度或方块是否存在。

## 7fe4fc942a

>  Returns the dimension ID stored in this handle.

返回此句柄中保存的维度 ID。

## 9460fd29b5

>  Returns the integer block coordinates stored in this handle.

返回此句柄中保存的整数方块坐标。

## a78e26ebe0

>  The type name and the full SNBT, both from one call.

类型名和完整的 SNBT，一次调用拿到两者。

## b50025f85b

>  Parses the full serialization into an NBT tree. Writing it back unchanged uses
>  [`Block::set_nbt`], a path that does not go through the parser of this layer.

把完整的序列化解析成 NBT 树。要原样写回，用 [`Block::set_nbt`]，那条路径不经过这一层的解析器。

## 640c7c52fe

>  Reads a `PIER_BPROP_*` numeric property.

读取一个 `PIER_BPROP_*` 数值属性。

## 187c82a8bf

>  Reads a `PIER_BSTR_*` string property.

读取一个 `PIER_BSTR_*` 字符串属性。

## f396c3ae16

>  The block tags.

方块的标签。

## ee333bb04d

>  Checks whether the block has `tag`.
>
>  Returns an error if the host cannot read the block or run the tag action.

判断方块是否具有 `tag`。宿主无法读取方块或执行标签查询时返回错误。

## 2a42d22e83

>  Treats this cell as an item, through `Block::asItemInstance`.

把这一格当作物品，经 `Block::asItemInstance` 转换。

## 9ba2f780db

>  Returns the stack produced by the engine pick-block action, optionally including block actor data.

返回引擎执行选取方块操作时给出的物品堆，可选择是否包含方块实体数据。

## 4797184b41

>  Breaks the block with its drops, as `/setblock ... destroy` does.

连同掉落物破坏方块，和 `/setblock ... destroy` 一样。

## 1d3fd803a5

>  Replaces the full block state and retains the compatible attached block actor.
>  A replacement with a different block actor type is refused before the cell is changed.

替换完整的方块状态并保留兼容的方块实体。若替换后的方块实体类型不同，原方块不会改变。

## 150731534b

>  Places a block. `spec` is a name such as `"minecraft:stone"`, or full SNBT.
>
>  An unrecognized name fails and no placeholder block is put down, whose symptom would
>  be a patch of purple-and-black in the world with no visible origin.

放置一个方块。`spec` 是 `"minecraft:stone"` 这样的名字，或者完整的 SNBT。

名字认不出来时调用失败，不会放一个占位方块；放了占位方块的症状，是世界里出现一块来历不明的紫黑格子。

## 5fbb1976a8

>  Places a block from full NBT, deciding the update flags yourself.

用完整的 NBT 放置一个方块，更新标志由你自己决定。

## 1e35466831

>  Places a block by name plus a subset of its states.
>
>  A `states` of `None` means every state at its default. The host takes the version
>  number from the default states and a caller must not fill it in: a wrong version number
>  lands the block under a different set of state meanings.

用方块名加上部分状态放置一个方块。

`states` 为 `None` 表示所有状态都用默认值。宿主从默认状态里取版本号，调用方不能自己填：版本号错了，方块会按另一套状态含义落地。

## 09665a7c9c

>  Reads the liquid layer. An empty one reads back as `"minecraft:air"` and is not an
>  error.

读取液体层。空的液体层读出来是 `"minecraft:air"`，不算错误。

## ee6dfcd966

>  Writes the liquid layer. Writing `"minecraft:air"` clears it.

写入液体层。写入 `"minecraft:air"` 就是清空。

## 0d0d1984fa

>  The container at this cell, a chest or a hopper. It does not check whether one is
>  really there, since checking would cross the ABI once, and the returned
>  [`crate::game::container::Container`] reports it naturally the first time it is used.

获取此方块位置上的容器，例如箱子或漏斗。这里不会先检查容器是否真的存在，因为那会多进行一次 ABI 调用；返回的 [`crate::game::container::Container`] 会在首次使用时自然报告结果。

## 6e22a38471

>  The localization key, not the text that is displayed.

本地化用的键，并非显示出来的文字。

## 9c13c15d12

>  The localized display name.

本地化以后的显示名。

## 3a71e53806

>  The engine's own debug string. Its format follows the version, so no decision rests on
>  it.

引擎自己的调试字符串。格式随版本变化，所以不要拿它做任何判断。

## f7b502f51d

>  Network palette ID of this exact block permutation.

当前方块状态组合在网络调色板中的无符号 ID。

## 23790256b3

>  Cell brightness after the dimension's current sky darkening.

应用当前维度天空变暗效果后，该位置的实际亮度。

## e406ad8a69

>  Whether this block type provides a comparator output, including zero strength.

该方块是否向比较器提供输出，即使当前强度为零也可返回真。

## 48965c7e64

>  Whether the top face can support a block requiring any support.

方块顶面能否满足任意类型的支撑要求。

## b00ffc9977

>  It can produce a redstone signal itself, as a lever or a button does.

自己能产生红石信号，像拉杆或按钮那样。

## 92195e07ed

>  It drops nothing unless mined with the right tool.

不用正确的工具挖就什么都不掉。

## 742ef4cd9d

>  The legacy data value. A newer block uses [`Block::states`].

旧版的数据值。较新的方块请用 [`Block::states`]。

## 0572deaa4f

>  The numeric id of the matching item.

对应物品的数字 id。

## c01e614fac

>  The light value of this block type. Use raw_brightness for ambient light at the cell.

此方块类型的光照值。读取该位置的环境亮度请用 `raw_brightness`。

## f4937f694e

>  How much light this block emits itself.

这个方块自己发出多少光。

## b73f9366f1

>  The mining hardness; larger is slower.

挖掘硬度；越大越慢。

## be392ad2b0

>  The blast resistance.

爆炸抗性。

## ca77300e72

>  The friction coefficient; ice is one of the low ones.

摩擦系数；冰是摩擦很低的一种。

## 79ea479e9e

>  The bounciness; a slime block is non-zero.

弹性；黏液块的弹性不为零。

## 2528453402

>  The probability weight of catching fire.

着火的概率权重。

## 1f0cf9396c

>  The probability weight of spreading fire to a neighbor.

把火蔓延给相邻方块的概率权重。

## 0b1a0e46b6

>  The redstone signal strength this cell outputs, from 0 to 15.

这一格输出的红石信号强度，0 到 15。

## 47cc44b656

>  The strength a comparator reads from this cell; a container computes it from how full
>  it is.

比较器从这一格读到的强度；容器按装满的程度计算它。

## 225f75afef

>  The color the block shows on a map, as 0xRRGGBB.

方块在地图上显示的颜色，0xRRGGBB 形式。

## d4391e7f3a

>  Formats the block's serialized NBT for chat. Pass `&[]` for the whole tag.

按聊天栏样式显示方块序列化后的 NBT。传入 `&[]` 显示整个标签。

## 4f308087c5

>  Formats the block entity's saved NBT for chat. A missing block entity or path returns an error.

按聊天栏样式显示方块实体的存档 NBT。方块实体不存在或路径找不到时返回错误。

## 27edad57d2

>  Reads the main or extra block serialization as native little-endian NBT on the server thread.

在服务端线程上读取方块主层或附加层原生的小端 NBT 序列化数据。

## 3b10f0da65

>  Saves this block entity directly to little-endian NBT on the server thread. Missing entities return an error.

在服务端线程上将方块实体直接保存为小端 NBT。方块实体不存在时返回错误。

## dd55305b66

>  Reads the value of one block state.

读取一个方块状态的值。

## 5b42381794

>  Every block state.

所有方块状态。

## 9f20fcce4b

>  Writes one state value while leaving the block type and other state values intact.
>
>  The host rejects unknown state names and values outside the state range.

写入一个方块状态，保留方块类型和其他状态值。宿主会拒绝未知状态名和超出范围的值。

## 96829e197e

>  The collision box.

碰撞箱。

## e12d561c60

>  The NBT of the block entity. A cell with no block entity gives `Ok(None)`.

方块实体的 NBT。这一格没有方块实体时返回 `Ok(None)`。

## 5b1b56397c

>  Writes the NBT of the block entity back, through `BlockActor::load`.
>  The cell already has to hold the matching kind of block.

把方块实体的 NBT 写回去，经 `BlockActor::load`。这一格里必须已经是对应种类的方块。

## ba778faaa2

>  What one block cell reads back as.

一个方块格读回来的内容。

## c26d137644

>  Whether the block type is exactly `minecraft:air`.

判断方块类型是否恰为 `minecraft:air`。

## dd300249b7

>  Items: a value object and not a handle.
>
>  On the ABI an item is a string of SNBT throughout. Reading a property means asking a
>  property with that SNBT, and changing one means exchanging that SNBT for a new one
>  through `item_transform`. This layer copies that shape and hides no pointer in between.
>
>  # The consequence: an `ItemStack` has no connection to the item in the world
>
>  `container.item(0)` returns a snapshot. Changing it does not move the one in the
>  container, and writing it back takes an explicit `container.set_item(0, &stack)`. This
>  is the other side of a handle being an identity and not a pointer: with no implicit
>  synchronization in between, there is no I changed it and nothing happened.

物品：一个值对象，不是句柄。

在 ABI 上，物品自始至终是一段 SNBT 字符串。读一个属性，就是拿这段 SNBT 去问；改一个属性，就是通过 `item_transform` 把这段 SNBT 换成一段新的。这一层照搬这个形状，中间不藏任何指针。

**结果：`ItemStack` 和世界里的物品没有联系**

`container.item(0)` 返回的是一份快照。修改它不会影响容器里的那个，要写回去需要明确调用 `container.set_item(0, &stack)`。这是「句柄是身份，不是指针」的另一面：中间没有隐式的同步，也就不会出现「我改了却什么都没变」。

## 079b6106dd

>  An SNBT snapshot of one item.
>
>  The fields the snapshot itself carries, `Name`, `Count`, `Damage` and the `tag`
>  compound, are read locally from a parse cached on first use; only properties that need
>  the item registry, such as the stack limit or the attack damage, cross the ABI, where the
>  host parses the SNBT and builds an engine ItemStack for every call.

一个物品的 SNBT 快照。

快照本身带有的字段，即 `Name`、`Count`、`Damage` 和 `tag` 复合标签，从第一次使用时缓存的解析结果里在本地读取；只有需要物品注册表的属性，比如堆叠上限或攻击伤害，才会跨过 ABI，这时宿主每次调用都要解析 SNBT，并构造一个引擎的 ItemStack。

## 39255f8f6c

>  Returns the tool definition's mining speed against a live block using `stack` for modifiers.
>  Usually `stack` is the tool itself. A caller comparing tools can also supply the held stack.

用此工具的物品定义与指定物品堆的修饰数据计算对目标方块的挖掘速度。通常传入工具自身，比较多种工具时也可传入手持物品。

## 1f18dcf618

>  Uses a string of SNBT directly, without validation, since validating would cross the
>  ABI once and this constructor sits on a hot path.
>  A wrong shape reports an error at the first call that really uses it.

直接使用一段 SNBT 字符串，不做校验：校验要跨一次 ABI，而这个构造函数在热路径上。形状不对时，会在第一次真正使用它的调用处报错。

## 4364d91ee4

>  Builds one from a type name and a count.
>
>  It assembles the minimal shape `{Name:"...",Count:Nb}` and the engine fills in the rest
>  inside `ItemStack::fromTag`. A name that does not exist fails at the moment the item is
>  used and not here.

用类型名和数量构造一个物品。

它拼出最小的形状 `{Name:"...",Count:Nb}`，其余部分由引擎在 `ItemStack::fromTag` 里补全。名字不存在时，会在物品被使用的时候失败，不在这里失败。

## 9d4d04fa20

>  Air. An empty slot in a container reads back as this.

空气。容器里的空格子读出来就是它。

## 93377dc22f

>  The underlying SNBT.

底层的 SNBT。

## 4ab5cfc074

>  Parses into an NBT tree, for reading a field the ABI gives no named accessor for.

解析成 NBT 树，用来读取 ABI 没有提供命名访问方式的字段。

## d18d8c3190

>  Reads a `PIER_IPROP_*` numeric property.
>
>  A property number the host does not recognize returns `Err` and not 0:
>  cannot-be-determined and an answer of 0 must stay apart (contract §5.2).

读取一个 `PIER_IPROP_*` 数值属性。

宿主不认识的属性编号返回 `Err`，不返回 0：「无法确定」和「答案是 0」必须分开（契约 §5.2）。

## c82ec57201

>  Returns the stack count stored in this item snapshot.

返回物品快照保存的堆叠数量。

## 4b89558f17

>  Returns the maximum stack size allowed for this item type.

返回此类物品的堆叠数量上限。

## 77cfbfc8fa

>  Returns the item auxiliary value, such as a legacy data value.

返回物品辅助值，例如旧版数据值。

## 3980290c4c

>  Returns the numeric runtime item identifier.

返回物品的数值运行时标识符。

## 39363b9d65

>  Returns the current durability damage value.

返回物品当前的耐久损耗值。

## 0534c8defd

>  Returns the maximum durability damage before the item breaks.

返回物品损坏前可承受的最大耐久损耗。

## 17bb02b050

>  Returns the attack damage contributed by this item.

返回此物品提供的攻击伤害。

## 3374f0fab5

>  Returns the anvil repair cost stored on this item.

返回物品上保存的铁砧修复费用。

## ddd1ba11e6

>  Returns the item type's enchantability value.

返回物品类型的可附魔性数值。

## de2226586f

>  Returns the duration, in ticks, of using this item.

返回使用此物品所需的游戏刻数。

## 319dd6c495

>  Returns whether the engine treats this item as an empty or null stack.

判断引擎是否将此物品视为空堆叠。

## 9d729abf5b

>  Returns whether this item represents a placeable block.

判断此物品是否代表可放置的方块。

## 2289131e85

>  Returns whether the item has one or more enchantments.

判断物品是否带有至少一种附魔。

## a80effb0a7

>  Returns whether this item is armor.

判断物品是否为盔甲。

## 374771ae8e

>  Returns whether the item can take durability damage.

判断物品是否会损耗耐久。

## 7a3e461132

>  Returns whether the item currently has nonzero durability damage.

判断当前的耐久损耗是否大于零。

## a368f37538

>  Returns whether the item is marked unbreakable.

判断物品是否标记为不可破坏。

## 2c04005e6c

>  Returns whether this item type has a durability value.

判断物品类型是否具有耐久值。

## fce6abb92f

>  Returns whether the item is a potion.

判断物品是否为药水。

## c7e185d34c

>  Returns whether the item can be thrown as a projectile.

判断物品能否作为投射物抛出。

## 9095f74137

>  Returns whether the item resists fire damage.

判断物品能否抵抗火焰伤害。

## a454389ab3

>  Returns whether the engine allows multiple copies in one stack.

判断引擎是否允许同类物品堆叠多个。

## e0234e29c0

>  Returns whether the item is a music disc.

判断物品是否为音乐唱片。

## 4c9af934fa

>  Returns whether the item is valid for the off-hand slot.

判断物品能否放入副手槽。

## 9db3ecae7a

>  Returns whether the item displays an enchantment glint.

判断物品是否显示附魔光效。

## 7b9687d721

>  Returns whether the item is a bundle.

判断物品是否为收纳袋。

## 980149fee4

>  Returns whether the item carries custom user NBT.

判断物品是否含有自定义用户 NBT 数据。

## d58a699148

>  Returns whether the item has a custom display name.

判断物品是否设有自定义显示名。

## d6ace0ed1a

>  Returns whether the item can be consumed as food.

判断物品能否作为食物食用。

## 8ea4a2aaf6

>  Returns whether the item can be dyed.

判断物品能否染色。

## 4d41ba52d9

>  Returns whether the item is rendered as a hand-held item.

判断物品是否按手持物品渲染。

## 2154d8481b

>  Returns whether the item can interact with liquid clipping rules.

判断此物品是否允许命中检测与液体交互。

## 4fdb1d914f

>  Returns whether item data values affect stack compatibility.

判断物品数据值是否影响两个堆叠的合并。

## 5cd3bf97c6

>  Returns the item use cooldown duration in ticks.

以游戏刻返回物品的使用冷却时长。

## f733fe6970

>  Returns whether the item uses the component-based item definition.

判断物品是否采用基于组件的物品定义。

## 413b8f1f8e

>  Returns whether the item is armor worn by a humanoid actor.

判断物品是否为人形实体穿戴的盔甲。

## 23dd4e3fbc

>  Returns the armor points contributed by this item.

返回物品提供的护甲值。

## 10d73736d1

>  Returns whether the item type can be depleted through use.

判断此类物品是否会随使用而耗尽。

## 92f6c077bc

>  Returns whether the item type has a usable action.

判断此类物品是否提供使用动作。

## c3a59fe974

>  Returns whether the item can break blocks in creative mode.

判断物品能否在创造模式中破坏方块。

## 788459f6d0

>  Returns whether durability is shown for this item in creative mode.

判断创造模式是否显示物品耐久度。

## 72c2537fea

>  Reads a `PIER_ISTR_*` string property.

读取一个 `PIER_ISTR_*` 字符串属性。

## 41f7b56446

>  Returns the namespaced item type identifier, such as `minecraft:stone`.

返回带命名空间的物品类型标识符，例如 `minecraft:stone`。

## 69eab50fbf

>  Returns the item display name supplied by the engine.

返回引擎提供的物品显示名。

## 88d659e2f3

>  Returns the custom display name, or an empty string when none is set.

返回自定义显示名，未设置时返回空字符串。

## 650efd478e

>  Returns the name shown when the item is hovered in the inventory.

返回在物品栏悬停查看此物品时显示的名称。

## fa3622fd86

>  Returns the raw untranslated name identifier.

返回未经翻译的原始名称标识符。

## af1392c679

>  Returns the survival-mode effect description. Items without effect text return an empty string.

返回生存模式下显示的物品效果说明。没有效果说明的物品返回空字符串。

## 4678bcae0a

>  The custom lore. The host gives an SNBT string list, parsed here into a `Vec<String>`.

自定义的描述文字。宿主给的是 SNBT 字符串列表，这里解析成 `Vec<String>`。

## b6051c314f

>  Returns the block identifiers this item is allowed to destroy in adventure mode.

返回此物品在冒险模式中可以破坏的方块标识符列表。

## f852443500

>  Returns the block identifiers this item is allowed to be placed on in adventure mode.

返回冒险模式中允许作为此物品放置表面的方块标识符列表。

## ccc9ed6723

>  The custom NBT of the item, the `tag` section. It goes through a dedicated slot rather
>  than `PIER_ISTR_USER_DATA`: the content is the same and the dedicated slot saves one
>  property-number dispatch on the host side.

物品的自定义 NBT，也就是 `tag` 段。它走专用的槽位，没有用 `PIER_ISTR_USER_DATA`：内容一样，专用槽位让宿主少做一次属性编号的分派。

## 54de57b960

>  Returns the engine tint as red, green and blue channels in `0..=255`.

返回引擎计算的物品颜色，红、绿、蓝各通道范围均为 `0..=255`。

## 31c36aa53f

>  Sets the custom display name on this snapshot.

设置此快照的自定义显示名。

## b5704d4eb4

>  Removes the custom display name from this snapshot.

移除此快照的自定义显示名。

## 074e2a0bbe

>  Sets the current durability damage value.

设置当前的耐久损耗值。

## ad5adc1d8e

>  Sets the stack count on this snapshot.

设置此快照的堆叠数量。

## 5dae775049

>  Sets or clears the unbreakable flag.

设置或清除不可破坏标志。

## 64d7e1624d

>  Applies damage as if the item had been used, including break behavior.

按物品被使用时的规则扣除耐久，并处理物品损坏。

## 499aa0b4c3

>  Sets the anvil repair cost stored on the item.

设置保存在物品上的铁砧修复费用。

## 706403116b

>  Removes all lore lines from the item.

清除物品的所有描述文字行。

## 48c6567256

>  Removes all enchantments from the item.

清除物品的全部附魔。

## ce9443bfd3

>  Replaces the item lore with the supplied lines.

使用给定的各行文字替换物品描述。

## 058055ef36

>  Replaces the list of blocks this item can destroy in adventure mode.

替换此物品在冒险模式下可以破坏的方块列表。

## 04b73fe97b

>  Replaces the list of blocks this item can be placed on in adventure mode.

替换冒险模式下允许作为此物品放置表面的方块列表。

## 6c73330c6d

>  Adds an enchantment. A level of 0 removes it, as far as the engine is concerned.

添加一个附魔。等级为 0 时，在引擎看来就是移除它。

## 6b68051ae3

>  Returns the enchantments attached to this item snapshot.

返回物品快照中保存的附魔。

## d14f379818

>  Replaces the whole enchantment set and returns a new item.

替换整组附魔，返回一个新物品。

## 80397f69b2

>  Compares the snapshots with Bedrock's `matchesItem`. Stack counts may differ;
>  item identity, auxiliary value and item data are compared by the engine.
>  Returns `Err` if the host does not provide item comparison.

调用 Bedrock 的 `matchesItem` 比较物品快照。两组物品的数量可以不同；物品标识、附加值和物品数据由引擎比较。宿主未提供此能力时返回 `Err`。

## 7e172c53ea

>  One enchantment.

一个附魔。

## 190538423e

>  Containers: the four on a player, plus the one at a coordinate in the world.
>
>  On the ABI a container is an owner plus which one, a `PierContainerRef`, and not a
>  pointer. A `Container` value can therefore be kept indefinitely: it resolves again on
>  every call and still points at the right thing after a player leaves and rejoins.
>
>  # Call [`Container::refresh`] after writing
>
>  `set_item`, `add_item` and `clear` go through `Container::setItem`, which changes only
>  the server copy and sends no packet. The client keeps rendering what it last received
>  until the player clicks a slot and it resynchronizes passively. One `refresh` after a
>  bulk change pushes the whole container across. It must not be called per slot in a
>  loop, since it pushes the whole container and doing so per slot is a packet storm.

容器：玩家身上的四个，加上世界里某个坐标处的那一个。

在 ABI 上，容器是「所有者 + 哪一个」，即 `PierContainerRef`，不是指针。所以 `Container` 值可以一直保存：它每次调用都重新解析，玩家离开又回来以后，仍然指向正确的东西。

**写完以后调用 [`Container::refresh`]**

`set_item`、`add_item` 和 `clear` 都经 `Container::setItem` 写入，它只改服务器上的副本，不发送任何数据包。客户端继续显示它最后收到的内容，直到玩家点一下某个格子，被动地重新同步。批量修改之后调用一次 `refresh`，就会把整个容器推过去。不能在循环里每改一格调用一次：它推送的是整个容器，每格一次会发出大量数据包。

## c337949d02

>  A reference to one container.

对一个容器的引用。

## 34d86f31a9

>  One container on a player. Rarely called directly; the `Player::inventory()` family is
>  the usual route.

玩家身上的某个容器。很少直接调用，通常走 `Player::inventory()` 这一族方法。

## 2595cf1187

>  A block container at a coordinate in the world.

世界里某个坐标处的方块容器。

## 70c1f7f9a1

>  Returns the kind of container represented by this handle.

返回此句柄所指容器的种类。

## 23173159b5

>  The coordinate of a block container. A player container gives `None`, since it is not
>  on a cell.

方块容器的坐标。玩家的容器返回 `None`，因为它不在某个格子上。

## e3eafd8342

>  The slot count.
>
>  Failing to resolve, because the player left or that cell holds no container, returns
>  `Err` and not 0: a 0 would make a caller's `for i in 0..size` run zero times in
>  silence (contract §5.2).

格子数量。

解析失败（玩家离开了，或者那一格没有容器）时返回 `Err`，不返回 0：返回 0 会让调用方的 `for i in 0..size` 悄无声息地一次都不执行（契约 §5.2）。

## 228caff180

>  What is in one slot. An empty slot gives the SNBT of the air item and is not an error.

某一格里的东西。空格子给出空气物品的 SNBT，不算错误。

## bd5ec42bd3

>  Every slot.
>
>  One slot failing to read fails the whole thing rather than being skipped: a listing
>  missing a few items gives the wrong answer to what is in this chest.

每一格。

有一格读不出来就整体失败，不会跳过：少了几个物品的清单，对「这个箱子里有什么」给出的是错误的答案。

## 9a51ca8b62

>  Writes one slot. Remember [`Container::refresh`] afterwards.

写入某一格。之后记得调用 [`Container::refresh`]。

## a9326b68ed

>  Puts one in and lets the engine pick the slot.
>
>  A full container is an `Err` and not a silent discard, whose symptom is a player's
>  items vanishing.

放进去一个，由引擎挑选格子。

容器满了时返回 `Err`，不会悄悄丢弃；悄悄丢弃的症状是玩家的物品凭空消失。

## 5a3054837d

>  Takes `count` items out of one slot.

从某一格取出 `count` 个物品。

## 5bc8a2e989

>  Removes every item from the container.
>
>  For player-owned containers, call [`Container::refresh`] after clearing so the client
>  receives the updated contents.

清空容器的全部物品。对于玩家的容器，清空后调用 [`Container::refresh`] 可将新内容同步给客户端。

## bd4da148ef

>  Resends the whole container to its owner.
>
>  A block container returns `Err`: a chest has no single owner to send to and its
>  viewers are refreshed by the engine's own container transaction path. That is a host
>  rule and not a choice of this layer.

把整个容器重新发给它的主人。

方块容器返回 `Err`：箱子没有唯一的主人可以发送，正在看它的玩家由引擎自己的容器事务流程刷新。这是宿主的规则，这一层只是照着做。

## b28f917280

>  The kind of a container. The values align with `PierContainerRef::which`.

容器的种类。取值和 `PierContainerRef::which` 对齐。

## 3db9083c59

>  Returns the numeric discriminator used by the Pier ABI.

返回 Pier ABI 使用的数值类型标记。

## c976a46574

>  A block container has no single owner and therefore cannot be resynchronized; see
>  [`Container::refresh`].

方块容器没有唯一的主人，因此不能重新同步；见 [`Container::refresh`]。

## 3eeab165ab

>  Events: subscribing, reading a payload, editing it, cancelling.
>
>  # A missing key and a value of 0 must stay apart
>
>  Contract §5.1 records a land-protection bypass: an event in a custom dimension could
>  not read `dim`, the consumer wrote `unwrap_or(0)` and treated it as the overworld, and
>  it was allowed with nothing logged. [`Event`] therefore offers typed access, where a
>  missing key and a type mismatch are two different errors.
>
>  It also recognizes `_unresolved`, a marker the host injects when it cannot resolve the
>  source of an event. Methods such as [`Event::dim`] return `Err` on it, so a protection
>  decision fails closed instead of continuing with an invented 0.
>
>  [`Wiring`] does chained batch subscription and holds the handles together.

事件：订阅、读取载荷、修改载荷、取消。

**缺少的键和值为 0 必须分开**

契约 §5.1 记录了一次领地保护绕过：自定义维度里的一个事件读不到 `dim`，使用方写了 `unwrap_or(0)`，把它当成主世界，结果放行了，日志里什么都没有。所以 [`Event`] 提供带类型的访问方式，缺少键和类型不符是两种不同的错误。

它还识别 `_unresolved`，这是宿主解析不出事件来源时注入的标记。[`Event::dim`] 这类方法遇到它会返回 `Err`，保护判断因此会以拒绝收场，不会拿一个编出来的 0 继续往下走。

[`Wiring`] 用来链式批量订阅，并把句柄放在一起保管。

## 530b0f0094

>  Subscribes to an event. The handler must implement `Fn + Send + Sync`; use interior
>  mutability for captured state while editing the per-dispatch `Event` through `&mut`.
>
>  ```ignore
>  let l = event::subscribe(names::PLAYER_CHAT, |ev| {
>      let Ok(msg) = ev.str_at("message") else { return };
>      if !msg.contains("badword") { return; }
>      // cancel() returns a Result: an event that cannot be blocked says why and where.
>      if let Err(e) = ev.cancel() {
>          Logger::get().error(&format!("the chat filter did not take effect: {e}"));
>      }
>  })?;
>  ```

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

## ad1f947782

>  Subscribes with a priority.

按指定的优先级订阅。

## 7c38c1330e

>  Every event id the host knows, from the registry plus every synthetic event.
>
>  Reading it beats guessing when an event name is misspelled.

宿主知道的所有事件 id，来自注册表，加上所有合成事件。

事件名拼错时，读一读它比去猜强。

## 8bfb4f15e0

>  Lists registered IDs only when the host confirms that the registry and all providers
>  were visited. A missing checked capability or partial callback stream is not an empty list.

只有在宿主确认注册表和所有提供方都遍历过之后才列出已注册的 ID。缺少已检查的能力，
 或回调流不完整，都不等于空列表。

## 9127a4ef35

>  Whether this host knows a given event id.

这个宿主是否知道某个事件 id。

## 3b336aad8c

>  One event dispatch. This is what a callback receives.
>
>  It lives only for the duration of the callback and must not be stored, which the
>  lifetime parameter also prevents.

一次事件分发，也就是回调收到的东西。

它只在回调期间存在，不能保存下来，生命周期参数也会阻止这样做。

## 04f6544bc0

>  The event id, such as `"ll::event::player::PlayerChatEvent"` or the synthetic
>  `"BlockDestroyEvent"`.

事件 id，例如 `"ll::event::player::PlayerChatEvent"`，或者合成事件 `"BlockDestroyEvent"`。

## 9fc8ab2e54

>  The raw payload SNBT. The most direct thing while debugging.

原始的载荷 SNBT。调试时最直接。

## 7ba1de333f

>  The parsed payload. Parsed on the first call and reused afterwards.

解析后的载荷。第一次调用时解析，之后复用。

## ecf718987d

>  Returns `None` rather than an error when the payload cannot be parsed, for an
>  observing listener that treats an unparsable payload as no event at all.

载荷解析不了时返回 `None`，不报错。给把解析不了的载荷当作没有事件的观察型监听器用。

## 93a6a0569f

>  Reads a string by path. A missing key and a type mismatch both name the key.

按路径读取一个字符串。缺少键和类型不符，都会在错误里写出键名。

## c1cf694590

>  Reads an integer payload field, returning an error when it is absent or has another type.

读取事件数据中的整数字段。字段缺失或类型不符时返回错误。

## de51b193c1

>  Reads an integer payload field and checks that it fits in `i32`.

读取事件数据中的整数字段，并检查其值是否在 `i32` 范围内。

## 7cae789731

>  Reads a numeric payload field as `f64`.

将事件数据中的数值字段读为 `f64`。

## 85f1b2e129

>  Reads a boolean payload field, preserving missing and wrong-type errors.

读取事件数据中的布尔字段，并区分字段缺失和类型不符的错误。

## 149f249275

>  The lenient form: `None` when it cannot be read, with no explanation. Only for cases
>  where not reading it does not matter.

宽松的写法：读不出来时返回 `None`，不说明原因。只用在读不到也无所谓的地方。

## 174d71db08

>  Reads an optional integer payload field; missing and invalid values both return `None`.

读取可选整数字段。字段缺失或值无效时均返回 `None`。

## bf2a87a888

>  The list of fields the host could not resolve, `_unresolved`.
>
>  When an event carries an Actor stub that is neither an online player nor present in
>  the runtime actor table, the host records the field name here. A non-empty list means
>  the payload is incomplete, and a protection decision should refuse rather than guess.
>  The list is empty too when the payload could not be parsed at all, which
>  [`Self::check_complete`] does not count as complete.

宿主没能解析的字段列表，即 `_unresolved`。

事件里带着的实体既不是在线玩家、也不在运行时的实体表里时，宿主会把字段名记在这里。列表不为空表示载荷不完整，保护判断应当拒绝，不要去猜。载荷根本解析不了时，列表也是空的，[`Self::check_complete`] 不会把这种情况算作完整。

## e587b4f142

>  Checks whether the payload is complete: it parsed, and `_unresolved` is empty. A
>  payload that did not parse is not complete, since nothing in it could be resolved.

检查载荷是否完整：解析成功，并且 `_unresolved` 为空。解析不了的载荷不算完整，因为里面什么都没能解析出来。

## 80c1670311

>  Which dimension the event happened in.
>
>  An unreadable value is an `Err`. An
>  earlier design had callers write `payload.i32_at("dim").unwrap_or(0)`, so every event
>  in a custom dimension, whose id is 3 or above, was judged to be in the overworld, and
>  land protection refusing in the overworld and allowing elsewhere was bypassed with
>  nothing logged.

事件发生在哪个维度。

读不出来时返回 `Err`。以前的设计让调用方写 `payload.i32_at("dim").unwrap_or(0)`，于是自定义维度（id 为 3 及以上）里的每个事件都被判定在主世界，在主世界拒绝、在别处放行的领地保护就这样被绕过了，日志里什么都没有。

## b86e025df7

>  The player identity inside an event.
>
>  Handles three shapes: the `_player:{name,xuid,uuid}` of a synthetic event, the
>  `_player` the host enriched, and an older event carrying only a name. Callers used to
>  have to know the differences themselves.

事件里的玩家身份。

处理三种形状：合成事件的 `_player:{name,xuid,uuid}`，宿主补充的 `_player`，以及只带名字的旧事件。以前调用方得自己知道这些区别。

## 336f6e3439

>  Reads integer block coordinates from `x`, `y`, `z`, `pos`, or the interaction target `blockPos`.
>  Flat fields take precedence when present. A partial position, a non-integer coordinate,
>  or a value outside the `i32` range returns an error.

从顶层的 `x`、`y`、`z`、`pos` 或交互目标 `blockPos` 读取整数方块坐标。顶层坐标优先，坐标不全、类型错误或超出 `i32` 范围时返回错误。

## 1ceafe2602

>  Reads `x`, `y`, `z`, `pos`, or the interaction target `blockPos` as `f64`.
>  Flat fields take precedence when present. Missing or non-numeric coordinates return an error.

从顶层的 `x`、`y`、`z`、`pos` 或交互目标 `blockPos` 读取 `f64` 坐标。顶层坐标优先，坐标缺失或类型错误时返回错误。

## 3140d23b35

>  Whether this event can be cancelled.
>
>  * `Some(true)`: it can;
>  * `Some(false)`: it cannot, and [`Event::cancel`] returns `Err`;
>  * `None`: it is not in the tables, being an event a third-party mod emits itself or a
>    new upstream event the tables have not caught up with. `cancel()` then writes back as
>    usual and nobody can confirm for you that it took effect.

这个事件能不能取消。

- `Some(true)`：能；
- `Some(false)`：不能，[`Event::cancel`] 会返回 `Err`；
- `None`：不在表里，可能是第三方模组自己发出的事件，也可能是表还没跟上的上游新事件。这时 `cancel()` 照常写回，但没有人能替你确认它是否生效。

## 2b6cfaef2a

>  Cancels this event.
>
>  An event that cannot be cancelled returns `Err` and says which event to block instead,
>  such as `PlayerStartDestroyBlockEvent` pointing at `PlayerDestroyBlockEvent`. Returning
>  `()` would let a protection mod believe it had blocked something, and that belief is
>  more dangerous than a crash, since a crash is at least visible.
>
>  An event that is not in the tables, where `can_cancel()` is `None`, does not stand in
>  the way: it writes back as usual and returns `Ok`. The SDK does not pretend to know
>  what it does not know.
>
>  An `Ok` means only that the cancel bit was written back to the host and not that the
>  engine stopped: some hook points sit half updated and the host does not accept a cancel
>  there at all. That boundary rests on the event documentation alone.

取消这个事件。

不能取消的事件返回 `Err`，并说明应该去拦哪个事件，比如 `PlayerStartDestroyBlockEvent` 会指向 `PlayerDestroyBlockEvent`。如果返回 `()`，保护模组会以为自己拦住了，这种误会比崩溃更危险，因为崩溃至少看得见。

不在表里的事件（`can_cancel()` 为 `None`）不受阻拦：照常写回，返回 `Ok`。SDK 不假装知道自己不知道的事。

`Ok` 只表示取消位已经写回给宿主，并不表示引擎停下了：有些钩子点处于更新到一半的状态，宿主在那里根本不接受取消。这个边界只写在事件文档里。

## 1082c48b9b

>  Cancels without caring whether cancelling is possible.
>
>  There is one legitimate use: a generic forwarding or proxy component where the event id
>  arrives at runtime and failing to block simply has to be accepted. Business code uses
>  [`Event::cancel`] and handles the `Err`.

不管能不能取消，都去取消。

只有一种正当的用法：通用的转发或代理组件，事件 id 在运行时才知道，拦不住也只能接受。业务代码请用 [`Event::cancel`]，并处理 `Err`。

## 062ca423ec

>  Undoes an earlier cancel by writing `cancelled` back to 0.
>
>  For a two-stage decision that blocks first, decides, and then finds it may allow. Note
>  that it undoes only a cancel written by this callback itself: a cancel another mod made
>  at an earlier priority cannot be undone, and the host bus does not allow a veto to be
>  turned back into an approval either.

把 `cancelled` 写回 0，撤销之前的取消。

用于「先拦下、再判断、结果发现可以放行」的两段式决策。注意它只能撤销这个回调自己写的取消：别的模组在更早的优先级上做的取消撤销不了，宿主的事件总线也不允许把否决变回同意。

## 159c9146f9

>  Selects one action supported by this engine decision event. The first nonempty action in listener priority order wins.

选择该决策事件支持的动作。按监听优先级采用第一个非空动作。

## 92734226bc

>  Edits one field of the payload.
>
>  The write-back is a difference: only the keys really touched go back to the host and
>  untouched ones stay as they are, so two mods on the same event do not erase each
>  other's edits.

修改载荷里的一个字段。

写回的是差异：只有真正碰过的键会交还给宿主，没碰过的保持原样，所以同一个事件上的两个模组不会抹掉彼此的修改。

## 34e2c2d558

>  An arbitrary rewrite. The closure receives a mutable copy of the payload.
>
>  This is the one path that copies the whole payload; [`Event::set`] and
>  [`Event::cancel`] write only the keys they touch.

任意改写。闭包收到载荷的一份可变副本。

这是唯一会复制整个载荷的路径；[`Event::set`] 和 [`Event::cancel`] 只写它们碰过的键。

## e264669be0

>  Reads the actual stack and its custom data from [`names::PLAYER_USE_ITEM`],
>  [`names::PLAYER_INTERACT_BLOCK`], or [`names::PLAYER_ITEM_USE_START`].

从 [`names::PLAYER_USE_ITEM`]、[`names::PLAYER_INTERACT_BLOCK`] 或 [`names::PLAYER_ITEM_USE_START`] 读取这次操作实际使用的物品及其自定义数据。

## 25b734b96a

>  Reads the target of [`names::PLAYER_INTERACT_BLOCK`]. `None` means the engine supplied no block.

读取 [`names::PLAYER_INTERACT_BLOCK`] 的目标方块。引擎没有传入方块时返回 `None`。

## 5e8f1c0c23

>  Returns the entity created by [`names::SPAWNED_MOB`]. A failed spawn produces `Ok(None)`.

读取 [`names::SPAWNED_MOB`] 实际创建的实体。生成失败时返回 `Ok(None)`。

## fc580e6225

>  Replaces the stack returned from [`names::PLAYER_ITEM_USE_FINISH`]. The host writes to the
>  engine's item argument; it does not use the selected slot as temporary storage.
>  The caller supplies a nonempty stack and accounts for any source inventory change.

在 [`names::PLAYER_ITEM_USE_FINISH`] 中替换引擎返回的物品栈。宿主直接写回物品参数，不借用选中槽位。调用者提供非空物品栈，并自行更新来源槽位。

## 7833f3cb4f

>  Restores movement on the player being loaded without looking up a not-yet-online player.
>  Only accepted on [`names::PLAYER_LOADED`]. Speeds and time scale must be finite and nonnegative.

直接在正在读档的玩家上恢复移动状态，无需查找尚未上线的玩家。仅用于 [`names::PLAYER_LOADED`]。速度和时间倍率必须是非负有限数。

## e1c38eaf04

>  Batch subscription, holding the handles together.
>
>  Two things over subscribing by hand: a failed subscription is not silent, since
>  failures are recorded in [`Wiring::failures`] and `arm()` can fail as a whole, and the
>  tag goes into the log so the failing entry can be located.
>
>  ```ignore
>  let wiring = Wiring::new("plots")
>      .on(names::PLAYER_DESTROY_BLOCK, "protect-break", |ev| { ... })
>      .at(names::PLAYER_DISCONNECT, Priority::Low, "forget", |ev| { ... })
>      .arm()?;                       // any failure fails the whole thing
>
>  // wiring going out of scope unsubscribes everything
>  ```

批量订阅，并把句柄放在一起保管。

比手动订阅多两点：订阅失败不会悄无声息，失败会记在 [`Wiring::failures`] 里，`arm()` 也可以整体失败；标签会写进日志，方便找到失败的那一项。

```rust
let wiring = Wiring::new("plots")
    .on(names::PLAYER_DESTROY_BLOCK, "protect-break", |ev| { ... })
    .at(names::PLAYER_DISCONNECT, Priority::Low, "forget", |ev| { ... })
    .arm()?;                       // 任何一项失败，整体都失败

// wiring 离开作用域时，全部订阅都会取消
```

## 3935edbe3d

>  Creates an event wiring group owned by the named mod.

创建归指定模组所有的事件订阅组。

## 5c18cde666

>  Adds a subscription at Normal priority. `tag` is used only for logging.

以 Normal 优先级添加一个订阅。`tag` 只用于日志。

## 95abe202b5

>  Adds a subscription at a given priority.

以指定的优先级添加一个订阅。

## cd299aa087

>  Performs the subscriptions. Any failure fails the whole thing and the ones that
>  succeeded are unsubscribed before returning, because half-attached protection is more
>  dangerous than none: some points block and some do not, and nobody knows which.

执行订阅。任何一项失败都让整体失败，已经成功的会在返回前取消订阅，因为挂了一半的保护比没有保护更危险：有的点拦得住，有的拦不住，没有人知道是哪些。

## e9461c563f

>  The lenient form: failures are recorded and successes attach as usual. Suited to an
>  optional feature that is nice to have.

宽松的写法：失败的记录下来，成功的照常挂上。适合有了更好、没有也行的可选功能。

## 74a470e661

>  The ones that did not attach, as (tag, reason).

没有挂上的那些，形如 (标签, 原因)。

## 6be8d65afa

>  How many attached.

挂上了多少个。

## 154f7e1e78

>  Switches everything to no automatic unsubscription, living until the mod unloads.

全部改为不自动取消订阅，一直存活到模组卸载。

## 33957d03ba

>  The player identity inside an event.
>
>  The three fields each have their own use and must not be mixed:
>  * `xuid` is unique and cannot be changed, and is the only key for permissions or
>    economy. It may be empty in offline mode.
>  * `uuid` is equally stable and suits a save key.
>  * `name` is for display. A player can change their display name, and host name
>    resolution falls back to the display name when the account name misses (see
>    `bridge::resolvePlayer`), so it must not be used as an identity.

事件里的玩家身份。

三个字段各有各的用处，不能混用：

- `xuid` 唯一且不可更改，是权限或经济判断唯一能用的键。离线模式下可能为空。
- `uuid` 同样稳定，适合用作存档的键。
- `name` 用于显示。玩家可以改显示名，宿主解析名字时，账号名对不上就会退回到显示名（见 `bridge::resolvePlayer`），所以不能拿它当身份。

## ca12594e19

>  Returns a selector usable for calling the API.
>
>  The xuid comes first, since it cannot be forged. An empty xuid, in offline mode, falls
>  back to the uuid and then to the name. On a fall back to `Name`,
>  [`crate::game::selector::PlayerSel::is_stable`] is false, which a permission or economy decision should treat
>  with care, since a name goes through the display-name fallback; see the `sel` module.

返回可用于调用 API 的玩家选择器。优先使用经过身份验证的 XUID。离线模式下 XUID 为空时依次使用 UUID 和名称。退回到名称时，[`crate::game::selector::PlayerSel::is_stable`] 为假，因为选择器也可能匹配可更改的显示名。权限和经济操作应考虑这一点。参见 `selector` 模块。

## 47b70908b2

>  Whether there is a reliable identity, an xuid or a uuid. Ask this before using one as
>  a permission key.

有没有可靠的身份，即 xuid 或 uuid。拿它当权限的键之前，先问一下这个。

## bc9e6122d5

>  A subscription handle. Dropping it unsubscribes.
>
>  [`Listener::forget`] keeps it alive until the mod unloads. The host removes whatever
>  remains at unload, really calling `removeListener` and reporting a failure rather than
>  staying silent.

订阅句柄。丢弃它就会取消订阅。

[`Listener::forget`] 让它一直存活到模组卸载。卸载时宿主会移除剩下的订阅，真的调用 `removeListener`，失败了会报告，不会不声不响。

## bb05f0f0c0

>  The id of the subscribed event.

所订阅的事件的 id。

## 9c9dbaac0e

>  Gives up automatic unsubscription. The closure leaks with it and lives until the
>  process ends.

放弃自动取消订阅。闭包随之泄漏，一直存活到进程结束。

## e90ff7e1ba

>  Dispatch priority. A lower value runs first, aligned with 0..4 in the ABI.

分发的优先级。值越小越先运行，和 ABI 里的 0 到 4 对齐。

## c30f46ee56

>  Movement settings restored before the player's initial ability synchronization.
>  Each `None` leaves that field unchanged. Listeners claim individual fields in priority order.

在玩家能力首次同步前恢复移动设置。`None` 保留该字段的值；各字段由优先级最高且设置了它的监听者决定。

## 86e3e03e9f

>  The block argument captured when this listener receives a player interaction.

监听器收到玩家交互事件时，从该次调用取得的目标方块信息。

## 521fc782f7

>  An earlier generation called this `EventRef`. The name is kept and points at the same
>  type.

早先的一代管它叫 `EventRef`。这个名字保留着，指向同一个类型。

## a250a3799d

>  An earlier generation called the priority `EventPriority`.

早期版本将此优先级类型命名为 `EventPriority`。

## c99066363a

>  Event id constants.
>
>  An event id is a string, and the cost of a typo is a subscription that succeeds
>  silently while the callback never fires once. The host reports a failed resolution
>  and lists nearby ids (§5.3), and these constants move that to compile time.
>
>  Two kinds. A registry event always gets the full name `ll::event::<ClassName>`, with
>  no category segment in between. The host accepts a unique suffix too, but a suffix
>  becomes ambiguous once upstream adds an event of the same name. A synthetic event, a
>  bare name, fills a point LL does not cover. Its source may be a Pier detour or a
>  listener to another loaded mod's hook event.
>
>  Each entry states whether it can be cancelled. Calling `Event::cancel()` on an event
>  that cannot be returns an error naming the event to block instead, so a listener cannot
>  mistake an observation for a successful veto.

事件 ID 常量。

事件 ID 是字符串。拼写错误会让订阅成功但回调永远不触发。宿主会报告解析失败并列出相近的 ID（§5.3），这些常量把这种错误提前到编译期。

注册表事件使用完整名称 `ll::event::<类名>`，中间没有分类段。宿主也接受唯一后缀，但上游加入同名事件后，后缀会产生歧义。合成事件使用裸名称，补充 LL 未覆盖的事件点。它的数据源可以是 Pier 的 detour，也可以是对其他已加载模组 hook 事件的监听器。

每项都说明是否可以取消。对不可取消的事件调用 `Event::cancel()` 会返回错误，并指出应该拦截哪个事件，防止监听器把观察结果当作成功的否决。

## e7fc645442

>  The namespaces in the LL headers, not a suffix match on arbitrary provider IDs.
>  Only remove an inline namespace when the class is actually declared in it.

LL 头文件中的命名空间，而不是对任意提供方 ID 做后缀匹配。
 只有当类确实声明在某个内联命名空间里时，才去掉这个命名空间。

## 306eee805c

>  Whether this event can be cancelled.
>
>  * `Some(true)`: it can, and `Event::cancel()` takes effect;
>  * `Some(false)`: it cannot, and `cancel()` returns `Err` saying which event to block;
>  * `None`: it is not in the tables. An event a third-party mod emits itself, or a new
>    upstream event these tables have not caught up with, both land here. `cancel()` writes
>    back as usual and blocks nothing, and it can confirm nothing on the caller's behalf.

这个事件能不能取消。

- `Some(true)`：能，`Event::cancel()` 会生效；
- `Some(false)`：不能，`cancel()` 会返回 `Err`，说明应该去拦哪个事件；
- `None`：不在表里。第三方模组自己发出的事件，或者这些表还没跟上的上游新事件，都会落在这里。`cancel()` 照常写回，什么都拦不住，也无法替调用方确认任何事情。

## b34f15340a

>  Why an observation-only event cannot be cancelled, and which event to block instead.

只能观察的事件为什么不能取消，以及应该改去拦哪个事件。

## e819ef182e

>  Client key input before game handling. Read keyCode and action (0 up, 1 down); cancel to intercept.

游戏处理前的客户端按键输入。keyCode 为键码；action 为 0 表示松开、1 表示按下。取消事件可拦截按键。

## 8f8b975694

>  Cancellable, as a `Cancellable<ServerPlayerEvent>`. Cancelling refuses the join.

可以取消，类型是 `Cancellable<ServerPlayerEvent>`。取消就是拒绝加入。

## cf508e8f45

>  Cancellable.

可以取消。

## d69c68f89a

>  Observation only; the player is already leaving and cannot be stopped.

只能观察；玩家已经在离开，拦不住。

## 7637154f67

>  Observation only.

只能观察。

## 92626f9a43

>  Cancellable. The payload carries `message`, and editing it rewrites what was said.

可以取消。载荷里有 `message`，修改它就改写了说的话。

## a1c215e706

>  Cancellable. A player mined a block.

可以取消。玩家挖掉了一个方块。

## 94e95767ed

>  Cancellable. `PlayerPlacingBlockEvent` is about to place while `Placed` is already done.

可以取消。`PlayerPlacingBlockEvent` 是即将放置，`Placed` 是已经放好。

## 57a74ff43d

>  Observation only; it is already done. Use [`PLAYER_PLACING_BLOCK`] to block it.

只能观察；已经放好了。要拦请用 [`PLAYER_PLACING_BLOCK`]。

## ed1ab63199

>  Cancellable. Right-clicking a block: opening a chest, pressing a button, using a tool.

可以取消。右键点方块：开箱子、按按钮、使用工具。

## 8b839aacd9

>  Cancellable. Banning a food or a potion is blocked here and not at
>  [`PLAYER_USE_ITEM_COMPLETE`].

可以取消。禁止某种食物或药水要在这里拦，不要在 [`PLAYER_USE_ITEM_COMPLETE`] 拦。

## 3adcb0b9e8

>  Cancellable. Note that it cannot tell attacking a player from attacking a mob; that
>  needs [`PLAYER_ATTACK_TARGET`], a synthetic event whose payload carries `targetIsPlayer`.

可以取消。注意它分不清攻击的是玩家还是生物；要区分得用 [`PLAYER_ATTACK_TARGET`]，那是一个合成事件，载荷里带着 `targetIsPlayer`。

## 4bfcb9c870

>  Cancellable. LeviLamina sends a position correction to the player when cancelled.

可取消。取消后，LeviLamina 会向玩家发送位置校正。

## d446a30c31

>  Cancellable, since the base `PlayerSneakEvent` is a `Cancellable<>`.

可以取消，因为基类 `PlayerSneakEvent` 是 `Cancellable<>`。

## cc7660e600

>  Cancellable, as above.

可以取消，同上。

## 0cf51c6202

>  Observation only: `PlayerSprintEvent` is not Cancellable, unlike Sneak.

只能观察：和潜行不同，`PlayerSprintEvent` 不是 Cancellable。

## 647fcc2332

>  Observation only, as above.

只能观察，同上。

## 7df58a48de

>  Base class for left clicks. Subscribe to PLAYER_ATTACK, PLAYER_DESTROY_BLOCK or PLAYER_SWING on BDS.

左键事件的基类。在 BDS 上可订阅 `PLAYER_ATTACK`、`PLAYER_DESTROY_BLOCK` 或 `PLAYER_SWING`。

## f6844e0e09

>  Base class for right clicks. Subscribe to PLAYER_INTERACT_BLOCK, PLAYER_USE_ITEM or PLAYER_PLACING_BLOCK on BDS.

右键事件的基类。在 BDS 上可订阅 `PLAYER_INTERACT_BLOCK`、`PLAYER_USE_ITEM` 或 `PLAYER_PLACING_BLOCK`。

## 39ec225f69

>  Observation only: `MobEvent` is not Cancellable.

只能观察：`MobEvent` 不是 Cancellable。

## f5f554e22e

>  Observation only; it is already done.

只能观察；已经发生了。

## 4e2c64b145

>  Observation only. Block changes are blocked through [`PLAYER_PLACING_BLOCK`],
>  [`PLAYER_DESTROY_BLOCK`] or [`BLOCK_DESTROY`], the last of which covers non-player sources.

只能观察。方块的变化要通过 [`PLAYER_PLACING_BLOCK`]、[`PLAYER_DESTROY_BLOCK`] 或 [`BLOCK_DESTROY`] 来拦，最后一个覆盖非玩家的来源。

## 8f3cb560c1

>  LeviLamina publishes this event before the server sub-tick runs.

LeviLamina 在服务器子刻开始时发布此事件。

## e639b5cbc5

>  Fires before the server dispatches a command entered by a player. Cancelling stops execution.
>  Commands run directly by [`Player::execute_command`](crate::Player::execute_command) use the registrar.

服务器分发玩家输入的命令前触发。取消后命令不会执行。[`Player::execute_command`](crate::Player::execute_command) 直接通过命令注册器运行。

## 74740b3273

>  Cancellable. Something removed this cell, without asking who.
>
>  It fills the largest gap: an enderman taking a grass block, a wither smashing a wall,
>  a creeper crater, a silverfish burrowing into stone, `/setblock ... destroy`, another
>  plugin calling destroyBlock. None of these fired any event before, and plot protection
>  could only watch blocks vanish.
>
>  Payload: `x` `y` `z` `dim` `dropResources` `block`.
>  Note there is no who: the engine already dropped the source at this layer, and
>  inventing one would only mislead.

可以取消。有东西移除了这一格，不问是谁。

它补上了最大的一块空缺：末影人搬走草方块、凋灵撞碎墙、苦力怕炸出的坑、蠹虫钻进石头、`/setblock ... destroy`、另一个插件调用 destroyBlock。以前这些都不触发任何事件，地皮保护只能看着方块消失。

载荷：`x` `y` `z` `dim` `dropResources` `block`。注意里面没有「是谁」：引擎在这一层已经丢掉了来源，编一个出来只会误导人。

## e7a2429e70

>  Cancellable. Cancelling means the explosion does not happen at all, damage and blocks
>  alike.
>  Payload: `x` `y` `z` `dim` `radius` `maxResistance` `fire` `breaksBlocks`
>  `underwater` `sourceIsPlayer` `sourceId` `source`, and `partial` when a field could
>  not be read.

可以取消。取消就是这次爆炸完全不发生，伤害和方块都不受影响。

载荷：`x` `y` `z` `dim` `radius` `maxResistance` `fire` `breaksBlocks` `underwater` `sourceIsPlayer` `sourceId` `source`，有字段读不出来时还带 `partial`。

## 4bf50867e3

>  Cancellable. Water or lava is about to spread into a cell. It blocks a neighbor pouring
>  water on their own ground and having it flow across: the pour is legitimate and the
>  spreading step is the crossing.
>  Payload: the target cell `x` `y` `z` `dim`, the source cell `fromX` `fromY` `fromZ`,
>  plus `direction` and `liquid`.
>
>  A hot path: liquid spreads every tick, so the test has to be cheap.

可以取消。水或岩浆即将流进一格。用来拦这种情况：邻居在自己的地上倒水，水却流过了边界；倒水本身是合法的，流过去的那一步才越界。

载荷：目标格 `x` `y` `z` `dim`，来源格 `fromX` `fromY` `fromZ`，以及 `direction` 和 `liquid`。

这是热路径：液体每刻都在扩散，所以判断必须很快。

## 94a942a274

>  Cancellable. Something fell from a height and trampled farmland into dirt, needing no
>  permission and leaving no log.
>  Payload: `x` `y` `z` `dim` `fallDistance` `byPlayer` `actor`, plus `_player` for a player,
>  and `partial` when a field could not be read.

可以取消。有东西从高处落下，把耕地踩回了泥土，不需要任何权限，也不留任何日志。

载荷：`x` `y` `z` `dim` `fallDistance` `byPlayer` `actor`，是玩家时还有 `_player`，有字段读不出来时还带 `partial`。

## 5b8a499c1d

>  Cancellable. A piston is about to push or pull a set of blocks. It blocks a cross-plot
>  piston machine.
>  Payload: the piston `x` `y` `z` `dim`, `facing:[x,y,z]` and `attached:[[x,y,z],...]`,
>  and `partial` when a field could not be read.

可以取消。活塞即将推动或拉回一组方块。用来拦跨地皮的活塞机器。

载荷：活塞的 `x` `y` `z` `dim`，`facing:[x,y,z]` 和 `attached:[[x,y,z],...]`，有字段读不出来时还带 `partial`。

## e80049c037

>  Cancellable. Two chests are about to pair into a double chest.
>  A chest placed against the boundary pairs with the neighbor's, and opening the near half
>  shows everything in theirs. Container protection decides on the cell you clicked, and
>  that cell really belongs to the placer.
>  Payload: `x` `y` `z` `dim` `otherX` `otherY` `otherZ`, and `partial` when a field
>  could not be read.

可以取消。两个箱子即将合成一个大箱子。

贴着边界放的箱子会和邻居的箱子合并，打开靠自己这边的一半，就能看到对方那边的所有东西。容器保护按你点的那一格做判断，而那一格确实属于放箱子的人。

载荷：`x` `y` `z` `dim` `otherX` `otherY` `otherZ`，有字段读不出来时还带 `partial`。

## 616a48af76

>  Cancellable. Cancelling means the drop is not spawned and the item disappears rather
>  than lying on the ground.
>  For anti-duplication and drop ownership. Payload: `x` `y` `z` `dim` `item` `count`
>  `throwTime`
>  `sourceIsPlayer` `source`, and `partial` when a field could not be read.

可以取消。取消就是不生成这个掉落物，物品直接消失，不会躺在地上。

用于防刷和掉落物归属。载荷：`x` `y` `z` `dim` `item` `count` `throwTime` `sourceIsPlayer` `source`，有字段读不出来时还带 `partial`。

## eb80998645

>  Observation only. A weather change. Payload: `rainLevel` `rainTime` `lightningLevel`
>  `lightningTime`.

只能观察。天气变化。载荷：`rainLevel` `rainTime` `lightningLevel` `lightningTime`。

## e3b54f18b5

>  Cancellable through the engine's own `NotPossibleHere`, so the client shows the vanilla
>  message.
>  For someone else's bed, a game mode where the night must not be skipped, and a dimension
>  where a bed is a bomb.

可以取消，取消时用引擎自己的 `NotPossibleHere`，所以客户端显示的是原版的提示。

用于别人的床、不能跳过夜晚的玩法，以及床会爆炸的维度。

## b5c4996fe5

>  Observation only: the return is a reference to the item in the new slot, and cancelling
>  would mean inventing one out of nothing.
>  Payload: `from` `to` `item` `dim` `_player`.

只能观察：返回值是新槽位里那个物品的引用，取消就意味着凭空编出一个物品。

载荷：`from` `to` `item` `dim` `_player`。

## de00a71fd2

>  Observation only: cancelling here leaves the player holding the item forever. Finishing
>  eating, drinking or lowering a spyglass.
>  Banning a food blocks the start of the use at [`PLAYER_USE_ITEM`].

只能观察：在这里取消，玩家会一直拿着这个物品放不下来。吃完、喝完，或者放下望远镜时触发。

禁止某种食物，要在 [`PLAYER_USE_ITEM`] 拦住使用的开始。

## e59d99f2db

>  Cancellable. A player swaps equipment with an armor stand, which is neither a container
>  nor a block, so neither protection sees it.

可以取消。玩家和盔甲架交换装备；盔甲架既不是容器也不是方块，两种保护都看不到它。

## c8279c4893

>  Cancellable. Left-clicking an item frame to take the item: not breaking a block, since
>  the frame remains, and not hitting an actor, since the frame is a block.

可以取消。左键点物品展示框取出物品：展示框还在，所以不算破坏方块；展示框是方块，所以也不算攻击实体。

## 74c3432406

>  Cancellable. Rotating the item in a frame, the other half of the frame pair: the
>  attack half is [`PLAYER_ATTACK_ITEM_FRAME`]. Neither is a block place nor a hit on
>  an actor, so nothing else sees it.

可以取消。旋转展示框里的物品，是展示框这一对事件的另一半，攻击的那一半是 [`PLAYER_ATTACK_ITEM_FRAME`]。两者都不是放方块，也不是攻击实体，所以别的事件都看不到。

## 86948b1930

>  Cancellable. Editing the text of a sign already placed. Placing a sign is a block
>  place and was already covered; changing its text was neither a place nor an interact.

可以取消。修改一块已经放好的告示牌上的文字。放告示牌属于放方块，早就覆盖了；改文字既不是放置也不是交互。

## 8af0f52536

>  Cancellable. A player's client asks the server to move a stack between slots, to remove
>  one, or to consume the ingredients of a craft, as item stack requests applied one action
>  at a time. Cancelling returns the engine's own error result, which makes the client put
>  its screen back the way the server has it.
>  Payload: `action` `actionName` `amount` `srcContainer` `srcSlot` `dstContainer` `dstSlot`
>  `x` `y` `z` `dim` `_player`. `action` is the engine's action type number, `actionName` the
>  same as a lowercase word (`take`, `place`, `consume`, …), and the containers are its
>  container enum numbers. A removal or a consume has no destination worth reading, and its
>  `dst` fields are only what the client sent.

可取消。玩家的客户端请求服务器在槽位间移动一叠物品、移除一叠，或消耗合成材料；这些作为
 物品堆请求逐个动作执行。取消时返回引擎自己的错误结果，客户端会把界面恢复成服务器上的样子。
 载荷：`action` `actionName` `amount` `srcContainer` `srcSlot` `dstContainer` `dstSlot`
 `x` `y` `z` `dim` `_player`。`action` 是引擎的动作类型编号，`actionName` 是同一动作的小写
 单词（`take`、`place`、`consume` 等），容器是引擎容器枚举的编号。移除和消耗没有值得读的目标，
 它们的 `dst` 字段只是客户端发来的内容。

## c702b75d74

>  Cancellable. A player attacks a target. The payload carries `targetIsPlayer`, which is
>  how the pvp flag tells attacking a player from attacking a mob, and `targetKnown`: when
>  the target could not be read it is 0 and `targetIsPlayer` is 1, so a pvp rule refuses.
>  Updated hosts also supply `targetId` (an SNBT long) for a known target. Never infer it from a cell.

可取消。玩家攻击一个目标。载荷带 `targetIsPlayer`，PvP 开关靠它区分攻击玩家和攻击生物；
 还有 `targetKnown`：目标读不出来时它为 0，同时 `targetIsPlayer` 为 1，于是 PvP 规则会拒绝。
 更新过的宿主还会为已知目标提供 `targetId`（SNBT long）。不要从格子位置去推断它。

## 2549d51966

>  Cancellable. A player changes game mode, including through `/gamemode` and calls from
>  other plugins.

可以取消。玩家切换游戏模式，包括通过 `/gamemode` 和其他插件的调用。

## e6fa16a312

>  Cancellable. Dropping an item, covering both dropping by hand and dragging out of the
>  inventory UI.

可以取消。丢出物品，手动丢弃和从物品栏界面拖出去都算。

## 4b61ae80a7

>  Cancellable. Right-clicking an actor: villager trading, feeding an animal, shearing.
>  Updated hosts supply `targetId` (an SNBT long) for a known target, independent of position.

可取消。右键实体：村民交易、喂动物、剪羊毛。
 更新过的宿主会为已知目标提供 `targetId`（SNBT long），与位置无关。

## 53f112fb27

>  Cancellable. A player steps on a pressure plate or a tripwire. Throttled internally at
>  250 ms per (player, position).

可以取消。玩家踩上压力板或绊线。内部按（玩家，位置）节流，每 250 毫秒最多触发一次。

## 9b35d24bf2

>  Cancellable. As above, but for a non-player actor, using a separate throttle table.

可以取消。同上，但针对非玩家的实体，用的是另一张节流表。

## 7130073807

>  Cancellable. A player launches a projectile: a snowball, an ender pearl, an arrow, a
>  trident, a crossbow firework.

可以取消。玩家发射一个弹射物：雪球、末影珍珠、箭、三叉戟、弩射出的烟花。

## 7e2b0719f2

>  Cancellable. A player pushes an actor. Throttled internally.

可以取消。玩家推动一个实体。内部有节流。

## 88509e041d

>  Cancellable. A player mounts a vehicle.

可以取消。玩家骑上一个载具。

## 058bf452ff

>  Cancellable. A non-player actor mounts a vehicle, such as a villager in a boat or a pig
>  in a minecart.
>  The payload uses `passenger` and `passengerId` instead of `_player`.

可以取消。非玩家的实体骑上一个载具，比如村民坐船、猪坐矿车。

载荷用 `passenger` 和 `passengerId`，没有 `_player`。

## 3c0f0da1fc

>  Cancellable. A player picks up a projectile actor such as an arrow or a trident.

可以取消。玩家捡起一个弹射物实体，比如箭或三叉戟。

## 82b1284138

>  Cancellable. A player opens a container.

可以取消。玩家打开一个容器。

## cf2789af42

>  Observation only, emitted before origin, for recording who started mining which cell.

只能观察，在原函数之前发出，用于记录是谁开始挖哪一格。

## 15fd038bfc

>  Cancellable, and the target can be rewritten. A player changes dimension, from any
>  cause: a portal, a teleport, `/execute in`, a respawn.
>
>  Payload: `from` `from_x` `from_y` `from_z` `to` `to_x` `to_y` `to_z` `use_portal` `respawn` `_player`.
>  `use_portal` is what separates walking into a portal from being teleported, and a rule
>  that treats the two alike will surprise whoever wrote it.
>
>  Answering with `to`, or with all three of `to_x` `to_y` `to_z`, reroutes the transfer;
>  the engine then performs it itself. Teleporting from the callback instead re-enters
>  this event while the player still stands in the portal, and repeats every tick.

可取消，且可以改写目标。玩家因任何原因更换维度：传送门、传送、`/execute in`、重生。

 载荷：`from` `from_x` `from_y` `from_z` `to` `to_x` `to_y` `to_z` `use_portal` `respawn` `_player`。
 `use_portal` 区分走进传送门和被传送；把两者一样对待的规则会让写它的人吃惊。

 回答 `to`，或同时回答 `to_x` `to_y` `to_z` 三者，就会改道这次转移，随后由引擎自己完成。
 如果改在回调里直接传送，玩家还站在传送门里时会再次进入这个事件，并且每刻重复。

## f8a6741386

>  Observation of the engine's completed dimension change. Payload: `from`, `to`, `_player`.

观察引擎已完成的维度变更。载荷：`from`、`to`、`_player`。

## eb60ab5a02

>  Cancellable final admission after all redirects, before submitting a transfer to the engine.
>  Same payload as [`PLAYER_CHANGE_DIMENSION`]; a reply cannot redirect this event.

可取消。所有改道都处理完之后、把转移提交给引擎之前的最终准入。
 载荷与 [`PLAYER_CHANGE_DIMENSION`] 相同；对这个事件的回答不能再改道。

## 17e566f7e0

>  A request reached Bedrock's transfer manager. Read-only; a successful arrival is separate.

请求已到达 Bedrock 的转移管理器。只读；是否成功到达是另一回事。

## 2b757a14cb

>  Cancellable gameplay packets from an identified player, before vanilla processes them.
>  Login, loading, respawn and container-close acknowledgements are not covered.
>  Payload: `dim`, `packet`, `_player`.

已识别玩家发来的可取消游戏数据包，在原版处理之前。
 不包括登录、加载、重生和关闭容器的确认包。
 载荷：`dim`、`packet`、`_player`。

## 09230a28c6

>  Before Bedrock settles a player death. Choose `keep` to apply keep inventory to this death.
>  Payload: `dim`, `_player`. The save's gamerule is unchanged.

在 Bedrock 结算玩家死亡之前。选择 `keep` 即对这次死亡应用保留物品栏。
 载荷：`dim`、`_player`。存档的游戏规则不变。

## b373442ccc

>  Cancellable. A frame is about to become a nether portal.
>
>  It fires after the engine has measured the frame and found the fire, so a consumer
>  needs no geometry of its own. Payload: `dim` `x` `y` `z`.
>
>  There is no player: fire reaches a frame from a dispenser, from lightning and from
>  spreading, and a rule keyed on a player would miss those.

可以取消。一个框架即将变成下界传送门。

它在引擎量好框架、找到火之后触发，所以使用方不需要自己做任何几何计算。载荷：`dim` `x` `y` `z`。

里面没有玩家：火可以来自发射器、闪电和蔓延，按玩家判断的规则会漏掉这些情况。

## 427ac8ac61

>  Observation only. A hopper transfers an item. Payload: `x` `y` `z` `slot` `item` `count`
>  `old_item` `old_count`.

只能观察。漏斗转移了一个物品。载荷：`x` `y` `z` `slot` `item` `count` `old_item` `old_count`。

## e93caa82ee

>  Cancellable. A player uses an item on a block, placing it or right-clicking with it.

可以取消。玩家对一个方块使用物品，放置它，或者拿着它右键。

## cd000c52bc

>  Cancellable. A hopper, or a hopper minecart, is about to pull one item, from the container
>  above it or from a dropped item lying above it. Unlike [`HOPPER_TRANSFER`] it fires before
>  the move and carries the dimension, and cancelling it makes the engine answer that nothing
>  moved, so the hopper tries again later. It blocks a hopper on one plot emptying a chest on
>  the next.
>  Payload: `x` `y` `z` `dim` `minecart` `fromEntity` `item` `count` `slot` `face`, and
>  `partial` when a field could not be read. `x` `y` `z` are the block coordinates of the
>  hopper, and `fromEntity` is 1 for a dropped item.

可取消。漏斗或漏斗矿车即将拉进一个物品，来源是上方的容器，或者落在上方的掉落物。和 [`HOPPER_TRANSFER`] 不同，它在物品移动之前触发，并带着维度；取消它，引擎就当作什么都没移动，漏斗稍后会再试。它能挡住一块地上的漏斗把下一块地上的箱子抽空。
载荷：`x` `y` `z` `dim` `minecart` `fromEntity` `item` `count` `slot` `face`，有字段读不出来时还带 `partial`。`x` `y` `z` 是漏斗所在的方块坐标，掉落物的 `fromEntity` 为 1。

## 01a89acaa2

>  Cancellable. A hopper, or a hopper minecart, is about to push one item into the container
>  it faces. The payload is that of [`HOPPER_SEARCH_ITEM`], where `face` names the side the
>  hopper pushes toward. It blocks a hopper on one plot filling a chest on the next.

可取消。漏斗或漏斗矿车即将把一个物品推进它朝向的容器。载荷和 [`HOPPER_SEARCH_ITEM`] 相同，其中 `face` 是漏斗推向的那一侧。它能挡住一块地上的漏斗把东西塞进下一块地上的箱子。

## 097ce44e3d

>  Cancellable. A dispenser is about to eject an item into the world. Nobody is acting, so
>  no player event sees it, and a dispenser facing a plot boundary reaches the neighbor's
>  side. Cancelling leaves the item in the dispenser.
>  Payload: `x` `y` `z` `dim` `item` `count` `slot` `face`, and `partial` when a field could
>  not be read.

可取消。发射器即将把一个物品弹到世界里。这不是谁的操作，所以没有玩家事件看得到它，而朝着地界边缘的发射器会够到邻居那一侧。取消后物品留在发射器里。
载荷：`x` `y` `z` `dim` `item` `count` `slot` `face`，有字段读不出来时还带 `partial`。

## 74093f3a26

>  Cancellable. A command block, or a command block minecart, is about to run its command.
>  The origin is not a player, so [`EXECUTING_COMMAND`] never reports it. Cancelling means
>  the command does not run.
>  Payload: `command` `x` `y` `z` `dim` `minecart`, and `partial` when a field could not be
>  read.

可取消。命令方块或命令方块矿车即将执行它的命令。来源不是玩家，所以 [`EXECUTING_COMMAND`] 永远不会报告它。取消就是这条命令不执行。
载荷：`command` `x` `y` `z` `dim` `minecart`，有字段读不出来时还带 `partial`。

## 1dfbc97955

>  Cancellable. A wither is about to break the blocks around its body, which it does when it
>  spawns, when it is hurt and while it charges. It is neither an explosion nor a player.
>  Payload: `x` `y` `z` `dim` `range` `attackType` `witherId`.

可取消。凋零即将破坏它身体周围的方块，它在生成时、受伤时和冲撞时都会这样做。这既不是爆炸也不是玩家。
载荷：`x` `y` `z` `dim` `range` `attackType` `witherId`。

## c857c63e5a

>  Cancellable. A player right-clicks a charged respawn anchor outside the nether, which
>  makes it explode. Charging it with glowstone raises nothing. Cancelling leaves the anchor
>  and the player as they were.
>  Payload: `x` `y` `z` `dim` `charge` `_player`.

可取消。玩家在下界以外右键一个已充能的重生锚，它会爆炸。用荧石充能不会触发任何事件。取消后锚和玩家都保持原样。
载荷：`x` `y` `z` `dim` `charge` `_player`。

## 21b37d24aa

>  Cancellable. A player right-clicks a charged respawn anchor in the nether, which makes it
>  the player's spawn point. The payload is that of [`RESPAWN_ANCHOR_EXPLODE`].

可取消。玩家在下界右键一个已充能的重生锚，它会成为玩家的重生点。载荷和 [`RESPAWN_ANCHOR_EXPLODE`] 相同。

## 28daf007a2

>  Cancellable. A player starts hitting a block. It hooks the handler of the start-destroy
>  request, which runs earlier than [`PLAYER_START_DESTROY_BLOCK`], so cancelling it stops the
>  mining before the game mode hears of it.
>  Payload: `x` `y` `z` `dim` `face` `block` `_player`, where `block` is the type name of the
>  block hit, empty when it could not be read.

可取消。玩家开始敲击一个方块。它挂在“开始破坏”请求的处理函数上，比
 [`PLAYER_START_DESTROY_BLOCK`] 更早运行，所以取消它能在游戏模式得知之前就停止挖掘。
 载荷：`x` `y` `z` `dim` `face` `block` `_player`，其中 `block` 是被击中方块的类型名，
 读不出来时为空。

## 1808fca8ff

>  Cancellable. A bucket is about to put its liquid into a cell. It is neither a block place
>  nor a block break, so neither of those events sees it. Cancelling is the engine's answer
>  of a bucket that did not empty.
>  Payload: `x` `y` `z` `dim` `face` `item` `block` `byPlayer`, plus `_player` when a player
>  does it, and `partial` when a field could not be read. `block` is the liquid in the bucket.

可取消。桶即将把它的液体放进一个格子。这既不是放置方块也不是破坏方块，所以那两个事件都看不到它。取消就是引擎对“桶没倒出来”的回答。
载荷：`x` `y` `z` `dim` `face` `item` `block` `byPlayer`，玩家操作时还带 `_player`，有字段读不出来时带 `partial`。`block` 是桶里的液体。

## 5a538a1308

>  Cancellable. An empty bucket is about to take a liquid or powder snow out of a cell. The
>  payload is that of [`PLAYER_USE_BUCKET_PLACE`], where `block` is the block aimed at.

可取消。空桶即将从一个格子里取走液体或细雪。载荷和 [`PLAYER_USE_BUCKET_PLACE`] 相同，其中 `block` 是瞄准的方块。

## 1f69873726

>  Cancellable. A totem of undying is about to save a player. Cancelling spends no totem and
>  the death proceeds, for a game where a hit is final.
>  Payload: `x` `y` `z` `dim` `_player`.

可取消。不死图腾即将救下一名玩家。取消后不消耗图腾，死亡照常发生，适合一击必死的玩法。
载荷：`x` `y` `z` `dim` `_player`。

## b13ddb60fa

>  After lethal damage with no equipped totem and no vanilla rescue, except void and self-destruct.
>  If `cancelled` is already true another listener paid. Otherwise choose `protect` after payment
>  to leave the player at one health point. Payload: `x` `y` `z` `dim` `_player` `cause`.

未装备图腾的玩家受到最终致死伤害且未被原版救下时触发，虚空和自毁除外。若 `cancelled` 为真，说明其他监听者已接管；否则在支付代价后选择 `protect`，使玩家保留 1 点生命值。载荷：`x` `y` `z` `dim` `_player` `cause`。

## 8fdcdaec34

>  Observation only, emitted before origin, so a callback still finds the player in bed. The
>  other half of [`PLAYER_SLEEP`].
>  Payload: `x` `y` `z` `dim` `forceful` `updateLevelList` `_player`.

只观察，在 origin 之前发出，所以回调看到的玩家还在床上。它是 [`PLAYER_SLEEP`] 的另一半。
载荷：`x` `y` `z` `dim` `forceful` `updateLevelList` `_player`。

## 80526e4af1

>  Cancellable. An explosion has worked out which blocks it reaches and is about to destroy
>  them. It is the finer half of [`EXPLOSION`], which can only refuse the whole blast: here a
>  plot keeps its own blocks and lets the rest go.
>
>  Payload: `x` `y` `z` `dim` `radius` `sourceIsPlayer` `sourceId` `source` `count`
>  `truncated` and `blocks:[[x,y,z],...]`, and `partial` when the source could not be read.
>  Above 16384 cells `blocks` is empty and `truncated` is 1, and a subscriber that cannot
>  decide should cancel.
>
>  Reply `keep:[[x,y,z],...]` to take those cells out of the blast, or cancel it. The cells
>  of every subscriber are kept together, so one subscriber protecting a cell is enough. A
>  cell that is not a list of three integers is skipped and logged.

可取消。爆炸已经算出它会波及哪些方块，正要把它们毁掉。这是 [`EXPLOSION`] 更细的那一半，后者只能拒绝整场爆炸：在这里，地块可以保住自己的方块，其余的照炸。

载荷：`x` `y` `z` `dim` `radius` `sourceIsPlayer` `sourceId` `source` `count` `truncated` 和 `blocks:[[x,y,z],...]`，来源读不出来时还带 `partial`。格子超过 16384 个时 `blocks` 为空、`truncated` 为 1，决定不了的订阅者应当取消。

回复 `keep:[[x,y,z],...]` 把这些格子从爆炸里拿掉，或者取消爆炸。所有订阅者的格子会合在一起保留，所以一个订阅者保护某个格子就够了。不是三个整数组成的列表的元素会被跳过并写进日志。

## 0a6a6a3cd1

>  Cancellable. A player right-clicks a block that does something: a door, a button, a
>  lever, a container, a crafting table, a bed. It is decided below the held item, which is
>  why [`PLAYER_USE_ITEM_ON`] does not see a bare hand on a lever.
>  Payload: `x` `y` `z` `dim` `face` `block` `_player`.

可取消。玩家右键一个会有反应的方块：门、按钮、拉杆、容器、工作台、床。它是在手持物品之下判定的，所以 [`PLAYER_USE_ITEM_ON`] 看不到空手按拉杆。
载荷：`x` `y` `z` `dim` `face` `block` `_player`。

## b03f6e12ed

>  Cancellable. A player presses a button of an NPC dialogue whose action runs commands, and
>  this is asked before they run. Which commands is the NPC author's choice and not the
>  player's. Cancelling means the button does nothing.
>  Payload: `x` `y` `z` `dim` `npc` `npcId` `actionIndex` `scene` `command` `_player`, and
>  `partial` when the commands could not be read. `command` is the commands of the action
>  joined by semicolons.

可取消。玩家按下 NPC 对话里一个会执行命令的按钮，在命令执行之前询问。执行哪些命令是 NPC 作者的决定，不是玩家的。取消就是这个按钮什么也不做。
载荷：`x` `y` `z` `dim` `npc` `npcId` `actionIndex` `scene` `command` `_player`，命令读不出来时还带 `partial`。`command` 是这个动作的各条命令用分号连起来的文本。

## 78352da1e9

>  Cancellable. A fishing hook is about to drag what it caught toward the angler: an item, a
>  mob, another player. Cancelling leaves the actor where it is.
>  Payload: `x` `y` `z` `dim` `pulled` `pulledId` `pulledIsPlayer` `item` `_player`, and
>  `partial` when the pulled actor could not be read. `item` is set when the pulled actor is
>  an item on the ground. A hook with no player owner is not reported.

可取消。鱼钩即将把钩到的东西往钓鱼的人拉过去：物品、生物、另一名玩家。取消后那个实体留在原地。
载荷：`x` `y` `z` `dim` `pulled` `pulledId` `pulledIsPlayer` `item` `_player`，被拉的实体读不出来时还带 `partial`。被拉的是地上的物品时 `item` 有值。没有玩家主人的鱼钩不上报。

## 3f54ce6ae6

>  Cancellable. A nether portal is about to spawn a zombified piglin. Cancelling means it
>  does not this tick. The frame is the last one the engine measured on the thread, which it
>  does just before asking.
>  Payload: `x` `y` `z` `dim` `axis`.

可取消。下界传送门即将生成一只僵尸猪灵。取消就是这一刻不生成。门框是引擎在这个线程上最后量过的那一个，它总是在询问之前刚量过。
载荷：`x` `y` `z` `dim` `axis`。

## a8798e4460

>  Cancellable. An actor is about to be given an effect, or to have one renewed. Cancelling
>  leaves it as it was.
>  Payload: `effect` `effectId` `amplifier` `duration` `updated` `x` `y` `z` `dim` `actor`
>  `actorId`, plus `_player` for a player, and `partial` when a field could not be read.
>  `updated` is 1 when the actor already had that effect.

可取消。一个实体即将获得一个效果，或者被续上一个。取消后它保持原样。
载荷：`effect` `effectId` `amplifier` `duration` `updated` `x` `y` `z` `dim` `actor` `actorId`，玩家还带 `_player`，有字段读不出来时带 `partial`。实体已经有这个效果时 `updated` 为 1。

## 9ee5655b8f

>  Observation only, emitted before origin. An effect is being removed from an actor. The
>  engine runs it after the effect is gone, and cancelling there would leave the modifiers of
>  an effect that no longer exists, so to keep an effect, block what removes it. The payload
>  is that of [`ACTOR_GET_EFFECT`] without `updated`.

只观察，在 origin 之前发出。一个效果正从实体身上被移除。引擎是在效果已经没了之后才运行它的，在这里取消会留下一个已经不存在的效果的修饰值，所以想留住一个效果，就去拦住移除它的来源。载荷和 [`ACTOR_GET_EFFECT`] 相同，只是没有 `updated`。

## c179910638

>  Cancellable. A player's armor slot is about to be set, which covers putting armor on,
>  taking it off and swapping it. Cancelling leaves the slot as it was.
>  Payload: `slot` `item` `count` `x` `y` `z` `dim` `_player`, and `partial` when the item
>  could not be read. `item` is empty when the slot is being emptied.

可取消。玩家的盔甲槽即将被设置，穿上、脱下和替换都算。取消后这个槽保持原样。
载荷：`slot` `item` `count` `x` `y` `z` `dim` `_player`，物品读不出来时还带 `partial`。槽被清空时 `item` 为空。

## 494fc3cbca

>  Cancellable. A player opens their own inventory screen. [`PLAYER_OPEN_CONTAINER`] covers
>  a container block and never sees this.
>  Payload: `x` `y` `z` `dim` `_player`.

可取消。玩家打开自己的背包界面。[`PLAYER_OPEN_CONTAINER`] 管的是容器方块，看不到这个。
载荷：`x` `y` `z` `dim` `_player`。

## 818d05d7de

>  Cancellable. A container screen is about to open for a player, whoever owns it: a
>  container block, a minecart chest, a horse. Cancelling means the screen does not open.
>  Payload: `x` `y` `z` `dim` `owner` `_player`, with `owner` one of `block`, `actor` and
>  `none`, and `ownerX` `ownerY` `ownerZ` for a block or `ownerId` and `ownerType` (its type
>  name) for an actor.

可取消。容器界面即将为玩家打开，不管属于谁：容器方块、运输矿车、马。取消即界面不打开。
 载荷：`x` `y` `z` `dim` `owner` `_player`，`owner` 为 `block`、`actor`、`none` 之一；
 属于方块时带 `ownerX` `ownerY` `ownerZ`，属于实体时带 `ownerId` 和 `ownerType`（其类型名）。

## 8718d4fd7b

>  Observation only, emitted before origin, so a callback still finds the screen open. A
>  player stops looking at a container block, by closing the screen, by disconnecting, or
>  because a piston moved the block. Only a screen owned by a container block is reported.
>  Payload: `x` `y` `z` `dim` `block` `_player`.

只观察，在 origin 之前发出，所以回调看到的界面还开着。玩家不再看着一个容器方块：关掉界面、断开连接，或者活塞把方块推走了。只上报属于容器方块的界面。
载荷：`x` `y` `z` `dim` `block` `_player`。

## 2f55daa6e1

>  Observation only. A slot of a container block a player has open changed. It runs after
>  the slot holds the new stack.
>  Payload: `x` `y` `z` `dim` `slot` `oldItem` `oldCount` `newItem` `newCount` `_player`, and
>  `partial` when an item could not be read. `slot` is counted the way the player's screen
>  counts it.

只观察。玩家打开着的容器方块的一个格子变了。它在格子已经装上新物品之后才运行。
载荷：`x` `y` `z` `dim` `slot` `oldItem` `oldCount` `newItem` `newCount` `_player`，物品读不出来时还带 `partial`。`slot` 按玩家界面的数法计。

## 918c9c8760

>  Observation only. A stack in one of a player's containers changed, whatever the cause: a
>  pick-up, a craft, a command, another mod. It is not [`PLAYER_CHANGE_SLOT`], which is the
>  held slot moving. It runs after the stack changed, so block the cause instead.
>  Payload: `slot` `oldItem` `oldCount` `newItem` `newCount` `forceBalanced` `x` `y` `z`
>  `dim` `_player`, and `partial` when an item could not be read.

只观察。玩家某个容器里的一叠物品变了，不管原因：捡起、合成、命令、别的模组。它不是 [`PLAYER_CHANGE_SLOT`]，那个是手持格子在动。它在物品变了之后才运行，所以要拦就拦原因。
载荷：`slot` `oldItem` `oldCount` `newItem` `newCount` `forceBalanced` `x` `y` `z` `dim` `_player`，物品读不出来时还带 `partial`。

## ac0c071f0f

>  Observation only. A score has a new value, whoever changed it: a command, a command
>  block, another mod.
>  Payload: `objective` `displayName` `score` `kind` `name` `entityId`, plus `_player` for a
>  player who is online, and `partial` when a field could not be read. `kind` is `player`,
>  `entity` or `fake`, `entityId` is the player's or the entity's id, and `name` is a fake
>  player's name.

只观察。一个分数有了新值，不管是谁改的：命令、命令方块、别的模组。
载荷：`objective` `displayName` `score` `kind` `name` `entityId`，在线的玩家还带 `_player`，有字段读不出来时带 `partial`。`kind` 是 `player`、`entity` 或 `fake`，`entityId` 是玩家或实体的 id，`name` 是虚拟玩家的名字。

## 9fd7d080b4

>  Observation only. A projectile was successfully created by the engine.
>  Payload: `x` `y` `z` `dim` `projectile` `projectileId`, plus `spawner` and `spawnerId`
>  when the engine supplied a spawner, `_player` when it is a player, and `partial` when a
>  field could not be read. The position is the projectile's and the entity fields are type
>  names and unique ids, not live actor handles.

只观察。引擎成功创建了一个投射物。

载荷：`x` `y` `z` `dim` `projectile` `projectileId`；引擎提供了生成者时还带 `spawner` 和 `spawnerId`，生成者是玩家时还带 `_player`；字段读不出来时带 `partial`。坐标是投射物的位置，实体字段是类型名和唯一 ID，不是存活实体句柄。

## e32ec5f904

>  Observation only, emitted before origin. A projectile hit an actor.
>  Payload: `x` `y` `z` `dim` `projectile` `projectileId` `target` `targetId`
>  `targetIsPlayer`, with the position of the projectile. To stop a projectile, refuse its
>  launch at [`PLAYER_SPAWN_PROJECTILE`].

只观察，在 origin 之前发出。一个投射物击中了一个实体。
载荷：`x` `y` `z` `dim` `projectile` `projectileId` `target` `targetId` `targetIsPlayer`，位置是投射物的。要拦住一个投射物，就在 [`PLAYER_SPAWN_PROJECTILE`] 拒绝它的发射。

## 07c2cde73f

>  Observation only, emitted before origin. A projectile hit a block.
>  Payload: `x` `y` `z` `dim` `block` `projectile` `projectileId`, with the block that was
>  hit.

只观察，在 origin 之前发出。一个投射物击中了一个方块。
载荷：`x` `y` `z` `dim` `block` `projectile` `projectileId`，位置是被击中的方块的。

## feb81a7f17

>  Observation only. An actor was replaced by another that takes its place under a new id, a
>  villager turning into a zombie villager for one.
>  Payload: `x` `y` `z` `dim` `from` `fromId` `to` `toId`, and `partial` when the new actor
>  could not be read. The position is the new actor's.

只观察。一个实体被另一个实体取代，新实体换了 id 站在原来的位置上，比如村民变成僵尸村民。
载荷：`x` `y` `z` `dim` `from` `fromId` `to` `toId`，新实体读不出来时还带 `partial`。位置是新实体的。

## b633cb84af

>  Cancellable. A mob is about to take or break a block, an enderman picking one up for
>  instance. Nobody is acting, so no player event sees it. Cancelling is the engine's own
>  answer of Cancel, and the block stays.
>  Payload: `x` `y` `z` `dim` `actor` `actorId` `block`, and `partial` when the block could
>  not be read. The position is the cell the actor wants to change.

可取消。一只生物即将拿走或破坏一个方块，比如末影人捡起一个。这不是谁的操作，所以没有玩家事件看得到它。取消就是引擎自己的 Cancel 回答，方块留在原处。
载荷：`x` `y` `z` `dim` `actor` `actorId` `block`，方块读不出来时还带 `partial`。位置是这个实体想改动的那个格子。

## cbccb1701c

>  Cancellable. An actor is about to pick an item up off the ground, a player included.
>  Cancelling leaves the item where it is.
>  Payload: `x` `y` `z` `dim` `actor` `actorId` `item` `itemId`, plus `_player` when a player
>  picks it up, and `partial` when the item could not be read. The position is the item's.

可取消。一个实体即将把地上的一件物品捡起来，玩家也算。取消后物品留在原地。
载荷：`x` `y` `z` `dim` `actor` `actorId` `item` `itemId`，玩家捡的时候还带 `_player`，物品读不出来时带 `partial`。位置是物品的。

## ddcf91e1d9

>  Cancellable. An actor that is not a player is about to go to another dimension: an item, a
>  mob, a minecart or a boat through a portal. Players have [`PLAYER_CHANGE_DIMENSION`].
>  Cancelling means it stays.
>  Payload: `x` `y` `z` `dim` `from` `to` `actor` `actorId`, and `partial` when the actor
>  could not be read. `dim` and `from` are the dimension it is in and `to` the one it is
>  headed for.

可取消。一个不是玩家的实体即将去另一个维度：穿过传送门的掉落物、生物、矿车或船。玩家有 [`PLAYER_CHANGE_DIMENSION`]。取消就是它留在原地。
载荷：`x` `y` `z` `dim` `from` `to` `actor` `actorId`，实体读不出来时还带 `partial`。`dim` 和 `from` 是它现在所在的维度，`to` 是它要去的那个。

## bccd9d3417

>  Cancellable. A dragon egg is about to jump somewhere else. Cancelling leaves it where it
>  is. The cell it would jump to is not known yet.
>  Payload: `x` `y` `z` `dim`.

可取消。一枚龙蛋即将跳到别处。取消后它留在原地。它要跳去的格子此时还不知道。
载荷：`x` `y` `z` `dim`。

## 5d581a1fc3

>  Cancellable. A block that lost its support is about to turn into a falling block: sand,
>  gravel, an anvil. Cancelling leaves it hanging.
>  Payload: `x` `y` `z` `dim` `block` `creative`, and `partial` when the block could not be
>  read. `creative` is 1 when a creative player's action started it.

可取消。一个失去支撑的方块即将变成下落的方块：沙子、沙砾、铁砧。取消后它悬在原处。
载荷：`x` `y` `z` `dim` `block` `creative`，方块读不出来时还带 `partial`。创造模式玩家的操作引起它时 `creative` 为 1。

## 6281cc33ea

>  Cancellable. A sculk charge is about to be spent turning a cell into sculk. Cancelling is
>  the engine's answer of a charge that was not used, and the cell stays as it is. A call that
>  belongs to world generation is not asked about.
>  Payload: `x` `y` `z` `dim`.

可取消。一份幽匿电荷即将被花掉，把一个格子变成幽匿方块。取消就是引擎对“电荷没有用掉”的回答，那个格子保持原样。属于世界生成的调用不会被询问。
载荷：`x` `y` `z` `dim`。

## e04276ab66

>  Cancellable. The end fight is about to make the ender dragon again, after it has been
>  killed. The first dragon of a fresh end is not asked about. Cancelling leaves the end
>  without a dragon until the next try.
>  Payload: `dim`, always the end.

可取消。末地战斗即将在末影龙被杀死之后再造一条。全新末地的第一条龙不会被询问。取消后末地保持没有龙，直到下一次尝试。
载荷：`dim`，总是末地。

## 806e890b83

>  Cancellable. A circuit component is about to update, or an observer is starting a pulse.
>  `x`, `y`, `z` and `dim` identify the block. `strength` is the new signal level, and
>  `isFirstTime` marks the component's first update. An observer pulse starts at 15 with
>  `isFirstTime` set to false. Cancelling skips this update and lets other components run.
>
>  Pier uses its own hooks or the enabled iListenAttentively event source. Both deliver the
>  same payload to this subscription.

可取消。电路组件即将更新，或侦测器即将发出脉冲。`x`、`y`、`z` 和 `dim` 标识方块位置与维度。`strength` 是新的信号强度，`isFirstTime` 表示此次是否为该组件的首次更新。侦测器开始脉冲时，强度为 15，`isFirstTime` 为假。取消只跳过当前更新，其他组件继续运行。

Pier 可以使用自身的 hook，也可以复用已启用的 iListenAttentively 事件。两种来源向同一订阅提供相同的字段。

## 87670d53f8

>  Before mayPlace. Choose allow, deny, ignore_entities or test_as_stone. Includes position, dimension, block, face and placer actor ID.

方块放置判定前触发，含目标位置、面、方块及放置者。支持 allow、deny、ignore_entities、test_as_stone。

## 1217c3c5ee

>  After the lid check with allowed and the interacting player, when available. Choose allow or deny.

箱盖可开启性检查后触发，含 allowed 及已知的交互玩家。可选择 allow 或 deny。

## 57dff67727

>  Before a hopper slot write during transfer. Carries dimension, position, output face, slot,
>  item type, display name, custom name and count. Choose consume to write an empty stack.

漏斗转移过程中、写入槽位前触发。含维度、位置、输出面、槽位、物品类型、显示名、自定义名和数量。选择 consume 将写入空物品堆。

## fd08b5f594

>  Before the server handles a player input packet. Cancel to leave the authoritative player stationary.

服务器处理玩家输入包前触发。取消可阻止此包改变服务端玩家状态。

## e6b81f8cf2

>  Before the player portal eligibility check. Cancel to deny the transition.

检查玩家能否通过传送门前触发。取消可拒绝此次传送。

## 6583e75ceb

>  Before continuing a mining action. Choose bind_target to set the active target when progress is zero.

继续挖掘前触发。选择 bind_target 会在挖掘进度为零时设置当前目标。

## b27daf4937

>  Before a server block pick request. Includes target and with_data. Cancel after supplying the replacement inventory item.

服务器处理选取方块请求前触发，包含目标和 with_data。设置替代物品后可取消原请求。

## 7466cd1361

>  Before the server consumes an item. Includes player, method, consume, slot and item identifier.
>  [`Event::used_stack`](super::Event::used_stack) reads the original item and its data.

在服务端使用物品前触发，提供玩家、使用方式、是否消耗、槽位及物品标识。用 [`Event::used_stack`](super::Event::used_stack) 读取原始物品和数据。

## 7d686321e5

>  After item use. Includes the original identifier, slot, remaining count and empty flag.
>  Use [`Event::replace_used_stack`](super::Event::replace_used_stack) or choose `refill_from_slot`.

使用物品后触发，提供原物品标识、槽位、剩余数量和是否为空。可调用 [`Event::replace_used_stack`](super::Event::replace_used_stack) 或选择 `refill_from_slot`。

## c1f5f2ab72

>  At entry to player totem consumption. Choose consumed to return true or skip to return false after handling the stack.

玩家开始消耗图腾时触发。自行处理物品后选择 consumed 返回真，或选择 skip 返回假。

## 1028e90347

>  After saved state loads, before returning to the engine. Read `mode` and use
>  [`Event::set_loaded_movement`](super::Event::set_loaded_movement) to restore movement for this session.

在读档成功、控制权交还引擎之前触发。可读取 `mode`，用 [`Event::set_loaded_movement`](super::Event::set_loaded_movement) 恢复本次会话的移动状态。

## ea12f590b7

>  After the server applies an authoritative game mode.

服务器应用玩家游戏模式后触发。

## 9b9ef25a93

>  After the engine processes player damage, including attempts which leave health unchanged.

引擎处理玩家伤害后触发；生命值未改变的情况也包括在内。

## c00ecaf90c

>  Before loot generation. Choose self_item for one item of the block type, or none for empty drops.

生成方块掉落物前触发。选择 self_item 掉落一个对应物品，选择 none 使掉落为空。

## 5999a50874

>  Before a moving block drops resources. Choose unwrap to restore its carried block and block actor before continuing.

移动方块产生掉落前触发。选择 unwrap 会先还原所携带的方块和方块实体，再继续计算掉落。

## b1855d2c04

>  Before piston destruction of a paired block. Includes second, the other cell. Choose drop_secondary to yield the other part and its liquid, then remove it from the pending break list.

活塞破坏成对方块前触发。second 给出另一格的位置；选择 drop_secondary 会处理另一部分及液体的掉落，并将其从待破坏列表移除。

## 878e9b2b40

>  Before a moving block pushes actors. Includes block and slime. Choose preserve_axes to retain prior velocity along axes left at zero.

移动方块推动实体前触发，含 block 和 slime。选择 preserve_axes 会在引擎速度分量为零的轴上保留原速度。

## 5145057aac

>  Before a falling block teleports. Choose keep_falling to continue falling after teleportation.

下落方块传送前触发。选择 keep_falling 可使其传送后继续下落。

## 3103b59c5d

>  After the engine approves a portal spawn roll. Choose manual to suppress the default attempt. PortalTickFinishedEvent reports the position after the enclosing tick.

传送门刷怪掷骰成功后触发。选择 manual 可抑制默认生成；本刻结束时由 PortalTickFinishedEvent 提供位置。

## 99ec806771

>  After a successful roll handled with manual from this portal tick. Includes position, dimension and axis.

同一传送门刻中成功的掷骰选择 manual 后，在该刻结束时触发。含位置、维度和轴向。

## 2868668616

>  Before a dispenser or dropper spends an item. Choose keep to retain the stack. Inventory insertion still accounts for an item transferred into another container.

发射器或投掷器消耗物品前触发。选择 keep 保留物品；若物品成功转入其他容器，来源仍会扣除。

## d08f473b76

>  After a successful player drop. The stack field contains the full item compound and randomly is the throw flag.

玩家成功丢弃物品后触发。stack 是完整物品复合标签；randomly 表示是否随机抛出。

## c50ac67558

>  A village entered its dimension manager. `uuid` and `dim` identify it; `restored` marks entries loaded at dimension initialization.
>  Subscribe before world load to observe initial order. Late listeners can seed their list with `World::village_summaries`.

村庄登记到所在维度的管理器后触发。`uuid` 和 `dim` 标识村庄，`restored` 表示这条记录来自维度初始化。若需保留初始顺序，请在加载世界前订阅。稍后订阅时可用 `World::village_summaries` 取得当前清单。

## 4833578868

>  Before a village ticks. Includes its UUID, dimension and current tick.

村庄更新前触发，提供村庄 UUID、维度和当前刻。

## 7e6530e7e7

>  Fires on the server thread after each completed world tick. `tick` is the world tick number.
>  Frozen frames produce no event. Stepping or running extra ticks produces one event per tick.

每次世界模拟完成一刻后，在服务端线程触发。`tick` 是当前世界的刻号。冻结且没有步进的帧不触发事件。单步或一帧内执行多刻时，每个实际完成的刻各触发一次。

## 820f0d640d

>  The player and the actual block permutation at the gameplay coordinator, before placement.
>  Payload: `_player`, `block`, `dim`, `x`, `y`, `z`, `face`.

放置之前，游戏协调器上的玩家和实际的方块变体。
 载荷：`_player`、`block`、`dim`、`x`、`y`、`z`、`face`。

## 6029a6ec69

>  Canonical registry IDs declared by this SDK, independent of host capability packages.

本 SDK 声明的规范注册表 ID，与宿主的能力包无关。

## 23412f2b2d

>  The ids of every synthetic event. Comparing it against [`super::list()`] at startup
>  shows which capability packages this host was built with.

所有合成事件的 id。启动时拿它和 [`super::list()`] 对比，就能看出这个宿主编入了哪些能力包。

## b490036b36

>  Custom commands.
>  # Command registration is one way
>  Bedrock offers no route to deregister a command, so a registered command lives until the server
>  stops. While a mod is disabled the host mutes the callback rather than removing it, and re-
>  enabling resumes it. There is therefore no `unregister` and no handle that deregisters on drop,
>  since such a handle would suggest it can be undone when it cannot.
>
>  It follows that registering a command inside `on_enable` has to survive being called several
>  times, as a hot reload does. A re-registration under the same name only swaps the callback and
>  does not rebuild the command.
>
>  # Two shapes
>
>  [`register`] takes the whole raw line, which suits parsing it yourself. [`CommandBuilder`]
>  declares typed overloads that the engine parses and completes, so a player sees argument hints
>  on the client.

自定义命令。

**命令注册是单向的**

基岩版没有注销命令的途径，所以注册过的命令会一直存在到服务器停止。模组被禁用时，宿主屏蔽它的回调，不移除命令；重新启用后恢复。所以这里没有 `unregister`，也没有在丢弃时注销的句柄，这样的句柄会让人以为可以撤销，而实际上撤销不了。

因此，在 `on_enable` 里注册命令必须能承受被调用多次，热重载就会这样调用。用同一个名字再次注册只会换掉回调，不会重建命令。

**两种形状**

[`register`] 接收整行原始文本，适合自己解析。[`CommandBuilder`] 声明带类型的重载，由引擎解析并补全，玩家在客户端能看到参数提示。

## ef0a4d0a19

>  Registers a command that takes the whole raw line.
>
>  [`Invocation::raw`] in the callback is everything after `/name`, parsed by you.

注册一条接收整行原始文本的命令。

回调里的 [`Invocation::raw`] 是 `/name` 之后的全部内容，由你自己解析。

## 76b466b5bb

>  Registers a raw command in the local client registry.

在本地客户端命令注册器中注册接收原始参数文本的命令。

## a0996c7638

>  Begins declaring a command with overloads.

开始声明一条带重载的命令。

## 519b895390

>  Registers a static enum for a [`ParamType::Enum`] parameter to reference.

注册一个静态枚举，供 [`ParamType::Enum`] 参数引用。

## 20547da4aa

>  Registers a static enum for local client commands.

注册本地客户端命令使用的静态枚举。

## ba8b81bee7

>  Registers a soft enum that can change at runtime, for a [`ParamType::SoftEnum`]
>  parameter to reference. Re-registering the same initial definition through Pier is safe;
>  a conflicting definition or a name registered outside Pier is rejected.

注册运行时可修改的软枚举，供 [`ParamType::SoftEnum`] 参数引用。通过 Pier 重复注册相同的初始定义是安全的；初始定义有冲突，或同名枚举由 Pier 以外的代码注册时，会被拒绝。

## 8ccfc01b14

>  Registers a mutable enum for local client commands. Re-registering the same initial
>  definition through Pier is safe; a conflicting definition or a name registered outside Pier is rejected.

为本地客户端命令注册可修改的软枚举。通过 Pier 重复注册相同的初始定义是安全的；初始定义有冲突，或同名枚举由 Pier 以外的代码注册时，会被拒绝。

## 7e0b1a0012

>  Applies a set, add, or remove operation to a registered soft enum.
>
>  Returns an error if the enum name has not been registered.

对已注册的软枚举执行替换、追加或移除操作。枚举名未注册时返回错误。

## 8bde4f454d

>  Updates a mutable enum in the local client registry.

更新本地客户端命令注册器中的可变枚举。

## ac9b2a1124

>  One command invocation.

一次命令调用。

## c46a05b5c8

>  The raw argument text. For a command registered through `CommandBuilder` this is the
>  argument SNBT.

原始的参数文本。对通过 `CommandBuilder` 注册的命令，这是参数的 SNBT。

## b0c2ae4570

>  Returns one success output.

返回一条成功输出。

## edeaf36db0

>  Returns one error output. It is a separate channel from success, the client colors it
>  differently, and a failed command must not use the success channel, which would make a
>  command block decide wrongly.

返回一条错误输出。它和成功输出是两个通道，客户端用不同的颜色显示；执行失败的命令不能用成功通道，否则命令方块会做出错误的判断。

## 7da3422876

>  The origin.
>
>  A command from [`CommandBuilder`] carries `{name,type,dim,x,y,z}`. One from
>  `register` carries only the name, so `kind` is -1 there and [`CommandOrigin::is_console`]
>  and [`CommandOrigin::player_name`] cannot tell who sent it; a command that needs to
>  know is registered through `CommandBuilder`. The two shapes are told apart by
>  structure: a bare word such as `Steve` is itself valid SNBT, so a successful parse
>  alone does not mean the structured form.

命令的来源。

来自 [`CommandBuilder`] 的命令带着 `{name,type,dim,x,y,z}`。来自 `register` 的命令只带名字，这时 `kind` 为 -1，[`CommandOrigin::is_console`] 和 [`CommandOrigin::player_name`] 都无法判断是谁发的；需要知道是谁的命令，要通过 `CommandBuilder` 注册。两种形状按结构区分：`Steve` 这样的单词本身就是合法的 SNBT，所以光是解析成功，并不说明是结构化的那种。

## d71439a074

>  Which overload matched. Only a command registered through `CommandBuilder` has one.

匹配上的是哪个重载。只有通过 `CommandBuilder` 注册的命令才有。

## 599a875725

>  Reads a named argument. An omitted optional argument gives `None`.

读取一个命名参数。省略了的可选参数返回 `None`。

## 7e5c72109d

>  Returns a string argument by name, or `None` when it is absent or has another type.

按名称读取字符串参数。缺失或类型不符时返回 `None`。

## 2459cbc942

>  Returns an integer argument by name, or `None` when it is absent or has another type.

按名称读取整数参数。缺失或类型不符时返回 `None`。

## 7407fc9b51

>  Returns a floating-point argument by name, or `None` when it is absent or has another type.

按名称读取浮点参数。缺失或类型不符时返回 `None`。

## b2b245999a

>  Returns a boolean argument by name, or `None` when it is absent or has another type.

按名称读取布尔参数。缺失或类型不符时返回 `None`。

## 4addc5a90c

>  The declaration of one overload.

一个重载的声明。

## 14812b81ec

>  Adds a required argument to this overload.

为此重载添加一个必填参数。

## f202c625c1

>  Adds an optional argument to this overload.

为此重载添加一个可选参数。

## 63c7406aa3

>  A **literal**: a fixed word the player types, and a node in the command tree.
>
>  # Why this is not an enum with one value
>
>  An `Enum` parameter carries `EnumAutocompleteExpansion`, so the client lists its
>  values, but its data type is `Enum` and not `ChainedSubcommand`: there is no tree
>  node, and the client has nothing to narrow as the player types. A literal is what
>  `/scoreboard objectives add` is made of, and it is the only form that filters.
>
>  The word comes back in the arguments under `name`, so the handler reads it the
>  same way as any other parameter, rather than keying on an overload index that
>  moves when an overload is inserted above it.
>
>  Sibling words that take the same arguments are one enum instead (CONTRACT.md 6.1).

一个**字面量**：玩家要输入的固定单词，也是命令树上的一个节点。

**为什么不用只有一个值的枚举**

`Enum` 参数带有 `EnumAutocompleteExpansion`，客户端会列出它的值，但它的数据类型是 `Enum`，并非 `ChainedSubcommand`：没有树节点，玩家输入时客户端没有东西可以缩小范围。`/scoreboard objectives add` 就是由字面量组成的，只有这种形式能随输入过滤。

这个单词会以 `name` 为名回到参数里，所以处理函数读它的方式和读其他参数一样，不用依赖重载的下标；在上面插入一个重载时，下标就会变。

接收相同参数的几个并列单词，应当合成一个枚举（CONTRACT.md 6.1）。

## a76a37d475

>  Adds a required enum or soft-enum argument that references a registered enum by name.

按已注册的枚举名，为此重载添加必填的枚举或软枚举参数。

## 2dbe909513

>  Adds an optional enum or soft-enum argument that references a registered enum by name.

按已注册的枚举名，为此重载添加可选的枚举或软枚举参数。

## 6892d5bdb4

>  A command with typed overloads.
>
>  Each overload parses a different input: two that accept the same words leave the engine
>  to pick one, and the handler cannot rely on which (contract §6.1). Sibling words with the
>  same arguments are one enum parameter; a word with arguments of its own is a literal.
>
>  ```ignore
>  command::register_enum("plot_simple", &[("menu", 0), ("help", 1), ("status", 2)])?;
>  command::builder("plot", "Plots", CommandPermission::Any)
>      .overload(|o| o.required_enum("simple", ParamType::Enum, "plot_simple"))
>      .overload(|o| o.text("verb", "rate").required("score", ParamType::Int))
>      .register(handler)?;
>  ```

带类型化重载的命令。

每个重载解析的输入必须不同：两个重载接受同样的单词时，由引擎从中挑一个，处理函数不能依赖挑的是哪一个（契约 §6.1）。接收相同参数的并列单词合成一个枚举参数；带有自己参数的单词用字面量。

```rust
command::register_enum("plot_simple", &[("menu", 0), ("help", 1), ("status", 2)])?;
command::builder("plot", "Plots", CommandPermission::Any)
    .overload(|o| o.required_enum("simple", ParamType::Enum, "plot_simple"))
    .overload(|o| o.text("verb", "rate").required("score", ParamType::Int))
    .register(handler)?;
```

## 3e18fbbf3f

>  Targets the local client registry. Register again when the client command registry is rebuilt.

在客户端本地注册此命令。客户端重建命令表后，需要再次注册。

## a99af85eb6

>  Adds one typed overload built from its parameter declarations.

按参数声明构建并添加一个带类型的重载。

## 00194c3e83

>  Registers it. At least one overload is required, since the host refuses outright with
>  none, so this stops it earlier and says why rather than leaving a bare registration
>  failure to be guessed at.

注册这条命令。至少要有一个重载：没有重载时宿主会直接拒绝，所以这里提前拦下并说明原因，免得只留下一个光秃秃的注册失败让人去猜。

## e850a43af8

>  Where a command came from.

命令从哪里来。

## 12513b40ce

>  Returns whether this command was entered by the dedicated-server console.

判断此命令是否由专用服务器控制台输入。

## ace696f76a

>  The player name when the origin is a player.
>
>  Note this is a name and not an identity: a permission decision uses `kind` plus a
>  own player table, for the reason [`crate::game::selector`] gives.

当命令来源是玩家时返回其名称。

注意这是名称而非身份：权限判断应结合 `kind` 查询玩家，而不是仅凭名称；原因见 [`crate::game::selector`]。

## 11dd8cd4b7

>  The permission a command needs. The values mirror `CommandPermissionLevel`.

命令需要的权限。取值对应 `CommandPermissionLevel`。

## a74318b33c

>  Returns the numeric permission level expected by the engine.

返回引擎使用的数值权限等级。

## 4adcbe26ee

>  The type of one parameter inside one overload.
>
>  `Enum` and `SoftEnum` also need an enum name, declared through the
>  [`OverloadBuilder::required_enum`] pair of methods.

一个重载里一个参数的类型。

`Enum` 和 `SoftEnum` 还需要一个枚举名，通过 [`OverloadBuilder::required_enum`] 这一对方法声明。

## 94d6015e69

>  The spelling on the ABI. The host dispatches on this string and a typo drops the whole
>  overload.

ABI 上的写法。宿主按这个字符串分派，拼错会让整个重载被丢弃。

## 76f6291e81

>  A value type that can be declared as a typed command argument.
>
>  Implement this trait to teach `#[derive(Command)]` how to register and decode a custom
>  parameter representation. The decoded value must be owned because the callback may retain it.

可以用作有类型命令参数的值类型。

实现此 trait，让 `#[derive(Command)]` 能注册并解码自定义参数类型。回调可能会保留解码结果，因此结果必须拥有自己的数据。

## 84b695e409

>  Converts the native command payload into this owned value.

将原生命令的参数载荷解码为拥有自身数据的值。

## cb2f99fe49

>  Changes the values of a soft enum.

修改软枚举的值。

## 0367127a18

>  Forms: the three screens sent to a player, whose callback arrives asynchronously.
>
>  # The callback runs at most once and may never run
>
>  When the player answers, or closes the form, the callback runs once on the server
>  thread. But if the mod is disabled before the player answers, the host mutes that
>  callback and it never arrives. Therefore:
>
>  * the callback is an `FnOnce` and is freed once it has run;
>  * on the muted path the memory holding the closure is leaked on purpose. The code able
>    to free it lives in a dynamic library that may already be unloaded, and freeing it is
>    the real use-after-free.
>
>  It follows that cleanup that has to happen does not belong in a form callback: a player
>  may never click.

表单：发给玩家的三种界面，回调是异步到达的。

**回调最多运行一次，也可能永远不运行**

玩家回答或者关掉表单时，回调在服务器线程上运行一次。但如果玩家回答之前模组被禁用了，宿主会屏蔽这个回调，它永远不会到达。因此：

- 回调是 `FnOnce`，运行一次以后就被释放；
- 在被屏蔽的那条路径上，存放闭包的内存是有意泄漏的。能释放它的代码在一个可能已经卸载的动态库里，去释放它才是真正的释放后使用。

所以，必须执行的清理工作不该放在表单回调里：玩家可能永远不点。

## 24433f368e

>  A custom form: input fields, toggles, dropdowns and sliders.

自定义表单：输入框、开关、下拉框和滑块。

## 39a4b0b9a2

>  Creates a custom form with the given title.

使用给定标题创建自定义表单。

## 6a1afb7d4e

>  Sets the submit button label.

设置提交按钮的文字。

## a27269141e

>  Adds a heading to the form.

向表单添加一个标题。

## 7ac91f7177

>  Adds a text label to the form.

向表单添加一个文本标签。

## da239648dd

>  Adds a visual divider to the form.

向表单添加分隔线。

## c95112f060

>  Adds a text input identified by `name`, with a label, placeholder, and default value.

添加以 `name` 标识的文本输入框，并设置标签、占位文字及默认值。

## 7f1d8582c0

>  Adds a named toggle with its initial checked state.

添加具名开关并设置其初始选中状态。

## 9fc1904c27

>  Adds a dropdown with a list of labels and a default selected index.

添加下拉列表并指定选项标签和默认选中索引。

## 162fc25dd9

>  Adds a step slider whose choices are the supplied labels.

添加分步滑块，使用给定标签作为可选值。

## c9567eb78d

>  A slider.
>
>  An out-of-range default, or a `(max-min)` that is not a whole multiple of `step`,
>  makes the Bedrock client render nothing of the form at all, which the player sees as
>  it opening and disappearing. The host clamps and warns, and getting it right before
>  passing it in is better.

一个滑块。

默认值超出范围，或者 `(max-min)` 不是 `step` 的整数倍，基岩版客户端会把整个表单都画不出来，玩家看到的是表单一打开就消失。宿主会截断并发出警告，但传进来之前就弄对更好。

## 1afd00343f

>  Sends the form to a player and calls `cb` when a response arrives.
>
>  The callback may not run if the mod is disabled before the player responds.

将表单发送给玩家，收到响应时调用 `cb`。若玩家响应前模组已停用，回调可能不会执行。

## 8df2b9c1e1

>  A simple form: a column of buttons.

简单表单：一列按钮。

## 5f3dc0e2cc

>  Creates a simple form with the given title.

使用给定标题创建简单表单。

## 34a29d29a8

>  Sets the text shown above the buttons.

设置显示在按钮上方的文字。

## 427964d2ee

>  Adds a button; its position becomes the response index.

添加一个按钮。按钮的位置就是响应中返回的索引。

## e3dcf22a34

>  A button with an icon. `image_type` is `"path"` or `"url"`.

一个带图标的按钮。`image_type` 是 `"path"` 或 `"url"`。

## 4c28381c1a

>  Adds a heading to the form content.

向表单内容添加标题。

## 4baad596f0

>  Adds a text label to the form content.

向表单内容添加文本标签。

## e51c3937b2

>  Adds a visual divider to the form content.

向表单内容添加分隔线。

## 60aa658d0b

>  Sends it.
>
>  A form with no button at all cannot be pressed and can only be closed. It is stopped
>  here in advance, because it is almost always a list that assembled empty rather than
>  something intended.

发送这个表单。

一个按钮都没有的表单没法点，只能关掉。这里提前拦下，因为这种情况几乎总是一个拼装出来是空的列表，很少是有意为之。

## 23b71c0ac9

>  The value one control of a custom form returns.

自定义表单里一个控件返回的值。

## 2581f00096

>  Returns the value as an index when it is an index or a non-negative number.

值为索引或非负数时，将其作为索引返回。

## ab2e99f78a

>  Returns the value as a number; indices become numbers and booleans become `0.0` or `1.0`.

以数值返回该值。索引转换为数值，布尔值转换为 `0.0` 或 `1.0`。

## b28e7170b3

>  Returns a numeric value as `i64`; floating-point values are truncated toward zero.

将数值转换为 `i64`，浮点值向零截断。

## c6fa0db0bc

>  Returns the value as a boolean; numeric zero is `false` and nonzero is `true`.

将值转换为布尔值。数值零为 `false`，非零为 `true`。

## 41bd101ed7

>  Returns the value as text, or `None` when it is not a text value.

返回文本值，其他类型返回 `None`。

## 5aa5db8534

>  A modal form: some text and two buttons.

模态表单：一段文字和两个按钮。

## a41ddd2f39

>  Creates a modal form with the given title and message.

使用给定标题和消息创建模态表单。

## 09e64ce298

>  Sets the label on the upper (affirmative) button.

设置上方确认按钮的文字。

## 181996ec00

>  Sets the label on the lower (negative) button.

设置下方否定按钮的文字。

## f1265555c7

>  A player's answer to a form.

玩家对一个表单的回答。

## 78b551ac6b

>  Returns whether the player closed the form without submitting an answer.

判断玩家是否在提交答案前关闭了表单。

## c1f1c477ac

>  Reads the value of one control of a custom form.

读取自定义表单里一个控件的值。

## 3d5277c5c0

>  Reads the text of the selected item of one control of a custom form.

读取自定义表单里一个控件所选那一项的文字。

## 180fcf4031

>  Objectives and participant scores on the server scoreboard.

管理服务端计分板上的计分项和参与者分数。

## 74d56c4c4e

>  The scoreboard facade. Zero sized.

计分板门面。零大小。

## a4a9545861

>  Returns a handle to the server scoreboard.

返回服务端记分板的句柄。

## e5788f4d53

>  Creates a dummy objective. It fails when one of that name already exists.

创建一个 dummy 计分项。同名的计分项已经存在时失败。

## 09beefb73b

>  Removes an objective by its identifier.

按标识符移除记分项。

## d9f188a8cf

>  Lists the objectives currently registered on the server.

列出服务端当前注册的记分项。

## 2a00837636

>  Returns `Ok(Some(0))` for a recorded zero and `Ok(None)` for a participant
>  without a score. Reading a missing objective returns an error.

已记录的零分返回 `Ok(Some(0))`，参与者在此计分项下没有分数时返回 `Ok(None)`。读取不存在的计分项会返回错误。

## a360ed1a8b

>  Sets it to `value` and returns the value after the write.

设为 `value`，返回写入以后的值。

## aa0ad43be7

>  Adds `delta` to a participant score and returns the resulting score.

给参与者的分数加上 `delta` 并返回更新后的分数。

## c54ffd899d

>  Subtracts `delta` from a participant score and returns the resulting score.

从参与者的分数中减去 `delta` 并返回更新后的分数。

## dc94e55258

>  Erases the score of this person on this objective, which is not setting it to 0.

抹掉这个人在这个计分项上的分数，这和设为 0 是两回事。

## c326edde44

>  Displays an objective in the selected scoreboard slot.

在指定的记分板显示槽中显示一个记分项。

## 00aad1f585

>  Clears the objective currently displayed in the selected slot.

清除指定显示槽当前显示的记分项。

## a361ca5ad6

>  The display slot of a scoreboard.

计分板的显示位置。

## 736e487373

>  The host dispatches on this string.

宿主按这个字符串分派。

## 6b7649230c

>  One objective.

一个计分项。

## 52106ea6a9

>  Raw packet interception.
>  This layer handles closure ownership, the panic fence, and gathering `{ptr,len}` into a `&[u8]`.
>  It interprets not one byte of the body: version differences, field layout and codecs all live on
>  the caller's side. A loader usable across versions cannot understand the wire format of every
>  version at once.
>
>  # Threads: read this before writing any state
>
>  An inbound callback runs on the thread pumping that connection and an outbound one on the thread
>  that started the send. Usually that is the server thread, but an async flush means it is not
>  guaranteed, which is why the closure bound is `Send + Sync` and not `Send`: the same closure may
>  be entered by several threads at once.
>
>  With several subscribers, each sees the output of the previous one in registration order, and
>  the first Drop wins with everything after it skipped. The subscription table is snapshotted
>  before dispatch, so registering and deregistering inside a callback is safe.

原始数据包拦截。

这一层负责闭包的所有权、panic 围栏，以及把 `{ptr,len}` 收集成 `&[u8]`。包体它一个字节都不解读：版本差异、字段布局和编解码都在调用方那边。一个能跨版本使用的加载器，没办法同时理解每个版本的线上格式。

**线程：写任何状态之前请先读这一段**

收到的包，回调在泵送这个连接的线程上运行；发出的包，回调在发起发送的线程上运行。通常是服务器线程，但有异步刷新，所以并不保证。这就是闭包的约束是 `Send + Sync`、只有 `Send` 不够的原因：同一个闭包可能同时被几个线程进入。

有多个订阅者时，按注册顺序，每一个看到的是前一个的输出，第一个 Drop 生效，之后的全部跳过。分发前会给订阅表拍一个快照，所以在回调里注册和注销是安全的。

## a931b992ff

>  The packet a callback receives. Valid only during the callback.

回调收到的数据包。只在回调期间有效。

## 78358ef70a

>  Returns whether this hook matched inbound or outbound traffic.

返回此钩子匹配的是入站还是出站流量。

## ce4592af63

>  The id of this connection. Stable across packets and usable as the key of per-connection
>  state.

这个连接的 id。在多个数据包之间保持不变，可以用作按连接保存状态的键。

## b9e63da166

>  The peer address as `ip:port`. For diagnostics; use `conn_id` as a key.

对端地址，形如 `ip:port`。用于诊断；当作键请用 `conn_id`。

## 954f268a8b

>  Returns the numeric Bedrock packet identifier.

返回基岩版数据包的数值标识符。

## 2fe5269945

>  Returns the sender sub-client identifier.

返回发送方的子客户端标识符。

## 9b413b763f

>  Returns the target sub-client identifier.

返回目标子客户端的标识符。

## c31c93cfe1

>  The body, without the header, since the packet id and sub id are already decoded.
>
>  That is deliberate: a rewriter only supplies a new body and the host re-encodes the
>  header from `edit`, so changing a packet id is a field assignment rather than varint
>  surgery.

包体，不含包头，因为数据包 id 和子 id 已经解码好了。

这是有意的：改写方只提供新的包体，宿主根据 `edit` 重新编码包头，所以改数据包 id 只是给一个字段赋值，不用去拆变长整数。

## 12819af4f8

>  Replaces the body. It may be called several times in one callback and the last one
>  counts.

替换包体。一次回调里可以调用多次，以最后一次为准。

## 6881fd1c3d

>  Rewrites the packet id, for remapping onto the numbering of another version.

改写数据包 id，用于映射到另一个版本的编号上。

## fca1f0a9a9

>  Updates the sender sub-client identifier in the packet header.

更新包头中的发送方子客户端标识符。

## 77caeea2f5

>  Updates the target sub-client identifier in the packet header.

更新包头中的目标子客户端标识符。

## 034d20e476

>  Returns the packet hook registry for the current host.

返回当前宿主的数据包钩子注册表。

## 40e2971d9a

>  Registers a packet interceptor.
>
>  The closure needs `Send + Sync`; see the thread section of the module header. A callback
>  is not guaranteed to be on the server thread and may be entered by several threads at
>  once.

注册一个数据包拦截器。

闭包需要 `Send + Sync`；见模块开头的线程一节。回调不保证在服务器线程上，也可能同时被几个线程进入。

## f1b0a6a6d0

>  As [`Packets::intercept`], but the interceptor runs only for the listed packet ids.
>
>  This is the form to use whenever the ids are known, which is nearly always. The
>  unfiltered form costs one callback per packet in each direction it asked for, chunk
>  data included, while here the host passes a packet no subscriber listed through before
>  taking any lock. `ids` are `MinecraftPacketIds` values in `0..1024`; an id outside that
>  range is ignored by the host, and a list with nothing left is refused.
>
>  On a host without this slot the call falls back to the unfiltered form and filters the
>  id in the trampoline, so the interceptor still sees only the ids it asked for, at the
>  cost of one callback per packet.

和 [`Packets::intercept`] 一样，但拦截器只对列出的数据包 id 运行。

只要知道 id，就该用这种形式，而这几乎总是成立的。不过滤的形式在它要求的每个方向上，每个数据包都要调用一次回调，区块数据也算在内；这里，没有任何订阅者列出的数据包，宿主在加锁之前就直接放行。`ids` 是 `0..1024` 范围内的 `MinecraftPacketIds` 值；超出范围的 id 会被宿主忽略，过滤后一个不剩的列表会被拒绝。

在没有这个槽位的宿主上，调用会退回到不过滤的形式，并在跳板函数里按 id 过滤，所以拦截器看到的仍然只是它要的那些 id，代价是每个数据包一次回调。

## 18c8099de4

>  Registers an observer of connection opens and closes.

注册一个观察连接打开和关闭的回调。

## 6862589955

>  A registered packet interceptor.
>
>  Dropping it deregisters. `forget()` keeps it alive until the mod unloads, and it is
>  explicit because registering and discarding looks identical in code to registering and
>  forgetting to keep the returned value, and the latter is a bug. The host clears what
>  remains when the mod unloads, at teardown stage 90.

一个已注册的数据包拦截器。

丢弃它就会注销。`forget()` 让它一直存活到模组卸载；要明确调用它，是因为「注册后丢弃」和「注册后忘了保存返回值」在代码里看起来一模一样，而后者是个 bug。模组卸载时，宿主会在拆除的第 90 阶段清掉剩下的拦截器。

## 4d70968396

>  Gives up automatic deregistration on drop and keeps the host registration until mod unload.
>  Callback storage remains intentionally retained for process safety.
>
>  This step is explicit because registering and discarding looks identical in code to
>  registering and forgetting to keep the returned value, and the latter is a bug where the
>  interceptor disappears the moment it is installed.

放弃在 `Drop` 时自动注销，宿主注册会一直保留到模组卸载。为了保证进程安全，回调存储会有意保留。

显式调用有其意义：注册后随手丢弃返回值和忘了保存返回值看起来一样，后一种是 bug，拦截器会在安装后立刻消失。

## 22a7239caf

>  The direction of a packet.

数据包的方向。

## af24a2fc4b

>  Which directions to select at registration.

注册时选择哪些方向。

## 6285e6a50c

>  What the callback does with this packet.

回调对这个数据包怎么处理。

## 3b30444910

>  The two states of a connection.
>
>  A close is the only reliable signal to clear the state of a connection: one that never
>  completed the login handshake never becomes a Player and no player event covers it.

连接的两种状态。

关闭是清除一个连接的状态时唯一可靠的信号：没有完成登录握手的连接永远不会成为 Player，任何玩家事件都覆盖不到它。

## 9f59f57dc6

>  Server runtime control: freezing, stepping and warping ticks, plus performance sampling broken
>  down by subsystem.
>  These do not live in [`crate::runtime::host`]: that layer speaks about the host itself, meaning
>  scheduling, executing commands and the operating system, and holds for another game, while a
>  tick is the rhythm of the world simulation and is a game concept.
>
>  # A hook is installed and never removed
>
>  The detour installs lazily on the first call and stays. The reason is that a control call may
>  come from a command handler executing inside the tick, where removing a hook is unsafe. The idle
>  cost is one predictable branch per frame.
>
>  # Players still move while frozen
>
>  Freezing stops mobs, blocks, redstone and time. Movement is client authoritative and the network
>  runs outside the level tick, so players keep walking and chatting.

服务器运行时控制：冻结、单步或快进刻，并按子系统采样性能。
这些 API 不属于 [`crate::runtime::host`]：后者描述宿主自身，提供任务调度、执行命令和操作系统信息，在其他游戏中也适用；而刻是世界模拟的节拍，属于游戏概念。

# hook 安装后不会移除

第一次调用时才安装 detour，并保持安装状态。控制调用可能发生在 tick 内执行的命令处理器中，此时移除 hook 并不安全。闲置时每帧只多一次可预测的分支。

# 冻结时玩家仍可移动

冻结会停止生物、方块、红石和时间。玩家移动由客户端权威处理，网络也运行在关卡 tick 之外，因此玩家仍能走动和聊天。

## c1e28fd205

>  The server runtime facade. Zero sized.

服务器运行时的门面。零大小。

## e7b2d4c96c

>  Returns the zero-sized server control facade.

返回零大小的服务器控制句柄。

## bff5b114f5

>  Freezes or unfreezes the world.

冻结或解冻世界。

## 67b72d3b9e

>  Valid only while frozen: lets `n` more frames through.

只在冻结时有效：再放过 `n` 帧。

## 98af3bd080

>  The time warp. `0 < factor <= 100`, below 1 is slow motion and 1.0 is normal.

时间加速。`0 < factor <= 100`，小于 1 是慢动作，1.0 是正常速度。

## 12b909f84e

>  Opens a sampling window of `ticks` frames, from 1 to 12000. Only one window at a time.

开启一个 `ticks` 帧的采样窗口，1 到 12000。同一时间只有一个窗口。

## 3f96440074

>  Starts a detailed window of 1 to 12000 level ticks. The legacy and detailed windows share one sampler.

启动 1 至 12000 个世界刻的详细采样。基础窗口与详细窗口共用一个采样器。

## a18df8a86c

>  Starts detailed sampling and skips the first spawner call in each sampled chunk tick.
>  Natural chunk spawning resumes after `ticks` world ticks or on mod unload. The report includes block work
>  between the skipped call and the next queue drain. Use [`Self::take_detailed_profile`] to read it.

开始详细采样，每个采样区块每刻跳过第一次刷怪调用，从该处计时到下一次刻队列处理。经过 `ticks` 个世界刻或模组卸载后，恢复正常刷怪。调用 [`Self::take_detailed_profile`] 读取报告。

## e53ad5d482

>  Takes a completed detailed window once. Returns `None` while collecting samples.
>  A legacy window can be consumed using [`Self::take_profile`].

取走已完成的详细报告，同一窗口只能取一次；尚在采样时返回 None。基础窗口可用 take_profile 读取。

## 22e7d8ee5b

>  Overrides the maximum number of block ticks processed by each queue drain. `None` restores the engine limit.
>  One mod can own the override at a time. Unloading that mod restores the engine limit.

设置每次排空方块刻队列时最多处理的条目数。只允许一个模组持有该设置；传入 None 或卸载模组将恢复引擎限制。

## 77ebb2a2a7

>  Takes the sampling report.
>
>  Sampling still running gives `Ok(None)`, and one window succeeds exactly once.
>
>  The per-item times are inclusive of nesting, so they are read side by side and not
>  summed.

取回采样报告。

还在采样时返回 `Ok(None)`，一个窗口只会成功一次。

各项时间包含了嵌套的部分，所以要并排对照着看，不要相加。

## a62ab582e7

>  Reads the engine simulation timer on the server thread.

在服务器线程读取引擎模拟计时器。

## 40e1f70733

>  Sets the engine timer multiplier. A scale of 1.0 gives normal speed, and zero stops elapsed simulation time.

设置引擎计时器倍率。1.0 表示正常速度，零停止累计模拟时间。

## d70b630409

>  Pauses or resumes the engine simulation timer.

暂停或恢复引擎模拟计时器。

## 096ede7f48

>  Sets the remaining simulation timer steps. Read these back with [`Self::simulation_clock`].

设置剩余的模拟步数。可通过 simulation_clock 读回。

## 67da0a1104

>  Whether the simulation is paused.

模拟是否暂停。

## a91fd16732

>  The wall-clock period of the last frame in seconds. At 20 TPS it is 0.05.
>
>  This is the frame period, sleep included, and not the time the server spent computing
>  the tick: on an idle server it reads 0.05 all the same. It is kept for callers that want
>  the raw engine value; [`Server::tps`] and [`Server::mspt`] are the numbers a monitor
>  wants.
>
>  The host returns -1.0 when it cannot read it, translated here into an `Err`: a negative
>  frame duration would have a caller compute a negative TPS without noticing.

上一帧实际经过的时间，单位秒。20 TPS 时是 0.05。

这是帧的周期，包含休眠，和服务器计算这一刻所花的时间是两回事：空闲的服务器上它一样读到 0.05。保留它，是给想要引擎原始值的调用方用的；监控要的数字是 [`Server::tps`] 和 [`Server::mspt`]。

宿主读不出来时返回 -1.0，这里转成 `Err`：负的帧时长会让调用方在不知不觉中算出负的 TPS。

## 8fc5d90921

>  Ticks per second over the last 5 seconds of wall clock.
>
>  Measured by counting the `Level::tick` calls that really run and dividing by elapsed
>  time, so it stays right under the tick warp (reads above 20), the tick freeze (reads
>  0) and lag (reads below 20). The reciprocal of one frame period is not this number:
>  it reads above 20 on about half the frames of an idle server and reads 20 while the
>  world is frozen.
>
>  `Err` until the host has sampled its first frame, which takes two ticks after start.

最近 5 秒实际时间里每秒运行的刻数。

测量方法是数真正运行过的 `Level::tick` 调用次数，再除以经过的时间，所以在刻加速（读数高于 20）、刻冻结（读数为 0）和卡顿（读数低于 20）时都准确。一帧周期的倒数和这个数是两回事：空闲的服务器上，大约一半的帧算出来高于 20，世界冻结时它仍然是 20。

宿主采样到第一帧之前返回 `Err`，启动后要等两刻。

## e7ad72520d

>  As [`Server::tps`], over a window of `window_seconds` (1..=60, clipped by the host).

和 [`Server::tps`] 一样，但窗口是 `window_seconds` 秒（1 到 60，超出由宿主截断）。

## 5d9ac7aa36

>  Duration of the last server tick recorded by the engine profiler.

引擎性能分析器记录的上一次服务器刻时长。

## 2412008f68

>  Milliseconds spent computing each tick, averaged over the last 5 seconds.
>
>  This excludes the idle sleep between frames: a healthy server reads a few
>  milliseconds and only approaches 50 when it is saturated. `tick_delta_time() * 1000`
>  is not this number, it is the frame period and reads about 50 on an idle server.

最近 5 秒里，每一刻计算所花的毫秒数的平均值。

它不包括帧与帧之间空闲的休眠：健康的服务器读数是几毫秒，只有满负荷时才接近 50。`tick_delta_time() * 1000` 和这个数是两回事，那是帧的周期，空闲的服务器上大约是 50。

## 53100036f1

>  As [`Server::mspt`], over a window of `window_seconds` (1..=60, clipped by the host).

和 [`Server::mspt`] 一样，但窗口是 `window_seconds` 秒（1 到 60，超出由宿主截断）。

## 6fd3317bc4

>  Inclusive time and call count for one engine operation.

某项引擎操作的累计耗时（含嵌套调用）与调用次数。

## 2d04549bb3

>  Timing attributed to a chunk during the sampling window.

采样窗口内归属于一个区块的耗时。

## 0534f88ddc

>  Largest queue seen at a drain, grouped by the position of its first pending entry.

按队首待处理方块的位置，记录开始处理时见到的最大队列长度。

## 4cbfad50f8

>  Actor ticks grouped by dimension, entity identifier and name tag.

按维度、实体标识和名称标签分组的实体刻。

## 753ad0d4db

>  Attribution collected by [`Server::begin_detailed_profile`]. Times include nested calls.

由 begin_detailed_profile 收集的耗时明细，包括嵌套调用。

## 98ba901e8a

>  Snapshot of the engine timer used to advance the simulation.

推进模拟的引擎计时器快照。

## 098985ca99

>  The host and the system themselves: the capabilities that involve no game concept.
>
>  What belongs here is decided by whether it speaks about the host or the world. Run
>  state, handing a task back to the server thread, executing a command and asking the
>  operating system its name all hold for another game as well; players, blocks and items
>  do not.

宿主和系统本身：不涉及任何游戏概念的能力。

放在这里的标准，是它说的是宿主还是世界。运行状态、把任务交回服务器线程、执行命令、问操作系统叫什么名字，换一个游戏也都成立；玩家、方块和物品就不行。

## 0c963d2c74

>  The host facade. Zero sized and freely `Copy`.

宿主门面。零大小，可以随意 `Copy`。

## f3baf1c217

>  Returns a handle to the current host.

返回当前宿主的句柄。

## 58c6623d75

>  Which stage the server is in. The ABI marks it thread safe, so any thread may ask.

服务器处在哪个阶段。ABI 把它标为线程安全，所以任何线程都可以问。

## d9d9a68f4a

>  Runs a closure on the host's default game thread, the client thread on a client host.
>  The returned ticket can be canceled with [`Host::cancel`].

在宿主的默认游戏线程运行闭包。客户端宿主使用客户端线程。可以把返回的任务编号传给 [`Host::cancel`] 取消任务。

## c8c0c375ab

>  Runs a closure on the current dedicated or integrated server thread. Use this in a
>  client key handler to query the authoritative player and execute a command as that player.
>  A remote-only client returns an error. A queued task belongs to the current server session.

在当前专用服务器或本地集成服务器的线程上运行闭包。客户端按键回调可以通过它取得服务端的玩家对象，并以该玩家的身份执行命令。只连接远程服务器时返回错误。任务仅在提交时的服务器会话中有效。

## e52b6742e0

>  As above, but runs after `delay`. Thread safe.
>
>  It takes a `Duration` rather than a bare millisecond count: whether the 5 in
>  `schedule_after(5, ...)` means five milliseconds or five seconds is answered only by the
>  parameter name, which is invisible at the call site. Putting the unit in the type makes
>  the call site carry the answer.
>
>  The ABI side is in milliseconds, so this converts once. A duration exceeding `u64`
>  milliseconds is clamped to the maximum rather than wrapping to a small number, since
>  wrapping would turn run in a year into run immediately.

同上，但在 `delay` 之后运行。线程安全。

它接收 `Duration`，不接收裸的毫秒数：`schedule_after(5, ...)` 里的 5 是五毫秒还是五秒，只有参数名能回答，而参数名在调用处看不见。把单位放进类型里，调用处自己就带着答案。

ABI 那一侧用毫秒，所以这里换算一次。超过 `u64` 毫秒的时长会被截断到最大值，不会回绕成一个小数字，否则「一年后运行」就成了「立刻运行」。

## 8b17e6120a

>  Cancels a task that has not run yet. A ticket that already ran, was already cancelled,
>  or does not belong to this mod returns `false`.
>
>  A cancelled closure is dropped without being called, before this returns.

取消一个尚未运行的任务。票据已经运行过、已经取消过或不属于本 mod 时返回 `false`。

 被取消的闭包不会被调用，在本函数返回之前就会被释放。

## 2b43df493a

>  How many tasks under this mod have not run. Suited to asserting 0 in `on_unload`: a
>  host that cannot count returns `Err`, which the assertion receives in place of a 0.

这个模组名下还有多少任务没运行。适合在 `on_unload` 里断言它为 0：宿主数不出来时返回 `Err`，断言拿到的是一个错误，没有拿到 0。

## 136c003aab

> use try_pending_tasks: this answers 0 when the host cannot count, which passes the assertion it exists for

请用 `try_pending_tasks`：宿主数不出来时，这个函数回答 0，正好能通过它本该把关的那个断言

## 3b431d702c

>  How many tasks under this mod have not run, and 0 when the host cannot count.

这个模组名下还有多少任务没运行；宿主数不出来时返回 0。

## 400a5318cc

>  Executes a command as the console and returns its output.
>
>  The two `Err` cases stay apart: a missing slot, meaning the host is too old, and the
>  command itself failing, where `success == false` and the output holds the error.

以控制台的身份执行一条命令，返回它的输出。

两种 `Err` 是分开的：缺少槽位，意思是宿主太旧；命令本身执行失败，这时 `success == false`，输出里是错误信息。

## 930cb496ee

>  Lists every event id the host can currently resolve.
>
>  Printing this list when a subscription fails is far more useful than a bare subscribe
>  failed (contract §5.3: a log line has to answer what to do about it).

列出宿主当前能解析的所有事件 id。

订阅失败时打印这份列表，比光秃秃的一句「订阅失败」有用得多（契约 §5.3：日志要回答该怎么办）。

## 4dce39bff2

>  Information at the operating-system level. `prop` comes from `sys::PIER_SYS_*`.

操作系统层面的信息。`prop` 取自 `sys::PIER_SYS_*`。

## 70e11b8202

>  Information at the server level. `prop` comes from `sys::PIER_SRV_*`.

服务器层面的信息。`prop` 取自 `sys::PIER_SRV_*`。

## c2c1b5c2d6

>  Returns the mods root directory path where LeviLamina loads mods from.
>
>  This is typically `"C:\BDS\mods"` on Windows or `/path/to/server/mods` on Linux.
>  Mods can use this to construct paths to their own directories dynamically
>  instead of hardcoding `"plugins/"` or `"mods/"`.

返回 LeviLamina 加载模组所使用的 mods 根目录路径。

 Windows 通常为 `C:\BDS\mods`，Linux 通常为 `/path/to/server/mods`。模组可据此动态拼出自己的目录，避免硬编码 `plugins/` 或 `mods/`。

## 9b3bd7a3ad

>  One of this mod's own directories. The path comes from LeviLamina, which decides where
>  a mod lives, so a mod never builds it from a folder name; the directory may not exist
>  yet, and the mod creates what it writes into.

本 mod 自己的某个目录。路径来自 LeviLamina，由它决定 mod 放在哪里，所以 mod 从不按文件夹名拼路径；
 目录可能还不存在，mod 要自己创建写入的目录。

## a3759748b4

>  Lists all currently loaded Pier mods with their name, version, and directory.
>
>  Returns a vector of `LoadedMod` structs. This allows mods to discover other
>  loaded mods and their locations at runtime.

列出当前已加载的所有 Pier 模组及其名称、版本和目录。

 返回由 `LoadedMod` 结构体组成的向量，供模组在运行时查询其他已加载模组及其位置。

## 6d0dc623b9

>  Returns the network protocol reported by the running loader, not the version
>  stored in the save. See [`Self::level_protocol_version`] for the latter.

返回当前加载器报告的网络协议号。存档记录的协议号见 [`Self::level_protocol_version`]。

## 7e27424864

>  The protocol the **level** was last written by (`LevelData::mNetworkVersion`).
>
>  This says how old the save is. It is not what the server speaks, and using it as
>  such is the bug this pair of accessors was split to prevent.

**关卡**最后一次被写入时所用的协议（`LevelData::mNetworkVersion`）。

它说明存档有多旧，和服务器使用的协议无关；把它当成服务器的协议，正是拆出这一对访问函数要防止的错误。

## 968fafa53e

>  Returns `major.minor.patch` for the running game build.

以 `major.minor.patch` 格式返回当前游戏版本。

## 5138921fba

>  The version of the LeviLamina this server runs.

这个服务端运行的 LeviLamina 的版本。

## 8d861ab03b

>  The id of the server process.

服务端进程的 id。

## 7b9f7738a1

>  The name of the loaded world.

已加载世界的名字。

## e591c4c40c

>  Reads the authoritative server tick ID used for player interactions and HUD updates.

读取服务端用于玩家交互和 HUD 更新的权威刻编号。

## 1a7acea5c7

>  Returns whether the current world uses hardcore rules.

判断当前世界是否启用极限模式规则。

## 5949ab880a

>  How many times the world has been opened.

这个世界被打开过的次数。

## 03bd71624b

>  Returns whether education edition features are enabled.

判断是否启用了教育版功能。

## edfe4ac6f9

>  The BDS version string, from `Common::getGameVersionString`.

BDS 的版本字符串，取自 `Common::getGameVersionString`。

## 5aa1b7e3f4

>  Returns the packet hook registry for this host.

返回此宿主的数据包钩子注册表。

## d198bd77a3

>  Returns the current server tick when the host can report it.

宿主支持报告时返回当前服务器刻数。

## 9a14373180

>  Returns the online player count when the host can report it.

宿主支持报告时返回在线玩家数。

## ae9bf52943

>  Reads an environment variable.
>
>  Failing to read and reading an empty string are the same empty string here: the failure
>  bit of this slot on the ABI means only that the host could not perform the read, and an
>  existing empty variable in a process environment is the same as an absent one.

读取一个环境变量。

读取失败和读到空字符串，在这里都是同一个空字符串：这个槽位在 ABI 上的失败位只表示宿主没能执行读取，而进程环境里一个存在但为空的变量，和不存在是一样的。

## 2690d0c577

>  Sets an environment variable. It affects this process only.

设置一个环境变量。只影响这个进程。

## cc09941b44

>  Whether this host runs under Wine, and `Err` when the host cannot tell.
>
>  Worth asking on its own: some Windows APIs behave differently under Wine than on real
>  Windows, and the symptom usually appears far from the cause.

这个宿主是否运行在 Wine 下；宿主分辨不出来时返回 `Err`。

这个问题值得单独问：有些 Windows API 在 Wine 下的行为和真正的 Windows 不同，症状通常出现在离原因很远的地方。

## 1264a50999

> use try_is_wine: this answers false when the host cannot tell

请用 `try_is_wine`：宿主分辨不出来时，这个函数回答 false

## d7a4915d45

>  Whether this host runs under Wine, and `false` when the host cannot tell.

这个宿主是否运行在 Wine 下；宿主分辨不出来时返回 `false`。

## eb2a021517

>  Returns the operating-system name reported by the host.

返回宿主报告的操作系统名称。

## 6d0c8c9563

>  The operating system version string.

操作系统的版本字符串。

## 4f22f48b33

>  Returns the server locale identifier, when available.

可用时返回服务端的语言区域标识符。

## 4c0b8593d9

>  Returns the host local date and time.

返回宿主本地的日期和时间。

## e931849817

>  The world facade.
>
>  This accessor forms no cycle with `Host`: `world` really does need
>  `Host::execute_command` for its deprecated ticking areas, but the entry point on each side
>  is only the `get()` of a zero-sized facade and no state is shared. The layering check
>  declares this edge explicitly.

世界接口的入口。

这个访问器不会与 `Host` 形成循环依赖：`world` 里已弃用的常加载区域确实要用到 `Host::execute_command`，但两边的入口都只是零大小外观的 `get()`，不共享任何状态。分层检查里明确声明了这条边。

## 7dd34aa1d7

>  Server runtime control: freezing ticks, warping them, and performance sampling.

服务器运行时的控制：冻结刻、加速刻，以及性能采样。

## 44000bf370

>  The run stage of the server, mirroring `ll::GamingStatus`.

服务器的运行阶段，对应 `ll::GamingStatus`。

## e5b88e0a7c

>  One of this mod's own directories, as LeviLamina keeps them for it.

本 mod 自己的某个目录，按 LeviLamina 为它保存的位置。

## e4a4bced0c

>  Information about a loaded Pier mod.

已加载的 Pier 模组信息。

## 2b07b7b179

>  The cross-mod event bus: broadcast, with no return value.
>
>  Complementary to [`crate::integrations::service`]: the bus is one to many, returns nothing and guarantees no
>  order, while a service is one to one, returns a value and holds its name exclusively.
>
>  # A mod does not receive its own publish
>
>  A mod does not receive its own publish. Notifying yourself is a direct function call, and
>  publishing to yourself is the one cycle no depth limit can tell apart. A cross-mod cycle, A to B
>  to A, is caught by the depth cap, and hitting it discards the innermost publish with a log line.
>
>  # The whole family is thread safe and a callback runs on the publisher's thread
>
>  A callback therefore must not touch world state; touching it means `Host::schedule` back onto
>  the server thread. One handler may run concurrently on several publisher threads, so its
>  callback type is `Fn + Send + Sync`; use interior mutability for captured state.

跨模组事件总线：广播消息，不返回结果。

与 [`crate::integrations::service`] 互补：总线是一对多、无返回值且不保证顺序；服务是一对一、返回结果，并独占名称。

# 发布方不会收到自己发布的消息

模组不会收到自己发布的消息。通知自身应直接调用函数；向自身发布是深度上限无法识别的唯一环路。A 调用 B 再回到 A 的跨模组环路会由深度上限捕获；触及上限时，最内层发布会被丢弃并记录日志。

# 所有回调都可并发，且在发布线程上执行

因此回调不能直接访问世界状态；需要回到服务器线程时，应使用 `Host::schedule`。同一个处理器可能在多个发布线程上并发运行，因此回调类型要求 `Fn + Send + Sync`；捕获的共享状态应使用内部可变性。

## 0afde0f4f6

>  Subscribes to a topic.
>
>  A `true` from the callback is a veto, which only [`publish_vetoable`] reads; an
>  ordinary [`publish`] ignores the return value.

订阅一个主题。

回调返回 `true` 表示否决，只有 [`publish_vetoable`] 会读它；普通的 [`publish`] 忽略返回值。

## b060a53e22

>  Broadcasts. It returns how many subscribers really ran, and 0 is a normal result
>  meaning nobody is listening.

广播。返回实际运行了多少个订阅者，0 是正常结果，表示没有人在听。

## 6dc13c4d26

>  Broadcasts and collects the veto bit.

广播，并收集否决位。

## 1ada6d7f97

>  How many subscribers this topic currently has, across every mod.
>
>  For skipping the cost of assembling a payload nobody will read.

这个主题当前有多少订阅者，所有模组加在一起。

用来在没人会读的时候，省掉拼装载荷的开销。

## d299c73b8f

>  One subscription. Dropping it unsubscribes.
>
>  [`Subscription::forget`] keeps it alive until the mod unloads, when the host clears it.

一个订阅。丢弃它就会取消订阅。

[`Subscription::forget`] 让它一直存活到模组卸载，那时由宿主清掉。

## 048e2f2946

>  Returns the host-assigned identifier for this subscription.

返回宿主为此订阅分配的标识符。

## 78364f019a

>  Returns the topic this subscription listens to.

返回此订阅监听的主题。

## 47c6c46b3e

>  Keeps the subscription active until the host unloads this mod.
>
>  Unlike dropping the value, this does not ask the host to unsubscribe.

保留订阅，直至宿主卸载此模组。调用此方法将跳过句柄析构时的退订操作。

## d373a429f6

>  The result of one vetoable broadcast.

一次可否决广播的结果。

## 62356cacb8

>  Cross-mod services: one question, one answer.
>
>  Complementary to the bus, which broadcasts and returns nothing. A name is exclusive:
>  one name has one provider, and taking one is refused by the host, whose log names the
>  holder, which is far easier to diagnose than the later registration winning.
>
>  [`call`] gives a bare `String` while [`call_json`] deserializes straight into the type
>  you want, where a parse failure is a definite error and not the fallback of an
>  `unwrap_or`.
>
>  The errors are categorized in [`CallError`]: no such service and the service refusing
>  are two different things. The first usually means a missing dependency or a misspelled
>  name, and the second is a refusal by business logic.

跨模组服务：一问一答。

和总线互补，总线是广播，不返回任何东西。名字是独占的：一个名字只有一个提供方，再去占会被宿主拒绝，宿主的日志会写出谁占着这个名字；这比后注册的悄悄胜出好排查得多。

[`call`] 返回一个裸的 `String`，[`call_json`] 直接反序列化成你要的类型，解析失败是明确的错误，不会变成某个 `unwrap_or` 的兜底值。

错误在 [`CallError`] 里分了类：服务不存在和服务拒绝是两回事。前者通常意味着缺少依赖或者名字拼错，后者是业务逻辑的拒绝。

## 403cbb0391

>  Calls a service and returns the raw reply text.

调用一个服务，返回原始的回答文本。

## ba3e95dc96

>  Calls the exact provider registration recorded by [`list`]. A replacement,
>  even by the same mod, cannot receive an in-flight caller's request.

调用 [`list`] 记录下的那一次提供方注册。即使是同一个 mod 重新注册的替代者，也收不到
 正在进行中的调用方的请求。

## 221493aac3

>  Calls a service and deserializes the reply from JSON into `T`.
>
>  This is the recommended form. It replaces the `from_str`, `as_array`, `get`,
>  `unwrap_or(0)` boilerplate and turns a malformed reply into a real error rather than a
>  perfectly ordinary looking 0.
>
>  ```ignore
>  #[derive(serde::Deserialize)]
>  struct World { dim: i32, #[serde(rename = "plotSize")] plot_size: i32 }
>
>  let worlds: Vec<World> = service::call_json("plot:worlds", "{}")?;
>  ```

调用一个服务，把回答从 JSON 反序列化成 `T`。

推荐用这种形式。它省掉了 `from_str`、`as_array`、`get`、`unwrap_or(0)` 这一串样板代码，并把格式不对的回答变成真正的错误，不会变成一个看上去再正常不过的 0。

```rust
#[derive(serde::Deserialize)]
struct World { dim: i32, #[serde(rename = "plotSize")] plot_size: i32 }

let worlds: Vec<World> = service::call_json("plot:worlds", "{}")?;
```

## 0c17935b9e

>  As above, with the request side serialized through `serde` as well.

同上，请求那一侧也通过 `serde` 序列化。

## 128030fe95

>  Calls, returning `None` on `NotFound` and raising every other error as usual.
>
>  For an optional integration that uses a dependency when installed and degrades
>  otherwise. Such code used to be written as
>  `let Ok(x) = call(..) else { return default }`, which swallowed a service error too.

调用，遇到 `NotFound` 返回 `None`，其他错误照常抛出。

用于可选的集成：依赖装了就用，没装就降级。这类代码以前写成 `let Ok(x) = call(..) else { return default }`，服务的错误也一起被吞掉了。

## 7a01ca6ca0

>  Whether any mod provides this name.
>
>  An earlier generation substring-matched inside the JSON text of `service_list`, so a
>  name that is a prefix of another matched wrongly, with `plot` hitting `plot:worlds`.
>  This really parses it.

有没有模组提供这个名字。

早先的一代在 `service_list` 的 JSON 文本里做子串匹配，一个名字是另一个名字的前缀时就会误判，比如 `plot` 会命中 `plot:worlds`。这里是真正解析以后再判断。

## 39c4982926

>  The raw JSON of the service listing, unparsed.
>
>  For when [`list`] cannot parse it, or the host added a field this layer does not know.

服务列表的原始 JSON，不做解析。

用于 [`list`] 解析不了，或者宿主加了这一层不认识的字段的时候。

## 7e1f1e1423

>  Every currently registered service.

当前已注册的所有服务。

## 53f0d5ee02

>  Who is calling the service callback that is running right now; see `service_caller`
>  in `abi.h`.
>
>  This is the one thing a provider can trust about a request. The request body names
>  whoever it likes, and a provider keying an owner or an acting player on it has only
>  the sender's word; this asks the host, which knows whose `service::call` is on the
>  stack. Nested calls report the innermost one.
>
>  `None` outside a callback, or when the call came without a mod handle. A provider that wants
>  attribution must decide what to do when there is none: "attribute to nobody" and "refuse"
>  are both defensible while "attribute to the empty name" is not.

当前正在运行的服务回调是谁调用的；见 `abi.h` 中的 `service_caller`。

 这是提供方对一个请求唯一可以信任的东西。请求体想写谁就写谁，提供方若按它来认定所有者或
 代行的玩家，凭的只是发送方的一面之词；这个函数问的是宿主，宿主知道栈上是谁的
 `service::call`。嵌套调用时报告最内层的那个。

 不在回调中，或调用时没有带 mod 句柄，则为 `None`。需要归属的提供方必须决定没有归属时怎么办：
 “不归属给任何人”和“拒绝”都说得过去，“归属给空名字”则不行。

## 79c439244c

>  Registers a service.
>  ```ignore
>  let _reg = service::register("plot:worlds", |_name, _req| {
>      Ok(serde_json::to_string(&worlds()).unwrap_or_default())
>
>  })?;
>  ```
>
>  A few host-side rules, which cannot be changed here and are worth knowing:
>  * callbacks run synchronously on caller threads and may overlap; handlers need `Fn + Send + Sync` and interior mutability for state;
>  * a name already taken fails outright and does not displace the holder;
>  * a service stays reachable while its mod is disabled, since resolving it inside
>    another mod's `on_load` would otherwise fail; refusing while disabled is left to
>    the provider.

注册一个服务。

```rust
let _reg = service::register("plot:worlds", |_name, _req| {
    Ok(serde_json::to_string(&worlds()).unwrap_or_default())

})?;
```

几条宿主一侧的规则，这里改不了，值得知道：

- 回调在调用方线程上同步运行，且可能并发执行；处理器必须实现 `Fn + Send + Sync`，共享状态用内部可变性；
- 名字已被占用时直接失败，不会把占用者挤掉；
- 模组被禁用期间，服务仍然可以调用，否则在另一个模组的 `on_load` 里解析它就会失败；禁用期间要不要拒绝，由提供方自己决定。

## a4d58111cc

>  Registers a service whose request and reply are both JSON.
>
>  It removes the `to_string` and `from_str` boilerplate on both sides, and a failed
>  deserialization becomes a definite business error returned to the caller rather than
>  the provider writing its own `unwrap_or_default`.

注册一个请求和回答都是 JSON 的服务。

它省掉了两边的 `to_string` 和 `from_str` 样板代码；反序列化失败会变成一个明确的业务错误返回给调用方，不需要提供方自己写 `unwrap_or_default`。

## ace26401f9

>  A service registration handle. Dropping it deregisters.
>
>  [`Registration::forget`] keeps it alive until the mod unloads, and the host clears what
>  remains at unload.

服务注册的句柄。丢弃它就会注销。

[`Registration::forget`] 让它一直存活到模组卸载，卸载时宿主会清掉剩下的注册。

## 2100fc7f4a

>  Returns the host registration identifier.

返回宿主分配的注册标识符。

## b3f9408438

>  Returns the registered service name.

返回已注册的服务名。

## 73bfd13b8a

>  Keeps the service registered after this guard is dropped.
>
>  The host still owns its callback until mod unload.

销毁此守卫后保留服务注册。宿主管理回调，直至模组卸载。

## 8e6da50d45

>  Why a call failed.

调用失败的原因。

## 7071a214aa

>  The result of a call.

一次调用的结果。

## 43abb348b0

>  The registration record of one service.

一个服务的注册记录。

## ede51ecf97

>  The same-toolchain fast lane: a direct function-table call that bypasses JSON.
>
>  The division with [`crate::integrations::service`]: service is a cross-language `(name, JSON) -> JSON`
>  channel that always holds, while a lane passes raw data and vtable pointers and holds
>  only when both sides were built by the same toolchain. A fingerprint mismatch yields no
>  pointer and falls back to service.
>
>  The fingerprint has to be computed by the caller and `0` is invalid: this slot hands
>  the vtable over as is, a consumer interprets it through its own type layout, and
>  skipping the check is type confusion. A `0` would read as anyone may connect.
>  [`list`] shows which lanes exist and passes no pointer at all.
>
>  The discipline for each call after acquiring one is in [`Lane::with`].

同工具链模组之间的快速通道：直接调用函数表，不经过 JSON。

它与 [`crate::integrations::service`] 的分工是：service 提供跨语言的 `(name, JSON) -> JSON` 通道，兼容面广；lane 传递原始数据和 vtable 指针，仅保证同工具链构建的两端兼容。指纹不匹配时不会提供指针，调用方应退回 service。

调用方必须计算指纹，且 `0` 无效：该槽位会原样传递 vtable，使用方按自己的类型布局解释它；跳过检查会造成类型混淆。`0` 会被视为任何调用方都可连接。 [`list`] 只列出现有 lane，不传递任何指针。

获取 lane 后，每次调用的使用规则见 [`Lane::with`]。

## 054333ba6b

>  Acquires a typed lease for the lane declared by `C`.
>
>  Fails if it is unavailable, missing, refused, or has a different build fingerprint.

获取 `C` 所声明快速通道的类型化租约。通道不可用、缺失、拒绝访问或构建指纹不同时返回错误。

## ccccd8016e

>  Acquires a lane of contract `C` published under `name` rather than `C::NAME`.
>
>  One contract can be published many times under different names: every mod that supplies a
>  world generator publishes the same generator contract under its own name, and the consumer
>  learns the names at run time. The fingerprint check is the same as for [`acquire`].

获取以 `name` 而非 `C::NAME` 发布的契约 `C` 的通道。

 同一个契约可以用不同名字发布多次：每个提供世界生成器的 mod 都用自己的名字发布同一个
 生成器契约，消费方在运行时才知道这些名字。指纹检查与 [`acquire`] 相同。

## 5067fac84c

>  Catches a panic inside a lane callback.
>
>  The table functions of a publisher are all `extern "C"`, and a panic crossing an
>  `extern "C"` boundary is undefined behavior.
>  This belongs on the first line of every table function. What runs inside is this mod's
>  own business code, no less likely to panic than anywhere else, while the consequence
>  here is far worse: the caller is another mod and its frames are on the stack.
>
>  On a panic it returns `fallback` and logs. `fallback` must be the value this table
>  function uses for cannot-answer and not for no: treating a panic as a definite negative
>  answer lets a bug make a decision that belongs to business logic.

截住快速通道回调里的 panic。

发布方的表函数都是 `extern "C"`，panic 跨过 `extern "C"` 边界是未定义行为。每个表函数的第一行都应该是它。里面运行的是这个模组自己的业务代码，出 panic 的可能性和别处一样，但在这里后果要严重得多：调用方是另一个模组，它的栈帧就在栈上。

发生 panic 时，返回 `fallback` 并记录日志。`fallback` 必须是这个表函数表示「答不上来」的值，不能是表示「否」的值：把 panic 当成一个明确的否定回答，等于让一个 bug 替业务逻辑做了决定。

## 3bf77e0ba4

>  Publishes a lane.
>
>  # Safety
>
>  The caller must guarantee that:
>
>  * `data` and `vtable` stay valid until this lane is withdrawn. The host interprets not
>    one byte of them and copies nothing, and only compares for equality and marks
>    liveness;
>  * `vtable` really points at the C-layout table `C::Table` and its shape agrees with
>    `C::FINGERPRINT`;
>  * `retain` and `release` call back into no `lane_*` slot, which would self-deadlock.

发布一个快速通道。

**安全性**

调用方必须保证：

- `data` 和 `vtable` 在这个通道撤回之前一直有效。宿主一个字节都不解读，也不复制任何东西，只比较是否相等并标记存活；
- `vtable` 确实指向按 C 布局的表 `C::Table`，它的形状和 `C::FINGERPRINT` 一致；
- `retain` 和 `release` 不回头调用任何 `lane_*` 槽位，否则会自己锁死自己。

## 110ed54472

>  Publishes a lane of contract `C` under `name` rather than `C::NAME`; see [`acquire_named`].
>
>  # Safety
>
>  As for [`publish`].

以 `name` 而非 `C::NAME` 发布契约 `C` 的通道；见 [`acquire_named`]。

 # Safety

 与 [`publish`] 相同。

## 2d35ed5fb5

>  Every lane. It passes no pointer at all, so it suits looking at what exists first.

所有快速通道。它不交出任何指针，所以适合先看看有什么。

## 080615a22d

>  Collects a lane call going through [`LaneStrSink`] into a `Vec<String>`.
>
>  An entry that is not UTF-8 is skipped with a warning rather than voiding the whole
>  batch: the other side may be written in another language, and one bad entry should not
>  make the whole query unanswerable.

把一次经过 [`LaneStrSink`] 的快速通道调用收集成 `Vec<String>`。

不是 UTF-8 的条目会被跳过，并记一条警告，不会让整批作废：另一边可能是用别的语言写的，一条坏数据不应该让整个查询答不上来。

## 4dd727f870

>  The raw JSON of the lane listing, unparsed.
>
>  For when [`list`] cannot parse it, or the host added a field this layer does not know.

快速通道列表的原始 JSON，不做解析。

用于 [`list`] 解析不了，或者宿主加了这一层不认识的字段的时候。

## c78b85732b

>  An acquired lane. Dropping it returns the lease.
>
>  A lane is `Send + Sync`, so one lease can be shared with threads the host does not run
>  callbacks on, such as the chunk worker threads that call a generated dimension's terrain
>  source. [`Lane::with`] touches only the host's liveness flag and busy count, both atomic,
>  and the table itself; [`Drop`] calls `lane_release`, which the host serializes behind its
>  own lock and allows on any thread. What the table functions may do on another thread is
>  the contract's business: a contract shared across threads states that its functions are
>  thread-safe.

一个已获取的通道。释放它即归还租约。

 通道是 `Send + Sync`，所以一份租约可以与宿主不在其上执行回调的线程共享，例如调用生成维度
 地形源的区块工作线程。[`Lane::with`] 只碰宿主的存活标志和忙计数（都是原子量）以及表本身；
 [`Drop`] 调用 `lane_release`，宿主会在自己的锁后串行化它，并允许在任何线程上调用。
 表里的函数在其他线程上能做什么由契约决定：跨线程共享的契约要声明它的函数是线程安全的。

## 9f8e3c1085

>  Whether the provider is still there.
>
>  Read with `Acquire`: the writer uses a release store and a relaxed read establishes no
>  happens-before relationship with it.

提供方是否还在。

用 `Acquire` 读取：写入方用的是 release 存储，而 relaxed 读取和它之间不建立任何 happens-before 关系。

## b3e0e6fe8e

>  Returns the provider fingerprint verified when this lease was acquired.

返回获取此租约时已验证的提供方指纹。

## eca7c767ae

>  Runs a piece of code inside the provider. Returns `None` when the provider is gone.
>
>  `busy` goes up on the way in and down on the way out, and the host refuses to unload
>  the provider while it is up, so `FreeLibrary` cannot pull the stack frame out from
>  under you. It goes up **before** the liveness flag is read: the other order leaves a
>  window with the count at zero, where a retire passes its veto and unmaps the dylib
>  while this call is already on its way in.
>
>  The closure receives a [`LaneData`] rather than a raw `*mut c_void`, because the first
>  parameter of every function in a lane table is a `LaneData`, which is the other side's
>  self, and handing over a raw pointer would make the caller wrap it by hand at every
>  call site.

在提供方内部运行一段代码。提供方已经不在时返回 `None`。

进入时 `busy` 加一，离开时减一，它不为零时宿主拒绝卸载提供方，所以你的栈帧还在里面的时候，`FreeLibrary` 不会把代码卸掉。它要在读取存活标记**之前**加一：反过来的顺序会留下一个计数为零的窗口，退役流程在这个窗口里通过了否决、卸载了 dylib，而这次调用已经在进入的路上了。

闭包收到的是 [`LaneData`]，不是裸的 `*mut c_void`，因为通道表里每个函数的第一个参数都是 `LaneData`，也就是另一边的 self；交出裸指针的话，调用方在每个调用处都得自己包一层。

## f9239daac8

>  One publication. Dropping it withdraws the lane.

一次发布。丢弃它就会撤回通道。

## a860108d57

>  Returns the host lease identifier.

返回宿主的租约标识符。

## b1d13f3318

>  Leaves the lane published after this guard is dropped.
>
>  The host still withdraws it when the owning mod unloads.

销毁此守卫后保持通道发布。所属模组卸载时，宿主会撤回该通道。

## 8a93ef46fc

>  A span of UTF-8 text passed over a lane.
>
>  The producer decides how long the pointer stays valid, usually only for the duration of
>  one call (contract §3). A receiver keeping it has to copy it out.

通过快速通道传递的一段 UTF-8 文本。

指针有效多久由生产方决定，通常只在一次调用期间有效（契约 §3）。接收方要保留就得复制出来。

## 84810c8815

>  Borrows a `&str`. The lifetime of the result is not tracked by the type system, which
>  is the cost of crossing an ABI boundary, so it belongs only where it is constructed and
>  passed in immediately.

借用一个 `&str`。结果的生命周期不受类型系统跟踪，这是跨 ABI 边界的代价，所以它只该用在构造完立刻传进去的地方。

## d386b4776a

>  Reads it as a `&str`.
>
>  Content that is not valid UTF-8 returns `None` rather than going through
>  `from_utf8_unchecked`: the other side may be written in another language whose strings
>  do not necessarily pass this test.
>
>  # Safety
>  `ptr` and `len` must describe memory that is still valid now.

当作 `&str` 读取。

内容不是合法的 UTF-8 时返回 `None`，不走 `from_utf8_unchecked`：另一边可能是用别的语言写的，那种语言的字符串不一定通得过这项检查。

**安全性**

`ptr` 和 `len` 描述的内存此刻必须仍然有效。

## 275b5c3a3c

>  A contiguous span of same-typed elements passed over a lane.

通过快速通道传递的一段连续的同类型元素。

## 46aed9871b

>  Creates a borrowed view over `v`; keep `v` alive until the lane call returns.

为 `v` 创建借用视图。在通道调用返回前，须保持 `v` 存活。

## 88884ac88d

>  # Safety
>  `ptr` and `len` must describe memory that is still valid now and really holds `T`.

**安全性**

`ptr` 和 `len` 描述的内存此刻必须仍然有效，并且里面确实是 `T`。

## 5a47524c19

>  Why acquiring a lane failed.

获取快速通道失败的原因。

## 84ec09a3dd

>  One sentence on what to do about it. This goes in the log rather than the enum name
>  (contract §5.3).

一句话说明该怎么办。这句话写进日志，不写进枚举名（契约 §5.3）。

## d7f397d51b

>  One lane contract: the function-table shape both sides agreed on.
>
>  `FINGERPRINT` has to change whenever the shape of the table changes, including field
>  order, parameter types and calling convention. It matches automatically when both sides
>  reference the same contract definition, the same version of the same crate. Copying an
>  identical constant by hand is wrong, and is exactly what it guards against.

一份快速通道契约：两边约定好的函数表形状。

表的形状一变，`FINGERPRINT` 就必须跟着变，包括字段顺序、参数类型和调用约定。两边引用同一份契约定义，也就是同一个 crate 的同一个版本时，指纹自动对得上。手抄一个相同的常量是错的，而它防的正是这种做法。

## 5968520e83

>  The registration record of a published lane.

已发布通道的注册记录。

## 40838c7d3a

>  The opaque context pointer of a lane function.
>
>  It wraps rather than using `*mut c_void` directly so that a table signature in the
>  contract reads as this parameter being that side's self.

通道函数的不透明上下文指针。

它包了一层，没有直接用 `*mut c_void`，这样契约里的表签名读起来就是：这个参数是那一边的 self。

## d0459889ff

>  The callback shape where a producer sinks one entry and a receiver copies it out.

生产方每输出一项、接收方就复制出来的回调形状。

## 7f5b50fa44

>  Script events: what the scripts of behavior packs hear from the server.
>
>  A pack reads them in `system.afterEvents.scriptEventReceive`. There is no slot for the way
>  back: a script runs a command the mod registered ([`crate::plugin::command`]), and the mod
>  looks at the origin before it believes what the command says.

脚本事件：行为包的脚本从服务器听到的内容。

行为包在 `system.afterEvents.scriptEventReceive` 里读取。反方向没有对应的槽位：脚本执行模组注册的命令（[`crate::plugin::command`]），模组先核对命令的来源，再决定是否相信它的内容。

## c2e1143af7

>  Raises the script event `id`, such as `mypack:hello`, with the text `message`, as the
>  server. The scripts of every behavior pack hear it, with the source type `Server`.
>
>  The message arrives as it was given. `/scriptevent` raises the same event and is not a
>  substitute: it expands selectors in the message, and it is refused while cheats are off.
>
>  Returns how many of the engine's listeners for script events were given it. The script
>  engine is one such listener for all scripts together, so a number above 0 does not say that
>  any script subscribed. A mod that has to know has its pack answer.
>
>  # Errors
>  Before the level is up, and for an `id` without a namespace. Server thread only.

以服务器的身份触发脚本事件 `id`（例如 `mypack:hello`），附带文字 `message`。所有行为包的脚本都能听到，来源类型是 `Server`。

文字原样送达。`/scriptevent` 触发的是同一个事件，但不能代替这里：它会展开文字里的选择器，而且没有开启作弊时会被拒绝。

返回引擎里有多少个脚本事件监听者收到了它。脚本引擎整个只算一个监听者，所有脚本共用，所以大于 0 不代表有脚本订阅了。需要确认的 mod，让自己的行为包回一句。

# 错误
服务端存档还没起来，或者 `id` 没有命名空间。只能在服务器线程调用。

## 137957f3e7

>  The key-value store: a mod's own persistent storage.
>
>  # This family is thread safe
>
>  The ABI marks `kvdb_*` as internally locked, one of the exceptions of contract §4, so any thread
>  may call it. Almost every other domain works on the server thread alone, and this is one of the
>  few usable straight from a `std::thread::spawn`.
>
>  # Paths are confined to the mod's own data directory
>
>  The host refuses `..` and an absolute path. The host owns the handle, force-closes it when the
>  mod unloads and warns, so forgetting to close loses no data while leaving a trace in the log.

键值存储：模组自己的持久化存储。

**这一组接口是线程安全的**

ABI 把 `kvdb_*` 标为内部加锁，是契约 §4 的例外之一，所以任何线程都可以调用。几乎所有其他领域都只能在服务器线程上工作，这是少数几个可以直接在 `std::thread::spawn` 里用的。

**路径限定在模组自己的数据目录里**

宿主拒绝 `..` 和绝对路径。句柄归宿主所有，模组卸载时宿主会强制关闭它并发出警告，所以忘了关闭不会丢数据，但会在日志里留下记录。

## 3b37237cfe

>  One open key-value store. Dropping it closes it.

一个已打开的键值存储。丢弃它就会关闭。

## 539cf36d84

>  Opens it, creating it when it does not exist.

打开它，不存在时创建。

## 17ccce09d9

>  Opens an existing one only. A store that does not exist is an `Err` and no empty one is
>  quietly created: reading a store that should hold data and creating a new one are two
>  different things.

只打开已存在的存储。存储不存在时返回 `Err`，不会悄悄建一个空的：读取一个本该有数据的存储，和新建一个存储，是两件不同的事。

## e034c071d6

>  Opens or creates a store in this mod's data directory for the active world.
>  Call on the server thread and drop the handle when that world stops.

在当前世界分配给此模组的数据目录中打开或创建数据库。请在服务端线程调用，并在世界停止时释放句柄。

## 501e6a79d5

>  Returns the relative path used to open this store.

返回打开此存储时使用的相对路径。

## b0b344d3f5

>  Reads one key: `Ok(None)` for a key that does not exist, `Err` for a host without
>  `kvdb_get`. A database the host closed on its own, at an unload, also reads as
>  `Ok(None)`: the slot answers both with the same false, and the ABI cannot tell them
>  apart.
>
>  Both gates apply even after `open` has succeeded: `kvdb_get` sits after `kvdb_open` in
>  the table at a larger offset, and the first being covered does not imply the second is.

读取一个键：键不存在时返回 `Ok(None)`，宿主没有 `kvdb_get` 时返回 `Err`。宿主自己关掉的数据库（卸载时）读起来也是 `Ok(None)`：槽位对这两种情况回答同一个 false，ABI 分不清它们。

即使 `open` 已经成功，两道关卡也照样要检查：`kvdb_get` 在表里排在 `kvdb_open` 之后，偏移更大，前者够得着并不代表后者也够得着。

## 64056d2b94

>  Reads one key, with `None` for every case [`KvDb::try_get`] keeps apart.

读取一个键，[`KvDb::try_get`] 区分开的所有情况在这里都是 `None`。

## 5af2109f5a

>  Writes `value` under `key`, replacing any previous value.
>
>  Returns an error if the host cannot write to this store.

将 `value` 写入 `key`，覆盖旧值。宿主无法写入时返回错误。

## 696844bea9

>  Deletes one key. A key that never existed also counts as a success.

删除一个键。从来不存在的键也算成功。

## 2fb84e30fe

>  Returns whether `key` exists.
>
>  A host without the corresponding ABI slot is reported as `false`.

判断存储中是否存在 `key`。宿主缺少相应 ABI 槽位时返回 `false`。

## 1943389cbf

>  Returns whether the store contains no keys.
>
>  A host without the corresponding ABI slot is reported as empty.

判断存储是否为空。宿主缺少相应 ABI 槽位时按空存储处理。

## edcfcde881

>  Every key-value pair. The whole store is read into memory, so a large one needs care.

所有的键值对。整个存储都会读进内存，所以大的存储要当心。

## dc8fe282ba

>  Economy operations for LLMoney-compatible backends. Requires the `llmoney` Cargo feature;
>  enabling it does not install or activate a backend on the server.
>
>  # Optional economy backend
>
>  When the backend is absent or disabled, [`balance`], [`set`], [`add`], [`reduce`] and
>  [`transfer`] return an error. [`try_history`] and [`try_ranking`] return empty lists.
>  [`try_clear_history`] completes without changing any records. Registered listeners stay
>  idle until a backend is available.
>
>  # Amounts are never negative and a transfer is taxed
>
>  The backend refuses a negative amount itself. [`transfer`] takes a cut according to the
>  `pay_tax` the backend is configured with, so the recipient receives `val - val * pay_tax` and
>  not `val`. Moving the full amount means separate [`add`] and [`reduce`] calls. The argument of
>  [`set`] is the target balance and not a delta.

适用于兼容 LLMoney 的后端。需要启用 Cargo feature `llmoney`；启用它不会在服务器上安装或启动经济后端。

**可选经济后端**

未安装或已禁用后端时，[`balance`]、[`set`]、[`add`]、[`reduce`] 和 [`transfer`] 返回错误。[`try_history`] 和 [`try_ranking`] 返回空列表。[`try_clear_history`] 正常返回，记录保持原样。已经注册的监听器会在后端可用时开始接收事件。

**金额从不为负，转账要扣税**

后端自己会拒绝负的金额。[`transfer`] 按后端配置的 `pay_tax` 抽成，收款方收到的是 `val - val * pay_tax`，不是 `val`。要转出全额，就分别调用 [`add`] 和 [`reduce`]。[`set`] 的参数是目标余额，不是差额。

## 0392d66677

>  The balance.
>
>  It returns `Err` and not -1: a real balance is never negative, so a negative value can
>  only mean the question cannot be answered, because the xuid is empty, the database
>  failed, or the backend is absent.
>
>  Note this read is not free of side effects: the backend opens an account at the
>  configured default for an xuid it has not seen.

余额。

它返回 `Err`，不返回 -1：真实的余额从不为负，所以负值只能说明这个问题答不上来，原因是 xuid 为空、数据库出错，或者后端不在。

注意这次读取有副作用：对一个没见过的 xuid，后端会按配置的默认值开一个账户。

## cd6f86b4e3

>  Sets it to a target balance.

设为一个目标余额。

## 114b011ede

>  Adds a non-negative amount to the account balance.

向账户余额增加一个非负金额。

## 820ab89768

>  Deducts a non-negative amount from the account balance.

从账户余额中扣除一个非负金额。

## 09fa4c2fd9

>  Transfers. A `from == to` is refused by the backend, and the amount the recipient
>  receives is already taxed; see the module documentation.

转账。`from == to` 会被后端拒绝，收款方收到的金额已经扣过税；见模块文档。

## 32fe1a0b4b

>  The transactions of the last `seconds` seconds, one per line, and `Err` for a host
>  without the history slot, which an empty list would hide.

最近 `seconds` 秒内的交易，每行一笔；宿主没有 history 槽位时返回 `Err`，空列表会把这一点掩盖掉。

## 1156057617

> use try_history: this answers an empty list when the host has no history slot

请用 `try_history`：宿主没有 history 槽位时，这个函数回答的是空列表

## 751334f799

>  The transactions of the last `seconds` seconds, and an empty list when the host cannot
>  read them.

最近 `seconds` 秒内的交易；宿主读不出来时返回空列表。

## ca768ce5ed

>  Clears transactions older than `seconds` seconds, and `Err` for a host that cannot.

清除早于 `seconds` 秒的交易；宿主做不到时返回 `Err`。

## e138792db6

> use try_clear_history: this does nothing, silently, on a host that cannot clear

请用 `try_clear_history`：在不能清除的宿主上，这个函数什么都不做，也不提示

## 3678ab71da

>  Clears transactions older than `seconds` seconds, doing nothing on a host that cannot.

清除早于 `seconds` 秒的交易；宿主做不到时什么都不做。

## d0f6d82821

>  The top `top_n` of the rich list, one per line, and `Err` for a host without the
>  ranking slot.

富豪榜的前 `top_n` 名，每行一个；宿主没有 ranking 槽位时返回 `Err`。

## 4a22cd74fc

> use try_ranking: this answers an empty list when the host has no ranking slot

请用 `try_ranking`：宿主没有 ranking 槽位时，这个函数回答的是空列表

## eaf07ec354

>  The top `top_n` of the rich list, and an empty list when the host cannot read it.

富豪榜的前 `top_n` 名；宿主读不出来时返回空列表。

## 6f60955f39

>  Registers a callback that runs before the event, where returning `false` vetoes the
>  transaction.
>
>  Several mods may each register their own without overwriting one another, and
>  registering the same function pointer twice is idempotent.
>  The host accounts per module and removes them when the mod unloads.
>
>  # The callback is global and not one per call
>
>  The ABI takes a raw function pointer here with no `user` parameter, so it cannot hold a
>  closure that captured its environment. This layer therefore takes an `fn` and not an
>  `impl FnMut`, which would need the state hidden in a global that is still touched after
>  the mod unloads. Carrying state means a `static` inside the mod itself, cleared in
>  `on_unload`.

注册一个在事件之前运行的回调，返回 `false` 会否决这笔交易。

多个模组可以各注册自己的，互不覆盖；同一个函数指针注册两次只算一次。宿主按模块记账，模组卸载时移除它们。

**回调是全局的，不是每次调用一个**

ABI 在这里接收一个裸函数指针，没有 `user` 参数，所以它装不下一个捕获了环境的闭包。因此这一层接收 `fn`，不接收 `impl FnMut`：后者需要把状态藏在一个全局变量里，而模组卸载以后还会有人碰它。要带状态，就在模组自己里面用一个 `static`，并在 `on_unload` 里清空。

## 3e8a42d512

>  Registers a callback that runs after the event. The return value is ignored.

注册一个在事件之后运行的回调。返回值被忽略。

## 729042b005

>  Registers a before-callback that can capture its environment. Returning `false` vetoes
>  the transaction.
>
>  There is one per mod: calling again replaces the previous one rather than running both.
>  Running several means dispatching inside the closure yourself. This is not laziness:
>  the ABI has no `user` parameter, so which closure can only be answered by a global on
>  this side, and one global holds one.

注册一个可以捕获环境的事件前回调。返回 `false` 会否决这笔交易。

每个模组只有一个：再次调用会替换之前的那个，两个不会都运行。要运行好几个，就在闭包里自己分派。这样做有原因：ABI 没有 `user` 参数，所以「是哪个闭包」只能由这一侧的一个全局变量回答，而一个全局变量只装得下一个。

## 8361e5d4d3

>  As above, the after version. The return value is ignored, so the closure returns
>  nothing.

同上，事件后的版本。返回值被忽略，所以闭包不返回任何东西。

## c1d44da065

>  Assembles the four arguments the ABI passes into a [`MoneyEvent`].
>
>  For anyone writing their own `extern "C"` callback: call it on the first line of the
>  body and the rest is safe Rust.
>
>  # Safety
>  The four arguments must be the set the host passed during the callback, and `from` and
>  `to` are valid only for its duration.

把 ABI 传来的四个参数组装成一个 [`MoneyEvent`]。

给自己写 `extern "C"` 回调的人用：在函数体第一行调用它，剩下的就都是安全的 Rust。

**安全性**

这四个参数必须是宿主在回调期间传来的那一组，`from` 和 `to` 只在回调期间有效。

## a655afff7b

>  Catches a panic inside an economy callback.
>
>  A panic crossing `extern "C"` is undefined behavior, and an economy callback is called
>  directly by the host.
>  This wraps it, treating a panic as no veto and logging: a veto is the stronger action
>  and should not be triggered by a bug.

截住经济回调里的 panic。

panic 跨过 `extern "C"` 是未定义行为，而经济回调是由宿主直接调用的。它把回调包起来，发生 panic 时视为不否决，并记录日志：否决是更强的动作，不应该由一个 bug 触发。

## d1b7b1aa70

>  What an economy event does. `Unknown` carries a value this SDK does not list, which a
>  newer economy backend may send; a veto callback deciding on an unknown kind should
>  refuse rather than guess.

一次经济事件做了什么。`Unknown` 带着一个这个 SDK 没有列出的值，更新的经济后端可能会发出这样的值；否决回调遇到不认识的种类，应当拒绝，不要去猜。

## 9951801ad3

>  Maps the ABI value, keeping one outside the list as `Unknown`.

映射 ABI 的值，列表之外的值保留为 `Unknown`。

## 4ec0474faf

>  One economy event.

一次经济事件。

## d7d2f8bb60

>  The kind, with a value this SDK does not list kept as [`MoneyEventKind::Unknown`].

事件的种类；这个 SDK 没有列出的值保留为 [`MoneyEventKind::Unknown`]。

## 35127c9b75

>  Persistent server drawings. The server uses the installed BSCI backend to deliver shapes as chunks become visible.

持久显示的服务端图形。服务器通过已安装的 BSCI 后端，在区块对玩家可见时发送图元。

## afc3576b8b

>  Owns a group of shapes on the server thread. Dropping the handle removes them together.

在服务器线程持有一组图元。释放句柄会移除整组图元。

## d781c17fb6

>  Creates all shapes together. Fails if the backend is absent or cannot create any requested primitive.

创建整组图元。后端不存在或任一图元无法创建时返回错误。

## 04f3a50c09

>  Removes the group now. A backend failure keeps the handle available for another attempt.

立即移除整组图元。后端报告失败时保留句柄，可稍后重试。

## 52350056b5

>  A position measured in blocks.

以方块为单位的位置。

## 5e2af69b4e

>  Red, green, blue and alpha in the range 0 through 255.

红、绿、蓝和不透明度四个通道，取值均为 0 至 255。

## 601a4d73a9

>  Geometry sent in one dimension. Omitted style values select the backend defaults.

在同一维度发送的图元。省略样式参数时采用后端默认值。

## 7041cc49f3

>  Events registered by iListenAttentively (ILA). Requires the `ila` Cargo feature (`lia` is
>  an alias). Pier's own event names and listeners do not require this feature or ILA.

iListenAttentively（ILA）注册的事件。需要启用 Cargo feature `ila`（别名 `lia`）。Pier 自己的事件名和监听器不依赖此 feature，也不要求安装 ILA。

## 9f537e4d19

>  Takes a snapshot of the event registry. Call after server startup, and again after a mod
>  reload. Without ILA, the snapshot contains no ILA events. A host without registry enumeration
>  returns an error instead.

读取事件注册表快照。应在服务器完成启动后调用，重载模组后重新读取。没有 ILA 时快照不含 ILA 事件；宿主不支持枚举注册表则返回错误。

## e1e3d0307a

>  A snapshot of ILA event IDs, including those that share a name with a Pier provider.

ILA 事件 ID 的快照，也包含与 Pier 事件提供方重名的 ID。

## 17875b3f99

>  Full ILA IDs in sorted order, with duplicate emitter registrations removed.

按顺序列出完整的 ILA ID，同一个 ID 由多个事件源注册时只列一次。

## e6160df090

>  Subscribes to a full `ila::` ID. An absent ID returns `Ok(None)` without asking the host
>  to subscribe or logging a missing optional dependency. Keep the listener to stay subscribed.
>  A matching bare ID is refused: Pier resolves providers first and could deliver a different
>  payload. Registry enumeration does not identify which bare IDs belong to providers.

按完整的 `ila::` ID 订阅。快照里没有这个 ID 时直接返回 `Ok(None)`，不请求宿主订阅，也不记录可选依赖缺失的告警。保留返回的监听器才能持续接收事件。若有同名的裸 ID 则拒绝订阅：Pier 会先匹配事件提供方，可能发送不同的载荷；注册表也没有标明哪些裸 ID 属于事件提供方。

## a5104b3397

>  NBT values: the carrier of all structured data across the boundary.
>
>  No struct is passed on the Pier ABI. Event payloads, forms, items, block states, actor
>  snapshots, command arguments, service requests and replies are all SNBT strings, which
>  makes reading a field out of some SNBT the most frequent operation in mod code.
>
>  Two families of accessors, with different meanings:
>
>  * `opt_*` returns an `Option`: give it to me if it is there and I will handle the rest.
>  * `get_*` returns a `Result`, where a missing key and a type mismatch are two different
>    errors and the message carries the key name and the actual type. A protection
>    decision, for permissions, plots or economy, uses this family and fails closed on an
>    `Err`. [`crate::plugin::event`] gives the consequence of collapsing them into one answer.

NBT 值是跨越边界传递结构化数据的载体。

Pier ABI 不传递结构体。事件负载、表单、物品、方块状态、实体快照、命令参数、服务请求和响应都使用 SNBT 字符串，因此从 SNBT 中读取字段是模组代码最常见的操作之一。

访问器分为两类，含义不同：

* `opt_*` 返回 `Option`：有值时交给调用方自行处理其余情况。
* `get_*` 返回 `Result`：缺少键与类型不匹配是不同错误，错误信息包含键名和实际类型。权限、地块保护或经济判断等保护决策应使用这一类，并在 `Err` 时拒绝操作。 [`crate::plugin::event`] 说明了把两种情况合并处理会造成什么后果。

## 653f0bc31f

>  Converts SNBT text into binary.

把 SNBT 文本转成二进制。

## 122aa2a5cd

>  Converts binary into SNBT text.

把二进制转成 SNBT 文本。

## 370db06c71

>  One NBT value. The variants correspond one to one with the Bedrock tag types.
>
>  The variant set matches the earlier generation, so existing code compiles unchanged.

一个 NBT 值。各个变体和基岩版的标签类型一一对应。

变体的集合和早先的一代相同，所以现有的代码不用改就能编译。

## cf631a1f66

>  An empty compound tag.

一个空的复合标签。

## 514db21245

>  Builds a compound tag straight from key-value pairs.
>
>  ```ignore
>  let v = NbtValue::obj([
>      ("x", 10.into()),
>      ("name", "stone".into()),
>  ]);
>  ```

直接用键值对构造一个复合标签。

```rust
let v = NbtValue::obj([
    ("x", 10.into()),
    ("name", "stone".into()),
]);
```

## 6debcd186c

>  Builds a list from a sequence of values.

用一串值构造一个列表。

## 24cb48ad02

>  A double list shaped `[x, y, z]`, which is how a coordinate appears in a payload.

形如 `[x, y, z]` 的 double 列表，载荷里的坐标就是这个形状。

## ba9cf048aa

>  Parses a piece of SNBT.

解析一段 SNBT。

## 9d2445b8c9

>  Serializes to SNBT. A float always carries a `d` or `f` suffix, a byte a `b` and a long
>  an `L`. Without the suffix the other side reads `100.0` as an Int, which is the source
>  of a double being written and then failing to read back.

序列化成 SNBT。浮点数总是带 `d` 或 `f` 后缀，byte 带 `b`，long 带 `L`。没有后缀的话，另一边会把 `100.0` 读成 Int，写进去一个 double、读回来却失败，根源就在这里。

## a3e98380d2

>  The type name of this value, used only in error messages.

这个值的类型名，只用在错误消息里。

## 0abd22996f

>  Any integer type into an i64. A float does not convert, since `3.7` quietly becoming
>  `3` breeds bugs.

把任意整数类型转成 i64。浮点数不转换，因为 `3.7` 悄悄变成 `3` 会带来 bug。

## 0c383b9ce9

>  As above, narrowed to an i32. Out of range returns `None` rather than truncating.

同上，收窄成 i32。超出范围时返回 `None`，不截断。

## a1e7e51144

>  Any numeric type into an f64, integers included.

把任意数值类型转成 f64，包括整数。

## 3ffde63c31

>  A boolean. In SNBT a boolean is `1b` or `0b`, so any integer type is accepted and
>  non-zero is true.

布尔值。SNBT 里的布尔值是 `1b` 或 `0b`，所以接受任意整数类型，非零即为真。

## 432c02547d

>  Returns this value as a string, or `None` when it has another tag type.

将字符串标签作为字符串返回，其他类型返回 `None`。

## 97ca585178

>  Returns this value as a borrowed list, or `None` when it is not a list.

返回对列表的借用，其他类型返回 `None`。

## dd5fef062c

>  Returns this value as a borrowed compound, or `None` when it is not a compound.

返回对复合标签的借用，其他类型返回 `None`。

## 6540f35a03

>  Returns this value as a mutable compound, or `None` when it is not a compound.

返回对复合标签的可变借用，其他类型返回 `None`。

## 1e2343dd6d

>  An `[x, y, z]` list into a triple. This is the shape the host uses for coordinates, as
>  in `pos` and `block` of `edit_trace_ray` and `min` and `max` of `actor_get_aabb`.

把 `[x, y, z]` 列表转成三元组。宿主表示坐标就用这个形状，比如 `edit_trace_ray` 的 `pos` 和 `block`，`actor_get_aabb` 的 `min` 和 `max`。

## 0ccd36881b

>  As above but as integers, for a block coordinate.

同上，但用整数，用于方块坐标。

## ec8ec02c34

>  Returns whether this value is a compound tag.

判断此值是否为复合标签。

## 6ae82c70d8

>  Returns whether this value is a list tag.

判断此值是否为列表标签。

## 255691a03b

>  Reads a direct child key.

读取一个直接的子键。

## 861bde55b2

>  Returns a mutable reference to a direct child key, if this is a compound containing it.

若此值为复合标签且包含指定的直接子键，则返回该子项的可变引用。

## 8a3bf64089

>  Reads item i of a list.

读取列表的第 i 项。

## fb2babbab4

>  Writes a key. It returns false when this is not a compound tag and never quietly turns
>  it into one.

写入一个键。这个值不是复合标签时返回 false，永远不会悄悄把它变成复合标签。

## 20fc981fa7

>  Removes and returns a direct child key. Returns `None` when the key is absent or this is not a compound.

移除指定的直接子键并返回其值。键缺失或当前值不是复合标签时返回 `None`。

## 26985cf37c

>  Returns whether this compound contains the given direct child key.

判断复合标签是否包含指定的直接子键。

## 5e5a40103c

>  A dotted path with array indices, such as `"a.b[2].c"`.
>
>  An earlier generation supported plain dots only, so reading the y of the min of an aabb
>  took three lines.

用点分隔、带数组下标的路径，例如 `"a.b[2].c"`。

早先的一代只支持纯粹的点，读一个碰撞箱 min 的 y 要写三行。

## f1b7c99655

>  Reads by path. A missing value is a `Missing` carrying the full path name.

按路径读取。缺少值时得到 `Missing`，里面带着完整的路径名。

## b02bb810c7

>  Reads an integer. A missing key is a `Missing` and a mismatched type a `WrongType`. It
>  never gives back a 0.

读取一个整数。缺少键得到 `Missing`，类型不符得到 `WrongType`。它从不拿 0 来充数。

## 8c37d5bc27

>  Reads an integer at `path` and checks that it fits in `i32`.

读取 `path` 处的整数，并检查值是否在 `i32` 范围内。

## 43533aba76

>  Reads a numeric tag at `path` as `f64`.

将 `path` 处的数值标签读为 `f64`。

## 15b181f094

>  Reads an integer-style NBT boolean at `path`; zero is `false` and any nonzero value is `true`.

将 `path` 处的 NBT 整数读为布尔值。零为 `false`，非零为 `true`。

## 3d6d785014

>  Reads a string tag at `path`.

读取 `path` 处的字符串标签。

## dfea287bff

>  Reads a list tag at `path`.

读取 `path` 处的列表标签。

## b47e322446

>  Reads a three-number list at `path` as an `(x, y, z)` coordinate.

将 `path` 处包含三个数字的列表读为 `(x, y, z)` 坐标。

## 0c6f950e19

>  Reads a three-integer list at `path` as a block coordinate.

将 `path` 处包含三个整数的列表读为方块坐标。

## cd40f950de

>  Reads an integer tag at `path`, returning `None` if it is missing, not an integer, or not indexable.

读取 `path` 处的整数标签。标签缺失、类型不是整数或路径无法索引时返回 `None`。

## 38a72f8e42

>  Reads an integer tag at `path` as `i32`; returns `None` if absent, incompatible, or out of range.

将 `path` 处的整数标签读为 `i32`。缺失、类型不符或溢出时返回 `None`。

## 148562323f

>  Reads a numeric tag at `path` as `f64`, or returns `None` if it cannot be read.

将 `path` 处的数值标签读为 `f64`，无法读取时返回 `None`。

## 525424e831

>  Reads an integer-style boolean at `path`, or returns `None` if it cannot be read.

将 `path` 处的整数读为布尔值，无法读取时返回 `None`。

## 6b27fef231

>  Reads a string tag at `path`, or returns `None` if it cannot be read.

读取 `path` 处的字符串，无法读取时返回 `None`。

## 03188a08eb

>  Tries several paths in order and returns the first string that exists.
>
>  The reason for this method is concrete: the same concept has different key names across
>  events, `player`, `_player.name` or `name`, and business code was already writing this
>  loop.

按顺序尝试几条路径，返回第一个存在的字符串。

有这个方法的原因很具体：同一个概念在不同事件里的键名不一样，`player`、`_player.name` 或 `name`，业务代码已经在写这个循环了。

## 4008f09c65

>  Converts into a `serde_json::Value`. The type suffix information is lost, since JSON
>  does not distinguish byte from long, so this route suits saving, logging and sending to
>  the web, and not converting back to feed the host.

转成 `serde_json::Value`。类型后缀的信息会丢失，因为 JSON 不区分 byte 和 long，所以这条路适合保存、记日志和发给网页，不适合再转回来交给宿主。

## 24c7742db5

>  Converts from a `serde_json::Value`. An integer becomes a `Long` and a float a
>  `Double`, which is the lossless choice. A narrower type has to be constructed by hand.

从 `serde_json::Value` 转换。整数变成 `Long`，浮点数变成 `Double`，这是不丢信息的选择。更窄的类型要手工构造。

## e9b3dfff55

>  Encodes this tree into binary NBT.

把这棵树编码成二进制 NBT。

## 990af67038

>  Decodes a tree from binary NBT.

从二进制 NBT 解码出一棵树。

## e05e111d8a

>  The two encodings of binary NBT.

二进制 NBT 的两种编码。

## f3b488414b

>  Returns the encoding value expected by the host ABI.

返回宿主 ABI 使用的编码值。

## 4b4588791e

>  One step from a compound or a list to its child. An empty path selects the root tag.

从复合标签或列表选择子标签的一步。空路径选取根标签。

## 96db161ad8

>  Why a read failed. A missing key and a type mismatch are two different things and must
>  not both collapse into `None`.

读取失败的原因。缺少键和类型不符是两回事，不能都合成 `None`。

## ebc905bc31

>  The result of a read.

一次读取的结果。

## 11b7d94e60

>  A parse failure. `at` is the byte offset of the fault.

解析失败。`at` 是出错处的字节偏移。

## 6b4c29352f

>  Builds an [`NbtValue`](crate::NbtValue) from compounds, lists and Rust expressions.
>  Wrap computed keys in parentheses. Leaves use `Into<NbtValue>`. Rust `bool`, `i32` and
>  `i64` yield byte, int and long tags. `[B; ...]`, `[I; ...]` and `[L; ...]` construct
>  packed arrays. Use the same tag type for all elements of a Bedrock list.
>  Available with default features.
>  ```
>  use levilamina::{nbt, NbtValue};
>  let floor = 7;
>  let tag = nbt!({"rules": {"surface": true, "y": floor + 1}, "offset": [0, -1, 2]});
>  assert_eq!(tag.path("rules.surface"), Some(&NbtValue::Byte(1)));
>  assert_eq!(tag.get_i32("rules.y"), Ok(8));
>  ```

用复合标签、列表和 Rust 表达式构造 `NbtValue`。动态键写在圆括号里。叶子值通过 `Into<NbtValue>` 转换，`bool`、`i32` 和 `i64` 分别生成 Byte、Int 和 Long 标签。`[B; ...]`、`[I; ...]`、`[L; ...]` 生成对应的数组标签。基岩版列表中的元素须使用同一种标签类型。默认 features 即可使用。

```
use levilamina::{nbt, NbtValue};
let floor = 7;
let tag = nbt!({"rules": {"surface": true, "y": floor + 1}, "offset": [0, -1, 2]});
assert_eq!(tag.path("rules.surface"), Some(&NbtValue::Byte(1)));
assert_eq!(tag.get_i32("rules.y"), Ok(8));
```

## 70dd80fce6

>  Simulated players: a real `ServerPlayer` the server builds.
>
>  Once built, every by-name player API applies to it: teleporting, health, inventory and
>  kicking. Only the family of make-it-do-something actions unique to it lives here.
>
>  # Actions go through one multiplexed slot
>
>  `sim_do` takes a verb plus argument SNBT, and the verb table grows on the host side
>  without taking a new table slot. The cost is that a misspelled verb is reported only at
>  runtime, so each verb is wrapped here as a named method.
>
>  # A real player is never driven
>
>  The host gates on `isSimulatedPlayer()` and a call against a real player fails outright.

模拟玩家：由服务器构造的一个真正的 `ServerPlayer`。

构造好以后，所有按名字操作玩家的接口都适用于它：传送、生命值、物品栏、踢出。只有它特有的「让它做点什么」这一族动作放在这里。

**动作经过一个复用的槽位**

`sim_do` 接收一个动作名加上参数 SNBT，动作表在宿主那边扩展，不占新的表槽位。代价是动作名拼错只能在运行时发现，所以这里把每个动作包成了一个具名方法。

**永远不会操纵真实玩家**

宿主以 `isSimulatedPlayer()` 把关，对真实玩家的调用会直接失败。

## 37504d9de3

>  Builds a simulated player. It fails when the name is taken by a real player.

构造一个模拟玩家。名字被一个真实玩家占用时失败。

## 7bdc2aeec3

>  The simulated players currently alive, and `Err` for a host without the slot, which an
>  empty list would hide.
>
>  A simulated player survives a restart with the save while an in-memory handle does not,
>  so this is how they are found again after a restart.

当前活着的模拟玩家；宿主没有这个槽位时返回 `Err`，空列表会把这一点掩盖掉。

模拟玩家会随存档在重启后保留，内存里的句柄不会，所以重启后靠这个找回它们。

## 26126a90e6

> use try_list: this answers an empty list when the host has no sim_list slot

请用 `try_list`：宿主没有 `sim_list` 槽位时，这个函数回答的是空列表

## 71f08172cd

>  The simulated players currently alive, and an empty list when the host cannot list them.

当前活着的模拟玩家；宿主列不出来时返回空列表。

## aa3706d2cc

>  One simulated player.

一个模拟玩家。

## 4cb5b910bf

>  Attaches by name to a simulated player that already exists. It does not check whether
>  it really exists; [`SimPlayer::try_is_simulated`] does that.

按名字接上一个已经存在的模拟玩家。它不检查是否真的存在；要检查请用 [`SimPlayer::try_is_simulated`]。

## 0b23632e46

>  Returns the name used to identify this simulated player.

返回用于标识此模拟玩家的名称。

## 0db14386f1

>  Uses it as an ordinary player, giving the full player API.

把它当作普通玩家使用，获得完整的玩家接口。

## c1ff8669b5

>  Whether this name currently points at a live simulated player, and `Err` when the
>  host cannot tell.

这个名字当前是否指向一个活着的模拟玩家；宿主分辨不出来时返回 `Err`。

## 7dabdad4ae

> use try_is_simulated: this answers false when the host cannot tell

请用 `try_is_simulated`：宿主分辨不出来时，这个函数回答 false

## 6290b8a899

>  Whether this name currently points at a live simulated player, and `false` when the
>  host cannot tell.

这个名字当前是否指向一个活着的模拟玩家；宿主分辨不出来时返回 `false`。

## 369ba3ff23

>  Runs one verb. The argument is SNBT, and `"{}"` is passed when there is none.
>
>  The verb table is on the host side and the named methods here are a facade over it. A
>  host can reject an unknown verb, invalid arguments, or an action the player cannot
>  perform in its current state.

执行一个动作，参数使用 SNBT。没有参数时传入 `"{}"`。动作表由宿主维护，具名方法封装了这些动作。动作未知、参数无效或玩家当前状态下无法执行时，宿主可以拒绝请求。

## 5e3c33dc12

>  Despawns the simulated player and consumes this handle.

移除模拟玩家并消耗此句柄。

## 85cdcac8f7

>  Stops the simulated player's current action.

停止模拟玩家的当前动作。

## 2699b9b652

>  Attempts a jump. The engine can refuse while the player is airborne.

尝试跳跃。玩家在空中时引擎可以拒绝。

## fda4ae0337

>  Makes the simulated player attack its current target.

让模拟玩家攻击其当前目标。

## e49f9fe331

>  Makes the simulated player interact with its current target.

让模拟玩家与其当前目标交互。

## 7d9d33d0aa

>  Makes the simulated player use the selected item.

让模拟玩家使用选中的物品。

## 65aed57db5

>  Uses the selected hotbar item on a block. Faces are down, up, north, south, west and
>  east, numbered 0 through 5. Returns an error when the host refuses the action.

对方块使用当前选中的快捷栏物品。方块面从 0 到 5 依次为下、上、北、南、西、东。宿主拒绝操作时返回错误。

## 05a213ba08

>  Makes the simulated player drop the selected item.

让模拟玩家丢弃选中的物品。

## 2c699b762d

>  Respawns the simulated player after death.

在模拟玩家死亡后使其重生。

## 3315ca3666

>  Stops the simulated player from destroying its current block.

让模拟玩家停止破坏当前方块。

## 39a839fd8b

>  Walks straight there. `face_target` decides whether it faces the target while walking.

径直走过去。`face_target` 决定走的时候是否面向目标。

## 476e1d1d13

>  Paths there. Unlike [`SimPlayer::move_to`] it goes around obstacles.

寻路过去。和 [`SimPlayer::move_to`] 不同，它会绕开障碍物。

## 5e58283ac5

>  Turns the simulated player to look at the given world coordinate.

让模拟玩家转向指定的世界坐标。

## 56a6e0bbb4

>  Mines one block. `face` is the face, defaulting to 1, meaning up.

挖掉一个方块。`face` 是面，默认为 1，也就是上面。

## 46451871be

>  Mines the one in the line of sight. `hand` is the reach, in blocks.

挖掉视线上的那个方块。`hand` 是触及距离，单位是方块。

## 5389ee226f

>  Makes the simulated player interact with the specified block face.

让模拟玩家与指定的方块面交互。

## 06b0c07250

>  Starts or stops sneaking.

开始或停止潜行。

## 7c08992139

>  Starts or stops flying.

开始或停止飞行。

## 8a4ef4313f

>  Sends a chat message as the simulated player.

以模拟玩家的身份发送聊天消息。

## decb4684b5

>  Custom dimensions: the facade of the optional `pier-dimensions` capability package.
>
>  When it is not built into the host the whole family of slots is NULL,
>  [`is_available`] returns false and every other call returns an `Err` saying the host
>  does not provide it. That is rule 3 of contract §1 at runtime: the optional package is
>  absent, the layout is unchanged, and the slots are empty.
>
>  Registration is idempotent: [`add_dimension`] and [`add_dimension_generated`] return the
>  same persisted id for the same name on the next startup, so a mod registers at startup
>  rather than probing with [`dimension_id`] first, which misses on the first startup.
>  Terrain files and generation rules belong to the plugin.

自定义维度是服务端可选能力，先用 `is_available` 查询。同名同配方可在下次启动时注册并取得持久化 ID。地形文件和生成算法属于插件，不属于 Pier。

## b1a5a27c1b

>  Whether this host was built with the custom dimension capability.

这个宿主是否编入了自定义维度这项能力。

## 7b4c0fca37

>  Looks up a dimension id by name.
>
>  It gives an id only for a name really registered and returns `None` otherwise, rather
>  than the undefined dimension whose value changes at runtime while looking like a valid
>  id.
>
>  It is rarely needed; see the note on registering unconditionally in the module
>  documentation.

按名字查维度 id。

只对真正注册过的名字给出 id，否则返回 `None`，不会给出那个数值在运行时会变、看起来却像有效 id 的未定义维度。

很少需要用到；见模块文档里关于无条件注册的说明。

## 75f2344e29

>  Every registered custom dimension.
>
>  A world manager adopting an existing save has to ask this first: the dimensions a
>  previous plugin created are alive in the save and players can teleport into them while
>  the manager's table has no row for them. The consequence is not a few missing rows but
>  those dimensions being governed by no rule, and a newly created world possibly being
>  assigned a dimension id that collides with theirs.

所有已注册的自定义维度。

接管一个现有存档的世界管理器必须先问这个：以前的插件创建的维度活在存档里，玩家能传送进去，管理器的表里却没有它们。后果比少几行严重：这些维度不受任何规则约束，新建的世界还可能分到一个和它们冲突的维度 id。

## 226c01f4a1

>  Sets one per-dimension rule.

设置一条按维度生效的规则。

## a548e4006a

>  Reads one rule. A dimension with no explicit registration for that rule gives
>  `Ok(None)`, meaning it follows vanilla behavior, which is different from being
>  registered with the value false. A host older than this SDK that does not know `rule`
>  also answers `Ok(None)`; the ABI gives no way to tell the two apart.

读取一条规则。这个维度对这条规则没有显式登记时返回 `Ok(None)`，表示它沿用原版行为，这和登记为 false 不一样。比这个 SDK 旧、不认识 `rule` 的宿主也回答 `Ok(None)`；ABI 没有办法区分这两种情况。

## 09ad3a8b22

>  Clears every rule of a dimension, for when the world was deleted.

清除一个维度的所有规则，用于世界被删除的时候。

## bf1c0e2e28

>  Replaces the merge marks of a dimension as a whole.
>
>  As a whole and not incrementally: an increment requires both sides to agree at all
>  times on the same current state, while unlinking clears the neighbor before storing
>  itself, and a failure in between makes the two views diverge with no way back. A whole
>  push pulls both sides back into agreement every time.
>
>  Set cell geometry before publishing merges.

整体替换维度的地块合并标记，而非逐条修改，以免两端在局部更新失败后失去同步。先设置网格几何，再提交标记。

## 7ff33bef7f

>  Adds a custom dimension with a native terrain; see `md_add_dimension` in `abi.h`.
>
>  The host interprets the SNBT recipe. For a plugin callback instead of a native-only
>  generator, use [`add_dimension_generated`].

用原版生成器注册自定义维度。SNBT 由宿主解释；需要插件回调时请使用 `add_dimension_generated`。

## 2056eb8c16

>  Suspends or resumes a custom dimension; see `md_set_dimension_suspended` in `abi.h`.
>
>  A suspended dimension is not ticked: nothing in it moves, grows, spawns or computes a
>  circuit, and the chunks nobody holds are unloaded. Its data and id stay. A player inside
>  stands in a frozen world, so the caller keeps players out and resumes first. The
>  suspension belongs to this mod and is lifted when it unloads.

暂停或恢复一个自定义维度；见 `abi.h` 中的 `md_set_dimension_suspended`。

 暂停的维度不会被 tick：里面什么都不动、不生长、不刷怪、不计算红石电路，没人持有的区块会被
 卸载。它的数据和 id 保留。里面的玩家会站在一个冻结的世界里，所以调用方要先把玩家挡在外面，
 恢复之后再放进来。暂停属于这个 mod，mod 卸载时解除。

## 7ceb8c8a43

>  Whether a custom dimension is suspended; `None` when it is not a custom dimension of this
>  host.

一个自定义维度是否处于暂停状态；不是此宿主的自定义维度时为 `None`。

## 3ce571d9a1

>  Retires a custom dimension; see `md_retire_dimension` in `abi.h`.
>
>  The host drops the name from `dimension_config.json`, from its own tables and from the
>  dimension factory, so it is not registered again on the next boot. Nothing in the
>  running engine is undone: the dimension built for this session stays and a player
>  inside it is not moved.
>
>  The chunks stay in the save and the id is not handed out again: the same name registered
>  afterwards is a new dimension with a new id.
>
>  `Ok(Retired::NotFound)` is a name the host does not have, also the answer to a second
>  call. An `Err` changed nothing on the host, so a caller keeps what it holds about the
>  dimension on everything but `Ok(Retired::Done)`.

注销一个自定义维度；见 `abi.h` 中的 `md_retire_dimension`。

 宿主把这个名字从 `dimension_config.json`、自己的表和维度工厂中去掉，下次启动不会再注册它。
 运行中的引擎不会被撤回任何东西：本次会话构建的维度仍在，里面的玩家也不会被移走。

 区块留在存档里，id 也不会再分配：之后再注册同一个名字，是一个拿到新 id 的新维度。

 `Ok(Retired::NotFound)` 表示宿主没有这个名字，第二次调用也是这个结果。`Err` 表示宿主什么都没改，
 所以除了 `Ok(Retired::Done)` 以外，调用方都应保留自己持有的该维度的数据。

## 2de4d2b7bd

>  Registers supplied terrain and its native structure features together, before chunk generation.
>  Bedrock owns the blueprints, and places each tile during structure post-processing. No
>  behavior pack is needed for templates. Registration rejects invalid templates and old hosts
>  that do not understand explicit `terrain.kind = "supplied"`. Assets are not saved in the dimension recipe.

在生成区块前一起注册插件地形及其原生结构。Bedrock 管理结构起点和蓝图，在结构后处理阶段放置各个模板块。模板不需要行为包，也不会写入维度配方。模板无效，或宿主不认识显式的 `terrain.kind = "supplied"` 时，注册失败。

## 5ff71b4827

>  Registers structures whose `Chest` block entities reference native loot tables.
>  For a chest with `LootTable` and no explicit `LootTableSeed`, Bedrock receives a seed
>  derived from `base_seed`, the dimension name, table path and final block position.
>  Pass `World::get().seed()?` to reproduce rewards across saves with the same world seed.
>  The table must be loaded before registration. A seeded chest cannot contain preset items.

注册带原生战利品箱的结构。模板箱子写 `LootTable`，不写 `LootTableSeed`；宿主用 `base_seed`、维度名称、表路径和箱子的世界坐标派生种子。传 `World::get().seed()?` 可在同种子的存档中复现奖励。表必须在注册前加载，使用派生种子的箱子不能预填物品。

## 0543784da0

>  Registers a dimension whose terrain this mod fills; see `md_add_dimension_generated` in
>  `abi.h`.
>
>  Omit `terrain` for generation from scratch. To edit an engine-generated Nether,
>  use `terrain:{kind:"native",generator:"nether",post_process:1b,structures:0b}`.
>  The callback edits only its own chunk, after native decoration. Unlisted cells are
>  preserved. In overlay mode use `biomes_3d`; the column buffer is not applied.
>
>  Ownership transfers on success. Replacement, retirement and unload drop the source after the last callback.

注册插件生成的维度。省略 `terrain` 即从空白生成；设置 `terrain:{kind:"native",generator:"nether",post_process:1b,structures:0b}` 即在原版地狱装饰完成后修改本区块。后处理保留未改动的方块，群系修改写入 `biomes_3d`。只有注册成功才转移生成器所有权；替换、退役或卸载时，最后一次回调结束后才释放。

## 62e95256ab

>  Gives a dimension the cell geometry its confinement rules use; see
>  `md_set_dimension_cells`.
>
>  `cell` is the edge of a cell and `gap` the space between cells, both in blocks. A `cell`
>  of 0 removes the geometry, after which the two `PIER_DIMRULE_*_CROSS_CELL` rules have
>  nothing to answer from.

给一个维度设置约束规则所用的单元几何；见 `md_set_dimension_cells`。

`cell` 是单元的边长，`gap` 是单元之间的间隔，单位都是方块。`cell` 为 0 会移除几何，之后两条 `PIER_DIMRULE_*_CROSS_CELL` 规则就没有依据可以回答了。

## 33e6d5b41a

>  Builds a native structure using offsets from its start chunk and base Y. Unwritten
>  cells preserve existing terrain. Write `minecraft:air` explicitly to carve space.

用相对结构起始区块和基准 Y 的方块坐标构建原生结构。未写入的位置保留原地形，需要挖空时显式放置 `minecraft:air`。

## e2cfa70e00

>  Places a primary block by registry name or block-state SNBT. Use a compound with `name`
>  and `states` for blocks that need a particular orientation or variant. Replacing the
>  primary block clears its previous block entity and preserves the extra layer.

用注册名或方块状态 SNBT 放置主层方块。需要指定朝向或变体时，传入带 `name` 和 `states` 的复合标签。替换主层会移除该位置原先设置的方块实体，并保留副层。

## 5c3aefb9e2

>  Places a secondary block, such as water, without changing the primary block or its entity.

写入水等副层方块，保留当前位置的主层方块及其方块实体。

## 6e23f4454c

>  Places a primary block and its block entity together. Supply a compound with a string `id`.
>  The builder writes tile-local `x`, `y` and `z` when it encodes the template.

同时放置主层方块和它的方块实体。传入带字符串 `id` 的复合标签。构建器在编码模板时填入分片内的 `x`、`y`、`z`。

## f0c1d94879

>  Places a north-facing chest referencing a native loot table. Set `chest_loot_seed` in
>  [`GenerationMode::Structures`](super::GenerationMode::Structures) for coordinate-based rewards.
>  Use [`Self::set_block_entity`] to choose a different facing or an explicit loot seed.

放置一个朝北的箱子，并引用原生战利品表。在 `GenerationMode::Structures` 中设置 `chest_loot_seed`，即可按箱子的世界坐标确定奖励种子。可用 `set_block_entity` 指定其他朝向或显式指定奖励种子。

## 2b2ce6ee79

>  Encodes occupied 16-block sections as cropped Bedrock tiles. An empty structure is an error.
>  The host resolves block states and validates the structure ID, spacing and dimension height at registration.

按边长 16 的区段生成 Bedrock 模板分片，每个分片裁到实际写入的范围。空结构返回错误。注册时宿主解析方块状态，并校验结构标识、生成间距和维度高度。

## f79fd7c36d

>  The vanilla generator of a `terrain:{kind:"native"}` spec.
>
>  The values are the engine's `GeneratorType`, which starts at 1 and not 0: numbering from
>  0 would make superflat generate a nether. The spec itself names the generator with the
>  lower-case string of [`GeneratorType::spec_name`]; the numbers survive because
>  `md_list_dimensions` and old saves both carry them.

`terrain:{kind:"native"}` 描述里的原版生成器。

取值是引擎的 `GeneratorType`，从 1 开始，不从 0 开始：从 0 编号的话，超平坦会生成一个下界。描述本身用 [`GeneratorType::spec_name`] 给出的小写字符串来指定生成器；数字之所以保留，是因为 `md_list_dimensions` 和旧存档里都带着它们。

## 86592ef7e7

>  Converts a host generator value to a known generator type.
>
>  Returns `None` when the value is not recognized.

将宿主生成器值转换为已知的生成器类型。无法识别时返回 `None`。

## 1a12539115

>  Returns the numeric generator value used by the host.

返回宿主使用的数值生成器标记。

## 4c394d42c3

>  What `terrain.generator` and `sky.client` are spelled as in a spec.

在描述里，`terrain.generator` 和 `sky.client` 的写法。

## ca23c2e880

>  What the engine itself calls this generator.
>
>  Not the same string as [`GeneratorType::spec_name`]: this one appears in generation
>  parameters and in old saves. Use it when assembling something for the engine, not
>  `{:?}`.

引擎自己对这个生成器的叫法。

和 [`GeneratorType::spec_name`] 是两个不同的字符串：这个出现在生成参数和旧存档里。给引擎拼装东西时用它，不要用 `{:?}`。

## 8dd99314bb

>  Generation-worker buffers. All coordinates in a column use world Y and local X/Z.
>  Borrowed only for the duration of one callback; no live level calls are permitted.

仅在生成回调期间借用的区块缓冲区。X、Z 为区块内坐标，Y 为世界坐标；不要在工作线程调用实时世界接口。

## c683627b39

>  Copies the original value even if it is not in the registration palettes.
>  Returns None outside the current chunk, in a blank generator, or when absent.

复制原版区块中的值，不要求该值出现在调色板中。从空白生成、越界或没有该数据时返回 `None`。

## 79299e4069

>  Stages block entity data (for example a chest with Items or LootTable).
>  Write the matching block first. The host checks the final block type before
>  committing any edits. X/Z are local, Y is absolute. Later calls replace earlier data.

暂存本区块内的方块实体 SNBT，例如奖励箱的物品或战利品表。先写对应方块；宿主在提交前检查最终方块类型。X/Z 为局部坐标，Y 为世界高度。同一坐标以最后一次写入为准。

## 1ac216bbe2

>  Returns the index for a block, secondary block or biome override, or None outside the chunk.

取得方块、副层或三维群系的缓冲索引；超出当前区块返回 `None`。

## 3f3379c7fd

>  Borrows the host's columns in local X/Z order without allocating or initializing any layer.

按区块内 X、Z 顺序借用各列。遍历直接使用宿主缓冲区，不分配内存，也不初始化任何层。

## c01b96c8c4

>  The merge marks of one plot.

一块地皮的合并标记。

## 4ce308d72f

>  Returns whether no neighboring plot directions are enabled.

判断是否未启用任何相邻地块的合并方向。

## d8abfa4828

>  Assembles a mask from the four directions in the order north, east, south, west.
>
>  The order is the bit order, with `NORTH` as bit 0. Writing `1 | 4` by hand makes a
>  reader look the table up in reverse, and getting it backwards shows up as plots merging
>  in the wrong direction.

按北、东、南、西的顺序，用四个方向组装一个掩码。

这个顺序就是位的顺序，`NORTH` 是第 0 位。手写 `1 | 4` 会让读的人倒过来查表，弄反了的表现是地皮朝错误的方向合并。

## 551fbd8f5c

>  Per-dimension rules. The values correspond to `PIER_DIMRULE_*`.
>
>  Why not a game rule: a Bedrock game rule applies to the whole server, so turning
>  `doMobSpawning` off for a creative plot world turns it off for the survival world too.
>  These flags are checked at the real call sites, `Spawner::spawnMob`, `Level::explode`
>  and others, so they really are per dimension.
>
>  A dimension that was never registered is entirely unaffected: the hook falls straight
>  through to the vanilla implementation and a caller need not allow vanilla dimensions
>  explicitly.

按维度生效的规则。取值对应 `PIER_DIMRULE_*`。

为什么不用游戏规则：基岩版的游戏规则对整个服务器生效，所以为了创造模式的地皮世界关掉 `doMobSpawning`，生存世界也会一起关掉。这些标志在真正的调用处检查，比如 `Spawner::spawnMob`、`Level::explode`，所以真正是按维度生效的。

从来没有登记过规则的维度完全不受影响：钩子直接落到原版实现上，调用方不需要专门放行原版维度。

## e6376325d3

>  Returns the numeric rule value used by the host.

返回宿主使用的数值规则标记。

## 8461f9fdf5

>  A dimension whose terrain the mod fills itself.
>
>  An implementation is handed to the chunk worker threads, so it is `Send + Sync`, and it
>  must not change once registered. That is the contract of `PierGenerateChunkFn` in
>  `abi.h`: the host calls it concurrently, the same coordinates must always give the same
>  answer, and the callback must not call any other slot of the host.
>
>  A generator that reads only what it mounted satisfies all three; one that consults the
>  current state of the world satisfies none.

地形由模组自己填充的维度。

实现会被交给区块工作线程，所以它是 `Send + Sync`，并且注册以后不能再改变。这就是 `abi.h` 里 `PierGenerateChunkFn` 的约定：宿主并发地调用它，同样的坐标必须永远给出同样的结果，回调不能调用宿主的任何其他槽位。

只读取自己挂载的数据的生成器，三条都满足；查询世界当前状态的生成器，一条都不满足。

## 44f1d0249f

>  Writes a deterministic chunk. Return false to discard the entire output.

确定性地生成一个区块。返回 false 会丢弃本次插件输出。

## 58a5e9d555

>  What is handed to the host at registration, with its two palettes.

注册时交给宿主的东西，连同它的两个调色板。

## 53f0f3552d

>  Takes a chunk source or generator function and copies the palettes in iteration order.
>  ```
>  use levilamina::game::dimensions::{ChunkBuffer, Terrain};
>  fn generate(chunk: &mut ChunkBuffer<'_>) -> bool {
>      for mut column in chunk.columns_mut() {
>          let ground = if column.x == column.z { 50 } else { 48 };
>          for (y, block) in column.blocks_mut() { *block = u16::from(y <= ground); }
>      }
>      true
>  }
>  let terrain = Terrain::new(generate, ["minecraft:air", "minecraft:stone"], ["minecraft:plains"]);
>  assert_eq!(terrain.materials[1], "minecraft:stone");
>  ```

接收区块生成器或生成函数，按迭代顺序复制材质和群系调色板。

```rust
use levilamina::game::dimensions::{ChunkBuffer, Terrain};
fn generate(chunk: &mut ChunkBuffer<'_>) -> bool {
    for mut column in chunk.columns_mut() {
        let ground = if column.x == column.z { 50 } else { 48 };
        for (y, block) in column.blocks_mut() { *block = u16::from(y <= ground); }
    }
    true
}
let terrain = Terrain::new(generate, ["minecraft:air", "minecraft:stone"], ["minecraft:plains"]);
assert_eq!(terrain.materials[1], "minecraft:stone");
```

## 0ff6969845

>  A native Bedrock structure feature in a plugin-generated dimension.
>  One start lies at chunk `(i * spacing, j * spacing)` for every integer `i`, `j`.

插件生成维度里的一个原生 Bedrock 结构。对任意整数 `i`、`j`，区块 `(i * spacing, j * spacing)` 都是一个结构起点。

## 6d5001c836

>  Starts a structure with one origin every `spacing` chunks at absolute `y`.
>  ```
>  use levilamina::game::dimensions::NativeStructure;
>  let mut ruin = NativeStructure::builder("demo:ruin", 8, 56);
>  for x in -2..=18 { ruin.set_block((x, 0, 0), "minecraft:stone_bricks")?; }
>  ruin.set_loot_chest((18, 1, 0), "loot_tables/demo/reward.json")?;
>  let ruin = ruin.build()?;
>  assert_eq!(ruin.tiles.len(), 3);
>  # Ok::<(), levilamina::Error>(())
>  ```

创建原生结构。结构起点在 X、Z 两轴上每隔 `spacing` 个区块出现一次，基准高度为世界坐标 `y`。

```rust
use levilamina::game::dimensions::NativeStructure;
let mut ruin = NativeStructure::builder("demo:ruin", 8, 56);
for x in -2..=18 { ruin.set_block((x, 0, 0), "minecraft:stone_bricks")?; }
ruin.set_loot_chest((18, 1, 0), "loot_tables/demo/reward.json")?;
let ruin = ruin.build()?;
assert_eq!(ruin.tiles.len(), 3);
```

## 374852cdb1

>  Mutable layers of one terrain column. Slice index zero corresponds to `min_y`.

一列地形中各层的可变视图。切片下标零对应世界高度 `min_y`。

## 79d487724c

>  Pairs each primary block with its absolute Y, starting at the bottom of the column.

从列底向上返回每个主层方块的世界 Y 和可变引用。

## 5e0a4dd912

>  Registration settings for a plugin-generated dimension. Defaults use a blank generator
>  and the host's default biome, height and Overworld sky.

插件生成维度的注册设置。默认从空白区块开始生成，使用宿主的默认群系、高度和主世界天空。

## 7d8f2299dd

>  Registers the recipe and transfers the terrain source to the host on success.
>  ```no_run
>  use levilamina::game::dimensions::{GeneratedDimension, GenerationMode, NativeEnvironment, Terrain};
>  # fn register(terrain: Terrain) -> levilamina::Result<i32> {
>  GeneratedDimension {
>      sky: NativeEnvironment::Nether,
>      mode: GenerationMode::NativeOverlay {
>          environment: NativeEnvironment::Nether, vanilla_structures: true,
>      },
>      ..Default::default()
>  }.register("demo:deep", terrain)
>  # }
>  ```

注册维度配方，成功后由宿主持有地形生成器。

```rust
use levilamina::game::dimensions::{GeneratedDimension, GenerationMode, NativeEnvironment, Terrain};
GeneratedDimension {
    sky: NativeEnvironment::Nether,
    mode: GenerationMode::NativeOverlay {
        environment: NativeEnvironment::Nether, vanilla_structures: true,
    },
    ..Default::default()
}.register("demo:deep", terrain)
```

## b03874d565

>  One custom dimension that has been registered.

一个已经注册的自定义维度。

## 24f82ce18a

>  What [`retire_dimension`] did when the host could answer.

宿主能够回答时，[`retire_dimension`] 做了什么。

## dcdb463d51

>  Original data available during a native overlay. Block states and entities return SNBT.

原版后处理期间可查询的原始数据种类。方块状态和方块实体以 SNBT 返回。

## 99f7d7c2e2

>  One chunk-contained Bedrock template in a native structure. Offsets are in
>  blocks from the start chunk's northwest corner and the structure's base Y.
>  `template` is the root compound of a `.mcstructure`, not a path or a Java template.

原生结构中完整落在单个区块内的一块 Bedrock 模板。偏移量以方块为单位，水平相对于起点区块西北角，垂直相对于结构基准高度。`template` 是 `.mcstructure` 的根复合标签，不是路径，也不是 Java 版模板。

## 8f4dbf2af0

>  A client sky or an engine generator that supports post-processing by a plugin.

选择客户端显示的天空，或选择允许插件在生成后修改区块的原版地形生成器。

## 6df581e66b

>  Selects when Bedrock calls the terrain generator and who places structures.

选择 Bedrock 调用地形回调的时机，以及结构的放置方式。

## 343b7c9169

>  Declares palette indices and their registry names in the same order. The first
>  material must be air. The same macro can declare a biome palette.
>  ```
>  use levilamina::terrain_palette;
>  terrain_palette! { enum Ground { Air = "minecraft:air", Gold = "minecraft:gold_block" } }
>  assert_eq!(Ground::Gold as u16, 1);
>  assert_eq!(Ground::NAMES[Ground::Air as usize], "minecraft:air");
>  ```

用同一份声明生成调色板索引及其对应的注册名。材质调色板第一项必须是空气，此宏也可声明群系调色板。

```rust
use levilamina::terrain_palette;
terrain_palette! { enum Ground { Air = "minecraft:air", Gold = "minecraft:gold_block" } }
assert_eq!(Ground::Gold as u16, 1);
assert_eq!(Ground::NAMES[Ground::Air as usize], "minecraft:air");
```

## 9b81521537

>  Client-only capabilities.
>
>  # Check the host target at run time
>
>  The same table layout is used on both targets. Server builds fill client slots with
>  stubs. The host rejects a mod built for the wrong target during the handshake.
>
>  Decide with [`is_available`] and not with a `cfg`.
>
>  # A callback runs on the client thread
>
>  Not the server thread. A hotkey callback must not touch server state. It implements
>  `Fn + Send + Sync`; use interior mutability for captured state.

只在客户端可用的能力。

**运行时检查宿主目标端**

两端共用相同的函数表布局。服务端构建用桩函数填充客户端槽位。宿主在握手时会拒绝为另一端编译的模组。

用 [`is_available`] 判断，不要用 `cfg`。

**回调在客户端线程上运行**

不在服务器线程上。热键回调不能碰服务器的状态。回调要求实现 `Fn + Send + Sync`；需要可变捕获状态时使用 `Mutex` 或原子类型。

## 3459dd79d3

>  Whether this host was built for the client target, meaning whether the `client_*` slots
>  reach a client rather than the stubs of a server.

此宿主是否为客户端目标构建，即 `client_*` 槽位通到的是客户端，而不是服务器上的桩函数。

## f052e1f19b

>  Whether the client is currently in a world.

客户端当前是否在一个世界里。

## 600e78ceed

>  The name of the local player. Not being in a world is an `Err`.

本地玩家的名字。不在世界里时返回 `Err`。

## ea8ccfe391

>  The current screen name, such as `"hud_screen"` or `"pause_screen"`.

当前界面的名字，比如 `"hud_screen"` 或 `"pause_screen"`。

## 08493a5432

>  Opens an empty game screen over the current one, for the surfaces a mod creates on
>  [`EMPTY_SCREEN`].
>
>  The game frees the mouse, stops the player's input and draws the world behind, as it does for
>  screens of its own. It is on top a frame or two later. Escape closes it unless the mod cancels
>  the key, and so does leaving the world.
>
>  # Errors
>  Another mod has it open, or the client has no screen yet. Client thread only.

在当前界面上打开一个空白的游戏界面，用来承载模组在 [`EMPTY_SCREEN`] 上创建的浮层。

游戏会像对待自己的界面那样放开鼠标、停止接收玩家的操作，并在后面画出世界。过一两帧它就会成为最上层的界面。按 Esc 会关闭它，除非模组拦下了这个键；离开世界也会关闭它。

# 错误
别的模组已经打开了它，或者客户端还没有界面时返回错误。只能在客户端线程调用。

## 3e2857caaf

>  Closes the screen of [`open_screen`]. Returns whether it was open. Client thread only.

关闭 [`open_screen`] 打开的界面，返回它之前是否开着。只能在客户端线程调用。

## fe8045728d

>  Registers a hotkey.
>
>  `key_codes` is the default binding and `allow_remap` decides whether the player may
>  change it in the settings.
>  The callback receives (action, focus impact) and both run on the client thread.

注册一个热键。

`key_codes` 是默认的绑定，`allow_remap` 决定玩家能不能在设置里改它。回调收到（动作，焦点影响），两者都在客户端线程上运行。

## 021edff04d

>  One numeric client property by its `PIER_CPROP_*` key.
>
>  An `Err` covers a host without the slot, a key this host does not know, and a key about
>  the local player read while the client is not in a world.

按 `PIER_CPROP_*` 键读取一个数值型的客户端属性。

宿主没有这个槽位、宿主不认识这个键、或者客户端不在世界里时读取关于本地玩家的键，都会得到 `Err`。

## 88d30db231

>  The local player's feet position as `[x, y, z]`, the point `get_player_position` reports.

本地玩家脚下的位置 `[x, y, z]`，与 `get_player_position` 报告的是同一个点。

## 7bdfda8060

>  The local player's `(pitch, yaw)` in degrees; a negative pitch looks up.

本地玩家的 `(pitch, yaw)`，单位为度；pitch 为负表示向上看。

## 091d3f1283

>  The id of the dimension the local player is in.

本地玩家所在维度的 id。

## eb846db30b

>  The GUI scale this client draws with.

这个客户端绘制界面所用的 GUI 缩放。

## bf7d415259

>  The round trip to the server in milliseconds, as this client measures it.

到服务器的往返延迟，单位毫秒，由这个客户端测得。

## 3809563d5a

>  Whether a menu screen is showing.

是否正在显示菜单界面。

## 4947c0174d

>  Whether the pause screen is showing.

是否正在显示暂停界面。

## a7d37c7d44

>  Whether the client is playing a world.

客户端是否正在游玩一个世界。

## c67ee192d2

>  Whether the world is a Realm.

当前世界是否是 Realm。

## 49e81cc886

>  Whether game input reaches the world, which a screen on top takes away.

游戏输入是否能到达世界；上层有界面时就不能。

## a0948afe1c

>  The topmost screen of the client's screen stack.

客户端界面栈最顶层的界面。

## 25d50e5bfd

>  Sends a command as the local player. Success means sent; the server checks permissions and reports the result.

以本地玩家身份发送命令。成功仅表示已发送，权限由服务器检查，结果由服务器返回。

## e203002f6e

>  Shows `text` in this client's chat. Nothing is sent to a server.

在这个客户端的聊天栏里显示 `text`，不会发送给服务器。

## d555d23ed0

>  Shows `text` above the hotbar on this client.

在这个客户端的快捷栏上方显示 `text`。

## 2cc5e63143

>  Plays a UI sound by name on this client, such as `"random.click"`.

在这个客户端上按名字播放一个界面音效，例如 `"random.click"`。

## c54daaa923

>  Captures the mouse for the game, as a click into the world does.

让游戏捕获鼠标，效果和点击进入世界一样。

## 5637483e69

>  Releases the mouse to the screen.

把鼠标释放给界面。

## e79c0331cc

>  Disables or enables game input.

禁用或启用游戏输入。

## 0d1bd2cc15

>  Leaves the current world for the menus. The engine does it asynchronously.

离开当前世界回到菜单。引擎以异步方式完成。

## 060f4f5f0b

>  Every key binding name the key registry holds, whichever mod registered it.

按键注册表里所有按键绑定的名字，不论是哪个模组注册的。

## 6b6ac7a2c6

>  Whether a key binding of this name is registered.

是否注册了这个名字的按键绑定。

## d773215c4d

>  The block under the crosshair, or `None` on a miss or entity hit.
>  Reads the client's last hit, not a server-side ray cast.

读取客户端准星上一次命中的方块坐标，不再向服务端发起射线检测。未命中或命中实体时返回 `None`。

## 89f3bd9103

>  The cell next to the face under the crosshair, or `None` on a miss or entity hit.

准星命中方块表面相邻的格子；未命中或命中实体时返回 `None`。

## fcd1872690

>  Reads the last perspective camera during world rendering. Returns an error outside a world view.

读取世界渲染的最近一次透视相机。当前没有世界视图时返回错误。

## 3844e989e4

>  Suspends or resumes all input.

暂停或恢复全部输入。

## 0169c91b0b

>  Suspends or resumes movement input.

暂停或恢复移动输入。

## 54393a0683

>  Enables or disables game input.

启用或禁用游戏输入。

## 21514d78cb

>  Gives the mouse back to the game; `lost` tells the engine the focus was lost.

把鼠标交还给游戏；`lost` 告诉引擎焦点曾经丢失。

## 4980e34760

>  Mutes the client's audio.

把客户端静音。

## 6d1472fba6

>  Unmutes the client's audio.

取消客户端静音。

## bfb32fb44c

>  Fades out the music that is playing.

让正在播放的音乐淡出。

## 3f2c10442a

>  Sets the GUI scale offset.

设置 GUI 缩放偏移。

## 086573e9bf

>  Resets the local player's movement input.

重置本地玩家的移动输入。

## 08a4abd5d2

>  Opens the screen that asks whether to leave the world.

打开询问是否离开世界的界面。

## 25bee07136

>  Opens the content log history.

打开内容日志历史。

## 1eecb720e5

>  Writes `text` to the system clipboard.

把 `text` 写入系统剪贴板。

## cdd557a828

>  Opens the How to Play screen at `topic`, or at its start for an empty topic.

打开“游戏指南”界面并定位到 `topic`，主题为空时打开首页。

## a27cf8e52b

>  Every client option as `(key, value)` pairs, in the text form `options.txt` stores.

全部客户端选项，以 `(key, value)` 对的形式给出，值是 `options.txt` 保存时用的文本形式。

## ba39a51aea

>  One client option by its `options.txt` key, such as `"gfx_field_of_view"`.

按 `options.txt` 里的键读取一个客户端选项，例如 `"gfx_field_of_view"`。

## 341bb07424

>  Writes one client option from its `options.txt` text form. The engine keeps what it can
>  parse and reports nothing, so a caller that needs to know reads the key back.

用 `options.txt` 的文本形式写入一个客户端选项。引擎保留它能解析的部分，不报告任何结果，所以需要确认的调用方要把这个键读回来。

## 2b03e5c706

>  Draws lines in the world, along with everything else in it.
>
>  An image over the screen is a frame or more behind the camera and in front of every block.
>  These lines stay where they are however fast the view turns, and blocks hide them. They show
>  while the local player is in `dimension`, below every menu and the HUD.
>
>  Each call replaces the set `set` of this mod, a number the mod picks, and an empty slice
>  removes it. The lines stay until then or until the mod unloads, so a call is needed only when
>  they change. At most 16384 lines in a set.
>
>  # Errors
>  Too many lines, a coordinate or width out of range, or a game without the step they are drawn
>  in. Client thread only.

在世界里画线，和世界里的其他东西一起画。

贴在屏幕上的图片比镜头慢一帧以上，也总在所有方块前面。这些线不管镜头转多快都待在原处，会被方块挡住。本地玩家在 `dimension` 这个维度时才显示，在所有菜单和 HUD 的下面。

每次调用替换本模组编号为 `set` 的那一组线，编号由模组自己定；给空切片就是去掉这一组。线会一直留着，直到被替换或者模组卸载，所以只在有变化时才需要调用。一组最多 16384 条。

# Errors
线太多、坐标或粗细超出范围，或者游戏里没有画线要用的那一步。只能在客户端线程调用。

## 44ab359221

>  The client as a value, for the property table below: `Client.health()` reads the local
>  player's health and `Client.is_mouse_grabbed()` asks the client instance.

把客户端当作一个值，供下面的属性表使用：`Client.health()` 读取本地玩家的生命值，`Client.is_mouse_grabbed()` 向客户端实例询问。

## a4a4e7bc7c

>  The code of the language the game is shown in, such as `zh_CN`. It fails before the
>  game has chosen one, so a mod reads it again when a screen opens.

游戏界面用的语言的代码，如 `zh_CN`。游戏还没选定语言时读不到，所以模组在界面打开时再读一次。

## 8826ad2d53

>  A mod-owned overlay. Clones share one image and input queue. Dropping the last clone
>  removes it. All surface operations are thread-safe. Stop and join worker threads before
>  unloading the mod.

归本模组所有的画面。克隆出的句柄共享同一张图片和同一个输入队列，最后一个句柄释放时移除画面。所有画面操作都可以跨线程调用。卸载模组前应停止并等待工作线程退出。

## b521156051

>  Creates an overlay on a named screen such as `start_screen` or `hud_screen`.
>  A server host or an invalid layout returns an error.

在指定界面（例如 `start_screen` 或 `hud_screen`）上创建画面。在服务端或布局无效时返回错误。

## 2bdeb34899

>  Updates geometry, visibility and input flags without re-uploading pixels.

更新位置、尺寸、层级、可见性和交互设置，无需重新上传像素。

## e115c58594

>  Submits one complete image. A newer frame can replace one not yet drawn.

提交一张完整图片。新帧可以替换尚未绘制的帧。

## 38ad4e3812

>  Pops the oldest event without blocking. Returns `None` when the queue is empty.

非阻塞地取出队首事件。队列为空时返回 `None`。

## e1c00bd8bb

>  Returns the logical view size and GUI scale, or `None` before the first matching view.

返回界面的逻辑宽高和缩放比例。首次匹配到指定界面之前返回 `None`。

## 221d8e1cfc

>  A screen rectangle in logical GUI units, measured from the upper left.

以界面左上角为原点、用 GUI 逻辑单位表示的矩形。

## cb152c3987

>  Creates a visible, non-interactive rectangle at layer zero.

在第 0 层创建可见、默认不接收输入的矩形。

## 2e428bcf93

>  Sets the draw order. Higher values appear on top.

设置绘制层级。层级更高的画面显示在上方。

## 19e9239fcf

>  Shows or hides the overlay without discarding its image.

显示或隐藏画面，保留已有图片。

## 56ee8393c1

>  Chooses whether this rectangle consumes mouse buttons and scrolling.

设置该矩形是否接收并拦截鼠标按键和滚轮事件。

## e69a1c5e93

>  A borrowed frame. The host copies its pixels before `present` returns.

借用像素缓冲区的一帧图片。宿主会在 `present` 返回前复制像素。

## 30f8ddff09

>  Wraps a tightly packed frame in the given pixel format without copying it.

按指定像素格式借用行间没有填充的图片，不复制像素。

## 44904ffe0c

>  A tightly packed RGBA image with frame ID zero.

创建行间没有填充的 RGBA 图片，帧编号默认为 0。

## e81a3d6e63

>  Sets the byte distance between row starts for a padded pixel buffer.

为行间有填充的缓冲区设置相邻两行起点之间的字节数。

## 44cffbfaf2

>  Associates input with a particular frame of the mod's UI.

设置帧编号，便于把输入事件与模组绘制的某一帧对应起来。

## f8f624762d

>  One registered hotkey. Dropping it deregisters.

一个已注册的热键。丢弃它就会注销。

## 78d557ca7c

>  Returns the name used to register this hotkey.

返回注册此快捷键时使用的名称。

## e15fa5bcef

>  The key codes currently bound. They differ from the defaults once the player has
>  rebound them.

当前绑定的按键码。玩家重新绑定以后，就和默认值不同了。

## feac7e0369

>  Keeps it alive until the mod unloads, when the host clears it.

让它一直存活到模组卸载，那时由宿主清掉。

## d8e9bc6701

>  A key action.

一个按键动作。

## b701b06a6a

>  Converts a host action code into a known action or [`KeyAction::Unknown`].

将宿主动作码转换为已知动作。未知值保存在 [`KeyAction::Unknown`] 中。

## 6b4bdcf8f0

>  Returns `true` only for [`KeyAction::Down`].

仅当动作为 [`KeyAction::Down`] 时返回 `true`。

## b5644b2d63

>  The world camera for projecting block outlines onto client surfaces.

用于将方块轮廓投影到客户端画布上的世界相机。

## a653d932b7

>  One straight line in the world, for [`set_world_lines`].

世界里的一条直线，给 [`set_world_lines`] 用。

## 593d1a0233

>  Byte order and alpha representation of a top-down sRGB image.

从上到下排列的 sRGB 图片的通道顺序和透明度表示方式。

## 7ccc378989

>  A mouse button reported by a surface.

画面事件中报告的鼠标按键。

## d8c2b269ed

>  An input transition on a surface.

画面上的指针事件类型。

## 2923544d9c

>  Input in the last drawn image's pixel coordinates, not screen coordinates.

输入位置使用上次实际绘制的图片的像素坐标，而不是屏幕坐标。

## ba49c8160d

>  Size and scale of the last matching client view.

最近一次匹配到的界面大小和缩放比例。

## e32f997dba

>  What [`screen_name`] reads while the screen of [`open_screen`] is on top, and the name to
>  create its surfaces on.

[`open_screen`] 打开的界面位于最上层时 [`screen_name`] 读到的名字，也是在它上面创建浮层时要用的名字。

## d0e74b8d12

>  The native escape hatch: engine addresses and native detours, for an engine call that no
>  other module wraps.
>
>  The host checks nothing a mod does with an address. The caller answers for signatures,
>  calling conventions, the object layouts of this exact engine build, threads and
>  lifetimes. Getting an address is therefore safe and every use of it is `unsafe` at the
>  caller. The host's `config.json` has to set `"native_detour": true`; until it does,
>  every call returns an `Err` saying so and [`enabled`] returns false.

原生逃生口：引擎地址和原生 detour，用于调用没有其他模块封装的引擎功能。

模组拿地址做什么，宿主一概不检查。签名、调用约定、这个确切引擎版本上的对象布局、线程和生命周期都由调用方负责。因此获取地址是安全的，而对地址的每次使用在调用方都是 `unsafe`。宿主的 `config.json` 必须设置 `"native_detour": true`；在此之前，每次调用都会返回一个说明原因的 `Err`，[`enabled`] 返回 false。

## 38d717bc6d

>  Whether the host answers the native calls, which its `config.json` decides.

宿主是否响应原生调用，由它的 `config.json` 决定。

## fcf7d0bd82

>  The address of an engine function by its decorated symbol name.

按修饰后的符号名得到一个引擎函数的地址。

## f83a55946b

>  The first match of a byte pattern such as `"48 8B ?? 08"` in the engine executable.

字节特征码（例如 `"48 8B ?? 08"`）在引擎可执行文件中的第一个匹配。

## 0ec0ba864c

>  An export of a module already loaded into the process; an empty `module` names the
>  engine executable. LeviLamina's API is an export of `LeviLamina.dll`.

进程中已加载模块的一个导出；`module` 为空表示引擎可执行文件。LeviLamina 的 API 是 `LeviLamina.dll` 的导出。

## fdfc8004e9

>  The address of one engine service object. An `Err` while it does not exist yet.

一个引擎服务对象的地址。对象尚不存在时返回 `Err`。

## c7167aa8e7

>  The engine's Player object of an online player. Valid while the player stays online.

在线玩家对应的引擎 Player 对象。玩家在线期间有效。

## 3fcdd2d3a1

>  The engine's Actor object of a loaded actor. Valid while the actor stays loaded.

已加载实体对应的引擎 Actor 对象。实体保持加载期间有效。

## 42521d8a2f

>  The engine's Dimension object of a dimension id, custom dimensions included.

维度 id 对应的引擎 Dimension 对象，包括自定义维度。

## bbd41bb3a5

>  The engine's BlockSource of a dimension id.

维度 id 对应的引擎 BlockSource。

## d789851016

>  Installs a detour on `target` through `ll::memory::hook`, at a `PRIORITY_*` value.
>
>  The host removes a detour this mod still holds when the mod unloads, before the dll is
>  unmapped, and does not wait for a call already inside it on another thread.
>
>  # Safety
>  `detour` must be an `extern` function with the exact signature and calling convention of
>  `target`. It must not unwind, and it reaches the engine through `original` only.

通过 `ll::memory::hook` 在 `target` 上安装一个 detour，优先级取 `PRIORITY_*` 之一。

模组卸载时，宿主会在卸载它的 dll 之前移除它仍持有的 detour；已经在其他线程上进入 detour 的调用不会被等待。

# Safety

`detour` 必须是与 `target` 签名和调用约定完全一致的 `extern` 函数。它不能展开，并且只能通过 `original` 调用引擎。

## 76f4a8a7be

>  Removes a detour this mod installed.

移除这个模组安装的一个 detour。

## 9c130e4ed7

>  The engine service objects [`object`] hands out.

[`object`] 能取得的引擎服务对象。

## 3aceeefaac

>  One installed detour: the id [`hook_remove`] takes, and the address through which the
>  detour calls the next detour or the engine.

一个已安装的 detour：[`hook_remove`] 使用的 id，以及 detour 用来调用下一个 detour 或引擎的地址。

## d7e4f49368

>  `ll::memory::HookPriority::Highest`: runs first.

`ll::memory::HookPriority::Highest`：最先运行。

## 5d46a05dd8

>  `ll::memory::HookPriority::High`.

`ll::memory::HookPriority::High`。

## 077bb0fa66

>  `ll::memory::HookPriority::Normal`.

`ll::memory::HookPriority::Normal`。

## 4bc5789b6e

>  `ll::memory::HookPriority::Low`.

`ll::memory::HookPriority::Low`。

## 23a817b7ad

>  `ll::memory::HookPriority::Lowest`: runs last.

`ll::memory::HookPriority::Lowest`：最后运行。

## a92a52c63f

>  The engine's own registries: every block type, every item, every entity and every command
>  the running game has, with the facts a rule needs to pick from them.
>
>  A mod that hands out "a random block" or "a random rare item" should not keep a list of
>  names of its own: the game has more than any such list, and the list goes stale with every
>  version. It reads these instead and decides by rules (solid, not technical, of this rarity).
>  A host older than the `registry_list` slot answers with an error, never with an empty list
>  that would look like a game without content.

引擎自己的注册表：正在运行的游戏里的每一种方块、每一种物品、每一种实体和每一条命令，连同按规则从中挑选时需要的信息。

发放「一个随机方块」或者「一个随机稀有物品」的模组，不应该自己维护一份名字列表：游戏里的东西比任何这样的列表都多，而且每个版本都会让列表过时。改为读取这些注册表，按规则（实心的、不是技术性方块、某个稀有度）来挑。比 `registry_list` 槽位旧的宿主会返回错误，永远不会返回一个看起来像是游戏没有任何内容的空列表。

## 9ed0b52882

>  Every block type.

所有方块类型。

## 841432f576

>  Every item, each once under its own full name.

所有物品，每种以它完整的名字出现一次。

## c0c9cc04c6

>  Every entity the level knows.

关卡知道的所有实体。

## f55a67f223

>  Every command the engine's registry holds, whichever mod registered it. The registry
>  does not exist before the server has built it, and the call then answers with an error.

引擎注册表里的每一条命令，不论是哪个模组注册的。服务器建好注册表之前它并不存在，这时调用会返回错误。

## 0d2fb9f77d

>  One entity the level knows.

关卡知道的一种实体。

## 502f797bc9

>  Returns whether this entity type is a mob.

判断此实体类型是否为生物。

## 1a46999a8d

>  Returns whether this entity type is classified as a monster.

判断此实体类型是否归为怪物。

## e438dc8b60

>  A land animal: the animal bit without the water-animal one.

陆地动物：有动物位，没有水生动物位。

## 54736cbc96

>  Returns whether this entity type is classified as a water animal.

判断此实体类型是否归为水生生物。

## 1df5b06d4b

>  One block type, read from its default state.

一种方块，按它的默认状态读取。

## 9e3b8d2f69

>  One item.

一种物品。

## 818386d4c1

>  One command the engine's registry holds.

引擎注册表里的一条命令。

## b4bd643327

>  All creative categories.

所有创造模式物品分类。

## ee864f8399

>  Building blocks and construction materials.

建筑方块和建筑材料。

## 61506b36d7

>  Natural blocks such as plants and terrain.

植物、地形方块等自然方块。

## f378146a57

>  Wearable and usable equipment.

可穿戴和可使用的装备。

## dd64f23374

>  General inventory items.

常规物品栏物品。

## 777f446384

>  Reachable by commands only: barriers, command blocks, structure blocks and the like.

只能通过命令获得：屏障、命令方块、结构方块之类。

## ae5bffec47

>  Items or blocks without a creative category.

未归入创造模式分类的物品或方块。

## 4c221fc88f

>  The value types every domain shares.
>
>  Only things without behavior belong here: coordinates, enums and bit flags. They touch
>  no `PierApi`, so domain modules can share them without depending on one another.
>
>  # Enums carry `from_i32` and return an `Option`
>
>  The host may be newer than the mod and report a value this side does not recognize
>  (contract §2.2). A `None` from `from_i32` means the host reported an unrecognized
>  value and stays apart from the value being 0 (§5.2). The other direction uses `as_i32`,
>  where no unknown value can arise.

各个领域共用的值类型。

只有不带行为的东西放在这里：坐标、枚举和位标志。它们不碰 `PierApi`，所以各个领域的模块可以共用它们，而不用互相依赖。

**枚举带有 `from_i32`，并返回 `Option`**

宿主可能比模组新，报告一个这一侧不认识的值（契约 §2.2）。`from_i32` 返回 `None` 表示宿主报告了一个不认识的值，这和值为 0 是两回事（§5.2）。反方向用 `as_i32`，那里不会出现未知的值。

## 5731cdd39e

>  A closed box, with both corners included.

一个闭区间的长方体，两个角都包含在内。

## 60589eb611

>  Builds a box from any two corners, taking the smaller and larger per axis, so a caller
>  need not sort them first.

用任意两个角构造一个长方体，每个轴分别取较小值和较大值，调用方不需要先排序。

## c5484af305

>  The cell count per axis. The interval is closed, so it is max - min + 1.

每个轴上的格子数。区间是闭的，所以是 max - min + 1。

## 969b8edfe8

>  The total cell count. A `u64` is used because a selection spanning a dimension easily
>  overflows a `u32`.

总格子数。用 `u64`，因为一个跨越整个维度的选区很容易超出 `u32`。

## 7875ef1535

>  Returns whether the closed box contains the given block coordinate.

判断闭合边界框是否包含指定的方块坐标，边界本身也计入。

## 659e6aa4d3

>  A block, actor, or miss reported by an engine ray trace.

引擎射线检测的结果：方块、实体或未命中。

## 85f2ef2507

>  Returns the hit block coordinate, or `None` for an entity hit or a miss.

返回射线命中的方块坐标。命中实体或未命中时返回 `None`。

## 9b7b31a838

>  Returns the hit actor identifier, or `None` for a block hit or a miss.

返回射线命中的实体标识符。命中方块或未命中时返回 `None`。

## 563f767cf0

>  Returns whether the ray completed without hitting an actor or block.

判断射线是否结束且没有命中实体或方块。

## 0e707dc06d

>  The game mode. The values are part of the ABI, through `player_set_gamemode`.
>
>  Note that `Spectator` is 6 and not 3: the values in between mean other things in the
>  engine, and guessing one from the order sets the player to a different mode without an
>  error.

游戏模式。取值属于 ABI，经 `player_set_gamemode` 传递。

注意 `Spectator` 是 6，不是 3：中间的值在引擎里有别的含义，按顺序猜一个值，会在没有任何报错的情况下把玩家设成另一种模式。

## df3d6462c6

>  Converts a host ABI value to a known game mode.
>
>  Returns `None` when the value is not recognized.

将宿主 ABI 值转换为已知游戏模式。无法识别时返回 `None`。

## 7becfad92c

>  Returns the numeric value expected by the host ABI.

返回宿主 ABI 使用的数值。

## 53b8479205

>  The player permission level, through `PIER_PACT_SET_PERMISSION_LEVEL` and
>  `PIER_PPROP_PERMISSION_LEVEL`.

玩家的权限等级，经 `PIER_PACT_SET_PERMISSION_LEVEL` 和 `PIER_PPROP_PERMISSION_LEVEL` 传递。

## 019ef08c28

>  Converts a host ABI value to a known permission level.
>
>  Returns `None` when the value is not recognized.

将宿主 ABI 值转换为已知权限等级。无法识别时返回 `None`。

## 20fe47c788

>  The weather. The three states of `set_weather`.

天气。`set_weather` 的三种状态。

## 971516164e

>  Converts a host ABI value to a known weather state.
>
>  Returns `None` when the value is not recognized.

将宿主 ABI 值转换为已知天气状态。无法识别时返回 `None`。

## 6f8c3bf251

>  The difficulty.

难度。

## 03e0172a67

>  Converts a host ABI value to a known difficulty.
>
>  Returns `None` when the value is not recognized.

将宿主 ABI 值转换为已知难度。无法识别时返回 `None`。

## 3de12cc17a

>  The `SetTitlePacketPayload::TitleType` of `player_send_title`.
>
>  The three TextObject variants at 6 through 8 need a `ResolvedTextObject`, which the
>  host refuses explicitly, so they are not offered here at all.

`player_send_title` 用的 `SetTitlePacketPayload::TitleType`。

6 到 8 的三种 TextObject 变体需要 `ResolvedTextObject`，宿主会明确拒绝，所以这里根本不提供它们。

## b278a5e3a4

>  The host does not read the `text` argument of Clear, Reset and Times.
>  Returns whether this title kind uses the supplied text argument.

判断此标题类型是否使用传入的 `text`。宿主处理 Clear、Reset 和 Times 时会忽略该参数。

## bb63bfb2c1

>  An equipment slot. The numbering `actor_get_equipped_item` and `player_get_equipment`
>  use.

装备槽位。`actor_get_equipped_item` 和 `player_get_equipment` 用的编号。

## f68109341c

>  Converts a host ABI value to an equipment slot.
>
>  Returns `None` when the value is not recognized.

将宿主 ABI 值转换为装备槽。无法识别时返回 `None`。

## 4fed207bb9

>  A player ability bit. The index of `PIER_PACT_SET_ABILITY` and
>  `PIER_PACT_CAN_USE_ABILITY`.
>
>  The three carrying `Speed` are floating-point abilities and the rest are boolean.
>  Passing the wrong type raises no error and only has the value interpreted differently,
>  which is why [`Ability::is_float`] exists and
>  [`crate::game::player::Player::set_ability`] checks against it.

玩家能力位。对应 `PIER_PACT_SET_ABILITY` 和 `PIER_PACT_CAN_USE_ABILITY` 的索引。

三个带 `Speed` 的能力使用浮点值，其余使用布尔值。传入错误类型不会返回错误，只会被按另一种含义解释；因此 [`Ability::is_float`] 会检查类型，而 [`crate::game::player::Player::set_ability`] 会据此校验。

## a6297fd7c4

>  Returns whether this ability stores a floating-point value instead of a boolean.

判断此能力是否使用浮点值存储。其余能力使用布尔值。

## dd368b7194

>  The `TextPacketType` of `player_send_message_typed`.
>
>  The host falls back to `Raw` on an out-of-range value, so no fallback branch is needed
>  here. The variants carrying an author or parameters, Chat, Whisper and Translate, take
>  a single body string on the ABI, and the author field reaches the client empty.

`player_send_message_typed` 用的 `TextPacketType`。

超出范围的值，宿主会按 `Raw` 处理，所以这里不需要兜底的分支。带作者或参数的变体，即 Chat、Whisper 和 Translate，在 ABI 上只接收一个消息体字符串，作者字段到达客户端时是空的。

## 6a01285e54

>  The three title durations, in ticks.
>
>  All three are given together or not at all: the host refuses a half-specified
>  combination rather than guessing the rest for the caller, since half a set of durations
>  has no sensible default.

标题的三个时长，单位是刻。

三个要么一起给，要么都不给：只指定一部分的组合会被宿主拒绝，它不替调用方猜剩下的值，因为一半的时长没有合理的默认值。

## 9ca693d456

>  Creates a complete set of title timings, measured in game ticks.

创建以游戏刻计量的完整标题时间设置。

## c7358269de

>  Tells the engine which follow-up work a block write needs.
>
>  `NONE` is fastest and leaves the client unaware that the block changed, so a bulk fill
>  has to resynchronize afterwards, otherwise the player keeps seeing the old world until
>  that chunk is resent.

告诉引擎一次方块写入之后需要做哪些后续工作。

`NONE` 最快，但客户端不知道方块变了，所以批量填充之后必须重新同步，否则玩家会一直看到旧的世界，直到那个区块被重新发送。

## de82ac21cb

>  Returns the raw update flags passed to the host.

返回传给宿主的原始更新标志位。

## 81884d6d8d

>  A group of a player's own inputs, which the server can lock: see
>  [`crate::game::player::Player::set_input_lock`]. The engine's `ClientInputLockCategory`.

玩家自己的一组输入，服务器可以锁住它，见 [`crate::game::player::Player::set_input_lock`]。对应引擎的 `ClientInputLockCategory`。

## 448296e3ce

>  The value an ability bit can take. There is a boolean family and a floating-point
>  family, and [`Ability::is_float`] decides which applies.

能力位可以取的值。有布尔和浮点两类，由 [`Ability::is_float`] 决定用哪一类。

## c0c708f371

>  Converts the value to the floating-point representation passed through the ABI.

将值转换为通过 ABI 传递的浮点表示。

## a6e1d654a0

>  A block-cell coordinate as `(x, y, z)`, in world space.

世界空间中的整数方块坐标 `(x, y, z)`。

## 1d97e9f42b

>  An exact world-space coordinate as `(x, y, z)`, measured in blocks.

世界空间中的精确坐标 `(x, y, z)`，以方块为单位。

## e86b472e56

>  The local time, from `PIER_SYS_LOCAL_TIME`.

本地时间，取自 `PIER_SYS_LOCAL_TIME`。

## 5a24805182

>  One attribute of an entity as `Entity::attribute_info` reads it.

实体的一个属性，即 `Entity::attribute_info` 读到的内容。
