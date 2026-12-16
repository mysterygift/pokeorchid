"""Route 402 as in its picked mockup, and Mt. Drake's South Face above it: the first piece of the harsher north (Tiksi phase 2).

Both are one height map, so the cliffs meet across the join: rows 0 to S-1 are the South Face, the rest is Route 402 exactly as mock_route.py draws it.

usage: .venv/bin/python -B dev_scripts/tiksi/maps.py              draws dev_scripts/tiksi/mockups/{route402,south_face}.png from the new tilesets
       .venv/bin/python -B dev_scripts/tiksi/maps.py --install    writes the two layouts. It stops if either was edited since it was last written.
"""
import collections, hashlib, json, random, struct, sys
import mock_route as R
from mock_route import C, M, P, GRASS, W, N, os
from tk import ROOT, OUT, person
from tileset import Set, NORTH, STONES
from PIL import Image

S = 40                                                # height of the South Face
H402 = 56
H = S + H402


def jag(seed, flat=()):
    r = random.Random(seed); o = []
    while len(o) < W: o += [r.choice((-1, -1, 0, 0, 1))] * r.randint(2, 4)
    return [0 if any(a <= x <= b for a, b in flat) else v for x, v in enumerate(o[:W])]


def edge(seed, flat, n, *steps):
    """n levels, one row of rock each, sharing one broken edge"""
    b, j = P(*steps), jag(seed, flat)
    return [[N if b[x] == N else b[x] + j[x] - k for x in range(W)] for k in range(n)]


# (x0, x1, top row, bottom row) of each stair
UP1, UP2, UP3, DOWN = (18, 19, 32, 34), (21, 22, 25, 28), (31, 32, 13, 15), (10, 11, 13, 15)
CAVE = (4, 15)


def build():
    old = R.build()
    # Route 402's own edges, carried down; None where a level doesn't come that far south
    low = [[S + max(y for y in range(H402) if old.h[y][x] >= k) if old.h[0][x] >= k else None for x in range(W)] for k in range(1, 15)]
    top = []
    top += edge(2, ((17, 20), (0, 13), (25, 39)), 3, (0, 34))                         # 9-11: the gorge floor steps up once
    top += edge(4, ((20, 23), (0, 13), (25, 39)), 3, (0, 28))                         # 12-14: its north wall ...
    top += edge(4, ((8, 10), (20, 23)), 1, (0, 35), (3, 33), (6, 30), (10, 25), (24, 25), (28, 28), (31, 32), (35, 34), (38, 36))   # 15: ... and the sand above it
    spur = ((0, 13, 15), (14, 21, 25), (22, 39, 15))
    b = [next(v for a, z, v in spur if a <= x <= z) for x in range(W)]
    j = jag(6, ((2, 6), (9, 21), (30, 33)))
    top += [[b[x] + j[x] - k for x in range(W)] for k in range(3)]                    # 16-18: the high shelf, and a spur that cuts the sand in two
    top += edge(7, ((14, 21),), 3, (0, 8), (6, 6), (12, 7), (24, 9), (30, 7), (36, 9))   # 19-21
    top += edge(9, (), 2, (0, 4), (9, 2), (14, 1), (20, 4), (27, 3), (33, 5))          # 22-23: up to the mountain
    for k, x, y in ((9, 17, 38), (10, 16, 37), (9, 21, 37), (10, 22, 36), (14, 27, 36), (14, 28, 36), (14, 29, 37)): low[k - 1][x] = y   # teeth in the gorge
    lv = [[top[k - 9][x] if b is None else b for x, b in enumerate(low[k - 1])] for k in range(1, 15)]
    lv += top[6:]
    for k, y in ((16, 33), (19, 12)):                                                 # a bank one step up closes the sand's outer edges: the border is bare rock
        lv[k - 1][0] = max(lv[k - 1][0], y); lv[k - 1][W - 1] = max(lv[k - 1][W - 1], y + (2 if k == 16 else 0))
    m = M(H, lv, [[GRASS] * W for _ in range(H)])
    # Route 402's own ground, water and falls
    R.dress(old)
    for (x, y), t in old.surf.items(): m.surf[x, y + S] = t
    for a, b_, c, d, f in old.falls: m.falls.append((a, b_, c + S, d + S, f))
    for (x, y), v in old.over.items(): m.over[x, y + S] = v
    for y in range(S):
        for x in range(W):
            if 15 <= m.h[y][x] <= 18 and m.kind(x, y) != 'c': m.surf[x, y] = 'g'      # drawn as sand; bare rock again above
    for s in (UP1, UP2, UP3, DOWN): C.stairs(m, *s)
    x, y = CAVE; m.over[x, y - 1] = 0x9F; m.over[x, y] = 0xA7
    return m, old


SCRUB = ((25, 20), (26, 20), (26, 21), (35, 23), (36, 23), (36, 24), (29, 24), (30, 24), (2, 21), (3, 21), (3, 22), (4, 27), (5, 27), (5, 28), (34, 11), (35, 11), (24, 11), (25, 11), (12, 10), (13, 10),
         (36, 18), (37, 18), (27, 17), (7, 18), (8, 18), (33, 28), (34, 28), (34, 29), (8, 23), (9, 23), (1, 30), (2, 30))
ROCKS = ((24, 23), (33, 20), (38, 21), (28, 18), (1, 18), (12, 20), (7, 21), (3, 25), (28, 11), (19, 9), (37, 12), (3, 9), (16, 30), (23, 30), (20, 37), (30, 26), (37, 30))
SIGNS = ((23, 23), (20, 52 + S))                       # the two maps' signs; their events are in each map.json
STAND = ((7, 17), (2, 17))                            # carved stones each side of the cave


def dress(m):
    for x, y in SCRUB:
        if m.kind(x, y) == 'g' and (x, y) not in m.over: m.over[x, y] = 0x0D
        else: print('no scrub', x, y, m.kind(x, y))
    for x, y in ROCKS:
        if (x, y) in m.over or m.kind(x, y) == 'c': print('no rock', x, y); continue
        m.over[x, y] = 0xE0 if m.kind(x, y) == 'g' else 0xE1
    return m


def grid():
    m, old = build(); dress(m); g = m.build()
    ref = old.build()
    diff = [(x, y) for y in range(H402) for x in range(W) if g[y + S][x] != ref[y][x]]
    for y in range(S):
        for x in range(W): g[y][x] = NORTH.get(g[y][x], g[y][x])
    g[H - 1][18], g[H - 1][19] = 0x120, 0x122                # the path runs on into Route 401
    for x, y in SIGNS:
        if m.kind(x, y) != 'g' or (x, y) in m.over: print('sign off its ground', x, y)
        g[y][x] = NORTH[3] if y < S else 3
    stones = [(x, y, 's') for x, y in STAND] + [(x, y + S, 'r') for x, y in ((17, 11), (22, 11), (17, 7), (22, 7))]
    for x, y, t in stones:
        for j, v in ((-1, STONES[t][0]), (0, STONES[t][1])):
            if m.kind(x, y + j) != {'s': 'g', 'r': 'r'}[t]: print('stone off its ground', x, y + j, m.kind(x, y + j))
            g[y + j][x] = v
    for y in range(H - 1):
        for x in range(W - 1):
            for a, b in ((x + 1, y), (x, y + 1)):
                if {m.kind(x, y), m.kind(a, b)} == {'r', 'g'} and y < S: print('sand meets bare rock', x, y)
    return m, g, diff


def draw(g, s=None):
    s = s or Set(); o = Image.new('RGB', (len(g[0]) * 16, len(g) * 16))
    for y, r in enumerate(g):
        for x, v in enumerate(r): o.paste(s.img(v & 1023), (x * 16, y * 16))
    return o


# ---- collision, height and installing ------------------------------------------------------------------------------------------------------
SOLID, LAND, WET, DOOR = (1, 0), (0, 3), (0, 1), (0, 0)
TREES = {0x1D4, 0x1D5, 0x1DC, 0x1DD, 0x1E4, 0x1E5}
BACK = {v: k for k, v in NORTH.items()}
SWIM = (0x10, 0x11, 0x12, 0x13, 0x15)                 # water behaviours, the falls included
START = (18, H - 1)                                   # Route 402's path, where it leaves for Route 401


def passable(m, g):
    """[(collision, height)] per cell, and every cell the player can reach with Surf and Waterfall. Flat ground out of reach is solid."""
    at = Set().at; c = [[None] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            v = g[y][x]; b = BACK.get(v, v)
            if v in (0x201, 0x203, 0x205) or b in TREES or b in (3, 0xE0, 0xE1, 0x150, 0x151, 0x158, 0x159, 0x175, 0x176, 0x17D, 0x17E): c[y][x] = SOLID
            elif b == 0xA7: c[y][x] = DOOR
            elif at[v] & 0xff in SWIM: c[y][x] = WET
            elif m.kind(x, y) == 'c' and b not in (0xAF, 0xCF): c[y][x] = SOLID
            else: c[y][x] = LAND
    seen, q = {START}, collections.deque([START])
    while q:
        x, y = q.popleft()
        for i, j in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= i < W and 0 <= j < H and (i, j) not in seen and c[j][i][0] == 0: seen.add((i, j)); q.append((i, j))
    for y in range(H):
        for x in range(W):
            if c[y][x] == LAND and (x, y) not in seen: c[y][x] = SOLID
    return c, seen


LOG = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'installed_maps.json')
PLACEHOLDER = {'Route402': '8769bbcd07cf29c55862019648d8c4b0a37f0b6b', 'MtDrake_SouthFace': '39fb568a68280790b9b06208f4499c73ecbf9183'}   # what the two maps were before phase 2


def install(g, c):
    had = {**PLACEHOLDER, **(json.load(open(LOG)) if os.path.exists(LOG) else {})}
    p = os.path.join(ROOT, 'data', 'layouts', 'layouts.json'); L = json.load(open(p)); h = lambda b: hashlib.sha1(b).hexdigest(); out = {}
    for name, lid, y0, y1 in (('Route402', 'LAYOUT_ROUTE402', S, H), ('MtDrake_SouthFace', 'LAYOUT_MT_DRAKE_SOUTH_FACE', 0, S)):
        l = next(l for l in L['layouts'] if l.get('id') == lid); f = os.path.join(ROOT, l['blockdata_filepath'])
        new = b''.join(struct.pack('<H', g[y][x] | c[y][x][0] << 10 | c[y][x][1] << 12) for y in range(y0, y1) for x in range(W))
        if h(open(f, 'rb').read()) not in (had[name], h(new)): sys.exit(name + ' was edited since it was last written, so nothing was changed')
        out[name] = (f, new); l['width'], l['height'] = W, y1 - y0
    for name, (f, new) in out.items(): open(f, 'wb').write(new)
    open(p, 'w').write(json.dumps(L, indent=2, ensure_ascii=False) + '\n')
    json.dump({n: h(b) for n, (f, b) in out.items()}, open(LOG, 'w'), indent=1); print('installed', *out)


if __name__ == '__main__':
    m, g, diff = grid()
    print('warnings', [w for w in sorted(set(m.warn), key=str) if w[0] != 'clamp']); print('Route 402 cells that differ from the mockup:', diff)
    im = draw(g); im.crop((0, 0, W * 16, S * 16)).save(OUT + '/south_face.png'); im.crop((0, S * 16, W * 16, H * 16)).save(OUT + '/route402.png')
    c, seen = passable(m, g); print('reachable', len(seen), 'cave', (CAVE[0], CAVE[1]) in seen)
    if '--install' in sys.argv: install(g, c)
