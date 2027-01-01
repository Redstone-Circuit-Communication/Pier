/**
 * Pier ABI — sdk/abi.h (ABI v3)
 *
 * This header is the product: the sole contract between the C++ host
 * (pier-host plus the capability packages) and an SDK written in any language.
 * The reference mirror is the pier-sys-rs crate under bindings/, generated from this
 * file without bindgen; its source reads as an annotated copy of this file.
 *
 * This file must parse as C. Consumers are "any language", so it uses C11 only:
 * no std::string_view, no enum class, no nested types. The C++ convenience
 * wrappers (PierStr to string_view and back) live in pier-support, not here; a
 * language-specific type in the contract forces every other language to guess
 * that type's layout. CI compiles this file once as C11 and once as C++20.
 *
 * Rules for changing this file. These are the only versioning rules anywhere.
 *   1. While PIER_ABI_VERSION stays the same, PierApi only grows, and only at its
 *      end. Adding a slot there does not advance the version. Removing a released
 *      slot, moving it or giving it another signature does.
 *   2. The binding mirrors and their layout tests are generated from this file,
 *      and so is the table of stubs the host fills empty slots with
 *      (tools/gen-abi-stubs.py); CI fails when any of them is stale.
 *
 * A mod loads on every host of its own ABI version whose table begins with the one
 * the mod was built against. That is checked once, at load, together with no slot
 * being NULL, and after it no call tests a slot. So a mod keeps loading, unchanged,
 * on every later Pier of its version, and one that was built against a longer table
 * than the host's is refused.
 *
 * The layout is identical across all build targets. PierApi carries no
 * conditional compilation: slots for client-only and dimension capabilities are
 * always present, and a slot whose package was not built into this host points at
 * a generated stub that answers its declared failure value (zero, false or NULL,
 * or for a signed status slot the status that means unavailable). Whether a
 * capability is there is asked through its own query slot (md_is_available,
 * native_enabled) or the client bit of host_flags.
 *
 * One verb is one slot with typed parameters. A slot that takes a verb number and
 * generic arguments makes every verb decode and range-check its arguments, and
 * every binding encode them again.
 *
 * Conventions for the whole file; per-slot comments record only the exceptions.
 *   - A sink, callback or output pointer a slot takes is never NULL; a slot does not
 *     test it. Where NULL means something (an optional result), the slot says so.
 *   - Strings are UTF-8 (ptr, len) views and are NOT guaranteed NUL-terminated.
 *   - A string passed into a callback is owned by the caller and valid only for
 *     that call; copy it to keep it.
 *   - A mod hands strings out through a sink callback within the current call
 *     frame. Ownership never crosses the boundary: this ABI has no "returns a
 *     pointer the other side must free".
 *   - Threading: unless a slot says otherwise, call only on the server thread.
 *     log, gaming_status, schedule and schedule_after are thread-safe. Every
 *     callback (event, command, scheduled task) fires on the server thread.
 *   - No address of an engine object or engine function crosses this boundary.
 *     The native_* group is the one exception, off unless the operator turns it
 *     on; its section below says what a caller then answers for.
 */
#ifndef PIER_SDK_ABI_H
#define PIER_SDK_ABI_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** See "Rules for changing this file" in the file header. A mod loads only on a host of
 *  exactly this version. */
#define PIER_ABI_VERSION 3u

/* Two fingerprints of the tables, PierApi and PierModVTable: a hash of every cell's name,
 * place and signature, written by tools/checks/abi_additive.py --bless.
 *
 * PIER_ABI_LAYOUT covers both tables as this version was first released and never changes
 * while the version stays. The host puts it in PierApi.layout and a mod compares it with its
 * own, so a mod finds the value it was built with however many slots were added since.
 *
 * PIER_ABI_TABLE_LAYOUT covers the slots added to PierApi as well and changes with each. A
 * mod puts it in PierModVTable.layout, and the host takes the mod when its own table has that
 * fingerprint where the mod's ends (PierApi.table_layout). struct_size alone would not do:
 * two builds can add different slots to one version, and a mod of one would call the wrong
 * slot of the other. */
#define PIER_ABI_LAYOUT 0x6EDEE61Bu
#define PIER_ABI_TABLE_LAYOUT 0xCD144F5Bu

/** The only entry symbol a mod must export. The host looks for this name alone
 *  and refuses to load with an explicit error if it is missing; there is no
 *  fallback and no historical alias. */
#define PIER_MAIN_SYMBOL "pier_main_v3"

/** What to write in front of a pier_main_v3 definition so the name is actually exported.
 *
 *  Naming the symbol is not the same as exporting it. A Windows DLL exports nothing
 *  unless asked, so a plainly declared pier_main_v3 compiles, links, and then fails to
 *  load with "does not export pier_main_v3". An ELF build exports it by default, which
 *  makes this a mistake a test on one platform cannot catch for the other.
 *
 *      PIER_MAIN_EXPORT bool pier_main_v3(const PierApi* api, PierModHandle self,
 *                                      PierModVTable* out_vtable) { ... }
 *
 *  The macro carries the C linkage as well, so the definition needs no separate
 *  extern block. An SDK that emits the entry point from a macro of its own does not
 *  need this one. */
#ifdef __cplusplus
#define PIER_MAIN_LINKAGE extern "C"
#else
#define PIER_MAIN_LINKAGE
#endif
#if defined(_WIN32)
#define PIER_MAIN_EXPORT PIER_MAIN_LINKAGE __declspec(dllexport)
#else
#define PIER_MAIN_EXPORT PIER_MAIN_LINKAGE __attribute__((visibility("default")))
#endif

/** Bits for PierApi.host_flags and PierModVTable.mod_flags. Bit 0 must match on
 *  both sides or the host refuses to load and says why: a server host cannot
 *  load a client-built mod, and vice versa. All other bits are reserved and must
 *  currently be 0. */
#define PIER_FLAG_CLIENT 0x1u


/**
 * UTF-8 string view. An explicit {pointer, length} struct, not an alias for any
 * language's string type: the layout is defined by this declaration alone and
 * does not depend on either side's standard library. The zero-copy conversion
 * to and from std::string_view lives in pier-support.
 */
typedef struct PierStr
{
    const char* ptr;
    size_t len;
} PierStr;

/** Opaque handle to the HostedMod instance managed by the loader. */
typedef void* PierModHandle;
/** Opaque handle to an event listener. */
typedef void* PierListenerHandle;

/** Generic "run this" callback. */
typedef void (*PierTaskCb)(void* user);
/** Optional ownership release, called once after the last callback. */
typedef void (*PierReleaseFn)(void* user);

/** Generic string sink: receives a string within the current call frame. */
typedef void (*PierStrSink)(void* ctx, PierStr s);

/**
 * One chunk asked of a mod that supplies its own terrain.
 *
 * `out_materials` is 256 * height entries, indexed (x * 16 + z) * height + y, y counted
 * up from `min_y`. `out_biomes` is 256 entries, one per column. Both hold indices into
 * the palettes given at registration; index 0 of the material palette is air. The host
 * owns both buffers and reuses them, so a callback writes and keeps nothing.
 *
 * The host resolves the indices to blocks and biomes once, at registration. That is why
 * the terrain never crosses this boundary as block names: a chunk is 98k lookups, and
 * doing them per chunk is the difference between a generator and a stall.
 */
typedef struct PierChunkRequest
{
    int32_t dim_id;
    int32_t chunk_x;
    int32_t chunk_z;
    int32_t min_y;
    int32_t height;
    uint16_t* out_materials;
    uint16_t* out_biomes;
    /** Secondary block layer, same layout as out_materials; zero means air. */
    uint16_t* out_extra;
    /** Optional biome overrides (UINT16_MAX = use column). Same cell layout. */
    uint16_t* out_biomes_3d;
    /** Nonzero during native post-processing. Buffers start with native palette
     * indices, or UINT16_MAX for unlisted values. Unmodified cells are preserved.
     * Column biomes are unused in this mode; read/write the 3-D cells instead. */
    bool native_overlay;
    /** Stage block-entity SNBT for a local X/Z and absolute Y. The final block
     * determines the actor type; coordinates are supplied by the host. Calls
     * are synchronous and valid only inside this callback, on this thread. */
    void* context;
    bool (*put_block_entity)(void* context, uint8_t x, int32_t y, uint8_t z, PierStr snbt);
    /** Reads original native overlay data, never staged writes. Kind 0: primary block
     * state SNBT; 1: extra block state SNBT; 2: biome registry name; 3: block entity
     * SNBT. False when absent, out of bounds, or not an overlay. Copy during sink. */
    bool (*read_original)(void* context, int32_t kind, uint8_t x, int32_t y, uint8_t z,
                          void* sink_ctx, PierStrSink sink);
} PierChunkRequest;

/**
 * Fills one chunk. Non-zero means filled; zero means the mod could not, and the host
 * discards all output: a supplied chunk is empty for now and is not saved, so that it is
 * asked for again when it is next loaded; an overlay keeps the native one.
 *
 * THREADING, and this one is the opposite of the rest of this file: the host calls this
 * on its CHUNK WORKER THREADS, several at once, for different chunks of the same
 * dimension. The host serializes nothing.
 *
 *   - It must be safe to run concurrently with itself.
 *   - It must give the same answer for the same (dim_id, chunk_x, chunk_z) forever:
 *     chunks are generated once and saved, and a neighbour generated later from a
 *     different answer leaves a seam that no later edit can remove.
 *   - It must not call any other slot on this API. Every one of them is written for the
 *     server thread, and a call from here reaches a state nothing is holding a lock on.
 *   - It must not throw across the boundary.
 *
 * A generator that reads only what registration handed it satisfies all four. One that
 * consults live world state satisfies none of them.
 */
typedef int32_t (*PierGenerateChunkFn)(void* user, const PierChunkRequest* request);

/**
 * Event callback.
 *   event_id : the full event id this listener fired for.
 *   snbt     : event data serialized as SNBT (CompoundTag). For cancellable
 *              events it contains a `cancelled` byte field.
 *   write_ctx / write_back : to mutate the event (e.g. cancel it, edit the
 *              chat message), call write_back(write_ctx, new_snbt) with the
 *              modified SNBT before returning. The loader deserializes it
 *              back into the event. Calling it zero times leaves the event
 *              untouched; the last call wins.
 */
typedef void (*PierEventCb)(
    void* user,
    PierStr event_id,
    PierStr snbt,
    void* write_ctx,
    PierStrSink write_back
);

/**
 * Custom command callback.
 *   args        : raw text following the command name (may be empty).
 *   origin_name : display name of the command origin (player name / "Server").
 *   out_success / out_error : call any number of times to emit output lines.
 */
typedef void (*PierCommandCb)(
    void* user,
    PierStr args,
    PierStr origin_name,
    void* out_ctx,
    PierStrSink out_success,
    PierStrSink out_error
);

/** Output sink for execute_command: full command output + success flag. */
typedef void (*PierCmdOutputSink)(void* ctx, bool success, PierStr output);

/*  World reads (scan)  */

/** A player's feet position + dimension. `found` is false if no such player. */
typedef struct PierPlayerPos
{
    double x;
    double y;
    double z;
    int32_t dimension;
    bool found;
} PierPlayerPos;

/**
 * Block sink: invoked once per cell during scan_region.
 *   x, y, z : the cell's world coordinates.
 *   name    : block type name, e.g. "minecraft:redstone_wire".
 *   snbt    : full block serialization (name + states + version) as SNBT.
 */
typedef void (*PierBlockSink)(void* ctx, int32_t x, int32_t y, int32_t z, PierStr name, PierStr snbt);

/**
 * Entity sink: invoked once per entity whose position falls inside the region.
 *   x, y, z : the block cell that contains the entity (floor of its position).
 *   type    : entity type name, e.g. "minecraft:creeper".
 *   snbt    : the entity's serialized NBT (Actor::save) as SNBT.
 */
typedef void (*PierEntitySink)(void* ctx, int32_t x, int32_t y, int32_t z, PierStr type, PierStr snbt);

/**
 * Palette sink for scan_region_indexed: invoked once per distinct block state
 * met in the region, before the first cell that uses it. Indices count from 0
 * in the order of first appearance and are valid for that one call only.
 *   name : block type name, e.g. "minecraft:stone".
 *   snbt : full block serialization (name + states + version) as SNBT.
 */
typedef void (*PierPaletteSink)(void* ctx, uint32_t index, PierStr name, PierStr snbt);

/** Cell sink for scan_region_indexed: one call per cell with its palette index. */
typedef void (*PierCellSink)(void* ctx, int32_t x, int32_t y, int32_t z, uint32_t index);

/** Slot sink for container_get_items: one call per slot, in slot order. */
typedef void (*PierSlotSink)(void* ctx, int32_t slot, PierStr item_snbt);

/** One cell of edit_set_blocks: a position and an index into the palette the
 *  same call passes. */
typedef struct PierBlockCell
{
    int32_t x;
    int32_t y;
    int32_t z;
    uint32_t index;
} PierBlockCell;


/** The block entity of one cell of a PierPlacement, as SNBT. */
typedef struct PierCellData
{
    uint32_t cell;
    PierStr snbt;
} PierCellData;

/**
 * What edit_place puts down: a saved box of blocks whose lowest corner comes to x, y, z.
 * Cells count as in a Bedrock structure file, (x * size_y + y) * size_z + z from the lowest
 * corner of the box as it was saved.
 *   struct_size    : sizeof(PierPlacement) in the caller's build. The host reads fields past
 *                    it as zero, so later ones can be added at the end.
 *   palette        : block specs, as edit_set_blocks takes them.
 *   cells          : two palette indices per cell, the block and then the block sharing its
 *                    cell, such as water. -1 leaves the block that is there; a cell with a
 *                    block of its own and -1 beside it loses the water it had.
 *   block_entities : coordinates inside the SNBT are replaced by those of the cell. Any
 *                    other position in it has to be the one it has in the new place.
 *   redstone       : bytes of redstone_snapshot for a box of this size, or empty.
 *   hold_ticks     : how long nothing may change the box afterwards, 0 to 1200 game ticks.
 *   notify         : tells the blocks on both sides of the box's faces about each other once
 *                    that time is over. Without it nothing beside the box is updated.
 *   rotation       : quarter turns, clockwise seen from above, 0 to 3. Sizes, cells and the
 *                    rest are given as saved; the host turns them, blocks included, as the
 *                    game does with a structure it loads. An odd turn swaps the box's x and z.
 */
typedef struct PierPlacement
{
    uint32_t struct_size;
    int32_t dimension;
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t size_x;
    int32_t size_y;
    int32_t size_z;
    uint32_t palette_count;
    uint32_t hold_ticks;
    PierStr const* palette;
    int32_t const* cells;
    size_t cell_count;
    PierCellData const* block_entities;
    size_t block_entity_count;
    uint8_t const* redstone;
    size_t redstone_len;
    bool notify;
    uint8_t rotation;
} PierPlacement;

/**
 * One straight line of client_world_lines, in world coordinates.
 *   color        : 0xRRGGBB. Lines have no transparency.
 *   width        : thickness of what is in sight, up to 16. It counts pixels of a screen 1080
 *                  pixels high and grows with taller ones.
 *   hidden_width : thickness of what blocks hide. 0 leaves it hidden, as with any other thing
 *                  in the world; a thin one lets a box be followed through a wall.
 *   reserved     : 0.
 */
typedef struct PierWorldLine
{
    double x1;
    double y1;
    double z1;
    double x2;
    double y2;
    double z2;
    uint32_t color;
    float width;
    float hidden_width;
    uint32_t reserved;
} PierWorldLine;


/*  Per-domain payload types  */

/**
 * Player selector — the identifier half of the "handles are identifiers,
 * not pointers" rule. Resolved against the live player list on every call.
 *   kind: 0 = name (getRealName, falling back to getNameTag),
 *         1 = xuid, 2 = uuid (canonical string form).
 */
typedef struct PierPlayerSel
{
    int32_t kind;
    PierStr value;
} PierPlayerSel;

/** ActorUniqueID raw value. 0 / negative-invalid never resolves. */
typedef int64_t PierActorId;

/**
 * Container reference — "owner + which container".
 *   which: 0=inventory 1=ender_chest 2=armor 3=offhand 4=block container.
 *   player: valid for which 0..3.   dim/x/y/z: valid for which == 4.
 */
typedef struct PierContainerRef
{
    int32_t which;
    PierPlayerSel player;
    int32_t dim;
    int32_t x;
    int32_t y;
    int32_t z;
} PierContainerRef;

/** Raw byte sink (binary NBT). Bytes valid only within the call frame. */
typedef void (*PierBytesSink)(void* ctx, uint8_t const* data, size_t len);
/** Key/value sink (kvdb_iter). Views valid only within the call frame. */
typedef void (*PierKvSink)(void* ctx, PierStr key, PierStr value);
/** Actor sink (list_actors). */
typedef void (*PierActorSink)(void* ctx, PierActorId id, PierStr type_name);
/**
 * Form result callback. Invoked ONCE on the server thread when the player
 * responds (or the form is cancelled). result_snbt:
 *   cancelled       : {cancelled:1b, reason:N}
 *   SimpleForm      : {button:N}
 *   CustomForm      : {values:{<name>: string|double|int64…}}
 *   ModalForm       : {button:"upper"|"lower"}
 * Muted (never called) if the mod is disabled before the player responds.
 */
typedef void (*PierFormResultCb)(void* user, PierStr result_snbt);

/** Opaque handle to an open key-value database owned by the loader. */
typedef void* PierKvDbHandle;

/*  Cross-mod event bus FFI types
 * A mod cannot hand another mod a function pointer: `ModHost::unload`
 * calls FreeLibrary, so the publisher would be left holding a pointer into an
 * unmapped dylib. The loader therefore owns the subscription table, with the
 * same weak_ptr + ticket discipline as Forms.cpp and the mod-scoped scheduler.
 *
 * The loader never parses `payload` — it is opaque UTF-8 (JSON, SNBT, or
 * anything else the two mods agree on). Keeping the loader format-agnostic is
 * deliberate: the alternative is a schema that every publisher has to satisfy
 * and that the loader has to version.
 *
 * Topics are plain strings; namespace them (`plot:enter`, not `enter`).
 */

/**
 * Subscriber callback. `topic` and `payload` are borrowed for the duration of
 * the call. Anything kept past it must be copied.
 *
 * The return value is a veto, and only for `bus_publish_vetoable`:
 *   true  = "refuse this",
 *   false = "no opinion".
 * It is ignored entirely by `bus_publish`. There is deliberately no way to
 * turn a refusal back into an approval: a subscriber can only tighten, never
 * loosen. Letting one mod override another's refusal means the *last*
 * subscriber to run decides, and subscriber order is not something either mod
 * controls.
 *
 * Called on the thread that published. Never called after the owning mod is
 * unloaded or while it is disabled.
 */
typedef bool (*PierBusCb)(void* user, PierStr topic, PierStr payload);

/**
 * Provider callback for the cross-mod service registry (query-style calls,
 * as opposed to the bus's one-way broadcast).
 *
 * Write the answer through `reply(ctx, ...)` — exactly once — and return true.
 * Return false to report failure; anything written first is handed to the
 * caller as the error text, which is what makes "no such plot" and "the
 * database is down" distinguishable at the call site.
 *
 * `request` and `reply` are opaque UTF-8 the two mods agree on out of band. The
 * loader never looks inside either.
 *
 * Runs synchronously on the CALLING thread, inside `service_call`. A provider
 * answers in two phases: while it loads, before it was first enabled, since
 * LeviLamina enables mods only after every on_load has run and a consumer may
 * resolve a service in its own on_load; and while it is enabled. Once it has
 * been disabled, or is unloading, a call answers PIER_SERVICE_NOT_FOUND
 * without calling it.
 */
typedef bool (*PierServiceCb)(
    void* user, PierStr name, PierStr request, void* ctx, PierStrSink reply);

/** mod_dir: which directory of the mod. */
#define PIER_DIR_MOD 0    /* the directory its manifest and dll are in */
#define PIER_DIR_DATA 1   /* what the mod writes and keeps */
#define PIER_DIR_CONFIG 2 /* what the operator edits */
#define PIER_DIR_LANG 3   /* its wording files */

/** service_call return codes. */
#define PIER_SERVICE_OK 0        /* provider ran and wrote a reply */
#define PIER_SERVICE_NOT_FOUND 1 /* nobody provides it now: absent, disabled or unloading */
#define PIER_SERVICE_ERROR 2     /* provider returned false; reply holds its message */
#define PIER_SERVICE_REFUSED 3   /* bad name, self-call, or call-depth limit */

/*  Same-toolchain fast lane
 *
 * bus and service are both "(name, UTF-8 payload) -> UTF-8 payload". That shape
 * is the cross-language common denominator: a mod in any language can speak it.
 * The price is a serialization round trip per call, with all type information
 * lost inside the string.
 *
 * This lane serves one special case: both sides built by the same toolchain, so
 * the C-layout function tables in the two dynamic libraries are byte-identical
 * and pointers can be handed over directly.
 *
 * The loader owns the name -> lane table (exclusive, like service), validates
 * the fingerprint, issues and collects leases, and holds a liveness flag that it
 * clears the moment the provider goes away. It does not interpret a single byte
 * of data or vtable; both pointers are opaque to it, exactly like a bus payload.
 *
 * The loader has to be involved because ModHost::unload calls FreeLibrary. The
 * provider's memory can stay alive by reference counting, but its code section
 * is unmapped, so the consumer's function pointer becomes a use-after-free. The
 * crash then lands in the consumer, with nothing in the log pointing at the mod
 * that just left. Hence:
 *   1. alive points at one cell on the loader's own heap and is never freed
 *      (lanes number in the dozens, so this leaks a few dozen uint32). The
 *      loader writes 0 when the provider goes away, and the consumer reads the
 *      cell before each call: one plain atomic read, no FFI, no lock. That is
 *      what "fast" means here, the loader runs no code on the hot path.
 *   2. When the provider goes away, the loader calls release for every
 *      outstanding lease before FreeLibrary, so the provider frees its own
 *      objects inside its own dylib with its own allocator.
 *
 * Most native languages have no stable ABI. The same contract type compiled
 * twice into two cdylibs can end up with different field order when compiler
 * metadata differs, and that is silent memory corruption rather than a crash.
 * So the check is a fingerprint, not a version number: compiler version, target
 * triple, contract name and version, and the type identity, size and alignment
 * of the function table, all folded into one u64. Any difference yields a
 * different fingerprint, lane_acquire returns PIER_LANE_FINGERPRINT, and not a
 * single pointer is handed over.
 *
 * The failure mode is "slow" (the consumer falls back to the service channel),
 * never undefined behavior. That property is the entire reason this lane is
 * allowed to exist.
 *
 * The host compares fingerprints for equality and never interprets them; it has
 * to be that way, or "add one more item to the fingerprint" would become an ABI
 * change.
 */

/** Lane protocol version. Kept separate from PIER_ABI_VERSION: the lane shape
 *  evolves independently, and a mismatch is handled differently (reject this one
 *  lane, not the whole mod). */
#define PIER_LANE_PROTOCOL 1u

/** lane_acquire return values. */
#define PIER_LANE_OK 0          /* acquired; out is filled in */
#define PIER_LANE_NOT_FOUND 1   /* nobody published this name (that mod is not installed) */
#define PIER_LANE_FINGERPRINT 2 /* published, but the fingerprint differs; degrade, hand over nothing */
#define PIER_LANE_REFUSED 3     /* bad name, self-acquire, provider disabled, or protocol mismatch */

/**
 * Reference-count hooks, executed inside the provider's own dylib.
 *
 * The loader calls them from lane_acquire and lane_release, and calls release
 * for every outstanding lease when the provider unloads or calls
 * lane_unpublish. Publishing itself does not hold a count: the loader never
 * calls release for the data handed to lane_publish, and the provider reclaims
 * that itself after unpublishing.
 *
 * These must not call back into the loader (any lane_* slot); that self-
 * deadlocks. A typical implementation is one atomic increment or decrement on
 * the provider's own refcount, touching no lock. They may run on any thread:
 * lane_acquire and lane_release are callable from any thread.
 */
typedef void (*PierLaneRefFn)(void* data);

/** How a provider describes a lane when publishing it. Every field is filled in
 *  by the provider; the loader only carries it. */
typedef struct PierLaneDesc
{
    /** sizeof(PierLaneDesc); same discipline as PierApi::struct_size. */
    uint32_t struct_size;
    /** Must equal PIER_LANE_PROTOCOL or publish is refused. */
    uint32_t protocol;
    /** Build fingerprint. 0 is reserved (it would mean "anyone may connect") and
     *  must not be used. */
    uint64_t fingerprint;
    /** The provider's state pointer, typically a raw pointer handed out by a
     *  reference-counted object. The loader does not interpret it. */
    void* data;
    /** C-layout function table. The loader neither interprets nor copies it; the
     *  provider must keep it alive until the lane is withdrawn (static storage,
     *  or an allocation deliberately never reclaimed). */
    void const* vtable;
    /** May be NULL, in which case leases are not counted and the alive flag is the
     *  only guard. */
    PierLaneRefFn retain;
    PierLaneRefFn release;
} PierLaneDesc;

/** What lane_acquire produces. */
typedef struct PierLaneRef
{
    /** sizeof(PierLaneRef), filled in by the caller before the call; the loader
     *  uses it to decide which trailing fields to write. The direction is the
     *  reverse of elsewhere because here the loader writes the caller's
     *  struct. */
    uint32_t struct_size;
    /** Used when returning the lease. 0 means nothing was acquired. */
    uint64_t lease;
    /** The provider's fingerprint. Filled in even on mismatch, for diagnostics: an
     *  operator needs to read "these two mods were built by different
     *  compilers", not the word "mismatch". */
    uint64_t fingerprint;
    void* data;
    void const* vtable;
    /**
     * Liveness flag owned by the loader; non-zero means the provider is still
     * there. The cell is never freed, so reading it after the provider unloads
     * is still legal, which is the entire reason it exists. Read it with acquire
     * before each call (the writer uses a release store; a relaxed load paired
     * with a release store does not synchronize-with).
     *
     * NULL when the fingerprint did not match.
     */
    uint32_t const* alive;
    /**
     * In-call counter, also owned by the loader and never freed. The consumer
     * increments it before entering a provider entry point and decrements after
     * returning.
     *
     * alive only rules out "the provider was already gone before the call"; it
     * does not close the window between the check and the call. Server-thread-
     * only calling rules out concurrent unload but not reentrant unload: a
     * provider entry point dispatches a command, that command unloads the
     * provider, and FreeLibrary happens underneath a stack frame still sitting
     * in provider code.
     *
     * The loader reads this counter first thing in unload and refuses to unload
     * with a reason when it is non-zero, rather than unloading and crashing.
     *
     * Raise it and then read `alive`, both sequentially consistent. The loader
     * clears `alive` and then reads this one, and with a weaker order each side
     * may miss what the other wrote.
     *
     * Appended field, guarded by struct_size: an older consumer's struct_size
     * does not reach here, the loader does not write it, and its behavior is
     * unchanged.
     */
    uint32_t* busy;
} PierLaneRef;

/*  Packet interception FFI types
 * Used by packet_hook_register / packet_conn_hook_register. See the block
 * comment on those fields in PierApi for the full contract. */

/** PierPacketEvent::direction, and the bit positions used by dir_mask. */
#define PIER_PKT_INBOUND 0  /* client -> server */
#define PIER_PKT_OUTBOUND 1 /* server -> client */

#define PIER_PKT_MASK_INBOUND (1 << PIER_PKT_INBOUND)
#define PIER_PKT_MASK_OUTBOUND (1 << PIER_PKT_OUTBOUND)

/** PierPacketCb return value. Anything else is treated as PASS. */
#define PIER_PKT_PASS 0    /* forward unchanged; `replace` output ignored */
#define PIER_PKT_REPLACE 1 /* forward the body handed to `replace` */
#define PIER_PKT_DROP 2    /* swallow the packet entirely */

/**
 * One intercepted packet. Every pointer inside is borrowed and valid only for
 * the duration of the callback. Anything kept past it must be copied.
 */
typedef struct PierPacketEvent
{
    /** sizeof(PierPacketEvent) as the LOADER knows it. Check before reading
     *  trailing fields, same discipline as PierApi::struct_size. */
    uint32_t struct_size;
    /** PIER_PKT_INBOUND / PIER_PKT_OUTBOUND. */
    int32_t direction;
    /** NetworkIdentifier::getHash() — stable for the connection's lifetime and
     *  available before the player exists, which is exactly when a login-phase
     *  rewrite needs to key its state. */
    uint64_t conn_id;
    /** "host:port" (NetworkIdentifier::getIPAndPort). */
    PierStr address;
    /** MinecraftPacketIds value decoded from the header. */
    int32_t packet_id;
    uint8_t sender_sub_id;
    uint8_t target_sub_id;
    /** Packet body, header excluded. NULL only when body_len is 0. */
    uint8_t const* body;
    size_t body_len;
} PierPacketEvent;

/**
 * Mutable header fields, pre-filled from the event. Assignments here only take
 * effect when the callback returns PIER_PKT_REPLACE.
 */
typedef struct PierPacketEdit
{
    uint32_t struct_size;
    int32_t packet_id;
    uint8_t sender_sub_id;
    uint8_t target_sub_id;
} PierPacketEdit;

/** Drop via packet_hook_unregister / packet_conn_hook_unregister. */
typedef void* PierPacketHookHandle;

/**
 * Packet interceptor. To rewrite, call `replace(replace_ctx, bytes, len)` with
 * the NEW BODY (header excluded) and return PIER_PKT_REPLACE. Calling
 * `replace` more than once keeps the last body; returning REPLACE without ever
 * calling it means "empty body".
 */
typedef int32_t (*PierPacketCb)(
    void* user,
    PierPacketEvent const* ev,
    PierPacketEdit* edit,
    void* replace_ctx,
    PierBytesSink replace
);

/** Connection lifecycle: `opened` is true on accept, false on close. */
typedef void (*PierConnCb)(void* user, uint64_t conn_id, PierStr address, bool opened);

/*  FFI types for the client capability group. The type declarations are always
 * present (they take no layout); whether the capability is available is told by
 * the client bit of PierApi.host_flags.  */
/** Opaque handle to a registered key binding owned by the loader's
 * ll::input::KeyRegistry. Drop via client_unregister_key. */
typedef void* PierKeyHandle;

/** Key action: 0 = released (up), 1 = pressed (down).
 * Mirrors ll::event::KeyInputEvent::Action. */
typedef int32_t PierKeyAction;

/** Focus impact level: 0=Neutral 1=ActivateFocus 2=DeactivateFocus.
 * Mirrors ::FocusImpact. */
typedef int32_t PierFocusImpact;

/** Callback for key press/release events. Runs on the client thread.
 *  user   — pointer passed to client_register_key
 *  action — 0=released 1=pressed (see PierKeyAction)
 *  impact — current focus impact (see PierFocusImpact) */
typedef void (*PierKeyCb)(void* user, PierKeyAction action, PierFocusImpact impact);

/** Position and size in logical GUI units from the upper left. Higher layers draw later;
 * at equal layers the most recently created surface is on top. Flags are a bit mask.
 * Hit testing uses the whole rectangle, including transparent pixels. */
typedef struct PierSurfaceLayout
{
    float x;
    float y;
    float width;
    float height;
    int32_t layer;
    uint32_t flags;
} PierSurfaceLayout;

#define PIER_SURFACE_VISIBLE 1u
#define PIER_SURFACE_INTERACTIVE 2u

/** Top-down sRGB pixels with straight alpha unless marked premultiplied. Stride is the
 * distance in bytes between rows, at least width * 4. Length must cover the last row,
 * not its padding. The producer's frame_id is echoed on events for the drawn image. */
typedef struct PierSurfaceImage
{
    uint8_t const* pixels;
    size_t length;
    size_t stride;
    uint32_t width;
    uint32_t height;
    uint32_t format;
    uint64_t frame_id;
} PierSurfaceImage;

#define PIER_SURFACE_RGBA8 0u
#define PIER_SURFACE_BGRA8 1u
#define PIER_SURFACE_BGRA8_PREMULTIPLIED 2u

/** Image pixels, not GUI units. Captured drags can go outside the image. Button is
 * 1 left, 2 right, 3 middle, 4 back, 5 forward, otherwise zero. Wheel is signed.
 * CANCEL resets all held buttons, for example when the screen changes or the queue fills. */
typedef struct PierSurfaceEvent
{
    uint64_t frame_id;
    float x;
    float y;
    uint32_t kind;
    int32_t button;
    int32_t wheel;
} PierSurfaceEvent;

#define PIER_SURFACE_MOVE 1u
#define PIER_SURFACE_DOWN 2u
#define PIER_SURFACE_UP 3u
#define PIER_SURFACE_WHEEL 4u
#define PIER_SURFACE_LEAVE 5u
#define PIER_SURFACE_CANCEL 6u

/** client_get_num keys. Each value is read from this client's own state, so on a
 *  remote server it describes what this client sees. APPEND-ONLY, like every key
 *  enumeration in this file; an unknown key makes the call return false. Keys 0 to 5
 *  and 13 to 27 read the local player and fail while the client is not in a world. */
enum PierClientNumProp
{
    PIER_CPROP_POS_X = 0, /* Actor::getFeetPos of the local player */
    PIER_CPROP_POS_Y = 1, /* feet height, the same point get_player_position reports */
    PIER_CPROP_POS_Z = 2,
    PIER_CPROP_PITCH = 3, /* Actor::getRotation, degrees; negative looks up */
    PIER_CPROP_YAW = 4, /* Actor::getRotation, degrees */
    PIER_CPROP_DIMENSION = 5, /* Actor::getDimensionId of the local player */
    PIER_CPROP_GUI_SCALE = 6, /* IClientInstance::getGuiScale */
    PIER_CPROP_SERVER_PING_MS = 7, /* IClientInstance::getServerPingTime */
    PIER_CPROP_IS_SHOWING_MENU = 8, /* IClientInstance::isShowingMenu, 1 or 0 */
    PIER_CPROP_IS_SHOWING_PAUSE_SCREEN = 9, /* IClientInstance::isShowingPauseScreen */
    PIER_CPROP_IS_PLAYING = 10, /* IClientInstance::isPlaying */
    PIER_CPROP_IS_IN_REALM = 11, /* IClientInstance::isInRealm */
    PIER_CPROP_IS_GAME_INPUT_ENABLED = 12, /* IClientInstance::isInGameInputEnabled */
    PIER_CPROP_HEALTH = 13, /* Actor::getHealth of the local player */
    PIER_CPROP_MAX_HEALTH = 14, /* Actor::getMaxHealth of the local player */
    PIER_CPROP_IS_ON_GROUND = 15, /* Actor::isOnGround of the local player */
    PIER_CPROP_IS_IN_WATER = 16, /* Actor::isInWater of the local player */
    PIER_CPROP_IS_SNEAKING = 17, /* Actor::isSneaking of the local player */
    PIER_CPROP_IS_SPRINTING = 18, /* Actor::isSprinting of the local player */
    PIER_CPROP_IS_SWIMMING = 19, /* Actor::isSwimming of the local player */
    PIER_CPROP_IS_ON_FIRE = 20, /* Actor::isOnFire of the local player */
    PIER_CPROP_IS_FLYING = 21, /* Player::isFlying of the local player */
    PIER_CPROP_GAME_TYPE = 22, /* Player::getPlayerGameType of the local player */
    PIER_CPROP_SELECTED_SLOT = 23, /* Player::getSelectedItemSlot of the local player */
    PIER_CPROP_VEL_X = 24, /* Actor::getPosDelta of the local player, blocks per tick */
    PIER_CPROP_VEL_Y = 25, /* Actor::getPosDelta, the vertical part */
    PIER_CPROP_VEL_Z = 26, /* Actor::getPosDelta, the z part */
    PIER_CPROP_XP_NEEDED_NEXT_LEVEL = 27, /* Player::getXpNeededForNextLevel of the local player */
    PIER_CPROP_IS_LEAVING_GAME = 28, /* IClientInstance::isLeavingGame */
    PIER_CPROP_IS_EXITING_LEVEL = 29, /* IClientInstance::isExitingLevel */
    PIER_CPROP_IS_IN_BED_SCREEN = 30, /* IClientInstance::isInBedScreen */
    PIER_CPROP_IS_IN_DEATH_SCREEN = 31, /* IClientInstance::isInDeathScreen */
    PIER_CPROP_IS_SHOWING_LOADING_SCREEN = 32, /* IClientInstance::isShowingLoadingScreen */
    PIER_CPROP_IS_SHOWING_PROGRESS_SCREEN = 33, /* IClientInstance::isShowingProgressScreen */
    PIER_CPROP_IS_SHOWING_WORLD_PROGRESS_SCREEN = 34,
    /* IClientInstance::isShowingWorldProgressScreen */
    PIER_CPROP_IS_SHOWING_DEATH_SCREEN = 35, /* IClientInstance::isShowingDeathScreen */
    PIER_CPROP_IS_SHOWING_SERVER_FORM = 36, /* IClientInstance::isShowingServerForm */
    PIER_CPROP_IS_IN_WORLD_WITHOUT_MENU = 37,
    /* IClientInstance::isInWorldAndNotShowingAnyMenuScreens */
    PIER_CPROP_IS_WORLD_ACTIVE = 38, /* IClientInstance::isWorldActive */
    PIER_CPROP_HAS_LEVEL = 39, /* IClientInstance::hasLevel */
    PIER_CPROP_IS_PRE_GAME = 40, /* IClientInstance::isPreGame */
    PIER_CPROP_IS_IN_MULTIPLAYER_GAME = 41, /* IClientInstance::isInMultiplayerGame */
    PIER_CPROP_IS_MULTIPLAYER_CLIENT = 42, /* IClientInstance::isMultiPlayerClient */
    PIER_CPROP_IS_PRIMARY_LEVEL_MULTIPLAYER = 43, /* IClientInstance::isPrimaryLevelMultiplayer */
    PIER_CPROP_IS_PRIMARY_LEVEL_CROSS_PLATFORM = 44,
    /* IClientInstance::isPrimaryLevelCrossPlatformMultiplayer */
    PIER_CPROP_IS_KEYBOARD_ENABLED = 45, /* IClientInstance::isKeyboardEnabled */
    PIER_CPROP_IS_USING_CONTROLLER = 46, /* IClientInstance::useController */
    PIER_CPROP_IS_USING_TOUCHSCREEN = 47, /* IClientInstance::useTouchscreen */
    PIER_CPROP_IS_MOUSE_GRABBED = 48, /* IClientInstance::getMouseGrabbed */
    PIER_CPROP_IS_MOUSE_AND_KEYBOARD = 49, /* IClientInstance::currentInputModeIsMouseAndKeyboard */
    PIER_CPROP_HAS_CONNECTED_CONTROLLER = 50, /* IClientInstance::hasConnectedController */
    PIER_CPROP_CONTROLLER_ID = 51, /* IClientInstance::getControllerId */
    PIER_CPROP_IS_TOUCH_GAMEPLAY_ALLOWED = 52, /* IClientInstance::isTouchGameplayAllowed */
    PIER_CPROP_IS_SPLIT_SCREEN_ACTIVE = 53, /* IClientInstance::isSplitScreenActive */
    PIER_CPROP_SPLIT_SCREEN_COUNT = 54, /* IClientInstance::getSplitScreenCount */
    PIER_CPROP_GUI_SCALE_OFFSET = 55, /* IClientInstance::getGuiScaleOffset */
    PIER_CPROP_IS_EDU_MODE = 56, /* IClientInstance::isEduMode */
    PIER_CPROP_IS_IN_EDITOR = 57, /* IClientInstance::isPlayerInEditor */
    PIER_CPROP_IS_READY_TO_RENDER = 58, /* IClientInstance::isReadyToRender */
    PIER_CPROP_IS_FULL_VANILLA_PACK_ON_STACK = 59, /* IClientInstance::isFullVanillaPackOnStack */
    PIER_CPROP_SERVER_CONNECTION_TIME = 60, /* IClientInstance::getServerConnectionTime */
    PIER_CPROP_REMOTE_SERVER_TIME_MS = 61, /* IClientInstance::getRemoteServerTimeMs */
    PIER_CPROP_REMOTE_SERVER_NETWORK_TIME_MS = 62, /* IClientInstance::getRemoteServerNetworkTimeMs
                                                      */
    PIER_CPROP_FRAME_ALPHA = 63, /* IClientInstance::getFrameAlpha, how far the frame is between two
                                    ticks */
    PIER_CPROP_GAME_UPDATE_SECONDS = 64, /* IClientInstance::getGameUpdateDurationInSeconds */
    PIER_CPROP_IS_PRIMARY_CLIENT = 65, /* IClientInstance::isPrimaryClient */
    PIER_CPROP_USER_ID = 66, /* IClientInstance::getUserId */
    PIER_CPROP_IS_GAMEPLAY_TIPS_ENABLED = 67, /* IClientInstance::isGamePlayTipsEnabled */
    PIER_CPROP_HAS_COMMANDS = 68, /* IClientInstance::hasCommands */
};

/** client_get_str keys. */
enum PierClientStrProp
{
    PIER_CSTR_SCREEN_NAME = 0, /* IClientInstance::getScreenName, as client_get_screen_name */
    PIER_CSTR_TOP_SCREEN_NAME = 1, /* IClientInstance::getTopScreenName */
    PIER_CSTR_PLATFORM_ID = 2, /* IClientInstance::getPlatformId */
    PIER_CSTR_PLATFORM_ONLINE_ID = 3, /* IClientInstance::getPlatformOnlineId */
    PIER_CSTR_LOCAL_XUID = 4, /* Player::getXuid of the local player; fails outside a world */
    PIER_CSTR_LOCAL_UUID = 5, /* Player::getUuid of the local player in its canonical form */
    PIER_CSTR_LOCAL_NAME_TAG = 6, /* Actor::getNameTag of the local player */
    PIER_CSTR_CLIPBOARD = 7, /* AppPlatform::getClipboardText, the system clipboard */
    PIER_CSTR_SELECTED_ITEM_ID = 8, /* Serialized item id of the local player's main hand; empty for no item */
    PIER_CSTR_TARGET_BLOCK = 9, /* Latest client block hit as decimal x y z separated by spaces; empty on a miss or entity */
    PIER_CSTR_WORLD_CAMERA = 10, /* World camera as space-separated eye, right, up, forward triples and horizontal and vertical projection scales */
    PIER_CSTR_PLACEMENT_TARGET = 11, /* Cell adjacent to the targeted block face as x y z; empty on a miss or entity */
    PIER_CSTR_LANGUAGE = 12, /* Code of the language the game is shown in, such as zh_CN; fails before it has one */
};

/*  Native escape hatch
 *
 * Every other slot in this file hands over names and ids, and the host looks the object
 * up again on each call. The native_* slots are the exception: they hand over raw
 * addresses of engine functions and engine objects, and they install native detours.
 * They exist for an engine call this table does not wrap, made by a mod that knows the
 * engine's own API and LeviLamina's.
 *
 * The host checks nothing about what a mod does with an address. The caller answers for
 * the signature and calling convention of a function, the layout of an object on this
 * exact engine build, the thread it calls on, and the lifetime of every object it was
 * handed. A pointer from native_player stays valid while that player is online, and
 * nothing here tells the mod when the player leaves. No exception and no other
 * unwinding may cross an engine function or a detour.
 *
 * The group is off unless config.json of the host sets "native_detour": true. While it
 * is off, every native_* slot except native_enabled returns PIER_NATIVE_DISABLED and
 * writes no output, and the host logs once per mod, to that mod's logger, which setting
 * to change. One switch covers the whole group, because an engine object's address
 * reaches the same memory a detour does.
 */

/** world_get_num keys, read from the Weather object of one dimension. APPEND-ONLY. */
enum PierWorldNumProp
{
    PIER_WPROP_RAIN_LEVEL = 0, /* Weather::mRainLevel, 0 for none to 1 for full rain */
    PIER_WPROP_TARGET_RAIN_LEVEL = 1, /* Weather::mTargetRainLevel, the level rain moves toward */
    PIER_WPROP_LIGHTNING_LEVEL = 2, /* Weather::mLightningLevel, 0 for none to 1 for a storm */
    PIER_WPROP_TARGET_LIGHTNING_LEVEL = 3, /* Weather::mTargetLightningLevel */
    PIER_WPROP_FOG_LEVEL = 4, /* Weather::mFogLevel */
    PIER_WPROP_SKY_FLASH_TIME = 5, /* Weather::mSkyFlashTime, ticks left of a lightning flash */
    PIER_WPROP_WEATHER_TICK = 6, /* Weather::mTick */
};

/** native_* return codes. */
/* md_retire_dimension. A caller keeps what it holds about the dimension on every answer
 * but OK: the others changed nothing. */
#define PIER_RETIRE_OK 0          /* retired: dropped from the config, the tables and the factory */
#define PIER_RETIRE_NOT_FOUND 1   /* the host has no dimension of this name; also a second call */
#define PIER_RETIRE_UNVERIFIED 2  /* its id could not be confirmed against the config */
#define PIER_RETIRE_SAVE_FAILED 3 /* dimension_config.json could not be written */
#define PIER_RETIRE_UNAVAILABLE 4 /* this host was built without the dimension capability */

#define PIER_NATIVE_OK 0        /* done; the outputs are written */
#define PIER_NATIVE_DISABLED 1  /* config.json of the host does not set native_detour to true */
#define PIER_NATIVE_NOT_FOUND 2 /* no such symbol, pattern match, export, object or actor now */
#define PIER_NATIVE_REFUSED 3   /* a null or malformed argument, an unknown kind, a foreign id */
#define PIER_NATIVE_FAILED 4    /* the engine-side call failed: a detour that did not install */

/** native_object kinds. */
enum PierNativeObject
{
    PIER_NATIVE_OBJ_MINECRAFT = 0, /* ll::service::getMinecraft */
    PIER_NATIVE_OBJ_LEVEL = 1, /* ll::service::getLevel */
    PIER_NATIVE_OBJ_SERVER_NETWORK_HANDLER = 2, /* ll::service::getServerNetworkHandler */
    PIER_NATIVE_OBJ_SERVER_INSTANCE = 3, /* ll::service::getServerInstance */
    PIER_NATIVE_OBJ_COMMAND_REGISTRY = 4, /* ll::service::getCommandRegistry */
    PIER_NATIVE_OBJ_NETWORK_SYSTEM = 5, /* ll::service::getNetworkSystem */
    PIER_NATIVE_OBJ_DB_STORAGE = 6, /* ll::service::getDBStorage */
    PIER_NATIVE_OBJ_CLIENT_INSTANCE = 7, /* ll::service::getClientInstance, client hosts */
    PIER_NATIVE_OBJ_MULTIPLAYER_LEVEL = 8, /* ll::service::getMultiPlayerLevel, client hosts:
                                              the level the client renders */
};

/*  Property and action keys. APPEND-ONLY: never renumber or remove. Unknown
 * values make the call return false; a safe SDK layer maps that to an
 * "unsupported" error, which is the forward-compatibility negotiation.  */

/** player_get_num / player_set_num keys. (G)=get-only, (S)=settable. */
enum PierPlayerNumProp
{
    PIER_PPROP_GAME_TYPE = 0, /* (G) Player::getPlayerGameType; write via player_set_gamemode */
    PIER_PPROP_LEVEL = 1, /* (S) attribute Player::LEVEL() */
    PIER_PPROP_EXPERIENCE = 2, /* (S) attribute Player::EXPERIENCE() (progress 0..1) */
    PIER_PPROP_HUNGER = 3, /* (S) attribute Player::HUNGER() */
    PIER_PPROP_SATURATION = 4, /* (S) attribute Player::SATURATION() */
    PIER_PPROP_EXHAUSTION = 5, /* (S) attribute Player::EXHAUSTION() */
    PIER_PPROP_XP_NEEDED_NEXT_LEVEL = 6, /* (G) Player::getXpNeededForNextLevel */
    PIER_PPROP_LUCK = 7, /* (G) Player::getLuck */
    PIER_PPROP_SELECTED_SLOT = 8, /* (G) Player::getSelectedItemSlot; set via player_set_selected_slot */
    PIER_PPROP_IS_OPERATOR = 9, /* (G) Player::isOperator */
    PIER_PPROP_CAN_USE_OPERATOR_BLOCKS = 10, /* (G) Player::canUseOperatorBlocks */
    PIER_PPROP_IS_FLYING = 11, /* (G) Player::isFlying */
    PIER_PPROP_CAN_JUMP = 12, /* (G) Player::canJump */
    PIER_PPROP_IS_EMOTING = 13, /* (G) Player::isEmoting */
    PIER_PPROP_IS_IN_RAID = 14, /* (G) Player feet inside the bounds of an ongoing raid */
    PIER_PPROP_IS_HURT = 15, /* (G) Player::isHurt */
    PIER_PPROP_IS_SCOPING = 16, /* (G) Player::isScoping */
    PIER_PPROP_CAN_SLEEP = 17, /* (G) Player::canSleep */
    PIER_PPROP_HAS_RESPAWN_POSITION = 18, /* (G) Player::hasRespawnPosition */
    PIER_PPROP_CLIENT_SUB_ID = 19, /* (G) Player::getClientSubId */
    PIER_PPROP_CAN_USE_ABILITY = 20,
    /* (G) Player::canUseAbility needs an ability index: use player_can_use_ability */
    /*  Appended: player gap fill  */
    PIER_PPROP_DIRECTION = 21, /* (G) Player::getDirection (0=S,1=W,2=N,3=E) */
    PIER_PPROP_CHUNK_RADIUS = 22, /* (G) Player::getChunkRadius */
    PIER_PPROP_NETWORK_RTT = 23, /* (G) getNetworkStatus().mPing (ms) */
    PIER_PPROP_PLATFORM = 24, /* (G) Player::getPlatform */
    PIER_PPROP_ENCHANTMENT_SEED = 25, /* (G) Player::getEnchantmentSeed */
    PIER_PPROP_IS_USING_ITEM = 26, /* (G) Player::isUsingItem */
    PIER_PPROP_IS_BLOCKING = 27, /* (G) Player::isBlocking */
    PIER_PPROP_IS_GLIDING = 28, /* (G) Player::isGliding */
    PIER_PPROP_IS_SWIMMING = 29, /* (G) Player::isSwimming */
    PIER_PPROP_PERMISSION_LEVEL = 30, /* (G) Player::getPlayerPermissionLevel */
    PIER_PPROP_SCORE = 31, /* (G) Player::getScore */
    PIER_PPROP_FALL_DISTANCE = 32, /* (G) Actor::getFallDistance */
    PIER_PPROP_IS_DEAD = 33, /* (G) Actor::isDead */
    PIER_PPROP_HAS_DIED_BEFORE = 34, /* (G) Player::hasDiedBefore */
    PIER_PPROP_DIMENSION = 35, /* (G) Actor::getDimensionId */
    PIER_PPROP_IS_INITIALIZED = 36, /* (G) Player::isPlayerInitialized; 1 for a simulated player */
    PIER_PPROP_IS_SLEEPING = 37, /* (G) Player::isSleeping */
    PIER_PPROP_IS_SIMULATED = 38, /* (G) Actor::isSimulatedPlayer */
    PIER_PPROP_ITEM_USE_DURATION = 39, /* (G) Player::getItemUseDuration, in ticks */
    PIER_PPROP_XP_EARNED_AT_LEVEL = 40, /* (G) Player::getXpEarnedAtCurrentLevel */
    PIER_PPROP_CAN_FLY = 41, /* (G) Actor::canFly */
    PIER_PPROP_INPUT_LOCKS = 42, /* (G) the PIER_INPUT_* categories the server has locked, bit n for category n; write via player_set_input_lock */
};

/** player_set_input_lock: which of the player's own inputs, as the engine groups them. */
#define PIER_INPUT_CAMERA 1
#define PIER_INPUT_MOVEMENT 2 /* 4 to 8 together */
#define PIER_INPUT_LATERAL_MOVEMENT 4
#define PIER_INPUT_SNEAK 5 /* flying down as well */
#define PIER_INPUT_JUMP 6  /* flying up as well */
#define PIER_INPUT_MOUNT 7
#define PIER_INPUT_DISMOUNT 8
#define PIER_INPUT_MOVE_FORWARD 9
#define PIER_INPUT_MOVE_BACKWARD 10
#define PIER_INPUT_MOVE_LEFT 11
#define PIER_INPUT_MOVE_RIGHT 12

/** player_get_str keys. */
enum PierPlayerStrProp
{
    PIER_PSTR_REAL_NAME = 0, /* Player::getRealName */
    PIER_PSTR_UUID = 1, /* Player::getUuid().asString() */
    PIER_PSTR_XUID = 2, /* Player::getXuid */
    PIER_PSTR_IP_AND_PORT = 3, /* Player::getIPAndPort */
    PIER_PSTR_LOCALE_CODE = 4, /* Player::getLocaleCode */
    PIER_PSTR_NAME_TAG = 5, /* Actor::getNameTag (display name) */
    /*  Appended  */
    PIER_PSTR_LAST_DEATH_POS = 6, /* SNBT {x,y,z} or "" if none */
    PIER_PSTR_LAST_DEATH_DIMENSION = 7, /* dimension id as string */
    PIER_PSTR_NETWORK_STATUS = 8, /* SNBT {ping,avg_ping,packet_loss,max_ping} */
    PIER_PSTR_PLATFORM_ONLINE_ID = 9, /* Player::getPlatformOnlineId */
    PIER_PSTR_RESPAWN_POS = 10, /* Expected respawn location as SNBT {x,y,z,dim}. Players without
                                   a personal respawn position use the world spawn. See
                                   PIER_PPROP_HAS_RESPAWN_POSITION. */
    PIER_PSTR_SELECTED_ITEM = 11, /* Player::getSelectedItem as item SNBT */
    PIER_PSTR_DEVICE_MODEL = 12, /* ConnectionRequest::getDeviceModel; fails for a player with no
                                    connection request */
    PIER_PSTR_PERSONAL_SPAWN = 13, /* raw player spawn point, empty if absent; not the world fallback */
};

/** actor_get_num / actor_set_num keys. (S)=settable via actor_set_num. */
enum PierActorNumProp
{
    PIER_APROP_POS_X = 0, /* (G) Actor::getPosition().x (feet: getFeetPos for players; POS_* uses getPosition) */
    PIER_APROP_POS_Y = 1, /* (G) */
    PIER_APROP_POS_Z = 2, /* (G) */
    PIER_APROP_ROT_PITCH = 3, /* (G) Actor::getRotation().x */
    PIER_APROP_ROT_YAW = 4, /* (G) Actor::getRotation().y */
    PIER_APROP_DIMENSION = 5, /* (G) Actor::getDimensionId */
    PIER_APROP_HEALTH = 6, /* (G) Actor::getHealth; heal/hurt via actions */
    PIER_APROP_MAX_HEALTH = 7, /* (G) Actor::getMaxHealth */
    PIER_APROP_IS_ALIVE = 8, /* (G) Actor::isAlive */
    PIER_APROP_IS_ON_GROUND = 9, /* (G) Actor::isOnGround */
    PIER_APROP_IS_IN_WATER = 10, /* (G) Actor::isInWater */
    PIER_APROP_IS_IN_LAVA = 11, /* (G) Actor::isInLava */
    PIER_APROP_IS_ON_FIRE = 12, /* (G) Actor::isOnFire */
    PIER_APROP_IS_INVISIBLE = 13, /* (G) Actor::isInvisible */
    PIER_APROP_IS_SNEAKING = 14, /* (G) Actor::isSneaking */
    PIER_APROP_IS_BABY = 15, /* (G) Actor::isBaby */
    PIER_APROP_IS_RIDING = 16, /* (G) Actor::isRiding */
    PIER_APROP_IS_TAME = 17, /* (G) Actor::isTame */
    PIER_APROP_SPEED = 18, /* (G) Actor::getSpeedInMetersPerSecond */
    /*  Appended: actor gap fill  */
    PIER_APROP_VIEW_X = 19, /* (G) Actor::getViewVector().x */
    PIER_APROP_VIEW_Y = 20, /* (G) Actor::getViewVector().y */
    PIER_APROP_VIEW_Z = 21, /* (G) Actor::getViewVector().z */
    PIER_APROP_VEL_X = 22, /* (G) Actor::getVelocity().x */
    PIER_APROP_VEL_Y = 23, /* (G) Actor::getVelocity().y */
    PIER_APROP_VEL_Z = 24, /* (G) Actor::getVelocity().z */
    PIER_APROP_HEAD_X = 25, /* (G) Actor::getHeadPos().x */
    PIER_APROP_HEAD_Y = 26, /* (G) Actor::getHeadPos().y */
    PIER_APROP_HEAD_Z = 27, /* (G) Actor::getHeadPos().z */
    PIER_APROP_FEET_X = 28, /* (G) Actor::getFeetPos().x */
    PIER_APROP_FEET_Y = 29, /* (G) Actor::getFeetPos().y */
    PIER_APROP_FEET_Z = 30, /* (G) Actor::getFeetPos().z */
    PIER_APROP_FALL_DISTANCE = 31, /* (G) Actor::getFallDistance */
    PIER_APROP_IS_PERSISTENT = 32, /* (G) Actor::isPersistent */
    PIER_APROP_IS_LEASHED = 33, /* (G) Actor::isLeashed */
    PIER_APROP_IS_INVULNERABLE = 34, /* (G) Actor::isInvulnerable */
    PIER_APROP_VARIANT = 35, /* (G) Actor::getVariant */
    PIER_APROP_MARK_VARIANT = 36, /* (G) Actor::getMarkVariant */
    PIER_APROP_SCALE = 37, /* (G) Actor::getScaleFactor */
    PIER_APROP_BRIGHTNESS = 38, /* (G) Actor::getBrightness */
    PIER_APROP_RADIUS = 39, /* (G) Actor::getRadius */
    PIER_APROP_HAS_TOTEM = 40, /* (G) Actor::hasTotemEquipped */
    PIER_APROP_IS_IN_RAIN = 41, /* (G) Actor::isInRain */
    PIER_APROP_IS_IN_SNOW = 42, /* (G) Actor::isInSnow */
    PIER_APROP_IS_IN_THUNDERSTORM = 43, /* (G) Actor::isInThunderstorm */
    PIER_APROP_IS_FROZEN = 44, /* (G) Actor::isFrozen */
    PIER_APROP_IS_IN_LOVE = 45, /* (G) Actor::isInLove */
    PIER_APROP_DEATH_TIME = 46, /* (G) Actor::getDeathTime */
    PIER_APROP_HAS_PASSENGER = 47, /* (G) Actor::hasPassenger */
    PIER_APROP_IS_SPRINTING = 48, /* Actor::isSprinting */
    PIER_APROP_IS_SWIMMING = 49, /* Actor::isSwimming */
    PIER_APROP_IS_SLEEPING = 50, /* Actor::isSleeping */
    PIER_APROP_IS_SITTING = 51, /* Actor::isSitting */
    PIER_APROP_IS_ANGRY = 52, /* Actor::isAngry */
    PIER_APROP_STRENGTH = 53, /* Actor::getStrength */
    PIER_APROP_IS_PLAYER = 54, /* Actor::isPlayer */
    PIER_APROP_IS_SIMULATED_PLAYER = 55, /* Actor::isSimulatedPlayer */
    PIER_APROP_ENTITY_TYPE = 56, /* Actor::getEntityTypeId, the bits of an entity entry of
                                    registry_list */
    PIER_APROP_CAN_FLY = 57, /* Actor::canFly */
    PIER_APROP_IS_SURFACE_MOB = 58, /* Surface classification recorded by the spawner. */
};

/** actor_get_str keys. */
enum PierActorStrProp
{
    PIER_ASTR_TYPE_NAME = 0, /* Actor::getTypeName */
    PIER_ASTR_NAME_TAG = 1, /* Actor::getNameTag */
    /*  Appended  */
    PIER_ASTR_SCORE_TAG = 2, /* Only actors with synchronized Score data. */
    PIER_ASTR_FILTERED_NAME = 3, /* Actor::getFilteredNameTag */
    PIER_ASTR_TAGS = 4, /* Actor::getTags as a JSON array of strings */
    PIER_ASTR_OWNER_ID = 5, /* Actor::getOwnerId as a decimal actor id, -1 when it has none */
};


/** block_get_num keys. */
enum PierBlockNumProp
{
    PIER_BPROP_IS_AIR = 0, /* Block::isAir */
    PIER_BPROP_DATA = 1, /* Block::getData (legacy data value) */
    PIER_BPROP_BLOCK_ITEM_ID = 2, /* Block::getBlockItemId */
    PIER_BPROP_IS_CRAFTING_BLOCK = 3, /* Block::isCraftingBlock */
    PIER_BPROP_IS_INTERACTIVE_BLOCK = 4, /* Block::isInteractiveBlock */
    PIER_BPROP_HAS_BLOCK_ENTITY = 5, /* BlockSource::getBlockEntity(pos) != null */
    /*  Appended: block gap fill  */
    PIER_BPROP_LIGHT = 6, /* Block::getLight */
    PIER_BPROP_LIGHT_EMISSION = 7, /* Block::getLightEmission */
    PIER_BPROP_DESTROY_SPEED = 8, /* Block::getDestroySpeed */
    PIER_BPROP_EXPLOSION_RESISTANCE = 9, /* Block::getExplosionResistance */
    PIER_BPROP_FRICTION = 10, /* Block::getFriction */
    PIER_BPROP_IS_CONTAINER = 11, /* Block::isContainerBlock */
    PIER_BPROP_IS_DOOR = 12, /* BlockProperty::Door */
    PIER_BPROP_IS_FENCE = 13, /* Block::isFenceBlock */
    PIER_BPROP_IS_RAIL = 14, /* Block::isRailBlock */
    PIER_BPROP_IS_SLAB = 15, /* Block::isSlabBlock */
    PIER_BPROP_IS_STAIR = 16, /* BlockProperty::Stair */
    PIER_BPROP_IS_WALL = 17, /* Block::isWallBlock */
    PIER_BPROP_IS_CROP = 18, /* Block::isCropBlock */
    PIER_BPROP_IS_UNBREAKABLE = 19, /* Block::isUnbreakable */
    PIER_BPROP_REDSTONE_SIGNAL = 20, /* Block::getDirectSignal */
    PIER_BPROP_COMPARATOR_SIGNAL = 21, /* Block::getComparatorSignal */
    PIER_BPROP_IS_SIGNAL_SOURCE = 22, /* Block::isSignalSource */
    PIER_BPROP_VARIANT = 23, /* Block::getVariant */
    PIER_BPROP_BURN_ODDS = 24, /* Block::getBurnOdds */
    PIER_BPROP_FLAME_ODDS = 25, /* Block::getFlameOdds */
    PIER_BPROP_BOUNCINESS = 26, /* Block::getBounciness */
    PIER_BPROP_IS_SOLID = 27, /* Block::isSolid */
    PIER_BPROP_REQUIRES_TOOL = 28, /* Block::requiresCorrectToolForDrops */
    PIER_BPROP_IS_THIN_FENCE = 29, /* BlockType::isThinFenceBlock */
    PIER_BPROP_IS_LEVER = 30, /* BlockType::isLeverBlock */
    PIER_BPROP_IS_STEM = 31, /* BlockType::isStemBlock */
    PIER_BPROP_CAN_INSTATICK = 32, /* BlockType::canInstatick */
    PIER_BPROP_MAP_COLOR = 33, /* BlockType::getMapColor as 0xRRGGBB */
    PIER_BPROP_SUPPORTS_TOP = 34, /* Top face supplies any block support. */
    PIER_BPROP_NETWORK_ID = 35, /* Unsigned network ID of the current block permutation. */
    PIER_BPROP_RAW_BRIGHTNESS = 36, /* Cell brightness with the current sky darkening applied. */
    PIER_BPROP_HAS_COMPARATOR_SIGNAL = 37, /* Whether the block provides comparator output. */
};

/** block_get_str keys. */
enum PierBlockStrProp
{
    PIER_BSTR_TYPE_NAME = 0, /* Block::getTypeName */
    PIER_BSTR_SNBT = 1, /* Block::mSerializationId → SNBT {name,states,version} */
    PIER_BSTR_DESCRIPTION_ID = 2, /* Block::getDescriptionId */
    PIER_BSTR_DEBUG_STRING = 3, /* Block::toDebugString */
    PIER_BSTR_TAGS = 4, /* Block::mTags → SNBT string list ["a","b"] */
    /*  Appended  */
    PIER_BSTR_STATE = 5, /* SNBT {state_name:value,…} all block states */
    PIER_BSTR_COLLISION_SHAPE = 6, /* SNBT [{min:[x,y,z],max:[x,y,z]},…] */
    PIER_BSTR_OUTLINE_SHAPE = 7, /* SNBT [{min,max}] render outline */
    PIER_BSTR_DISPLAY_NAME = 8, /* Block::getDisplayName */
};


/** item_get_num keys (query a transient ItemStack rebuilt from SNBT). */
enum PierItemNumProp
{
    PIER_IPROP_COUNT = 0, /* ItemStackBase::mCount */
    PIER_IPROP_MAX_STACK_SIZE = 1, /* ItemStackBase::getMaxStackSize */
    PIER_IPROP_AUX_VALUE = 2, /* ItemStackBase::getAuxValue */
    PIER_IPROP_ID = 3, /* ItemStackBase::getId */
    PIER_IPROP_DAMAGE = 4, /* ItemStackBase::getDamageValue */
    PIER_IPROP_IS_NULL = 5, /* ItemStackBase::isNull */
    PIER_IPROP_IS_BLOCK = 6, /* ItemStackBase::isBlock */
    PIER_IPROP_IS_ENCHANTED = 7, /* ItemStackBase::isEnchanted */
    PIER_IPROP_IS_ARMOR = 8, /* ItemStackBase::isArmorItem */
    PIER_IPROP_IS_DAMAGEABLE = 9, /* ItemStackBase::isDamageableItem */
    PIER_IPROP_IS_DAMAGED = 10, /* ItemStackBase::isDamaged */
    /*  Appended: item gap fill  */
    PIER_IPROP_MAX_DAMAGE = 11, /* ItemStackBase::getMaxDamage */
    PIER_IPROP_IS_UNBREAKABLE = 12, /* ItemStackBase::isUnbreakable */
    PIER_IPROP_HAS_DURABILITY = 13, /* ItemStackBase::hasDurability */
    PIER_IPROP_IS_POTION = 14, /* ItemStackBase::isPotionItem */
    PIER_IPROP_IS_THROWABLE = 15, /* ItemStackBase::isThrowable */
    PIER_IPROP_IS_FIRE_RESISTANT = 16, /* ItemStackBase::isFireResistant */
    PIER_IPROP_ATTACK_DAMAGE = 17, /* ItemStackBase::getAttackDamage */
    PIER_IPROP_REPAIR_COST = 18, /* ItemStackBase::getBaseRepairCost */
    PIER_IPROP_ENCHANT_VALUE = 19, /* ItemStackBase::getEnchantValue */
    PIER_IPROP_IS_STACKABLE = 20, /* ItemStackBase::isStackable */
    PIER_IPROP_IS_MUSIC_DISC = 21, /* ItemStackBase::isMusicDiscItem */
    PIER_IPROP_IS_OFFHAND = 22, /* ItemStackBase::isOffhandItem */
    PIER_IPROP_USE_DURATION = 23, /* ItemStackBase::getMaxUseDuration */
    PIER_IPROP_IS_GLINT = 24, /* ItemStackBase::isGlint */
    PIER_IPROP_IS_BUNDLE = 25, /* ItemStackBase::isBundle */
    PIER_IPROP_HAS_USER_DATA = 26, /* ItemStackBase::hasUserData */
    PIER_IPROP_HAS_CUSTOM_NAME = 27, /* ItemStackBase::hasCustomHoverName */
    PIER_IPROP_IS_FOOD = 28, /* Item::isFood */
    PIER_IPROP_IS_DYEABLE = 29, /* Item::isDyeable */
    PIER_IPROP_IS_HAND_EQUIPPED = 30, /* Item::isHandEquipped */
    PIER_IPROP_IS_LIQUID_CLIP = 31, /* Item::isLiquidClipItem */
    PIER_IPROP_IS_STACKED_BY_DATA = 32, /* Item::isStackedByData */
    PIER_IPROP_COOLDOWN_DURATION = 33, /* Item::getCooldownDuration, in ticks */
    PIER_IPROP_IS_COMPONENT_BASED = 34, /* Item::isComponentBased */
    PIER_IPROP_IS_HUMANOID_ARMOR = 35, /* Item::isHumanoidArmor */
    PIER_IPROP_ARMOR_VALUE = 36, /* Item::getArmorValue */
    PIER_IPROP_CAN_BE_DEPLETED = 37, /* Item::canBeDepleted */
    PIER_IPROP_IS_USEABLE = 38, /* Item::isUseable */
    PIER_IPROP_CAN_DESTROY_IN_CREATIVE = 39, /* Item::canDestroyInCreative */
    PIER_IPROP_SHOWS_DURABILITY_IN_CREATIVE = 40, /* Item::showsDurabilityInCreative */
};

/** item_get_str keys. */
enum PierItemStrProp
{
    PIER_ISTR_TYPE_NAME = 0, /* ItemStackBase::getTypeName ("minecraft:apple") */
    PIER_ISTR_NAME = 1, /* ItemStackBase::getName (display) */
    PIER_ISTR_CUSTOM_NAME = 2, /* ItemStackBase::getCustomName */
    PIER_ISTR_RAW_NAME_ID = 3, /* ItemStackBase::getRawNameId */
    /*  Appended  */
    PIER_ISTR_LORE = 4, /* SNBT list ["l1","l2"]  ItemStackBase::getCustomLore */
    PIER_ISTR_CAN_DESTROY = 5, /* SNBT list ["minecraft:stone",…] */
    PIER_ISTR_CAN_PLACE_ON = 6, /* SNBT list */
    PIER_ISTR_USER_DATA = 7, /* full NBT user data as SNBT */
    PIER_ISTR_HOVER_NAME = 8, /* ItemStackBase::getHoverName */
    PIER_ISTR_EFFECT_NAME = 9, /* ItemStackBase::getEffectName */
    PIER_ISTR_COLOR = 10, /* SNBT {r,g,b}  ItemStackBase::getColor */
};



/** sys_info_str keys. */
/** Per-dimension behavior rules for md_set_dimension_rule.
 *
 *  These are deliberately NOT a mirror of any engine enum: they name things
 *  the loader intercepts itself. Values are ABI — append only, never renumber.
 */
enum PierDimRule
{
    PIER_DIMRULE_SPAWN_MONSTER = 0, /* natural hostile spawns */
    PIER_DIMRULE_SPAWN_ANIMAL = 1, /* natural passive spawns */
    PIER_DIMRULE_SPAWN_SPAWNER = 2, /* spawns from mob spawners */
    PIER_DIMRULE_EXPLODE_BLOCKS = 3, /* explosions damaging terrain */
    PIER_DIMRULE_FIRE_SPREAD = 4, /* fire spreading to neighbours */
    PIER_DIMRULE_MOB_GRIEFING = 5, /* mobs changing blocks */
    PIER_DIMRULE_PROJECTILE = 6, /* projectile spawns */
    /*  Second batch; hook points follow LegacyScriptEngine's same-named events  */
    PIER_DIMRULE_PISTON_PUSH = 7, /* pistons moving blocks */
    PIER_DIMRULE_LIQUID_FLOW = 8, /* water/lava spreading */
    PIER_DIMRULE_FARMLAND_DECAY = 9, /* farmland trampled back to dirt */
    PIER_DIMRULE_RIDE = 10, /* mounting boats/minecarts/animals */
    /* Cell boundaries registered by md_set_dimension_cells. */
    /* Pistons moving blocks ACROSS a plot boundary. Distinct from
     * PIER_DIMRULE_PISTON_PUSH, which disables pistons for the whole
     * dimension: this one leaves them working inside a plot and only refuses
     * the push that would cross the edge. Both apply — either one denying is
     * enough to stop the push. Inert in dimensions with no registered grid. */
    PIER_DIMRULE_PISTON_CROSS_CELL = 11,
    /* The same value under the spelling a plot world uses. Both names are permanent:
     * removing one is a deletion, which §2.2 makes advance both version numbers. */
    PIER_DIMRULE_PISTON_CROSS_PLOT = 11, /* RETIRED since 26.20.3, use PIER_DIMRULE_PISTON_CROSS_CELL */
    /* Entities crossing a plot boundary. Players and ridden vehicles are
     * never confined — see CellConfine.cpp for why. */
    PIER_DIMRULE_ENTITY_CROSS_CELL = 12,
    PIER_DIMRULE_ENTITY_CROSS_PLOT = 12, /* RETIRED since 26.20.3, use PIER_DIMRULE_ENTITY_CROSS_CELL */
};

enum PierSysInfoProp
{
    PIER_SYS_OS_NAME = 0, /* sys_utils::getSystemName */
    PIER_SYS_OS_VERSION = 1, /* sys_utils::getSystemVersion → string */
    PIER_SYS_LOCALE = 2, /* sys_utils::getSystemLocaleCode */
    PIER_SYS_LOCAL_TIME = 3, /* sys_utils::getLocalTime → SNBT {year,month,day,hour,minute,second,ms} */
    PIER_SYS_PROCESS_ID = 4, /* the id of the server process */
};

/** server_info_str keys. */
enum PierServerInfoProp
{
    PIER_SRV_BDS_VERSION = 0, /* Version string of the running game. */
    PIER_SRV_PROTOCOL_VERSION = 1, /* Network protocol of the running host, independent of the save. */
    PIER_SRV_LEVEL_PROTOCOL_VERSION = 2, /* Network protocol last written to the save. */
    PIER_SRV_GAME_SEM_VERSION = 3, /* Game version of the running host as major.minor.patch. */
    PIER_SRV_LOADER_VERSION = 4, /* ll::getLoaderVersion, the running LeviLamina */
    PIER_SRV_LEVEL_NAME = 5, /* LevelData::mLevelName, the world name */
    PIER_SRV_IS_HARDCORE = 6, /* LevelData::mIsHardcore, "1" or "0" */
    PIER_SRV_WORLD_START_COUNT = 7, /* LevelData::mWorldStartCount, how many times the world was
                                       opened */
    PIER_SRV_EDUCATION_FEATURES = 8, /* LevelData::mEducationFeaturesEnabled, "1" or "0" */
    PIER_SRV_CURRENT_SERVER_TICK = 9, /* Decimal tick ID from the authoritative Level::getCurrentServerTick. */
};

/**
 * Function table handed to the mod at load time.
 * Pointer remains valid for the whole lifetime of the mod.
 */
/*
 * Before adding a slot, read the existing slot names. A slot that duplicates
 * another under a different name compiles, and the two implementations then
 * drift apart with nothing to say which one is right.
 *
 * Check these three catch-all slots first, they cover a lot of ground:
 *
 *   actor_*          one slot per verb: actor_despawn, actor_heal, actor_teleport, ...
 *   actor_get_num    position, health, rotation, misc numbers (PIER_APROP_*)
 *   list_actors      every actor in a dimension, with type names
 *
 * A stem-matching duplicate detector was tried and produced too much noise to
 * be usable (actor_get_* alone pairs up into a screenful), so this is prose
 * rather than a script.
 */
/** legacymoney event types, used by the server-side economy capability. */
typedef enum PierMoneyEvent
{
    PIER_MONEY_SET = 0,
    PIER_MONEY_ADD = 1,
    PIER_MONEY_REDUCE = 2,
    PIER_MONEY_TRANS = 3
} PierMoneyEvent;

/**
 * legacymoney event callback. Return false to veto the change; only the before
 * callback's return value is honoured, an after callback's is ignored.
 *
 * from and to are less obvious than their names suggest. This is LegacyMoney's
 * own shape, forwarded as-is rather than "corrected":
 *
 *   - PIER_MONEY_TRANS: from is the payer, to the payee, both non-empty.
 *   - PIER_MONEY_ADD / REDUCE / SET: from is always the empty string and to is
 *     the xuid being operated on, including for REDUCE, where the money is
 *     taken from to. To learn whose balance changed, always read to.
 *
 * value is the delta for ADD, REDUCE and TRANS, and the target balance (not a
 * delta) for SET.
 *
 * Every mod's callback is invoked; an earlier veto does not skip the rest, so
 * the outcome does not depend on registration order. The change is vetoed if
 * any callback returns false.
 */
typedef bool (*PierMoneyCb)(PierMoneyEvent type, PierStr from, PierStr to, int64_t value);

#define PIER_ENGINE_PUSH 1
#define PIER_ENGINE_VISIBILITY 2
#define PIER_ENGINE_CIRCUIT 3
#define PIER_ENGINE_RECIPIENTS 4
#define PIER_ENGINE_NETWORKING 5
#define PIER_ENGINE_PLAYERS 6
#define PIER_ENGINE_CHUNK_CHOICE 7
#define PIER_ENGINE_RANDOM_TICKS 8
#define PIER_ENGINE_PUBLISHER 9
#define PIER_ENGINE_WAYPOINT_GROUP 10
#define PIER_ENGINE_WAYPOINT_STYLE 11
#define PIER_ENGINE_LOCATOR 12
#define PIER_ENGINE_FRAME 13
#define PIER_ENGINE_LOCATOR_BAR 14

/** World-space coordinates carried by engine callbacks. */
typedef struct PierEngineVec3
{
    float x, y, z;
} PierEngineVec3;
/** Horizontal chunk coordinates. */
typedef struct PierChunkPos
{
    int32_t x, z;
} PierChunkPos;
/** Integer block coordinates. */
typedef struct PierEngineCell
{
    int32_t x, y, z;
} PierEngineCell;
/** An entity push. With vector_push set, delta is the applied impulse. Otherwise other is valid. */
typedef struct PierEnginePush
{
    PierActorId owner, other;
    PierEngineVec3 delta;
    bool vector_push, owner_is_player, other_is_player, self_only;
} PierEnginePush;
/** A visibility query. result is negative before lookup and holds the native answer afterward. */
typedef struct PierVisibilityQuery
{
    int32_t dimension;
    PierEngineVec3 center, min, max;
    float result;
} PierVisibilityQuery;
/** A pending circuit update and an associated component at target. */
typedef struct PierCircuitLink
{
    PierEngineCell source, target;
    bool present, pending_add;
} PierCircuitLink;
/** A potential packet recipient. Excluded players are omitted before this callback. */
typedef struct PierPacketRecipient
{
    PierActorId actor, player;
    int32_t dimension, packet_id;
    uint32_t subclient;
    bool is_actor, tracking;
} PierPacketRecipient;
/** One player iteration or count. dimension is used only during iteration. */
typedef struct PierPlayerIteration
{
    int32_t dimension;
    bool counting;
} PierPlayerIteration;
/** A chunk choice. Source identifies a live source and may be reused after world shutdown.
 * copy_keys writes up to capacity positions and returns the live map size. next_index draws
 * from the native generator. Call either function only within this callback on its thread. */
typedef struct PierChunkChoice
{
    uint64_t source, count;
    void* context;
    size_t (*copy_keys)(void* context, PierChunkPos* output, size_t capacity);
    uint64_t (*next_index)(void* context);
} PierChunkChoice;
/** action 0 retains engine selection, 1 returns an empty result, 2 resolves a loaded chunk. */
typedef struct PierChunkSelection
{
    int32_t action;
    PierChunkPos position;
} PierChunkSelection;
/** One local block index to prefetch. index packs x, z and y in three four-bit fields. */
typedef struct PierTickLocation
{
    uint32_t subchunk;
    uint16_t index;
} PierTickLocation;
/** A chunk after its spawn callback. The seed is sampled without advancing it. prefetch reads
 * the supplied local indices in stages. Both the context and function expire on return. */
typedef struct PierRandomTickAccess
{
    uint32_t seed, layers, speed;
    void* context;
    void (*prefetch)(void* context, const PierTickLocation* locations, size_t count);
} PierRandomTickAccess;
/** A publisher's live or parked chunk. state 0 is outside the view, 1 loading, 2 sendable. */
typedef struct PierPublishedChunk
{
    PierActorId player;
    PierChunkPos center, position;
    int32_t dimension, chunk_dimension, state;
    uint32_t radius;
    bool parked, view_changed, biome_override;
} PierPublishedChunk;
/** The manager's current locator bar and whether a live player still needs a waypoint. */
typedef struct PierWaypointGroup
{
    PierActorId viewer;
    bool unchanged, missing_player;
} PierWaypointGroup;
/** One player's locator bar, before the engine puts the other players on it. */
typedef struct PierLocatorBar
{
    PierActorId viewer;
    int32_t dimension;
} PierLocatorBar;
/** One distance band and its native icon size. A missing upper bound leaves the band open. */
typedef struct PierWaypointTexture
{
    int32_t lower, upper;
    bool bounded;
    float width, height;
} PierWaypointTexture;
/** A waypoint update for one viewer. Textures are borrowed during the callback. */
typedef struct PierWaypointView
{
    PierActorId viewer;
    float distance;
    bool visible;
    const PierWaypointTexture* textures;
    size_t count;
} PierWaypointView;
/** action 0 preserves native behavior, 1 clears the texture, 2 selects index. When handled,
 * visibility is applied and the selected texture supplies the icon size. */
typedef struct PierWaypointStyle
{
    int32_t action;
    size_t index;
    bool visible;
} PierWaypointStyle;
/** kind 0 has no entry, 1 is a hidden entry, 2 contains a position. */
typedef struct PierSentLocation
{
    int32_t kind;
    PierEngineVec3 position;
} PierSentLocation;
/** Locator phases are 0 check, 1 hide, 2 hide complete and 3 gameplay user removed.
 * The last two carry no callable context. For a pair, should_send runs the native movement
 * test and run calls the native action once with an isolated sent-position entry. It restores
 * the original sent map before returning the new entry. All pointers expire on return. */
typedef struct PierLocatorPair
{
    int32_t phase, viewer_dimension, observed_dimension;
    uint64_t sender;
    PierActorId viewer, observed;
    bool has_data, spectator, has_position;
    void* context;
    bool (*should_send)(void* context, const PierSentLocation* previous);
    bool (*run)(void* context, const PierSentLocation* previous, PierSentLocation* result);
} PierLocatorPair;
/** Frame boundaries use a monotonic clock. phase 0 starts an update, 1 starts a world tick,
 * 2 completes it and 3 ends the update. A frame with zero ticks has only phases 0 and 3. */
typedef struct PierFrameBoundary
{
    uint64_t frame, time_ns;
    uint32_t phase;
} PierFrameBoundary;
/** Synchronous engine callback. Input and decision types are selected by engine_listen.
 * All objects and nested functions are borrowed for the dynamic extent of this call. */
typedef void (*PierEngineCb)(void* user, const void* input, void* decision);

/** registry_list kinds: which of the engine's registries to list. */
#define PIER_REGISTRY_BLOCKS 0   /* every block type */
#define PIER_REGISTRY_ITEMS 1    /* every item */
#define PIER_REGISTRY_ENTITIES 2 /* every actor the level knows */
#define PIER_REGISTRY_COMMANDS 3 /* every command the engine's registry holds */

typedef struct PierApi
{
    /** sizeof(PierApi), filled in by the host from the table it compiled. A mod
     *  compares it at load with the length it was built against and refuses a
     *  shorter table: the slots past its end are not there. */
    uint32_t struct_size;
    /** Equals the host's PIER_ABI_VERSION. */
    uint32_t abi_version;
    /** Bitwise OR of PIER_FLAG_*. Bit 0 means a client build. */
    uint32_t host_flags;
    /** PIER_ABI_LAYOUT of the host. A mod compares it with its own at load. */
    uint32_t layout;

    /**
     * Log a message through the mod's own LeviLamina logger.
     * level: -1=Off, 0=Fatal, 1=Error, 2=Warn, 3=Info, 4=Debug, 5=Trace
     * (mirrors ll::io::LogLevel). Thread-safe.
     */
    void (*log)(PierModHandle mod, int32_t level, PierStr msg);

    /**
     * Current gaming status: 0=Default, 1=Starting, 2=Running, 3=Stopping
     * (mirrors ll::GamingStatus). Thread-safe.
     */
    int32_t (*gaming_status)(void);

    /** Queue a task onto the server thread ASAP. Thread-safe. */
    void (*schedule)(PierTaskCb cb, void* user);

    /** Queue a task onto the server thread after `delay_ms`. Thread-safe. */
    void (*schedule_after)(PierTaskCb cb, void* user, uint64_t delay_ms);

    /**
     * Subscribe to a LeviLamina event by id (server thread only).
     *   event_id : full id, e.g. "ll::event::PlayerChatEvent". If no exact
     *              match exists, the loader falls back to a unique suffix
     *              match ("PlayerChatEvent" works if unambiguous).
     *   priority : 0..4 (Highest..Lowest), 2 = Normal
     *              (mirrors ll::event::EventPriority).
     * Returns NULL on failure (unknown/ambiguous id).
     */
    PierListenerHandle (*subscribe_event)(
        PierModHandle mod,
        PierStr event_id,
        int32_t priority,
        PierEventCb cb,
        void* user
    );

    /** Remove a listener previously returned by subscribe_event. Server thread only. */
    bool (*unsubscribe_event)(PierModHandle mod, PierListenerHandle listener);

    /** Enumerate all currently registered event ids. Server thread only. */
    void (*list_events)(void* ctx, PierStrSink sink);

    /**
     * Execute a command as the server console (permission: Owner) and collect
     * its output. Server thread only. Returns false if the level is not ready.
     */
    bool (*execute_command)(PierStr cmd, void* ctx, PierCmdOutputSink sink);

    /**
     * Register a custom command `/name [args: raw text]`.
     *   permission: 0=Any,1=GameDirectors,2=Admin,3=Host,4=Owner
     *               (mirrors CommandPermissionLevel).
     * Call during on_enable, on the server thread. The command stays
     * registered for the lifetime of the server (Bedrock cannot unregister
     * commands); callbacks for disabled mods are muted by the loader.
     */
    bool (*register_command)(
        PierModHandle mod,
        PierStr name,
        PierStr description,
        int32_t permission,
        PierCommandCb cb,
        void* user
    );

    /**
     * Current server tick (the tickID from Level::getCurrentTick()).
     * Returns 0 when the level is not ready. Server thread only.
     */
    uint64_t (*get_current_tick)(void);

    /**
     * Wall-clock period of the last frame in seconds (mTickDeltaTime; 0.05 at 20
     * TPS). It includes the sleep the server inserts to hold 20 Hz, so it is not
     * the time spent computing a tick and its reciprocal is not a tick rate: it
     * is one noisy sample of the frame rate. For TPS and MSPT use get_tps and
     * get_mspt. Returns -1.0 if unavailable. Server thread only.
     */
    double (*get_tick_delta_time)(void);

    /**
     * Number of currently connected players
     * (Level::getActivePlayerCount()). Server thread only.
     */
    int32_t (*get_player_count)(void);

    /**
     * Whether the simulation is currently paused
     * (Level::getSimPaused()). Server thread only.
     */
    bool (*get_sim_paused)(void);

    /*  Appended  */

    /**
     * Spawn a particle effect at a world coordinate. Used to outline a
     * selection box edge-by-edge. Server thread only. Returns false if the
     * level/dimension is not ready.
     *   dimension   : 0 = overworld, 1 = nether, 2 = the end.
     *   effect_name : e.g. "minecraft:basic_flame_particle" or
     *                 "minecraft:redstone_wire_dust_particle".
     */
    bool (*spawn_particle)(int32_t dimension, PierStr effect_name, double x, double y, double z);

    /**
     * Look up a connected player's feet position and dimension by name.
     * Used to pick selection corners from where the player is standing.
     * Server thread only.
     */
    PierPlayerPos (*get_player_position)(PierStr name);

    /**
     * Scan a cuboid region, corners inclusive (order-independent). For every
     * cell in the box, blocks_sink is called with the block name + full SNBT.
     * For every entity whose position lies within the box, entities_sink is
     * called with the containing cell and the entity's SNBT. Both sinks run
     * synchronously within this call; nothing is retained afterwards.
     * Server thread only. Returns false if the level/dimension is not ready.
     */
    bool (*scan_region)(
        int32_t dimension,
        int32_t x1,
        int32_t y1,
        int32_t z1,
        int32_t x2,
        int32_t y2,
        int32_t z2,
        void* ctx,
        PierBlockSink blocks_sink,
        PierEntitySink entities_sink
    );


    /*  Append-only region; never reorder.
     * Everything below: SERVER THREAD ONLY unless noted. All calls return
     * false / do nothing while the level is not ready. Unknown enum keys
     * return false (forward-compat negotiation).                        */

    /*  §A world read/write & clock  */

    /** Read one block: sink called once with (x,y,z, type name, full SNBT). */
    bool (*get_block)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierBlockSink sink);
    /** Place a block natively (BlockSource::setBlock, DEFAULT update flags).
     *  block_spec = "minecraft:stone" / "stone" (default state) or a full
     *  {name,states,...} SNBT. Unknown names fail instead of placing a placeholder. */
    bool (*set_block)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr block_spec);
    /** World time (Level::getTime). */
    bool (*get_time)(int64_t* out);
    /** Set world time natively (Level::setTime). */
    bool (*set_time)(int64_t t);
    /** 0=clear 1=rain 2=thunder, native (Level::updateWeather). */
    bool (*set_weather)(int32_t weather);

    /*  §B player management  */

    /** One SNBT per online player: {name,xuid,uuid,dim,x,y,z}. */
    void (*list_players)(void* ctx, PierStrSink snbt_sink);
    /** Resolve a player selector to their ActorUniqueID (bridges into the actor_* API). */
    bool (*player_resolve)(PierPlayerSel sel, PierActorId* out);
    bool (*player_send_message)(PierPlayerSel sel, PierStr msg);
    bool (*player_disconnect)(PierPlayerSel sel, PierStr reason);
    /** sendMessage to every online player. */
    void (*broadcast_message)(PierStr msg);
    /** 0=survival 1=creative 2=adventure 6=spectator, native (Player::setPlayerGameType). */
    bool (*player_set_gamemode)(PierPlayerSel sel, int32_t mode);
    /** Teleport natively (Actor::teleport). Custom dimensions (id >= 3) are allowed;
     *  the dimension bridge must produce an engine instance whose id matches, or the
     *  call fails instead of sending the player into a mismatched dimension. */
    bool (*player_teleport)(PierPlayerSel sel, int32_t dim, double x, double y, double z);
    /** The four *_get_num slots share one convention. The return is whether the host has
     *  an answer, and *out is the answer; a false leaves *out untouched.
     *
     *  False and "the value is zero" are different results and a caller must not collapse
     *  them (contract §5.2). False has two causes it does not distinguish: the subject was
     *  not found, and the property is one this engine version does not expose. Neither is
     *  an error the host logs, because a caller polling a property it cannot read would
     *  fill the log with it; the list of properties that always answer false on a given
     *  version is in CHANGELOG.md under the release. */
    bool (*player_get_num)(PierPlayerSel sel, int32_t prop, double* out);
    bool (*player_get_str)(PierPlayerSel sel, int32_t prop, void* ctx, PierStrSink sink);
    bool (*player_set_num)(PierPlayerSel sel, int32_t prop, double v);
    /** Sets ability `ability` (an AbilitiesIndex) to `value`: 0 or 1 for an on/off ability, the
     *  number for FlySpeed and the other values. The engine's LayeredAbilities::setAbility moves
     *  the player to the Custom permission level, which ships to the client with the ability layer,
     *  so the level is put back to what it was; player_set_permission_level changes the level.
     *  While the player is in a loading screen, at join or after a dimension change, the engine
     *  sets a server-only LoadingScreen layer that denies build, mine, doors, containers and
     *  both attacks; a value written for one of those is stored and applies once the engine
     *  removes the layer, and player_can_use_ability answers from the layer until then. A
     *  dedicated server writes at any time. The client build refuses a write until the player
     *  has finished joining (Player::isPlayerInitialized); simulated players are exempt. */
    bool (*player_set_ability)(PierPlayerSel sel, int32_t ability, double value);
    /** Writes "1" when the player may use ability `ability` (an AbilitiesIndex), else "0".
     *  Player::canUseAbility. */
    bool (*player_can_use_ability)(PierPlayerSel sel, int32_t ability, void* ctx, PierStrSink out);
    /** Selects hotbar slot `slot`. Player::setSelectedSlot. */
    bool (*player_set_selected_slot)(PierPlayerSel sel, int32_t slot);
    /** Exchanges main inventory slots `from` and `to` on the server; refresh the inventory to send
     *  the contents to its owner. */
    bool (*player_swap_inventory_slots)(PierPlayerSel sel, int32_t from, int32_t to);
    /** On a client host, asks the server to exchange main inventory slots `from` and `to` of the
     *  local player through a normal inventory transaction. False without a local player, or when
     *  `sel` is another player. */
    bool (*player_request_inventory_swap)(PierPlayerSel sel, int32_t from, int32_t to);
    /** Gives the item `item_snbt` to the player. ItemStack::fromTag, then Player::addAndRefresh. */
    bool (*player_give_item)(PierPlayerSel sel, PierStr item_snbt);
    /** Sets the player's respawn point to x, y, z in dimension `dim`, any registered dimension.
     *  Player::setRespawnPosition. */
    bool (*player_set_spawn_point)(PierPlayerSel sel, int32_t dim, int32_t x, int32_t y, int32_t z);
    /** Clears the player's own respawn point (bed, anchor or command), so the world's spawn
     *  applies. */
    bool (*player_clear_spawn_point)(PierPlayerSel sel);
    /** Restores an exact personal respawn point from `spawn_snbt`, `{dim,x,y,z,bx,by,bz}` as
     *  PIER_PSTR_PERSONAL_SPAWN reads it. */
    bool (*player_set_personal_spawn)(PierPlayerSel sel, PierStr spawn_snbt);
    /** True when the player has no external container open and nothing in a temporary UI slot, such
     *  as the cursor. Changes nothing. */
    bool (*player_inventory_quiescent)(PierPlayerSel sel);
    /** True when the engine is not holding back this player's saves for a dimension transfer. */
    bool (*player_checkpoint_stable)(PierPlayerSel sel);
    /** True when player_checkpoint can run for this player now: an authenticated player on a server
     *  whose level storage is open. Changes nothing. */
    bool (*player_checkpoint_ready)(PierPlayerSel sel);
    /** Saves this online player and confirms that the saved record carries the actor tag `tag`.
     *  Server thread only. */
    bool (*player_checkpoint)(PierPlayerSel sel, PierStr tag);
    /** Clears the title on the player's screen with a SetTitlePacket. */
    bool (*player_clear_title)(PierPlayerSel sel);
    /** Shows `text` in title slot `slot`: 0 title, 1 subtitle, 2 action bar. The text goes in a
     *  SetTitlePacket as written. */
    bool (*player_set_title)(PierPlayerSel sel, PierStr text, int32_t slot);
    /** Adds `xp` experience points. Player::addExperience. */
    bool (*player_add_experience)(PierPlayerSel sel, int32_t xp);
    /** Adds `levels` experience levels; a negative value takes them away. Player::addLevels. */
    bool (*player_add_levels)(PierPlayerSel sel, int32_t levels);
    /** Mounts the player on actor `vehicle`. Player::startRiding. */
    bool (*player_start_riding)(PierPlayerSel sel, PierActorId vehicle);
    /** Dismounts the player. Player::stopRiding. */
    bool (*player_stop_riding)(PierPlayerSel sel);
    /** Makes the player attack actor `target`. Player::attack. */
    bool (*player_attack)(PierPlayerSel sel, PierActorId target);
    /** Drops the item `item_snbt` from the player, thrown in a random direction when `randomly`.
     *  Player::drop. */
    bool (*player_drop)(PierPlayerSel sel, PierStr item_snbt, bool randomly);
    /** Makes the player interact with actor `target`, as a right click does. Player::interact. */
    bool (*player_interact)(PierPlayerSel sel, PierActorId target);
    /** Starts using the item `item_snbt` for `duration` ticks. Player::startUsingItem. */
    bool (*player_start_using_item)(PierPlayerSel sel, PierStr item_snbt, int32_t duration);
    /** Stops using the item in use. Player::stopUsingItem. */
    bool (*player_stop_using_item)(PierPlayerSel sel);
    /** Sets the player's chunk view radius to `radius`. Player::setChunkRadius. */
    bool (*player_set_chunk_radius)(PierPlayerSel sel, int32_t radius);
    /** Sets the seed of the player's enchanting table offers. Player::setEnchantmentSeed. */
    bool (*player_set_enchantment_seed)(PierPlayerSel sel, int32_t seed);
    /** Shows the boss bar of actor `boss` to the player. Player::registerTrackedBoss. */
    bool (*player_register_tracked_boss)(PierPlayerSel sel, PierActorId boss);
    /** Hides the boss bar of actor `boss` from the player. Player::unRegisterTrackedBoss. */
    bool (*player_unregister_tracked_boss)(PierPlayerSel sel, PierActorId boss);
    /** Plays the emote with piece id `piece_id`. Player::playEmote. */
    bool (*player_play_emote)(PierPlayerSel sel, PierStr piece_id);
    /** Sends every chunk around the player again. Player::resendAllChunks. */
    bool (*player_resend_all_chunks)(PierPlayerSel sel);
    /** Opens the player's inventory screen. Player::openInventory. */
    bool (*player_open_inventory)(PierPlayerSel sel);
    /** Shows a sidebar to this player alone. `spec` is the objective name, the title and then one
     *  line per row, separated by line breaks. */
    bool (*player_sidebar_set)(PierPlayerSel sel, PierStr spec);
    /** Removes the sidebar objective `objective` that player_sidebar_set showed to this player. */
    bool (*player_sidebar_clear)(PierPlayerSel sel, PierStr objective);
    /** Wakes the player, forcefully when `forceful`; false when the player is not asleep.
     *  Player::stopSleepInBed. */
    bool (*player_stop_sleeping)(PierPlayerSel sel, bool forceful);
    /** Adds `amount` food exhaustion; `amount` is positive. Player::causeFoodExhaustion. */
    bool (*player_cause_exhaustion)(PierPlayerSel sel, double amount);
    /** Sends the current ability layers and permissions to this player. */
    bool (*player_sync_abilities)(PierPlayerSel sel);
    /** Feeds the player the food value of the item `item_snbt`. Player::eat. */
    bool (*player_eat)(PierPlayerSel sel, PierStr item_snbt);
    /** Sets the permission level: 0 Visitor, 1 Member, 2 Operator, 3 Custom.
     *  LayeredAbilities::setPlayerPermissions, then an UpdateAbilitiesPacket;
     *  PIER_PPROP_PERMISSION_LEVEL reads it. Refused on the client build until the player has
     *  finished joining, like player_set_ability. */
    bool (*player_set_permission_level)(PierPlayerSel sel, int32_t level);

    /*  §C actors (players resolve here too, via player_resolve)  */

    /** Enumerate live actors; dim = -1 for all dimensions. */
    void (*list_actors)(int32_t dim, void* ctx, PierActorSink sink);
    /** Full Actor::save NBT as SNBT. */
    bool (*actor_snapshot)(PierActorId id, void* ctx, PierStrSink snbt_sink);
    bool (*actor_get_num)(PierActorId id, int32_t prop, double* out);
    bool (*actor_get_str)(PierActorId id, int32_t prop, void* ctx, PierStrSink sink);
    /** Kills the actor. Actor::kill. */
    bool (*actor_kill)(PierActorId id);
    /** Removes the actor without killing it, so it drops nothing. Actor::despawn. */
    bool (*actor_despawn)(PierActorId id);
    /** Heals the actor by `amount`. Actor::heal. */
    bool (*actor_heal)(PierActorId id, int32_t amount);
    /** Sets the actor on fire for `seconds` seconds. Actor::setOnFire. */
    bool (*actor_set_on_fire)(PierActorId id, int32_t seconds);
    /** Moves the actor to x, y, z in dimension `dim`, any registered dimension. Actor::teleport. */
    bool (*actor_teleport)(PierActorId id, int32_t dim, double x, double y, double z);
    /** Sets the actor's name tag to `name`. Actor::setNameTag. */
    bool (*actor_set_name_tag)(PierActorId id, PierStr name);
    /** Adds tag `tag`; writes "1" when the set of tags changed, else "0". Actor::addTag. */
    bool (*actor_add_tag)(PierActorId id, PierStr tag, void* ctx, PierStrSink out);
    /** Removes tag `tag`; writes "1" when the set of tags changed, else "0". Actor::removeTag. */
    bool (*actor_remove_tag)(PierActorId id, PierStr tag, void* ctx, PierStrSink out);
    /** Writes "1" when the actor has tag `tag`, else "0". Actor::hasTag. */
    bool (*actor_has_tag)(PierActorId id, PierStr tag, void* ctx, PierStrSink out);
    /** Gives the actor the effect named `effect` for `ticks` ticks at `amplifier`, with particles
     *  when `visible`. MobEffect::getByName, then Actor::addEffect. */
    bool (*actor_add_effect)(PierActorId id, PierStr effect, int32_t ticks, int32_t amplifier, bool visible);
    /** Removes the effect named `effect`. Actor::removeEffect. */
    bool (*actor_remove_effect)(PierActorId id, PierStr effect);
    /** Removes every effect. Actor::removeAllEffects. */
    bool (*actor_clear_effects)(PierActorId id);
    /** Deals `damage` to the actor from a generic damage source. Actor::hurt. */
    bool (*actor_hurt)(PierActorId id, float damage);
    /** Writes the current value of the attribute named `name`, such as "minecraft:health". */
    bool (*actor_attribute_get)(PierActorId id, PierStr name, void* ctx, PierStrSink out);
    /** Writes the attribute named `name` as JSON `{current, min, max, default}`. */
    bool (*actor_attribute_info)(PierActorId id, PierStr name, void* ctx, PierStrSink out);
    /** Sets the actor's variant. Actor::setVariant. */
    bool (*actor_set_variant)(PierActorId id, double variant);
    /** Sets the actor's mark variant. Actor::setMarkVariant. */
    bool (*actor_set_mark_variant)(PierActorId id, double variant);
    /** Keeps the actor from despawning. Actor::setPersistent. */
    bool (*actor_set_persistent)(PierActorId id);
    /** Leashes the actor to actor `holder`. Actor::setLeashHolder. */
    bool (*actor_set_leash_holder)(PierActorId id, PierActorId holder);
    /** Makes the actor invisible, or visible again. Actor::setInvisible. */
    bool (*actor_set_invisible)(PierActorId id, bool value);
    /** Makes the actor sneak, or stand. Actor::setSneaking. */
    bool (*actor_set_sneaking)(PierActorId id, bool value);
    /** Shows the actor's name tag, or hides it. Actor::setNameTagVisible. */
    bool (*actor_set_name_tag_visible)(PierActorId id, bool value);
    /** Sets the actor's target to actor `target`. Actor::setTarget. */
    bool (*actor_set_target)(PierActorId id, PierActorId target);
    /** Sets the actor's owner to actor `owner`. Actor::setOwner. */
    bool (*actor_set_owner)(PierActorId id, PierActorId owner);
    /** Deals `damage` fire damage. Actor::burn. */
    bool (*actor_burn)(PierActorId id, int32_t damage);
    /** Puts out the fire on the actor. Actor::extinguishFire. */
    bool (*actor_stop_fire)(PierActorId id);
    /** Sets the velocity to x, y, z in blocks per tick. Actor::setVelocity. */
    bool (*actor_set_velocity)(PierActorId id, float x, float y, float z);
    /** Adds the impulse x, y, z to the velocity. Actor::applyImpulse. */
    bool (*actor_apply_impulse)(PierActorId id, float x, float y, float z);
    /** Sets the text shown under the actor's name; false when the actor has no score tag. */
    bool (*actor_set_score_tag)(PierActorId id, PierStr text);
    /** Sets the actor's skin id. Actor::setSkinID. */
    bool (*actor_set_skin_id)(PierActorId id, int32_t skin);
    /** Sets the actor's strength. Actor::setStrength. */
    bool (*actor_set_strength)(PierActorId id, int32_t strength);
    /** Dismounts everything riding the actor. Actor::removeAllPassengers. */
    bool (*actor_remove_all_passengers)(PierActorId id);
    /** Fires the entity event named `event` on the actor. Actor::executeEvent. */
    bool (*actor_execute_event)(PierActorId id, PierStr event);
    /** Makes the actor sit, or stand. Actor::setSitting. */
    bool (*actor_set_sitting)(PierActorId id, bool value);
    /** Mounts the actor on actor `vehicle_id`; with `force` it mounts even where the vehicle has no
     *  free seat. Actor::startRiding. */
    bool (*actor_start_riding)(PierActorId id, PierActorId vehicle_id, bool force);
    /** Sets the current value of the attribute named `name`. BaseAttributeMap::setCurrentValue. */
    bool (*actor_attribute_set)(PierActorId id, PierStr name, float amount);
    /** Sets the maximum of the attribute named `name`. BaseAttributeMap::setMaxValue. */
    bool (*actor_attribute_set_max)(PierActorId id, PierStr name, float amount);
    /** Sets the default value of the attribute named `name`. BaseAttributeMap::setDefaultValue. */
    bool (*actor_attribute_set_default)(PierActorId id, PierStr name, float amount);
    /** Writes a JSON array of the names of the attributes this actor has, among the ones the
     *  attribute slots know. */
    bool (*actor_attribute_list)(PierActorId id, void* ctx, PierStrSink out);
    /** Sets the actor's rotation to `pitch` and `yaw` in degrees. Actor::setRotationWrapped. */
    bool (*actor_set_rotation)(PierActorId id, double pitch, double yaw);
    /** Spawn a mob (Spawner::spawnMob); on success *out = its ActorUniqueID. */
    bool (*spawn_mob)(int32_t dim, PierStr type_name, double x, double y, double z, PierActorId* out);
    /** Level::explode. source may be 0 (no source actor). */
    bool (*explode)(
        int32_t dim,
        double x,
        double y,
        double z,
        float radius,
        float max_resistance,
        PierActorId source,
        bool fire,
        bool breaks_blocks,
        bool allow_underwater
    );

    /*  §D blocks & block entities  */

    bool (*block_get_num)(int32_t dim, int32_t x, int32_t y, int32_t z, int32_t prop, double* out);
    bool (*block_get_str)(int32_t dim, int32_t x, int32_t y, int32_t z, int32_t prop, void* ctx, PierStrSink sink);
    /** Writes "1" when the block at x, y, z in `dim` has tag `tag`, else "0". Block::hasTag. */
    bool (*block_has_tag)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr tag, void* ctx, PierStrSink out);
    /** Breaks the block at x, y, z in `dim` with its drops, as /setblock does in destroy mode;
     *  false when nothing was broken. Level::destroyBlock. */
    bool (*block_break_with_drops)(int32_t dim, int32_t x, int32_t y, int32_t z);
    /** Writes the block at x, y, z in `dim` as item SNBT. `options` "without_data" leaves out the
     *  data of its block actor. */
    bool (*block_as_item)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr options, void* ctx, PierStrSink out);
    /** BlockActor::save (with default SaveContext) as SNBT; false if none there. */
    bool (*block_entity_snbt)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);

    /*  §E items (SNBT value objects) & containers  */

    bool (*item_get_num)(PierStr item_snbt, int32_t prop, double* out);
    bool (*item_get_str)(PierStr item_snbt, int32_t prop, void* ctx, PierStrSink sink);
    /** The item verbs rebuild the item, change it and serialize it: `out` receives the new
     *  item SNBT. */
    /** Writes `item_snbt` with the custom name `name`. ItemStackBase::setCustomName. */
    bool (*item_set_custom_name)(PierStr item_snbt, PierStr name, void* ctx, PierStrSink out);
    /** Writes `item_snbt` with damage `damage`. ItemStackBase::setDamageValue. */
    bool (*item_set_damage)(PierStr item_snbt, int32_t damage, void* ctx, PierStrSink out);
    /** Writes `item_snbt` with stack size `count`. */
    bool (*item_set_count)(PierStr item_snbt, int32_t count, void* ctx, PierStrSink out);
    /** Writes `item_snbt` with the lore `lore_snbt`, an SNBT list of lines such as ["l1","l2"].
     *  ItemStackBase::setCustomLore. */
    bool (*item_set_lore)(PierStr item_snbt, PierStr lore_snbt, void* ctx, PierStrSink out);
    /** Writes `item_snbt` made unbreakable, or breakable again. ItemStackBase::setUnbreakable. */
    bool (*item_set_unbreakable)(PierStr item_snbt, bool unbreakable, void* ctx, PierStrSink out);
    /** Writes `item_snbt` after `damage` points of wear. ItemStackBase::hurtAndBreak. */
    bool (*item_hurt_and_break)(PierStr item_snbt, int32_t damage, void* ctx, PierStrSink out);
    /** Writes `item_snbt` with anvil repair cost `cost`. ItemStackBase::setRepairCost. */
    bool (*item_set_repair_cost)(PierStr item_snbt, int32_t cost, void* ctx, PierStrSink out);
    /** Writes `item_snbt` with the enchantment `enchant`, written "name:level". */
    bool (*item_add_enchant)(PierStr item_snbt, PierStr enchant, void* ctx, PierStrSink out);
    /** Writes `item_snbt` without its enchantments. ItemStackBase::removeEnchants. */
    bool (*item_remove_enchants)(PierStr item_snbt, void* ctx, PierStrSink out);
    /** Writes `item_snbt` without its lore. ItemStackBase::clearCustomLore. */
    bool (*item_clear_lore)(PierStr item_snbt, void* ctx, PierStrSink out);
    /** Writes `item_snbt` without its custom name. ItemStackBase::resetHoverName. */
    bool (*item_reset_name)(PierStr item_snbt, void* ctx, PierStrSink out);
    /** Writes `item_snbt` that may break only the blocks in `blocks_snbt`, an SNBT list of names.
     *  ItemStackBase::setCanDestroy. */
    bool (*item_set_can_destroy)(PierStr item_snbt, PierStr blocks_snbt, void* ctx, PierStrSink out);
    /** Writes `item_snbt` that may be placed only on the blocks in `blocks_snbt`, an SNBT list of
     *  names. ItemStackBase::setCanPlaceOn. */
    bool (*item_set_can_place_on)(PierStr item_snbt, PierStr blocks_snbt, void* ctx, PierStrSink out);
    bool (*container_size)(PierContainerRef ref, int32_t* out);
    /** Slot content as item SNBT (empty slots yield the air item's SNBT). */
    bool (*container_get_item)(PierContainerRef ref, int32_t slot, void* ctx, PierStrSink sink);
    bool (*container_set_item)(PierContainerRef ref, int32_t slot, PierStr item_snbt);
    bool (*container_add_item)(PierContainerRef ref, PierStr item_snbt);
    bool (*container_remove_item)(PierContainerRef ref, int32_t slot, int32_t count);
    bool (*container_clear)(PierContainerRef ref);

    /*  §F scoreboard  */

    /** Adds a dummy objective `objective` shown as `display`. Scoreboard::addObjective. */
    bool (*scoreboard_add_objective)(PierStr objective, PierStr display);
    /** Removes objective `objective`. Scoreboard::removeObjective. */
    bool (*scoreboard_remove_objective)(PierStr objective);
    /** Writes the objectives as SNBT `[{name,display},…]`. Scoreboard::getObjectives. */
    bool (*scoreboard_list_objectives)(void* ctx, PierStrSink out);
    /** Writes the score of `name`, a player or fake player name, in `objective`.
     *  Objective::getPlayerScore. */
    bool (*scoreboard_get_score)(PierStr objective, PierStr name, void* ctx, PierStrSink out);
    /** Sets the score of `name` in `objective` to `value` and writes the new score. */
    bool (*scoreboard_set_score)(PierStr objective, PierStr name, int64_t value, void* ctx, PierStrSink out);
    /** Adds `value` to the score of `name` in `objective` and writes the new score. */
    bool (*scoreboard_add_score)(PierStr objective, PierStr name, int64_t value, void* ctx, PierStrSink out);
    /** Takes `value` from the score of `name` in `objective` and writes the new score. */
    bool (*scoreboard_reduce_score)(PierStr objective, PierStr name, int64_t value, void* ctx, PierStrSink out);
    /** Removes the score of `name` from `objective`. Scoreboard::resetPlayerScore. */
    bool (*scoreboard_reset_score)(PierStr objective, PierStr name);
    /** Shows `objective` in display slot `slot`: "sidebar", "list" or "belowname". */
    bool (*scoreboard_set_display)(PierStr slot, PierStr objective);
    /** Clears display slot `slot`. */
    bool (*scoreboard_clear_display)(PierStr slot);

    /*  §G forms (async result callback)  */

    /**
     * kind: 0=SimpleForm 1=CustomForm 2=ModalForm. form_snbt describes the
     * form (see docs/api/gui). An accepted form calls exactly one of `cb` and
     * `release` with `user`, once, while the mod is still loaded: `cb` with the
     * answer, on the server thread, or `release` when the answer will never be
     * delivered (the mod was disabled or is unloading). `release` may be NULL.
     * A refused form (false) calls neither, and `user` stays the caller's.
     */
    bool (*form_send)(
        PierModHandle mod,
        PierPlayerSel sel,
        int32_t kind,
        PierStr form_snbt,
        PierFormResultCb cb,
        void* user,
        PierReleaseFn release
    );

    /*  §H parameterized commands & enums  */

    /**
     * Like register_command, but with typed overloads. overloads_snbt:
     *   {overloads:[[{name:"target",kind:"player",optional:0b},…],…]}
     * kinds: int|bool|float|string|enum|soft_enum|actor|player|block_pos|vec3|
     *        raw_text|message|json|item|block_name|effect|actor_type|command|
     *        relative_float|file_path|dimension (enum/soft_enum also need "enum":"Name").
     * A dimension yields its numeric ID. A literal uses kind "text" and a "text" field.
     * The callback's `args` receives the parse result as SNBT
     *   {overload:N, args:{<name>:…}}   and `origin_name` becomes origin SNBT
     *   {name,type,dim,x,y,z}.
     */
    bool (*register_command_ex)(
        PierModHandle mod,
        PierStr name,
        PierStr description,
        int32_t permission,
        PierStr overloads_snbt,
        PierCommandCb cb,
        void* user
    );
    /** values_snbt = {values:[["name",1L],…]}  → tryRegisterRuntimeEnum. */
    bool (*register_command_enum)(PierStr name, PierStr values_snbt);
    /** values_snbt = {values:["a","b"]}         → tryRegisterSoftEnum. */
    bool (*register_command_soft_enum)(PierStr name, PierStr values_snbt);
    /** op: 0=set 1=add 2=remove. */
    bool (*update_command_soft_enum)(PierStr name, int32_t op, PierStr values_snbt);

    /*  §I NBT binary, KvDb (thread-safe), system & server info  */

    /** fmt: 0=disk little-endian, 1=network. */
    bool (*nbt_snbt_to_binary)(PierStr snbt, int32_t fmt, void* ctx, PierBytesSink sink);
    bool (*nbt_binary_to_snbt)(uint8_t const* data, size_t len, int32_t fmt, void* ctx, PierStrSink sink);

    /* KvDb: THREAD-SAFE (internal mutex). Paths are confined to the mod's
     * own data directory; ".." and absolute paths are rejected. Handles are
     * owned by the loader and force-closed (with a warning) at mod unload. */
    PierKvDbHandle (*kvdb_open)(PierModHandle mod, PierStr path, bool create_if_missing);
    void (*kvdb_close)(PierKvDbHandle h);
    bool (*kvdb_get)(PierKvDbHandle h, PierStr key, void* ctx, PierStrSink sink);
    bool (*kvdb_set)(PierKvDbHandle h, PierStr key, PierStr value);
    bool (*kvdb_del)(PierKvDbHandle h, PierStr key);
    bool (*kvdb_has)(PierKvDbHandle h, PierStr key);
    bool (*kvdb_is_empty)(PierKvDbHandle h);
    void (*kvdb_iter)(PierKvDbHandle h, void* ctx, PierKvSink sink);

    /* System info: THREAD-SAFE (plain OS calls). */
    bool (*sys_info_str)(int32_t prop, void* ctx, PierStrSink sink);
    bool (*sys_get_env)(PierStr name, void* ctx, PierStrSink sink);
    bool (*sys_set_env)(PierStr name, PierStr value);
    bool (*sys_is_wine)(void);

    /* Server / world-level settings. */
    bool (*get_difficulty)(int32_t* out); /* Level::getDifficulty */
    bool (*set_difficulty)(int32_t d); /* native Level::setDifficulty */
    bool (*get_seed)(int64_t* out); /* Level::getLevelSeed64 */
    /** out sink receives SNBT {type:"bool"|"int"|"float", value:…}; false if unknown rule. */
    bool (*game_rule_get)(PierStr name, void* ctx, PierStrSink sink);
    /** Sets a game rule, named in any case, for the server and its clients. `value` is true or
     *  false, a number, or a word the rule has for one of its numbers, as playerWaypoints has
     *  off and everyone. False for an unknown rule and for a value the rule does not take. */
    bool (*game_rule_set)(PierStr name, PierStr value);
    bool (*server_info_str)(int32_t prop, void* ctx, PierStrSink sink);

    /*
     * Per-player particle packet (additive, gated by struct_size).
     * Sends a SpawnParticleEffectPacket ONLY to the resolved player
     * (Player::sendNetworkPacket) instead of Level::spawnParticleEffect's
     * dimension-wide broadcast — other clients never receive it.
     * `dimension` is the vanilla dimension id carried in the packet; pass the
     * dimension the coordinates refer to (normally the player's own — clients
     * don't render particles for another dimension).
     * False if the player is offline / can't be resolved.
     */
    bool (*spawn_particle_for)(
        PierPlayerSel sel, int32_t dimension, PierStr effect_name, double x, double y, double z);

    /*
     * Raw per-connection packet send (additive, gated by struct_size) — the
     * generic primitive spawn_particle_for derives from.
     * `packet_id` is a MinecraftPacketIds value; `body`/`body_len` is the
     * packet's wire-format body for the CURRENT game version. The bridge
     * deserializes it into a real packet object (MinecraftPackets::createPacket
     * + Packet::read) and delivers it to the resolved player's connection only.
     * False if: player offline, unknown/unconstructible id, body fails to
     * parse, or bytes are left over after parsing (wrong shape for this
     * version). ESCAPE HATCH: the wire format is version-specific and is the
     * caller's responsibility; prefer typed entries when one exists.
     */
    bool (*send_packet)(PierPlayerSel sel, int32_t packet_id, uint8_t const* body, size_t body_len);

    /*
     * Tick control (additive, gated by struct_size). Backed by a bridge-owned
     * detour on Level::tick, installed lazily on the first control call and
     * left in place (idle cost: one predictable branch per frame — a control
     * call can arrive from a command handler that is executing INSIDE the
     * tick, where unpatching would not be safe). Server thread only.
     * While frozen, mobs/blocks/redstone/time stop; players can still move
     * and chat (movement is client-authoritative, network runs outside the
     * level tick).
     */
    bool (*tick_freeze)(bool on);
    /** Only while frozen: queue exactly n extra frames. False if not frozen or n == 0. */
    bool (*tick_step)(uint32_t n);
    /** 0 < factor <= 100. Fractional = slow motion (accumulator), 1.0 restores normal. */
    bool (*tick_warp)(double factor);

    /*
     * Per-subsystem MSPT profiler (additive, gated by struct_size). Backed by
     * five timing detours (Level/Dimension tick, redstone, chunk block ticks,
     * block entities), installed lazily on the first profile_begin and left
     * in place. One sampling window at a time. Server thread only.
     */
    /** Arm a window of `ticks` level ticks (1..12000). False if 0, too big, or already sampling. */
    bool (*profile_begin)(uint32_t ticks);
    /**
     * Poll for the finished report. False while sampling / nothing armed;
     * true exactly once per window, sinking one SNBT report:
     * {ticks:N, buckets:{level_tick:{us,calls}, dimension_tick:{…}, redstone:{…},
     *  chunk_blocks:{…}, block_entities:{…}}}. Bucket times are INCLUSIVE
     * (nested subsystems), report side by side, don't sum.
     *
     * chunk_blocks is the drain of a chunk's pending block-tick queues, both the
     * scheduled and the random one, summed over every chunk. Work a chunk does
     * around that drain is outside the bucket, so the number is a floor on block
     * ticking and not the whole of it. calls counts queue drains, of which a
     * ticking chunk contributes two, not one.
     */
    bool (*profile_take)(void* ctx, PierStrSink sink);

    /*
     * Simulated ("fake") players (additive, gated by struct_size).
     * sim_spawn creates a real ServerPlayer with that name — every existing
     * per-player entry (teleport, health, inventory, kick,…) works on it via
     * the usual name selector. sim_do multiplexes the simulate* verb family:
     * the action vocabulary grows bridge-side without new table slots
     * (verbs: despawn stop jump attack interact use_item drop respawn
     * move_to navigate_to look_at destroy_block destroy_look stop_destroy
     * interact_block sneak fly chat — args as SNBT, see docs). Gated on
     * isSimulatedPlayer(): a real player can never be puppeted. False on
     * unknown verb, malformed args, offline/non-sim target.
     */
    bool (*sim_spawn)(PierStr name, int32_t dimension, double x, double y, double z);
    bool (*sim_do)(PierPlayerSel sel, PierStr action, PierStr args_snbt);
    /** True if the selector resolves to a live simulated player. Lets a mod
     *  re-validate a bot after a restart (the SimulatedPlayer persists in the
     *  world, but in-memory handles don't). */
    bool (*sim_is)(PierPlayerSel sel);
    /** Enumerate the names of all live simulated players (sink receives each
     *  name). Rebuild a handle from a name to drive a bot that outlived the
     *  session that spawned it. */
    void (*sim_list)(void* ctx, PierStrSink name_sink);

    /*
     * Read-only world-data queries (additive, gated by struct_size). Both
     * stream one SNBT object per result through the sink; observational only.
     * Server thread only.
     */
    /** Enumerate villages in a dimension. Each: {uuid, center:[x,y,z],
     *  bounds:{min,max}, poi_count}. */
    void (*villages)(int32_t dimension, void* ctx, PierStrSink snbt_sink);
    /** Hardcoded spawn areas (nether fortress / witch hut / ocean monument /
     *  pillager outpost) whose chunks intersect a radius around (x,y,z). Each:
     *  {type, bounds:{min,max}}. Only LOADED chunks are inspected — a
     *  read-only query never force-loads. */
    void (*structures_near)(
        int32_t dimension, int32_t x, int32_t y, int32_t z, int32_t radius, void* ctx,
        PierStrSink snbt_sink);

    /*
     * Send a message of a specific TextPacketType to one player (additive,
     * gated by struct_size). `type` is a TextPacketType value:
     *   0 Raw · 1 Chat · 2 Translate · 3 Popup · 4 JukeboxPopup · 5 Tip ·
     *   6 SystemMessage · 7 Whisper · 8 Announcement · 9 TextObjectWhisper ·
     *   10 TextObject · 11 TextObjectAnnouncement.
     * Out-of-range falls back to Raw. Single-string body (like LSE tell): the
     * author/param kinds (Chat/Whisper/Translate) arrive as plain text.
     * plain `player_send_message` remains the Raw/Chat convenience path.
     */
    bool (*player_send_message_typed)(PierPlayerSel sel, PierStr msg, int32_t type);

    /*  Money (appended)
     *
     * Backed by LegacyMoney, which is delay-loaded. The whole family degrades
     * rather than crashing when the backend is absent or disabled, returning
     * each slot's failure value. The semantics below come from LegacyMoney's
     * source, not from guesswork:
     *
     *   - Amounts are always non-negative. val < 0 is rejected by the backend
     *     itself (the first check in LLMoney_Trans), and a negative set_money
     *     fails because the balance cannot be reduced to that target.
     *   - trans_money rejects from == to and applies the backend's configured
     *     pay_tax: the payee receives val - val * pay_tax, not val. To hand
     *     over the full amount, use add and reduce separately.
     *   - set_money's money is a target balance; the backend turns it into a
     *     single transfer internally.
     */

    /** Balance. Returns -1 on failure (empty xuid, database error, or absent
     *  backend); a real balance is never negative, so < 0 means "cannot say".
     *  Note that it opens an account at the configured default for an unseen
     *  xuid, so this is not a side-effect-free read. */
    int64_t (*get_money)(PierStr xuid);
    /** Set to money, which is a target balance rather than a delta. */
    bool (*set_money)(PierStr xuid, int64_t money);
    bool (*add_money)(PierStr xuid, int64_t money);
    bool (*reduce_money)(PierStr xuid, int64_t money);
    /** An empty from or to means created from or destroyed into nothing. What the
     *  payee receives is reduced by pay_tax (see above). from == to fails. */
    bool (*trans_money)(PierStr from, PierStr to, int64_t val, PierStr note);
    void (*money_get_hist)(PierStr xuid, int32_t timediff, void* ctx, PierStrSink sink);
    void (*money_clear_hist)(int32_t difftime);
    /** Register a before callback, which may veto. Several mods may each register
     *  one without overwriting the others, and registering the same function
     *  pointer twice is idempotent. The loader attributes each callback to its
     *  module and removes it when that mod unloads; LegacyMoney itself has no
     *  unregister interface, so this bookkeeping is the loader's. A callback
     *  outside every loaded pier mod cannot be attributed: that is logged at
     *  registration, and such a callback stays until the process exits. Registration
     *  does not require the backend to be ready yet: the loader installs the
     *  forwarding trampoline once it becomes available. */
    void (*money_listen_before_event)(PierMoneyCb callback);
    /** As above, but invoked after the change has happened; the return value is
     *  ignored. */
    void (*money_listen_after_event)(PierMoneyCb callback);
    void (*money_ranking)(uint16_t num, void* ctx, PierStrSink sink);

    /*  Appended: API gap fill, struct_size-gated.
     * All entries below are additive: older loaders (smaller struct_size)
     * simply won't have these fields. The SDK's init-time check rejects
     * mods built against a larger table than the loader provides. Unknown enum
     * keys return false. SERVER THREAD ONLY unless noted.                    */

    /*  Player: equipment, cooldown, network (dedicated fns)  */
    bool (*player_get_carried_item)(PierPlayerSel sel, void* ctx, PierStrSink sink);
    bool (*player_get_item)(PierPlayerSel sel, int32_t slot, void* ctx, PierStrSink sink);
    bool (*player_set_item)(PierPlayerSel sel, int32_t slot, PierStr item_snbt);
    /** All equipment as SNBT: [{slot, item_snbt},…] slot: 0=mainhand 1=offhand 2-5=armor */
    bool (*player_get_equipment)(PierPlayerSel sel, void* ctx, PierStrSink sink);
    /** Ticks remaining for an item cooldown (-1 if not on cooldown / player offline). */
    int32_t (*player_get_cooldown)(PierPlayerSel sel, PierStr item_name);
    bool (*player_start_cooldown)(PierPlayerSel sel, PierStr item_name, int32_t ticks);
    bool (*player_get_network_status)(PierPlayerSel sel, void* ctx, PierStrSink sink);

    /*  Actor: relationships, equipment, effects, geometry (dedicated fns)  */
    bool (*actor_get_vehicle)(PierActorId id, PierActorId* out);
    bool (*actor_get_first_passenger)(PierActorId id, PierActorId* out);
    bool (*actor_get_owner)(PierActorId id, PierActorId* out);
    bool (*actor_get_target)(PierActorId id, PierActorId* out);
    /** slot: 0=mainhand 1=offhand 2=helmet 3=chestplate 4=leggings 5=boots */
    bool (*actor_get_equipped_item)(PierActorId id, int32_t slot, void* ctx, PierStrSink sink);
    bool (*actor_set_equipped_item)(PierActorId id, int32_t slot, PierStr item_snbt);
    /** SNBT [{id, ticks, amplifier, visible},…] */
    bool (*actor_get_effects)(PierActorId id, void* ctx, PierStrSink sink);
    /** flag_index: ActorFlags enum value (0-based). */
    bool (*actor_get_status_flag)(PierActorId id, int32_t flag_index);
    bool (*actor_set_status_flag)(PierActorId id, int32_t flag_index, bool value);
    /** SNBT {type:"entity"|"block"|"none", pos:[x,y,z], entity_id?, block_name?} */
    bool (*actor_trace_ray)(PierActorId id, float max_dist, bool include_actors, bool include_blocks, void* ctx,
                            PierStrSink sink);
    bool (*actor_distance_to)(PierActorId id, PierActorId other, double* out);
    /** SNBT {min:[x,y,z], max:[x,y,z]} */
    bool (*actor_get_aabb)(PierActorId id, void* ctx, PierStrSink sink);
    bool (*actor_clone)(PierActorId id, int32_t dim, double x, double y, double z, PierActorId* out);

    /** Block: state get/set, collision shape (dedicated fns) */
    bool (*block_get_state)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr state_name, void* ctx,
                            PierStrSink sink);
    bool (*block_set_state)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr state_name, PierStr value);
    bool (*block_get_collision_shape)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);

    /*  Item: enchants, matching, NBT (dedicated fns)  */
    /** SNBT [{id, level},…] */
    bool (*item_get_enchants)(PierStr item_snbt, void* ctx, PierStrSink sink);
    /** Replace the enchantments on a snapshot. Input is [{id,level},…], with
     *  unique names or numeric IDs and positive vanilla levels. An empty list
     *  clears the set. On failure no output is emitted. */
    bool (*item_set_enchants)(PierStr item_snbt, PierStr enchants_snbt, void* ctx, PierStrSink out);
    /** Compares two item snapshots with Bedrock's matchesItem, ignoring stack count. Returns
     *  false for an unreadable snapshot or a mismatch. Server thread only. */
    bool (*item_matches)(PierStr a, PierStr b);
    bool (*item_get_user_data)(PierStr item_snbt, void* ctx, PierStrSink sink);

    /*  Level: biome, spawn, save, weather, path, sleep (dedicated fns)  */
    bool (*level_get_biome)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);
    bool (*level_get_default_spawn)(int32_t* x, int32_t* y, int32_t* z);
    bool (*level_set_default_spawn)(int32_t x, int32_t y, int32_t z);
    bool (*level_save)(void);
    /** SNBT {sleeping, total_players, active_sleeping} */
    bool (*level_get_sleep_status)(void* ctx, PierStrSink sink);
    bool (*level_update_weather)(float rain_level, int32_t rain_time, float lightning_level, int32_t lightning_time);
    /** Preview a route without moving the actor. SNBT {nodes:[{x,y,z},…],
     *  reached:1b/0b}; partial or empty routes report false in reached.
     *  The slot itself returns false for actors without navigation. */
    bool (*level_find_path)(PierActorId id, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);

    /*  Packet interception, appended and struct_size-gated.
     * Raw wire-format interception in both directions. This is the primitive
     * `send_packet` could not provide: it observes and rewrites bytes that
     * already exist, instead of manufacturing new ones.
     *
     * Delivery unit is exactly ONE packet — the leading unsigned-varint
     * header followed by the packet body. Batching and compression live
     * further down the peer chain (BatchedNetworkPeer splits inbound batches
     * and re-batches outbound ones), so a callback never sees a batch and
     * never has to produce a length prefix.
     *
     * The bridge decodes the header: `packet_id` is its low 10 bits,
     * `sender_sub_id` / `target_sub_id` the two 2-bit fields above it, and
     * `body`/`body_len` point PAST the header. A REPLACE verdict supplies a
     * new BODY only; the bridge re-encodes the header from `edit`, so a
     * rewrite never reproduces varint framing and packet-id remapping is a
     * field assignment rather than a byte-surgery exercise.
     *
     * Dispatch chains: with several subscribers, each one sees the output of
     * the previous, in registration order. The first DROP wins and the rest
     * are skipped. Subscriber lists are snapshotted before dispatch, so a
     * callback may register or unregister (including itself) safely.
     *
     * Threading — read this before touching game state. Inbound callbacks run
     * wherever the connection is pumped and outbound ones wherever the send
     * originates. In practice that is the server thread, but async flush
     * means it is not guaranteed. Treat these as "not necessarily the game
     * thread": a handler stays short, guards its own state, and routes anything
     * that touches the world through `schedule`.
     *
     * Detours install lazily on the first subscriber and are never unpatched
     * (an unsubscribe can arrive from inside the hooked function). With no
     * subscribers the hook bodies fast-path straight to origin. */

    /**
     * Register a raw packet interceptor.
     * `dir_mask` is PIER_PKT_MASK_INBOUND | PIER_PKT_MASK_OUTBOUND (a
     * zero mask registers nothing and returns NULL). Returns NULL on failure.
     */
    PierPacketHookHandle (*packet_hook_register)(
        PierModHandle mod,
        int32_t dir_mask,
        PierPacketCb cb,
        void* user
    );

    /** Unregister. Safe to call from inside the callback. */
    bool (*packet_hook_unregister)(PierModHandle mod, PierPacketHookHandle handle);

    /**
     * Register a connection open/close observer. Returns NULL on failure.
     * The close notification is the only reliable signal for dropping
     * per-connection state: a connection that never finishes the login
     * handshake never becomes a Player, so no player event covers it.
     */
    PierPacketHookHandle (*packet_conn_hook_register)(PierModHandle mod, PierConnCb cb, void* user);

    /** Unregister. Safe to call from inside the callback. */
    bool (*packet_conn_hook_unregister)(PierModHandle mod, PierPacketHookHandle handle);

    /* The client and dimension groups have fixed positions on both targets.
     * If a package is omitted, the host fills its slots with typed stubs. */

    /*  Capability group: client (client_*). All NULL on a server host.
     * Every callback fires on the client thread.  */
    /** Local player's name via ll::service::getClientInstance()->getLocalPlayer().
     *  sink receives the name, or the call returns false if not in a level. */
    bool (*client_get_local_player)(void* ctx, PierStrSink sink);

    /** True when the client is inside a level (a world is loaded). */
    bool (*client_is_in_level)(void);

    /** Current screen name through IClientInstance::getScreenName, such as
     *  "hud_screen" or "pause_screen". Returns false, sinking nothing, before the
     *  client has an instance. PIER_CSTR_TOP_SCREEN_NAME of client_get_str reads the
     *  topmost screen of the stack instead. */
    bool (*client_get_screen_name)(void* ctx, PierStrSink sink);

    /** Register a key binding via ll::input::KeyRegistry::getOrCreateKey.
     *  Returns NULL on failure. The handle is owned by the caller; drop with
     *  client_unregister_key. down_cb/up_cb fire on the client thread. */
    PierKeyHandle (*client_register_key)(
        PierModHandle mod,
        PierStr name,
        int32_t const* key_codes,
        int32_t key_count,
        bool allow_remap,
        PierKeyCb down_cb,
        PierKeyCb up_cb,
        void* user
    );

    /** Unregister a key binding: this mod's handler stops firing and the handle
     *  is freed. The ll::input::KeyHandle itself is not destroyed, since the key
     *  registry keeps one key per name and offers no removal; registering the
     *  same name again reuses that key. */
    bool (*client_unregister_key)(PierKeyHandle handle);

    /** Currently assigned key codes (may differ from defaults if remapped).
     *  sink receives a JSON-style array string "[1,2,3]". */
    bool (*client_get_key_codes)(PierKeyHandle handle, void* ctx, PierStrSink sink);

    /*  Capability group: custom dimensions (md_*). All NULL when pier-dimensions
     * was not built into the host.  */
    /** Whether this host can register custom dimensions. NULL when pier-dimensions
     *  was not built in. Filled in, it answers from a probe of the engine's dimension
     *  definition table, so it can be false on an engine whose layout this build does
     *  not match; the answer is cached after the first call that can make it. */
    bool (*md_is_available)(void);

    /** Per-dimension rules, consulted by the loader's own hooks.
     *
     *  Why this exists instead of gamerules: Bedrock gamerules are
     *  server-wide. Setting `doMobSpawning=false` to quiet a creative plot
     *  world also stops spawning in the survival world. These flags are
     *  checked inside hooks on the actual call sites (Spawner::spawnMob,
     *  Level::explode, ...), so they really are per-dimension.
     *
     *  `rule` is one of PierDimRule. Setting a rule on a dimension the
     *  loader doesn't know about is harmless — the tables are keyed by raw
     *  dimension id and consulted only when that id shows up in a hook.
     *
     *  Dimensions with no entry are left completely alone: the hooks fall
     *  through to origin(), so vanilla dimensions keep vanilla behavior
     *  without the caller having to opt out. */
    void (*md_set_dimension_rule)(int32_t dimension, int32_t rule, bool allow);

    /** Read back a rule. `outAllow` is only written when the dimension has an
     *  explicit entry for that rule; returns false otherwise. A rule number this
     *  host does not know is answered false as well, and md_set_dimension_rule
     *  ignores one, so a binding newer than the host cannot tell "not set" from
     *  "not supported" here. */
    bool (*md_get_dimension_rule)(int32_t dimension, int32_t rule, bool* outAllow);

    /** Drop every rule for a dimension (used when a world is deleted). */
    void (*md_clear_dimension_rules)(int32_t dimension);

    /** Resolve a dimension name to its id. Returns -1 if not found.
     *
     *  Only returns an id for names that are ACTUALLY registered: unknown
     *  names yield -1, never VanillaDimensions::Undefined() (whose numeric
     *  value is mutated at runtime and looks like a valid id).
     *
     *  This is rarely the right call. `md_add_dimension` and
     *  `md_add_dimension_generated` are idempotent, so re-registering the same name
     *  on a later boot returns the same persisted id, and a caller registers
     *  unconditionally at startup instead of probing first. */
    int32_t (*md_get_dimension_id)(PierStr name);

    /*  Append tail, struct_size-gated.
     * The struct's only append point. SDK mirrors declare every field
     * unconditionally, with no cfg or ifdef branches, because the layout is the
     * same on every target.
     *
     * Mod-scoped scheduling.
     * `schedule` / `schedule_after` above take a bare callback with no owner.
     * That is a use-after-free waiting to happen: a mod that schedules a task
     * and is then unloaded leaves the executor holding a function pointer into
     * a freed dylib. These replacements attribute each task to a mod, so the
     * loader can drop still-pending tasks when that mod goes away — the same
     * weak_ptr + ticket discipline the form callbacks already use.
     *
     * The old slots remain (ABI is additive) and still work. The loader now
     * attributes them by the callback's module (address to DLL) and drops
     * pending tasks at unload; mods should still prefer the owned slots below,
     * because attribution by address cannot see a callback that lives in a
     * different module. */

    /** Run `cb(user)` on the server (or client) thread ASAP, owned by `mod`.
     *  Thread-safe. Returns a task id (>0), or 0 if the task was rejected, in
     *  which case neither function is called and `user` stays the caller's.
     *  An accepted task calls exactly one of `cb` and `release` with `user`,
     *  once, while the mod is still loaded: `release` when the task is
     *  cancelled, muted because the mod is disabled, or dropped at unload,
     *  before the dylib goes. `release` may be NULL. */
    uint64_t (*schedule_for)(PierModHandle mod, PierTaskCb cb, void* user, PierReleaseFn release);

    /** As above, delayed by `delay_ms`. Thread-safe. Returns a task id (>0),
     *  or 0 if rejected. */
    uint64_t (*schedule_after_for)(PierModHandle mod, PierTaskCb cb, void* user, uint64_t delay_ms,
                                   PierReleaseFn release);

    /** Drop a task scheduled by this mod if it has not run yet. Returns true
     *  if a pending task was actually dropped, and its `release` is called
     *  before this returns. Safe to call from any thread and from inside
     *  another task. */
    bool (*schedule_cancel)(PierModHandle mod, uint64_t task_id);

    /** Number of tasks this mod still has pending. Intended for a mod to
     *  assert it has drained its own work in on_disable / on_unload, which is
     *  a precondition for being marked "reload_safe" in its manifest. */
    uint32_t (*schedule_pending_count)(PierModHandle mod);

    /*  Client-side container resync
     * `container_set_item` / `_clear` / `_add_item` all write through
     * `Container::setItem`, which mutates the server's copy and sends nothing.
     * The client keeps rendering whatever it last received, so a bulk rewrite
     * (swapping a player's inventory on a cross-dimension teleport, say) looks
     * like it did nothing until the player clicks a slot and forces a resync.
     *
     * Call this once after a batch of writes. Batching matters: this pushes
     * the whole container, so calling it per-slot inside a loop is a packet
     * storm for no benefit. */

    /** Resend a player-owned container (which 0..3) to its owner. Returns
     *  false for block containers (which == 4) — a chest has no single owner
     *  to resend to; its viewers are refreshed by the engine's own container
     *  transaction path. */
    bool (*container_refresh)(PierContainerRef ref);

    /*  Titles
     * The old title verb of the player reached the client by running
     * the console command `title "<name>" title <text>`. Three things are
     * wrong with that and none of them are theoretical:
     *   - the text is pasted into a command line unquoted, so a plot named
     *     `He said "hi"` truncates the command;
     *   - `title`'s text parameter is a `message`, which expands selectors —
     *     a plot named `@e` is a command injection, not a name;
     *   - `/title` has no way to set fade/stay for the same call, so timing is
     *     whatever the client last stored.
     * This slot builds a real SetTitlePacket instead. No wire format crosses
     * the FFI (the packet is constructed field-by-field on this side), so it
     * survives protocol bumps the way `spawn_particle_for` does.
     *
     * `type` is SetTitlePacketPayload::TitleType:
     *   0 Clear · 1 Reset · 2 Title · 3 Subtitle · 4 Actionbar · 5 Times
     * The TextObject variants (6..8) need a ResolvedTextObject and are refused.
     * `text` is ignored for Clear/Reset/Times.
     *
     * Durations are in TICKS. For 2/3/4, when all three are >= 0 a Times
     * packet is sent first so the timing is deterministic rather than
     * inherited from whatever the client last stored; pass -1 for all three to
     * keep the client's current timing. Mixing (-1 with >=0) is refused rather
     * than guessed at — a half-specified duration set has no sane meaning.
     * Server thread only. */
    bool (*player_send_title)(
        PierPlayerSel sel, int32_t type, PierStr text, int32_t fade_in_ticks,
        int32_t stay_ticks, int32_t fade_out_ticks);

    /*  Cross-mod event bus
     * See PierBusCb above for why the loader owns the table instead of mods
     * exchanging pointers. All four are thread-safe; callbacks run on the
     * publishing thread.
     *
     * A mod does not receive its own publishes. Two reasons: a mod that
     * wants to notify itself has a direct function call available, and
     * self-delivery is the one loop shape that no depth limit can distinguish
     * from legitimate work. Cross-mod loops (A publishes → B's handler
     * publishes → A's handler publishes →…) are caught by a depth cap
     * instead; hitting it drops the innermost publish and logs once. */

    /** Subscribe `mod` to `topic`. Returns a subscription id (>0), or 0 if the
     *  topic is empty/oversized, the callback is null, or the mod is unknown.
     *  Subscriptions are dropped automatically when the mod unloads. */
    uint64_t (*bus_subscribe)(PierModHandle mod, PierStr topic, PierBusCb cb, void* user);

    /** Drop one of this mod's subscriptions. Scoped to the caller — a mod
     *  cannot unsubscribe another mod. Returns true if one was removed.
     *  Safe to call from inside a callback (including one's own). */
    bool (*bus_unsubscribe)(PierModHandle mod, uint64_t sub_id);

    /** Deliver `payload` to every *other* mod subscribed to `topic`. Returns
     *  how many subscribers actually ran (0 is normal — nobody is listening).
     *  Return values from subscribers are ignored. */
    uint32_t (*bus_publish)(PierModHandle mod, PierStr topic, PierStr payload);

    /** As above, but collects the veto bit: returns true when any
     *  subscriber returned true. Every subscriber still runs — no
     *  short-circuit — so observers see a consistent stream whether or not an
     *  earlier one refused. `out_delivered` may be NULL. */
    bool (*bus_publish_vetoable)(
        PierModHandle mod, PierStr topic, PierStr payload, uint32_t* out_delivered);

    /** How many subscribers a topic has right now, across all mods. Intended
     *  for skipping the cost of building a payload nobody will read. */
    uint32_t (*bus_subscriber_count)(PierStr topic);

    /*  Plot-boundary confinement
     * Backing store for PIER_DIMRULE_PISTON_CROSS_CELL and
     * PIER_DIMRULE_ENTITY_CROSS_CELL. Those two rules ask "are these two
     * columns in the same plot?", and the answer needs the grid geometry plus
     * the merge markers. The question is asked from
     * `PistonBlockActor::_checkAttachedBlocks` and `Actor::move` — engine tick
     * paths, hundreds of calls a second — so the data is pushed here once and
     * read natively rather than queried back across the FFI.
     *
     * The ownership rule implemented on the loader side mirrors the plugin's
     * own `owning_plot`: a seam between two merged plots counts as plot, a
     * junction counts as plot only when all four surrounding edges are merged.
     * Divergence does not show up as "one column judged wrong" — it shows up as
     * an owner who can place a block by hand on their merged plot but whose
     * piston refuses to push there. Server thread only. */

    /** Replace a dimension's merge markers wholesale. `entries` is `count`
     *  triples `(x, z, mask)`, i.e. `count * 3` int32s; `mask` is a bitset of
     *  1=north, 2=east, 4=south, 8=west matching the plugin's `merged[]`
     *  indices. Only plots that actually carry a marker need to be sent.
     *
     *  Wholesale, not incremental: incremental requires both sides to agree
     *  forever on what is currently in the table, and `unlink` clears the
     *  neighbour before storing itself — a failure in between leaves the two
     *  views apart with no way back. Replacing pulls them into agreement on
     *  every push. The plugin supplies the grid via
     *  md_set_dimension_cells; a push for a dimension without one is dropped with
     *  a warning. Cell geometry, which the mod side must match: with
     *  period = cell + gap, a column at world (x, z) is inside a cell when
     *  mod(x,period) < cell && mod(z,period) < cell. */
    void (*md_set_plot_merges)(int32_t dimension, int32_t const* entries, int32_t count);

    /*  Cross-mod service registry (query-style calls)
     * The bus is one-way broadcast; this is request/response. The shapes differ
     * on every axis, which is why they are separate tables rather than one:
     *
     *   - providers per name: bus any / service exactly one
     *   - nobody registered:  bus normal / service an error the caller handles
     *   - return value:       bus none / service the entire point
     *   - ordering:           bus undefined and must not matter / service n/a
     *
     * Registration is EXCLUSIVE. Two mods answering `plot:can` is not "both
     * run" — it is an ambiguous answer with no way for the caller to pick, so
     * the second registrar is refused loudly. Silent last-wins would make the
     * answer depend on mod load order, which nobody controls and which changes
     * when an unrelated mod is installed.
     *
     * Ownership follows the same weak_ptr + ticket discipline as the bus and
     * the forms: the loader keeps the table, and the call path revalidates the
     * provider immediately before crossing into its dylib.
     *
     * Synchronous, on the caller's thread, no timeout. A provider that blocks
     * blocks the server thread exactly like any other callback; returning
     * "timed out" while the callback kept running would hand the caller a wrong
     * answer AND leave the provider running. */

    /** Register `mod` as the provider of `name`. Returns a registration id
     *  (>0), or 0 if the name is empty/oversized/already taken, the callback is
     *  null, or the mod is unknown. Dropped automatically on unload. */
    uint64_t (*service_register)(
        PierModHandle mod, PierStr name, PierServiceCb cb, void* user);

    /** Drop one of this mod's registrations. Scoped to the caller — a mod
     *  cannot unregister another mod's service. */
    bool (*service_unregister)(PierModHandle mod, uint64_t reg_id);

    /** Call `name` with `request`; the provider's answer arrives through
     *  `reply`. Returns one of PIER_SERVICE_*. A mod cannot call its own
     *  service (it has a direct function call, and self-calls are the least
     *  legible loop shape). */
    int32_t (*service_call)(
        PierModHandle mod, PierStr name, PierStr request, void* ctx, PierStrSink reply);

    /** Every registered service as a JSON array of `{"name":…,"mod":…}`.
     *  For diagnostics and for a caller deciding whether to build a request
     *  nobody can answer. */
    void (*service_list)(void* ctx, PierStrSink sink);

    /*  Bulk world editing, appended and struct_size-gated.
     * What set_block does for one block and its default state, for block
     * states and block entities as NBT, for whole regions, and for entities
     * respawned from saved NBT.
     *
     * update_flags is a bitmask: 1 = notify neighbours, 2 = sync client,
     * 3 = both (equivalent to /setblock), 0 = neither (fastest for bulk
     * fills, but the caller must resync afterwards). Server thread only. */

    /** Write a block from serialized NBT ({name,states,version}, i.e. the
     *  shape get_block produces). */
    bool (*edit_set_block_nbt)(
        int32_t dim, int32_t x, int32_t y, int32_t z, PierStr snbt, int32_t update_flags);

    /** Write a block from a name + optional partial states. An empty
     *  states_snbt means all-default states; the version is taken from the
     *  default state on the loader side — the caller must not supply one. */
    bool (*edit_set_block_states)(
        int32_t dim, int32_t x, int32_t y, int32_t z, PierStr name, PierStr states_snbt,
        int32_t update_flags);

    /** Write a block entity's NBT back (BlockActor::load). The cell must
     *  already hold the matching block. */
    bool (*edit_set_block_entity)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr snbt);

    /** Spawn an entity from full NBT (the inverse of actor_snapshot). When
     *  use_pos is true, (x,y,z) overrides the Pos tag; the UniqueID is
     *  reassigned by the engine and returned via out. */
    bool (*edit_spawn_entity_nbt)(
        int32_t dim, PierStr snbt, bool use_pos, double x, double y, double z,
        PierActorId* out);

    /** Ray trace yielding the BLOCK coordinate and hit face:
     *  {type, block:[x,y,z], facing, pos:[x,y,z], entity}. Type is 0 for a block,
     *  1 for an actor, 2 for an out-of-range actor, or 3 for a miss. On block hits, new hosts
     *  also supply block_name. */
    bool (*edit_trace_ray)(
        PierActorId id, float max_dist, bool include_actors, bool include_blocks, void* ctx,
        PierStrSink sink);

    /*  Same-toolchain fast lane, appended and struct_size-gated.
     * Five slots appended without touching PIER_ABI_VERSION: a pure append is
     * not a version change, and struct_size is the precise gate.
     *
     * Both directions hold. A new loader running an old mod: the old table is a
     * byte-identical prefix of the new one, the mod cannot reach these five
     * slots, and it works unchanged. A new mod on an old loader: SDK runtime
     * init compares struct_size, finds the loader's table shorter than the one
     * it was compiled against, and refuses to load. That is the right outcome,
     * since a mod that reads the lane_publish cell on a loader without it would
     * read out of bounds.
     *
     * In short: the version number tracks "semantics changed", struct_size
     * tracks "the table grew". This change is only the latter.
     *
     * See the long comment at PierLaneDesc above. In one line: service is the
     * cross-language (name, JSON) -> JSON channel, while this is a direct
     * function-table call that holds only when both sides were built by the same
     * toolchain; a fingerprint mismatch yields no pointer and the consumer falls
     * back to service.
     *
     * Server thread only. */

    /** Publish a lane. Exclusive, same discipline as service_register: if the name
     *  is taken, return 0 and name the incumbent in the log. Returns a publish
     *  id (> 0), withdrawn automatically at unload. */
    uint64_t (*lane_publish)(PierModHandle mod, PierStr name, PierLaneDesc const* desc);

    /** Withdraw a lane owned by this mod. Calls release for every outstanding
     *  lease and clears the liveness flag, so a consumer's next check sees the
     *  lane gone instead of jumping through a dead pointer. */
    bool (*lane_unpublish)(PierModHandle mod, uint64_t pub_id);

    /** Acquire a lane. want_fingerprint must be the value the consumer computed
     *  itself.
     *
     *  0 is not a valid fingerprint and always yields PIER_LANE_FINGERPRINT.
     *  It must not mean "skip the check": this call hands over raw vtable and
     *  data pointers, which the consumer then calls through its own table
     *  offsets, so skipping the check is type confusion. To inspect which lanes
     *  exist and what their fingerprints are, use lane_list, which hands over
     *  no pointers at all.
     *
     *  Returns a PIER_LANE_* value. After a successful acquire, lane_release is
     *  mandatory, or the provider's state stays retained.
     *
     *  Threading: callable from any thread. The loader serializes its lane table
     *  behind one lock, so a lease may be acquired on the server thread and used
     *  and returned from a chunk worker thread. The provider's retain and release
     *  hooks then run on that thread too. */
    int32_t (*lane_acquire)(
        PierModHandle mod, PierStr name, uint64_t want_fingerprint, PierLaneRef* out);

    /** Return a lease. Only a lease held by this mod. Returns false when the
     *  provider is already gone, since the loader has called release for it by
     *  then and calling again would be a double free. Callable from any thread,
     *  like lane_acquire. */
    bool (*lane_release)(PierModHandle mod, uint64_t lease);

    /** Every lane, as a JSON array:
     *  [{"name":…,"mod":…,"fingerprint":"0x…","protocol":1,"leases":N,"alive":true}] */
    void (*lane_list)(void* ctx, PierStrSink sink);

    /**
     * List every registered custom dimension as a JSON array:
     * [{"name":"plot_world","dim":1000,"snbt":"{…}"}].
     *
     * Without this slot the md_* family can only be queried by name
     * (md_get_dimension_id), so a caller must already know the name. A world
     * manager taking over an existing save would then be blind to dimensions
     * created by a previous plugin: they sit in dimension_config.json, they are
     * alive in the engine, players can teleport into them, and the manager's
     * table has no row for them. The consequence is not a short listing but
     * dimensions governed by no rules at all, plus the risk that a newly created
     * world is assigned a number that collides with one of them, leaving two
     * worlds sharing a dimension id.
     *
     * name comes from the config file key, dim is the engine-assigned and
     * persisted number, and snbt is the verbatim generation parameters (a plot
     * world gives {layout:{…},seed:N}, a simple world {generatorType:Flat,
     * seed:N}) for the caller to interpret.
     *
     * The sink is invoked ONCE PER DIMENSION, each with one JSON object -- not
     * once with an array. Contrast lane_list above, which hands over a single
     * JSON array. Both shapes exist in this table; each slot says which.
     *
     * The callback is not invoked at all when md_is_available() is false.
     */
    void (*md_list_dimensions)(void* ctx, PierStrSink sink);

    /** Delete the persisted keys of one unloaded chunk. Returns the number of
     *  deleted keys, zero for an absent chunk, or -1 if the chunk is loaded
     *  or storage is unavailable. */
    int32_t (*level_delete_chunk_keys)(int32_t dim, int32_t chunk_x, int32_t chunk_z);

    /**
     * Are the chunks covering [min..max] currently loaded in memory?
     *
     * Companion to level_delete_chunk_keys: erasing save keys only works on
     * unloaded chunks, since a loaded one lives in memory and writes the deleted
     * keys back verbatim on unload, while the erase itself "succeeds" and
     * reports a positive key count. Without this slot a caller can only guess
     * from "nobody is nearby", and guessing wrong fails silently.
     *
     * @return 1 if all are loaded, 0 if at least one is not, -1 if the dimension
     *         is unavailable.
     *
     * Pure append: PIER_ABI_VERSION is unchanged, struct_size is the gate.
     */
    int32_t (*level_chunks_loaded)(int32_t dim, int32_t min_x, int32_t min_z, int32_t max_x, int32_t max_z);

    /**
     * This player's connection id — the same number packet interceptors see
     * in the packet context.
     *
     * A packet callback has only conn_id, not a player, so per-player rewriting
     * of outbound packets is impossible without this: locking the sky color
     * needs the dimension of the person on that connection, which needs to know
     * who they are.
     *
     * The alternative is to periodically send packets that override the
     * server's, and that is wrong: the server sends real time while the mod
     * sends locked time, the two kinds interleave, and the client's sky flickers
     * between them. Rewriting is correct, and rewriting needs this slot.
     *
     * @return the connection id; 0 if the player is offline or their network
     *         identifier is unavailable.
     *
     * Pure append: PIER_ABI_VERSION is unchanged, struct_size is the gate.
     */
    uint64_t (*player_conn_id)(PierPlayerSel who);

    /** Report each full binary save key for one chunk and dimension. The
     *  view is borrowed for the duration of the sink call. Returns the number
     *  of keys reported, or -1 if the save layer is unavailable. */
    int32_t (*level_chunk_keys)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);

    /**
     * Delete one chunk-category key, verbatim.
     *
     * Companion to level_chunk_keys. The key's content is not interpreted:
     * whatever is passed is what gets deleted, which is exactly why it is safe,
     * since it need not understand the subchunk format.
     */
    bool (*level_delete_key)(PierStr key);

    /*  More slots. Removing an actor and healing one are actor_despawn and actor_heal;
     *  a second slot for either would do the same job twice, and two implementations
     *  eventually drift.
     */

    /* Actor enumeration already exists as list_actors (everything in a dimension,
     * with type names); combined with actor_get_num for positions it filters to a
     * box. An actors_in_box slot would do the same job twice, and two
     * implementations eventually drift.
     */

    /**
     * Set the biome over an area.
     *
     * Applied per whole column, so no y is taken: setBiome3d works per y, but
     * Bedrock stores biomes per column. biome is a biome name such as
     * "minecraft:plains".
     *
     * Returns how many columns were set. 0 means none were, either because the
     * chunks are not loaded or because the name was not recognized.
     */
    int32_t (*level_set_biome)(int32_t dim,
                               int32_t minX, int32_t minZ,
                               int32_t maxX, int32_t maxZ,
                               PierStr biome);

    /*  Appended: the liquid layer (waterlogged blocks).
     *
     * In Bedrock, waterlogging is not a block state but a second block in the
     * same cell: stairs, fences or coral in the main layer and water in the
     * liquid layer. get_block and set_block see the main layer only, so copying
     * and pasting waterlogged stairs loses all the water: the main layer is
     * exactly right and the other layer is missing.
     *
     * These two slots expose the liquid layer. An empty layer reads back as
     * "minecraft:air".
     */

    /** Read the liquid layer. The sink receives a block name such as
     *  "minecraft:water"; an empty layer gives air. */
    bool (*get_extra_block)(int32_t dim, int32_t x, int32_t y, int32_t z,
                            void* ctx, PierStrSink sink);

    /** Write the liquid layer. block_spec takes a bare block name or full SNBT;
     *  write "minecraft:air" to clear it. update_flags is as in
     *  edit_set_block_nbt: bit 1 notifies neighbours, bit 2 syncs the client. */
    bool (*set_extra_block)(int32_t dim, int32_t x, int32_t y, int32_t z,
                            PierStr block_spec, int32_t update_flags);

    /*  Appended: tick statistics  */

    /**
     * Ticks per second over the last `window_seconds` (1..60, clipped) of wall
     * clock: the number of Level::tick calls that really ran divided by elapsed
     * time. Stays correct under the tick warp (reads above 20), the tick freeze
     * (reads 0) and lag (reads below 20). Returns -1.0 before the first frame
     * has been sampled. Server thread only.
     */
    double (*get_tps)(int32_t window_seconds);

    /**
     * Milliseconds spent inside Level::tick per tick, averaged over the last
     * `window_seconds` (1..60, clipped). This is the time the server computes,
     * excluding the idle sleep between frames; a healthy server reads a few
     * milliseconds and only approaches 50 when saturated. Returns -1.0 when no
     * tick ran in the window. Server thread only.
     */
    double (*get_mspt)(int32_t window_seconds);

    /*  Appended: packet interception filtered by id  */

    /**
     * As packet_hook_register, but the callback fires only for the listed packet
     * ids (MinecraftPacketIds values, 0..1023). packet_hook_register subscribes
     * to every id and therefore costs one callback per packet in that direction,
     * chunk data included; a mod watching a few ids should use this slot, since
     * a packet no subscriber listed is passed through before any lock is taken.
     * An empty list, or one whose ids are all out of range, is refused. The same
     * unregister slot applies. Any thread.
     */
    PierPacketHookHandle (*packet_hook_register_ids)(
        PierModHandle mod, int32_t dir_mask, int32_t const* ids, size_t count,
        PierPacketCb cb, void* user);

    /*  Appended: bulk block reads and writes  */

    /**
     * As scan_region for blocks, but each distinct block state is serialized
     * once through the palette sink and every cell reports only an index. A
     * region of one million stone cells costs one SNBT serialization instead
     * of one million. Entities are not covered; use scan_region with a null
     * block sink for those. The same 2^24-cell limit applies. Server thread
     * only. Returns false if the dimension is not ready or the region is too
     * large.
     */
    bool (*scan_region_indexed)(int32_t dimension, int32_t x1, int32_t y1, int32_t z1,
                                int32_t x2, int32_t y2, int32_t z2, void* ctx,
                                PierPaletteSink palette, PierCellSink cells);

    /**
     * Fills a box with one block. block_spec is a bare name such as
     * "minecraft:stone" or full SNBT; it is resolved once for the whole box.
     * update_flags is as in edit_set_block_nbt: bit 1 notifies neighbours, bit
     * 2 syncs the client; 0 is the fastest and leaves the client to catch up on
     * the next chunk send. Returns the number of cells written, or -1 if the
     * dimension is not ready, the spec does not resolve, or the box exceeds
     * 2^24 cells. Server thread only.
     */
    int64_t (*edit_fill_region)(int32_t dimension, int32_t x1, int32_t y1, int32_t z1,
                                int32_t x2, int32_t y2, int32_t z2, PierStr block_spec,
                                int32_t update_flags);

    /**
     * Writes many cells in one call. palette holds palette_count block specs,
     * each resolved once; every cell names one by index. A cell whose index is
     * out of range, or whose block did not resolve, is skipped and counted in
     * the return value's complement. Returns the number of cells written, or -1
     * if the dimension is not ready or a pointer is null with a non-zero count.
     * Server thread only.
     */
    int64_t (*edit_set_blocks)(int32_t dimension, PierStr const* palette, uint32_t palette_count,
                               PierBlockCell const* cells, size_t cell_count, int32_t update_flags);

    /**
     * Every slot of a container in one call: the sink receives (slot, item SNBT)
     * for each slot in order, empty slots included as an empty-item snapshot.
     * One container resolution and one FFI crossing replace one of each per
     * slot. Returns false if the container cannot be resolved. Server thread
     * only.
     */
    bool (*container_get_items)(PierContainerRef ref, void* ctx, PierSlotSink sink);

    /** Add a custom dimension with a native terrain from one declarative spec.
     *
     *  `spec_snbt` is a CompoundTag SNBT string:
     *    {seed:123,
     *     height:{min:-64,max:320},            optional, both multiples of 16
     *     sky:{client:"overworld"|"nether"|"end", skylight:true, weather:true,
     *          time:12000},                       optional, 0..23999
     *     sky.time holds this dimension at one tick of day and leaves every other
     *     dimension on the level clock. A nether or end client sky has no day cycle to
     *     begin with, so the field only changes what an overworld sky shows.
     *     terrain:{kind:"native",
     *              generator:"overworld"|"nether"|"end"|"flat"|"void",
     *              biome:"minecraft:plains"}       biome is read for void only
     *
     *  The three vanilla generators carry their structures (villages, fortresses, end
     *  cities); what differs from the vanilla dimension is the seed, the height and
     *  the sky.
     *
     *  `sky.client` is what the client is told in DimensionDefinition: nether and
     *  end skies have no day/night, which is how those dimensions lock time. It is
     *  independent of the server-side generator.
     *
     *  Use md_add_dimension_generated for plugin-defined terrain.
     *
     *  Idempotent by name. Returns dim id (>=3) or -1. */
    int32_t (*md_add_dimension)(PierStr name, PierStr spec_snbt);

    /** Retire a custom dimension: drop it from dimension_config.json, from the host's
     *  own tables and from the dimension factory, so nothing registers it on the next
     *  boot and it stops appearing in md_list_dimensions.
     *
     *  This is not a delete. The chunks the dimension wrote are still in the save, the
     *  engine still holds the id it was given for this session, and a player standing
     *  in it is not moved. What ends is the host's willingness to register the name
     *  again from its own config.
     *
     *  The id is not returned to the pool. A retired name registered again is a new
     *  dimension and gets a fresh id, which leaves the old chunks orphaned on disk and
     *  costs space. Handing the number back instead would point the new dimension at
     *  the terrain of the old one, and nothing about that is recoverable, so the
     *  cheaper mistake is the one this makes.
     *
     *  Returns one of PIER_RETIRE_*. Only PIER_RETIRE_OK changed anything; every other
     *  answer leaves the config, the tables and the factory as they were, so a caller
     *  that owns data about the dimension keeps it. */
    int32_t (*md_retire_dimension)(PierStr name);

    /** Who is calling the service callback that is running right now.
     *
     *  A service callback receives a request and nothing about its sender, so a provider
     *  that keys anything on a name inside the request (an owner, an acting player) is
     *  trusting the request to tell the truth. This slot lets the provider ask the host
     *  instead: inside a PierServiceCb, the sink receives the manifest name of the mod
     *  whose service_call is on the stack. Calls nest, and the innermost one is reported.
     *
     *  Outside a callback, or when the call came without a mod handle, the sink is not
     *  called at all; a provider then knows it cannot attribute the request rather than
     *  attributing it to an empty name. Reads a thread-local, so any thread; a callback
     *  that hops threads loses the attribution, which is the correct answer there. */
    void (*service_caller)(void* ctx, PierStrSink sink);

    /*  Dimensions whose terrain belongs to the mod
     *
     * The three vanilla generators and the void are the engine's own, and this host
     * serves them because they cost it nothing to serve. Everything past that -- a
     * layer stack, a grid of plots, a noise field, a binary terrain format and the
     * code that reads it -- is a mod's, and this host does not want to know its shape.
     * These two slots are the whole of what it needs to know.
     */

    /** Register a dimension the calling mod fills itself.
     *
     *  `spec_snbt` is the shape of md_add_dimension without its terrain section:
     *
     *      {seed:<u32>,
     *       height:{min:<int>,max:<int>},        multiples of 16, inside the world range
     *       sky:{client:"overworld"|"nether"|"end", skylight:<bool>, weather:<bool>,
     *            time:<0..23999, optional>}}
     *
     *  For native structure blueprints use terrain:{kind:"supplied",structures:[{id,
     *  spacing,y,tiles:[{x,y,z,template}]}]}. spacing is 1..1024 chunks; start chunks
     *  are integer multiples on both axes. Tile offsets are blocks relative to the
     *  start chunk's NW corner and base Y. Each Bedrock template compound fits one
     *  chunk horizontally and the dimension height; its chunk offset is within 32
     *  chunks on each axis. Blocks and block entities are supported, not actors.
     *  An optional long terrain.chest_loot_seed seeds each template Chest that has a
     *  LootTable string but no LootTableSeed. The table must resolve to native pools
     *  at registration and Items must be absent or empty. At placement the host mixes
     *  the supplied base seed, dimension name, table path and absolute block position.
     *  An explicit int LootTableSeed keeps its native behavior. Saved chests are not reseeded.
     *  Templates are compiled at registration, not stored in the dimension config.
     *  A live generator cannot change its structures until the next server start.
     *
     *  Alternatively give terrain:{kind:"native",generator:"nether",post_process:1b,
     *  structures:0b} for a callback after native decoration (overworld, nether, end).
     *  structures defaults to true. Unlisted blocks are preserved on an overlay.
     *
     *  `material_palette` and `biome_palette` are newline-separated names. Material
     *  index 0 must be air and is what an untouched column holds. Every name is resolved
     *  once, here: a name outside the block or biome registry refuses the registration
     *  rather than becoming a hole in the terrain later.
     *
     *  `fn` is called on chunk worker threads; the contract is on PierGenerateChunkFn
     *  and is not the usual one. `user` is passed back untouched and is never read.
     *
     *  The dimension, its id and its spec are persisted exactly as md_add_dimension
     *  persists them, so it comes back on the next boot -- but the terrain does not
     *  until a provider registers again. Generation never requests neighbouring chunks.
     *  A material may be a namespaced block or single-line block-state SNBT.
     *  On success the host calls optional release(user) once, on replacement,
     *  retirement or teardown before unloading the DLL, after all fills finish.
     *  On failure the caller retains user. Release must not throw or call host slots.
     *
     *  Idempotent by name. Returns dim id (>=3) or -1. */
    int32_t (*md_add_dimension_generated)(PierModHandle mod, PierStr name, PierStr spec_snbt,
                                          PierStr material_palette, PierStr biome_palette,
                                          PierGenerateChunkFn fn, void* user, PierReleaseFn release);

    /** Give a generated dimension the cell geometry its confinement rules use.
     *
     *  PIER_DIMRULE_PISTON_CROSS_CELL and PIER_DIMRULE_ENTITY_CROSS_CELL ask whether two
     *  positions are in the same cell, and that needs the grid. The geometry belongs to
     *  whatever the mod generated, so the mod states it; the hooks stay here because
     *  they are engine hooks. `cell` and `gap` are in blocks, `cell` positive; a gap of
     *  zero means the cells touch. Passing cell 0 removes the geometry and with it any
     *  answer the two rules could give.
     *
     *  Returns false when the id is not a dimension this host registered. */
    bool (*md_set_dimension_cells)(int32_t dim_id, int32_t cell, int32_t gap);

    /*  Registries  */

    /** Lists one of the engine's registries through `sink`, one JSON object per entry, in
     *  no particular order. `kind` is a PIER_REGISTRY_* value.
     *
     *  A block entry carries the type name, the creative category as the engine numbers
     *  it, whether the type is solid, vanilla, a container, a signal source, a fence, a
     *  rail, a slab, a wall or a crop, whether it holds a block entity, the bare-hand
     *  destroy speed of its default state (negative for a block nothing breaks), its
     *  explosion resistance, the light it emits and its description id.
     *
     *  An item entry carries the full name, the base rarity (0 common to 3 epic), the
     *  maximum stack size, the creative category and whether commands hide it.
     *
     *  An entity entry carries the identifier, whether it has a spawn egg, whether it is
     *  summonable, whether an experiment gates it, and the engine's actor type number,
     *  whose bits say whether it is a mob, a monster, an animal or a water animal.
     *
     *  A command entry carries the name, the description, the permission level as the engine
     *  numbers it (0 any, 1 game directors, 2 admin, 3 host, 4 owner, 5 internal), the raw
     *  flag bits, whether the command is hidden from players, and the aliases that resolve
     *  to it. Every registered command is listed, whichever mod registered it.
     *
     *  What a listing contains is the running game's own content, so a mod that picks
     *  "a random block" or "a random rare item" decides by rules over it rather than by a
     *  list it maintains. Returns false for an unknown kind or a registry
     *  that does not exist yet; nothing is sunk then. */
    bool (*registry_list)(int32_t kind, void* ctx, PierStrSink sink);

    /*  Commands as a player  */

    /** Runs one command as an online player and collects what it printed through `sink`, the
     *  way execute_command does for the console. Server thread only.
     *
     *  The player is the origin of the command: `@s` is the player, relative coordinates
     *  are the player's position, and the permission level the engine sees is the player's
     *  own, not the console's. `cmd` is the command without the slash; one leading slash
     *  is accepted and dropped, since that is how a player types it.
     *
     *  `sink` is called once, with the success flag and the output text, whether the
     *  command succeeded or the engine refused it; a null `sink` discards the output.
     *  Returns false, and sinks nothing, when the player is not online or the level is
     *  not ready: the host did not run the command, which is not the same as the command
     *  failing. */
    bool (*player_execute_command)(PierPlayerSel sel, PierStr cmd, void* ctx,
                                   PierCmdOutputSink sink);

    /*  Client capability group, continued. NULL on a server host, like client_* above;
     * these sit here because a slot only ever goes at the end. Client thread only. */

    /** Reads one PIER_CPROP_* value into *out. Returns false, leaving *out alone, for an
     *  unknown key, a client that has no instance yet, or a key about the
     *  local player while the client is not in a world. A flag reads 1 or 0. */
    bool (*client_get_num)(int32_t prop, double* out);

    /** Reads one PIER_CSTR_* value through `sink`, called once. Returns false, sinking
     *  nothing, for an unknown key or a client that has no instance yet. */
    bool (*client_get_str)(int32_t prop, void* ctx, PierStrSink sink);

    /** The client verbs. Each returns false for a client that has no instance yet, and a
     *  text verb also for empty text; the text verbs need the HUD, which exists once a world
     *  is loaded. True means the call reached the engine, which reports nothing back. */
    /** Shows `message` in the chat of the local player. GuiData::displayClientMessage. */
    bool (*client_show_message)(PierStr message);
    /** Shows `message` above the hotbar. GuiData::setActionBarMessage. */
    bool (*client_set_action_bar)(PierStr message);
    /** Runs `command` as the local player typed it. */
    bool (*client_send_command)(PierStr command);
    /** Plays the interface sound named `sound` at `volume` and `pitch`. IClientInstance::playUI. */
    bool (*client_play_ui_sound)(PierStr sound, float volume, float pitch);
    /** Captures the mouse for the game. IClientInstance::grabMouse. */
    bool (*client_grab_mouse)(void);
    /** Releases the mouse to the screen. IClientInstance::releaseMouse. */
    bool (*client_release_mouse)(void);
    /** Disables game input, or enables it again. IClientInstance::setDisableInput. */
    bool (*client_set_input_disabled)(bool value);
    /** Leaves the world for the menus, asynchronously. IClientInstance::requestLeaveGame. */
    bool (*client_leave_level)(void);
    /** Suspends input, or resumes it. IClientInstance::setSuspendInput. */
    bool (*client_set_suspend_input)(bool value);
    /** Suspends movement input, or resumes it. IClientInstance::setSuspendDirectionalInput. */
    bool (*client_set_suspend_directional_input)(bool value);
    /** Enables in-game input, or disables it. IClientInstance::setInGameInputEnabled. */
    bool (*client_set_game_input_enabled)(bool value);
    /** Refocuses the mouse; `value` says whether focus was lost. IClientInstance::refocusMouse. */
    bool (*client_refocus_mouse)(bool value);
    /** Mutes the game's audio. IClientInstance::muteAudio. */
    bool (*client_mute_audio)(void);
    /** Unmutes the game's audio. IClientInstance::unMuteAudio. */
    bool (*client_unmute_audio)(void);
    /** Fades the music out. IClientInstance::fadeOutMusic. */
    bool (*client_fade_out_music)(void);
    /** Sets the interface scale offset. IClientInstance::setGuiScaleOffset. */
    bool (*client_set_gui_scale_offset)(int32_t offset);
    /** Resets the local player's movement input. IClientInstance::resetPlayerMovement. */
    bool (*client_reset_player_movement)(void);
    /** Opens the leave-game screen. IClientInstance::tryPushLeaveGameScreen. */
    bool (*client_push_leave_game_screen)(void);
    /** Opens the content log history. IClientInstance::openContentLogHistory. */
    bool (*client_open_content_log_history)(void);
    /** Opens the How to Play screen at `topic`, or at its start when `topic` is empty.
     *  IClientInstance::navigateToHowToPlayScreen. */
    bool (*client_navigate_how_to_play)(PierStr topic);
    /** Puts `message` on the clipboard; an empty message empties it. AppPlatform::setClipboard. */
    bool (*client_set_clipboard)(PierStr message);

    /** Feeds the name of every binding ll::input::KeyRegistry holds to `sink`, one call
     *  each, whichever mod registered it. */
    bool (*client_list_keys)(void* ctx, PierStrSink sink);

    /*  Native escape hatch (native_*); its section near the top of this file is the
     * contract. Filled on every host. While config.json leaves native_detour off, each
     * slot but native_enabled answers PIER_NATIVE_DISABLED. Call them on the thread the
     * host calls the mod on: the server thread, or the client thread on a client host.
     * Every `out` is set to NULL or 0 first and written on PIER_NATIVE_OK only. */

    /** Whether native_detour is on, so the other native_* slots can answer. Logs
     *  nothing. */
    bool (*native_enabled)(void);

    /** The address of an engine function by its decorated symbol name, through the
     *  host's own resolution, ll::memory::SymbolView::resolve. */
    int32_t (*native_resolve_symbol)(PierModHandle mod, PierStr symbol, void** out);

    /** The first match of a byte pattern in the engine executable. `pattern` is tokens
     *  separated by spaces, each two hexadecimal digits or a wildcard written "?" or
     *  "??", such as "48 8B ?? 08". A token of any other shape refuses the call; it is
     *  never read as a byte. */
    int32_t (*native_resolve_signature)(PierModHandle mod, PierStr pattern, void** out);

    /** An export of a module already loaded into the process, through GetModuleHandle
     *  and GetProcAddress. An empty `module` names the engine executable. LeviLamina's
     *  own API is reached this way, as an export of LeviLamina.dll under its decorated
     *  name. The host never loads a module for this call. */
    int32_t (*native_module_export)(PierModHandle mod, PierStr module, PierStr name,
                                    void** out);

    /** The address of one engine service object, `kind` a PIER_NATIVE_OBJ_* value.
     *  PIER_NATIVE_NOT_FOUND while the object does not exist, as the level before a world
     *  loads, and for a client-only kind on a server host. */
    int32_t (*native_object)(PierModHandle mod, int32_t kind, void** out);

    /** The Player object of an online player, resolved like every other selector. */
    int32_t (*native_player)(PierModHandle mod, PierPlayerSel sel, void** out);

    /** The Actor object of a loaded actor. */
    int32_t (*native_actor)(PierModHandle mod, PierActorId id, void** out);

    /** The Dimension object of a dimension id, custom dimensions included. A custom
     *  dimension the engine has not built yet is built by this call, the same as a block
     *  write into it would build it. */
    int32_t (*native_dimension)(PierModHandle mod, int32_t dim, void** out);

    /** The BlockSource of a dimension id, under the same rule as native_dimension. */
    int32_t (*native_block_source)(PierModHandle mod, int32_t dim, void** out);

    /** Installs a native detour on `target` through ll::memory::hook.
     *
     *  `detour` must have the exact signature and calling convention of `target`, which
     *  the host cannot check. `priority` is 0 highest to 400 lowest with 200 normal, the
     *  values of ll::memory::HookPriority; a value outside 0..400 refuses the call. On
     *  PIER_NATIVE_OK *out_original receives the address through which the detour calls
     *  the next detour or the engine, and *out_id the id native_hook_remove takes.
     *
     *  The host records which mod installed what. When a mod unloads, every detour it
     *  still holds is removed before its dll is unmapped. A call already running inside
     *  a detour on another thread is not waited for, so a mod unloaded at runtime removes
     *  its detours itself first or keeps them off other threads. One (target, detour)
     *  pair installs once; a second install of the same pair is refused. */
    int32_t (*native_hook_install)(PierModHandle mod, void* target, void* detour,
                                   int32_t priority, void** out_original, uint64_t* out_id);

    /** Removes a detour this mod installed. PIER_NATIVE_NOT_FOUND for an id this mod does
     *  not hold, one already removed included. PIER_NATIVE_FAILED when the engine-side
     *  removal fails; the detour then stays recorded and is tried again at unload. */
    int32_t (*native_hook_remove)(PierModHandle mod, uint64_t id);

    /*  Client capability group, options. NULL on a server host. Client thread only. An
     * option is addressed by the key options.txt stores it under, and its value travels in
     * the text form options.txt holds. The engine declares no names for OptionID, so each
     * call walks the ids the registry reports valid. */

    /** Feeds every option to `sink`, one (key, value) pair each, as Option::save writes
     *  them. An option that stores several keys, such as one value per input mode, feeds
     *  each. Returns false for a client that has no instance yet. */
    bool (*client_option_list)(void* ctx, PierKvSink sink);

    /** Reads one option by its options.txt key through `sink`, called once. Returns false,
     *  sinking nothing, for an unknown key or a client that has no instance
     *  yet. */
    bool (*client_option_get)(PierStr key, void* ctx, PierStrSink sink);

    /** Writes the option that stores `key`, passing `value` to Option::load, the parser
     *  options.txt is read with. Returns false for an unknown key or a client that has no
     *  instance yet. Option::canModify has no client export, so the setter cannot check
     *  whether an option is locked. The engine keeps what it can parse and reports nothing,
     *  so a caller that needs to know reads the key back. The host does not write options.txt. */
    bool (*client_option_set)(PierStr key, PierStr value);

    /*  World state readers. Server thread only. */

    /** Reads one PIER_WPROP_* value of dimension `dim` into *out. Returns false, leaving *out
     *  alone, for an unknown key, a dimension that does not exist, or a level
     *  that is not ready. A custom dimension not built yet is built by this call, the same as
     *  a block read from it would build it. */
    bool (*world_get_num)(int32_t dim, int32_t prop, double* out);

    /*  Host information. Thread-safe. */

    /** Returns the mods root directory path, such as "C:\BDS\mods" on Windows.
     *  This is the directory where LeviLamina loads mods from (ll::mod::getModsRoot()). */
    bool (*get_mods_root)(void* ctx, PierStrSink sink);

    /** Enumerates all currently loaded pier mods. For each mod, calls sink with SNBT
     *  containing {name:"mod_name",version:"1.0.0",dir:"C:/BDS/mods/mod_name"}. */
    bool (*list_loaded_mods)(void* ctx, PierStrSink sink);

    /* World snapshots. Server thread. A successful call sinks one UTF-8 JSON value.
     * False indicates an unavailable world or chunk, or invalid arguments.
     * Chunk queries never load a chunk. The snapshot is independent of later world changes. */

    /** The next scheduled or random block ticks in a loaded chunk, in heap order, including removed
     * entries. Each JSON entry has pos, block, due, priority and removed. */
    bool (*chunk_ticks)(int32_t dim, int32_t chunk_x, int32_t chunk_z, bool random, void* ctx, PierStrSink sink);

    /** Structure spawn positions and structure-piece boxes in one loaded chunk. The JSON fields are
     * spawn_positions and pieces. Box corners are inclusive block coordinates. */
    bool (*chunk_structures)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);

    /** The live circuit component at a loaded block, or JSON null for no component. Includes its
     * flags, upstream sources and associated positions. */
    bool (*circuit_component)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);

    /** Block positions of the active redstone components in one loaded chunk. */
    bool (*chunk_circuits)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);

    /** One village by UUID, or JSON null if it no longer exists. Contains raid_bounds, dwellers and
     * points_of_interest including owner links. */
    bool (*village_details)(int32_t dim, PierStr uuid, void* ctx, PierStrSink sink);

    /** The portal manager records as an array of {dimension, pos, span, x_step, z_step}. */
    bool (*portal_records)(void* ctx, PierStrSink sink);

    /** Reads the engine simulation timer scale and remaining stepping ticks on the server
     * thread. */
    bool (*simulation_clock)(float* scale, float* stepping);

    /** Sets the engine simulation multiplier. Zero stops simulation time. The pause switch is
     * independent. */
    bool (*simulation_set_scale)(float scale);

    /** Sets the engine simulation pause switch. */
    bool (*simulation_set_paused)(bool paused);

    /** Replaces the simulation timer stepping count with a positive number of ticks. */
    bool (*simulation_step)(int32_t ticks);

    /** Sends one SimTimeScale level event to the selected player. The server timer and abilities
     * are unchanged. */
    bool (*player_send_time_scale)(PierPlayerSel player, float scale);

    /** Refreshes natural spawning counters for a loaded chunk and sinks one JSON snapshot with
     * surface and underground counts and caps. */
    bool (*spawn_density)(int32_t dim, int32_t chunk_x, int32_t chunk_z, void* ctx, PierStrSink sink);

    /** Evaluates biome spawn rules at this ground block. Sinks JSON null for a column without a
     * matching spawn floor. */
    bool (*spawn_conditions)(int32_t dim, int32_t x, int32_t y, int32_t z, void* ctx, PierStrSink sink);

    /** Replaces the seven natural spawning caps for one side of a dimension. Fractional engine
     * caps are preserved. Refused while a mod owns an override for this pool. */
    bool (*spawn_set_density_caps)(int32_t dim, bool surface, const float* caps, size_t count);

    /** Creates a group from a JSON array of line, box, arrow, cylinder or text primitives. Zero
     * indicates failure. The calling mod owns the group. */
    uint64_t (*draw_geometry)(PierModHandle mod, int32_t dim, PierStr shapes);

    /** Removes a geometry group owned by the caller and all of its primitives. Remaining groups
     * are removed on mod unload. */
    bool (*remove_geometry)(PierModHandle mod, uint64_t id);

    /** Starts a profile window with per-tick times, chunk and queue attribution, actor names and
     * subsystem totals. Consumes the same report as profile_take. */
    bool (*profile_begin_detailed)(uint32_t ticks);

    /** Overrides the maximum entries drained per block queue call. A nonnegative limit has one
     * owner. Pass -1 to restore vanilla or unload the owner. */
    bool (*set_block_tick_limit)(PierModHandle mod, int32_t limit);

    /** Starts or stops collecting completed Nether and End decoration passes for this mod.
     * Worker threads only record owned data. Stopping discards unread passes. */
    bool (*decoration_watch)(PierModHandle mod, bool enable);

    /** Drains completed decoration batches as one JSON array on the server thread. Each includes
     * dimension, chunk, saved neighbors and feature placements in order. After 4096 unread
     * passes, a failed read discards the incomplete window and collection resumes. */
    bool (*decoration_take)(PierModHandle mod, void* ctx, PierStrSink sink);

    /** Reads the storage-backed saved flag without loading or generating the chunk. */
    bool (*chunk_saved)(int32_t dim, int32_t chunk_x, int32_t chunk_z, bool* saved);

    /** Sends a client-only game mode. Pass -1 to restore the authoritative mode and
     * resynchronize abilities. */
    bool (*player_view_mode)(PierPlayerSel player, int32_t mode);

    /** Shows a client-only replica of the source to the viewer with fresh identities, current
     * appearance and skin. Returns a mod-owned handle, zero on failure. */
    uint64_t (*player_create_replica)(PierModHandle mod, PierPlayerSel viewer, PierPlayerSel source);

    /** Removes a replica created by this mod. A disconnected viewer also releases the handle. */
    bool (*player_remove_replica)(PierModHandle mod, uint64_t id);

    /** Evaluates the tool definition against a concrete block and the supplied stack context on
     * the server thread. */
    bool (*item_mining_speed)(PierStr tool, PierStr stack, int32_t dim, int32_t x, int32_t y, int32_t z, float* speed);

    /** Attempts an explicit natural herd at or below a loaded block. Applies biome, herd and
     * density rules without the natural player-distance exclusion. Returns the identifiers of
     * spawned mobs. */
    bool (*spawn_cluster)(int32_t dim, int32_t x, int32_t y, int32_t z, uint32_t global_cap, void* ctx, PierStrSink sink);

    /** Overrides the natural global spawning limit after each mob-count update. Pass -1 or
     * unload the owner to restore the vanilla budget. */
    bool (*spawn_set_global_cap)(PierModHandle mod, int32_t cap);

    /** Replaces the block at a loaded position and retains its compatible block actor. Refuses
     * an incompatible replacement before changing the cell. */
    bool (*replace_block_preserving_entity)(int32_t dim, int32_t x, int32_t y, int32_t z, PierStr block, int32_t flags);

    /** Last server tick duration recorded by the engine profiler, in nanoseconds. */
    uint64_t (*last_server_tick_ns)(void);

    /** Spawns one mob above a loaded floor position with the natural-spawn flag. The engine's
     * aquatic spawn pools use the block corner. Other pools use a 0.49 offset on X and Z.
     * Returns the new actor ID through out or false if the mob cannot be created. */
    bool (*spawn_natural_mob)(int32_t dim, PierStr type_name, int32_t x, int32_t y, int32_t z, PierActorId* out);

    /** Applies selected entries of a seven-float spawning pool on dimension initialization and
     * immediately if already loaded. Each bit selects one category. A zero mask restores the
     * original caps, as does unloading the owning mod. A different owner is refused. */
    bool (*spawn_override_caps)(PierModHandle mod, int32_t dim, bool surface, uint32_t mask, float const* caps);
    /** Queues a mod-owned task on the current dedicated or integrated server thread. Callable
     * from either game thread. Returns zero if no local server exists. The ticket can be
     * canceled with schedule_cancel, and cannot execute in a later server instance. */
    uint64_t (*schedule_on_server_for)(PierModHandle mod, PierTaskCb cb, void* user,
                                       PierReleaseFn release);
    /** Opens a database under this mod's data directory for the current world. Returns NULL
     * without an active local world or when the relative path cannot be opened. The caller
     * closes the handle with kvdb_close. Call from the server thread. */
    PierKvDbHandle (*kvdb_open_world)(PierModHandle mod, PierStr path, bool create_if_missing);
    /** Starts detailed sampling for 1 to 12000 server ticks. A busy sampler or an invalid window
     * returns false. If omit_first_chunk_spawn is true, the first spawner call in each sampled
     * chunk tick is skipped and block work is timed from that call to the next queue drain.
     * Normal spawning resumes at the end of the window or on caller unload. A completed
     * report includes queue_peaks with dim, x, z and entries for the first pending block.
     * Read the result with profile_take on the server thread. */
    bool (*profile_begin_detailed_with)(PierModHandle mod, uint32_t ticks, bool omit_first_chunk_spawn);
    /** Lists the [x,y,z] positions returned by the block source for a world-space search box.
     * The engine can include positions outside the box from the same chunks. Its order is kept
     * and preserved entities are excluded. The synchronous sink receives an array, empty for no
     * matches. Returns false for an unloaded dimension, invalid bounds or an absent sink. */
    bool (*block_entities_in_box)(int32_t dim, double min_x, double min_y, double min_z, double max_x, double max_y, double max_z, void* ctx, PierStrSink sink);

    /** Formats a live tag for display in chat, with engine colors and indentation. Server thread.
     * source 0 reads block serialization, 1 reads its block entity at (dim,x,y,z), 2 saves actor,
     * and 3 saves that player's selected item. Only block sources use the coordinates.
     * path is a JSON array of compound keys (strings) and list indices (unsigned integers);
     * [] selects the whole tag. The synchronous sink receives the text once. Returns false for
     * an unavailable source, a missing or invalid path, or a failed save. */
    bool (*nbt_display)(int32_t source, PierActorId actor, int32_t dim, int32_t x, int32_t y, int32_t z, PierStr path, void* ctx, PierStrSink sink);
    /** Traces the actor's line of sight against blocks whose material is not liquid.
     * When include_actors is true, actors can be hit before the first matching block.
     * Returns the same hit record as edit_trace_ray. A miss is a successful query.
     * Server thread; returns false for a missing actor or sink, or an invalid distance. */
    bool (*actor_trace_without_liquids)(PierActorId actor, float max_dist, bool include_actors, void* ctx, PierStrSink sink);
    /** Collects every completed decoration pass for this mod until drained or stopped.
     * Retained memory grows with pending passes. Read them with decoration_take and stop with
     * decoration_watch(mod, false). Returns false if this mod already has a watch. */
    bool (*decoration_watch_all)(PierModHandle mod);
    /** Uses the local client registry with the arguments and return value of
     * register_command. Client thread. */
    bool (*client_register_command)(
        PierModHandle mod,
        PierStr name,
        PierStr description,
        int32_t permission,
        PierCommandCb cb,
        void* user
    );
    /** Uses the local client registry with the arguments and return value of
     * register_command_ex. Client thread. */
    bool (*client_register_command_ex)(
        PierModHandle mod,
        PierStr name,
        PierStr description,
        int32_t permission,
        PierStr overloads_snbt,
        PierCommandCb cb,
        void* user
    );
    /** Uses the local client registry with the arguments and return value of
     * register_command_enum. Client thread. */
    bool (*client_register_command_enum)(PierStr name, PierStr values_snbt);
    /** Uses the local client registry with the arguments and return value of
     * register_command_soft_enum. Client thread. */
    bool (*client_register_command_soft_enum)(PierStr name, PierStr values_snbt);
    /** Uses the local client registry with the arguments and return value of
     * update_command_soft_enum. Client thread. */
    bool (*client_update_command_soft_enum)(PierStr name, int32_t op, PierStr values_snbt);
    /** Claims one engine interception point until unlisten or unload. Zero means unavailable
     * or busy. Each point has one owner. Unhandled calls use the engine. Point, input and
     * decision types are 1 push (PierEnginePush, bool allow), 2 visibility
     * (PierVisibilityQuery, float override), 3 circuit (PierCircuitLink, bool keep), 4
     * recipients (PierPacketRecipient, bool include), 5 networking (uint64_t policy identity,
     * bool defer within this batch), 6 player iteration (PierPlayerIteration, bool use
     * validated snapshot), 7 chunk choice (PierChunkChoice, PierChunkSelection), 8 random
     * tick (PierRandomTickAccess, no decision), 9 publication (PierPublishedChunk, bool
     * park), 10 waypoint group (PierWaypointGroup, bool run), 11 waypoint style
     * (PierWaypointView, PierWaypointStyle), 12 locator (PierLocatorPair, bool skip), 13
     * frame (PierFrameBoundary, no decision), and 14 locator bar (PierLocatorBar, bool shown:
     * whether the other players are on this player's bar, which holds what the rule
     * playerWaypoints says until the callback changes it). Native engine threads may invoke
     * callbacks concurrently. Use only the borrowed operations off the server thread. */
    uint64_t (*engine_listen)(PierModHandle mod, int32_t point, PierEngineCb callback, void* user);
    /** Releases an owned engine registration. In-flight callbacks may complete. Returns false
     * for an unknown ID. */
    bool (*engine_unlisten)(PierModHandle mod, uint64_t id);
    /** Reads both native cache entry limits. Returns false when the host cannot identify both
     * limits. */
    bool (*chunk_cache_limits)(uint32_t* blending, uint32_t* existence);
    /** Overrides both limits together. Restore releases the owner and reinstates the previous
     * limits. Returns false for unavailable limits, a conflicting owner or an invalid
     * request. */
    bool (*chunk_cache_override)(PierModHandle mod, uint32_t blending, uint32_t existence, bool restore);
    /** Reads the async worker pool backlog threshold in seconds. Returns false without a live
     * pool. */
    bool (*worker_backlog)(float* seconds);
    /** Sets a finite nonnegative backlog threshold or restores the owned override. Unload
     * releases ownership. Returns false if the pool or ownership is unavailable. */
    bool (*worker_backlog_override)(PierModHandle mod, float seconds, bool restore);
    /** Lists entity tracker keys as JSON pairs of map ID and actor ID. Returns false without
     * a server level or sink. */
    bool (*map_entity_trackers)(void* ctx, PierStrSink sink);
    /** Removes matching entity tracker keys through the map data manager. With single_map
     * set, searches only map_id. Returns the count removed or -1 when the level is
     * unavailable. */
    int64_t (*map_remove_entity_trackers)(PierActorId actor, bool single_map, int64_t map_id);
    /** Installs or replaces a data-only native natural-spawn candidate profile for one
     * dimension. The profile selects canonical entity identifiers already present in
     * Bedrock's biome spawn tables; their behavior-pack MobSpawnRules remain native and
     * continue to evaluate brightness, height, fluids, blocks, distance, difficulty,
     * world age and entity-specific conditions. Bedrock then performs placement, space,
     * collision, density, herd, cap and spawn-event processing. The optional rules object
     * adds cheap profile gates for brightness, height and surface/fluid kind. An empty
     * payload removes this mod-owned profile; {entries:[]} suppresses natural candidates
     * in the dimension. Server thread only. Released automatically on mod unload. */
    bool (*spawn_set_native_profile)(PierModHandle mod, int32_t dim, PierStr profile_snbt);
    /** As service_call, but resolves name and checks the provider's manifest name and
     * registration ID under the same lock. A stale or mismatched endpoint is NOT_FOUND. */
    int32_t (*service_call_bound)(PierModHandle mod, PierStr name, PierStr owner, uint64_t registration,
                                 PierStr request, void* ctx, PierStrSink reply);
    /** Enumerate event IDs on the server thread. False means enumeration did not finish;
     * discard even IDs already delivered to the sink. An empty successful list is valid. */
    bool (*list_events_checked)(void* ctx, PierStrSink sink);
    /** Suspends or resumes a custom dimension. A suspended dimension is not ticked:
     *  Dimension::tick and Dimension::tickRedstone return before the engine runs them, so
     *  nothing in it moves, grows, spawns or computes a circuit, and the chunks nobody
     *  holds go to the chunk garbage collector. The dimension object, its saved data and
     *  its id stay, and resuming clears the flag. A player inside stands in a frozen
     *  world: keeping players out, and resuming before one enters, is the caller's job.
     *  A suspension belongs to the mod that set it, another mod cannot lift it, and it is
     *  lifted when that mod unloads. Returns false when dim is not a custom dimension of
     *  this host, when another mod holds the suspension, or when the hooks cannot be
     *  installed. Server thread only. */
    bool (*md_set_dimension_suspended)(PierModHandle mod, int32_t dim, bool suspended);
    /** 1 when the custom dimension is suspended, 0 when it runs, -1 when dim is not a
     *  custom dimension of this host. */
    int32_t (*md_dimension_suspended)(int32_t dim);

    /*  The calling mod's own directories. Thread-safe. */

    /** Sinks one directory of `mod`, a PIER_DIR_* value, as LeviLamina keeps it for that mod:
     *  where its manifest is, and its data, config and lang directories under it. A mod
     *  finds its files here and never builds the path from a folder name, which LeviLamina
     *  has changed before. The directory may not exist yet; the mod creates it. False for an
     *  unknown `which` or a handle that is not a loaded mod. */
    bool (*mod_dir)(PierModHandle mod, int32_t which, void* ctx, PierStrSink sink);

    /** Shows block `block` (an id such as "minecraft:barrier") at x y z of the player's
     *  dimension to this player alone; the world and every other player keep the real block.
     *  An empty `block` shows the real block again. The client keeps what it was shown until
     *  that block changes or its chunk is sent again, so a caller that moves a shown block
     *  restores the old place. False for a player offline, an unknown id, or a packet this
     *  version builds differently. Server thread only. */
    bool (*player_show_block)(PierPlayerSel sel, int32_t x, int32_t y, int32_t z, PierStr block);

    /*  Added since ABI v3 was released.
     * A host whose table ends before one of these refuses a mod that was built
     * against it. */

    /** The fingerprint of this host's PierApi cut to its first `table_size` bytes, computed as
     *  PIER_ABI_TABLE_LAYOUT is; 0 when that is not where the released table or a slot added
     *  to it ends. A mod that was built against added slots asks for its own sizeof(PierApi)
     *  at load, after struct_size and before it calls one of them, and refuses the host unless
     *  the answer is its PIER_ABI_TABLE_LAYOUT. Thread-safe. */
    uint32_t (*table_layout)(uint32_t table_size);

    /** Raises the script event `id` with the text `message` as the server: the scripts of
     *  every behavior pack hear it in system.afterEvents.scriptEventReceive, with the source
     *  type Server. `id` carries a namespace, as in "mypack:hello". `message` arrives as it
     *  was given; /scriptevent, which raises the same event, expands selectors in it and is
     *  refused while cheats are off.
     *  Returns how many of the engine's listeners for script events were given it, and -1
     *  without a server level or for an id without a namespace. The script engine is one such
     *  listener for all scripts together, so the number does not say that any script
     *  subscribed: a mod that has to know has its pack answer. Server thread only. */
    int32_t (*script_event_send)(PierStr id, PierStr message);

    /** Locks or frees one group of the player's own inputs, a PIER_INPUT_* value, as
     *  /inputpermission does. The server keeps the lock and tells the client. An input that
     *  two locked groups share stays locked until both are free. PIER_PPROP_INPUT_LOCKS reads
     *  what is locked. False for a player offline or an unknown group. Server thread only. */
    bool (*player_set_input_lock)(PierPlayerSel sel, int32_t input, bool locked);

    /** Keeps the chunks that cover the block columns min to max of a dimension loaded and
     *  ticking, whether or not a player is near, until chunk_release or until the mod
     *  unloads. Nothing of it is saved with the world, so a server that stops in between
     *  leaves nothing behind, which an area of /tickingarea does. The chunks load over the
     *  next ticks and level_chunks_loaded says when they are there. Returns the hold, or 0 for
     *  a dimension that is not there, corners the wrong way round, or a side longer than 255
     *  chunks. Server thread only. */
    uint64_t (*chunk_hold)(PierModHandle mod, int32_t dim, int32_t min_x, int32_t min_z, int32_t max_x, int32_t max_z);
    /** Ends a hold; the chunks unload as they would have without it. False for one that is not
     *  the calling mod's or has ended. Server thread only. */
    bool (*chunk_release)(PierModHandle mod, uint64_t hold);

    /** Creates a mod-owned image overlay on a named client screen, e.g. start_screen or
     * hud_screen. Returns zero on failure. Only visible, interactive surfaces under the
     * free cursor consume mouse buttons and wheel, never gameplay with the mouse grabbed.
     * All surface operations are thread-safe. Only the client thread touches textures. */
    uint64_t (*client_surface_create)(PierModHandle mod, PierStr screen, PierSurfaceLayout const* layout);

    /** Queues placement, layer and flags for the next render. Thread-safe. Dimensions must
     * be finite and positive. Hiding drops pointer capture without discarding the image. */
    bool (*client_surface_set_layout)(PierModHandle mod, uint64_t surface, PierSurfaceLayout const* layout);

    /** Copies one complete image before returning. Thread-safe. A newer submission may
     * replace an undrawn one. Each dimension must be in 1..4096. Returns false on invalid
     * input or wrong ownership. Success queues the image, not a guarantee of presentation. */
    bool (*client_surface_present)(PierModHandle mod, uint64_t surface, PierSurfaceImage const* image);

    /** Pops the oldest pointer event. Consecutive moves coalesce. False if none is pending
     * or the caller does not own the surface. Thread-safe. */
    bool (*client_surface_poll_event)(PierModHandle mod, uint64_t surface, PierSurfaceEvent* out);

    /** The last matching view's logical size and physical pixels per GUI unit. Thread-safe.
     * False before the first matching view or if the caller does not own the surface. */
    bool (*client_surface_get_metrics)(PierModHandle mod, uint64_t surface, float* width, float* height, float* scale);

    /** Invalidates the handle immediately. The client reclaims the texture on a render pass.
     * False for a stale or foreign surface. Unloading a mod also removes all its surfaces. */
    bool (*client_surface_destroy)(PierModHandle mod, uint64_t surface);

    /** Like scan_region_indexed, but for layer 1, skipping empty (air) cells.
     * Non-empty entries carry the full serialization tag including liquid depth.
     * The caller must ensure the region is loaded. */
    bool (*scan_extras_indexed)(int32_t dimension, int32_t x1, int32_t y1, int32_t z1,
                                int32_t x2, int32_t y2, int32_t z2, void* ctx,
                                PierPaletteSink palette, PierCellSink cells);
    /** The saved form of something live as little-endian NBT, one root compound, straight from
     *  the engine. Text loses what is not text, such as the raw bytes of a storage key.
     *  `source` counts as in nbt_display: 0 the block at (dimension, x, y, z), 1 its block
     *  entity, 2 the actor `id`, 3 the item that player has selected; and 4 the block that
     *  shares the cell, such as water. Actor sources ignore the coordinates, block sources `id`.
     *  False for a source that is not there or a chunk that is not loaded. Server thread only. */
    bool (*nbt_snapshot_le)(int32_t source, PierActorId id, int32_t dimension,
                            int32_t x, int32_t y, int32_t z, void* ctx, PierBytesSink sink);
    /** Keeps projectiles that rest in a block, such as arrows and tridents, where they were
     *  saved when their chunk loads. The engine's first collision pass pushes an embedded one
     *  out of its block, and it falls. Only one whose block is still there is put back.
     *  Off by default, and on while any mod asks for it. A mod's request ends with it or with
     *  `enabled` false. False if a hook could not be installed. Thread-safe. */
    bool (*actor_keep_contacts)(PierModHandle mod, bool enabled);
    /** Puts a projectile to rest in the block its StuckToBlockPos names, as an arrow or a
     *  trident rests that has hit it. One that edit_spawn_entity_nbt makes from a saved one is
     *  pushed out of its block by the engine's collision pass and falls; this call, in the
     *  same tick, puts it back. x, y, z is where it rests and hit_* the point it struck, both
     *  world coordinates within that block. Nothing of the hit happens again.
     *  False for an actor that is not a projectile or is moving, for points outside the block,
     *  and for a block that is air or not loaded. Server thread only. */
    bool (*actor_rest_in_block)(PierActorId id, double x, double y, double z,
                                double hit_x, double hit_y, double hit_z);

    /** What the redstone inside a box remembers and no block state shows: the delay lines of
     *  repeaters, what comparators have measured, burnout counters, pulses, power levels and
     *  the block ticks still pending. Little-endian NBT, one root compound. The caller keeps
     *  it as it is and hands it to edit_place with a copy of the same box, at any position.
     *  Take it in the same tick as the blocks. Corners are inclusive.
     *  False for a dimension that is not ready, a chunk that is not loaded, or a box of more
     *  than 2^20 cells. Server thread only. */
    bool (*redstone_snapshot)(int32_t dimension, int32_t min_x, int32_t min_y, int32_t min_z,
                              int32_t max_x, int32_t max_y, int32_t max_z,
                              void* ctx, PierBytesSink sink);

    /** Puts a saved box down as it was saved and keeps it that way while it settles.
     *  Placing a block runs its own code, which can change what was written: a redstone wire
     *  comes out dark. Every cell is read back and corrected, then the redstone gets the
     *  state it was saved with, or without a snapshot the one its blocks show. Clients get
     *  each block entity together with its block, so an extended piston is never drawn
     *  retracted.
     *  For hold_ticks the box refuses every change, a player's and a command's too, and
     *  what a player tried is shown to them as it still is. Entities inside stand still. What
     *  gets past that is put back, at the latest when the time is over. A placement that
     *  reaches into one still held ends the older hold first.
     *  Nothing is written unless the whole request can be read. A successful call sinks one
     *  JSON object of counts: written (cells changed), corrected (cells the placing code had
     *  altered), wrong (blocks that still differ), components (redstone given its saved
     *  state), derived (redstone set from its blocks), unmatched (saved redstone with no
     *  counterpart), ticks, block_entities and without_entity. Beside them stand altered, the
     *  corrected cells by block name; restless, the derived redstone by block name that will
     *  change at once, as it was running when saved or gets power from outside; and memory,
     *  which is "saved", "none" or "unreadable" for the snapshot.
     *  False with the reason in the log for a dimension that is not ready, a chunk that is
     *  not loaded, an unknown block, a box of more than 2^20 cells or past the height limits,
     *  or a call from inside a redstone update. Server thread only. */
    bool (*edit_place)(PierModHandle mod, PierPlacement const* what, void* ctx, PierStrSink sink);

    /** Stops everything inside a box until region_release, or until the mod unloads or the
     *  world closes: neighbor updates, scheduled and random ticks, block entities, redstone,
     *  entities, liquids, pistons and explosions from outside, hoppers beside it. Pending
     *  ticks keep their distance and run out after the release.
     *  Players can still build and break inside, and commands, scripts and mods can write; no
     *  update follows from it. A lever can be turned and takes effect at the release. Players
     *  and what they ride move freely. Corners are inclusive, up to 1024 blocks a side.
     *  Returns the hold, or 0 for a dimension that is not ready, corners the wrong way round,
     *  a longer side, or hooks this version does not allow. Server thread only. */
    uint64_t (*region_hold)(PierModHandle mod, int32_t dimension, int32_t min_x, int32_t min_y, int32_t min_z,
                            int32_t max_x, int32_t max_y, int32_t max_z);
    /** Ends a hold with one of the next two ticks, the one on the beat redstone was stopped
     *  on. False for one that is not the calling mod's or is ending already. Thread-safe. */
    bool (*region_release)(PierModHandle mod, uint64_t hold);

    /** Opens an empty game screen named "pier_screen" over the current one, for the surfaces
     *  a mod creates on that name. The game frees the mouse, stops the player's input and
     *  draws the world behind, as it does for screens of its own; a surface over hud_screen
     *  with the mouse released by hand has the game take it back every frame.
     *  While it is the top screen, client_get_screen_name reads "pier_screen". Escape closes
     *  it unless the mod cancels the key, and so does leaving the world.
     *  False if another mod has it open or the client has no screen yet. Client thread. */
    bool (*client_screen_open)(PierModHandle mod);
    /** Closes it. False if the calling mod does not have it open. Client thread. */
    bool (*client_screen_close)(PierModHandle mod);

    /** Lines in the world, drawn by the game along with everything else in it. An image over the
     *  screen is a frame or more behind the camera and in front of every block; these lines stay
     *  where they are however fast the view turns, and blocks hide them.
     *  Each call replaces the set `set` of the calling mod, a number the mod picks, and a count
     *  of 0 removes it. The lines are copied and stay until then or until the mod unloads. They
     *  show while the local player is in `dimension`, below every menu and the HUD.
     *  At most 16384 lines in a set. False for more, for a coordinate or width out of range, and
     *  where the game does not have the step they are drawn in. Client thread only. */
    bool (*client_world_lines)(PierModHandle mod, uint32_t set, int32_t dimension,
                               PierWorldLine const* lines, uint32_t count);
} PierApi;

/**
 * Filled in by the mod inside pier_main_v3. instance is the mod's own opaque
 * pointer; the three callbacks may be NULL, which counts as always succeeding.
 * This struct follows the same append rules as PierApi: with struct_size, new
 * lifecycle callbacks can be added at the tail without a version bump, and the
 * host calls one only if it can reach it.
 *
 * out_vtable points at no fewer than 512 zeroed bytes, so a mod writes the whole
 * struct it compiled even when the host's is shorter. The host reads only the
 * prefix it knows and accepts any struct_size that covers on_unload.
 */
typedef struct PierModVTable
{
    /** sizeof(PierModVTable), filled in by the mod from the definition it compiled. */
    uint32_t struct_size;
    /** Equals the PIER_ABI_VERSION the mod was compiled against. */
    uint32_t abi_version;
    /** Bitwise OR of PIER_FLAG_*. Bit 0 means built for a client target. */
    uint32_t mod_flags;
    /** PIER_ABI_TABLE_LAYOUT the mod was compiled against. The host refuses a mod whose
     *  value is not the fingerprint of the host's own table where the mod's ends. A mod
     *  built before slots were added has PIER_ABI_LAYOUT here, which is one. */
    uint32_t layout;
    void* instance;
    bool (*on_enable)(void* instance);
    bool (*on_disable)(void* instance);
    bool (*on_unload)(void* instance);
} PierModVTable;

/**
 * The single symbol every mod must export:
 *
 *   bool pier_main_v3(const PierApi* api, PierModHandle self,
 *                     PierModVTable* out_vtable);
 *
 * Called once on the server thread while the mod is being loaded.
 * Return false to abort loading.
 *
 * Neither this nor any callback a mod hands the host may unwind back into it:
 * an exception, a panic or any other unwinding has to be stopped at the mod's own
 * boundary. A callback that holds the thread past the host's watchdog limit is
 * named in the log, and past the hang limit the host ends the process.
 */
typedef bool (*PierMainFn)(const PierApi* api, PierModHandle self, PierModVTable* out_vtable);


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* PIER_SDK_ABI_H */
