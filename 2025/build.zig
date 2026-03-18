const std = @import("std");

fn strip_extension(path: []const u8) []const u8 {
    const index = std.mem.lastIndexOfScalar(u8, path, '.') orelse return path;
    if (index == 0) {
        return path;
    }

    return path[0..index];
}

pub fn build(b: *std.Build) !void {
    const cwd = std.fs.cwd();
    const dir = try cwd.openDir("src/", .{ .iterate = true });

    var walker = try dir.walk(b.allocator);
    defer walker.deinit();

    const run_step = b.step("run", "Run the application");

    while (try walker.next()) |entry| {
        const ext = std.fs.path.extension(entry.basename);
        if (std.mem.eql(u8, ".zig", ext)) {
            const file = b.path(b.pathJoin(&.{ "src", entry.path }));
            const name = strip_extension(entry.basename);
            const exe = b.addExecutable(.{
                .name = name,
                .root_module = b.createModule(.{
                    .root_source_file = file,
                    .target = b.graph.host,
                }),
            });

            b.installArtifact(exe);

            const run_exe = b.addRunArtifact(exe);
            run_step.dependOn(&run_exe.step);
        }
    }
}
