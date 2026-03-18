const std = @import("std");

pub fn main() !void {
    var gpa = std.heap.DebugAllocator(.{}){};
    defer _ = gpa.deinit();

    const alloc = gpa.allocator();

    const filename = "input/day01.txt";
    const delimiter = '\n';

    var file = try std.fs.cwd().openFile(filename, .{ .mode = .read_only });
    defer file.close();

    var buffer: [2]u8 = undefined;
    var file_reader = file.reader(&buffer);
    const reader = &file_reader.interface;

    var line = std.Io.Writer.Allocating.init(alloc);
    defer line.deinit();

    var pwd: u16 = 50;
    var point_zero: u64 = 0;
    while (true) {
        const bytes_streamed = reader.streamDelimiter(&line.writer, delimiter) catch |err| {
            if (err == error.EndOfStream) {
                break;
            } else {
                return err;
            }
        };

        _ = reader.toss(1);
        const lock = line.written();

        var number: u16 = 0;
        for (1..bytes_streamed) |i| {
            number *= 10;
            number += lock[i] - '0';
        }

        while (number > 100) {
            number -= 100;
            point_zero += 1;
        }

        if (lock[0] == 'R') {
            if (number + pwd > 100) {
                point_zero += 1;
            }
            pwd = (pwd + number) % 100;
        } else if (pwd < number) {
            if (pwd != 0) {
                point_zero += 1;
            }
            pwd = 100 - (number - pwd);
        } else {
            pwd -= number;
        }

        if (pwd == 0) {
            point_zero += 1;
        }

        line.clearRetainingCapacity();
    }

    std.debug.print("day 01 *: {d}\n", .{point_zero});
}
