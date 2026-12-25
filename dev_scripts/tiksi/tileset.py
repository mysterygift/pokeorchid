"""Tiksi's outdoor tilesets: look A, dry and brutal (the owner, 16 December 2026).

gTileset_General_Tiksi   General's own tiles, metatiles and animations with dry palettes (as gTileset_General_Holon does it). Walking from one map
                         to the next never reloads the main tileset, so every outdoor map in Tiksi uses it.
gTileset_Tiksi           the routes' second tileset:
                           0x200-0x205  Holon's carved standing stone, top and foot, on gold grass, bare rock and northern sand
                           0x206        handholds in a cliff, for climbing (phase 5). Put one on every row of the cliff
                           0x208-0x20A  Kantu Falls' plank bridge, west end, middle and east end (the owner, 16 December 2026)
                           0x210-       "north" twins: General's ground, scrub, trees, cliffs and banks with pale sand where the grass was. They keep
                                        General's own order, eight to a row, so multi-tile pieces can be picked as a block in Porymap.
                         The twins are General's tiles in palettes 09 and 11, so they cost no tiles.
                           0x2C0-       the squares of Ube City and Furong Village that can be seen from the routes, under the towns' own numbers (seams.py).
                                        Don't paint with them. Palettes 06, 08 and 10 are Ube's, so none is free
                           0x2C8-0x2DB  a dry ranch: broken fence, trough, well, honey tree (yard.py)
                           0x300-0x333  cracked earth, four squares to a piece
gTileset_*_Tiksi         the four towns' and Tanoby Delta's second tilesets with their grass to match. Palettes only, except for what towns() adds to
                         Ube's and Furong's tiles and metatiles.

Cacti (25 December 2026): dev_scripts/tiksi_cacti/install.py patches the cacti into gTileset_Tiksi and gTileset_TiksiDesert (metatiles 0x207,
0x20B-0x20F, tiles after the last used one, palettes 08 / 06 indices 5-8 and 10-15) and onto Route 403 and the West Face. Running this with --install
rewrites them from scratch, so run `.venv/bin/python -B dev_scripts/tiksi_cacti/install.py --write` again afterwards.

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
SHR = tsio.Tileset('secondary/tosa_reserve_shrines')
# the colours of the picked mockups (mock_route.DRY, mock_north.SAND): General palette 02 slots, and the grass inside palette 03
DRY = {1: (232, 216, 96), 2: (200, 176, 72), 3: (136, 120, 48), 4: (80, 72, 24), 12: (232, 224, 168), 13: (208, 200, 136), 14: (168, 160, 88), 15: (120, 120, 56)}
SAND = {1: (184, 160, 88), 2: (144, 120, 64), 3: (104, 80, 48), 4: (64, 48, 32), 12: (240, 224, 168), 13: (232, 208, 144), 14: (208, 176, 112), 15: (168, 128, 80)}
ROCKISH = {6: 14, 7: 12, 15: 13}                                # palette 03 slot -> the grass colour it holds
STONE, SCRUB, CLIFF, WOOD = 7, 9, 11, 12                                  # gTileset_Tiksi's palettes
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


SHOP = [m for m in range(0x248, 0x268) if m & 7 < 6]               # Rustboro's shop with the awning
SHOP_TILES = {520: 898, 521: 899, 522: 900, 536: 901, 537: 902, 538: 903, 552: 904, 553: 905, 554: 911, 568: 912, 569: 913, 570: 914, 585: 915, 586: 916, 601: 917, 602: 918}
BUSH_TILES = {522: 655, 538: 656, 584: 657, 600: 658, 616: 659, 632: 660}   # Furong's bushes: their own numbers are Ube's in gTileset_Tiksi
SPARE = {'ube_city': {12: 1}, 'dewford': {11: 1, 8: 2}}           # General has the same colours in these palettes
MB_NON_ANIMATED_DOOR = 0x60


def towns():
    """Ube's and Furong's own tilesets with what phase 3 adds. -> {name: (tiles, metatiles, attributes)}. Running it on its own result changes nothing

    Ube      the awning shop again (newer Centre tiles had replaced 16 of its tiles, which go into spare places), and a door to the Silph Co. office
    both     the copies in guests.json, for the squares that can be seen from a route
    """
    f = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'guests.json'); g = json.load(open(f)) if os.path.exists(f) else {}; o = {}
    for t in ('ube_city', 'dewford'):
        s = tsio.Tileset('secondary/' + t); tiles = [[list(r) for r in q] for q in s.tiles]; mt = [tuple(m) for m in s.metatiles]; at = list(s.attrs); swap = {}
        if t == 'ube_city':
            R = tsio.Tileset('secondary/rustboro')
            for a, b in SHOP_TILES.items(): tiles[b - 512] = [list(r) for r in R.tiles[a - 512]]
            for m in SHOP: mt[m - 512] = tuple(e & ~1023 | SHOP_TILES.get(e & 1023, e & 1023) for e in R.metatiles[m - 512])
            # what shows round their edges is the paving, not Rustboro's grass or a General tile that has been redrawn since
            pave = mt[0x2BB - 512]
            for m in SHOP: mt[m - 512] = tuple(pave[i] if i < 4 and (e & 1023 == 191 or e >> 12 == 2) else e for i, e in enumerate(mt[m - 512]))
            mt[0x2C0 - 512] = pave[:4] + mt[0x2C0 - 512][4:]
            at[0x3B0 - 512] = at[0x3B0 - 512] & 0xff00 | MB_NON_ANIMATED_DOOR
        else:
            for a, b in BUSH_TILES.items(): tiles[b - 512] = [list(r) for r in s.tiles[a - 512]]
            swap = BUSH_TILES
        for a, b in g.get(t, {}).get('copies', {}).items():
            a = int(a) - 512; b -= 512
            mt += [(0,) * 8] * (b + 1 - len(mt)); at += [0] * (b + 1 - len(at))
            mt[b] = tuple(SPARE[t].get(e >> 12, e >> 12) << 12 | e & 0xc00 | swap.get(e & 1023, e & 1023) for e in mt[a]); at[b] = at[a]
        o[t] = tiles, mt, at
    return o, {t: v['shown'] for t, v in g.items()}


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
    pals[WOOD] = [tuple(c) for c in SHR.pals[9]]
    for k, m in enumerate((0x118, 0x119, 0x11A)):                # the bridge, after the stones so their tiles keep their places
        mt[BRIDGE[k] - 512] = tuple(e if e & 1023 < 512 else tile([list(r) for r in SHR.tiles[(e & 1023) - 512]]) | e & 0xc00 | WOOD << 12 for e in SHR.metatiles[m]); at[BRIDGE[k] - 512] = SHR.attrs[m]
    # handholds worn into a cliff (phase 5), over General's plain rock face
    ramp = {2: 10, 3: 11, 4: 12, 5: 12, 6: 13, 7: 8}; face = [[0] * 16 for _ in range(16)]
    for i, e in enumerate(GEN.metatiles[0x0A9][:4]):
        for y in range(8):
            for x in range(8): face[(i >> 1) * 8 + y][(i & 1) * 8 + x] = GEN.tiles[e & 1023][7 - y if e & 2048 else y][7 - x if e & 1024 else x]
    for y, r in enumerate(HOLDS):
        for x, c in enumerate(r):
            if c != '.': face[y][x] = ramp[int(c)]
    mt[HOLD - 512] = tuple(tile([face[(i >> 1) * 8 + y][(i & 1) * 8:(i & 1) * 8 + 8] for y in range(8)]) | CLIFF << 12 for i in range(4)) + (0,) * 4; at[HOLD - 512] = MB_ROCK_CLIMB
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
    return guests(tiles, pals, mt, at) + (north,)


def guests(own, pals, mt, at):
    """adds the town squares that can be seen from the routes, under the numbers they have in the town. The routes' own tiles move out of their way"""
    sets, shown = towns(); mt = mt + [(0,) * 8] * (512 - len(mt)); at = at + [0] * (512 - len(at)); put = {}; new = {}
    for n in (6, 8, 10): pals[n] = town('ube_city')[n]
    for t, ids in shown.items():
        tiles, m, a = sets[t]
        for i in ids:
            i -= 512
            if any(mt[i]) and i + 512 not in new: sys.exit(f'{t}: {i + 512:#x} is taken')
            new[i + 512] = m[i]
            for e in m[i]:
                k = e & 1023
                if e >> 12 > 5 and (t, e >> 12) not in (('ube_city', 6), ('ube_city', 8), ('ube_city', 10)) and k: sys.exit(f'{t}: {i + 512:#x} uses palette {e >> 12}')
                if k >= 512:
                    if put.get(k, tiles[k - 512]) != tiles[k - 512]: sys.exit(f'{t}: tile {k} is taken')
                    put[k] = tiles[k - 512]
    free = [k for k in range(512, 1024) if k == 512 or k not in put]; move = {512 + k: free[k] for k in range(len(own))}
    mt = [tuple(e & ~1023 | move.get(e & 1023, e & 1023) for e in m) for m in mt]
    for t, ids in shown.items():
        for i in ids: mt[i - 512] = sets[t][1][i - 512]; at[i - 512] = sets[t][2][i - 512]
    for k, q in enumerate(own): put[free[k]] = q
    last = max(put); blank = [[0] * 8 for _ in range(8)]
    while not any(mt[-1]): mt.pop()
    return [put.get(k, blank) for k in range(512, last + 1)], pals, mt, at[:len(mt)]


FIRST_TWIN_N = FIRST_TWIN - 512
MB_SAND = 0x21
HOLD = 0x206                                                     # handholds, for climbing
from holds import HOLDS, MB_ROCK_CLIMB  # noqa: E402
BRIDGE = (0x208, 0x209, 0x20A)
CRACK, YARD = 0x300, 0x2C8                                       # cracked earth: four squares (they repeat every two by two) for each of SHAPES; and the ranch's pieces
SHAPES = ('', 'n', 's', 'w', 'e', 'nw', 'ne', 'sw', 'se', 'inw', 'ine', 'isw', 'ise')
PIECES = {'left': 0x2C8, 'ew': 0x2C9, 'right': 0x2CA, 'ns': 0x2CB, 'post': 0x2CC, 'hang': 0x2CD, 'fallen': 0x2CE, 'trough_w': 0x2D0, 'trough_e': 0x2D1, 'well': (0x2D2, 0x2D3, 0x2DA, 0x2DB), 'honey': (0x2D4, 0x2D5), 'moss': (0x2D6, 0x2D7, 0x2DE, 0x2DF)}


def high_road(tiles, pals, mt, at, north):
    """the high road's own pieces (yard.py), in numbers no town uses"""
    import yard as Y
    tiles = [[list(r) for r in t] for t in tiles]; mt = list(mt) + [(0,) * 8] * (CRACK - 512 + len(SHAPES) * 4 - len(mt)); at = list(at) + [0] * (len(mt) - len(at)); index = {}
    blank = [[0] * 8 for _ in range(8)]; used = {e & 1023 for m in mt for e in m}; free = [i for i in range(1, len(tiles)) if 512 + i not in used]
    for i, t in enumerate(tiles): index.setdefault(str(t), i)
    def tile(px):
        for f in range(4):
            q = [r[::-1] if f & 1 else r for r in (px[::-1] if f & 2 else px)]
            if str(q) in index: return 512 + index[str(q)] | f << 10
        i = free.pop(0) if free else len(tiles)
        if i == len(tiles): tiles.append(None)
        tiles[i] = px; index[str(px)] = i; return 512 + i
    def add(i, art, pal, under, a=None):
        if any(mt[i - 512]): sys.exit(f'{i:#x} is taken')
        e = []
        for k in range(4):
            q = [list(r[(k & 1) * 8:(k & 1) * 8 + 8]) for r in art[(k >> 1) * 8:(k >> 1) * 8 + 8]]; e.append(tile(q) | pal << 12 if q != blank else 0)
        mt[i - 512] = tuple(under[:4]) + tuple(e); at[i - 512] = 0x1000 if a is None else a
    sand, grass = mt[north[1] - 512], GEN.metatiles[1]
    for j, k in enumerate(SHAPES):
        for q in range(4): add(CRACK + j * 4 + q, Y.cracked(q & 1, q >> 1, k), SCRUB, sand)
    for k, art in Y.borrowed().items(): add(PIECES[k], art, SCRUB, grass)
    w = Y.well()
    for q, i in enumerate(PIECES['well']): add(i, [r[(q & 1) * 16:(q & 1) * 16 + 16] for r in w[(q >> 1) * 16:(q >> 1) * 16 + 16]], CLIFF, grass)
    w = Y.moss()
    for q, i in enumerate(PIECES['moss']):                    # General's tall rock, whose middle four tiles are solid, so they can go under the moss
        rock = list(GEN.metatiles[(0x083, 0x084, 0x08B, 0x08C)[q]]); k = 3 - q; b = [r[(q & 1) * 8:(q & 1) * 8 + 8] for r in w[(q >> 1) * 8:(q >> 1) * 8 + 8]]
        rock[k], rock[4 + k] = rock[4 + k], tile([list(r) for r in b]) | WOOD << 12; mt[i - 512] = tuple(rock); at[i - 512] = 0x1000
    for q, i in enumerate(PIECES['honey']): add(i, Y.honey()[q], WOOD, GEN.metatiles[0x1DC + q], GEN.attrs[0x1DC + q])
    if len(tiles) > 496: sys.exit('gTileset_Tiksi is full')
    return tiles, pals, mt, at, north


TILES, PALS, META, ATTR, NORTH = high_road(*tiksi())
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
    for t, (tiles, mt, at) in towns()[0].items():
        o[f'secondary/{t}/metatiles.bin'] = b''.join(struct.pack('<8H', *m) for m in mt); o[f'secondary/{t}/metatile_attributes.bin'] = struct.pack('<%dH' % len(at), *at)
        f = f'{D}/secondary/{t}/tiles.png'; im = Image.open(f); raw = open(f, 'rb').read(); old = im.tobytes()
        for k in (SHOP_TILES if t == 'ube_city' else BUSH_TILES).values():
            for y in range(8):
                for x in range(8): im.putpixel(((k - 512) % 16 * 8 + x, (k - 512) // 16 * 8 + y), tiles[k - 512][y][x])
        b = io.BytesIO(); im.save(b, 'PNG', bits=4); o[f'secondary/{t}/tiles.png'] = raw if im.tobytes() == old else b.getvalue()
    im = Image.new('P', (128, (len(TILES) + 15) // 16 * 8)); im.putpalette([v for c in PALS[STONE] for v in c])
    for t, px in enumerate(TILES):
        for y in range(8):
            for x in range(8): im.putpixel((t % 16 * 8 + x, t // 16 * 8 + y), px[y][x])
    b = io.BytesIO(); im.save(b, 'PNG', bits=4); o['secondary/tiksi/tiles.png'] = b.getvalue()
    return o


def install():
    log = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'installed.json'); had = json.load(open(log)) if os.path.exists(log) else {}
    h = lambda b: hashlib.sha1(b).hexdigest(); new = files()
    ours = lambda f: not f.startswith(('secondary/ube_city/', 'secondary/dewford/'))   # those two are only added to, so an edit there is kept
    edited = [f for f in new if ours(f) and os.path.exists(f'{D}/{f}') and h(open(f'{D}/{f}', 'rb').read()) not in (had.get(f), h(new[f]))]
    if edited: sys.exit('edited since they were installed, so nothing was written: ' + ', '.join(edited))
    for f, b in new.items():
        os.makedirs(os.path.dirname(f'{D}/{f}'), exist_ok=True); open(f'{D}/{f}', 'wb').write(b)
    had.update({f: h(b) for f, b in new.items()}); json.dump(had, open(log, 'w'), indent=1)          # the other scripts here keep their own files' hashes in it too
    print('installed', len(new), 'files')


if __name__ == '__main__':
    print('tiles', len(TILES), 'of 512; metatiles', len(META), 'of 512, sand twins', len(NORTH))
    s = Set(); cols = 8; ids = range(512, 512 + len(META)); k = 32; half = (len(META) + 15) // 16 * 1
    rows = (len(META) + 7) // 8; split = (rows + 2) // 3; im = Image.new('RGB', (3 * (cols * k + 16), split * k), (30, 30, 30))
    for i, m in enumerate(ids):
        r = i // 8; im.paste(s.img(m).resize((k, k), 0), (r // split * (cols * k + 16) + i % 8 * k, r % split * k))
    im.save(os.path.join(OUT, 'tileset.png')); print(im.size)
    if '--install' in sys.argv: install()
