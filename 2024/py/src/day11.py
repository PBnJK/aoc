# Day 11: Plutonian Pebbles

from functools import cache

from src import util

inp = [int(v) for v in util.input_single("day11.txt").split()]


@cache
def proc(p, c):
    if c == 0:
        return 1

    if p == 0:
        return proc(1, c - 1)

    v = str(p)
    if len(v) % 2 == 0:
        return proc(int(v[: len(v) // 2]), c - 1) + proc(int(v[len(v) // 2 :]), c - 1)

    return proc(p * 2024, c - 1)


def star1():
    return sum([proc(x, 25) for x in inp])


def star2():
    return sum([proc(x, 75) for x in inp])


util.run_day(11, star1, star2)
