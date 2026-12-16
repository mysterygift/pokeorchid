"""Carmine's walking sprite, from a base by misusin (ref/base_by_misusin_4x.webp, supplied by the owner; credit misusin wherever this is used).
usage: .venv/bin/python -B dev_scripts/kitakami/carmine.py   -> prints the base's frames. mockups.py draws the sheet.

base()   the supplied sheet at its true size, one character a pixel, 16 frames of 16 x 24: down, left, right, up, four steps each
look_a() misusin's outline untouched: only colours change
look_b() the same body and walk with her long hair from the owner's reference
Both return the game's nine frames: down, up, left, then two steps of each."""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
TRUE = {"k": (0, 0, 0), "h": (41, 42, 68), "H": (58, 58, 100), "s": (214, 151, 112), "b": (120, 62, 64), "5": (59, 132, 130), "6": (83, 169, 169), "7": (94, 210, 207),
        "S": (238, 191, 152), "w": (248, 248, 247), "g": (202, 204, 202), "l": (245, 217, 185), "c": (65, 116, 1), "d": (85, 165, 16)}
PAL = {"k": (0, 0, 0), "h": (41, 41, 65), "H": (57, 57, 98), "s": (213, 148, 115), "b": (123, 65, 65), "S": (238, 189, 148), "l": (246, 213, 189), "w": (248, 248, 248), "g": (189, 189, 205),
       "r": (230, 82, 57), "R": (164, 41, 49), "y": (255, 222, 74), "Y": (213, 164, 41), "N": (49, 98, 180), "n": (32, 57, 123)}


def base():
    im = Image.open(os.path.join(HERE, "ref/base_by_misusin_4x.webp")).convert("RGBA"); out = []
    for f in range(16):
        rows = []
        for y in range(24):
            r = ""
            for x in range(16):
                p = [im.getpixel(((f % 4 * 16 + x) * 4 + i, (f // 4 * 24 + y) * 4 + j)) for i in (1, 2) for j in (1, 2)]; c = [sum(q[k] for q in p) / 4 for k in range(4)]
                r += "." if c[3] < 128 else min(TRUE, key=lambda n: sum((a - b) ** 2 for a, b in zip(TRUE[n], c)))
            rows.append(r)
        out.append(rows)
    return out


def order(f):
    """the base's frames in the game's order"""
    return [f[i] for i in (0, 12, 4, 1, 3, 13, 15, 5, 7)]


# ------------------------------------------------------------------ A: colours only
def look_a():
    out = []
    for n, f in enumerate(order(base())):
        face = "down" if n in (0, 3, 4) else "up" if n in (1, 5, 6) else "left"; top = next(y for y, r in enumerate(f) if r.strip(".")); g = [list(r) for r in f]
        for y in range(24):
            for x in range(16):
                c, r = f[y][x], y - top
                hair = c in "hHcd" and r < 13
                if hair:
                    c = {"c": "h", "d": "h"}.get(c, c)
                    knot = (x > 11 and 2 <= r <= 4) if face == "down" else (x < 4 and 2 <= r <= 4) if face == "up" else (x > 12 and 4 <= r <= 5)
                    band = 2 <= r <= 3 if face == "down" else r == 1 if face == "up" else (6 <= x <= 8 and 1 <= r <= 5)
                    if knot or band:
                        c = "y" if c == "H" or r < 3 else "Y"
                    elif r >= 9 and (x < 3 or x > 12 if face != "left" else x > 9):
                        c = "r" if r < 11 else "R"
                elif r >= 12:
                    c = {"5": "h", "6": "n", "7": "N", "w": "w" if r > 14 else "N"}.get(c, c)
                g[y][x] = c
        out.append(["".join(r) for r in g])
    return out


# ------------------------------------------------------------------ B: her long hair, red underneath
DOWN_HEAD = """
......kkkk......
....kkHHHHkk....
...kyyyyyyyyk...
..kYyyyyyyyyYk..
..kyyHHHHHHyyk..
..kYHHHHhHHHYk..
.khHHHhHhHHHHhk.
.khHHhshhshHHhk.
.khHhsShhSshHhk.
.khHhlkSSklhHhk.
.krHhSbllbShHrk.
krrHhkssssk hHrrk
""".replace(" ", "").split()
DOWN = DOWN_HEAD + """
krRhHknwwnkHhRrk
.kRhhnNNNNnhhRk.
.kssknNNNNnkssk.
..kkyYwwwwwnkk..
....knNhhNnk....
....kwrkkrwk....
.....kk..kk.....
""".split()
DOWN_1 = ["." * 16] + DOWN_HEAD + """
krRhHknwwnkHhRrk
kskhhnNNNNnhhRk.
.kbknNNNNNnksk..
...kyYwwwwwskk..
....kknnhnNk....
......kkrwk.....
........kk......
""".split()
DOWN_2 = ["." * 16] + DOWN_HEAD + """
krRhHknwwnkHhRrk
.kRhhnNNNNnhhksk
..ksknNNNNNnkbk.
..kksyYwwwwnk...
....kNnhnnkk....
.....kwrkk......
......kk........
""".split()
UP_HEAD = """
......kkkk......
....kkyyyykk....
...kyyyyyyyyk...
..kYHHHHHHHHYk..
..khHHHHHHHHhk..
..khHHhHHhHHhk..
.khHHhhhhhhHHhk.
.khHhhhhhhhhHhk.
.khhhhhhhhhhhhk.
.khhhhhhhhhhhhk.
.krhhhhhhhhhhrk.
krrhhhhhhhhhhrrk
""".split()
UP = UP_HEAD + """
krrrhhhhhhhhrrrk
.kRrrhrhhrhrrRk.
.ksRrrrrrrrrRsk.
..kkRRwRRwRRkk..
....knNhhNnk....
....kgrkkrgk....
.....kk..kk.....
""".split()
UP_1 = ["." * 16] + UP_HEAD + """
krrrhhhhhhhhrrrk
.kRrrhrhhrhrrksk
.ksRrrrrrrrrRbk.
..kkRRwRRwRRk...
....kkhnnnNk....
......kkrgk.....
........kk......
""".split()
UP_2 = ["." * 16] + UP_HEAD + """
krrrhhhhhhhhrrrk
kskrrhrhhrhrrRk.
.kbRrrrrrrrrRsk.
...kRRwRRwRRkk..
....kNnnnhkk....
.....kgrkk......
......kk........
""".split()
LEFT_HEAD = """
.....kkkk.......
...kkHyyykk.....
..khHHyyyHHkk...
.khHHHHyyYHHhk..
.khHHHHhyyYHHhk.
khhHHHHhyyYHHhk.
khhhHHhhhyYhHHk.
khhhhkhHHhhHHhk.
.khshkkHHhhHHhrk
.bSSklShHhhHHrrk
..blbSkhHhHHhrrk
...bsskhHhHhrRrk
""".split()
LEFT = LEFT_HEAD + """
...kwnkhHhhrrRk.
...knNnkhhrrRk..
...knNNnkrRRk...
...kyYwssnkk....
....knNnk.......
....kwrwk.......
.....kkk........
""".split()
LEFT_1 = ["." * 16] + LEFT_HEAD + """
...kwnkhHhhrrRk.
..kbSNnkhrrRRk..
..kbsyYwhkkkk...
..kknnkhnnk.....
..kwrkkkrwk.....
...kk...kkk.....
................
""".split()
LEFT_2 = ["." * 16] + LEFT_HEAD + """
...kwnkhHhhrrRk.
...knNnNkhrrRk..
...kyYwwnSbkk...
..knnhknnsbk....
..kwrkkkrwk.....
...kk...kkk.....
................
""".split()


def look_b():
    out = [(f + ["." * 16] * 24)[:20] for f in (DOWN, UP, LEFT, DOWN_1, DOWN_2, UP_1, UP_2, LEFT_1, LEFT_2)]
    for k, f in enumerate(out):
        for y, r in enumerate(f):
            assert len(r) == 16 and set(r) <= set(PAL) | {"."}, (k, y, r, len(r))
    return [["." * 16] * 4 + f for f in out]


def strip(frames, pal=PAL):
    """144 x 32, feet on the sheet's last row but one, as misusin's stand in their 24"""
    im = Image.new("P", (144, 32)); flat = [115, 197, 164]
    for c in pal.values():
        flat += c
    im.putpalette(flat + [0] * (768 - len(flat))); ix = {c: i + 1 for i, c in enumerate(pal)}
    for n, f in enumerate(frames):
        for y, r in enumerate(f):
            for x, c in enumerate(r):
                if c != ".":
                    im.putpixel((n * 16 + x, 8 + y), ix[c])
    return im


if __name__ == "__main__":
    f = base()
    for a in (2, 3, 6, 7, 14, 15):
        print(a, *f[a][4:], sep="\n")
    print("0=2", f[0] == f[2], "4=6", f[4] == f[6], "12=14", f[12] == f[14], "right=left flipped", all([r[::-1] for r in f[4 + i]] == f[8 + i] for i in range(4)), "3=1 flipped", [r[::-1] for r in f[1]] == f[3])
