"""The harsher half of Tiksi: Mt. Drake's West and North Faces (phase 5), drawn as one height map so their cliffs meet, and from phase 6 on the routes round them.

The same shelves as south.py, with sand for ground and no drawn road: the rocks show the way. `clear` keeps that way free of stones.

usage: .venv/bin/python -B dev_scripts/tiksi/north.py [--install] <name>     faces
"""
import collections, hashlib, json, random, struct, sys
from south import *
import south as S0
from south import SWIM as WET
TIKSI_HOLD = 0x206


class Harsh(Land):
    def __init__(s, w, h, shelves, seed, flat, tall=None, grass=lambda x, y: False):
        super().__init__(w, h, shelves, seed, flat, tall); s.holds, s.cave, s.grassy = set(), [], grass

    def clear(s, *pts):
        """the way through, two squares wide. It climbs a cliff by a stair"""
        s.way(*pts)

    def climb(s, x, y):
        """handholds up the cliff whose foot is on row y"""
        while s.kind(x, y) == 'c': s.holds.add((x, y)); y -= 1

    def mouth(s, x, y):
        """a cave; (x, y) is the doorway, in the cliff's lowest row"""
        if s.kind(x, y) != 'c' or s.kind(x, y + 1) != 'g' or s.kind(x, y - 1) != 'c': s.warn.append(('no cliff for a cave', x, y, s.kind(x, y), s.kind(x, y + 1)))
        s.over[x, y - 1] = 0x9F; s.over[x, y] = 0xA7; s.cave.append((x, y))

    def stone(s, x, y):
        k = 'g' if s.grassy(x, y) else 's'
        for j in (0, 1): s.over[x, y - 1 + j] = STONES[k][j]
        s.solid.add((x, y))

    def rim(s, left=True, right=True, bottom=True, top=False):
        """low bare rock along the outer edges wherever the ground would run off the map"""
        for y in range(s.h):
            for x, v in ((0, 0x72),) * left + ((s.w - 1, 0x70),) * right:
                if s.kind(x, y) == 'g' and s.inside(x, y) and (x, y) not in s.over: s.over[x, y] = v if y < s.h - 2 or not bottom else 0x71; s.solid.add((x, y))
        if top:                                                                              # the foot of a cliff that goes on up past the map
            for x in range(s.w):
                if s.kind(x, 0) == 'g' and (x, 0) not in s.over: s.over[x, 0] = 0x79; s.solid.add((x, 0))
        if bottom:
            for x in range(s.w):
                for y in (s.h - 2, s.h - 1):
                    if s.kind(x, y) == 'g' and (x, y) not in s.over: s.over[x, y] = 0x69 if y == s.h - 2 else 0x71; s.solid.add((x, y))

    def build(s):
        s.warn += [w for w in s.m.warn if w[0] != 'clamp']; s.m.warn = []
        s.m.over = {c: v for c, v in s.over.items() if v != 'rock'}; g = s.m.build()
        for (x, y), v in s.over.items():
            if v == 'rock': g[y][x] = 0xE0
        for y in range(s.h):
            for x in range(s.w):
                if g[y][x] < 512 and not s.grassy(x, y): g[y][x] = NORTH.get(g[y][x], g[y][x])
        for x, y in s.holds: g[y][x] = TIKSI_HOLD
        return g

    def cells(s, g, starts, extra_solid=()):
        at = (getattr(s, "sees", None) or Set()).at; s.solid |= set(extra_solid); ends = {(x + d, y) for (x, y), v in s.over.items() if v in (BRIDGE[0], BRIDGE[2]) for d in [-1 if v == BRIDGE[0] else 1]}
        def cell(x, y):
            v = g[y][x]
            if at[v] & 255 == 0x60: return (0, 0)                                            # a door, or a cave
            if (x, y) in s.solid or (x, y) in s.holds: return (1, 0)
            if v in BRIDGE: return (0, 15 if v == BRIDGE[1] else 4)
            if v == 0xA7 or (x, y) in ends: return (0, 0)
            if at[v] & 255 in WET: return (0, 1)
            return (1, 0) if s.kind(x, y) == 'c' and s.over.get((x, y)) not in (0xAF, 0xCF) else (0, 3)
        c = [[cell(x, y) for x in range(s.w)] for y in range(s.h)]
        seen = s.flood(c, starts, True, True)
        for y in range(s.h):
            for x in range(s.w):
                if c[y][x] == (0, 3) and (x, y) not in seen: c[y][x] = (1, 0)
        return c

    def flood(s, c, starts, swim=False, climb=False):
        seen, q = set(starts), collections.deque(starts)
        while q:
            x, y = q.popleft()
            for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                a, b = x + i, y + j
                while climb and (a, b) in s.holds: a, b = a + i, b + j
                if s.inside(a, b) and (a, b) not in seen and c[b][a][0] == 0 and (swim or c[b][a][1] != 1): seen.add((a, b)); q.append((a, b))
        return seen


def scatter(L, box, n, seed, what=('rock', 'scrub', 'scrub', 'scrub2', 'rock', 'mesa')):
    """stones, thorn scrub and outcrops over open ground, off the way through (L.road) and never where they'd close a gap"""
    r = random.Random(seed); x0, y0, x1, y1 = box; near = lambda x, y, d=1: any((x + i, y + j) in L.road for i in range(-d, d + 1) for j in range(-d, d + 1))
    for _ in range(n * 12):
        if n <= 0: return
        x, y, k = r.randint(x0, x1), r.randint(y0, y1), r.choice(what)
        if not L.free(x, y) or (x, y) in L.keep: continue
        if k == 'mesa':
            w, h = r.choice((3, 3, 4)), r.choice((2, 3))
            if all(L.free(x + i, y + j) and not near(x + i, y + j) for i in range(-1, w + 1) for j in range(-1, h + 1)): L.mesa(x, y, w, h); n -= 1
        elif k == 'rock':
            if not near(x, y) and all(L.free(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1)): L.over[x, y] = 0xE0; L.solid.add((x, y)); n -= 1
        else:
            for i, j in ((0, 0), (1, 0)) + (((1, 1), (2, 1)) if k == 'scrub2' else ()):
                if L.free(x + i, y + j) and (x + i, y + j) not in L.keep: L.over[x + i, y + j] = 0x0D
            n -= 1


def faces():
    """West Face: columns 0-29, all 36 rows. North Face: columns 30-59, rows 0-29. Between them only the top shelf joins up, and climbing is the only way onto it"""
    a = ((0, 27), (3, 24), (10, 21), (13, 29), (17, 27), (24, 25), (25, 35), (38, 24), (43, 22), (52, 19), (56, 27))
    b = ((0, 17), (4, 12), (7, 13), (16, 12), (19, 14), (25, 16), (26, 31), (36, 15), (40, 12), (49, 11), (53, 9), (57, 17))
    c = ((0, 8), (3, 5), (8, 3), (11, N), (18, 5), (24, 6), (29, 22), (33, 9), (36, 7), (39, 3), (41, N), (50, 2), (54, 3))
    d = ((0, N), (18, 0), (40, N))                                                           # one row of rock behind the top shelf: Base Camp is above it
    r = random.Random(8); jag = [r.choice((0, 1, 1, 2)) for _ in range(40)]
    L = Harsh(60, 36, (a, b, c, d), 33, (((2, 9), (16, 24), (36, 42), (44, 52)), ((6, 15), (19, 25), (40, 49)), ((19, 23), (32, 37)), ((0, 59),)), (3, 3, 3, 1))
    L.grassy = lambda x, y: y < 16 and L.m.h[y][x] >= 6 and x >= 27 + jag[y // 2]                       # near Base Camp only the main tileset's ground can be used
    L.clear((14, 0), (14, 6), (10, 6), (10, 17), (4, 17), (4, 30), (10, 30), (10, 32), (18, 32), (18, 31), (20, 31), (20, 28)); L.clear((10, 17), (22, 17), (22, 15))
    L.clear((44, 0), (44, 16), (47, 16), (47, 25), (38, 25))
    L.mouth(20, L.edge[0][20]); L.mouth(22, L.edge[1][22]); L.mouth(38, L.edge[0][38])
    L.climb(21, L.edge[2][21]); L.climb(34, L.edge[2][34])                        # low enough that Base Camp, which has another tileset, can't see them
    for x, y in ((22, 29), (49, 17)):
        if L.free(x, y): L.over[x, y] = 3; L.solid.add((x, y))
        else: L.warn.append(('no room for a sign', x, y))
    L.keep |= {(x, y) for x in range(18, 24) for y in range(28, 31)} | {(x, 17) for x in range(8, 14)} | {(x, 27) for x in range(5, 11)} | {(x, 26) for x in range(46, 54)}
    L.rim()
    for x in range(30, 60):                                                                  # the ridge behind the South Face is the North Face's lower edge
        for y, v in ((28, 0x69), (29, 0x71)):
            if L.kind(x, y) == 'g': L.over[x, y] = v; L.solid.add((x, y))
    L.over[59, 28] = L.over[59, 29] = 0x71
    scatter(L, (1, 0, 28, 33), 24, 3); scatter(L, (31, 0, 58, 27), 20, 4)
    return L


SPLIT = {'faces': (('MtDrake_WestFace', 0, 0, 30, 36), ('MtDrake_NorthFace', 30, 0, 30, 30))}
START = {'faces': ((14, 0), (44, 0))}


def result(name):
    L = globals()[name](); g = L.build(); return L, g, L.cells(g, START[name])


def install(name):
    from cavern import write_map
    L, g, c = result(name)
    if L.warn: sys.exit(str(L.warn))
    for m, x0, y0, w, h in SPLIT[name]: write_map(m, [r[x0:x0 + w] for r in g[y0:y0 + h]], [r[x0:x0 + w] for r in c[y0:y0 + h]])


if __name__ == '__main__':
    if '--install' in sys.argv: install(sys.argv[-1])
    else:
        L, g, c = result('faces'); print(L.warn, L.cave, 'holds', sorted(L.holds)); im = draw(g).convert('RGB'); foot = L.flood(c, [(14, 0)]); up = L.flood(c, [(14, 0)], climb=True); camp = L.flood(c, [(44, 0)])
        print('west on foot', len(foot), [d in foot for d in L.cave], 'camp', [d in camp for d in L.cave], 'joined by climbing', (44, 0) in up, 'without', (44, 0) in foot)
        if '--walk' in sys.argv:
            q = ImageDraw.Draw(im, 'RGBA')
            for y in range(L.h):
                for x in range(L.w):
                    if c[y][x][0]: q.rectangle((x * 16, y * 16, x * 16 + 15, y * 16 + 15), fill=(255, 0, 0, 70))
        im.save(sys.argv[1])
