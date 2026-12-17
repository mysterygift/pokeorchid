"""The ferry piers on the seven islands, and the islands' wooden bridges: Navel Rock's, from Emerald.

`navel_rock_pier.png` is the original art, cut from Emerald's Dewford set with its own colours: the planks' first row, the planks,
then the terminal. This puts it into the Sevii Islands set, on palette 10 and on tiles and metatiles that no Sevii map uses, and onto
the maps. The ferry's warp doesn't move, and the squares keep their behaviours. Bond Bridge runs sideways, so its planks are turned.
Safe to run twice.

usage: .venv/bin/python -B dev_scripts/sevii/terminal.py            # says what it would change
       .venv/bin/python -B dev_scripts/sevii/terminal.py --write
"""
import json, os, struct, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
D = os.path.join(ROOT, 'data', 'tilesets'); SET = os.path.join(D, 'secondary/sevii_islands'); GEN = os.path.join(D, 'primary/general')
PAL, FIRST = 10, 0x3DD                                                # the palette, and the first metatile looked at
SEA, CLIFF_SHADE = 0x170, 0x192
OLD = set(range(0x353, 0x35E)) | {0x3D5, 0x3D6, 0x26D, 0x26E, 0x3CE, 0x3D2}   # the first piers, their sand and their planks
SAME = {(213, 238, 255): (255, 255, 255), (139, 139, 148): (131, 148, 197), (148, 164, 238): (131, 148, 197)}   # 17 colours into 15: three small ones share
STILL, FERRY = 0x1000, 0x1065                                         # what a plank does, and the one the ferry leaves from

# each pier's top left corner; how many rows of planks it has, the step included; and what was on each side of that step
PIERS = {'OneIsland': ((8, 19), 3, (SEA, SEA)), 'TwoIsland': ((6, 9), 2, (0x189, 0x189)), 'ThreeIsland_Port': ((8, 14), 1, (0x7D, 0x7B)), 'FourIsland': ((6, 29), 2, (0x189, 0x189)),
         'FiveIsland': ((8, 15), 2, (SEA, SEA)), 'SixIsland': ((7, 24), 1, (0xA9, 0xA9)), 'SevenIsland': ((12, 14), 1, (0xA9, 0xA9)), 'OneIsland_TreasureBeach': ((8, -1), 0, None)}
# bridges: x, y, width, height, and whether the planks start here or carry on from the map above
BRIDGES = {'SevenIsland': (7, 15, 3, 5, True), 'SevenIsland_SevaultCanyon_Entrance': (7, 0, 3, 4, False), 'ThreeIsland_BondBridge': (34, 9, 10, 2, True)}


def words(p):
    b = open(p, 'rb').read(); return list(struct.unpack('<%dH' % (len(b) // 2), b))


def pal(d, n):
    return [tuple(map(int, l.split())) for l in open(f'{d}/palettes/{n:02d}.pal').read().split('\n')[3:19]]


def sheet(d):
    im = Image.open(f'{d}/tiles.png'); px = im.load(); w = im.width // 8
    return im, [[[px[t % w * 8 + x, t // w * 8 + y] & 15 for x in range(8)] for y in range(8)] for t in range(w * (im.height // 8))]


class Build:
    def __init__(self):
        self.layouts = {x['id']: x for x in json.load(open(os.path.join(ROOT, 'data/layouts/layouts.json')))['layouts'] if x}
        self.mt, self.at = words(f'{SET}/metatiles.bin'), words(f'{SET}/metatile_attributes.bin'); self.im, self.tiles = sheet(SET); self.G = words(f'{GEN}/metatiles.bin'); on = set()
        for l in self.layouts.values():
            if l['secondary_tileset'] == 'gTileset_SeviiIslands':
                for k in ('blockdata_filepath', 'border_filepath'): on |= {a & 1023 for a in words(os.path.join(ROOT, l[k]))}
        self.mine = {m for m in range(512, 1024) if PAL in {e >> 12 for e in self.meta(m) if e & 1023}}; on -= OLD
        keep = [m for m in range(512, 1024) if m not in self.mine and (m in on or m < 0x210)]
        tiles = {e & 1023 for m in keep for e in self.meta(m)}
        busy = lambda t: t in tiles or 96 <= t - 512 < 160 or 448 <= t - 512 < 452 or t - 512 >= 488   # Rustboro's moving tiles, and the doors' scratch tiles
        self.free_t = [t for t in range(513, 1024) if not busy(t)]
        self.free_m = [m for m in range(FIRST, 1024) if m not in keep] + [m for m in range(0x210, FIRST) if m in self.mine or (m not in keep and not any(self.meta(m)))]
        self.cols, self.know, self.kmt = [(0, 0, 0)], {}, {}

    def meta(self, m): return tuple(self.mt[(m - 512) * 8:(m - 512) * 8 + 8]) if m >= 512 else tuple(self.G[m * 8:m * 8 + 8])

    def tile(self, im):
        """an 8 by 8 picture as a tile entry, or 0 if it's empty"""
        o = []
        for y in range(8):
            r = []
            for x in range(8):
                *c, a = im.getpixel((x, y)); c = SAME.get(tuple(c), tuple(c))
                if a and c not in self.cols: self.cols.append(c)
                r.append(self.cols.index(c) if a else 0)
            o.append(tuple(r))
        t = tuple(o); f = lambda a, h, v: tuple(tuple(r[::-1]) if h else r for r in (a[::-1] if v else a))
        if not any(map(any, t)): return 0
        for h in (0, 1):
            for v in (0, 1):
                if f(t, h, v) in self.know: return self.know[f(t, h, v)] | h << 10 | v << 11 | PAL << 12
        n = self.free_t.pop(0); self.know[t] = n; self.tiles[n - 512] = [list(r) for r in t]
        return n | PAL << 12

    def square(self, im, under=SEA, does=STILL):
        """a metatile with the picture over another square. Where the picture is empty the other square shows whole"""
        e = self.meta(under); over = [self.tile(im.crop((q % 2 * 8, q // 2 * 8, q % 2 * 8 + 8, q // 2 * 8 + 8))) or e[4 + q] for q in range(4)]; k = tuple(e[:4]) + tuple(over) + (does,)
        if k not in self.kmt:
            m = self.free_m.pop(0); self.kmt[k] = m; self.mt[(m - 512) * 8:(m - 512) * 8 + 8] = k[:8]; self.at[m - 512] = does
        return self.kmt[k]


def main(write):
    b = Build(); art = Image.open(os.path.join(HERE, 'navel_rock_pier.png')).convert('RGBA'); cut = lambda x, y: art.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))
    over = lambda low, top: Image.alpha_composite(low, top)
    first, planks = [b.square(cut(i, 0)) for i in range(3)], [b.square(cut(i, 1)) for i in range(3)]
    step = {k: [b.square(over(cut(i, r), cut(i + 2, 2)), does=FERRY if i == 1 else STILL) for i in range(3)] for k, r in ((True, 0), (False, 1))}   # True: it's the planks' first row too
    body = [[b.square(cut(i, 3 + r)) for i in range(7)] for r in range(4)]; turn = lambda i, r: cut(i, r).transpose(Image.ROTATE_90)
    across = [(b.square(turn(2, 0)), b.square(turn(2, 1))), (b.square(turn(0, 0)), b.square(turn(0, 1)))]                                           # the top row and the bottom one: start, then the rest
    out, OPEN, WALL, SEA1 = {}, 3 << 12, 1 << 10, 1 << 12
    def grid(name):
        l = b.layouts[json.load(open(os.path.join(ROOT, f'data/maps/{name}/map.json')))['layout']]; p = os.path.join(ROOT, l['blockdata_filepath'])
        if p not in out: out[p] = (name, words(p), words(p))
        g = out[p][1]; w, h = l['width'], l['height']
        def put(x, y, m, bits):
            if 0 <= y < h and 0 <= x < w: g[y * w + x] = m | bits
        return g, w, h, put
    for name, ((x0, y0), rows, beside) in PIERS.items():
        g, w, h, put = grid(name)
        for i in range(1, 8):
            if 0 <= y0 + 4 < h and g[(y0 + 4) * w + x0 + i] & 1023 in b.mine | {0x171}: put(x0 + i, y0 + 4, SEA, SEA1)      # the last one's front was a little lower
        for r, row in enumerate(body):
            for i, m in enumerate(row): put(x0 + 1 + i, y0 + r, m, WALL)
        if not rows: continue
        for i in range(3):
            for r in range(rows - 1): put(x0 + 3 + i, y0 - rows + r, (planks if r else first)[i], OPEN)
            put(x0 + 3 + i, y0 - 1, step[rows == 1][i], OPEN)
        for x, i, under in ((x0 + 2, 1, beside[0]), (x0 + 6, 5, beside[1])): put(x, y0 - 1, b.square(cut(i, 2), under), WALL)
    for name, (x, y, bw, bh, start) in BRIDGES.items():
        g, w, h, put = grid(name)
        for i in range(bw):
            for j in range(bh):
                if g[(y + j) * w + x + i] & 1023 not in OLD | b.mine: print('  not planks', name, x + i, y + j, hex(g[(y + j) * w + x + i] & 1023)); continue
                m = across[j][0 if i == 0 and start else 1] if bw > bh else (first if j == 0 and start else planks)[i]
                g[(y + j) * w + x + i] = m | g[(y + j) * w + x + i] & 0xFC00
    g, w, h, put = grid('FourIsland'); put(36, 29, 0x189, SEA1)           # a stray bit of plank in the pool behind the Day Care, where the rock's shadow goes
    print(len(b.know), 'tiles,', len(b.free_t), 'left;', len(b.kmt), 'metatiles;', len(b.cols), 'colours'); assert len(b.cols) <= 16, b.cols
    for name, g, was in out.values(): print(f'  {name}: {sum(a != c for a, c in zip(g, was))} squares')
    for l in b.layouts.values():                                      # nothing may still point at a square that's gone
        if l['secondary_tileset'] == 'gTileset_SeviiIslands':
            p = os.path.join(ROOT, l['blockdata_filepath']); lost = {hex(a & 1023) for a in (out[p][1] if p in out else words(p))} & {hex(m) for m in (b.mine | OLD) - set(b.kmt.values())}
            if lost: print('  still uses', l['name'], lost)
    if not write: return
    for m in (b.mine | OLD) - set(b.kmt.values()): b.mt[(m - 512) * 8:(m - 512) * 8 + 8] = [0] * 8; b.at[m - 512] = 0
    for p, (_, g, _) in out.items(): open(p, 'wb').write(struct.pack('<%dH' % len(g), *g))
    open(f'{SET}/metatiles.bin', 'wb').write(struct.pack('<%dH' % len(b.mt), *b.mt)); open(f'{SET}/metatile_attributes.bin', 'wb').write(struct.pack('<%dH' % len(b.at), *b.at))
    px = b.im.load(); w = b.im.width // 8
    for n in b.know.values():
        for y in range(8):
            for x in range(8): px[(n - 512) % w * 8 + x, (n - 512) // w * 8 + y] = b.tiles[n - 512][y][x]
    b.im.save(f'{SET}/tiles.png', bits=4, optimize=False)
    cols = b.cols + [(0, 0, 0)] * (16 - len(b.cols)); nl = '\r\n' if b'\r\n' in open(f'{SET}/palettes/{PAL:02d}.pal', 'rb').read() else '\n'
    open(f'{SET}/palettes/{PAL:02d}.pal', 'w', newline='').write(nl.join(['JASC-PAL', '0100', '16'] + ['%d %d %d' % c for c in cols]) + nl)


if __name__ == '__main__': main('--write' in sys.argv)
