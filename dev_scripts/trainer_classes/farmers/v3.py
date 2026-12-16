"""V3 of farmers A and B, from the owner's notes on V2: "the hat needed more dithering not less for the female farmer", "more detail on
the farmer M's hat", and "make him hold a farming hoe instead" of the sheaf, "more shading on the farmer M's face on his overworld
sprite and a darker outline overall". Everything else is V2 (v2.py)."""
import os

import farmers as V1
import v2 as V2
from farmers import PAL, save, stamp

PAL.update({
    "farmer_a3": PAL["farmer_a2"],
    "farmer_b3": [(k, {"y": "dee6ee", "Y": "94a4bd"}.get(k, v)) for k, v in PAL["farmer_b2"]],       # the sheaf's golds become steel
    "farmer_ow3": [(k, {"y": "dee6ee", "n": "202041", "K": "204a5a", "d": "6a3131"}.get(k, v)) for k, v in PAL["farmer_ow2"]],
})


def dithered_check(c, box):
    """a 2 x 2 check over the whole cloth. Each tone has its own pair, and a pixel of dithering carries one tone into the next"""
    x0, y0, x1, y1 = box
    src = [r[:] for r in c]
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            v = src[y][x]
            if v not in "LMS":
                continue
            on, dot = (x // 2 + y // 2) % 2, (x + y) % 2
            right = src[y][x + 1:x + 3]
            if v == "L":
                c[y][x] = "t" if on else "T"
            elif v == "M":
                c[y][x] = "T" if on else ("t" if dot and "S" not in right else "K" if dot else "T")
            else:
                c[y][x] = ("T" if dot or src[y][x - 1] == "M" else "K") if on else "K"


def front_a():
    keep, V2.gingham = V2.gingham, lambda c, box, at=(0, 0): dithered_check(c, box)
    c = V2.front_a(legs=3)
    V2.gingham = keep
    return c


def weave(c, box):
    """straw: loose stitches in the light, closer in the middle tone, a full dither by the shaded edge"""
    x0, y0, x1, y1 = box
    src = [r[:] for r in c]
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            v = src[y][x]
            if v == "h" and (x + 2 * y) % 5 == 0:
                c[y][x] = "H"
            elif v == "h" and "H" in src[y][x + 1:x + 3] and (x + y) % 2 == 0:
                c[y][x] = "H"
            elif v == "H" and (x + y) % 2 == 0 and (y % 2 == 0 or src[y][x + 1] in "md"):
                c[y][x] = "m"


def blade(c):
    """the hoe's steel: straight sides, one hard bend and a square cutting edge, with each tone dithered into the next"""
    rows = [(5, 10)] * 2 + [(4, 10)] * 5 + [(5, 11), (5, 11), (6, 12), (7, 13), (7, 13), (8, 14), (9, 15), (9, 15), (10, 17)]
    y0 = 21
    for j, (a, b) in enumerate(rows):
        y, last = y0 + j, j == len(rows) - 1
        for x in range(a - 1, b + 2):
            dot, t = (x + y) % 2, (x - a) / (b - a)
            v = "y" if t < 0.3 else "yY"[dot] if t < 0.58 else "Y" if t < 0.72 else "YQ"[dot] if t < 0.9 else "Q"
            if last:                                                            # the ground edge, bright, then the mud above it
                v = "h"
            elif j >= len(rows) - 3 and (dot or (j == len(rows) - 2 and x % 3 == 0)):
                v = "m"
            c[y][x] = "Y" if x == a - 1 else "Q" if x == b + 1 else v    # steel outline, no black
    stamp(c, 4, y0 - 1, ["YYYYYYQQ"])
    stamp(c, 9, y0 + len(rows), ["YYYYYYYYQQ"])
    stamp(c, 11, 23, ["HH", "mm", "dd"])                                     # the handle wedged into its eye


def front_b():
    c = V2.front_b(sheaf=False)
    hands = {(x, y): v for y in range(24, 40) for x, v in enumerate(c[y]) if v in "vV"}
    for x in range(21, 59):                                                     # what the sheaf's dark underside leaves behind
        mid = round(28 + (x - 24) * 0.32)
        for y in (mid + 2, mid + 3):
            if c[y][x] in "d.":
                c[y][x] = "." if not 29 <= x <= 45 else "m" if y >= 36 else "Q" if y == mid + 2 else "q" if x < 38 else "Q"
    for x in range(12, 59):                                                     # the handle, along the line of Bug Maniac's net pole
        mid = round(28 + (x - 24) * 0.32)
        for k, v in ((-1, "H"), (0, "m"), (1, "d")):
            c[mid + k][x] = "h" if v == "H" and x % 9 in (1, 2, 3) else v
    stamp(c, 58, 37, [".d", "dd", "dd", "d."])
    for (x, y), v in hands.items():
        c[y][x] = v
    blade(c)
    stamp(c, 20, 2, ["_" * 30] * 11)
    stamp(c, 21, 3, [                                                           # the straw hat, with a ribbon to match the shirt
        "............mmmmmm..........",
        "..........mmhhhhhHmd........",
        ".........mhhhhhhhHHHd.......",
        "........mhhhhhhhhHHHHd......",
        "........mhhhhhhhhHHHHd......",
        ".......mhhhhhhhhHHHHmd......",
        ".mmmm..QppppppqqqqqQQd......",
        "mhhhhmmQpppppqqqqqqQQdmm....",
        "mHhhhhhhQQQQQQQQQQQQHHHmm...",
        ".mmHHhhhhhhhhhhhHHHHHHHHHHmd",
        "...mmmmHHHHHhhhHHHHHHHHmmdd.",
        ".......mmmmmmmmmmmmmmmdd...."])
    weave(c, (21, 4, 48, 13))
    return c


# ---------------------------------------------------------------- overworld
def ow_a():
    hat, wrap = V1.HAT, V1.WRAPPED
    V1.HAT = [".....KKKKKK.....",
              "....KttTTtTK....",
              "...KTttTTttTK...",
              "...KKKKKKKKKK...",
              ".KKTTttTTttTTKK.",
              "KttTTttTTttTTKTK",
              ".nnnnnnnnnnnnnn."]
    V1.WRAPPED = {**wrap, "up": ["..KKKKKKKKKKKK..",
                                 "..KttTTttTTKKK..",
                                 "..KTTttTTttTTK..",
                                 "..KttTTttTTKKK..",
                                 "..KTTttTTttTTK..",
                                 "...KTTttTTKK...",
                                 "....KKKKKKKK...."]}
    c = V1.ow_a()
    V1.HAT, V1.WRAPPED = hat, wrap
    return c


def ow_b():
    def props(f, i, view, dy):
        if view == "down":
            stamp(f, 0, 20 + dy, [".nnn............", "nyySS...........", "nyndSSS.........", "nyn.ddgSS.......", "nyyn..ggdSSg....",
                                  ".nyyn...ddggSS..", "..nnn......ddSS."])
        elif view == "left":
            stamp(f, 0, 20 + dy, [".nnn........", "nyySS.......", "nyndSSS.....", "nyn.ddSSS...", "nyyn..ddggS.", ".nyyn...ggSS", "..nnn.....dd"])
        else:
            stamp(f, 0, 20 + dy, ["............nnn.", "...........SSyyn", "............dnyn", ".............nyn", "............nyyn",
                                  "............nyn.", "............nn.."])

    real = V1.ow

    def with_hoe(base, colour, heads, hat, _):
        hat = [".....dddddd.....",
               "....dhhShhSd....",
               "...dhShhShSSn...",
               "...nqqqqqqqqn...",
               ".ddhhShhShhSSnn.",
               "dhhShhShhShSSSSn",
               ".nnnnnnnnnnnnnn."]
        heads = {"down": ["...nddddddddn...",                                   # the brim throws two rows of shade, one side falls away
                          "..ndccccccccdn..",
                          "..dcbnnabnnccd..",
                          "..ddbaaaabbcdd..",
                          "...dcbhhhbccd...",
                          "....dccbcccd...."],
                 "up": ["...nnnnnnnnnn...",
                        "..nddddddddnnn..",
                        "..dddcdddddnnd..",
                        "...nddddddnnn...",
                        "....nnddddnn....",
                        ".....ndccdn....."],
                 "left": ["...ddddnnnnnn...",
                          "...cccbdddddn...",
                          "...bnncbcdddn...",
                          "...baabccddnn...",
                          "...chhbccddn....",
                          "....dcccddn....."]}
        return real(base, colour, heads, hat, props, hat_y=10)                  # one pixel lower than V2, at the owner's request
    V1.ow = with_hoe
    c = V1.ow_b()
    V1.ow = real
    return c


if __name__ == "__main__":
    os.makedirs(V1.OUT, exist_ok=True)
    for fn, name, pal in ((front_a, "farmer_a_v3_front", "farmer_a3"), (front_b, "farmer_b_v3_front", "farmer_b3"),
                          (ow_a, "farmer_a_v3_ow", "farmer_ow3"), (ow_b, "farmer_b_v3_ow", "farmer_ow3")):
        save(fn(), name, pal)
