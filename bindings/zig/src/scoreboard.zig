//! scoreboard.zig: objectives, scores and display slots of the level's scoreboard.

const std = @import("std");
const core = @import("core.zig");
const types = @import("types.zig");
const internal = @import("internal.zig");

const c = core.c;
const Allocator = std.mem.Allocator;

/// The display slot of a scoreboard.
pub const DisplaySlot = enum {
    sidebar,
    list,
    below_name,

    /// The name the host dispatches on.
    pub fn name(self: DisplaySlot) []const u8 {
        return switch (self) {
            .sidebar => "sidebar",
            .list => "list",
            .below_name => "belowname",
        };
    }
};

/// One objective.
pub const Objective = struct {
    name: []const u8,
    display_name: []const u8,
};

fn runNumber(f: anytype, a: []const u8, b: []const u8, n: i64) core.Error!i64 {
    var out = internal.SmallText{};
    if (!f(core.str(a), core.str(b), n, &out, &internal.SmallText.sink)) return error.Refused;
    return std.fmt.parseInt(i64, std.mem.trim(u8, out.text(), " \t\r\n"), 10) catch error.NoAnswer;
}

/// Creates a dummy objective. It is Refused when one of that name already exists.
pub fn addObjective(name: []const u8, display_name: []const u8) core.Error!void {
    const f = core.slot("scoreboard_add_objective") orelse return error.NotProvided;
    if (!f(core.str(name), core.str(display_name))) return error.Refused;
}

pub fn removeObjective(name: []const u8) core.Error!void {
    const f = core.slot("scoreboard_remove_objective") orelse return error.NotProvided;
    if (!f(core.str(name))) return error.Refused;
}

/// Every objective of the scoreboard.
pub fn objectives(allocator: Allocator) core.Error!types.Owned(Objective) {
    const f = core.slot("scoreboard_list_objectives") orelse return error.NotProvided;
    const text = core.sinkOne(allocator, f, .{}) catch |err| switch (err) {
        error.NoAnswer => return error.Refused,
        else => return err,
    };
    defer allocator.free(text);
    var arena = std.heap.ArenaAllocator.init(allocator);
    errdefer arena.deinit();
    const a = arena.allocator();
    var list: std.ArrayList(Objective) = .empty;
    if (std.mem.trim(u8, text, " \t\r\n").len != 0) {
        const v = try internal.parse(a, text);
        const items = switch (v) {
            .list => |l| l,
            else => return error.NoAnswer,
        };
        for (items) |o| {
            const name = o.getString("name") orelse continue;
            try list.append(a, .{ .name = try a.dupe(u8, name), .display_name = try a.dupe(u8, o.getString("display") orelse name) });
        }
    }
    return .{ .arena = arena, .items = try list.toOwnedSlice(a) };
}

/// Reads one score; null for a name that has none on this objective.
pub fn score(objective: []const u8, who: []const u8) core.Error!?i64 {
    const f = core.slot("scoreboard_get_score") orelse return error.NotProvided;
    var out = internal.SmallText{};
    if (!f(core.str(objective), core.str(who), &out, &internal.SmallText.sink)) return error.Refused;
    const text = std.mem.trim(u8, out.text(), " \t\r\n");
    if (text.len == 0) return null;
    return std.fmt.parseInt(i64, text, 10) catch error.NoAnswer;
}

/// Sets a score and returns the value after the write.
pub fn setScore(objective: []const u8, who: []const u8, value: i64) core.Error!i64 {
    return runNumber(core.slot("scoreboard_set_score") orelse return error.NotProvided, objective, who, value);
}

pub fn addScore(objective: []const u8, who: []const u8, delta: i64) core.Error!i64 {
    return runNumber(core.slot("scoreboard_add_score") orelse return error.NotProvided, objective, who, delta);
}

pub fn reduceScore(objective: []const u8, who: []const u8, delta: i64) core.Error!i64 {
    return runNumber(core.slot("scoreboard_reduce_score") orelse return error.NotProvided, objective, who, delta);
}

/// Erases the score of this name on this objective, which is not setting it to 0.
pub fn resetScore(objective: []const u8, who: []const u8) core.Error!void {
    const f = core.slot("scoreboard_reset_score") orelse return error.NotProvided;
    if (!f(core.str(objective), core.str(who))) return error.Refused;
}

pub fn setDisplay(slot: DisplaySlot, objective: []const u8) core.Error!void {
    const f = core.slot("scoreboard_set_display") orelse return error.NotProvided;
    if (!f(core.str(slot.name()), core.str(objective))) return error.Refused;
}

pub fn clearDisplay(slot: DisplaySlot) core.Error!void {
    const f = core.slot("scoreboard_clear_display") orelse return error.NotProvided;
    if (!f(core.str(slot.name()))) return error.Refused;
}
