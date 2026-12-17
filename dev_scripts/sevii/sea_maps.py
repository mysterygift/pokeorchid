"""The four sea routes as they go into the game, and the sea floor under each. phase7.py installs them.

On top: sea_routes.py's drawings, with reefs along the sides that lead nowhere, so that you stop at a rock and not at nothing.
Underneath: a cave under every dark patch. You can only come up below a dark patch, and the checks prove that there's always water above it.
usage: .venv/bin/python -B dev_scripts/sevii/sea_maps.py      (draws mockups/sea_maps.png)
"""
import random
import sea_routes as R
from sea import *
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'corral_gym'))
DARK, LIT, WEED, LITWEED, MOUTH = 0x2A9, 0x216, 0x281, 0x201, 0x22E
NOUP = {0x19, 0x2A}                                                   # behaviours you can't come up from


def reefs(s, side, a, b, seed, spires=6, most=2):
    """a rough line of reefs along one side, from square a to square b. Each is at most one square further out than the last, so there's no way between them"""
    r = random.Random(seed); off = r.choice((0, 1)); n = 0
    s.wall = getattr(s, 'wall', set())
    for y in range(s.h):                                              # whatever sea_routes.py had there makes room
        for x in range(s.w):
            if s.g[y][x] in (0x150, 0x175) and (x, y) not in s.wall and {'up': y, 'down': s.h - 2 - y, 'left': x, 'right': s.w - 2 - x}[side] <= most + 1 and a - 1 <= (x if side in ('up', 'down') else y) < b: stamp(s.g, x, y, [[WATER] * 2] * 2)
    for k in range(a, b, 2):
        off = max(0, min(most, off + r.choice((-1, 0, 0, 1)))) if a < k < b - 2 else min(off, 1) if k > a else 0; n += 1
        for o in (off, 0, 1, 2):
            x, y = {'up': (k, o), 'down': (k, s.h - 2 - o), 'left': (o, k), 'right': (s.w - 2 - o, k)}[side]; x, y = min(x, s.w - 2), min(y, s.h - 2)
            if s.free(x, y): (s.spire if n % spires == spires // 2 else s.reef)((x, y)); s.wall.add((x, y)); break


def plug(s, start, **ok):
    """closes what gaps are left in the reefs, one reef at a time. ok: the squares of each side that may stay open, (first, last)"""
    def leaks():
        seen = s.reach(start); at = lambda side, k: {'up': (k, 0), 'down': (k, s.h - 1), 'left': (0, k), 'right': (s.w - 1, k)}[side]      # noqa: E731
        return [c for side in ('up', 'down', 'left', 'right') for k in range(s.w if side in ('up', 'down') else s.h) for c in [at(side, k)] if c in seen and not ok.get(side, (1, 0))[0] <= k <= ok.get(side, (1, 0))[1]]
    while (now := leaks()):
        best = None
        for y in range(s.h - 1):
            for x in range(s.w - 1):
                if min(x, y, s.w - 2 - x, s.h - 2 - y) > 3 or not s.free(x, y): continue
                was = [r[:] for r in s.g]; s.reef((x, y)); n = len(leaks()); s.g = was
                if n < len(now) and (best is None or n < best[0]): best = n, x, y
        assert best, ('no single reef closes', now[:6]); print('   plugged at', best[1:]); s.reef(best[1:]); s.wall.add(best[1:])


def surface(k):
    s, ways, _ = dict((r[0], r[3]) for r in R.ROUTES)[k]()
    return s, ways


def behaviours():
    g = struct.unpack('<512H', open(os.path.join(ROOT, 'data/tilesets/primary/general/metatile_attributes.bin'), 'rb').read()[:1024]); p = open(os.path.join(ROOT, 'data/tilesets/secondary/underwater/metatile_attributes.bin'), 'rb').read()
    return [v & 255 for v in g], [v & 255 for v in struct.unpack('<%dH' % (len(p) // 2), p)]


GEN, UND = behaviours()


def cells(s):
    """whole block values: sand and wading water at 3, the sea at 1, rock shut"""
    out = []
    for r in s.g:
        for v in r:
            b = GEN[v]; out.append(v | (3 << 12 if v == SAND or b == 0x17 else 1 << 12 if b in (0x15, 0x12) and v not in CLIFF else 1 << 10))
    return out


# ---------------------------------------------------------------- the sea floor
ROCKS = {"": (0x213, 0x213), "S": (0x284, 0x21B), "N": (0x27C, 0x20B), "E": (0x28D, 0x211), "W": (0x28E, 0x210), "NE": (0x27E, 0x20C), "NW": (0x27D, 0x20A), "SW": (0x285, 0x21A), "SE": (0x286, 0x21C)}
INNER = {(1, 1): 0x206, (-1, 1): 0x207, (1, -1): 0x223, (-1, -1): 0x222}


def way(r, *pts):
    """a tunnel r squares to each side, along a line of points"""
    c = set()
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        n = max(abs(x1 - x0), abs(y1 - y0)) * 2 or 1
        for i in range(n + 1): c |= oval(x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n, r, r * .8)
    return c


def under(s, rooms, weeds=()):
    """the floor under s. rooms: the squares you can swim. Those below a dark patch are lit, and you can come up there"""
    w, h = s.w, s.h; f = {c for c in rooms | ring(s.deep) if 1 <= c[0] < w - 1 and 1 <= c[1] < h - 1}
    while True:                                                       # a wall one square thick has no piece: open it
        thin = {(x, y) for y in range(h) for x in range(w) if (x, y) not in f and ((x - 1, y) in f and (x + 1, y) in f or (x, y - 1) in f and (x, y + 1) in f)}        # (and so is a lump sticking out)
        if not thin: break
        f |= thin
    g = [[0] * w for _ in range(h)]
    for y in range(h):
        for x in range(w):
            if (x, y) in f: g[y][x] = (LITWEED if (x, y) in weeds else LIT) if (x, y) in s.deep else WEED if (x, y) in weeds else DARK; continue
            side = ''.join(k for k, i, j in (('N', 0, -1), ('S', 0, 1), ('E', 1, 0), ('W', -1, 0)) if (x + i, y + j) in f)
            near = [(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1) if (x + i, y + j) in f]
            g[y][x] = ROCKS[side][0 if any(c not in s.deep for c in near) else 1] if side else next((m for (i, j), m in INNER.items() if (x + i, y + j) in f), 0x213)
    return g, f


def under_cells(g, f): return [v | (3 << 12 if (x, y) in f else 1 << 10) for y, r in enumerate(g) for x, v in enumerate(r)]


def route_a():
    s, ways = surface('A'); reefs(s, 'up', 0, 40, 5); reefs(s, 'down', 0, 40, 11, most=1); plug(s, ways[0], left=(0, 16), right=(0, 16))
    rooms = way(2.2, (8, 12), (13, 11), (18, 13), (24, 11), (31, 12)) | oval(18, 6, 4.5, 2.4) | way(1.4, (18, 6), (19, 12)) | way(1.5, (31, 12), (35, 8)) | oval(35, 6.5, 2, 2)
    weeds = oval(17, 12.5, 3, 1.5) | oval(24, 11, 1.6, 1.2) | oval(16, 6, 2, 1.4) | oval(30, 11.5, 1.5, 1)
    return s, ways, under(s, rooms, weeds)


def route_b():
    s, ways = surface('B'); reefs(s, 'left', 0, 22, 3); reefs(s, 'down', 3, 36, 8); plug(s, ways[0], up=(0, 35), right=(12, 21))
    rooms = way(1.9, (4, 6), (7, 10), (10, 13), (15, 12), (20, 18)) | way(1.4, (15, 12), (19, 7), (25, 6)) | oval(26, 6, 3.2, 2.2) | way(1.4, (20, 18), (28, 17)) | oval(29.5, 17, 2.5, 1.8)
    weeds = oval(10, 12.5, 2.2, 1.6) | oval(26, 6, 1.8, 1.2) | oval(19, 16.5, 1.5, 1)
    return s, ways, under(s, rooms, weeds)


def route_c():
    s, ways = surface('C'); reefs(s, 'left', 0, 24, 2); reefs(s, 'down', 2, 40, 21); plug(s, ways[0], up=(0, 39), right=(6, 23))
    rooms = way(2, (6, 8), (12, 7), (18, 9), (24, 10)) | way(1.7, (24, 10), (30, 14), (34, 19)) | way(1.5, (6, 8), (7, 14), (12, 18), (20, 20), (27, 20), (34, 19)) | oval(14, 15.5, 4, 3) | way(1.4, (14, 15), (18, 9)) | oval(33, 8, 3, 2.2) | way(1.4, (24, 10), (33, 8))
    weeds = oval(13, 15, 2.6, 2) | oval(30, 13.5, 1.6, 1.4) | oval(22, 20, 2.4, 1) | oval(12, 7, 1.8, 1.2)
    return s, ways, under(s, rooms, weeds)


def route_d():
    """Soval Trench. The floor is Hoenn's Route 127, as it was, with a cave mouth at the top of the chasm"""
    s, ways = surface('D'); reefs(s, 'up', 0, 40, 4, most=1); reefs(s, 'left', 14, 54, 9); reefs(s, 'right', 8, 54, 14); reefs(s, 'down', 3, 40, 17, most=1); plug(s, ways[0], left=(0, 13), right=(0, 7))
    g, f = R.seabed()
    return s, ways, (g, f)


ROUTES = dict(A=route_a, B=route_b, C=route_c, D=route_d)


def check(name, s, ways, g, f, at):
    seen = s.reach(ways[0]); assert ways[1] in seen, 'no way through'
    up = {(x, y) for x, y in f if UND[g[y][x] - 512] not in NOUP}
    assert all((x, y) in seen and GEN[s.g[y][x]] in (0x15, 0x12) for x, y in up), [c for c in up if c not in seen][:5]
    if name == 'D': print('   floor with no water above:', sorted(c for c in f if c not in s.deep)[:12])
    assert s.deep <= f, 'a dark patch with rock under it'
    got = set(s.deep); q = list(got)
    while q:
        x, y = q.pop()
        for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if c in f and c not in got: got.add(c); q.append(c)
    lost = f - got; print(name, f'{s.w}x{s.h}', len(f), 'squares of floor,', len(up), 'to come up from,', len(lost), 'cut off'); assert not lost, sorted(lost)[:8]
    edge = {'left': [y for y in range(s.h) if (0, y) in seen], 'right': [y for y in range(s.h) if (s.w - 1, y) in seen], 'up': [x for x in range(s.w) if (x, 0) in seen], 'down': [x for x in range(s.w) if (x, s.h - 1) in seen]}
    print('   open to the edge:', {k: (v[0], v[-1]) if len(v) == v[-1] - v[0] + 1 else v for k, v in edge.items() if v})


if __name__ == '__main__':
    T, U = Tiles('sevii_islands'), Tiles('underwater'); ims = []
    for k in ROUTES:
        s, ways, (g, f) = ROUTES[k](); check(k, s, ways, g, f, None); ims += [draw(s.g, T).convert('RGB'), draw(g, U).convert('RGB')]
    o = Image.new('RGB', (1310, sum(max(a.height, b.height) + 20 for a, b in zip(ims[::2], ims[1::2]))), BG); y = 0
    for a, b in zip(ims[::2], ims[1::2]): o.paste(a, (0, y)); o.paste(b, (660, y)); y += a.height + 20
    o.save(os.path.join(OUT, 'sea_maps.png'))
