# Day 9: Disk Fragmenter

from src import util

inp = util.input_single("day09.txt")


def star1():
    id = 0
    nl = []
    for i, f in enumerate(inp):
        if i % 2 == 0:
            nl += [id] * int(f)
            id += 1
        else:
            nl += [-1] * int(f)

    n, m = 0, len(nl) - 1
    while True:
        while nl[n] != -1:
            n += 1

        while nl[m] == -1:
            m -= 1

        if m <= n + 1:
            break

        nl[n], nl[m] = nl[m], -1

    chk = 0
    for i, f in enumerate(nl):
        if f == -1:
            break

        chk += i * f

    return chk


# TODO: day 9 star 2 kicked my ass bro
def star2():
    return None


util.run_day(9, star1, star2)
