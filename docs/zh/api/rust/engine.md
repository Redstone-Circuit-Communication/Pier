# levilamina::game::engine · 引擎介入点

在服务端线程安装监听。同步引擎回调在发起调用的引擎线程执行，可使用回调借用的操作和线程安全的状态，其余游戏操作应调度到目标线程。本模块也提供整帧计时和可恢复的设置。

## 函数 {#functions}

### `game::engine::select_random_chunk` {#fn.select_random_chunk}

```rust
pub fn select_random_chunk(
    f: impl Fn(ChunkChoice<'_>) -> ChunkSelection + Send + Sync + 'static,
) -> Result<EngineHook>
```

在引擎选择随机区块时返回一个坐标、空结果或原版选择方式。

- 参数：
    - f : `impl Fn(ChunkChoice<'_>) -> ChunkSelection + Send + Sync + 'static,`
- 返回值类型：`Result<EngineHook>`

### `game::engine::on_random_ticks` {#fn.on_random_ticks}

```rust
pub fn on_random_ticks(
    f: impl Fn(RandomTickAccess<'_>) + Send + Sync + 'static,
) -> Result<EngineHook>
```

在刷怪回调完成后、随机刻读取方块前借用当前区块的存储。

- 参数：
    - f : `impl Fn(RandomTickAccess<'_>) + Send + Sync + 'static`
- 返回值类型：`Result<EngineHook>`

### `game::engine::park_chunks` {#fn.park_chunks}

```rust
pub fn park_chunks(
    f: impl Fn(PublishedChunk) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

暂存回调选中的发布队列条目，在区块加载和视图变化时重新检查。释放监听会将节点放回仍然存活的发布器。

- 参数：
    - f : `impl Fn(PublishedChunk) -> bool + Send + Sync + 'static,`
- 返回值类型：`Result<EngineHook>`

### `game::engine::select_packet_recipients` {#fn.select_packet_recipients}

```rust
pub fn select_packet_recipients(
    f: impl Fn(PacketRecipient) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

将原始数据包一次发送给选中的子客户端。遇到无法分类的玩家时使用原版广播。

- 参数：
    - f : `impl Fn(PacketRecipient) -> bool + Send + Sync + 'static,`
- 返回值类型：`Result<EngineHook>`

### `game::engine::use_player_snapshots` {#fn.use_player_snapshots}

```rust
pub fn use_player_snapshots(
    f: impl Fn(PlayerIteration) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

回调返回 true 时，引擎使用每次访问时都校验弱引用的玩家快照。

- 参数：
    - f : `impl Fn(PlayerIteration) -> bool + Send + Sync + 'static,`
- 返回值类型：`Result<EngineHook>`

### `game::engine::filter_waypoint_groups` {#fn.filter_waypoint_groups}

```rust
pub fn filter_waypoint_groups(
    f: impl Fn(WaypointGroup) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

返回 false 可跳过不必要的原版路标组更新。

- 参数：
    - f : `impl Fn(WaypointGroup) -> bool + Send + Sync + 'static,`
- 返回值类型：`Result<EngineHook>`

### `game::engine::show_locator_bar` {#fn.show_locator_bar}

```rust
pub fn show_locator_bar(
    f: impl Fn(LocatorBar) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

逐个玩家决定其他玩家是否出现在他的定位栏上。

规则 `playerWaypoints` 对整个服务器只有一个值。这里返回 `false`，就把其他玩家从这一个玩家的定位栏上去掉；返回 `true` 就放上去。脚本添加的路标不受影响。

- 参数：
    - f : `impl Fn(LocatorBar) -> bool + Send + Sync + 'static,`
- 返回值类型：`Result<EngineHook>`

### `game::engine::style_waypoints` {#fn.style_waypoints}

```rust
pub fn style_waypoints(
    f: impl Fn(WaypointView<'_>) -> WaypointStyle + Send + Sync + 'static,
) -> Result<EngineHook>
```

为每个正在更新的路标选择纹理和可见性。

- 参数：
    - f : `impl Fn(WaypointView<'_>) -> WaypointStyle + Send + Sync + 'static,`
- 返回值类型：`Result<EngineHook>`

### `game::engine::on_locator` {#fn.on_locator}

```rust
pub fn on_locator(
    f: impl Fn(LocatorEvent<'_>) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

返回 true 会跳过原版配对操作。回调显式执行过的操作只执行一次。

- 参数：
    - f : `impl Fn(LocatorEvent<'_>) -> bool + Send + Sync + 'static,`
- 返回值类型：`Result<EngineHook>`

### `game::engine::chunk_cache_limits` {#fn.chunk_cache_limits}

```rust
pub fn chunk_cache_limits() -> Result<ChunkCacheLimits>
```

读取当前引擎中的两种区块缓存容量。

- 返回值类型：`Result<ChunkCacheLimits>`

### `game::engine::worker_backlog` {#fn.worker_backlog}

```rust
pub fn worker_backlog() -> Result<Duration>
```

读取异步工作池的积压等待阈值。

- 返回值类型：`Result<Duration>`

### `game::engine::override_chunk_cache_limits` {#fn.override_chunk_cache_limits}

```rust
pub fn override_chunk_cache_limits(limits: ChunkCacheLimits) -> Result<SettingOverride>
```

在守卫释放前，将两种区块缓存的条目上限设为指定正整数。

- 参数：
    - limits : `ChunkCacheLimits`
- 返回值类型：`Result<SettingOverride>`

### `game::engine::override_worker_backlog` {#fn.override_worker_backlog}

```rust
pub fn override_worker_backlog(wait: Duration) -> Result<SettingOverride>
```

在守卫释放前设置异步工作池的等待阈值，可设为零。

- 参数：
    - wait : `Duration`
- 返回值类型：`Result<SettingOverride>`

### `game::engine::map_trackers` {#fn.map_trackers}

```rust
pub fn map_trackers() -> Result<Vec<MapTracker>>
```

列出存档地图中的实体追踪器。没有记录时返回空列表。

- 返回值类型：`Result<Vec<MapTracker>>`

### `game::engine::remove_map_trackers` {#fn.remove_map_trackers}

```rust
pub fn remove_map_trackers(actor: i64, map: Option<i64>) -> Result<u64>
```

移除指定实体在给定地图上的追踪器。地图为 None 时遍历所有地图。

- 参数：
    - actor : `i64`
    - map : `Option<i64>`
- 返回值类型：`Result<u64>`

### `game::engine::filter_pushes` {#fn.filter_pushes}

```rust
pub fn filter_pushes(f: impl Fn(Push) -> bool + Send + Sync + 'static) -> Result<EngineHook>
```

过滤向量和实体两种推挤。返回 true 允许引擎继续执行。

- 参数：
    - f : `impl Fn(Push) -> bool + Send + Sync + 'static`
- 返回值类型：`Result<EngineHook>`

### `game::engine::visibility_cache` {#fn.visibility_cache}

```rust
pub fn visibility_cache(
    lookup: impl Fn(Visibility) -> Option<f32> + Send + Sync + 'static,
    record: impl Fn(Visibility, f32) + Send + Sync + 'static,
) -> Result<EngineHook>
```

在射线计算前查询可见比例缓存，未命中时记录原版结果。返回 None 或零到一以外的数值会执行原版计算。

- 参数：
    - lookup : `impl Fn(Visibility) -> Option<f32> + Send + Sync + 'static, record: impl Fn(Visibility`
    - f32) + Send + Sync + 'static, : ``
- 返回值类型：`Result<EngineHook>`

### `game::engine::retain_circuit_links` {#fn.retain_circuit_links}

```rust
pub fn retain_circuit_links(
    f: impl Fn(CircuitLink) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

在待更新电路的关联表中保留回调返回 true 的条目。

- 参数：
    - f : `impl Fn(CircuitLink) -> bool + Send + Sync + 'static,`
- 返回值类型：`Result<EngineHook>`

### `game::engine::batch_network_updates` {#fn.batch_network_updates}

```rust
pub fn batch_network_updates(
    f: impl Fn(u64) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

返回 true 将该排序策略的更新延迟到最外层玩家网络批次末尾。每个延迟策略执行一次，批次外仍在原时机执行。

- 参数：
    - f : `impl Fn(u64) -> bool + Send + Sync + 'static,`
- 返回值类型：`Result<EngineHook>`

### `game::engine::on_frame` {#fn.on_frame}

```rust
pub fn on_frame(f: impl Fn(FrameBoundary) + Send + Sync + 'static) -> Result<EngineHook>
```

观察整个服务端帧，包括世界刻之前、多个世界刻之间以及最后一刻之后的工作。

- 参数：
    - f : `impl Fn(FrameBoundary) + Send + Sync + 'static`
- 返回值类型：`Result<EngineHook>`

## `LocatorPair` {#LocatorPair}

```rust
pub struct LocatorPair<'a>(/* private */);
```

一次原生定位配对操作，可借用单独的已发送位置记录。

### `LocatorPair::sender` {#LocatorPair.sender}

```rust
pub fn sender(&self) -> u64
```

拥有这些配对缓存的发送器标识。

- 返回值类型：`u64`

### `LocatorPair::players` {#LocatorPair.players}

```rust
pub fn players(&self) -> (i64, i64)
```

依次返回观察者和被观察实体的 ID。

- 返回值类型：`(i64, i64)`

### `LocatorPair::dimensions` {#LocatorPair.dimensions}

```rust
pub fn dimensions(&self) -> (i32, Option<i32>)
```

观察者和被观察者所在的维度。缺少被观察者记录时第二项为空。

- 返回值类型：`(i32, Option<i32>)`

### `LocatorPair::spectator` {#LocatorPair.spectator}

```rust
pub fn spectator(&self) -> Option<bool>
```

返回被观察者的旁观状态。缺少记录时为空。

- 返回值类型：`Option<bool>`

### `LocatorPair::has_position` {#LocatorPair.has_position}

```rust
pub fn has_position(&self) -> bool
```

被观察者记录是否含有当前位置。

- 返回值类型：`bool`

### `LocatorPair::should_send` {#LocatorPair.should_send}

```rust
pub fn should_send(&self, previous: SentLocation) -> bool
```

按给定的上一条记录，询问引擎是否需要发送位置更新。

- 参数：
    - previous : `SentLocation`
- 返回值类型：`bool`

### `LocatorPair::run` {#LocatorPair.run}

```rust
pub fn run(self, previous: SentLocation) -> Option<SentLocation>
```

执行一次原版操作并返回隔离窗口中的新记录。

- 参数：
    - previous : `SentLocation`
- 返回值类型：`Option<SentLocation>`

## `ChunkChoice` {#ChunkChoice}

```rust
pub struct ChunkChoice<'a>(/* private */);
```

借用一次查找所用的区块源和原生随机生成器。

### `ChunkChoice::source` {#ChunkChoice.source}

```rust
pub fn source(&self) -> u64
```

区块源的标识。世界关闭时应清除缓存的标识。

- 返回值类型：`u64`

### `ChunkChoice::len` {#ChunkChoice.len}

```rust
pub fn len(&self) -> usize
```

当前区块映射的键数。

- 返回值类型：`usize`

### `ChunkChoice::is_empty` {#ChunkChoice.is_empty}

```rust
pub fn is_empty(&self) -> bool
```

当前区块映射是否为空。

- 返回值类型：`bool`

### `ChunkChoice::random_index` {#ChunkChoice.random_index}

```rust
pub fn random_index(&self) -> Option<usize>
```

用原生随机生成器抽取索引。空映射不会消耗随机数。

- 返回值类型：`Option<usize>`

### `ChunkChoice::positions` {#ChunkChoice.positions}

```rust
pub fn positions(&self) -> Vec<ChunkPosition>
```

复制当前坐标键，不持有原生区块引用。

- 返回值类型：`Vec<ChunkPosition>`

## `RandomTickAccess` {#RandomTickAccess}

```rust
pub struct RandomTickAccess<'a>(/* private */);
```

随机刻循环使用的种子、垂直范围，以及针对本区块的预取操作。

### `RandomTickAccess::seed` {#RandomTickAccess.seed}

```rust
pub fn seed(&self) -> u32
```

读取当前种子，保持引擎生成器的位置。

- 返回值类型：`u32`

### `RandomTickAccess::layers` {#RandomTickAccess.layers}

```rust
pub fn layers(&self) -> u32
```

从底部到最高非空层的子区块数。

- 返回值类型：`u32`

### `RandomTickAccess::speed` {#RandomTickAccess.speed}

```rust
pub fn speed(&self) -> u32
```

当前正值随机刻速度。

- 返回值类型：`u32`

### `RandomTickAccess::prefetch` {#RandomTickAccess.prefetch}

```rust
pub fn prefetch(&self, positions: &[(u32, u16)])
```

预取最多 256 组子区块和局部索引。跳过越界索引。

- 参数：
    - positions : `&[(u32, u16)]`

## `WaypointView` {#WaypointView}

```rust
pub struct WaypointView<'a>(/* private */);
```

在样式回调中借用当前路标及其原生纹理区间。

### `WaypointView::viewer` {#WaypointView.viewer}

```rust
pub fn viewer(&self) -> i64
```

观察者的玩家 ID。

- 返回值类型：`i64`

### `WaypointView::distance` {#WaypointView.distance}

```rust
pub fn distance(&self) -> f32
```

观察者到路标的距离。

- 返回值类型：`f32`

### `WaypointView::visible` {#WaypointView.visible}

```rust
pub fn visible(&self) -> bool
```

引擎为该观察者计算的路标可见性。

- 返回值类型：`bool`

### `WaypointView::textures` {#WaypointView.textures}

```rust
pub fn textures(&self) -> impl ExactSizeIterator<Item = TextureBand> + '_
```

按原版选择顺序遍历纹理区间。

- 返回值类型：`impl ExactSizeIterator<Item = TextureBand> + '_`

## `EngineHook` {#EngineHook}

```rust
pub struct EngineHook {
    // private fields
}
```

持有一个引擎介入点。释放后恢复原版行为。

- 实现的 trait：`Drop`

### `EngineHook::close` {#EngineHook.close}

```rust
pub fn close(mut self) -> Result<()>
```

释放注册。已开始的回调可以执行完毕。

- 返回值类型：`Result<()>`

## `SettingOverride` {#SettingOverride}

```rust
pub struct SettingOverride {
    // private fields
}
```

独占一项引擎设置，释放时恢复之前的值。

- 实现的 trait：`Drop`

### `SettingOverride::restore` {#SettingOverride.restore}

```rust
pub fn restore(mut self) -> Result<()>
```

恢复设置。如果有其他写入者改动了它，或工作池已消失，则返回错误。

- 返回值类型：`Result<()>`

## `ChunkPosition` {#ChunkPosition}

```rust
pub struct ChunkPosition {
    /// East-west coordinate in chunks.
    pub x: i32,
    /// North-south coordinate in chunks.
    pub z: i32,
}
```

区块源所在维度中的水平区块坐标。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`、`Eq`、`Hash`、`From`

## `ChunkSelection` {#ChunkSelection}

```rust
pub enum ChunkSelection {
        /// Execute the native lookup.
        Native,
        /// Return no chunk.
        Empty,
        /// Resolve this position against the live source and require a loaded chunk.
        Loaded(ChunkPosition),
}
```

引擎随机区块查找应返回的结果。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`、`Eq`

## `ChunkReadiness` {#ChunkReadiness}

```rust
pub enum ChunkReadiness {
        /// Not in the current view source.
        Outside,
        /// Present but still loading.
        Loading,
        /// Ready to send.
        Ready,
}
```

发布队列中的区块在玩家视图中的可用状态。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`、`Eq`

## `PublishedChunk` {#PublishedChunk}

```rust
pub struct PublishedChunk {
    /// Player whose publisher owns the entry.
    pub player: i64,
    /// Current view center.
    pub center: ChunkPosition,
    /// Queued chunk position.
    pub position: ChunkPosition,
    /// Player dimension.
    pub dimension: i32,
    /// Queue entry dimension.
    pub chunk_dimension: i32,
    /// Current view radius in chunks.
    pub radius: u32,
    /// Availability in the live view source.
    pub state: ChunkReadiness,
    /// Whether the queue node is already parked.
    pub parked: bool,
    /// Whether the publisher center or radius changed.
    pub view_changed: bool,
    /// Whether this entry overrides biome data.
    pub biome_override: bool,
}
```

发布器正在检查是否应暂存或恢复的一条队列记录。

- 实现的 trait：`Clone`、`Copy`、`Debug`

## `PacketRecipient` {#PacketRecipient}

```rust
pub struct PacketRecipient {
    /// Entity being broadcast.
    pub actor: i64,
    /// Candidate player.
    pub player: i64,
    /// Dimension of the broadcast.
    pub dimension: i32,
    /// Engine packet ID.
    pub packet_id: i32,
    /// Subclient index on this connection.
    pub subclient: u32,
    /// Whether the recipient is the broadcast entity.
    pub is_actor: bool,
    /// Whether the player tracks the entity as nearby.
    pub tracking: bool,
}
```

某实体广播的一个候选子客户端。原调用明确排除的玩家不会进入回调。

- 实现的 trait：`Clone`、`Copy`、`Debug`

## `PlayerIteration` {#PlayerIteration}

```rust
pub enum PlayerIteration {
        /// Count active players across dimensions.
        Count,
        /// Visit players belonging to this dimension.
        Dimension(i32),
}
```

引擎请求统计活跃玩家，或遍历某维度的玩家。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`、`Eq`

## `WaypointGroup` {#WaypointGroup}

```rust
pub struct WaypointGroup {
    /// Player viewing the group.
    pub viewer: i64,
    /// Whether a group exists and the bar's enabled state is unchanged.
    pub unchanged: bool,
    /// Whether that unchanged group is missing a live player.
    pub missing_player: bool,
}
```

原版定位栏对玩家路标组的一次检查。

- 实现的 trait：`Clone`、`Copy`、`Debug`

## `LocatorBar` {#LocatorBar}

```rust
pub struct LocatorBar {
    /// Player whose bar it is.
    pub viewer: i64,
    /// Dimension that player is in.
    pub dimension: i32,
    /// Whether the rule `playerWaypoints` puts the other players on it.
    pub shown: bool,
}
```

一个玩家的定位栏，在引擎把其他玩家放上去之前。

- 实现的 trait：`Clone`、`Copy`、`Debug`

## `TextureBand` {#TextureBand}

```rust
pub struct TextureBand {
    /// Inclusive lower distance.
    pub lower: i32,
    /// Exclusive upper distance, if bounded.
    pub upper: Option<i32>,
    /// Texture's icon width and height.
    pub size: [f32; 2],
}
```

路标的一个纹理距离区间，上界不包含在区间内。

- 实现的 trait：`Clone`、`Copy`、`Debug`

## `WaypointStyle` {#WaypointStyle}

```rust
pub enum WaypointStyle {
        /// Use the original update.
        Native,
        /// Clear the current texture and apply this visibility.
        Clear(bool),
        /// Select a texture by index and apply this visibility.
        Select(usize, bool),
}
```

纹理及可见性的选择。宿主只标记实际改变的字段。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`、`Eq`

## `SentLocation` {#SentLocation}

```rust
pub enum SentLocation {
        /// No record exists.
        Absent,
        /// A record without a position exists.
        Hidden,
        /// The last position sent.
        Position([f32; 3]),
}
```

指定观察者与被观察者之间记录的上一次位置。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`

## `LocatorEvent` {#LocatorEvent}

```rust
pub enum LocatorEvent<'a> {
        /// Checks movement and may send a new position.
        Check(LocatorPair<'a>),
        /// Hides a single observed player.
        Hide(LocatorPair<'a>),
        /// All hide actions finished; discard this sender's cache.
        Reset(u64),
        /// A gameplay user left this sender: (sender, actor ID).
        Removed(u64, i64),
}
```

定位发送器的玩家配对与生命周期通知。

## `ChunkCacheLimits` {#ChunkCacheLimits}

```rust
pub struct ChunkCacheLimits {
    /// Maximum number of chunk blending entries.
    pub blending: u32,
    /// Maximum number of chunk existence entries.
    pub existence: u32,
}
```

专用服务器上两种区块缓存的条目上限。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`、`Eq`

## `MapTracker` {#MapTracker}

```rust
pub struct MapTracker {
    /// Saved map ID.
    pub map: i64,
    /// Actor ID in the map tracker.
    pub actor: i64,
}
```

一个存档地图标识及其追踪的实体。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`、`Eq`

## `Push` {#Push}

```rust
pub enum Push {
        /// A vector impulse applied to the owner.
        Vector {
            /// Actor receiving the impulse.
            owner: i64,
            /// Whether the owner is a player.
            player: bool,
            /// Applied x, y and z velocity.
            delta: [f32; 3],
        },
        /// A collision between two actors.
        Collision {
            /// Actor initiating the collision.
            owner: i64,
            /// Other actor in the collision.
            other: i64,
            /// Whether either actor is a player.
            involves_player: bool,
            /// Whether only the owner receives the push.
            self_only: bool,
        },
}
```

原生推挤的两个重载。实体 ID 同时适用于生物与玩家。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`

## `Visibility` {#Visibility}

```rust
pub struct Visibility {
    /// Dimension containing the block source.
    pub dimension: i32,
    /// Center of the exposure rays.
    pub center: [f32; 3],
    /// Minimum corner of the target bounds.
    pub min: [f32; 3],
    /// Maximum corner of the target bounds.
    pub max: [f32; 3],
}
```

原生可见比例查询的坐标和包围盒。

- 实现的 trait：`Debug`、`Clone`、`Copy`、`PartialEq`

## `CircuitLink` {#CircuitLink}

```rust
pub struct CircuitLink {
    /// Pending component position.
    pub source: [i32; 3],
    /// Associated component position.
    pub target: [i32; 3],
    /// Whether the target is registered in the graph.
    pub present: bool,
    /// Whether the target is about to be added.
    pub pending_add: bool,
}
```

处理待更新电路时访问的一条组件关联。

- 实现的 trait：`Clone`、`Copy`、`Debug`

## `FramePhase` {#FramePhase}

```rust
pub enum FramePhase {
        /// The server update has started.
        Begin,
        /// A world tick is about to run.
        TickBegin,
        /// A world tick has returned.
        TickEnd,
        /// All work inside the update is complete.
        End,
}
```

一次服务端 Minecraft 更新中的边界，包括追赶进度时执行的世界刻。

- 实现的 trait：`Clone`、`Copy`、`Debug`、`PartialEq`、`Eq`

## `FrameBoundary` {#FrameBoundary}

```rust
pub struct FrameBoundary {
    /// Identifies one update, including nested ticks.
    pub frame: u64,
    /// Position inside the update.
    pub phase: FramePhase,
    /// Elapsed time since an unspecified monotonic clock origin.
    pub time: Duration,
}
```

服务端更新的标识、阶段及单调时间戳。

- 实现的 trait：`Clone`、`Copy`、`Debug`
