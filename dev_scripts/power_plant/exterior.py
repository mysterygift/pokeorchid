"""The Power Plant's outdoor map, laid out with the installed metatiles and the new pieces in art.py. A drawing plus a walking check:
nothing here writes to data/. usage: .venv/bin/python -B exterior.py OUT_DIR"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "senoko_gym"), os.path.join(HERE, "..", "tile_depth")]
import kit as gym                      # the Gym's kit: people, Pokemon
import turbines2 as t2
import ppkit as K
import art
gym.PAL.update(K.PEOPLE_PAL)
from PIL import Image, ImageDraw

W, H, T = 76, 64, 16
G, TAR, QUAY, SEA, SAND, COB, TALL = "gtqsbcw"
g = [[G] * W for _ in range(H)]
solid = [[False] * W for _ in range(H)]
tag = {}                               # cells with a meaning: gate name, beam, ladder ...


def fill(x0, y0, x1, y1, k):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if 0 <= x < W and 0 <= y < H: g[y][x] = k


# ------------------------------------------------------------------ the land
fill(0, 46, W, H, SEA)
fill(72, 27, W, H, SEA)
fill(0, 34, 1, H, SEA)
# headland, south west
fill(2, 34, 19, 51, G)
fill(2, 52, 16, 54, SAND); fill(2, 48, 4, 54, SAND); fill(5, 51, 12, 51, SAND); fill(0, 46, 1, H, SEA); fill(17, 50, 19, 54, SEA)
fill(2, 54, 2, 54, SEA); fill(13, 54, 16, 54, SEA)
fill(6, 28, 7, 51, SAND); fill(8, 50, 12, 51, SAND)            # a sandy track from the gate, past the turbine, to the beach
fill(20, 36, 22, 45, G)
# forecourt, tank farm, quay, switchyard, main court
fill(31, 10, 46, 19, TAR); fill(33, 6, 35, 9, COB)
fill(3, 11, 21, 23, TAR); fill(22, 14, 30, 16, TAR)
fill(24, 22, 50, 40, TAR); fill(24, 40, 50, 45, QUAY); fill(33, 20, 36, 22, TAR)
fill(52, 33, 69, 41, TAR); fill(59, 23, 62, 33, TAR)
fill(51, 15, 73, 21, TAR); fill(47, 16, 50, 18, TAR); fill(53, 13, 69, 14, TAR); fill(52, 31, 54, 33, TAR)
# cooling basin with its concrete rim, and the island in it
fill(9, 24, 21, 33, QUAY); fill(8, 25, 20, 32, SEA); fill(2, 24, 7, 33, G); 
fill(2, 25, 7, 32, G); fill(8, 24, 8, 33, QUAY)
fill(9, 25, 20, 32, SEA); fill(13, 28, 15, 29, QUAY)
# mole, east headland
fill(27, 46, 30, 57, QUAY); fill(31, 46, 33, 60, SEA)
fill(51, 42, 70, 45, G); fill(57, 45, 70, 59, G); fill(70, 42, 71, 59, SEA); fill(66, 58, 70, 59, SEA); fill(57, 56, 58, 59, SEA); fill(57, 59, 70, 59, SEA)
fill(70, 27, 71, 41, G); fill(71, 30, 71, 41, SEA)
fill(61, 42, 62, 57, SAND); 
PALEG = set()                          # cells of paler, shorter grass, in broken shapes: (x, y, rows)
for x0, y0, rows in ((24, 17, ("##", "###", "##")), (3, 28, (".##", "###", "##.")), (9, 37, ("###.", "####", ".##.")), (14, 41, (".###", "###.")), (64, 45, ("##..", "####", ".###")), (57, 51, (".##", "###", "##.")),
                     (51, 8, (".##", "###", "###", ".##")), (28, 10, ("##.", "###", ".##")), (67, 52, ("##.", "###", ".##"))):
    PALEG |= {(x0 + i, y0 + j) for j, q in enumerate(rows) for i, ch in enumerate(q) if ch == "#" and g[y0 + j][x0 + i] == G}

new_art = []
ground = {}                            # for install_outside.py: what each cell is made of, before anything stands on it
clean = [None]                         # the ground without decals
decals = []
# ------------------------------------------------------------------ drawing the ground
img = Image.new("RGB", (W * T, H * T))
used = set()


def at(x, y):
    return g[min(max(y, 0), H - 1)][min(max(x, 0), W - 1)]


def put(x, y, sec, m):
    used.add((sec, m)); img.paste(K.tile_img(sec, m), (x * T, y * T)); ground[x, y] = [(sec, m)] * 4
    if clean[0]: clean[0].paste(K.tile_img(sec, m), (x * T, y * T))


def nine(x, y, same, ids, inner):
    """ids: 3 x 3 for an outside edge; inner: the four inside corners nw ne sw se"""
    n, s, w, e = same(x, y - 1), same(x, y + 1), same(x - 1, y), same(x + 1, y)
    r = 0 if not n else 2 if not s else 1
    c = 0 if not w else 2 if not e else 1
    if r == 1 and c == 1:
        for (i, j), m in zip(((-1, -1), (1, -1), (-1, 1), (1, 1)), inner):
            if m and not same(x + i, y + j): return m
    return ids[r * 3 + c]


water = lambda x, y: at(x, y) == SEA
TO_G = [280, 281, 282, 288, 289, 290, 296, 297, 298]; TO_SEA = [283, 284, 285, 291, 292, 293, 299, 300, 301]
PALE9 = [464, 465, 466, 472, 473, 474, 480, 481, 482]


def quarters(x, y, kind=None):
    """a cell put together from quarters of the tileset's own edges, so sand can meet grass on one side and the sea on the other"""
    same = (lambda i, j: at(i, j) in (SAND, TAR, QUAY)) if kind is None else (lambda i, j: (i, j) in kind)
    made = []; im = Image.new("RGB", (T, T)); n, s_, w, e = same(x, y - 1), same(x, y + 1), same(x - 1, y), same(x + 1, y)
    for qy in (0, 1):
        for qx in (0, 1):
            r = 2 * qy if not n and not s_ else 0 if not n else 2 if not s_ else 1; c = 2 * qx if not w and not e else 0 if not w else 2 if not e else 1
            vs, hs = r != 1 and water(x, y + r - 1), c != 1 and water(x + c - 1, y)
            if r != 1 and c != 1 and vs != hs:                       # grass one way, sea the other: each half keeps to its own edge
                if qx * 2 == c: r, vs = 1, False
                else: c, hs = 1, False
            m = (PALE9 if kind is not None else TO_SEA if vs or hs else TO_G)[r * 3 + c]
            used.add(("TosaPort", m)); made.append(("TosaPort", m)); b8 = (qx * 8, qy * 8, qx * 8 + 8, qy * 8 + 8); im.paste(K.tile_img("TosaPort", m).crop(b8), b8[:2])
    img.paste(im, (x * T, y * T)); ground[x, y] = made


land = lambda x, y: at(x, y) in (G, TALL, COB)
for y in range(H):
    for x in range(W):
        k = at(x, y)
        if k == G:
            m = 1
            if water(x, y - 1): m = 212
            quarters(x, y, PALEG) if (x, y) in PALEG else put(x, y, "TosaPort", m)
        elif k == TAR:
            put(x, y, "ChanguAirport", nine(x, y, lambda i, j: at(i, j) in (TAR, QUAY), [533, 534, 535, 576, 577, 578, 584, 585, 586], [758, 759, 766, 767]) if at(x, y) == TAR else 577)
        elif k == COB:
            put(x, y, "TosaPort", nine(x, y, lambda i, j: at(i, j) in (COB, TAR), [520, 521, 522, 528, 529, 530, 536, 537, 538], [0] * 4) if at(x, y - 1) == COB or at(x - 1, y) != COB or 1 else 529)
        elif k == SAND:
            quarters(x, y)
        elif k == QUAY:
            n, s_, w, e = water(x, y - 1), water(x, y + 1), water(x - 1, y), water(x + 1, y)
            m = 944 if n and w else 945 if s_ and w else 974 if s_ and e else 947 if n and not e else 948 if s_ else 957 if w else 970 if e else 963
            if m == 957: m = 957 if y % 6 == 0 else 959 if 0 else 943 and 957
            m = {957: 957 if y % 6 == 3 else 960 if 0 else 957}.get(m, m)
            if n and e: m = 970
            if m == 957 and y % 6 != 3: m = 1957
            if m == 970 and y % 6 == 3: m = 972
            if s_ and x % 6 == 0 and m == 948: m = 967
            if not (n or s_ or w or e):
                if water(x - 1, y - 1): m = 961
            if m == 1957:              # the left edge without its bollard: the right edge turned round
                im = K.tile_img("TosaPort", 970).transpose(0); img.paste(im, (x * T, y * T)); ground[x, y] = [("TosaPort", 957)] * 4; continue
            put(x, y, "TosaPort", m)
        elif k == SEA:
            up, lf, rt = at(x, y - 1), at(x - 1, y), at(x + 1, y)
            if up == QUAY:
                lq, rq = at(x - 1, y - 1) == SEA, at(x + 1, y - 1) == SEA
                m = 946 if lq else 975 if rq else 953 if x % 6 == 0 else 949
            else:
                gl = lambda i, j: at(i, j) in (G, TALL, SAND)
                n, w, e = gl(x, y - 1) and at(x, y - 1) != SAND, gl(x - 1, y) and at(x - 1, y) != SAND, gl(x + 1, y) and at(x + 1, y) != SAND
                m = 392 if n and w else 394 if n and e else 393 if n else 400 if w else 402 if e else 408 if at(x - 1, y - 1) == G and at(x - 1, y) != SAND else 410 if at(x + 1, y - 1) == G and at(x + 1, y) != SAND else 368
            put(x, y, "TosaPort", m)
        if k in (SEA,): solid[y][x] = True

# the basin's back corners: the quay's face carries on behind the side walls' wet edge
for x, x0 in ((21, 0), (8, 11)):
    f = K.tile_img("TosaPort", 949).crop((x0, 0, x0 + 5, 16)); img.paste(f, (x * T + x0, 25 * T)); new_art.append(("basin corner", None))
# concrete against tarmac: a kerb line, the only new ground art
px = img.load()
for y in range(H):
    for x in range(W):
        if at(x, y) == QUAY:
            if at(x, y - 1) in (TAR, G):
                for i in range(T):
                    px[x * T + i, y * T] = (98, 98, 123); px[x * T + i, y * T + 1] = (255, 255, 255); px[x * T + i, y * T + 2] = (230, 230, 238)
            if at(x - 1, y) in (TAR, G):
                for i in range(T):
                    px[x * T, y * T + i] = (98, 98, 123); px[x * T + 1, y * T + i] = (255, 255, 255); px[x * T + 2, y * T + i] = (230, 230, 238)
            if at(x + 1, y) in (TAR, G):
                for i in range(T):
                    px[x * T + 15, y * T + i] = (98, 98, 123); px[x * T + 14, y * T + i] = (164, 156, 164)
            if at(x, y + 1) in (TAR, G):
                for i in range(T):
                    px[x * T + i, y * T + 15] = (98, 98, 123); px[x * T + i, y * T + 14] = (164, 156, 164)

# ------------------------------------------------------------------ paint and wear on the tarmac
import yard_art as Y
clean[0] = img.copy()
AP, CG = "ChanguAirport", "ChanguCargo"
NUM = {1: 559, 2: 613, 3: 614, 4: 615}


def mark(sec, m, *at_):
    for x, y in at_:
        assert all(at(x + i, y + j) in (TAR, QUAY, COB) for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))), ("mark on an edge", x, y)
        put(x, y, sec, m)


def decal(a, x, y, name):
    new_art.append((name, a)); art.lay(img, a, x * T, y * T); decals.append((name, a, int(x * T), int(y * T)))


for n, p in ((1, (7, 15)), (2, (12, 15)), (3, (17, 15)), (4, (8, 21)), (1, (54, 37)), (2, (58, 37)), (3, (62, 37)), (4, (66, 37))): mark(AP, NUM[n], p)
mark(AP, 655, *[(x, 15) for x in range(23, 31)], *[(x, 38) for x in range(53, 69)], *[(x, 18) for x in range(52, 59)], *[(x, 18) for x in range(63, 69)])
mark(AP, 663, *[(35, y) for y in range(23, 32)])
mark(CG, 576, (34, 18)); mark(CG, 569, (61, 17)); mark(CG, 578, (32, 15)); mark(CG, 579, (49, 17))
mark(CG, 584, (11, 18), (20, 20), (41, 31), (44, 18), (56, 40), (71, 18), (31, 28))
for n, (x, y) in enumerate(((5, 22), (20, 12), (33, 12), (45, 13), (26, 27), (40, 24), (31, 35), (55, 20), (72, 16), (60, 40), (68, 36), (37, 33))): decal(Y.crack(flip=n % 2), x, y, "crack")
for x, y in ((37, 16), (29, 36), (33, 33)): decal(Y.oil(), x, y, "oil")
decal(Y.scorch_v2(), 40.5, 14, "scorch")
# ------------------------------------------------------------------ things on it, drawn from back to front
things = []                            # (sort y, draw)


def block(x, y, w=1, h=1):
    for j in range(h):
        for i in range(w):
            if 0 <= x + i < W and 0 <= y + j < H: solid[y + j][x + i] = True


def cells(sec, rows, x, y, walk=()):
    def go(im):
        for j, r in enumerate(rows):
            for i, m in enumerate(r):
                if m:
                    used.add((sec, m)); im.paste(K.tile_img(sec, m), ((x + i) * T, (y + j) * T))
    go.rec = ("meta", sec, [(x + i, y + j, m) for j, r in enumerate(rows) for i, m in enumerate(r) if m])
    things.append((y + len(rows), go))
    for j, r in enumerate(rows):
        for i, m in enumerate(r):
            if m and (i, j) not in walk: block(x + i, y + j)


def pre(sec, name, x, y, fix=None, n=0, pair=None):
    c, _ = K.prefab(sec, name, n)
    def go(im):
        for dx, dy, m, _, _ in c:
            m = (fix or {}).get((dx, dy), m)
            used.add((sec, m)); im.paste(K.tile_img(sec, m), ((x + dx) * T, (y + dy) * T))
    h = max(q[1] for q in c) + 1; go.rec = ("meta", sec, [(x + dx, y + dy, (fix or {}).get((dx, dy), m)) for dx, dy, m, _, _ in c])
    things.append((y + h, go))
    for dx, dy, m, col, _ in c:
        if col and 0 <= x + dx < W and 0 <= y + dy < H: solid[y + dy][x + dx] = True


AFTER = [False]                        # True: the plant put right, gates open, boards blue, fire out


def piece(a, x, y, base=None, dy=0, name=None):
    """a new piece with its top left at cell (x, y); base = (x, y, w, h) of the cells that block"""
    new_art.append((name, a))
    def go(im):
        q = {"gate across": art.gate_v2(True, True, True), "gate along": art.gate_v2(False, True, True), "panel": art.panel_v2(1, True), "flame": None}.get(name, a) if AFTER[0] else a
        if q: art.lay(im, q, int(x * T), int(y * T) + dy)
    go.rec = ("art", name, a, int(x * T), int(y * T) + dy); things.append((y + a.h / T, go))
    if base: block(x + base[0], y + base[1], base[2], base[3])


ids_tree = [[468, 469], [484, 485]]


def tree(x, y):
    """a conifer two wide, its crown on row y - 1"""
    up = trees.get((x, y - 2)); dn = trees.get((x, y + 2))
    return up, dn


trees = {}


def forest(x0, y0, x1, y1):
    for y in range(y0, y1 + 1, 2):
        for x in range(x0, x1 + 1, 2): trees[x, y] = 1


forest(0, 0, 28, 6); forest(40, 0, 74, 4); forest(0, 8, 0, 32); forest(70, 23, 74, 25); forest(70, 6, 74, 12); forest(48, 6, 48, 10)
forest(2, 8, 20, 8); forest(64, 24, 68, 30)
forest(2, 26, 2, 30)


def draw_trees(im):
    for (x, y) in sorted(trees, key=lambda q: q[1]):
        if not all(g[min(y + j, H - 1)][min(x + i, W - 1)] == G for i in (0, 1) for j in (0, 1)): continue
        if (x, y - 2) not in trees and y > 0 and g[y - 1][x] == G and not solid[y - 1][x]:
            for i, m in enumerate((462, 463)): im.paste(K.tile_img("TosaPort", m), ((x + i) * T, (y - 1) * T)); used.add(("TosaPort", m))
        for i in (0, 1):
            im.paste(K.tile_img("TosaPort", 468 + i), ((x + i) * T, y * T))
            im.paste(K.tile_img("TosaPort", (484 if (x, y + 2) in trees else 476) + i), ((x + i) * T, (y + 1) * T))
            used.update({("TosaPort", 468 + i), ("TosaPort", 484 + i), ("TosaPort", 476 + i)})


for (x, y) in trees: block(x, y, 2, 2)


def fence_h(x0, x1, y, left=648, right=650):
    cells("ChanguAirport", [[left] + [651 if (x - x0) % 3 == 0 else 649 for x in range(x0 + 1, x1)] + [right]], x0, y)


def fence_v(x, y0, y1, bottom=699):
    cells("ChanguAirport", [[697]] * (y1 - y0) + [[bottom]], x, y0)


# gatehouse and forecourt
pre("TosaPort", "Route Gatehouse (N-S)", 30, -1)            # its back canopy, row -1, is on Senoko City's last row
fence_h(23, 32, 9, 696); fence_h(36, 47, 9, 648, 698)
fence_v(23, 10, 13); fence_v(22, 17, 19, 697)
cells("ChanguAirport", [[697]] * 5, 47, 10); cells("ChanguAirport", [[697]], 47, 19)
fence_h(22, 32, 20, 648, 650); fence_h(37, 50, 20, 648, 698)
cells("ChanguAirport", [[579 - 579 + 752]], 24, 14) if 0 else None
# the blown transformer, by the road the player takes
piece(art.transformer_v2(True), 41, 11, (0, 2, 3, 2), name="transformer, blown")
for fx, fy, fl in ((41.6, 11.4, 0), (42.6, 11.0, 1), (43.1, 12.2, 0)): piece(art.flame(flip=fl), fx, fy, dy=0, name="flame")
things[-1] = (16, things[-1][1]); things[-2] = (16, things[-2][1]); things[-3] = (16, things[-3][1])
piece(art.transformer_v2(), 37, 11, (0, 2, 3, 2), name="transformer")
cells("ChanguAirport", [[783]], 40, 16); cells("ChanguAirport", [[783]], 45, 16); cells("ChanguAirport", [[791, 791]], 42, 16)
pre("ChanguAirport", "Airport: belt truck", 39, 17)
piece(Y.wires_v2(True), 39.2, 11, dy=0, name="wires, snapped"); things[-1] = (15.5, things[-1][1])
cells("TosaPort", [[3]], 36, 8)

# tank farm
for x, y in ((4, 10), (9, 10), (14, 10), (4, 17)): piece(art.tank_v2() if (x, y) != (4, 17) else art.tank_v2((art.CORAL, art.BRICK)), x, y, (0, 2, 4, 3), name="tank")


def pipe(path, cols=art.PIPE, valves=(), ends=""):
    """path: corners of a run"""
    run = []
    for (x0, y0), (x1, y1) in zip(path, path[1:]):
        dx, dy = (x1 > x0) - (x1 < x0), (y1 > y0) - (y1 < y0)
        x, y = x0, y0
        while (x, y) != (x1, y1): run.append((x, y)); x += dx; y += dy
    run.append(path[-1])
    for i, (x, y) in enumerate(run):
        pr = run[i - 1] if i else None; nx = run[i + 1] if i + 1 < len(run) else None
        sides = {"n" if b < y else "s" if b > y else "w" if a < x else "e" for a, b in [q for q in (pr, nx) if q]}
        if "a" in ends and not i or "z" in ends and i == len(run) - 1: piece(Y.pipe_end_v2(*sides, third=True), x, y, (0, 0, 1, 1), name="pipe end"); continue
        if sides <= {"e", "w"}: k = "h"
        elif sides <= {"n", "s"}: k = "v"
        else: k = "".join(sorted(sides, key="ensw".index)); k = {"es": "es", "sw": "ws", "en": "en", "nw": "wn"}[k]
        piece(art.pipe_v2(k, cols, foot=i % 4 == 2 and k in "hv", collar=i % 4 == 0 and k in "hv", valve=(x, y) in valves and k == "v", third=True), x, y, (0, 0, 1, 1), name="pipe " + k)


pipe([(7, 13), (9, 13)]); pipe([(12, 13), (14, 13)]); pipe([(17, 13), (19, 13), (19, 20), (15, 20)], valves={(19, 16)}, ends="z"); pipe([(12, 20), (7, 20)], ends="a")
pipe([(8, 19), (8, 20), (9, 20)], art.HOT) if 0 else None
cells("ChanguAirport", [[543, 547], [591, 590]], 18, 21); cells("ChanguAirport", [[543]], 17, 22)
# quay: warehouses, lorry, goods, hazard bays, crane rails
pre("ChanguAirport", "Warehouse", 25, 23); 
cells("ChanguAirport", [[543, 547, 543], [591, 590, 591]], 31, 25); cells("ChanguAirport", [[547]], 32, 24)
def paint(sec, m, x, y):
    put(x, y, sec, m)
for x in range(26, 31):
    for y in (29, 30): paint("ChanguAirport", 671, x, y)
pre("ChanguAirport", "Airport: belt truck", 27, 33)
for x in range(37, 43):
    for y in (36, 37): paint("ChanguAirport", 671, x, y)
pipe([(25, 37), (35, 37), (35, 33), (43, 33)], valves={(35, 35)}, ends="az")
for n, x, y in (("blue", 38, 39), ("orange", 41, 39), ("blue", 44, 39), ("orange", 31, 41), ("blue", 47, 34), ("orange", 47, 37), ("blue", 33, 38)): pre("ChanguCargo", "Cargo: air container, " + n, x, y)
pre("ChanguCargo", "Cargo: big crate", 25, 38); pre("ChanguCargo", "Cargo: loaded pallet", 28, 38); cells("ChanguCargo", [[645, 645]], 44, 37)
# the switching station: two of the airport's doored sheds side by side, so it has a door in each yard
def doorstep(x, y):
    """the doorway's foot was grass: a worn steel step on the yard instead"""
    def go(im):
        q = im.load()
        for j in range(T):
            for i in range(T):
                if q[x * T + i, y * T + j] in ((115, 197, 164), (164, 213, 197), (65, 180, 131)): q[x * T + i, y * T + j] = (189, 205, 230) if i + j < 24 else (156, 180, 222)
    go.rec = ("step", x, y); things.append((y + 1.1, go)); a = art.Art(16, 16); a.rect(0, 12, 15, 15, art.MIST); new_art.append(("doorstep", a))


doorstep(45, 30); doorstep(53, 30)
pre("ChanguAirport", "Shipyard", 43, 24); pre("ChanguAirport", "Shipyard", 51, 26) if 0 else pre("ChanguAirport", "Shipyard", 51, 24, {(0, j): m for j, m in ()})
fence_v(51, 31, 45); fence_v(51, 22, 23) if 0 else None
fence_h(52, 57, 42, 648, 650) if 0 else None
block(43, 24, 16, 1)                   # nobody walks behind the station: the fence runs into its roof
# switchyard
for x in (55, 59, 63): piece(Y.wires_v2(), x + .2, 33, name="wires"); things[-1] = (37.5, things[-1][1])
for x in (53, 57, 61, 65): piece(art.transformer_v2(), x, 33, (0, 2, 3, 2), name="transformer")
cells("ChanguAirport", [[671] * 0 or [577]], 52, 40) if 0 else None
fence_v(70, 31, 41, 699); fence_h(64, 70, 42, 648, 698) if 0 else fence_h(64, 69, 42, 648, 650); fence_h(52, 60, 42, 648, 650)
# main court and the generating hall
hall_at = 54, 6


SNOW = {(222, 230, 238), (189, 205, 230), (205, 222, 238), (230, 230, 238), (213, 230, 238)}


def recolour(t, lit):
    """the Battle Factory in the plant's colours: its yellow glass goes dark in the power cut and lights again after"""
    out = t.copy(); p = out.load()
    for y in range(t.height):
        for x in range(t.width):
            r, gg, b = p[x, y]
            if r > 200 and gg > 190 and b < 200 and abs(r - gg) < 50 and r - b > 60:
                p[x, y] = ((255, 248, 168) if b > 100 else (255, 224, 64)) if lit else ((98, 98, 123) if b > 100 else (65, 74, 106))
            elif r > gg + 60 and r > 150 and gg < 170:
                p[x, y] = (98, 172, 238) if gg > 100 else (82, 106, 213)
            elif r > gg + 40: p[x, y] = (65, 90, 189)
    return out


def hall_image(lit):
    """the Battle Factory piece, cut free of the sea and snow it stands in, its roof in steel grey, with three fans and a sign"""
    c, _ = K.prefab("BattleFrontierOutsideWest", "Battle Factory")
    raw = Image.new("RGB", (15 * T, 9 * T), (82, 106, 213))
    for dx, dy, m, _, _ in c: raw.paste(K.tile_img("BattleFrontierOutsideWest", m), (dx * T, dy * T)); used.add(("BattleFrontierOutsideWest", m))
    w, h = raw.size; p = raw.load(); out = {(x, y) for x in range(w) for y in range(h) if x < T or x >= w - T}
    ground = lambda c: c[2] > 180 and c[0] < 150 or c in ((222, 230, 238), (189, 205, 230), (230, 230, 238)) and False
    seen, todo = set(), [(x, y) for x in range(T, w - T) for y in (0,)] + [(x, y) for y in range(h) for x in (T, w - T - 1)]
    while todo:
        x, y = todo.pop()
        if (x, y) in seen or not (T <= x < w - T and 0 <= y < h): continue
        seen.add((x, y))
        if ground(p[x, y]): out.add((x, y)); todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    out |= {(x, y) for y in range(h) for x in range(w) if ground(p[x, y]) and y < 7 * T}
    for x in range(T, w - T):                                   # up from the foot of the picture while it is still snow
        for y in range(h - 1, h - 20, -1):
            if p[x, y] not in SNOW: break
            out.add((x, y))
    im = Image.new("RGBA", (w, h), (0, 0, 0, 0)); q = im.load(); r = recolour(raw, lit).load(); sign = Y.sign_v2()
    for y in range(h):
        for x in range(w):
            if (x, y) not in out:
                c = r[x, y]
                q[x, y] = ((189, 205, 230) if y < 6 * T and all((x + i, y) not in out and p[min(w - 1, max(0, x + i)), y] == p[x, y] for i in (-3, 3)) and c == (255, 255, 255) and p[x, max(0, y - 2)] == p[x, y] and p[x, min(h - 1, y + 2)] == p[x, y] else c) + (255,)
    for y in range(31, 49):                                     # the flood bit two gaps in the outer rims: carry the rim down through them
        for x in list(range(T, T + 6)) + list(range(w - T - 6, w - T)): q[x, y] = q[x, 29]
    for cx, cy in ((4 * T, 3 * T + 4), (11 * T, 3 * T + 4), (7 * T + 8, 2 * T)):
        a = art.Art(40, 34); st = art.depth.Stage(a, 0)
        art.depth.turned(st, 20, 20, [13] * 4 + [12] * 2, 0, [art.WHITE, art.PALE, art.MIST, art.HAZE, art.GREY])
        for x, y in art.ovalmask(20, 20, 10): st.dot(x, y, 6, art.STEEL if (x + y) % 2 else art.SLATE)
        import math
        for k in range(4):
            for d in range(2, 10):
                for e in (-.25, 0, .25): st.dot(int(20 + math.cos(k * math.pi / 2 + .5 + e) * d), int(20 + math.sin(k * math.pi / 2 + .5 + e) * d * .62), 7, art.MIST if e < .2 else art.GREY)
        for x, y in art.ovalmask(20, 20, 2.5): st.dot(x, y, 8, art.PALE)
        art.outline(a); ai = a.image()
        for x, y in art.ovalmask(cx + 5, cy + 5, 14):                # second pass: the drum stands on the roof, so it shades it
            if q[x, y][:3] == (189, 205, 230): q[x, y] = (156, 180, 222, 255)
        im.alpha_composite(ai, (cx - 20, cy - 20))
    im.alpha_composite(sign.image(), (7 * T, 7 * T))
    return im


def hall(im, lit):
    q = hall_image(lit); im.paste(q.convert("RGB"), (hall_at[0] * T, hall_at[1] * T), q.getchannel("A"))


for j in range(9):
    for i in range(15): solid[hall_at[1] + j][hall_at[0] + i] = True
solid[hall_at[1] + 8][hall_at[0] + 7] = False
fence_h(51, 58, 22, 648, 650); fence_h(63, 69, 22, 648, 650)
piece(art.tank_v2(), 69, 12, (0, 2, 4, 3), name="tank")
pipe([(68, 20), (72, 20), (72, 16)], ends="a")

# turbines. rotor(x, y, size): stamps; the foot blocks
turb = []


def turbine(name, size, x, y, sea=False, on=True):
    z = t2.SIZE[size]; turb.append((name, size, x, y, sea))
    def go(im):
        q = im.convert("RGBA")
        if not sea: q.alpha_composite(t2.ground_shadow(size), (x * T, y * T))
        q.alpha_composite(t2.v1.snapped(t2.draw(size, frame[0] % 4 if name != 'off' else 1 + frame[0] % 3, sea)), (x * T, y * T)); im.paste(q.convert("RGB"))
    go.rec = ("turbine", size, sea, x, y); things.append((y + z["h"], go))
    for fx, fy in {"small": [(1, 4)], "medium": [(2, 7)], "big": [(i, j) for j in (12, 13) for i in (3, 4, 5)]}[size]:
        solid[y + fy][x + fx] = True
    return x, y


frame = [0]
turbine("T1", "medium", 25, 11); turbine("T2", "medium", 3, 24); turbine("T3", "big", 6, 36)
turbine("T4", "medium", 35, 49, sea=True); turbine("T5", "big", 60, 44); turbine("T6", "medium", 64, 24) if 0 else None
for x, y in ((42, 46), (48, 49), (54, 53), (43, 55), (49, 58), (71, 44), (72, 52), (24, 57), (20, 53), (72, 35)):
    if y + 5 <= H and x + 3 <= W: turbine("off", "small", x, y, sea=True)


# beams
def beam(x0, y0, x1, y1):
    if y0 == y1:
        for x in range(x0, x1 + 1):
            piece(art.beam_v2("h", post=(x - x0) % 4 == 2), x, y0, name="beam h" + (" post" if (x - x0) % 4 == 2 else ""))
            solid[y0][x] = False; tag[x, y0] = "beam"
    else:
        for y in range(y0, y1 + 1):
            piece(art.beam_v2("v"), x0, y, name="beam v"); solid[y][x0] = False; tag[x0, y] = "beam"


decal(Y.corner_v2(lambda m: K.tile_img("TosaPort", m)), 13, 29, "landing corner")
beam(9, 28, 12, 28); beam(14, 25, 14, 27) ; beam(14, 30, 14, 32)
beam(31, 56, 36, 56)
for side, x, y in (("e", 8, 28), ("w", 13, 28), ("s", 14, 24), ("n", 14, 28), ("s", 14, 29), ("n", 14, 33), ("e", 30, 56), ("turbine", 37, 56)): piece(Y.landing_v2(side), x, y, name="landing " + side)
gates = {}


def gate(name, mw, x, y, across, panels, is_open=False):
    gates[name] = dict(mw=mw, cells=[(x + 1, y), (x + 2, y)] if across else [(x, y + 1), (x, y + 2)], panels=panels)
    if across:
        piece(art.gate_v2(True, is_open, True), x, y - 1, name="gate across"); block(x, y - 1, 1, 2); block(x + 3, y - 1, 1, 2)
        if name == "Headland gate": solid[y - 1][x] = False  # the only way up to its board from the north
    else:
        piece(art.gate_v2(False, is_open, True), x, y, name="gate along"); block(x, y); block(x, y + 3)
    for (px_, py_) in panels:
        piece(art.panel_v2(1 if is_open else 0, True), px_, py_ - 1, (0, 0, 1, 2), name="panel")


gate("South gate", 1, 33, 20, True, [(32, 19), (37, 22)])
gate("Headland gate", 1, 5, 34, True, [(9 - 5, 33), (9, 35)])
piece(art.panel_v2(0, True), 47, 30, (0, 0, 1, 2), name="panel"); piece(art.panel_v2(0, True), 63, 14, (0, 0, 1, 2), name="panel")
gate("Hall road", 2, 47, 15, False, [(48, 14)])
gate("Yard gate", 2, 59, 23, True, [(58, 21), (63, 25)]) if 0 else gate("Yard gate", 2, 59, 22, True, [(58, 20), (63, 24)])
fence_h(1, 4, 34, 648, 650) if 0 else None
fence_h(9, 21, 34, 648, 650); fence_h(2, 4, 34, 648, 650); fence_v(22, 21, 34, 697); fence_v(22, 35, 45, 699); fence_v(50, 21, 23, 699); fence_h(2, 7, 24, 648, 650)
fence_h(61, 63, 42, 648, 650) if 0 else None

# the wind instruments, on both headlands and by the sea turbine's beam, and rocks off the headlands
for a, n, x, y in ((Y.anemometer_v2(), "anemometer", 18, 36), (Y.vane_v2(), "wind vane", 20, 36), (Y.vane_v2(), "wind vane", 67, 49), (Y.anemometer_v2(), "anemometer", 69, 49), (Y.anemometer_v2(), "anemometer", 28, 53)):
    piece(a, x, y, (0, 1, 1, 1), name=n)
for x, y in ((23, 51), (0, 53), (19, 56), (74, 50), (55, 52), (59, 62), (72, 60), (12, 57)):
    if at(x, y) == SEA: decal(Y.sea_rock(), x, y, "sea rock"); solid[y][x] = True
# tall grass and flowers
for x, y in ((15, 44), (16, 44), (17, 44), (15, 45), (16, 45), (17, 45), (18, 45), (16, 46), (17, 46), (3, 38), (4, 38), (3, 39), (4, 39), (4, 40), (59, 46), (59, 47), (58, 47), (58, 48), (59, 48)):
    if g[y][x] == G: put(x, y, "TosaPort", 13)
for x, y in ((24, 18), (29, 12), (24, 12), (15, 38), (16, 38), (20, 38), (20, 40), (4, 36), (10, 44), (52, 12), (71, 13), (71, 10), (65, 44), (58, 43), (59, 43), (68, 57), (54, 30), (57, 32), (3, 45)): put(x, y, "TosaPort", 4)

# people, for scale and to show who stands where
PEOPLE = [("port_worker", "down", 33, 13), ("worker_m", "right", 24, 15), ("scientist_1", "left", 12, 22), ("worker_m", "up", 16, 18), ("man_5", "down", 12, 45), ("maniac", "left", 20, 47 - 6),
          ("worker_f", "right", 29, 39), ("scientist_1", "down", 40, 42), ("worker_m", "left", 55, 39), ("maniac", "down", 67, 40), ("man_5", "left", 64, 54), ("worker_m", "down", 56, 18), ("team_aqua/aqua_member_m", "down", 60, 16), ("team_aqua/aqua_member_f", "down", 62, 16), ("scientist_2", "right", 52, 17)]


def person(name, facing, x, y):
    n = {"maniac": "maniac"}.get(name, name)
    im = gym.person(n, facing)
    things.append((y + 1, lambda q, im=im, x=x, y=y: q.paste(im.convert("RGB"), (x * T + (16 - im.width) // 2, (y + 1) * T - im.height), im.getchannel("A"))))


def render(lit=False, f=1, people=True, player=None):
    frame[0] = f
    im = img.copy()
    draw_trees(im)
    n = len(things)
    if people:
        for p in PEOPLE: person(*p)
    if player: person("brendan/walking", player[2], player[0], player[1])
    for _, go in sorted([(hall_at[1] + 9, lambda q: hall(q, lit))] + things, key=lambda q: q[0]): go(im)
    del things[n:]
    return im


if __name__ == "__main__":
    out = sys.argv[1]
    im = render(player=(34, 10, "down")); im.save(out + "/exterior.png"); print(im.size)
    K.grid(im, 2, 1).save(out + "/exterior_grid.png")
