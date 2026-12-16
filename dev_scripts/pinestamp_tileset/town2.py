"""V2 poles, wires, lanterns, bunting. Houses and benches are vanilla / approved art and stay as they are."""
from core import *  # noqa: F401,F403
import town as V1

# 8 x 11 paper lantern: cap seen from above, ribs that sag in front, lit from the top left
SHAPE = ("...ii...", "..iKKi..", ".LLMMMD.", "LHLMMMDD", "LLMMMMDD", "LMLMMDMD", "LMMMMMDD", ".MMMDDD.", "..iKKi..", "...tt...", "...t....")
TONES = {"red": ("a", "a", "b", "c", "d"), "gold": ("w", "d", "e", "f", "b")}


def lantern(kind="red"):
    p = P[8]
    h, l, m, d, t = TONES[kind]
    k = {"i": p["i"], "K": p["K"], "H": p["w"], "L": p[l], "M": p[m], "D": p[d], "t": p[t]}
    a = Art(8, 11)
    for y, r in enumerate(SHAPE):
        for x, c in enumerate(r):
            if c != ".":
                a.put(x, y, k[c])
    return a


# =================================================================== power lines
def pole(kind="plain"):
    """round pole with an oval sawn top; the cross arms are beams with a top face, and shade the pole below them"""
    p = P[8]
    a = Art(16, 64)
    for y in range(3, 62):
        for i, c in enumerate("DLLMDK"):
            a.put(5 + i, y, p[c])
        if hsh(3, y, 11) == 0:
            a.put(7, y, p["M"]), a.put(7, y + 1, p["D"])
        if hsh(5, y, 13) == 2:
            a.put(8, y, p["D"])
    a.rows(5, 0, ".DDDD. DLLLMD DLMMMK DMMMDK", p)
    a.rows(3, 57, "..DLLMDK.. ..DLMMDK.. .DLLMMDDK. .DLMMMDKK. .KKDDDKKK. ...KKKKK..", p)
    for y in (8, 16):
        for x in range(16):
            a.put(x, y, p["L"] if x < 15 else p["D"])
            a.put(x, y + 1, p["L" if x == 0 else "M" if x < 15 else "K"])
            a.put(x, y + 2, p["M" if x == 0 else "D" if x < 15 else "K"])
            if x in (6, 9):
                a.put(x, y + 1, p["y"])
            if 5 <= x <= 10:
                a.put(x, y + 3, p["K"])
        for x in (1, 12):
            a.rows(x, y - 4, "xw. wwx xxy yyy .y.", p)
    if kind == "transformer":
        a.rows(3, 23, """
        ..xxxxxx..
        .xwwwwxxy.
        xwwwwxxxyy
        xxwwxxxxyy
        yxxxxxxyyi
        xwxxxxxyyi
        xwxxxxyyyi
        xwxddxyyyi
        xwxddxyyyi
        xwxxxxyyyi
        yxxxxxxyyi
        xwxxxxyyyi
        .yxxxyyyi.
        ..iiiiii..""", p)
    if kind == "lamp":
        a.rows(0, 25, """
        ...xxxxyyy
        ..xy....yy
        ..y.......
        ..xy......
        .xwxy.....
        xwwxyy....
        wxxxyyi...
        yyyyyyi...
        .ddde.....
        ..de......""", p)
    return a


wire, wire_ns = V1.wire, V1.wire_ns


def line(cells, kinds):
    keep, V1.pole = V1.pole, pole
    a = V1.line(cells, kinds)
    V1.pole = keep
    return a


# =================================================================== strings
def metal_pole():
    """matte: three greys and no bright rim; its foot is a round plate"""
    p = P[8]
    a = Art(16, 32)
    for y in range(2, 29):
        a.put(6, y, p["x"]), a.put(7, y, p["s"]), a.put(8, y, p["x"]), a.put(9, y, p["y"])
    a.rows(6, 0, ".xx. xssy yxyy", p)
    a.rect(6, 17, 9, 17, p["y"])
    a.rows(4, 26, "..xsxy.. .xxsxyy. xsssxxxy yxxxxyyy .yyyyyy.", p)
    return a


FLAG = ("llmmd", "llmmd", ".lmd.", ".lmd.", "..d..")


def string_cell(part, hang="lantern", n=0):
    p = P[8]
    a = Art(16, 32)
    ys = {"a": lambda x: 3 + (1 - (1 - x / 15) ** 2) * 2, "flat": lambda x: 5}[part.strip("'")]
    row = [int(round(ys(15 - x if part.endswith("'") else x))) for x in range(16)]
    for x, y in enumerate(row):
        a.put(x, y, p["i"])
    if hang == "lantern":
        a.blit(lantern(("red", "gold")[n % 2]), 4, row[8] + 1)
    else:
        for i, x in enumerate((1, 9)):
            l, m, d = (("a", "b", "c"), ("d", "e", "f"), ("w", "w", "s"))[(n * 2 + i) % 3]
            a.rows(x, row[x + 2] + 1, " ".join(r.translate(str.maketrans("lmd", "123")) for r in FLAG), {"1": p[l], "2": p[m], "3": p[d]})
    return a


def string(cells, hang="lantern", poles=2):
    keep = V1.string_cell, V1.metal_pole
    V1.string_cell, V1.metal_pole = string_cell, metal_pole
    a = V1.string(cells, hang, poles)
    V1.string_cell, V1.metal_pole = keep
    return a


def string_ns(cells):
    a = Art(16, 16 * cells + 32)
    a.blit(metal_pole(), 0, 0)
    a.rect(8, 2, 8, 16 * cells + 1, P[8]["i"])
    for n in range(1, cells):
        a.blit(lantern(("red", "gold")[n % 2]), 4, 16 * n + 4)
    a.blit(metal_pole(), 0, 16 * cells)
    return a
