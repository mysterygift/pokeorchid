"""Lance's Gym, Nine Island: the Quiet Walk (S9). The whole hall is painted as one picture and cut into squares, so the pieces always meet.

The stonework is the Tiksi Temple's (dev_scripts/tiksi/temple.py: slabs, courses, steps and columns, already solids seen from above and in front) in
Navel Rock's sandstone. New here, and built the same way: low walls, the hall's own walls seen from above, the carpet, banners and a small obelisk.
The places of things come from dragons.py, which proves the way through.
usage: .venv/bin/python -B dev_scripts/sevii/quiet_walk.py [shot.png]
"""
import re, sys
import kit as K
import dragons as Q
import crag_depth as D2
from PIL import Image
sys.argv, ARGS = sys.argv[:1], sys.argv[1:]
sys.path.insert(0, K.P('dev_scripts', 'tiksi')); import temple as T  # noqa: E402

W, H = 15, 46
STONE = [(0, 0, 0), (248, 240, 216), (232, 216, 184), (208, 192, 152), (184, 164, 124), (148, 128, 96), (112, 92, 72), (76, 60, 52), (48, 36, 40), (168, 144, 108)]
RUG = [(0, 0, 0), (232, 200, 112), (184, 144, 72), (184, 64, 72), (152, 44, 60), (120, 32, 52), (84, 24, 44), (56, 16, 36), (248, 232, 176)]
BLACK = (16, 12, 18)
FACES = {8: (5, 7), 18: (9, 11), 28: (1, 3), 38: (5, 7)}                # the first row of each face of steps, and the steps' columns in the hall
RISE = 11                                                              # how tall a low wall stands


class Hall:
    def __init__(s):
        s.low, s.over, s.hang = ([[None] * (W * 16) for _ in range(H * 16)] for _ in range(3)); s.solid = set(); s.rug = set(); s.walls = set()
        s.cells = [['.'] * W for _ in range(H)]
        for top, rows, _, _ in Q.ROWS:
            for y, r in enumerate(rows):
                for x, v in enumerate(r): s.cells[top + y][x + 1] = v if v in 'WC' else '.'
        for y in (4, 43): s.cells[y][2:4] = 'CC'; s.cells[y][11:13] = 'CC'
        s.paint()

    def put(s, p, x, y, v):
        if 0 <= x < W * 16 and 0 <= y < H * 16: p[y][x] = v

    def dark(s, x, y, n=1):
        if 0 <= x < W * 16 and 0 <= y < H * 16 and s.low[y][x]: v = s.low[y][x]; s.low[y][x] = min(8, v + n) if v < 9 else v

    def paint(s):
        for y in range(H * 16):                                        # floor
            for x in range(16, W * 16 - 16): s.low[y][x] = T.floor(x % 32, y % 32)
        for cy in range(H):
            for cx in (6, 7, 8):
                if 3 <= cy <= 7 or 40 <= cy <= 45: s.rug.add((cx, cy))
        for cx, cy in s.rug:
            for y in range(16):
                for x in range(16):
                    u = (cx - 6) * 16 + x; v = 10 + (6 if u in (0, 47) else 2 if u in (2, 3) else 1 if u == 44 else 2 if u == 45 else 3 if (u + y) % 8 == 0 and (u - y) % 8 == 0 else 4)
                    if u == 1 or u == 46: v = 15
                    s.low[cy * 16 + y][cx * 16 + x] = v
        for x in range(96, 144): s.low[3 * 16][x] = 16
        for top, (a, b) in FACES.items():                              # the faces between the stretches, and the steps in them
            for cy in (top, top + 1):
                for cx in range(1, W - 1):
                    for y in range(16):
                        for x in range(16):
                            X, Y = cx * 16 + x, cy * 16 + y; d = Y - top * 16; on = a + 1 <= cx <= b + 1
                            v = T.steps(X % 16, Y % 16) if on else T.brick(X % 16, Y % 16, d if d < 3 else 16 + (d - 3) % 16 if d > 15 else d)
                            if on and X - (a + 1) * 16 < 2: v = 2 if X % 16 == 0 else 6
                            if on and (b + 2) * 16 - X <= 2: v = 5 if (b + 2) * 16 - X == 1 else 6
                            s.low[Y][X] = v
                    s.solid.add((cx, cy)) if not a + 1 <= cx <= b + 1 else None
            for x in range(16, W * 16 - 16):
                if not (a + 1) * 16 <= x < (b + 2) * 16: [s.dark(x, (top + 2) * 16 + k) for k in range(4)]
        for y in range(48):                                            # the wall at the back: its top, then three courses
            for x in range(W * 16): s.low[y][x] = (1 if y == 0 else 2 if y < 7 else 1 if y == 7 else T.brick(x % 16, y % 16, (y - 8) if y < 24 else 16 + (y - 24) % 16))
        for x in range(16, W * 16 - 16): [s.dark(x, 48 + k) for k in range(5)] if not 96 <= x < 144 else None
        for y in range(H * 16):                                        # the walls at the sides, seen from above: the top of each, its lit edge, and the shadow of the left one
            for k in range(16):
                a = 8 if k < 4 else 7 if k == 4 else 3 if k < 13 else 2 if k < 15 else 6
                b = 1 if k == 0 else 2 if k < 3 else 3 if k < 11 else 5 if k == 11 else 8
                if y % 16 == 15 and 5 <= k < 14: a = 4
                if y % 16 == 15 and 1 <= k < 11: b = 4
                s.low[y][k] = a; s.low[y][(W - 1) * 16 + k] = b
            [s.dark(16 + k, y) for k in range(3)]
        s.low_walls(); s.columns(); s.obelisks(); s.banners()
        for cy in range(H): s.solid |= {(0, cy), (W - 1, cy)}
        for cy in range(3): s.solid |= {(x, cy) for x in range(W)}
        for x in range(112, 128):                                      # the way out: daylight on the last square of carpet
            for y in range(H * 16 - 6, H * 16): s.low[y][x] = 16 if y < H * 16 - 2 else 11

    def low_walls(s):
        at = {(x, y) for y in range(H) for x in range(W) if s.cells[y][x] == 'W'}; s.solid |= at
        plan = {(X, Y) for cx, cy in at for X in range(cx * 16, cx * 16 + 16) for Y in range(cy * 16 + 3, cy * 16 + 16)} | {(X, Y) for cx, cy in at if (cx, cy - 1) in at for X in range(cx * 16, cx * 16 + 16) for Y in range(cy * 16, cy * 16 + 3)}
        for X, Y in plan:                                              # its shadow on the floor, right and down
            for i, j in ((1, 1), (2, 1), (3, 2), (0, 2), (1, 3)):
                if (X + i, Y + j) not in plan and (X + i - 1, Y + j - 1) in plan | {(X, Y)}: s.walls.add((X + i, Y + j))
        for p in s.walls - plan: s.dark(*p)
        def ink(X, Y, v): s.put(s.low if (X // 16, Y // 16) in at else s.over, X, Y, v)
        for X, Y in sorted(plan, key=lambda p: p[1]):
            e = lambda i, j: (X + i, Y + j) not in plan                # noqa: E731
            v = 1 if e(0, -1) or e(-1, 0) else 2 if e(0, -2) or e(-2, 0) else 5 if e(1, 0) else 3
            if not (e(0, -1) or e(0, 1)) and X % 32 == 31 and not e(1, 0): v = 4                       # the joints between the coping stones
            ink(X, Y - RISE, v)
            if e(0, 1):                                                # the front: the coping's edge, then small courses, darker at the foot
                for z in range(RISE):
                    y = Y - z; r = z // 5; j = (X + 8 * (r % 2)) % 16 == 15 or z % 5 == 4
                    ink(X, y, 1 if z == RISE - 1 else 6 if z == RISE - 2 else 8 if z == 0 else 7 if e(1, 0) else 4 if e(-1, 0) else 6 if j else 5)

    def columns(s):
        for cy in range(H):
            for cx in range(W - 1):
                if s.cells[cy][cx] != 'C' or s.cells[cy][cx - 1] == 'C' and cx - 1 in s.cols(cy): continue
                a = T.column(50, False, 3); x0, y0 = cx * 16 - 4, cy * 16 + 17 - a.h
                for i in range(4, 35):
                    for j in range(3, 14):
                        if ((i - 19) / 15) ** 2 + ((j - 9) / 5.5) ** 2 <= 1: s.dark(cx * 16 + i, cy * 16 + j)
                for y in range(a.h):
                    for x in range(a.w):
                        if a.px[y][x] is not None: s.put(s.low if (y0 + y) // 16 >= cy else s.over, x0 + x, y0 + y, a.px[y][x])
                s.solid |= {(cx, cy), (cx + 1, cy)}

    def cols(s, cy):
        """the left squares of a row's columns"""
        o, x = set(), 0
        while x < W:
            if s.cells[cy][x] == 'C': o.add(x); x += 1
            x += 1
        return o

    def obelisks(s):
        im = D2.obelisk().convert('RGBA'); px = im.load(); ramp = [D2.S0, D2.S1, D2.S2, D2.S3, D2.S4, D2.S5, D2.S6]
        for cx, cy in ((5, 44), (9, 44)):
            [s.dark(cx * 16 + i, cy * 16 + j) for i in range(3, 18) for j in range(12, 16)]
            for y in range(32):
                for x in range(16):
                    if px[x, y][3] > 127: v = min(range(7), key=lambda i: sum((a - b) ** 2 for a, b in zip(ramp[i], px[x, y]))); s.put(s.low if y >= 16 else s.over, cx * 16 + x, (cy - 1) * 16 + y, (1, 2, 3, 4, 5, 6, 7)[v])
            s.solid.add((cx, cy))

    def banners(s):
        """cloth hanging flat on the back wall: a gold rod, and a dragon's wing in gold"""
        wing = ['.....##....', '...####....', '.#######...', '..##.####..', '.....##.##.', '....##...#.', '....#......']
        for cx in (5, 9):
            X = cx * 16
            for x in range(-1, 17): s.put(s.hang, X + x, 12, 11); s.put(s.hang, X + x, 13, 12)
            for y in range(14, 42):
                for x in range(1, 15):
                    if y - 34 > 6 - abs(x - 7.5) and y > 33: continue
                    s.put(s.hang, X + x, y, 15 if x in (1, 14) or y == 14 else 12 if x in (2, 13) else 13 if x < 6 else 14)
            for j, r in enumerate(wing):
                for i, v in enumerate(r):
                    if v == '#': s.put(s.hang, X + 3 + i, 19 + j, 11)

    def picture(s, plane, cx, cy):
        im = Image.new('RGBA', (16, 16)); px = im.load(); n = 0
        for y in range(16):
            for x in range(16):
                v = plane[cy * 16 + y][cx * 16 + x]
                if v: n += 1; px[x, y] = ((STONE[v] if v < 10 else RUG[v - 10]) if v else (0, 0, 0)) + (255,)
        return im if n else None


def main():
    s = K.Set('cave', 'quiet_walk', 'general'); s.keep([]); s.metas[:] = s.metas[:1]; s.attrs[:] = s.attrs[:1]; s.palette(7, STONE + [(0, 0, 0)] * 6); s.palette(8, RUG + [(0, 0, 0)] * 7)

    mb = re.findall(r'^\s*(MB_\w+)', re.search(r'enum \{(.*?)\}', K.rd('include/constants/metatile_behaviors.h'), re.S)[1], re.M)
    h = Hall(); seen = {}; out = []
    for cy in range(H):
        for cx in range(W):
            low = s.cut(h.picture(h.low, cx, cy), 8 if (cx, cy) in h.rug else 7); o = h.picture(h.over, cx, cy); g = h.picture(h.hang, cx, cy); assert not (o and g)
            top = s.cut(o, 7) if o else s.cut(g, 8) if g else (0, 0, 0, 0); kind = K.NORMAL if o else K.COVERED; b = mb.index('MB_SOUTH_ARROW_WARP') if (cx, cy) == (7, H - 1) else 0
            k = (low, top, kind, b)
            if k not in seen: s.metas.append(low + top); s.attrs.append(kind | b); seen[k] = 511 + len(s.metas)
            out.append(seen[k] | (0x400 if (cx, cy) in h.solid else 0x3000))
    dark = s.cut(Image.new('RGBA', (16, 16), (0, 0, 0, 255)), 7); s.metas.append(dark + (0, 0, 0, 0)); s.attrs.append(0); VOID = 511 + len(s.metas) | 0x400   # outside the hall: black, as indoors
    s.save(); K.layout('NineIsland_Gym', out, W, 'gTileset_General', 'gTileset_QuietWalk', [VOID] * 4); K.tileset('QuietWalk', 'quiet_walk', note="Lance's Gym (dev_scripts/sevii/quiet_walk.py)")
    print(len(s.tiles), 'tiles,', len(s.metas), 'metatiles')
    for top, rows, _, _ in Q.ROWS:                                     # what the rules say is solid is solid, and the rest isn't
        for y, r in enumerate(rows):
            for x, v in enumerate(r): assert ((x + 1, top + y) in h.solid) == (v in 'WC'), (x + 1, top + y, v)
    Q.check()
    if ARGS: s.draw(out, W, 2).save(ARGS[0])


if __name__ == '__main__': main()
