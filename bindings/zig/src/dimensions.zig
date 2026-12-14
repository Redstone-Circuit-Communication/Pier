//! Custom dimensions with native or mod-supplied generation, per-dimension rules and plot cells.

const std = @import("std");
const core = @import("core.zig");
const types = @import("types.zig");
const internal = @import("internal.zig");

const c = core.c;
const Allocator = std.mem.Allocator;

/// The vanilla generator of a `terrain:{kind:"native"}` spec.
pub const GeneratorType = enum(i32) {
    overworld = 1,
    flat = 2,
    nether = 3,
    the_end = 4,
    void = 5,

    pub fn fromInt(v: i32) ?GeneratorType {
        return std.meta.intToEnum(GeneratorType, v) catch null;
    }

    /// What `terrain.generator` and `sky.client` are spelled as in a spec.
    pub fn specName(self: GeneratorType) []const u8 {
        return switch (self) {
            .overworld => "overworld",
            .flat => "flat",
            .nether => "nether",
            .the_end => "end",
            .void => "void",
        };
    }

    /// What the engine itself calls this generator. Not the same string as `specName`.
    pub fn engineName(self: GeneratorType) []const u8 {
        return switch (self) {
            .overworld => "Overworld",
            .flat => "Flat",
            .nether => "Nether",
            .the_end => "TheEnd",
            .void => "Void",
        };
    }
};

/// Per-dimension rules. The values correspond to `PIER_DIMRULE_*`.
pub const Rule = enum(i32) {
    spawn_monster = c.PIER_DIMRULE_SPAWN_MONSTER,
    spawn_animal = c.PIER_DIMRULE_SPAWN_ANIMAL,
    spawn_spawner = c.PIER_DIMRULE_SPAWN_SPAWNER,
    explode_blocks = c.PIER_DIMRULE_EXPLODE_BLOCKS,
    fire_spread = c.PIER_DIMRULE_FIRE_SPREAD,
    mob_griefing = c.PIER_DIMRULE_MOB_GRIEFING,
    projectile = c.PIER_DIMRULE_PROJECTILE,
    piston_push = c.PIER_DIMRULE_PISTON_PUSH,
    liquid_flow = c.PIER_DIMRULE_LIQUID_FLOW,
    farmland_decay = c.PIER_DIMRULE_FARMLAND_DECAY,
    ride = c.PIER_DIMRULE_RIDE,
    piston_cross_cell = c.PIER_DIMRULE_PISTON_CROSS_CELL,
    entity_cross_cell = c.PIER_DIMRULE_ENTITY_CROSS_CELL,
};

/// Whether this host was built with the custom dimension capability. A host that answers
/// true here can still refuse a registration when the engine's layout does not match.
pub fn isAvailable() bool {
    const f = core.slot("md_is_available") orelse return false;
    return f();
}

/// Looks up a dimension id by name; null for a name nothing registered.
pub fn dimensionId(name: []const u8) core.Error!?i32 {
    const f = core.slot("md_get_dimension_id") orelse return error.NotProvided;
    const id = f(core.str(name));
    if (id < 0) return null;
    return id;
}

/// One custom dimension that has been registered.
pub const ExistingDimension = struct {
    name: []const u8,
    dim: i32 = 0,
    snbt: []const u8 = "",
};

/// Every registered custom dimension.
pub fn list(allocator: Allocator) core.Error!types.Owned(ExistingDimension) {
    const f = core.slot("md_list_dimensions") orelse return error.NotProvided;
    const pieces = try core.sinkAll(allocator, f, .{});
    defer core.freeList(allocator, pieces);
    var arena = std.heap.ArenaAllocator.init(allocator);
    errdefer arena.deinit();
    const a = arena.allocator();
    var out: std.ArrayList(ExistingDimension) = .empty;
    for (pieces) |piece| {
        const parsed = try internal.parseJson(a, piece);
        if (parsed != .object) return error.NoAnswer;
        const entry = try internal.fromJson(ExistingDimension, a, parsed.object);
        if (entry.name.len == 0) return error.NoAnswer;
        try out.append(a, entry);
    }
    return .{ .arena = arena, .items = try out.toOwnedSlice(a) };
}

/// Sets one per-dimension rule.
pub fn setRule(dimension: i32, which: Rule, allow: bool) core.Error!void {
    const f = core.slot("md_set_dimension_rule") orelse return error.NotProvided;
    f(dimension, @intFromEnum(which), allow);
}

/// Reads one rule. A dimension with no explicit entry for that rule gives null, which is
/// not the same as false.
pub fn rule(dimension: i32, which: Rule) core.Error!?bool {
    const f = core.slot("md_get_dimension_rule") orelse return error.NotProvided;
    var allow = false;
    if (!f(dimension, @intFromEnum(which), &allow)) return null;
    return allow;
}

/// Clears every rule of a dimension, for when the world was deleted.
pub fn clearRules(dimension: i32) core.Error!void {
    const f = core.slot("md_clear_dimension_rules") orelse return error.NotProvided;
    f(dimension);
}

/// The merge marks of one plot.
pub const PlotMerge = struct {
    x: i32,
    z: i32,
    /// A bitset: 1 north, 2 east, 4 south, 8 west.
    mask: u32,

    /// Assembles a mask from the four directions in the order north, east, south, west.
    pub fn fromDirs(x: i32, z: i32, dirs: [4]bool) PlotMerge {
        var mask: u32 = 0;
        for (dirs, 0..) |on, i| {
            if (on) mask |= @as(u32, 1) << @intCast(i);
        }
        return .{ .x = x, .z = z, .mask = mask };
    }

    pub fn isEmpty(self: PlotMerge) bool {
        return self.mask == 0;
    }
};

/// Replaces the merge marks of a dimension as a whole. Only plots that carry a marker need to
/// be listed.
pub fn setPlotMerges(allocator: Allocator, dimension: i32, merges: []const PlotMerge) core.Error!void {
    const f = core.slot("md_set_plot_merges") orelse return error.NotProvided;
    const triples = try allocator.alloc(i32, merges.len * 3);
    defer allocator.free(triples);
    for (merges, 0..) |m, i| {
        triples[i * 3] = m.x;
        triples[i * 3 + 1] = m.z;
        triples[i * 3 + 2] = @bitCast(m.mask);
    }
    f(dimension, triples.ptr, @intCast(merges.len));
}

/// Adds a custom dimension with a native terrain from one declarative spec, and returns its id.
/// The reason for a refusal is in the host log.
pub fn addDimension(name: []const u8, spec_snbt: []const u8) core.Error!i32 {
    const f = core.slot("md_add_dimension") orelse return error.NotProvided;
    const id = f(core.str(name), core.str(spec_snbt));
    if (id < 0) return error.Refused;
    return id;
}

/// Retires a custom dimension: it is dropped from the host's tables and from
/// dimension_config.json, so nothing registers it on the next boot. The chunks it wrote stay.
/// Returns whether one by that name was registered.
pub fn retireDimension(name: []const u8) core.Error!bool {
    const f = core.slot("md_retire_dimension") orelse return error.NotProvided;
    return switch (f(core.str(name))) {
        c.PIER_RETIRE_OK => true,
        c.PIER_RETIRE_NOT_FOUND => false,
        c.PIER_RETIRE_UNAVAILABLE => error.NotProvided,
        else => error.Refused,
    };
}

/// What the host asks a generator to fill: one chunk. `materials` has `256 * height` entries,
/// indexed `(x * 16 + z) * height + y` with y counted from `min_y`, and `biomes` has 256, one
/// per column. Both hold indices into the two palettes given at registration, and material 0
/// is air.
pub const ChunkRequest = struct {
    dim_id: i32,
    chunk_x: i32,
    chunk_z: i32,
    min_y: i32,
    height: i32,
    materials: []u16,
    biomes: []u16,
    /// Secondary block layer in X/Z/Y order.
    extra: []u16,
    /// Per-cell biome; 0xffff inherits the column.
    biomes_3d: []u16,
    native_overlay: bool,
    request: *const c.PierChunkRequest,
    /// Copies original block or extra SNBT (0/1), biome name (2), or block entity SNBT (3).
    pub fn original(self: ChunkRequest, allocator: Allocator, kind: i32, x: u8, y: i32, z: u8) core.Error![]u8 {
        const read = self.request.read_original orelse return error.NotProvided;
        return core.sinkOne(allocator, read, .{ self.request.context, kind, x, y, z });
    }
    /// Stage block entity SNBT inside the current callback. Y is absolute.
    pub fn putBlockEntity(self: ChunkRequest, x: u8, y: i32, z: u8, snbt: []const u8) bool {
        const put = self.request.put_block_entity orelse return false;
        return put(self.request.context, x, y, z, core.str(snbt));
    }
};

/// A generator for `addDimensionGenerated`. Returning false means the chunk could not be
/// filled; the host discards the output. It runs on chunk threads, so it must not touch
/// state another thread writes.
pub const GenerateFn = fn (user: ?*anyopaque, request: ChunkRequest) bool;

/// Registers a chunk generator and returns its dimension id. Omit `terrain` for blank chunks,
/// or select native terrain with `post_process:1b` to edit chunks after vanilla decoration.
/// Material index zero must be `minecraft:air`. On success, the host calls `release`, if
/// provided, after the last callback; on failure, the caller retains `user`.
pub fn addDimensionGenerated(allocator: Allocator, name: []const u8, spec_snbt: []const u8, materials: []const []const u8, biomes: []const []const u8, user: ?*anyopaque, comptime generate: GenerateFn, release: ?*const fn (?*anyopaque) callconv(.c) void) core.Error!i32 {
    const f = core.slot("md_add_dimension_generated") orelse return error.NotProvided;
    if (materials.len == 0 or !std.mem.eql(u8, materials[0], "minecraft:air")) return error.Refused;
    const joined_materials = try std.mem.join(allocator, "\n", materials);
    defer allocator.free(joined_materials);
    const joined_biomes = try std.mem.join(allocator, "\n", biomes);
    defer allocator.free(joined_biomes);
    const Trampoline = struct {
        fn call(user_ptr: ?*anyopaque, request: [*c]const c.PierChunkRequest) callconv(.c) i32 {
            const req = request.*;
            if (req.height <= 0 or req.out_materials == null or req.out_biomes == null) return 0;
            const n: usize = 256 * @as(usize, @intCast(req.height));
            const chunk = ChunkRequest{
                .dim_id = req.dim_id,
                .chunk_x = req.chunk_x,
                .chunk_z = req.chunk_z,
                .min_y = req.min_y,
                .height = req.height,
                .materials = req.out_materials[0..n],
                .biomes = req.out_biomes[0..256],
                .extra = req.out_extra[0..n],
                .native_overlay = req.native_overlay,
                .request = request,
                .biomes_3d = req.out_biomes_3d[0..n],
            };
            return if (generate(user_ptr, chunk)) 1 else 0;
        }
    };
    const id = f(core.handle(), core.str(name), core.str(spec_snbt), core.str(joined_materials), core.str(joined_biomes), &Trampoline.call, user, release);
    if (id < 0) return error.Refused;
    return id;
}

/// Gives a generated dimension the cell geometry its confinement rules use. `cell` is the edge
/// of a cell and `gap` the space between cells, both in blocks. A `cell` of 0 removes the
/// geometry. Refused for a dimension this host did not register.
pub fn setDimensionCells(dim_id: i32, cell: i32, gap: i32) core.Error!void {
    const f = core.slot("md_set_dimension_cells") orelse return error.NotProvided;
    try core.expect(f(dim_id, cell, gap));
}
