# levilamina::game::engine

Synchronous engine decisions, frame timing, and reversible server settings.
Install listeners on the server thread. A callback runs on the engine thread that made the
call: use its borrowed operations and thread-safe state, and schedule other game work.

## Functions {#functions}

### `game::engine::select_random_chunk` {#fn.select_random_chunk}

```rust
pub fn select_random_chunk(
    f: impl Fn(ChunkChoice<'_>) -> ChunkSelection + Send + Sync + 'static,
) -> Result<EngineHook>
```

Selects a position, an empty result or native behavior at the engine lookup site.

- Parameters:
    - f : `impl Fn(ChunkChoice<'_>) -> ChunkSelection + Send + Sync + 'static,`
- Return type: `Result<EngineHook>`

### `game::engine::on_random_ticks` {#fn.on_random_ticks}

```rust
pub fn on_random_ticks(
    f: impl Fn(RandomTickAccess<'_>) + Send + Sync + 'static,
) -> Result<EngineHook>
```

Borrows the chunk's storage after spawning and before its random tick reads.

- Parameters:
    - f : `impl Fn(RandomTickAccess<'_>) + Send + Sync + 'static`
- Return type: `Result<EngineHook>`

### `game::engine::park_chunks` {#fn.park_chunks}

```rust
pub fn park_chunks(
    f: impl Fn(PublishedChunk) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

Parks matching queue entries and rechecks them on chunk loads and view changes.
Releasing the hook restores parked entries to surviving publishers.

- Parameters:
    - f : `impl Fn(PublishedChunk) -> bool + Send + Sync + 'static,`
- Return type: `Result<EngineHook>`

### `game::engine::select_packet_recipients` {#fn.select_packet_recipients}

```rust
pub fn select_packet_recipients(
    f: impl Fn(PacketRecipient) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

Sends the original packet once to the selected subclients. Unclassifiable players use native routing.

- Parameters:
    - f : `impl Fn(PacketRecipient) -> bool + Send + Sync + 'static,`
- Return type: `Result<EngineHook>`

### `game::engine::use_player_snapshots` {#fn.use_player_snapshots}

```rust
pub fn use_player_snapshots(
    f: impl Fn(PlayerIteration) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

Selects validated weak-player snapshots for engine callers when the callback returns true.

- Parameters:
    - f : `impl Fn(PlayerIteration) -> bool + Send + Sync + 'static,`
- Return type: `Result<EngineHook>`

### `game::engine::filter_waypoint_groups` {#fn.filter_waypoint_groups}

```rust
pub fn filter_waypoint_groups(
    f: impl Fn(WaypointGroup) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

Return false to skip an unnecessary native waypoint group update.

- Parameters:
    - f : `impl Fn(WaypointGroup) -> bool + Send + Sync + 'static,`
- Return type: `Result<EngineHook>`

### `game::engine::show_locator_bar` {#fn.show_locator_bar}

```rust
pub fn show_locator_bar(
    f: impl Fn(LocatorBar) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

Answers for each player whether the others are on their locator bar.

The rule `playerWaypoints` is one for the whole server. Returning `false` here takes the
other players off this one bar, and `true` puts them on it. Waypoints a script added stay.

- Parameters:
    - f : `impl Fn(LocatorBar) -> bool + Send + Sync + 'static,`
- Return type: `Result<EngineHook>`

### `game::engine::style_waypoints` {#fn.style_waypoints}

```rust
pub fn style_waypoints(
    f: impl Fn(WaypointView<'_>) -> WaypointStyle + Send + Sync + 'static,
) -> Result<EngineHook>
```

Selects the texture and visibility of each updated waypoint.

- Parameters:
    - f : `impl Fn(WaypointView<'_>) -> WaypointStyle + Send + Sync + 'static,`
- Return type: `Result<EngineHook>`

### `game::engine::on_locator` {#fn.on_locator}

```rust
pub fn on_locator(
    f: impl Fn(LocatorEvent<'_>) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

Return true to suppress a native pair action. An explicitly run action is never run twice.

- Parameters:
    - f : `impl Fn(LocatorEvent<'_>) -> bool + Send + Sync + 'static,`
- Return type: `Result<EngineHook>`

### `game::engine::chunk_cache_limits` {#fn.chunk_cache_limits}

```rust
pub fn chunk_cache_limits() -> Result<ChunkCacheLimits>
```

Reads both entry limits from this engine build.

- Return type: `Result<ChunkCacheLimits>`

### `game::engine::worker_backlog` {#fn.worker_backlog}

```rust
pub fn worker_backlog() -> Result<Duration>
```

Reads the async worker pool's current backlog threshold.

- Return type: `Result<Duration>`

### `game::engine::override_chunk_cache_limits` {#fn.override_chunk_cache_limits}

```rust
pub fn override_chunk_cache_limits(limits: ChunkCacheLimits) -> Result<SettingOverride>
```

Applies positive entry limits to both chunk caches until the guard is released.

- Parameters:
    - limits : `ChunkCacheLimits`
- Return type: `Result<SettingOverride>`

### `game::engine::override_worker_backlog` {#fn.override_worker_backlog}

```rust
pub fn override_worker_backlog(wait: Duration) -> Result<SettingOverride>
```

Sets the async worker backlog threshold until the guard is released. Zero is valid.

- Parameters:
    - wait : `Duration`
- Return type: `Result<SettingOverride>`

### `game::engine::map_trackers` {#fn.map_trackers}

```rust
pub fn map_trackers() -> Result<Vec<MapTracker>>
```

Lists entity trackers across saved maps; an empty world returns an empty list.

- Return type: `Result<Vec<MapTracker>>`

### `game::engine::remove_map_trackers` {#fn.remove_map_trackers}

```rust
pub fn remove_map_trackers(actor: i64, map: Option<i64>) -> Result<u64>
```

Removes this actor's trackers from one map, or from all maps when map is None.

- Parameters:
    - actor : `i64`
    - map : `Option<i64>`
- Return type: `Result<u64>`

### `game::engine::filter_pushes` {#fn.filter_pushes}

```rust
pub fn filter_pushes(f: impl Fn(Push) -> bool + Send + Sync + 'static) -> Result<EngineHook>
```

Filters both push overloads. Return true to run the engine implementation.

- Parameters:
    - f : `impl Fn(Push) -> bool + Send + Sync + 'static`
- Return type: `Result<EngineHook>`

### `game::engine::visibility_cache` {#fn.visibility_cache}

```rust
pub fn visibility_cache(
    lookup: impl Fn(Visibility) -> Option<f32> + Send + Sync + 'static,
    record: impl Fn(Visibility, f32) + Send + Sync + 'static,
) -> Result<EngineHook>
```

Looks up a visibility fraction before ray tracing and records the answer on a miss.
Return None for native evaluation. Fractions outside zero through one are ignored.

- Parameters:
    - lookup : `impl Fn(Visibility) -> Option<f32> + Send + Sync + 'static, record: impl Fn(Visibility`
    - f32) + Send + Sync + 'static, : ``
- Return type: `Result<EngineHook>`

### `game::engine::retain_circuit_links` {#fn.retain_circuit_links}

```rust
pub fn retain_circuit_links(
    f: impl Fn(CircuitLink) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

Retains the circuit associations for which the callback returns true.

- Parameters:
    - f : `impl Fn(CircuitLink) -> bool + Send + Sync + 'static,`
- Return type: `Result<EngineHook>`

### `game::engine::batch_network_updates` {#fn.batch_network_updates}

```rust
pub fn batch_network_updates(
    f: impl Fn(u64) -> bool + Send + Sync + 'static,
) -> Result<EngineHook>
```

Returns true to defer a policy update to the end of the outer player network batch.
Each deferred policy runs once; calls outside the batch retain their original timing.

- Parameters:
    - f : `impl Fn(u64) -> bool + Send + Sync + 'static,`
- Return type: `Result<EngineHook>`

### `game::engine::on_frame` {#fn.on_frame}

```rust
pub fn on_frame(f: impl Fn(FrameBoundary) + Send + Sync + 'static) -> Result<EngineHook>
```

Observes whole server frames, including work before, between and after world ticks.

- Parameters:
    - f : `impl Fn(FrameBoundary) + Send + Sync + 'static`
- Return type: `Result<EngineHook>`

## `LocatorPair` {#LocatorPair}

```rust
pub struct LocatorPair<'a>(/* private */);
```

A native pair action with an optional isolated sent-position entry.

### `LocatorPair::sender` {#LocatorPair.sender}

```rust
pub fn sender(&self) -> u64
```

Identity of the sender that owns these cached pairs.

- Return type: `u64`

### `LocatorPair::players` {#LocatorPair.players}

```rust
pub fn players(&self) -> (i64, i64)
```

Viewer and observed actor IDs, in that order.

- Return type: `(i64, i64)`

### `LocatorPair::dimensions` {#LocatorPair.dimensions}

```rust
pub fn dimensions(&self) -> (i32, Option<i32>)
```

Viewer and observed dimensions. The second is absent without observed data.

- Return type: `(i32, Option<i32>)`

### `LocatorPair::spectator` {#LocatorPair.spectator}

```rust
pub fn spectator(&self) -> Option<bool>
```

Whether the observed player is a spectator, if its record exists.

- Return type: `Option<bool>`

### `LocatorPair::has_position` {#LocatorPair.has_position}

```rust
pub fn has_position(&self) -> bool
```

Whether the observed record contains a current position.

- Return type: `bool`

### `LocatorPair::should_send` {#LocatorPair.should_send}

```rust
pub fn should_send(&self, previous: SentLocation) -> bool
```

Whether the engine would send a position for the supplied previous entry.

- Parameters:
    - previous : `SentLocation`
- Return type: `bool`

### `LocatorPair::run` {#LocatorPair.run}

```rust
pub fn run(self, previous: SentLocation) -> Option<SentLocation>
```

Runs the native action once and returns its updated isolated record.

- Parameters:
    - previous : `SentLocation`
- Return type: `Option<SentLocation>`

## `ChunkChoice` {#ChunkChoice}

```rust
pub struct ChunkChoice<'a>(/* private */);
```

A chunk source and its random generator, borrowed for one lookup.

### `ChunkChoice::source` {#ChunkChoice.source}

```rust
pub fn source(&self) -> u64
```

Source identity. Discard cached identities when the level closes.

- Return type: `u64`

### `ChunkChoice::len` {#ChunkChoice.len}

```rust
pub fn len(&self) -> usize
```

Number of keys in the live map.

- Return type: `usize`

### `ChunkChoice::is_empty` {#ChunkChoice.is_empty}

```rust
pub fn is_empty(&self) -> bool
```

Whether the source contains no keys.

- Return type: `bool`

### `ChunkChoice::random_index` {#ChunkChoice.random_index}

```rust
pub fn random_index(&self) -> Option<usize>
```

Draws an index from the engine's random generator; an empty map consumes nothing.

- Return type: `Option<usize>`

### `ChunkChoice::positions` {#ChunkChoice.positions}

```rust
pub fn positions(&self) -> Vec<ChunkPosition>
```

Copies the live key set, without retaining native chunk references.

- Return type: `Vec<ChunkPosition>`

## `RandomTickAccess` {#RandomTickAccess}

```rust
pub struct RandomTickAccess<'a>(/* private */);
```

The random tick loop's seed, vertical extent, and prefetch operation for one chunk.

### `RandomTickAccess::seed` {#RandomTickAccess.seed}

```rust
pub fn seed(&self) -> u32
```

Current seed. Reading it does not advance the engine generator.

- Return type: `u32`

### `RandomTickAccess::layers` {#RandomTickAccess.layers}

```rust
pub fn layers(&self) -> u32
```

Number of subchunks through the highest nonempty layer.

- Return type: `u32`

### `RandomTickAccess::speed` {#RandomTickAccess.speed}

```rust
pub fn speed(&self) -> u32
```

Current positive random tick speed.

- Return type: `u32`

### `RandomTickAccess::prefetch` {#RandomTickAccess.prefetch}

```rust
pub fn prefetch(&self, positions: &[(u32, u16)])
```

Prefetches up to 256 (subchunk, local index) pairs; invalid indices are skipped.

- Parameters:
    - positions : `&[(u32, u16)]`

## `WaypointView` {#WaypointView}

```rust
pub struct WaypointView<'a>(/* private */);
```

A waypoint and its engine texture bands, borrowed during the style callback.

### `WaypointView::viewer` {#WaypointView.viewer}

```rust
pub fn viewer(&self) -> i64
```

ID of the viewing player.

- Return type: `i64`

### `WaypointView::distance` {#WaypointView.distance}

```rust
pub fn distance(&self) -> f32
```

Distance from the viewer to the waypoint.

- Return type: `f32`

### `WaypointView::visible` {#WaypointView.visible}

```rust
pub fn visible(&self) -> bool
```

Engine-calculated visibility for this viewer.

- Return type: `bool`

### `WaypointView::textures` {#WaypointView.textures}

```rust
pub fn textures(&self) -> impl ExactSizeIterator<Item = TextureBand> + '_
```

Iterates bands in native selection order.

- Return type: `impl ExactSizeIterator<Item = TextureBand> + '_`

## `EngineHook` {#EngineHook}

```rust
pub struct EngineHook {
    // private fields
}
```

Owns one interception point. Release it to resume native behavior.

- Implements: `Drop`

### `EngineHook::close` {#EngineHook.close}

```rust
pub fn close(mut self) -> Result<()>
```

Releases the registration. A callback already in progress may finish.

- Return type: `Result<()>`

## `SettingOverride` {#SettingOverride}

```rust
pub struct SettingOverride {
    // private fields
}
```

Holds one exclusive engine setting and restores its previous value when released.

- Implements: `Drop`

### `SettingOverride::restore` {#SettingOverride.restore}

```rust
pub fn restore(mut self) -> Result<()>
```

Restores the owned setting. Fails if another writer changed it or the pool disappeared.

- Return type: `Result<()>`

## `ChunkPosition` {#ChunkPosition}

```rust
pub struct ChunkPosition {
    /// East-west coordinate in chunks.
    pub x: i32,
    /// North-south coordinate in chunks.
    pub z: i32,
}
```

A horizontal chunk position in the source dimension.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`, `Eq`, `Hash`, `From`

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

What the engine should return from its random chunk lookup.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`, `Eq`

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

Current availability of a published chunk in the player's view source.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`, `Eq`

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

One publisher queue entry considered for parking or restoration.

- Implements: `Clone`, `Copy`, `Debug`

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

One candidate subclient for an entity packet broadcast. The excluded player is never offered.

- Implements: `Clone`, `Copy`, `Debug`

## `PlayerIteration` {#PlayerIteration}

```rust
pub enum PlayerIteration {
        /// Count active players across dimensions.
        Count,
        /// Visit players belonging to this dimension.
        Dimension(i32),
}
```

A request from the engine to count active players or visit players in one dimension.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`, `Eq`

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

A check of the vanilla locator bar's player waypoint group.

- Implements: `Clone`, `Copy`, `Debug`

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

One player's locator bar, before the engine puts the other players on it.

- Implements: `Clone`, `Copy`, `Debug`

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

A waypoint texture band; the upper distance is exclusive.

- Implements: `Clone`, `Copy`, `Debug`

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

A texture choice and visibility override. The host dirties changed fields only.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`, `Eq`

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

Previous position recorded for a particular viewer and observed player.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`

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

The pair and lifecycle notifications of a locator sender.

## `ChunkCacheLimits` {#ChunkCacheLimits}

```rust
pub struct ChunkCacheLimits {
    /// Maximum number of chunk blending entries.
    pub blending: u32,
    /// Maximum number of chunk existence entries.
    pub existence: u32,
}
```

The two entry limits used by the dedicated server's chunk caches.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`, `Eq`

## `MapTracker` {#MapTracker}

```rust
pub struct MapTracker {
    /// Saved map ID.
    pub map: i64,
    /// Actor ID in the map tracker.
    pub actor: i64,
}
```

One saved map and its tracked actor.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`, `Eq`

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

The two native push overloads. Actor IDs are valid for mobs as well as players.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`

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

Coordinates and bounds of one native exposure query.

- Implements: `Debug`, `Clone`, `Copy`, `PartialEq`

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

An association visited for a pending circuit update.

- Implements: `Clone`, `Copy`, `Debug`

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

A boundary inside one server Minecraft update, including catch-up ticks.

- Implements: `Clone`, `Copy`, `Debug`, `PartialEq`, `Eq`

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

The identity, boundary and monotonic timestamp of a server update.

- Implements: `Clone`, `Copy`, `Debug`
