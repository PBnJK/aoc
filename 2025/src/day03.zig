const std = @import("std");

fn part1(bank: []u8) usize {
    var n1: usize = 0;
    var n2: usize = 0;
    for (1..bank.len) |i| {
        const n = bank[i] - '0';
        if (n > n2) {
            n2 = n;
        } else if (n > n1) {
            n2 = n1;
            n1 = n;
        }
    }

    std.debug.print("{s} {d} {d}\n", .{ bank, n1, n2 });

    return n1 * 10 + n2;
}

fn part2(bank: []u8, bytes_streamed: usize) usize {
    _ = bank;
    _ = bytes_streamed;
    return 0;
}

pub fn main() !void {
    var gpa = std.heap.DebugAllocator(.{}){};
    defer _ = gpa.deinit();

    const alloc = gpa.allocator();

    const filename = "input/day03_test.txt";
    const delimiter = '\n';

    var file = try std.fs.cwd().openFile(filename, .{ .mode = .read_only });
    defer file.close();

    var buffer: [2]u8 = undefined;
    var file_reader = file.reader(&buffer);
    const reader = &file_reader.interface;

    var line = std.Io.Writer.Allocating.init(alloc);
    defer line.deinit();

    var total_part1: usize = 0;
    var total_part2: usize = 0;
    while (true) {
        const bytes_streamed = reader.streamDelimiter(&line.writer, delimiter) catch |err| {
            if (err == error.EndOfStream) {
                break;
            } else {
                return err;
            }
        };

        _ = reader.toss(1);

        const bank = line.written();
        line.clearRetainingCapacity();

        total_part1 += part1(bank);
        total_part2 += part2(bank, bytes_streamed);
    }

    std.debug.print("day 03 * : {d}\n", .{total_part1});
    std.debug.print("day 03 **: {d}\n", .{total_part2});
}
