//! Custom dimensions: the facade of the optional `pier-dimensions` capability package.
//!
//! When it is not built into the host the whole family of slots is NULL,
//! [`is_available`] returns false and every other call returns an `Err` saying the host
//! does not provide it. That is rule 3 of contract §1 at runtime: the optional package is
//! absent, the layout is unchanged, and the slots are empty.
//!
//! Registration is idempotent: [`add_dimension`] and [`add_dimension_generated`] return the
//! same persisted id for the same name on the next startup, so a mod registers at startup
//! rather than probing with [`dimension_id`] first, which misses on the first startup.
//! Terrain files and generation rules belong to the plugin.

use crate::rt::error::{Error, Result};
use crate::rt::ffi::{collect_strs, s};
use crate::sys;

mod generation;
mod registration;
mod structures;
pub use crate::terrain_palette;
pub use generation::ChunkColumn;
pub use registration::{GeneratedDimension, GenerationMode, NativeEnvironment};
pub use structures::StructureBuilder;

/// The vanilla generator of a `terrain:{kind:"native"}` spec.
///
/// The values are the engine's `GeneratorType`, which starts at 1 and not 0: numbering from
/// 0 would make superflat generate a nether. The spec itself names the generator with the
/// lower-case string of [`GeneratorType::spec_name`]; the numbers survive because
/// `md_list_dimensions` and old saves both carry them.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum GeneratorType {
    /// The standard overworld generator.
    Overworld = 1,
    /// A flat-world generator.
    Flat = 2,
    /// The nether generator.
    Nether = 3,
    /// The End generator.
    TheEnd = 4,
    /// A void generator with no terrain by default.
    Void = 5,
}

impl GeneratorType {
    /// Converts a host generator value to a known generator type.
    ///
    /// Returns `None` when the value is not recognized.
    pub fn from_i32(v: i32) -> Option<GeneratorType> {
        Some(match v {
            1 => GeneratorType::Overworld,
            2 => GeneratorType::Flat,
            3 => GeneratorType::Nether,
            4 => GeneratorType::TheEnd,
            5 => GeneratorType::Void,
            _ => return None,
        })
    }

    /// Returns the numeric generator value used by the host.
    pub fn as_i32(self) -> i32 {
        self as i32
    }

    /// What `terrain.generator` and `sky.client` are spelled as in a spec.
    pub fn spec_name(self) -> &'static str {
        match self {
            GeneratorType::Overworld => "overworld",
            GeneratorType::Flat => "flat",
            GeneratorType::Nether => "nether",
            GeneratorType::TheEnd => "end",
            GeneratorType::Void => "void",
        }
    }

    /// What the engine itself calls this generator.
    ///
    /// Not the same string as [`GeneratorType::spec_name`]: this one appears in generation
    /// parameters and in old saves. Use it when assembling something for the engine, not
    /// `{:?}`.
    pub fn engine_name(self) -> &'static str {
        match self {
            GeneratorType::Overworld => "Overworld",
            GeneratorType::Flat => "Flat",
            GeneratorType::Nether => "Nether",
            GeneratorType::TheEnd => "TheEnd",
            GeneratorType::Void => "Void",
        }
    }
}

/// Per-dimension rules. The values correspond to `PIER_DIMRULE_*`.
///
/// Why not a game rule: a Bedrock game rule applies to the whole server, so turning
/// `doMobSpawning` off for a creative plot world turns it off for the survival world too.
/// These flags are checked at the real call sites, `Spawner::spawnMob`, `Level::explode`
/// and others, so they really are per dimension.
///
/// A dimension that was never registered is entirely unaffected: the hook falls straight
/// through to the vanilla implementation and a caller need not allow vanilla dimensions
/// explicitly.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum DimensionRule {
    /// Allow monsters to spawn in the dimension.
    SpawnMonster = 0,
    /// Allow animals to spawn in the dimension.
    SpawnAnimal = 1,
    /// Allow spawners to create mobs in the dimension.
    SpawnSpawner = 2,
    /// Allow explosions to break blocks.
    ExplodeBlocks = 3,
    /// Allow fire to spread and ignite blocks.
    FireSpread = 4,
    /// Allow mobs to alter blocks and interact with the environment.
    MobGriefing = 5,
    /// Allow projectiles to affect the dimension.
    Projectile = 6,
    /// Allow pistons to push blocks.
    PistonPush = 7,
    /// Allow liquids to flow between cells.
    LiquidFlow = 8,
    /// Allow farmland to decay when affected by entities.
    FarmlandDecay = 9,
    /// Allow actors to ride vehicles.
    Ride = 10,
    /// Blocks only a piston push crossing a cell boundary, leaving the cell interior alone. It
    /// applies together with [`DimensionRule::PistonPush`] and either one forbidding stops
    /// the push.
    PistonCrossCell = 11,
    /// Blocks only actor movement crossing a cell boundary. Players and ridden vehicles are
    /// never restricted.
    EntityCrossCell = 12,
    /// Blocks actor movement on a gap, the ground between the cells.
    ///
    /// [`DimensionRule::EntityCrossCell`] keeps an actor inside its cell and leaves the gap
    /// free, so a mob that spawns on the road walks the road; with this one forbidden the
    /// road stops being a corridor as well and everything that is not a player stays where
    /// it stands on it. Same exemptions: players and ridden vehicles pass, and vertical
    /// movement is untouched.
    ///
    /// No host acts on this rule yet: `abi.h` numbers the rules up to 12 and a host ignores a
    /// rule number it does not know, so setting it changes nothing and reading it gives `None`.
    EntityOnGap = 13,
}

// The retired names keep the variant spelling they had, so an existing caller compiles
// unchanged; that spelling is not the one a const wants, so the lint is silenced for the
// whole block rather than per constant.
#[allow(non_upper_case_globals)]
impl DimensionRule {
    /// The spelling a plot world used, retired since 26.20.3. Same value as
    /// [`DimensionRule::PistonCrossCell`]; the ABI keeps both names permanently, so an
    /// existing caller keeps compiling and resolves to the same rule.
    #[deprecated(since = "26.20.3", note = "renamed to PistonCrossCell")]
    pub const PistonCrossPlot: Self = Self::PistonCrossCell;
    /// Retired since 26.20.3; see [`DimensionRule::PistonCrossPlot`].
    #[deprecated(since = "26.20.3", note = "renamed to EntityCrossCell")]
    pub const EntityCrossPlot: Self = Self::EntityCrossCell;

    /// Returns the numeric rule value used by the host.
    pub fn as_i32(self) -> i32 {
        self as i32
    }
}

/// One custom dimension that has been registered.
#[derive(Debug, Clone, PartialEq)]
pub struct ExistingDimension {
    /// Registered dimension name.
    pub name: String,
    /// Numeric dimension identifier assigned by the host.
    pub dim: i32,
    /// The raw generation parameters, interpreted by the caller.
    pub snbt: String,
}

/// Whether this host was built with the custom dimension capability.
pub fn is_available() -> bool {
    {
        let f = crate::slot!(md_is_available);
        unsafe { f() }
    }
}

/// Looks up a dimension id by name.
///
/// It gives an id only for a name really registered and returns `None` otherwise, rather
/// than the undefined dimension whose value changes at runtime while looking like a valid
/// id.
///
/// It is rarely needed; see the note on registering unconditionally in the module
/// documentation.
pub fn dimension_id(name: &str) -> Option<i32> {
    let f = crate::slot!(md_get_dimension_id);
    match unsafe { f(s(name)) } {
        id if id >= 0 => Some(id),
        _ => None,
    }
}

/// Every registered custom dimension.
///
/// A world manager adopting an existing save has to ask this first: the dimensions a
/// previous plugin created are alive in the save and players can teleport into them while
/// the manager's table has no row for them. The consequence is not a few missing rows but
/// those dimensions being governed by no rule, and a newly created world possibly being
/// assigned a dimension id that collides with theirs.
pub fn list() -> Vec<ExistingDimension> {
    let f = crate::slot!(md_list_dimensions);
    // The host sinks once per dimension rather than handing over the whole array at once,
    // unlike `lane_list`. Using `call_out_str` would keep only the last entry.
    let raw = collect_strs(|ctx, sink| unsafe { f(ctx, sink) });
    let mut out = Vec::with_capacity(raw.len());
    for text in raw {
        if text.trim().is_empty() {
            continue;
        }
        match serde_json::from_str::<ExistingDimensionJson>(&text) {
            Ok(i) => out.push(ExistingDimension {
                name: i.name,
                dim: i.dim,
                snbt: i.snbt,
            }),
            // A bad entry is skipped rather than voiding the whole batch, since
            // `dimension_selector` depends on this table.
            Err(e) => crate::Logger::get().warn(&format!(
                "one entry of the dimension listing could not be parsed and was skipped: {e} (raw: {})",
                text.chars().take(200).collect::<String>()
            )),
        }
    }
    out
}

#[derive(serde::Deserialize)]
struct ExistingDimensionJson {
    name: String,
    dim: i32,
    #[serde(default)]
    snbt: String,
}

/// Sets one per-dimension rule.
pub fn set_rule(dimension: i32, rule: DimensionRule, allow: bool) -> Result<()> {
    let f = crate::slot!(md_set_dimension_rule);
    unsafe { f(dimension, rule.as_i32(), allow) };
    Ok(())
}

/// Reads one rule. A dimension with no explicit registration for that rule gives
/// `Ok(None)`, meaning it follows vanilla behavior, which is different from being
/// registered with the value false. A host older than this SDK that does not know `rule`
/// also answers `Ok(None)`; the ABI gives no way to tell the two apart.
pub fn rule(dimension: i32, rule: DimensionRule) -> Result<Option<bool>> {
    let f = crate::slot!(md_get_dimension_rule);
    let mut out = false;
    if unsafe { f(dimension, rule.as_i32(), &mut out) } {
        Ok(Some(out))
    } else {
        Ok(None)
    }
}

/// Clears every rule of a dimension, for when the world was deleted.
pub fn clear_rules(dimension: i32) -> Result<()> {
    let f = crate::slot!(md_clear_dimension_rules);
    unsafe { f(dimension) };
    Ok(())
}

/// The merge marks of one plot.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct PlotMerge {
    /// X coordinate of the plot cell.
    pub x: i32,
    /// Z coordinate of the plot cell.
    pub z: i32,
    /// A bit set where 1 is north, 2 east, 4 south and 8 west.
    pub mask: u32,
}

impl PlotMerge {
    /// Bit that marks the adjacent cell to the north.
    pub const NORTH: u32 = 1;
    /// Bit that marks the adjacent cell to the east.
    pub const EAST: u32 = 2;
    /// Bit that marks the adjacent cell to the south.
    pub const SOUTH: u32 = 4;
    /// Bit that marks the adjacent cell to the west.
    pub const WEST: u32 = 8;

    /// Returns whether no neighboring plot directions are enabled.
    pub fn is_empty(&self) -> bool {
        self.mask == 0
    }

    /// Assembles a mask from the four directions in the order north, east, south, west.
    ///
    /// The order is the bit order, with `NORTH` as bit 0. Writing `1 | 4` by hand makes a
    /// reader look the table up in reverse, and getting it backwards shows up as plots merging
    /// in the wrong direction.
    pub fn from_dirs(x: i32, z: i32, dirs: [bool; 4]) -> PlotMerge {
        let mut mask = 0u32;
        for (i, on) in dirs.iter().enumerate() {
            if *on {
                mask |= 1u32 << i;
            }
        }
        PlotMerge { x, z, mask }
    }
}

/// Replaces the merge marks of a dimension as a whole.
///
/// As a whole and not incrementally: an increment requires both sides to agree at all
/// times on the same current state, while unlinking clears the neighbor before storing
/// itself, and a failure in between makes the two views diverge with no way back. A whole
/// push pulls both sides back into agreement every time.
///
/// Set cell geometry before publishing merges.
pub fn set_plot_merges(dimension: i32, merges: &[PlotMerge]) -> Result<()> {
    let f = crate::slot!(md_set_plot_merges);
    // The ABI takes count triples of (x, z, mask), meaning count*3 i32 values.
    let mut flat: Vec<i32> = Vec::with_capacity(merges.len() * 3);
    for m in merges {
        flat.push(m.x);
        flat.push(m.z);
        flat.push(m.mask as i32);
    }
    unsafe { f(dimension, flat.as_ptr(), merges.len() as i32) };
    Ok(())
}

/// Adds a custom dimension with a native terrain; see `md_add_dimension` in `abi.h`.
///
/// The host interprets the SNBT recipe. For a plugin callback instead of a native-only
/// generator, use [`add_dimension_generated`].
pub fn add_dimension(name: &str, spec_snbt: &str) -> Result<i32> {
    let f = crate::slot!(md_add_dimension);
    let r = unsafe { f(s(name), s(spec_snbt)) };
    if r < 0 {
        return Err(Error(format!(
            "the host refused the dimension '{name}'; the reason is in the host log"
        )));
    }
    Ok(r)
}

/// Suspends or resumes a custom dimension; see `md_set_dimension_suspended` in `abi.h`.
///
/// A suspended dimension is not ticked: nothing in it moves, grows, spawns or computes a
/// circuit, and the chunks nobody holds are unloaded. Its data and id stay. A player inside
/// stands in a frozen world, so the caller keeps players out and resumes first. The
/// suspension belongs to this mod and is lifted when it unloads.
pub fn set_suspended(dimension: i32, suspended: bool) -> Result<()> {
    let f = crate::slot!(md_set_dimension_suspended);
    if unsafe { f(crate::rt::runtime::rt().handle(), dimension, suspended) } {
        Ok(())
    } else {
        Err(Error(format!(
            "dimension {dimension} could not be {}: it is not a custom dimension of this host, \
             another mod holds its suspension, or the host could not install the tick hooks",
            if suspended { "suspended" } else { "resumed" }
        )))
    }
}

/// Whether a custom dimension is suspended; `None` when it is not a custom dimension of this
/// host.
pub fn is_suspended(dimension: i32) -> Result<Option<bool>> {
    let f = crate::slot!(md_dimension_suspended);
    Ok(match unsafe { f(dimension) } {
        1 => Some(true),
        0 => Some(false),
        _ => None,
    })
}

/// Retires a custom dimension; see `md_retire_dimension` in `abi.h`.
///
/// The host drops the name from `dimension_config.json`, from its own tables and from the
/// dimension factory, so it is not registered again on the next boot. Nothing in the
/// running engine is undone: the dimension built for this session stays and a player
/// inside it is not moved.
///
/// The chunks stay in the save and the id is not handed out again: the same name registered
/// afterwards is a new dimension with a new id.
///
/// `Ok(Retired::NotFound)` is a name the host does not have, also the answer to a second
/// call. An `Err` changed nothing on the host, so a caller keeps what it holds about the
/// dimension on everything but `Ok(Retired::Done)`.
pub fn retire_dimension(name: &str) -> Result<Retired> {
    let f = crate::slot!(md_retire_dimension);
    match unsafe { f(s(name)) } {
        sys::PIER_RETIRE_OK => Ok(Retired::Done),
        sys::PIER_RETIRE_NOT_FOUND => Ok(Retired::NotFound),
        sys::PIER_RETIRE_UNVERIFIED => Err(Error(format!(
            "the host could not confirm the id of '{name}' and retired nothing"
        ))),
        sys::PIER_RETIRE_SAVE_FAILED => Err(Error(format!(
            "the host could not write its dimension config and retired nothing of '{name}'"
        ))),
        sys::PIER_RETIRE_UNAVAILABLE => Err(Error(
            "this host has no custom dimension capability".to_string(),
        )),
        other => Err(Error(format!(
            "the host answered {other} to retiring '{name}', which this binding does not know"
        ))),
    }
}

/// What [`retire_dimension`] did when the host could answer.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Retired {
    /// The name was dropped from the host's config, tables and factory.
    Done,
    /// The host had no dimension of that name.
    NotFound,
}

/// A dimension whose terrain the mod fills itself.
///
/// An implementation is handed to the chunk worker threads, so it is `Send + Sync`, and it
/// must not change once registered. That is the contract of `PierGenerateChunkFn` in
/// `abi.h`: the host calls it concurrently, the same coordinates must always give the same
/// answer, and the callback must not call any other slot of the host.
///
/// A generator that reads only what it mounted satisfies all three; one that consults the
/// current state of the world satisfies none.
pub trait ChunkSource: Send + Sync + 'static {
    /// Writes a deterministic chunk. Return false to discard the entire output.
    fn fill(&self, chunk: &mut ChunkBuffer<'_>) -> bool;
}

/// Original data available during a native overlay. Block states and entities return SNBT.
#[derive(Clone, Copy, Debug)]
#[repr(i32)]
pub enum OriginalCell {
    /// Original primary block, including all states.
    Block,
    /// Original secondary block, including liquid states.
    Extra,
    /// Namespaced biome identifier.
    Biome,
    /// Serialized block entity, if present.
    BlockEntity,
}

/// Generation-worker buffers. All coordinates in a column use world Y and local X/Z.
/// Borrowed only for the duration of one callback; no live level calls are permitted.
pub struct ChunkBuffer<'a> {
    /// Dimension id assigned by the engine.
    pub dimension: i32,
    /// Chunk position (in chunks, not blocks).
    pub position: (i32, i32),
    /// World Y at the bottom of the chunk, inclusive.
    pub min_y: i32,
    /// Number of blocks in a column.
    pub height: usize,
    /// Primary block palette indices, in X/Z/Y order. Zero is air.
    pub blocks: &'a mut [u16],
    /// Secondary block palette indices (e.g. water inside a stair), same layout.
    pub extra: &'a mut [u16],
    /// Biome palette index per column, indexed by x * 16 + z.
    pub biomes: &'a mut [u16],
    /// Per-cell biome overrides in X/Z/Y order. u16::MAX inherits the column.
    pub biomes_3d: &'a mut [u16],
    /// False for an empty chunk, true after native decoration. In overlay mode u16::MAX
    /// represents an unlisted original value. Leave it untouched to preserve that cell.
    pub native_overlay: bool,
    request: &'a sys::PierChunkRequest,
}
impl ChunkBuffer<'_> {
    /// Copies the original value even if it is not in the registration palettes.
    /// Returns None outside the current chunk, in a blank generator, or when absent.
    pub fn original(&self, x: u8, y: i32, z: u8, kind: OriginalCell) -> Option<String> {
        let read = self.request.read_original?;
        crate::rt::ffi::try_collect_strs(|ctx, sink| unsafe {
            read(self.request.context, kind as i32, x, y, z, ctx, sink)
        })?
        .pop()
    }

    /// Stages block entity data (for example a chest with Items or LootTable).
    /// Write the matching block first. The host checks the final block type before
    /// committing any edits. X/Z are local, Y is absolute. Later calls replace earlier data.
    pub fn put_block_entity(&mut self, x: u8, y: i32, z: u8, snbt: &str) -> bool {
        self.request
            .put_block_entity
            .is_some_and(|put| unsafe { put(self.request.context, x, y, z, s(snbt)) })
    }

    /// Returns the index for a block, secondary block or biome override, or None outside the chunk.
    pub fn index(&self, x: u8, world_y: i32, z: u8) -> Option<usize> {
        let y = usize::try_from(world_y.checked_sub(self.min_y)?).ok()?;
        (x < 16 && z < 16 && y < self.height)
            .then(|| (usize::from(x) * 16 + usize::from(z)) * self.height + y)
    }
}

/// What is handed to the host at registration, with its two palettes.
pub struct Terrain {
    /// Deterministic, thread-safe chunk generator retained by the host after registration.
    pub source: Box<dyn ChunkSource>,
    /// Entry 0 must be `minecraft:air`: the host reads it as "nothing was written here".
    pub materials: Vec<String>,
    /// Biome palette; callback indices refer to this vector.
    pub biomes: Vec<String>,
}

unsafe extern "C" fn generate_trampoline(
    user: *mut core::ffi::c_void,
    request: *const sys::PierChunkRequest,
) -> i32 {
    // A panic must not cross the FFI boundary into the engine's chunk pipeline, where
    // unwinding is undefined behavior. Returning zero discards the output.
    let done = std::panic::catch_unwind(|| {
        let (source, req) = unsafe { (&*(user as *const Terrain), &*request) };
        let n = 256usize * req.height.max(0) as usize;
        if n == 0 || req.out_materials.is_null() || req.out_biomes.is_null() {
            return false;
        }
        if req.out_extra.is_null() || req.out_biomes_3d.is_null() {
            return false;
        }
        source.source.fill(&mut ChunkBuffer {
            dimension: req.dim_id,
            native_overlay: req.native_overlay,
            request: req,
            position: (req.chunk_x, req.chunk_z),
            min_y: req.min_y,
            height: req.height as usize,
            blocks: unsafe { std::slice::from_raw_parts_mut(req.out_materials, n) },
            extra: unsafe { std::slice::from_raw_parts_mut(req.out_extra, n) },
            biomes: unsafe { std::slice::from_raw_parts_mut(req.out_biomes, 256) },
            biomes_3d: unsafe { std::slice::from_raw_parts_mut(req.out_biomes_3d, n) },
        })
    });
    i32::from(done.unwrap_or(false))
}

/// One chunk-contained Bedrock template in a native structure. Offsets are in
/// blocks from the start chunk's northwest corner and the structure's base Y.
/// `template` is the root compound of a `.mcstructure`, not a path or a Java template.
#[derive(Debug)]
pub struct StructureTile {
    /// Relative X, Y and Z of the template's minimum corner.
    pub offset: (i32, i32, i32),
    /// Bedrock template data, including both block layers and optional block entities.
    pub template: crate::NbtValue,
}

/// A native Bedrock structure feature in a plugin-generated dimension.
/// One start lies at chunk `(i * spacing, j * spacing)` for every integer `i`, `j`.
#[derive(Debug)]
pub struct NativeStructure {
    /// Namespaced structure ID, also used by `/locate structure`.
    pub id: String,
    /// Distance between starts, in chunks (1–1024).
    pub spacing: i32,
    /// Absolute Y of the structure origin.
    pub y: i32,
    /// Templates to place; each must fit horizontally within a single chunk.
    /// Tile chunk offsets must be within 32 chunks of the start on each axis.
    pub tiles: Vec<StructureTile>,
}

impl NativeStructure {
    fn into_tag(self) -> crate::NbtValue {
        use crate::NbtValue as N;
        N::obj([
            ("id", self.id.into()),
            ("spacing", self.spacing.into()),
            ("y", self.y.into()),
            (
                "tiles",
                N::list(self.tiles.into_iter().map(|tile| {
                    let (x, y, z) = tile.offset;
                    N::obj([
                        ("x", x.into()),
                        ("y", y.into()),
                        ("z", z.into()),
                        ("template", tile.template),
                    ])
                })),
            ),
        ])
    }
}

/// Registers supplied terrain and its native structure features together, before chunk generation.
/// Bedrock owns the blueprints, and places each tile during structure post-processing. No
/// behavior pack is needed for templates. Registration rejects invalid templates and old hosts
/// that do not understand explicit `terrain.kind = "supplied"`. Assets are not saved in the dimension recipe.
pub fn add_dimension_with_structures(
    name: &str,
    spec_snbt: &str,
    terrain: Terrain,
    structures: Vec<NativeStructure>,
) -> Result<i32> {
    register_structures(name, spec_snbt, terrain, structures, None)
}

/// Registers structures whose `Chest` block entities reference native loot tables.
/// For a chest with `LootTable` and no explicit `LootTableSeed`, Bedrock receives a seed
/// derived from `base_seed`, the dimension name, table path and final block position.
/// Pass `World::get().seed()?` to reproduce rewards across saves with the same world seed.
/// The table must be loaded before registration. A seeded chest cannot contain preset items.
pub fn add_dimension_with_seeded_chests(
    name: &str,
    spec_snbt: &str,
    terrain: Terrain,
    structures: Vec<NativeStructure>,
    base_seed: i64,
) -> Result<i32> {
    register_structures(name, spec_snbt, terrain, structures, Some(base_seed))
}

fn register_structures(
    name: &str,
    spec_snbt: &str,
    terrain: Terrain,
    structures: Vec<NativeStructure>,
    seed: Option<i64>,
) -> Result<i32> {
    let spec = structure_spec(spec_snbt, structures, seed)?;
    add_dimension_generated(name, &spec.to_snbt(), terrain)
}

fn structure_spec(
    spec_snbt: &str,
    structures: Vec<NativeStructure>,
    seed: Option<i64>,
) -> Result<crate::NbtValue> {
    let spec = crate::NbtValue::parse(spec_snbt)
        .map_err(|e| Error(format!("invalid dimension spec: {e}")))?;
    attach_structures(spec, structures, seed)
}

fn attach_structures(
    mut spec: crate::NbtValue,
    structures: Vec<NativeStructure>,
    seed: Option<i64>,
) -> Result<crate::NbtValue> {
    use crate::NbtValue as N;
    if structures.is_empty() {
        return Err(Error("expected at least one native structure".into()));
    }
    if !spec.is_compound() || spec.get("terrain").is_some() {
        return Err(Error("native structure registration needs a supplied dimension spec without a terrain section".into()));
    }
    let mut definition = N::obj([
        ("kind", "supplied".into()),
        (
            "structures",
            N::list(structures.into_iter().map(NativeStructure::into_tag)),
        ),
    ]);
    if let Some(seed) = seed {
        definition.insert("chest_loot_seed", N::Long(seed));
    }
    spec.insert("terrain", definition);
    Ok(spec)
}

/// Registers a dimension whose terrain this mod fills; see `md_add_dimension_generated` in
/// `abi.h`.
///
/// Omit `terrain` for generation from scratch. To edit an engine-generated Nether,
/// use `terrain:{kind:"native",generator:"nether",post_process:1b,structures:0b}`.
/// The callback edits only its own chunk, after native decoration. Unlisted cells are
/// preserved. In overlay mode use `biomes_3d`; the column buffer is not applied.
///
/// Ownership transfers on success. Replacement, retirement and unload drop the source after the last callback.
pub fn add_dimension_generated(name: &str, spec_snbt: &str, terrain: Terrain) -> Result<i32> {
    let f = crate::slot!(md_add_dimension_generated);
    if terrain.materials.first().map(String::as_str) != Some("minecraft:air") {
        return Err(Error(
            "material palette entry 0 must be minecraft:air; the host writes it where nothing was filled".into(),
        ));
    }
    if terrain
        .materials
        .iter()
        .chain(&terrain.biomes)
        .any(|s| s.trim().is_empty() || s.contains(['\r', '\n']))
    {
        return Err(Error("each palette entry must be one nonempty line".into()));
    }
    let mats = terrain.materials.join("\n");
    let bios = terrain.biomes.join("\n");
    unsafe extern "C" fn release(user: *mut core::ffi::c_void) {
        let _ = std::panic::catch_unwind(|| unsafe { drop(Box::from_raw(user.cast::<Terrain>())) });
    }
    let user = Box::into_raw(Box::new(terrain)).cast();
    let r = unsafe {
        f(
            crate::rt::runtime::rt().handle(),
            s(name),
            s(spec_snbt),
            s(&mats),
            s(&bios),
            generate_trampoline,
            user,
            Some(release),
        )
    };
    if r < 0 {
        unsafe { release(user) };
        return Err(Error(format!(
            "the host refused the generated dimension '{name}'; the reason is in the host log"
        )));
    }
    Ok(r)
}

/// Gives a dimension the cell geometry its confinement rules use; see
/// `md_set_dimension_cells`.
///
/// `cell` is the edge of a cell and `gap` the space between cells, both in blocks. A `cell`
/// of 0 removes the geometry, after which the two `PIER_DIMRULE_*_CROSS_CELL` rules have
/// nothing to answer from.
pub fn set_dimension_cells(dim_id: i32, cell: i32, gap: i32) -> Result<()> {
    let f = crate::slot!(md_set_dimension_cells);
    if unsafe { f(dim_id, cell, gap) } {
        Ok(())
    } else {
        Err(Error(format!(
            "dimension {dim_id} is not one this host registered, so it has no cell geometry"
        )))
    }
}

impl core::fmt::Debug for Terrain {
    fn fmt(&self, f: &mut core::fmt::Formatter<'_>) -> core::fmt::Result {
        f.debug_struct("Terrain")
            .field("materials", &self.materials)
            .field("biomes", &self.biomes)
            .finish_non_exhaustive()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn seeded_structure_specs_round_trip_full_width_seeds_and_keep_opt_in_explicit() {
        use crate::NbtValue as N;
        let structures = || {
            vec![NativeStructure {
                id: "test:ruin".into(),
                spacing: 2,
                y: 32,
                tiles: Vec::new(),
            }]
        };
        for seed in [0, -1, i64::MIN, 1_i64 << 45] {
            let spec = structure_spec("{}", structures(), Some(seed)).unwrap();
            let decoded = N::parse(&spec.to_snbt()).unwrap();
            assert_eq!(
                decoded.path("terrain.chest_loot_seed"),
                Some(&N::Long(seed))
            );
        }
        let plain = structure_spec("{}", structures(), None).unwrap();
        assert!(plain.path("terrain.chest_loot_seed").is_none());
        assert!(structure_spec("{terrain:{}}", structures(), Some(1)).is_err());
    }

    #[test]
    fn a_plot_merge_mask_is_north_east_south_west_from_the_low_bit() {
        let m = PlotMerge::from_dirs(1, 2, [true, false, true, false]);
        assert_eq!((m.x, m.z, m.mask), (1, 2, 0b0101));
        assert!(!m.is_empty());
        assert!(PlotMerge::from_dirs(0, 0, [false; 4]).is_empty());
    }

    #[test]
    fn the_spec_name_and_the_engine_name_of_a_generator_differ_where_they_must() {
        assert_eq!(GeneratorType::TheEnd.spec_name(), "end");
        assert_eq!(GeneratorType::TheEnd.engine_name(), "TheEnd");
        assert_eq!(GeneratorType::from_i32(0).map(GeneratorType::as_i32), None);
        assert_eq!(
            GeneratorType::from_i32(5).map(GeneratorType::spec_name),
            Some("void")
        );
    }
}
