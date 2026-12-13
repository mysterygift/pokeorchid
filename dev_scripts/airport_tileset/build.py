"""gTileset_ChanguAirport: secondary tileset for Changu Airport, outside and in.

Contents (ids of everything are in kit.json, written here):
  same ids as gTileset_TosaPort   what the Changu Airport map already uses and what it sees of Changu City (cobbles,
                                  planters, station, warehouse, house). No water and no piers. The Cold Storage's ids
                                  hold the Orchard Avenue building (dev_scripts/orchard_avenue/install_terminal.py)
  same ids as gTileset_Slateport  the rest of Stern's Shipyard (dormers, loft, door), so its Porymap prefab fits
  interior                        the supplied airport sheet (sheets/interior.png), each piece on the tiled floor,
                                  the carpet and, where it makes sense, against the wall
  airfield and props              art.py: runway, tarmac, markings, signs, lights, control tower, freight, benches...

Outside pieces pair with gTileset_General. Inside pieces use only this tileset's tiles and palettes 6-12, so they
draw the same with either General or Building as the primary.

Palettes: 6 and 7 are Slateport's and 12 the Cold Storage's, with their unused colours replaced; 8-11 are the
interior sheet's. interior_palettes.json says which palette each of the sheet's 8x8 tiles uses.

usage: .venv/bin/python dev_scripts/airport_tileset/build.py [--force] [--out DIR]
  --force   overwrite the installed tileset, losing any edits made to it in Porymap
"""
import json, os, shutil, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts/rail_tileset"))
import tsio  # noqa: E402
import art as A  # noqa: E402

DST = os.path.join(ROOT, "data/tilesets/secondary/changu_airport")
PORT = tsio.Pair("primary/general", "secondary/tosa_port")
SLATE = tsio.Pair("primary/general", "secondary/slateport")
KEEP = [0x208, 0x209, 0x20A, 0x20B, 0x210, 0x211, 0x212, 0x213, 0x214, 0x218, 0x219, 0x21A, 0x21C, 0x224, 0x226, 0x228,
        0x229, 0x22A, 0x22C, 0x22D, 0x232, 0x233, 0x237, 0x23A, 0x23B, 0x24D, 0x260, 0x261, 0x262, 0x263, 0x264, 0x26B,
        0x26C, 0x270, 0x271, 0x272, 0x273, 0x274, 0x275, 0x276, 0x277, 0x278, 0x279, 0x27A, 0x290, 0x291, 0x292, 0x298,
        0x299, 0x29A, 0x2A0, 0x2A1, 0x2A2, 0x2A8, 0x2A9, 0x2AA, 0x2B0, 0x2B1, 0x2B2, 0x2C0, 0x2C1, 0x2C2, 0x2C8, 0x2C9,
        0x2CA, 0x2CB, 0x2D0, 0x2D1, 0x2D2, 0x2D4, 0x2DC, 0x300, 0x301, 0x302] + list(range(0x396, 0x3AF))
BORDER = [0x208, 0x209, 0x20A, 0x210, 0x211, 0x212, 0x218, 0x219, 0x21A]
SHIPYARD = [0x293, 0x29B, 0x2AB, 0x2AC, 0x2B4]                    # Slateport ids
CRATES = [0x32E, 0x32F, 0x336, 0x337, 0x33E, 0x33F]              # Slateport ids; new ids here
NORMAL, COVERED = 0x0000, 0x1000                                  # metatile layer types
COUNTER, DOOR, SOUTH_WARP = 0x80, 0x60, 0x65                      # MB_COUNTER, MB_NON_ANIMATED_DOOR, MB_SOUTH_ARROW_WARP
DOOR_ANIM_TILES = range(1016, 1024)                               # the game draws opening doors here (double doors,
                                                                  # which take 16, are Battle Frontier's alone)
HFLIP = 1 << 10
SOCK_TILES = range(1010, 1016)                                   # the windsock: redrawn by src/tileset_anims.c, so never shared
NEAR = {"tower": 2, "belt truck": 2, "tl": 2, "tr": 2, "bl": 2, "br": 2, "post": 2, "vpost": 2, "luggage": 2}  # pieces whose tiles may be approximated
WATER = range(432, 502)                                            # General's animated sea, shores and waterfall

SPEC = json.load(open(os.path.join(HERE, "interior_palettes.json")))
SHEET = Image.open(os.path.join(HERE, "sheets/interior.png")).convert("RGBA").load()


def hflip_entries(e):
    return [e[1] ^ HFLIP, e[0] ^ HFLIP, e[3] ^ HFLIP, e[2] ^ HFLIP]


class Builder:
    def __init__(self):
        self.meta = [[0] * 8 for _ in range(512)]
        self.attr = [0] * 512
        self.tiles, self.index, self.used = {}, {}, set()
        self.alias = {}                        # flat asphalt -> the flecked tile
        self.pals = [list(p) for p in PORT.s.pals]
        self.pals[7][1], self.pals[7][12] = map(tuple, SPEC["palettes"]["7"])
        self.pals[12][12], self.pals[12][15] = map(tuple, SPEC["palettes"]["12"])
        for n in (8, 9, 10, 11):
            cols = [tuple(c) for c in SPEC["palettes"][str(n)]]
            if n == 8:                         # white at 13, where palette 12 has yellow: markings share their tiles
                cols.remove(A.MARKW); cols.insert(12, A.MARKW)
            self.pals[n] = [(248, 184, 56)] + cols
            assert len(self.pals[n]) == 16
        assert self.pals[12][13] == A.Y and self.pals[8][13] == A.MARKW
        self.kit = {}
        self.keep()

    # ---- tiles
    def put(self, t, pal, near=0):
        """entry for an 8x8 tile of colour indices, reusing any tile already there (flips included); near: how many
        pixels a tile may be off and still be reused"""
        t = tuple(map(tuple, t))
        if not any(map(any, t)):
            return 0
        t = self.alias.get(t, t)
        h = tuple(r[::-1] for r in t)
        for v, f in ((t, 0), (h, HFLIP), (t[::-1], 2 * HFLIP), (h[::-1], 3 * HFLIP)):
            if v in self.index:
                return self.index[v] | f | pal << 12
        for k in range(1, near + 1 if len({c for r in t for c in r}) > 1 else 1):  # flat tiles are never approximated
            for v, n in self.index.items():
                for w, f in ((v, 0), (tuple(r[::-1] for r in v), HFLIP), (v[::-1], 2 * HFLIP),
                             (tuple(r[::-1] for r in v[::-1]), 3 * HFLIP)):
                    if sum(a != b for r, q in zip(t, w) for a, b in zip(r, q)) == k:
                        return n | f | pal << 12
        n = next(i for i in range(513, SOCK_TILES[0]) if i not in self.tiles)
        self.tiles[n] = t
        self.index[t] = n
        return n | pal << 12

    def quad(self, get, pals, name):
        """entries for a 16x16 area; get(x, y) -> rgb or None"""
        out = []
        for qy in (0, 8):
            for qx in (0, 8):
                px = [[get(qx + x, qy + y) for x in range(8)] for y in range(8)]
                cols = {c for r in px for c in r if c}
                if not cols:
                    out.append(0); continue
                ok = [p for p in pals if cols <= set(self.table(p)[1:])]
                assert ok, "%s: no palette holds %s" % (name, sorted(cols))
                tab = self.table(ok[0])
                out.append(self.put([[tab.index(c, 1) if c else 0 for c in r] for r in px], ok[0], NEAR.get(name, 0)))
        return out

    def table(self, p):
        return PORT.p.pals[p] if p < 6 else self.pals[p]

    def art(self, a, cx, cy, pals, name):
        return self.quad(lambda x, y: a.px[cy * 16 + y][cx * 16 + x] if cy * 16 + y < a.h and cx * 16 + x < a.w else None,
                         pals, name)

    def windsock(self):
        """the windsock's metatiles as [row][column] top-layer entries. The six tiles the sock moves through go in
        SOCK_TILES; self.frames keeps them for each frame."""
        tab, arts = self.table(1), [A.windsock(i) for i in range(len(A.WIND))]
        spots = [(x, y) for y in (0, 8) for x in (8, 16, 24)]
        self.frames = [[tuple(tuple(tab.index(a.px[y + j][x + i], 1) if a.px[y + j][x + i] else 0 for i in range(8))
                              for j in range(8)) for x, y in spots] for a in arts]
        self.tiles.update(zip(SOCK_TILES, self.frames[0]))
        still = arts[0]
        for a in arts:
            assert all(a.px[y][x] == still.px[y][x] for y in range(32) for x in range(32) if x < 8 or y >= 16)
        ents = lambda cx: [SOCK_TILES[spots.index((x, y))] | 1 << 12 if (x, y) in spots else None  # noqa: E731
                           for y in (0, 8) for x in (cx * 16, cx * 16 + 8)]
        pole = A.Art(32, 32)                                       # what stays still: drawn and shared as usual
        pole.px = [[c if x < 8 or y >= 16 else None for x, c in enumerate(r)] for y, r in enumerate(still.px)]
        return [[[e or p for e, p in zip(ents(i) if j == 0 else none, self.art(pole, i, j, (1,), "windsock"))]
                 for i in (0, 1)] for j in (0, 1) for none in [[0] * 4]]

    def sheet(self, sx, sy):
        """16x16 area of the supplied sheet, each 8x8 tile in the palette chosen for it"""
        out = []
        for qy in (0, 8):
            for qx in (0, 8):
                tx, ty = (sx + qx) // 8, (sy + qy) // 8
                if tx >= 10 and ty >= 16 and (tx, ty) != (10, 16) or ty >= 18:
                    tx, ty = tx - 7, ty - 8                        # second metal detector: the first one's tiles
                pal = SPEC["tiles"].get("%d,%d" % (tx, ty))
                if pal is None:
                    out.append(0); continue
                tab = [tuple(v & ~7 for v in c) for c in self.pals[pal]]
                cmap = {tuple(a): tuple(b) for a, b in SPEC["colours"][str(pal)]}
                idx = lambda c: tab.index(cmap[tuple(v & ~7 for v in c[:3])], 1) if c[3] else 0  # noqa: E731
                out.append(self.put([[idx(SHEET[sx + qx + x, sy + qy + y]) for x in range(8)] for y in range(8)], pal, 2))
        return out

    # ---- metatiles
    def keep(self):
        for pair, ids in ((PORT, KEEP), (SLATE, SHIPYARD)):
            for m in ids:
                if m in BORDER:                                    # Changu City's edge: TosaPort's tile slots as well
                    for e in pair.meta(m):
                        if e & 0x3FF >= 512:
                            t = tuple(map(tuple, pair.tile(e & 0x3FF)))
                            self.tiles[e & 0x3FF] = t; self.index.setdefault(t, e & 0x3FF)
        for pair, ids in ((PORT, KEEP), (SLATE, SHIPYARD)):
            for m in ids:
                assert m not in self.used, hex(m)
                ents = list(pair.meta(m))
                if any(e & 0x3FF in WATER for e in ents[:4]):      # the Shipyard's dormers stood against the sea
                    ents[:4] = PORT.meta(0x001)[:4]
                assert not any(e & 0x3FF in WATER for e in ents), hex(m)
                self.meta[m - 512] = self.copy(pair, ents); self.attr[m - 512] = pair.attr(m)
                self.used.add(m)

    def copy(self, pair, ents):
        """another tileset's entries: its own tiles are brought over, General's are pointed at as they are"""
        out = []
        for e in ents:
            if e & 0x3FF and e >> 12 == 11:                        # TosaPort's lit-window palette: General's 5 holds
                t, a, g = pair.tile(e & 0x3FF), pair.s.pals[11], PORT.p.pals[5]      # its colours, two of them at
                t = [[v and g.index(a[v], 1) for v in r] for r in t]                 # other indices
                same = t == [list(r) for r in pair.tile(e & 0x3FF)]
                out.append(e & 0xFFF | 5 << 12 if same and e & 0x3FF < 512 else self.put(t, 5) ^ (e & 3 * HFLIP))
                continue
            out.append(e if e & 0x3FF < 512 else self.put(pair.tile(e & 0x3FF), e >> 12, 2) ^ (e & 3 * HFLIP))
        return out

    def place(self, name, grid, rows):
        """put a block of metatiles (rows of (entries, attr, collision, elevation) or None) in the first gap of the
        8-wide picker that holds it; failing that, its top and bottom halves separately, or left and right"""
        self.kit[name] = self.slot(name, grid, rows)

    def slot(self, name, grid, rows):
        h, w = len(grid), max(map(len, grid))
        cells = [(x, y) for y in range(h) for x in range(w) if grid[y][x]]
        at = next((512 + r * 8 + c for r in rows if r + h <= 64 for c in range(9 - w)
                   if not any(512 + (r + y) * 8 + c + x in self.used for x, y in cells)), None)
        if at is None:
            if w == h == 1:
                raise SystemExit("no room for %s" % name)
            if h > 1:
                k = h - 4 if h > 6 else h // 2
                return self.slot(name, grid[:k], rows) + self.slot(name, grid[k:], rows)
            return [self.slot(name, [grid[0][:w // 2]], rows)[0] + self.slot(name, [grid[0][w // 2:]], rows)[0]]
        out = [[None] * w for _ in grid]
        for x, y in cells:
            cell, m = grid[y][x], at + y * 8 + x
            self.meta[m - 512], self.attr[m - 512] = list(cell[0]), cell[1]
            self.used.add(m)
            out[y][x] = m | cell[2] << 10 | cell[3] << 12
        return out

    def write(self, out):
        if os.path.exists(out):
            shutil.rmtree(out)
        os.makedirs(os.path.join(out, "palettes"))
        for n in range(16):
            with open(os.path.join(out, "palettes", "%02d.pal" % n), "w", newline="") as f:
                f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in self.pals[n]))
        img = Image.new("P", (128, 256), 0)
        img.putpalette([17 * (15 - i // 3) for i in range(48)])
        px = img.load()
        for n, t in self.tiles.items():
            for y in range(8):
                for x in range(8):
                    px[(n - 512) % 16 * 8 + x, (n - 512) // 16 * 8 + y] = t[y][x]
        img.save(os.path.join(out, "tiles.png"), bits=4)
        os.makedirs(os.path.join(out, "anim/windsock"))
        for i, frame in enumerate(self.frames):                    # SOCK_TILES in order, three to a row
            im = Image.new("P", (24, 16), 0)
            im.putpalette([v for c in self.table(1) for v in c])
            for k, t in enumerate(frame):
                for y in range(8):
                    for x in range(8):
                        im.putpixel((k % 3 * 8 + x, k // 3 * 8 + y), t[y][x])
            im.save(os.path.join(out, "anim/windsock/%d.png" % i), bits=4)
        open(os.path.join(out, "metatiles.bin"), "wb").write(struct.pack("<4096H", *(e for m in self.meta for e in m)))
        open(os.path.join(out, "metatile_attributes.bin"), "wb").write(struct.pack("<512H", *self.attr))


def build():
    b = Builder()
    INSIDE, OUTSIDE = list(range(35, 64)) + list(range(0, 35)), list(range(0, 64))
    INT, EXT = (8, 9, 10, 11, 12, 6, 7), (6, 12, 7, 8, 1, 3, 5)
    grass = list(PORT.meta(0x001)[:4])
    cobble = b.copy(PORT, PORT.meta(0x32E)[:4])
    floor, floor_edge, carpet = b.sheet(0, 16), b.sheet(0, 32), b.sheet(16, 32)
    wall_t, wall_b = b.sheet(16, 0), b.sheet(16, 16)
    none = [0] * 4

    def cell(bottom, top=none, solid=1, over=False, mb=0, elev=None):
        """over: the top layer is drawn over people (they can walk behind it)"""
        return bottom + top, (NORMAL if over else COVERED) | mb, solid, (0 if solid else 3) if elev is None else elev

    def ground(g):
        return cell(g, solid=0)

    def from_sheet(x, y, w, h, bg, over=(), open_=(), skip=True, mb=0):
        """block cut from the sheet; bg(x, y) -> ground; over/open_: cells drawn over people / that can be walked on"""
        return [[None if skip and not any(t) else cell(bg(i, j), t, int((i, j) not in open_), (i, j) in over, mb)
                 for i in range(w) for t in [b.sheet(x + i * 16, y + j * 16)]] for j in range(h)]

    def from_art(a, bg, pals, over=(), open_=(), mb={}, name=""):
        return [[None if not any(t) else cell(bg(i, j), t, int((i, j) not in open_), (i, j) in over, mb.get((i, j), 0))
                 for i in range(a.w // 16) for t in [b.art(a, i, j, pals, name)]] for j in range(a.h // 16)]

    on = lambda g: lambda i, j: g                                              # noqa: E731
    wall = lambda i, j: wall_b if j else wall_t                                # noqa: E731
    against = lambda i, j: floor_edge if j else wall_b                         # noqa: E731
    floors = (("floor", on(floor)), ("carpet", on(carpet)))

    # ------------------------------------------------ inside: the supplied sheet
    I = lambda name, grid: b.place(name, grid, INSIDE)                         # noqa: E731
    I("wall and floors", [[cell(wall_t), ground(floor), ground(carpet)], [cell(wall_b), ground(floor_edge), None]])
    I("monitor", from_sheet(32, 32, 2, 2, wall, skip=False))
    I("blue board", from_sheet(8, 112, 2, 2, wall, skip=False))
    top = {(0, 0)}
    for n, bg in floors:
        I("scanner, " + n, from_sheet(80, 0, 3, 4, bg, over={(1, 0)}, open_={(1, 0)}))
        I("seats, " + n, [a + c for a, c in zip(from_sheet(0, 48, 1, 3, bg), from_sheet(16, 48, 1, 3, bg))])
        g = from_sheet(80, 128, 3, 3, bg, over={(0, 0), (1, 0), (2, 0), (1, 1)}, open_={(0, 0), (1, 0), (2, 0), (1, 1)})
        I("metal detector, walk-through, " + n, g)
        I("metal detector, " + n, from_sheet(32, 64, 2, 3, bg, over={(0, 0), (1, 0)}, open_={(0, 0), (1, 0)}))
    for n, bg in floors + (("wall", wall),):
        o = {(0, 0)} if n != "wall" else set()
        g = [from_sheet(x, y, 1, 2, bg, over=o, open_=o) for x, y in ((64, 64), (80, 64), (96, 64), (80, 96))]
        I("glass, " + n, [[p[j][0] for p in g] for j in (0, 1)])
    for n, bg in floors:
        g = [[from_sheet(x, y, 1, 1, bg, mb=COUNTER)[0][0] if (x, y) not in ((96, 64), (96, 80)) else None
              for x in (96, 112)] for y in (64, 80, 96, 112)]
        I("counter, right, " + n, g)
        I("counter, left, " + n, [[c and (c[0][:4] + hflip_entries(c[0][4:]),) + c[1:] for c in r[::-1]] for r in g])
    for n, bg, behind in (("floor", on(floor), True), ("carpet", on(carpet), True), ("wall", against, False)):
        o = {(0, 0)} if behind else set()
        g = [from_sheet(x, y, 1, 2, bg, over=o, open_=o) for x, y in ((32, 0), (48, 0), (64, 32))]
        I("kiosks and plant, " + n, [[p[j][0] for p in g] for j in (0, 1)])
    for n, bg in floors:
        I("rope posts, " + n, [from_sheet(64, 0, 1, 1, bg)[0] + from_sheet(64, 16, 1, 1, bg)[0]])

    # ------------------------------------------------ inside: matching props
    glass = [(72, 72, 72), (168, 168, 160), (120, 192, 184), (152, 216, 208), (208, 248, 240), A.MARKW]
    I("gate door", from_art(A.gate_door(glass), wall, INT, open_={(0, 1), (1, 1)}, mb={(0, 1): DOOR, (1, 1): DOOR}))
    for row, names in (("arrows", ("<", "p", ">", "s", "^")), ("gates", ("G1", "G2", "G3", "G4"))):
        I("wall signs, " + row, [[from_art(A.board(s, *((A.B3, A.S10) if row == "gates" else (A.Y, A.K2))),
                                           on(wall_t), INT, name=s)[0][0] for s in names]])
    case = A.suitcase(A.TM, A.TH, A.TD)
    I("baggage belt", from_art(A.belt(), on(floor), INT, name="belt"))
    for n, bg in floors:
        I("bench, " + n, from_art(A.bench(), bg, INT, name="bench"))
        I("luggage, " + n, [[from_art(a, bg, INT, name="luggage")[0][0] for a in (case, A.trolley())]])
    I("exit mat", from_art(A.mat(), on(floor), INT, open_={(0, 0), (1, 0)}, mb={(0, 0): SOUTH_WARP, (1, 0): SOUTH_WARP}))

    # ------------------------------------------------ outside
    blocks = []                                                                # placed at the end, tallest first
    O = lambda name, grid: blocks.append((name, grid))                         # noqa: E731
    every = {(i, j) for i in range(3) for j in range(3)}
    f = A.fence()
    O("fence", [[cell(grass, b.art(f[k], 0, 0, EXT, k)) for k in r] for r in (("tl", "h", "tr", "post"), ("bl", "v", "br", "vpost"))])
    t = A.tower(Image.open(os.path.join(HERE, "sheets/tower.png")).convert("RGBA").load())
    high = {(i, j) for i in range(7) for j in range(7)} - {(i, j) for i in (2, 3, 4) for j in (5, 6)}
    O("control tower", from_art(t, on(grass), (12,), over=high, open_=high | {(3, 11)}, mb={(3, 11): DOOR}, name="tower"))
    run, tar = b.art(A.runway(), 0, 0, EXT, "runway"), b.art(A.tarmac(), 0, 0, EXT, "tarmac")
    for g, base in ((run, A.G6), (tar, A.G5)):
        b.alias[((b.pals[6].index(base),) * 8,) * 8] = b.tiles[g[0] & 0x3FF]
    O("helipad", from_art(A.helipad(A.Y, A.S10), on(tar), EXT, open_=every, name="helipad"))
    for n, surf, plain, line in (("runway", A.G6, run, A.W), ("tarmac", A.G5, tar, None)):
        g = from_art(A.edges(surf, A.L3, A.G7 if n == "tarmac" else A.G8, line), on(grass), EXT, open_=every, name=n)
        g[1][1] = ground(plain)
        O(n, g)
        O(n + " inner corners", from_art(A.inner(surf, A.L3, A.G7 if n == "tarmac" else A.G8), on(grass), EXT, open_=every, name=n))
    O("concrete slab", [[ground(b.art(A.slab(), 0, 0, EXT, "slab"))]])
    white, yellow = A.markings(A.MARKW), A.markings(A.Y)
    mark = lambda m, k, g: cell(g, b.art(m[k], 0, 0, (8,) if m is white else (12,), k), 0)               # noqa: E731
    sets = (("runway lines", white, run, (("dash_h", "dash_v", "bars_h", "bars_v"), ("edge_n", "edge_s", "edge_w", "edge_e"))),
            ("runway numbers", white, run, ("n0 n1 n2 n3 n4".split(), "n5 n6 n7 n8 n9".split())),
            ("taxi lines", yellow, tar, (("curve_br", "tee_d", "curve_bl", "line_h"), ("tee_r", "cross", "tee_l", "line_v"),
                                         ("curve_tr", "tee_u", "curve_tl", "hatch"))),
            ("hold lines", yellow, tar, (("hold_n", "hold_s", "hold_w", "hold_e", "stop"),)),
            ("stand numbers", yellow, tar, ("n0 n1 n2 n3 n4".split(), "n5 n6 n7 n8 n9".split())))
    for n, m, g, rows in sets:
        O(n, [[mark(m, k, g) for k in r] for r in rows])
    sock = b.windsock()
    for n, g in (("grass", grass), ("tarmac", tar)):
        s = lambda a: from_art(a, on(g), EXT, name="sign")[0]                  # noqa: E731,B023
        O("taxiway signs, " + n, [[s(A.board(t, A.K2, A.Y))[0] for t in "ABCD"], [s(A.board(t, A.Y, A.K2))[0] for t in ("<A", "A>", "<B", "B>")],
                                     [s(A.board(t, A.B3, A.S10))[0] for t in ("G1", "G2", "G3", "G4")]])
        O("runway signs, " + n, [s(A.board("09-27", A.R, A.P1, 32, red=True)) + s(A.no_entry())])
        O("cone and barrier, " + n, [s(A.cone()) + s(A.barrier())])
        O("lights, " + n, [[cell(g, b.art(A.light(k), 0, 0, EXT, "light")) for k in ("white", "amber", "blue")]])
        O("windsock, " + n, [[cell(g, e, int(j == 1), j == 0) if any(e) else None for e in r] for j, r in enumerate(sock)])
    O("belt truck", from_art(A.belt_truck(), on(tar), (12,), name="belt truck"))
    for n, g in (("tarmac", tar), ("cobble", cobble)):
        O("crates, " + n, [[cell(g, b.copy(PORT, PORT.meta(m)[4:])) for m in r] for r in (CRATES[::2], CRATES[1::2])])
    for name, grid in sorted(blocks, key=lambda g: (-len(g[1]), -len(g[1][0]))):
        b.place(name, grid, OUTSIDE)
    b.kit["control tower"][11][3] &= 0x0FFF                                     # door cells: elevation 0
    return b


if __name__ == "__main__":
    out = sys.argv[sys.argv.index("--out") + 1] if "--out" in sys.argv else DST
    if out == DST and os.path.exists(out) and "--force" not in sys.argv:
        sys.exit("%s exists; --force overwrites it (and any Porymap edits)" % os.path.relpath(out, ROOT))
    b = build()
    b.write(out)
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts/orchard_avenue"))
    import install_terminal                                                    # noqa: E402
    install_terminal.patch(out)
    json.dump(b.kit, open(os.path.join(HERE, "kit.json"), "w"), indent=0)
    print("tiles %d of 504 (the last 8 slots are for door animations), metatiles %d of 512" % (len(b.tiles) + 1, sum(map(any, b.meta))))
