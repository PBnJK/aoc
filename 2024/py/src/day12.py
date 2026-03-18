# Day 12: Garden Groups

from src import util

inp = util.input_lines("day12.txt")
SZ = range(len(inp))


def g(x, y):
    if x in SZ and y in SZ:
        return inp[y][x]

    return 0


def star1():
    v = set()

    def proc(c, x, y):
        t = (0, 0)
        if (x, y) in v:
            return t

        v.add((x, y))
        p = 4

        for n in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            if g(*n) == c:
                p -= 1
                r = proc(c, *n)
                t = (t[0] + r[0], t[1] + r[1])

        return (p + t[0], 1 + t[1])

    total = 0
    for y, line in enumerate(inp):
        for x, c in enumerate(line):
            r = proc(c, x, y)
            total += r[0] * r[1]

    return total


def star2():
    v = set()

    def o(c, x, y):
        if x in SZ and y in SZ and inp[y][x] == c:
            return 1

        return 0

    # (S, A)
    def proc(c, x, y):
        t = (0, 0)
        if (x, y) in v or g(x, y) != c:
            return t

        v.add((x, y))

        neigh = (o(c, x - 1, y), o(c, x + 1, y), o(c, x, y - 1), o(c, x, y + 1))
        nl, nr, nu, nd = neigh
        corners = (
            o(c, x - 1, y - 1),
            o(c, x - 1, y + 1),
            o(c, x + 1, y - 1),
            o(c, x + 1, y + 1),
        )
        ul, dl, ur, dr = corners

        s = 0
        if not nl and not nu:
            s += 1
        if not nl and not nd:
            s += 1
        if not nr and not nu:
            s += 1
        if not nr and not nd:
            s += 1
        if not ul and nl and nu:
            s += 1
        if not dl and nl and nd:
            s += 1
        if not ur and nr and nu:
            s += 1
        if not dr and nr and nd:
            s += 1

        for n in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            if g(*n) == c:
                r = proc(c, *n)
                t = (t[0] + r[0], t[1] + r[1])

        return (s + t[0], 1 + t[1])

    total = 0
    for y, line in enumerate(inp):
        for x, c in enumerate(line):
            r = proc(c, x, y)
            total += r[0] * r[1]

    return total


util.run_day(12, star1, star2)
