//! internal.zig: parsing helpers the modules of the binding share. Not part of the public
//! surface: levilamina.zig does not re-export it.

const std = @import("std");
const core = @import("core.zig");
const nbt = @import("nbt.zig");
const types = @import("types.zig");

/// SNBT from the host as a value, allocated with arena. A text the parser refuses is NoAnswer,
/// since the host sent something that is not the shape its slot documents.
pub fn parse(arena: std.mem.Allocator, text: []const u8) core.Error!nbt.Value {
    return nbt.parse(arena, text) catch |parse_err| switch (parse_err) {
        error.OutOfMemory => error.OutOfMemory,
        else => error.NoAnswer,
    };
}

pub fn intOf(v: nbt.Value) ?i32 {
    const wide: i64 = switch (v) {
        .byte => |n| n,
        .short => |n| n,
        .int => |n| n,
        .long => |n| n,
        else => return null,
    };
    return std.math.cast(i32, wide);
}

pub fn floatOf(v: nbt.Value) ?f64 {
    return switch (v) {
        .float => |x| x,
        .double => |x| x,
        .byte => |n| @floatFromInt(n),
        .short => |n| @floatFromInt(n),
        .int => |n| @floatFromInt(n),
        .long => |n| @floatFromInt(n),
        else => null,
    };
}

/// A list of three numbers as a block position.
pub fn posOf(v: nbt.Value) ?types.Pos3 {
    const list = switch (v) {
        .list => |items| items,
        else => return null,
    };
    if (list.len != 3) return null;
    return .{ .x = intOf(list[0]) orelse return null, .y = intOf(list[1]) orelse return null, .z = intOf(list[2]) orelse return null };
}

/// A list of three numbers as a point.
pub fn vecOf(v: nbt.Value) ?types.Vec3 {
    const list = switch (v) {
        .list => |items| items,
        else => return null,
    };
    if (list.len != 3) return null;
    return .{ .x = floatOf(list[0]) orelse return null, .y = floatOf(list[1]) orelse return null, .z = floatOf(list[2]) orelse return null };
}

/// The compound at `path` read as `{min:[x,y,z], max:[x,y,z]}`.
pub fn boundsAt(v: nbt.Value, path: []const u8) ?types.Bounds {
    const at = v.get(path) orelse return null;
    const lo = posOf(at.get("min") orelse return null) orelse return null;
    const hi = posOf(at.get("max") orelse return null) orelse return null;
    return .{ .min = lo, .max = hi };
}

/// The last piece a sink received, kept in a fixed buffer, for the slots that answer with a
/// number or a short word, where an allocator would be more than the answer is worth.
pub const SmallText = struct {
    buf: [128]u8 = undefined,
    len: usize = 0,
    got: bool = false,
    overflow: bool = false,

    pub fn sink(ctx: ?*anyopaque, piece: core.c.PierStr) callconv(.c) void {
        const self: *SmallText = @ptrCast(@alignCast(ctx orelse return));
        const bytes = core.view(piece);
        const n = @min(bytes.len, self.buf.len);
        @memcpy(self.buf[0..n], bytes[0..n]);
        self.len = n;
        self.got = true;
        self.overflow = bytes.len > self.buf.len;
    }

    pub fn text(self: *const SmallText) []const u8 {
        return self.buf[0..self.len];
    }
};

/// Parses one JSON value returned by a host slot. Invalid data is NoAnswer; allocation
/// failure remains OutOfMemory rather than being disguised as malformed input.
pub fn parseJson(arena: std.mem.Allocator, text: []const u8) core.Error!std.json.Value {
    return std.json.parseFromSliceLeaky(std.json.Value, arena, text, .{}) catch |parse_err| switch (parse_err) {
        error.OutOfMemory => error.OutOfMemory,
        else => error.NoAnswer,
    };
}

/// Reads a JSON object into a struct. Missing fields use only defaults declared on that
/// struct; a missing required field, wrong type, out-of-range number, or non-string list item
/// is NoAnswer. Strings and string lists are copied into `arena`.
pub fn fromJson(comptime T: type, arena: std.mem.Allocator, object: std.json.ObjectMap) core.Error!T {
    var out: T = undefined;
    inline for (@typeInfo(T).@"struct".fields) |field| {
        const key = comptime jsonKey(T, field.name);
        if (object.get(key)) |value| {
            switch (@typeInfo(field.type)) {
                .bool => {
                    if (value != .bool) return error.NoAnswer;
                    @field(out, field.name) = value.bool;
                },
                .int => {
                    const n = wholeOf(value) orelse return error.NoAnswer;
                    @field(out, field.name) = std.math.cast(field.type, n) orelse return error.NoAnswer;
                },
                .float => {
                    const n: f64 = switch (value) {
                        .float => |x| x,
                        .integer => |x| @floatFromInt(x),
                        else => return error.NoAnswer,
                    };
                    @field(out, field.name) = @floatCast(n);
                },
                .pointer => |ptr| {
                    if (ptr.child == u8) {
                        if (value != .string) return error.NoAnswer;
                        @field(out, field.name) = try arena.dupe(u8, value.string);
                    } else {
                        const item_ptr = switch (@typeInfo(ptr.child)) {
                            .pointer => |item| item,
                            else => @compileError("JSON pointer fields must be byte strings or slices of byte strings"),
                        };
                        if (item_ptr.child != u8) @compileError("JSON pointer fields must be byte strings or slices of byte strings");
                        if (value != .array) return error.NoAnswer;
                        const items = try arena.alloc(ptr.child, value.array.items.len);
                        for (value.array.items, 0..) |item, i| {
                            if (item != .string) return error.NoAnswer;
                            items[i] = try arena.dupe(u8, item.string);
                        }
                        @field(out, field.name) = items;
                    }
                },
                else => @compileError("unsupported JSON struct field type"),
            }
        } else if (field.defaultValue()) |default| {
            @field(out, field.name) = default;
        } else {
            return error.NoAnswer;
        }
    }
    return out;
}

fn jsonKey(comptime T: type, comptime name: []const u8) []const u8 {
    if (@hasDecl(T, "json_keys") and @hasField(@TypeOf(T.json_keys), name)) return @field(T.json_keys, name);
    return name;
}

fn wholeOf(value: std.json.Value) ?i64 {
    return switch (value) {
        .integer => |n| n,
        .float => |x| if (@floor(x) == x and @abs(x) < 9.0e18) @as(i64, @intFromFloat(x)) else null,
        else => null,
    };
}

test "fromJson rejects wrong types instead of returning defaults" {
    const Record = struct { name: []const u8 = "", count: i32 = 7 };
    var arena = std.heap.ArenaAllocator.init(std.testing.allocator);
    defer arena.deinit();
    const value = try parseJson(arena.allocator(), "{\"name\":12}");
    try std.testing.expectError(error.NoAnswer, fromJson(Record, arena.allocator(), value.object));
}

test "fromJson requires fields without defaults and retains declared defaults" {
    const Record = struct { name: []const u8, count: i32 = 7 };
    var arena = std.heap.ArenaAllocator.init(std.testing.allocator);
    defer arena.deinit();
    const valid = try parseJson(arena.allocator(), "{\"name\":\"pier\"}");
    const record = try fromJson(Record, arena.allocator(), valid.object);
    try std.testing.expectEqualStrings("pier", record.name);
    try std.testing.expectEqual(@as(i32, 7), record.count);
    const missing = try parseJson(arena.allocator(), "{}");
    try std.testing.expectError(error.NoAnswer, fromJson(Record, arena.allocator(), missing.object));
}
