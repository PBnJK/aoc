# Day 10: Hoof It

from src import util

trail = util.input_lines("day10.txt")

SZ = range(len(trail))


def g(x, y):
    if x in SZ and y in SZ:
        return int(trail[y][x])

    return -1


def star1():
    def traverse(s, x, y):
        c = g(x, y)
        if c == -1:
            return
        elif c == 9:
            s.add((x, y))
            return

        for p in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            if g(*p) == c + 1:
                traverse(s, *p)

    v = []
    for y, line in enumerate(trail):
        for x, c in enumerate(line):
            if c == "0":
                s = set()
                traverse(s, x, y)
                v.append(s)

    return sum(len(s) for s in v)


def star2():
    def traverse(x, y):
        c = g(x, y)
        if c == -1:
            return 0
        elif c == 9:
            return 1

        t = 0
        for p in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            if g(*p) == c + 1:
                t += traverse(*p)

        return t

    total = 0
    for y, line in enumerate(trail):
        for x, c in enumerate(line):
            if c == "0":
                total += traverse(x, y)

    return total


util.run_day(10, star1, star2)
