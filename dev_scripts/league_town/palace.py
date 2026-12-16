"""Round 2 (the owner, 16 December 2026): the green palace, much bigger, its eaves well clear of the walls.
The walls are Ever Grande's front again, two bays wider each side and a storey taller. Two palettes: 8 the walls, 12 the roofs."""
from building import EG, KEYS, OLD, STONE, Stage, chamfer, solid, image  # noqa: F401

OVER = 2                                                  # cells the eaves reach past the walls on each side
COLS = [13, 14, 15, 15, 15, 16, 17, 18, 19, 20, 21, 21, 21, 22, 23]
ROWS = [1, 0, 1, 2, 3, 4, 5, 6, 7]
ROOF = 9                                                  # rows above the walls
CW, CH = len(COLS) + 2 * OVER, ROOF + len(ROWS)
W, H = CW * 16, CH * 16
TOP = ROOF * 16 + 2
DOOR = (CW // 2, ROOF + 6)                                # cell

def glaze(hi, mid, deep, shadow, ink):                     # palette 12: five tones of tile, a porcelain ridge, gold, and green woodwork
    return dict(roll=(hi, mid, deep), base=(deep, shadow, ink),
                cap=((255, 255, 238), (222, 222, 197), (164, 172, 123), (98, 98, 123)), band=((246, 197, 98), (205, 115, 41), (255, 255, 238)),
                beast=((246, 197, 98), (205, 115, 41), shadow, (238, 156, 90), (98, 172, 148)), void=ink, gold=((246, 197, 98),) * 3,
                posts=((98, 172, 148), (65, 131, 123), (49, 90, 98)))


# the owner, 16 December 2026: green blends into the grass, so a deep red or Hoenn's orange
ROOFS = dict(ember=glaze((230, 115, 65), (197, 74, 49), (148, 49, 49), (106, 32, 49), (65, 24, 49)),
             hoenn=glaze((238, 156, 90), (213, 106, 49), (164, 65, 41), (115, 41, 49), (74, 32, 49)),
             deep=glaze((213, 82, 74), (172, 49, 57), (123, 32, 49), (90, 24, 49), (57, 16, 41)))
SHADE = dict(y="O", O="d", d="o", o="o", W="E", E="e", e="u", c="k", k="s", u="g", g="s", s="n")


class Art:
    def __init__(self, w=W, h=H):
        self.w, self.h = w, h
        self.px = [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        if c and 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c


def walls():
    a = Art()
    for cy, row in enumerate(ROWS):
        for cx, col in enumerate(COLS):
            m = EG.meta(OLD[row * 40 + col] & 0x3FF)
            for i, e in enumerate(m):
                if e >> 12 != 8:
                    continue
                t = EG.tile(e & 0x3FF)
                for y in range(8):
                    for x in range(8):
                        v = t[7 - y if e & 0x800 else y][7 - x if e & 0x400 else x]
                        if v:
                            a.put((cx + OVER) * 16 + i % 2 * 8 + x, (ROOF + cy) * 16 + i % 4 // 2 * 8 + y, STONE[KEYS[v - 1]])
    return a


def roofs(look="ember"):
    a, c, cx = Art(), ROOFS[look], W // 2
    st = Stage(a, TOP)
    solid.hip(st, c, cx, -30, cx - 3, 42, cx - 46, 0, 22, 8, cut=5)

    def posts(x, z, f):
        u = abs(x + .5 - cx)
        if z in (44, 43):
            return c["band"][0] if int(u) % 8 < 4 else c["band"][1]
        if int(u) % 16 in (14, 15, 0, 1) or u > 90:
            return c["posts"][0] if int(u + .5) % 16 == 15 and f != "r" else c["posts"][1]
        return c["base"][1] if z > 40 or int(u) % 16 in (2, 7, 8, 13) or z % 5 == 0 else c["base"][2]
    st.block(chamfer(cx - 98, cx + 97, -56, -20, 8), 8, 46, c["posts"][2], posts)
    solid.hip(st, c, cx, -36, 120, 31, 84, 44, 18, 8, cut=4)
    solid.ridge(st, c, cx, -36, 88, 61, 8, 6, 8, 4)
    solid.dragons(st, c, cx, -37, 69, 58, solid.T.DRAGON2)
    return a


def shade(a, r):
    """what the eaves throw on the walls"""
    down = {STONE[k]: STONE[v] for k, v in SHADE.items()}
    for x in range(W):
        ys = [y for y in range(H) if r.px[y][x]]
        for y in range(max(ys) + 1, min(H, max(ys) + 9)) if ys else ():
            if a.px[y][x]:
                a.px[y][x] = down.get(a.px[y][x], a.px[y][x])


def palace(look="ember"):
    """(walls, roofs): two pieces, one palette each"""
    a, r = walls(), roofs(look)
    shade(a, r)
    for y in range(TOP):
        for x in range(W):
            if not (r.px[y][x]):
                a.px[y][x] = None if y < TOP else a.px[y][x]
    for y in range(H):                                        # no wall where a roof covers the whole tile anyway
        for x in range(W):
            if r.px[y][x]:
                a.px[y][x] = None
    return a, r


if __name__ == "__main__":
    import sys
    from PIL import Image
    g = Image.new("RGB", (len(ROOFS) * (CW + 1) * 16, (CH + 1) * 16))
    for y in range(CH + 1):
        for x in range(g.width // 16):
            EG.render_meta(g, 1, x * 16, y * 16)
    for n, look in enumerate(ROOFS):
        a, r = palace(look)
        print(look, "colours", [len({c for q in p.px for c in q if c}) for p in (a, r)], "cells", CW, CH)
        for p in (a, r):
            i = image(p)
            g.paste(i, (n * (CW + 1) * 16 + 8, 0), i)
    g.resize((g.width * 2, g.height * 2), 0).save(sys.argv[1])
