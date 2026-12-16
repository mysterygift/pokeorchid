"""Tiksi's outdoor tilesets: look A, dry and brutal (the owner, 16 December 2026).

gTileset_General_Tiksi   General's own tiles, metatiles and animations with dry palettes (as gTileset_General_Holon does it). Walking from one map
                         to the next never reloads the main tileset, so every outdoor map in Tiksi uses it.
gTileset_Tiksi           the routes' second tileset:
                           0x200-0x205  Holon's carved standing stone, top and foot, on gold grass, bare rock and northern sand
                           0x210-       "north" twins: General's ground, scrub, trees, cliffs and banks with pale sand where the grass was. They keep
                                        General's own order, eight to a row, so multi-tile pieces can be picked as a block in Porymap.
                         The twins are General's tiles in palettes 07 and 08, so they cost no tiles. 09-12 are free.
gTileset_*_Tiksi         the four towns' and Tanoby Delta's second tilesets with their grass to match. Palettes only.

usage: .venv/bin/python -B dev_scripts/tiksi/tileset.py [--install]
Without --install it only draws dev_scripts/tiksi/mockups/tileset.png. --install stops if an installed file was edited since it was written.
"""
import hashlib, json, os, shutil, struct, sys
from tk import ROOT, OUT, snap, tsio
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'kantu_falls'))
from peak_tileset import NATURE      # noqa: E402  General's ids for ground, plants, rock and water
from PIL import Image                # noqa: E402

D = os.path.join(ROOT, 'data', 'tilesets')
GEN = tsio.Tileset('primary/general')
HOL = tsio.Tileset('secondary/holon')
# the colours of the picked mockups (mock_route.DRY, mock_north.SAND): General palette 02 slots, and the grass inside palette 03
DRY = {1: (232, 216, 96), 2: (200, 176, 72), 3: (136, 120, 48), 4: (80, 72, 24), 12: (232, 224, 168), 13: (208, 200, 136), 14: (168, 160, 88), 15: (120, 120, 56)}
SAND = {1: (184, 160, 88), 2: (144, 120, 64), 3: (104, 80, 48), 4: (64, 48, 32), 12: (240, 224, 168), 13: (232, 208, 144), 14: (208, 176, 112), 15: (168, 128, 80)}
ROCKISH = {6: 14, 7: 12, 15: 13}                                # palette 03 slot -> the grass colour it holds
STONE, SCRUB, CLIFF = 6, 7, 8                                    # gTileset_Tiksi's palettes
FIRST_TWIN = 0x210
TOWNS = {'dewford': 'Dewford', 'lavaridge': 'Lavaridge', 'lilycove': 'Lilycove', 'ube_city': 'UbeCity', 'tanoby_delta': 'TanobyDelta'}


def put(pal, table):
    return [snap(table[i]) if i in table else tuple(c) for i, c in enumerate(pal)]


def general():
    """General's palettes with every grass colour dried"""
    old = [tuple(GEN.pals[2][i]) for i in (12, 13, 14, 15)]
    new = dict(zip(old, (snap(DRY[i]) for i in (12, 13, 14, 15))))
    out = []
    for n in range(16):
        p = [tuple(c) for c in GEN.pals[n]]
        if n < 6: p = [new.get(c, c) if i else c for i, c in enumerate(p)]
        out.append(put(p, DRY) if n == 2 else p)
    return out


def lum(c): return (c[0] * 3 + c[1] * 6 + c[2]) / 10


def town(name):
    """a town's palettes: General's greens become General_Tiksi's, and any other leaf or lawn green the dry colour of the same brightness"""
    ramp = {tuple(GEN.pals[2][i]): snap(c) for i, c in DRY.items()}
    ramp[(57, 82, 0)] = snap(DRY[4])
    line = sorted((snap(c) for c in DRY.values()), key=lum)
    out = []
    for n in range(16):
        p = []
        for i, c in enumerate(tsio.load_pal(f'{D}/secondary/{name}/palettes/{n:02d}.pal')):
            c = tuple(c); r, g, b = c
            if i and 6 <= n < 13:
                if c in ramp: c = ramp[c]
                elif g > r + 8 and g > b + 8: c = min(line, key=lambda q: abs(lum(q) - lum(c)))
            p.append(c)
        out.append(p)
    return out


def tiksi():
    """-> tiles, palettes, metatiles, attributes, {general id: its sand twin}"""
    blank = [[0] * 8 for _ in range(8)]
    tiles, mt, at = [blank], [(0,) * 8] * FIRST_TWIN_N, [0] * FIRST_TWIN_N
    pals = [[(0, 0, 0)] * 16 for _ in range(16)]
    pals[SCRUB] = put(GEN.pals[2], SAND)
    pals[CLIFF] = put(GEN.pals[3], {i: SAND[j] for i, j in ROCKISH.items()})
    # the stone's own shadow is slot 6 in Holon's art, one slot here for each ground it can stand on
    rock = GEN.pals[3]
    pals[STONE] = put(HOL.pals[6], {6: DRY[14], 7: rock[11], 15: SAND[14]})
    def tile(px):
        if px not in tiles: tiles.append(px)
        return 512 + tiles.index(px)
    grounds = ((GEN.metatiles[0x001], 6), (GEN.metatiles[0x071], 7), ([e & 0xfff | SCRUB << 12 for e in GEN.metatiles[0x001]], 15))
    for k, (g, shade) in enumerate(grounds):
        for j, m in enumerate((0x15A, 0x15C)):                   # 0x35A top, 0x35C foot
            top = [tile([[shade if v == 6 else v for v in r] for r in HOL.tiles[(e & 1023) - 512]]) | e & 0xc00 | STONE << 12 for e in HOL.metatiles[m][4:]]
            mt[k * 2 + j] = tuple(g[:4]) + tuple(top); at[k * 2 + j] = HOL.attrs[m]
    dry = {2: set(DRY), 3: set(ROCKISH)}
    def entry(e):
        p = e >> 12
        used = {v for r in GEN.tiles[e & 1023] for v in r}
        return e & 0xfff | {2: SCRUB, 3: CLIFF}[p] << 12 if p in dry and used & dry[p] else e
    other = lambda m: any(e >> 12 not in dry and 15 in {v for r in GEN.tiles[e & 1023] for v in r} for e in GEN.metatiles[m])   # drawn paths: no sand twin
    twin = {m: tuple(map(entry, GEN.metatiles[m])) for m in NATURE if any(GEN.metatiles[m]) and not other(m)}
    twin = {m: e for m, e in twin.items() if e != tuple(GEN.metatiles[m])}
    north = {}
    for row in sorted({m >> 3 for m in twin}):
        for m in range(row * 8, row * 8 + 8):
            if m in twin: north[m] = 512 + len(mt)
            mt.append(twin.get(m, (0,) * 8)); a = GEN.attrs[m] if m in twin else 0
            at.append(a & 0xff00 | MB_SAND if m == 0x001 else a)   # footprints on open sand
    return tiles, pals, mt, at, north


FIRST_TWIN_N = FIRST_TWIN - 512
MB_SAND = 0x21
TILES, PALS, META, ATTR, NORTH = tiksi()
STONES = {'g': (0x200, 0x201), 'r': (0x202, 0x203), 's': (0x204, 0x205)}


class Set:
    """gTileset_General_Tiksi with gTileset_Tiksi, for drawing maps"""
    def __init__(s):
        g = general(); s.pal = g[:6] + PALS[6:]
        s.tiles = dict(enumerate(GEN.tiles)); s.tiles.update({512 + i: t for i, t in enumerate(TILES)})
        s.mt = list(GEN.metatiles) + [(0,) * 8] * (512 - len(GEN.metatiles)) + META; s.at = list(GEN.attrs) + [0] * (512 - len(GEN.attrs)) + ATTR; s.c = {}

    def img(s, m):
        if m not in s.c:
            im = Image.new('RGB', (16, 16), s.pal[0][0]); px = im.load()
            for i, e in enumerate(s.mt[m]):
                t, p = s.tiles.get(e & 1023), s.pal[e >> 12]
                if not t: continue
                for y in range(8):
                    for x in range(8):
                        v = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                        if v: px[(i & 1) * 8 + x, (i >> 1 & 1) * 8 + y] = p[v]
            s.c[m] = im
        return s.c[m]


def jasc(p): return 'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(c) for c in p)


def files():
    o = {}
    for i, p in enumerate(general()): o[f'primary/general_tiksi/palettes/{i:02d}.pal'] = jasc(p).encode()
    for t in TOWNS:
        for i, p in enumerate(town(t)): o[f'secondary/{t}_tiksi/palettes/{i:02d}.pal'] = jasc(p).encode()
        for f in os.listdir(f'{D}/secondary/{t}/palettes'):
            if f.endswith('.pla'): o[f'secondary/{t}_tiksi/palettes/{f}'] = open(f'{D}/secondary/{t}/palettes/{f}', 'rb').read()
    for i, p in enumerate(PALS): o[f'secondary/tiksi/palettes/{i:02d}.pal'] = jasc(p).encode()
    o['secondary/tiksi/metatiles.bin'] = b''.join(struct.pack('<8H', *m) for m in META)
    o['secondary/tiksi/metatile_attributes.bin'] = struct.pack('<%dH' % len(ATTR), *ATTR)
    import io
    im = Image.new('P', (128, (len(TILES) + 15) // 16 * 8)); im.putpalette([v for c in PALS[STONE] for v in c])
    for t, px in enumerate(TILES):
        for y in range(8):
            for x in range(8): im.putpixel((t % 16 * 8 + x, t // 16 * 8 + y), px[y][x])
    b = io.BytesIO(); im.save(b, 'PNG', bits=4); o['secondary/tiksi/tiles.png'] = b.getvalue()
    return o


def install():
    log = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'installed.json'); had = json.load(open(log)) if os.path.exists(log) else {}
    h = lambda b: hashlib.sha1(b).hexdigest(); new = files()
    edited = [f for f in new if os.path.exists(f'{D}/{f}') and h(open(f'{D}/{f}', 'rb').read()) not in (had.get(f), h(new[f]))]
    if edited: sys.exit('edited since they were installed, so nothing was written: ' + ', '.join(edited))
    for f, b in new.items():
        os.makedirs(os.path.dirname(f'{D}/{f}'), exist_ok=True); open(f'{D}/{f}', 'wb').write(b)
    json.dump({f: h(b) for f, b in new.items()}, open(log, 'w'), indent=1)
    print('installed', len(new), 'files')


if __name__ == '__main__':
    print('tiles', len(TILES), 'of 512; metatiles', len(META), 'of 512, sand twins', len(NORTH))
    s = Set(); cols = 8; ids = range(512, 512 + len(META)); k = 32; half = (len(META) + 15) // 16 * 1
    rows = (len(META) + 7) // 8; split = (rows + 2) // 3; im = Image.new('RGB', (3 * (cols * k + 16), split * k), (30, 30, 30))
    for i, m in enumerate(ids):
        r = i // 8; im.paste(s.img(m).resize((k, k), 0), (r // split * (cols * k + 16) + i % 8 * k, r % split * k))
    im.save(os.path.join(OUT, 'tileset.png')); print(im.size)
    if '--install' in sys.argv: install()
