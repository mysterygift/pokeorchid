"""Log houses, power lines, lantern and bunting strings, benches."""
import tsio
from core import *  # noqa: F401,F403
import core

MAU = tsio.Pair("primary/general", "secondary/mauville")
RES = tsio.Pair("primary/general", "secondary/tosa_reserve")
HOUSE4 = [[0x388, 0x389, 0x389, 0x38a], [0x390, 0x391, 0x391, 0x392], [0x398, 0x399, 0x38b, 0x38c], [0x3a0, 0x3a1, 0x393, 0x394]]
HOUSE5 = [[0x388, 0x389, 0x389, 0x389, 0x38a], [0x390, 0x391, 0x391, 0x391, 0x392], [0x398, 0x38b, 0x399, 0x38b, 0x38c],
          [0x3a0, 0x393, 0x3a1, 0x393, 0x394]]


def lift(pair, grid, swap=None):
    """the top layer of placed metatiles, pixel for pixel; swap {colour: colour}"""
    a = Art(16 * len(grid[0]), 16 * len(grid))
    for gy, r in enumerate(grid):
        for gx, m in enumerate(r):
            for i, e in enumerate(pair.meta(m)[4:]):
                t, cols = pair.tile(e & 0x3FF), pair.pal(e >> 12)
                for y in range(8):
                    for x in range(8):
                        c = t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x]
                        if c:
                            a.put(gx * 16 + i % 2 * 8 + x, gy * 16 + i // 2 * 8 + y, (swap or {}).get(cols[c], cols[c]))
    return a


def house(wide=5, wood=core.WOOD):
    return lift(MAU, HOUSE5 if wide == 5 else HOUSE4, dict(zip(TAN, WOODS[wood])))


def house_palettes(wood=core.WOOD):
    sw = dict(zip(TAN, WOODS[wood]))
    return {6: [sw.get(c, c) for c in MAU.pal(6)[1:]], 7: [sw.get(c, c) for c in MAU.pal(5)[1:]]}


BENCHES = {"back": [[0x300, 0x301, 0x302], [0x308, 0x309, 0x30a]], "front": [[0x303, 0x304, 0x305], [0x30b, 0x30c, 0x30d]],
           "sides": [[0x306, 0x307], [0x30e, 0x30f]]}


# =================================================================== power lines
def pole(kind="plain"):
    """a wooden pole, 1 x 4 cells, two cross arms one tile apart. Wires meet the insulators at the column's edges"""
    p = P[8]
    a = Art(16, 64)
    for y in range(3, 62):
        for i, c in enumerate("DLMMDK"):
            a.put(5 + i, y, p[c])
        if hsh(3, y, 7) == 0:
            a.put(7, y, p["D"])
        if hsh(5, y, 9) == 2:
            a.put(8, y, p["D"])
    a.rows(5, 1, ".DDDD. DLLLMK KDDDKK", p)                     # sawn top, seen from above
    a.rows(4, 59, ".DLMMDK. DDLMMDKK KKDMDKKK .KKKKKK.", p)      # foot
    for y in (9, 17):
        a.rect(0, y, 15, y, p["L"]), a.rect(0, y + 1, 15, y + 1, p["M"]), a.rect(0, y + 2, 15, y + 2, p["K"])
        a.put(7, y + 1, p["y"]), a.put(8, y + 1, p["y"])
        for x in (1, 12):
            a.rows(x, y - 4, "ww. xwy xxy .y.", p)
    if kind == "transformer":
        a.rows(1, 23, """
        ...xwwwwxx....
        ..xwwxxxxyy...
        ..yxxxxxyyi...
        ..ywxxxxyyi...
        ..ywxbbxyyi...
        ..ywxbbxyyi...
        ..ywxxxxyyi...
        ..ywxxxxyyi...
        ..yyxxxxyyi...
        ..yyyyyyyii...
        ...iiiiiii....""", p)
    if kind == "lamp":
        a.rows(0, 26, """
        ...yyyyyy
        ..yx....y
        ..y......
        .iyyi....
        ixyyyi...
        xwxxyyi..
        iiiiiii..
        .ddde....
        ..ee.....""", p)
    return a


def wire(part):
    """one cell of both wires: "a" first cell off a pole, "b" second, "flat", and their mirrors. Walk-under: top layer"""
    p = P[8]
    a = Art(16, 32)
    f = {"a": lambda x: 5 + 7 * (1 - (1 - x / 31) ** 2), "b": lambda x: 5 + 7 * (1 - (1 - (x + 16) / 31) ** 2), "flat": lambda x: 12}[part.strip("'")]
    for y0 in (0, 8):
        for x in range(16):
            y = int(round(f(15 - x if part.endswith("'") else x)))
            a.put(x, y + y0, p["i"])
    return a


def wire_ns(n):
    """wires running away from the camera, n cells"""
    a = Art(16, 16 * n)
    for x in (2, 13):
        a.rect(x, 0, x, 16 * n - 1, P[8]["i"])
    return a


def line(cells, kinds, wires="ab{}b'a'"):
    """a whole run: poles `cells` apart (6 or more), one per kind"""
    a = Art(16 * (cells * (len(kinds) - 1) + 1), 64)
    for i, k in enumerate(kinds):
        x = i * cells * 16
        if i:
            span = ["a", "b"] + ["flat"] * (cells - 5) + ["b'", "a'"]
            for j, s in enumerate(span):
                a.blit(wire(s), x - (cells - 1 - j) * 16, 0)
        a.blit(pole(k), x, 0)
    return a


# =================================================================== lantern strings
LANTERN = {
    "red": ("..iii..", ".aabbc.", "aabbbbc", "dabbbbe", "aabbbbc", "dabbbbe", ".abbbc.", "..iii..", "...e...", "...e..."),
    "gold": ("..iii..", ".wddee.", "wddddee", "fdddeef", "wddddee", "fdddeef", ".ddeee.", "..iii..", "...b...", "...b..."),
    "white": ("..iii..", ".wwwss.", "wwwwwss", "xwwwssx", "wwwwwss", "xwwwssx", ".wwsss.", "..iii..", "...b...", "...b..."),
}
PENNANT = ("{0}{0}{0}{0}{1}", "{0}{0}{0}{1}{1}", ".{0}{0}{1}.", ".{0}{0}{1}.", "..{1}..")


def metal_pole():
    p = P[8]
    a = Art(16, 32)
    a.rect(7, 2, 7, 29, p["w"]), a.rect(8, 2, 8, 29, p["x"]), a.rect(9, 2, 9, 29, p["y"])
    a.rows(6, 0, ".www. xwxxy .yyy.", p)
    a.rect(7, 17, 9, 17, p["y"])
    a.rows(4, 28, "...wxy... ..xwxxy.. .xwwxxxy. .yyyyyyy.", p)
    return a


def string_cell(part, hang="lantern", n=0):
    """one cell of string: "a" beside a pole, "flat", "a'". hang: lantern or bunting"""
    p = P[8]
    a = Art(16, 32)
    ys = {"a": lambda x: 3 + (1 - (1 - x / 15) ** 2) * 2, "flat": lambda x: 5}[part.strip("'")]
    row = [int(round(ys(15 - x if part.endswith("'") else x))) for x in range(16)]
    for x, y in enumerate(row):
        a.put(x, y, p["i"])
    if hang == "lantern":
        k = ("red", "gold")[n % 2]
        a.put(8, row[8] + 1, p["i"])
        a.rows(5, row[8] + 2, " ".join(LANTERN[k]), p)
    else:
        for i, x in enumerate((1, 9)):
            c = (("b", "c"), ("d", "e"), ("w", "s"), ("b", "c"))[(n * 2 + i) % 3]
            a.rows(x, row[x + 2] + 1, " ".join(r.format(*c) for r in PENNANT), p)
    return a


def string(cells, hang="lantern", poles=2):
    """poles `cells` apart, with the string between them (and on to more poles)"""
    a = Art(16 * (cells * (poles - 1) + 1), 32)
    for i in range(poles):
        if i:
            for j in range(cells - 1):
                part = "a" if j == 0 else "a'" if j == cells - 2 else "flat"
                a.blit(string_cell(part, hang, j), 16 * (cells * (i - 1) + 1 + j), 0)
    for i in range(poles):
        m = metal_pole()
        if i < poles - 1:
            m.rect(10, 2, 15, 2, P[8]["i"])
        if i:
            m.rect(0, 2, 6, 2, P[8]["i"])
        a.blit(m, 16 * cells * i, 0)
    return a


def string_ns(cells):
    """poles north and south of each other: lanterns on a wire running away from the camera"""
    a = Art(16, 16 * cells + 32)
    a.blit(metal_pole(), 0, 0)
    a.rect(8, 2, 8, 16 * cells + 1, P[8]["i"])
    for n in range(1, cells):
        a.rows(5, 16 * n + 6, " ".join(LANTERN[("red", "gold")[n % 2]]), P[8])
    a.blit(metal_pole(), 0, 16 * cells)
    return a
