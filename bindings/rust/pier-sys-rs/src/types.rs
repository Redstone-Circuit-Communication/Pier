//! The fundamental types and callback signatures of the contract, one by one against
//! `sdk/abi.h`.
//!
//! This layer wraps nothing: no `Drop`, no `From`, no lifetimes. Its whole job is to make
//! the Rust side see the same shape byte for byte as the C side. The safe wrapper is the
//! `pier-rs` layer, whose crate name is `levilamina`.
//!
//! The reason for two layers is not tidiness: every declaration here has to match
//! `abi.h` word for word, and a machine does the matching, in `sys-mirrors-abi`. Once
//! something like a convenient `impl Display` slips in here, the comparison first has to
//! tell contract from convenience, and there is no reliable machine criterion for that.

use core::ffi::c_void;

/// A UTF-8 string view. NUL termination is not guaranteed and the length is the only
/// bound.
///
/// It matches `typedef struct PierStr { const char* ptr; size_t len; }` in `abi.h`. An
/// alias for `std::string_view` here would make a C ABI depend on MSVC standard library
/// layout details and would need a runtime self-check to atone for it. The layout is
/// defined by this declaration itself, which is why no self-check is needed: a layout
/// defined by a declaration does not need the declaration verified.
///
/// Ownership follows contract §3: whoever produces frees, a receiver reads only during
/// the callback, and anything kept must be copied.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct PierStr {
    pub ptr: *const core::ffi::c_char,
    pub len: usize,
}

impl PierStr {
    /// The empty string, as a null `ptr` with `len == 0`. The host turns a view into a
    /// `std::string_view` of `{ptr, len}`, which is valid for that pair, and going through
    /// this one constant keeps empty to a single representation.
    pub const EMPTY: Self = Self {
        ptr: core::ptr::null(),
        len: 0,
    };

    /// Borrows a view from a Rust string.
    ///
    /// The view does not hold the borrow: `s` has to outlive the host's reading of it, and
    /// nothing in the type enforces that. The pier-rs wrappers do this correctly; a caller
    /// of this function takes on the duty itself.
    #[inline]
    pub fn borrow(s: &str) -> Self {
        Self {
            ptr: s.as_ptr() as *const core::ffi::c_char,
            len: s.len(),
        }
    }
}

/// A handle to a mod instance managed by the host, opaque to the mod.
pub type PierModHandle = *mut c_void;
/// An event listener handle.
pub type PierListenerHandle = *mut c_void;
/// The runtime id of an actor.
pub type PierActorId = i64;
/// A KvDb handle.
pub type PierKvDbHandle = *mut c_void;
/// A packet hook handle.
pub type PierPacketHookHandle = *mut c_void;
/// A client hotkey handle.
pub type PierKeyHandle = *mut c_void;
/// A hotkey action code, such as press or release.
pub type PierKeyAction = i32;
/// The focus impact of a hotkey.
pub type PierFocusImpact = i32;

/// Position, stacking order and input flags of a client image.
#[repr(C)]
#[derive(Debug, Clone, Copy)]
pub struct PierSurfaceLayout {
    pub x: f32,
    pub y: f32,
    pub width: f32,
    pub height: f32,
    pub layer: i32,
    pub flags: u32,
}

/// A top-down image borrowed for the duration of `client_surface_present`.
#[repr(C)]
#[derive(Debug, Clone, Copy)]
pub struct PierSurfaceImage {
    pub pixels: *const u8,
    pub length: usize,
    pub stride: usize,
    pub width: u32,
    pub height: u32,
    pub format: u32,
    pub frame_id: u64,
}

/// Pointer input in the pixel coordinates of the last drawn image.
#[repr(C)]
#[derive(Debug, Clone, Copy)]
pub struct PierSurfaceEvent {
    pub frame_id: u64,
    pub x: f32,
    pub y: f32,
    pub kind: u32,
    pub button: i32,
    pub wheel: i32,
}

/// One line of `client_world_lines`, in world coordinates.
#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct PierWorldLine {
    pub x1: f64,
    pub y1: f64,
    pub z1: f64,
    pub x2: f64,
    pub y2: f64,
    pub z2: f64,
    pub color: u32,
    pub width: f32,
    pub hidden_width: f32,
    pub reserved: u32,
}

/// The return of `get_player_position`. With `found == false` the coordinates mean
/// nothing.
///
/// This struct is itself an example of contract §5.2: not finding the player and the
/// player standing at the origin have to stay apart, so `found` is a separate bit rather
/// than being expressed by all-zero coordinates.
#[repr(C)]
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct PierBlockCell {
    pub x: i32,
    pub y: i32,
    pub z: i32,
    pub index: u32,
}

/// The block entity of one cell of a [`PierPlacement`].
#[repr(C)]
#[derive(Clone, Copy)]
pub struct PierCellData {
    pub cell: u32,
    pub snbt: PierStr,
}

/// A saved box of blocks, borrowed for the duration of `edit_place`.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct PierPlacement {
    pub struct_size: u32,
    pub dimension: i32,
    pub x: i32,
    pub y: i32,
    pub z: i32,
    pub size_x: i32,
    pub size_y: i32,
    pub size_z: i32,
    pub palette_count: u32,
    pub hold_ticks: u32,
    pub palette: *const PierStr,
    pub cells: *const i32,
    pub cell_count: usize,
    pub block_entities: *const PierCellData,
    pub block_entity_count: usize,
    pub redstone: *const u8,
    pub redstone_len: usize,
    pub notify: bool,
    pub rotation: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct PierPlayerPos {
    pub x: f64,
    pub y: f64,
    pub z: f64,
    pub dimension: i32,
    pub found: bool,
}

/// A player selector, where `kind` says how to interpret `value`, as a name, an XUID, a
/// UUID and so on.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct PierPlayerSel {
    pub kind: i32,
    pub value: PierStr,
}

/// A container reference, either a container on a player or one at a coordinate in the
/// world.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct PierContainerRef {
    pub which: i32,
    pub player: PierPlayerSel,
    pub dim: i32,
    pub x: i32,
    pub y: i32,
    pub z: i32,
}

/// How a provider describes a same-toolchain fast lane when publishing it.
///
/// `data` and `vtable` are allocated by the provider, which also keeps them alive
/// (contract §3). The host interprets not one byte of them and only compares for equality
/// and marks liveness.
#[repr(C)]
pub struct PierLaneDesc {
    pub struct_size: u32,
    pub protocol: u32,
    pub fingerprint: u64,
    pub data: *mut c_void,
    pub vtable: *const c_void,
    /// The C side allows NULL, as abi.h states. Reading NULL through a non-`Option`
    /// function pointer is undefined behavior in Rust, and `Option<fn>` has the same
    /// layout as a raw pointer.
    pub retain: Option<PierLaneRefFn>,
    pub release: Option<PierLaneRefFn>,
}

/// A lane that was acquired. `struct_size` is filled in by the caller before the call, the
/// reverse of elsewhere, because here the host writes the caller's struct.
///
/// `alive` points at a liveness flag the host owns and never frees, cleared the moment the
/// provider disappears. Reading it does not close the window between the check and the
/// call; `busy` does, and abi.h gives the protocol for both.
#[repr(C)]
pub struct PierLaneRef {
    pub struct_size: u32,
    pub lease: u64,
    pub fingerprint: u64,
    pub data: *mut c_void,
    pub vtable: *const c_void,
    pub alive: *const u32,
    pub busy: *mut u32,
}

/// The event a packet hook receives. `body` is valid only during the callback.
#[repr(C)]
pub struct PierPacketEvent {
    pub struct_size: u32,
    pub direction: i32,
    pub conn_id: u64,
    pub address: PierStr,
    pub packet_id: i32,
    pub sender_sub_id: u8,
    pub target_sub_id: u8,
    pub body: *const u8,
    pub body_len: usize,
}

/// Where a callback writes a rewritten packet header. It is read only when
/// `PIER_PKT_REPLACE` is returned.
#[repr(C)]
pub struct PierPacketEdit {
    pub struct_size: u32,
    pub packet_id: i32,
    pub sender_sub_id: u8,
    pub target_sub_id: u8,
}

/// The kind of an economy event: one of the `PIER_MONEY_*` values in `.0`.
///
/// A transparent integer and not a Rust `enum`, as everywhere else in this crate: the value
/// comes from a third-party economy backend through the host, and an `enum` receiving a
/// discriminant it does not list is undefined behavior. Any `i32` is a valid value here.
#[repr(transparent)]
#[derive(Clone, Copy, Debug, PartialEq, Eq, Hash)]
pub struct PierMoneyEvent(pub i32);

pub const PIER_MONEY_SET: i32 = 0;
pub const PIER_MONEY_ADD: i32 = 1;
pub const PIER_MONEY_REDUCE: i32 = 2;
pub const PIER_MONEY_TRANS: i32 = 3;

/// The spellings of the former `enum`, kept so existing code compiles until the ABI version
/// changes (contract §2.5).
#[allow(non_upper_case_globals)]
impl PierMoneyEvent {
    #[deprecated(note = "compare `.0` with sys::PIER_MONEY_SET, or use pier-rs MoneyEventKind")]
    pub const Set: Self = Self(PIER_MONEY_SET);
    #[deprecated(note = "compare `.0` with sys::PIER_MONEY_ADD, or use pier-rs MoneyEventKind")]
    pub const Add: Self = Self(PIER_MONEY_ADD);
    #[deprecated(note = "compare `.0` with sys::PIER_MONEY_REDUCE, or use pier-rs MoneyEventKind")]
    pub const Reduce: Self = Self(PIER_MONEY_REDUCE);
    #[deprecated(note = "compare `.0` with sys::PIER_MONEY_TRANS, or use pier-rs MoneyEventKind")]
    pub const Trans: Self = Self(PIER_MONEY_TRANS);
}

// Callback signatures.
//
// All are `unsafe extern "C" fn` and none is an `Option<...>`, because in the contract
// they are raw function pointer types such as `typedef void (*PierTaskCb)(void*)`, where
// passing NULL is a caller bug and not a valid value. Only the slots of `PierApi` use
// `Option`, since an empty slot is the formal way to say the capability was not compiled
// into the host.

/// Nullable cleanup callback invoked after the host stops dispatching.
pub type PierReleaseFn = Option<unsafe extern "C" fn(user: *mut c_void)>;
pub type PierTaskCb = unsafe extern "C" fn(user: *mut c_void);
pub type PierStrSink = unsafe extern "C" fn(ctx: *mut c_void, s: PierStr);

/// One chunk asked of a mod that supplies its own terrain. Mirrors `PierChunkRequest`.
///
/// `out_materials` is `256 * height` entries indexed `(x * 16 + z) * height + y`,
/// `out_biomes` is 256. Both are indices into the palettes given at registration and
/// both belong to the host, which reuses them.
#[repr(C)]
#[derive(Debug, Clone, Copy)]
pub struct PierChunkRequest {
    pub dim_id: i32,
    pub chunk_x: i32,
    pub chunk_z: i32,
    pub min_y: i32,
    pub height: i32,
    pub out_materials: *mut u16,
    pub out_biomes: *mut u16,
    /// Secondary blocks, indexed like materials. Zero is air.
    pub out_extra: *mut u16,
    /// Per-cell biome overrides, indexed like materials. u16::MAX inherits the column.
    pub out_biomes_3d: *mut u16,
    /// True if the buffers are prefilled from native terrain.
    pub native_overlay: bool,
    /// Borrowed exclusively for this call.
    pub context: *mut c_void,
    /// Stages block entity data at local X/Z and world Y.
    pub put_block_entity: Option<unsafe extern "C" fn(*mut c_void, u8, i32, u8, PierStr) -> bool>,
    /// Read a value from the original native chunk using a synchronous string sink.
    pub read_original: Option<
        unsafe extern "C" fn(*mut c_void, i32, u8, i32, u8, *mut c_void, PierStrSink) -> bool,
    >,
}

/// Fills one chunk. Non-zero means filled.
///
/// Called on the host's chunk worker threads, several at once, and **not** on the server
/// thread. It must be safe to run concurrently with itself, must answer the same for the
/// same coordinates forever, and must not call any other slot. See `PierGenerateChunkFn`
/// in `abi.h` for why each of the three is not advice.
pub type PierGenerateChunkFn =
    unsafe extern "C" fn(user: *mut c_void, request: *const PierChunkRequest) -> i32;
pub type PierEventCb = unsafe extern "C" fn(
    user: *mut c_void,
    event_id: PierStr,
    snbt: PierStr,
    write_ctx: *mut c_void,
    write_back: PierStrSink,
);
pub type PierCommandCb = unsafe extern "C" fn(
    user: *mut c_void,
    args: PierStr,
    origin_name: PierStr,
    out_ctx: *mut c_void,
    out_success: PierStrSink,
    out_error: PierStrSink,
);
pub type PierCmdOutputSink = unsafe extern "C" fn(ctx: *mut c_void, success: bool, output: PierStr);
pub type PierBlockSink =
    unsafe extern "C" fn(ctx: *mut c_void, x: i32, y: i32, z: i32, name: PierStr, snbt: PierStr);
pub type PierEntitySink =
    unsafe extern "C" fn(ctx: *mut c_void, x: i32, y: i32, z: i32, type_: PierStr, snbt: PierStr);
pub type PierPaletteSink =
    unsafe extern "C" fn(ctx: *mut c_void, index: u32, name: PierStr, snbt: PierStr);
pub type PierCellSink = unsafe extern "C" fn(ctx: *mut c_void, x: i32, y: i32, z: i32, index: u32);
pub type PierSlotSink = unsafe extern "C" fn(ctx: *mut c_void, slot: i32, item_snbt: PierStr);
pub type PierBytesSink = unsafe extern "C" fn(ctx: *mut c_void, data: *const u8, len: usize);
pub type PierKvSink = unsafe extern "C" fn(ctx: *mut c_void, key: PierStr, value: PierStr);
pub type PierActorSink =
    unsafe extern "C" fn(ctx: *mut c_void, id: PierActorId, type_name: PierStr);
pub type PierFormResultCb = unsafe extern "C" fn(user: *mut c_void, result_snbt: PierStr);
pub type PierBusCb =
    unsafe extern "C" fn(user: *mut c_void, topic: PierStr, payload: PierStr) -> bool;
pub type PierServiceCb = unsafe extern "C" fn(
    user: *mut c_void,
    name: PierStr,
    request: PierStr,
    ctx: *mut c_void,
    reply: PierStrSink,
) -> bool;
pub type PierLaneRefFn = unsafe extern "C" fn(data: *mut c_void);
pub type PierPacketCb = unsafe extern "C" fn(
    user: *mut c_void,
    ev: *const PierPacketEvent,
    edit: *mut PierPacketEdit,
    replace_ctx: *mut c_void,
    replace: PierBytesSink,
) -> i32;
pub type PierConnCb =
    unsafe extern "C" fn(user: *mut c_void, conn_id: u64, address: PierStr, opened: bool);
pub type PierKeyCb =
    unsafe extern "C" fn(user: *mut c_void, action: PierKeyAction, impact: PierFocusImpact);
pub type PierMoneyCb =
    unsafe extern "C" fn(type_: PierMoneyEvent, from: PierStr, to: PierStr, value: i64) -> bool;

/// World-space coordinates carried by engine callbacks.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierEngineVec3 {
    pub x: f32,
    pub y: f32,
    pub z: f32,
}

/// Horizontal chunk coordinates.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierChunkPos {
    pub x: i32,
    pub z: i32,
}

/// Integer block coordinates.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierEngineCell {
    pub x: i32,
    pub y: i32,
    pub z: i32,
}

/// An entity push. With vector_push set, delta is the applied impulse. Otherwise other is valid.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierEnginePush {
    pub owner: PierActorId,
    pub other: PierActorId,
    pub delta: PierEngineVec3,
    pub vector_push: bool,
    pub owner_is_player: bool,
    pub other_is_player: bool,
    pub self_only: bool,
}

/// A visibility query. result is negative before lookup and holds the native answer afterward.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierVisibilityQuery {
    pub dimension: i32,
    pub center: PierEngineVec3,
    pub min: PierEngineVec3,
    pub max: PierEngineVec3,
    pub result: f32,
}

/// A pending circuit update and an associated component at target.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierCircuitLink {
    pub source: PierEngineCell,
    pub target: PierEngineCell,
    pub present: bool,
    pub pending_add: bool,
}

/// A potential packet recipient. Excluded players are omitted before this callback.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierPacketRecipient {
    pub actor: PierActorId,
    pub player: PierActorId,
    pub dimension: i32,
    pub packet_id: i32,
    pub subclient: u32,
    pub is_actor: bool,
    pub tracking: bool,
}

/// One player iteration or count. dimension is used only during iteration.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierPlayerIteration {
    pub dimension: i32,
    pub counting: bool,
}

/// A chunk choice. Source identifies a live source and may be reused after world shutdown.
/// copy_keys writes up to capacity positions and returns the live map size. next_index draws
/// from the native generator. Call either function only within this callback on its thread.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierChunkChoice {
    pub source: u64,
    pub count: u64,
    pub context: *mut c_void,
    pub copy_keys: unsafe extern "C" fn(*mut c_void, *mut PierChunkPos, usize) -> usize,
    pub next_index: unsafe extern "C" fn(*mut c_void) -> u64,
}

/// action 0 retains engine selection, 1 returns an empty result, 2 resolves a loaded chunk.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierChunkSelection {
    pub action: i32,
    pub position: PierChunkPos,
}

/// One local block index to prefetch. index packs x, z and y in three four-bit fields.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierTickLocation {
    pub subchunk: u32,
    pub index: u16,
}

/// A chunk after its spawn callback. The seed is sampled without advancing it. prefetch reads
/// the supplied local indices in stages. Both the context and function expire on return.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierRandomTickAccess {
    pub seed: u32,
    pub layers: u32,
    pub speed: u32,
    pub context: *mut c_void,
    pub prefetch: unsafe extern "C" fn(*mut c_void, *const PierTickLocation, usize),
}

/// A publisher's live or parked chunk. state 0 is outside the view, 1 loading, 2 sendable.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierPublishedChunk {
    pub player: PierActorId,
    pub center: PierChunkPos,
    pub position: PierChunkPos,
    pub dimension: i32,
    pub chunk_dimension: i32,
    pub state: i32,
    pub radius: u32,
    pub parked: bool,
    pub view_changed: bool,
    pub biome_override: bool,
}

/// The manager's current locator bar and whether a live player still needs a waypoint.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierWaypointGroup {
    pub viewer: PierActorId,
    pub unchanged: bool,
    pub missing_player: bool,
}

/// One player's locator bar, before the engine puts the other players on it.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierLocatorBar {
    pub viewer: PierActorId,
    pub dimension: i32,
}

/// One distance band and its native icon size. A missing upper bound leaves the band open.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierWaypointTexture {
    pub lower: i32,
    pub upper: i32,
    pub bounded: bool,
    pub width: f32,
    pub height: f32,
}

/// A waypoint update for one viewer. Textures are borrowed during the callback.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierWaypointView {
    pub viewer: PierActorId,
    pub distance: f32,
    pub visible: bool,
    pub textures: *const PierWaypointTexture,
    pub count: usize,
}

/// action 0 preserves native behavior, 1 clears the texture, 2 selects index. When handled,
/// visibility is applied and the selected texture supplies the icon size.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierWaypointStyle {
    pub action: i32,
    pub index: usize,
    pub visible: bool,
}

/// kind 0 has no entry, 1 is a hidden entry, 2 contains a position.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierSentLocation {
    pub kind: i32,
    pub position: PierEngineVec3,
}

/// Locator phases are 0 check, 1 hide, 2 hide complete and 3 gameplay user removed.
/// The last two carry no callable context. For a pair, should_send runs the native movement
/// test and run calls the native action once with an isolated sent-position entry. It restores
/// the original sent map before returning the new entry. All pointers expire on return.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierLocatorPair {
    pub phase: i32,
    pub viewer_dimension: i32,
    pub observed_dimension: i32,
    pub sender: u64,
    pub viewer: PierActorId,
    pub observed: PierActorId,
    pub has_data: bool,
    pub spectator: bool,
    pub has_position: bool,
    pub context: *mut c_void,
    pub should_send: Option<unsafe extern "C" fn(*mut c_void, *const PierSentLocation) -> bool>,
    pub run: Option<
        unsafe extern "C" fn(*mut c_void, *const PierSentLocation, *mut PierSentLocation) -> bool,
    >,
}

/// Frame boundaries use a monotonic clock. phase 0 starts an update, 1 starts a world tick,
/// 2 completes it and 3 ends the update. A frame with zero ticks has only phases 0 and 3.
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PierFrameBoundary {
    pub frame: u64,
    pub time_ns: u64,
    pub phase: u32,
}

/// A synchronous engine interception callback. The point determines both object types.
pub type PierEngineCb = unsafe extern "C" fn(*mut c_void, *const c_void, *mut c_void);
