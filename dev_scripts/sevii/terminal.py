"""The ferry terminals on the seven islands: FireRed and LeafGreen's red-roofed harbour in place of the broken pier.

The piers borrowed their deck from General (0x055 to 0x05F). General's own squares were redrawn in April 2026 for the South
Telos Reserve, so Sevii's decks came out as grass with bits of station in it. This lifts the original building out of the
FRLG Five Island set, gives each colour the nearest one the Sevii maps already use (shading untouched), and puts it on the
maps. It takes palette 10 and the tiles and metatiles that no Sevii map uses. Planks replace the patch of sand in front of
four of the old piers. The ferry's warp doesn't move. Safe to run twice.

usage: .venv/bin/python -B dev_scripts/sevii/terminal.py            # says what it would change
       .venv/bin/python -B dev_scripts/sevii/terminal.py --write
"""
import json, os, struct, sys
from PIL import Image
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
D = os.path.join(ROOT, 'data', 'tilesets')
SET, SRC, PRI = os.path.join(D, 'secondary/sevii_islands'), os.path.join(D, 'secondary/sevii_islands_45_frlg'), os.path.join(D, 'primary/general_frlg')
PAL, FIRST = 10, 0x3DD                                                # the palette, and the first metatile looked at
ART = [[0x2C6, 0x2CB, 0x2CC, 0x2CC, 0x2CC, 0x2CD, 0x2C7], [0x2D6, 0x2D3, 0x2D4, 0x2D4, 0x2D4, 0x2D5, 0x2D7], [0x2CE, 0x2DB, 0x2DC, 0x2DC, 0x2DC, 0x2DD, 0x2CF],
       [0x2D6, 0x2E3, 0x2E4, 0x2E5, 0x2E6, 0x2E7, 0x2D7], [0x2DE, 0x2EB, 0x2EC, 0x2ED, 0x2EE, 0x2EF, 0x2DF]]
LIP = (0x2F8, 0x2F9, 0x2FA)                                           # the sill at the foot of the steps: its top layer only
SEA, SHADE, SEA_EDGE, CLIFF_SHADE = 0x170, 0x171, 0x189, 0x192
PIER = set(range(0x353, 0x35E)) | {0x3D5, 0x3D6}                      # what the old pier and the sand took from the Sevii set
PLANK, PLANK_TOP = (0x26D, 0x3CE, 0x26D), (0x26E, 0x3D2, 0x26E)       # the middle one is the ferry's warp
# FRLG colour: the one it becomes. Nearest colour already on the Sevii maps, one to one
COL = {(246, 246, 255): (248, 248, 248), (205, 222, 238): (208, 216, 224), (172, 189, 205): (168, 176, 192), (148, 164, 180): (144, 152, 168), (123, 123, 131): (112, 120, 136),
       (65, 74, 106): (64, 72, 104), (74, 131, 197): (96, 152, 224), (255, 205, 139): (248, 208, 144), (238, 148, 115): (240, 152, 112), (222, 106, 98): (224, 112, 88),
       (205, 82, 74): (200, 80, 64), (172, 32, 41): (152, 32, 40)}
WOOD = {(98, 98, 123): (112, 120, 136), (131, 131, 139): (112, 120, 136), (238, 230, 164): (222, 205, 131)}   # plank shades that share, to fit one palette

# the old pier's top left corner, and what's above it: planks already, sand on a beach, or sand in a gap in a cliff
PIERS = {'OneIsland': ((8, 19), None), 'TwoIsland': ((6, 9), None), 'ThreeIsland_Port': ((8, 14), None), 'FourIsland': ((6, 29), 'beach'),
         'FiveIsland': ((8, 15), 'beach'), 'SixIsland': ((7, 24), 'cliff'), 'SevenIsland': ((12, 14), 'cliff'), 'OneIsland_TreasureBeach': ((8, -1), 'rest')}


def words(p):
    b = open(p, 'rb').read(); return list(struct.unpack('<%dH' % (len(b) // 2), b))


def pal(d, n):
    return [tuple(map(int, l.split())) for l in open(f'{d}/palettes/{n:02d}.pal').read().split('\n')[3:19]]


def sheet(d):
    im = Image.open(f'{d}/tiles.png'); px = im.load(); w = im.width // 8
    return im, [[[px[t % w * 8 + x, t // w * 8 + y] & 15 for x in range(8)] for y in range(8)] for t in range(w * (im.height // 8))]


def colour(c):
    """the sill has a few colours of its own, which take the nearest of the building's"""
    return COL.get(c) or COL[min(COL, key=lambda k: sum((a - b) ** 2 for a, b in zip(k, c)))]


class Build:
    def __init__(self):
        L = [x for x in json.load(open(os.path.join(ROOT, 'data/layouts/layouts.json')))['layouts'] if x]
        self.layouts = {x['id']: x for x in L}
        self.mt, self.at = words(f'{SET}/metatiles.bin'), words(f'{SET}/metatile_attributes.bin'); self.im, self.tiles = sheet(SET)
        on = set()
        for l in L:
            if l['secondary_tileset'] == 'gTileset_SeviiIslands':
                for k in ('blockdata_filepath', 'border_filepath'): on |= {a & 1023 for a in words(os.path.join(ROOT, l[k]))}
        on = on - PIER | set(PLANK) | set(PLANK_TOP)
        self.mine = {m for m in range(512, 1024) if PAL in {e >> 12 for e in self.meta(m) if e & 1023}}
        keep = [m for m in range(512, 1024) if m not in self.mine and (m in on or m < 0x210)]
        tiles = {e & 1023 for m in keep for e in self.meta(m)}
        busy = lambda t: t in tiles or 96 <= t - 512 < 160 or 448 <= t - 512 < 452 or t - 512 >= 488   # Rustboro's moving tiles, and the doors' scratch tiles
        self.free_t = [t for t in range(513, 1024) if not busy(t)]; self.free_m = [m for m in range(FIRST, 1024) if m not in keep]
        self.src, self.smt = sheet(SRC)[1], words(f'{SRC}/metatiles.bin'); self.pp = [pal(PRI, n) for n in range(7)]
        self.pt = sheet(PRI)[1]; self.cols = [(0, 0, 0)] + list(COL.values()); self.gen, self.gp = sheet(os.path.join(D, 'primary/general'))[1], [pal(os.path.join(D, 'primary/general'), n) for n in range(6)] + [pal(SET, n) for n in range(6, 13)]; self.know, self.kmt = {}, {}

    def meta(self, m): return tuple(self.mt[(m - 512) * 8:(m - 512) * 8 + 8])

    def add_tile(self, t):
        t = tuple(map(tuple, t)); f = lambda a, h, v: tuple(tuple(r[::-1]) if h else r for r in (a[::-1] if v else a))
        for h in (0, 1):
            for v in (0, 1):
                if f(t, h, v) in self.know: return self.know[f(t, h, v)] | h << 10 | v << 11 | PAL << 12
        n = self.free_t.pop(0); self.know[t] = n; self.tiles[n - 512] = [list(r) for r in t]
        return n | PAL << 12

    def art(self, entries):
        """FRLG tiles on top of each other, in our colours. None if there's nothing but sea"""
        o = [[0] * 8 for _ in range(8)]; hit = False
        for e in entries:
            t = e & 1023
            if t == 0 or 0x1A0 <= t <= 0x1A3: continue
            a = self.src[t - 640] if t >= 640 else self.pt[t]; P = self.pp[e >> 12]; hit = True
            for y in range(8):
                for x in range(8):
                    k = a[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                    if k: o[y][x] = self.cols.index(colour(P[k]))
        return self.add_tile(o) if hit and any(map(any, o)) else 0

    def add_meta(self, under, over):
        k = (tuple(under), tuple(over))
        if k not in self.kmt:
            m = self.free_m.pop(0); self.kmt[k] = m; self.mt[(m - 512) * 8:(m - 512) * 8 + 8] = k[0] + k[1]; self.at[m - 512] = 0x1000
        return self.kmt[k]



def main(write):
    b = Build(); G = words(os.path.join(D, 'primary/general/metatiles.bin')); gen = lambda m: G[m * 8:m * 8 + 8]
    grid = []
    for r in ART:
        o = []
        for m in r:
            e = b.smt[(m - 640) * 8:(m - 640) * 8 + 8]
            under = [gen(SHADE if any(a >> 12 == 6 for a in (e[q], e[q + 4]) if 0x1A0 <= a & 1023 <= 0x1A3) else SEA)[q] for q in range(4)]
            o.append(b.add_meta(under, [b.art((e[q], e[q + 4])) for q in range(4)]))
        grid.append(o)
    def sill(m, i):                                                   # planks with the sill over them. Two sets of colours in one square, so both go in ours
        base = list(gen(m) if m < 512 else b.meta(m)); e = b.smt[(LIP[i] - 640) * 8:(LIP[i] - 640) * 8 + 8]; over = list(base[4:])
        for q in range(4):
            if not e[q + 4] & 1023: continue
            o = [[0] * 8 for _ in range(8)]
            for k, a in enumerate((base[q + 4], e[q + 4])):
                t = a & 1023; src = (b.gen[t] if t < 512 else b.tiles[t - 512]) if not k else b.src[t - 640] if t >= 640 else b.pt[t]; P = (b.gp if not k else b.pp)[a >> 12]
                for y in range(8):
                    for x in range(8):
                        v = src[7 - y if a & 2048 else y][7 - x if a & 1024 else x]
                        if not v: continue
                        c = WOOD.get(P[v], P[v]) if not k else colour(P[v])
                        if c not in b.cols: b.cols.append(c)
                        o[y][x] = b.cols.index(c)
            over[q] = b.add_tile(o)
        n = b.add_meta(base[:4], over); b.at[n - 512] = b.at[m - 512]
        return n
    steps = {k: [sill(m, i) for i, m in enumerate(v)] for k, v in (('plank', PLANK), ('top', PLANK_TOP))}
    print(len(b.know), 'tiles,', len(b.kmt), 'metatiles', hex(min(b.kmt.values())), 'to', hex(max(b.kmt.values())))
    out = {}
    for name, ((x0, y0), step) in PIERS.items():
        l = b.layouts[json.load(open(os.path.join(ROOT, f'data/maps/{name}/map.json')))['layout']]; w, h = l['width'], l['height']; p = os.path.join(ROOT, l['blockdata_filepath']); g = words(p); was = list(g)
        def put(x, y, m, bits):
            if 0 <= y < h: g[y * w + x] = m | bits
        OPEN, WALL, SEA1 = 3 << 12, 1 << 10, 1 << 12
        old = {0x55, 0x56, 0x285, 0x5E, 0x5F, 0x5D, SHADE} | set(range(0x353, 0x35E)) | set(b.kmt.values()) | b.mine
        for j in range(-1, 5):                                        # the old pier and its shadow go first
            for x in range(x0, x0 + 9):
                y = y0 + j
                if 0 <= y < h and g[y * w + x] & 1023 in old and j >= 0: put(x, y, SEA, SEA1)
        if step == 'rest':
            for x, y in ((8, 0), (15, 0), (11, 2), (14, 3)):                   # rocks that stood on it
                for i in (0, 1):
                    for j in (0, 1): put(x + i, y + j, SEA, SEA1)
        if name == 'TwoIsland':
            for y in range(y0, y0 + 4): put(x0 + 8, y, CLIFF_SHADE, SEA1)  # the cliff's shadow, which the pier's had covered
        for j, r in enumerate(grid):
            for i, m in enumerate(r): put(x0 + 1 + i, y0 + j, m, WALL)
        if step != 'rest':
            for i, m in enumerate(steps['top' if step == 'cliff' or name == 'ThreeIsland_Port' else 'plank']): put(x0 + 3 + i, y0 - 1, m, OPEN)
        if step == 'beach':
            for x in (x0 + 2, x0 + 6): put(x, y0 - 1, SEA if name == 'FiveIsland' else SEA_EDGE, SEA1)
        n = sum(a != c for a, c in zip(g, was)); print(f'  {name}: {n} squares'); out[p] = g
    assert len(b.cols) <= 16, len(b.cols)
    if not write: return
    for p, g in out.items(): open(p, 'wb').write(struct.pack('<%dH' % len(g), *g))
    open(f'{SET}/metatiles.bin', 'wb').write(struct.pack('<%dH' % len(b.mt), *b.mt)); open(f'{SET}/metatile_attributes.bin', 'wb').write(struct.pack('<%dH' % len(b.at), *b.at))
    px = b.im.load(); w = b.im.width // 8
    for n in b.know.values():
        for y in range(8):
            for x in range(8): px[(n - 512) % w * 8 + x, (n - 512) // w * 8 + y] = b.tiles[n - 512][y][x]
    b.im.save(f'{SET}/tiles.png', bits=4, optimize=False)
    cols = b.cols + [(0, 0, 0)] * (16 - len(b.cols)); nl = '\r\n' if b'\r\n' in open(f'{SET}/palettes/{PAL:02d}.pal', 'rb').read() else '\n'
    open(f'{SET}/palettes/{PAL:02d}.pal', 'w', newline='').write(nl.join(['JASC-PAL', '0100', '16'] + ['%d %d %d' % c for c in cols]) + nl)


if __name__ == '__main__': main('--write' in sys.argv)
