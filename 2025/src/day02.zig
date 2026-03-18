const std = @import("std");

fn process(size: usize, range: []const u8) struct { r1: usize, r2: usize } {
    var offset: usize = 0;
    var r1: usize = 0;
    for (0..size) |i| {
        if (range[i] == '-') {
            offset = i + 1;
            break;
        }

        r1 *= 10;
        r1 += range[i] - '0';
    }

    var r2: usize = 0;
    for (offset..size) |i| {
        r2 *= 10;
        r2 += range[i] - '0';
    }

    return .{ .r1 = r1, .r2 = r2 };
}

fn part1(r1: usize, r2: usize) !usize {
    var buf: [16]u8 = undefined;
    var n: usize = 0;
    for (r1..r2 + 1) |i| {
        const s = try std.fmt.bufPrint(&buf, "{}", .{i});
        if (s.len % 2 == 1) {
            continue;
        }

        const half = s.len / 2;
        const first_half: []const u8 = s[0..half];
        const second_half: []const u8 = s[half..];

        if (std.mem.eql(u8, first_half, second_half)) {
            n += i;
        }
    }

    return n;
}

fn part2(r1: usize, r2: usize) !usize {
    var buf: [16]u8 = undefined;
    var n: usize = 0;
    for (r1..r2 + 1) |i| {
        const s = try std.fmt.bufPrint(&buf, "{}", .{i});
        if (s.len == 1) {
            continue;
        }

        const upper = @divTrunc(s.len, 2);
        var j: usize = 1;
        while (j <= upper) : (j += 1) {
            if (s.len % j != 0) {
                continue;
            }

            const first_half: []const u8 = s[0..j];

            var k: usize = j;
            var failed: bool = false;
            while (k + j <= s.len) : (k += j) {
                const second_half: []const u8 = s[k .. k + j];
                if (!std.mem.eql(u8, first_half, second_half)) {
                    failed = true;
                    break;
                }
            }

            if (k == s.len and !failed) {
                n += i;
                break;
            }
        }
    }

    return n;
}

pub fn main() !void {
    var gpa = std.heap.DebugAllocator(.{}){};
    defer _ = gpa.deinit();

    const alloc = gpa.allocator();

    const filename = "input/day02.txt";
    const delimiter = ',';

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
        var bytes_streamed = reader.streamDelimiterLimit(&line.writer, delimiter, std.io.Limit.unlimited) catch |err| {
            return err;
        };

        const range = line.written();
        line.clearRetainingCapacity();

        const byte = reader.peekByte() catch |err| {
            if (err == error.EndOfStream) {
                const ranges = process(bytes_streamed - 1, range);

                total_part1 += try part1(ranges.r1, ranges.r2);
                total_part2 += try part2(ranges.r1, ranges.r2);
                break;
            }
            return err;
        };

        _ = reader.toss(1);

        if (byte == '\n') {
            bytes_streamed -= 1;
        }

        const ranges = process(bytes_streamed, range);

        total_part1 += try part1(ranges.r1, ranges.r2);
        total_part2 += try part2(ranges.r1, ranges.r2);
    }

    std.debug.print("day 02 * : {d}\n", .{total_part1});
    std.debug.print("day 02 **: {d}\n", .{total_part2});
}
