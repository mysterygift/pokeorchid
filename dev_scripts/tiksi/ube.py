"""Tiksi phase 3: Ube City filled in, and the two floors of the Silph Co. Tiksi Sales Office. Drawings only, from tiles already in the game.

usage: .venv/bin/python -B dev_scripts/tiksi/ube.py                draws dev_scripts/tiksi/mockups/{ube_city,silph_co}.png
       .venv/bin/python -B dev_scripts/tiksi/ube.py --install city  puts the new buildings on Ube's map, or --install silph writes the two floors
"""
import struct, sys
from tk import *

TS = os.path.join(ROOT, 'data', 'tilesets')


def ube():
    t = Tiles('ube_city')
    for n in range(16): t.pals[n] = [tuple(c) for c in tsio.load_pal(f"{TS}/{'primary/general_tiksi' if n < 6 else 'secondary/ube_city_tiksi'}/palettes/{n:02d}.pal")]
    return t


ROW = lambda a, n: list(range(a, a + n))
SHOP = [ROW(0x248, 6), ROW(0x250, 6), ROW(0x258, 6), ROW(0x260, 6)]                              # the red shop with the striped awning
FLATS = [[0x28B, 0x28C, 0x28C, 0x28C, 0x28C, 0x28C, 0x28D], [0x293, 0x294, 0x294, 0x294, 0x294, 0x294, 0x295],
         ROW(0x298, 7), ROW(0x2A0, 7), ROW(0x2A8, 7), ROW(0x2B0, 7)]                              # sandstone flats, two wings
GLASS = [ROW(0x268, 5), ROW(0x270, 5), ROW(0x278, 5), ROW(0x280, 5)]
PAVE, ROAD = 0x2BB, 0x2F9


def city(extra=True):
    l, v = layout('UbeCity'); w, h = l['width'], l['height']; g = [[v[y * w + x] & 1023 for x in range(w)] for y in range(h)]
    def put(rows, x, y):
        for j, r in enumerate(rows):
            for i, m in enumerate(r): g[y + j][x + i] = m
    if extra:
        put(SHOP, 3, 12); put(FLATS, 10, 18)
        for x in (15, 16): g[17][x] = ROAD
        for x, y in ((9, 23), (17, 23), (2, 15), (9, 15), (20, 16), (27, 16), (18, 23), (2, 10), (28, 10), (22, 20)): g[y][x] = 0x2C0 if g[y][x] == PAVE else g[y][x]
    return g


def paint(t, g):
    o = Image.new('RGB', (len(g[0]) * 16, len(g) * 16), (0, 0, 0))
    for y, r in enumerate(g):
        for x, m in enumerate(r):
            for q in (m if isinstance(m, tuple) else (m,)):
                im = t.img(*q) if isinstance(q, tuple) else t.img(q); o.paste(im, (x * 16, y * 16), im)
    return o


# ---- Silph Co. ---------------------------------------------------------------------------------------------------------------------------------
FLOOR, SIDE = 0x252, 0x272
STAIR = [[0x27C, 0x27D, 0x27E], [0x284, 0x285, 0x286], [0x28C, 0x28D, 0x28E]]
SHELF = [[0x22C, 0x22D], [0x234, 0x235]]
PCS = [[0x260, 0x261], [0x253, 0x254], [0x28A, 0x28B]]
PC = [[0x288, 0x289], [0x290, 0x291], [0x298, 0x299]]


def room(w, h):
    g = [[FLOOR] * w for _ in range(h)]
    for x in range(w): g[0][x], g[1][x], g[2][x] = 0x25F, 0x267, 0x27A
    for y in range(3, h): g[y][0] = SIDE
    g[2][0] = 0x26A
    return g


def put(g, rows, x, y):
    for j, r in enumerate(rows):
        for i, m in enumerate(r):
            if m is not None: g[y + j][x + i] = m


def wall(g, x0, x1, y):
    """a partition with its front showing: rows y to y + 2"""
    for x in range(x0, x1 + 1): g[y][x], g[y + 1][x], g[y + 2][x] = 0x25F, 0x267, 0x27A


def box(m): return (FLOOR, (m, (1,)))


TABLE = [[0x293, 0x294, 0x295], [0x29B, 0x29C, 0x29D]]
LONG = [[0x293, 0x294, 0x294, 0x295], [0x29B, 0x29C, 0x29C, 0x29D]]


def boxes(rows): return [[box(m) if m else None for m in r] for r in rows]


def first():
    g = room(16, 12)
    put(g, STAIR, 12, 0); put(g, SHELF, 1, 1); put(g, SHELF, 3, 1); put(g, SHELF, 8, 1)
    put(g, boxes(LONG), 5, 4); g[3][11] = box(0x22E)
    put(g, boxes(TABLE), 1, 5); put(g, boxes(TABLE), 1, 8)                                        # the sample tables
    put(g, boxes([[0x22E]]), 4, 3)
    for x, y, m in ((10, 8, 0x25E), (12, 8, 0x256), (10, 10, 0x25E), (12, 10, 0x256)): g[y][x] = m
    for y in (8, 10): g[y][11] = box(0x24D)
    g[11][6], g[11][9] = 0x25D, 0x25D; g[11][7], g[11][8] = 0x206, 0x207; g[11][15] = 0x25D; g[3][15] = box(0x22E)
    return g


def second():
    g = room(16, 12)
    put(g, STAIR, 12, 0); put(g, SHELF, 1, 1); put(g, SHELF, 3, 1); put(g, PC, 8, 0)
    put(g, PCS, 9, 4); put(g, PCS, 13, 4); g[5][8], g[5][11], g[5][15] = 0x25E, 0x256, 0x256       # the sales desks
    put(g, PCS, 9, 8); g[9][8], g[9][11] = 0x25E, 0x256
    wall(g, 0, 3, 6); g[6][0] = 0x25F                                                          # the manager's corner
    for y in (6, 7): g[y][4] = 0x270 if y == 6 else 0x278
    g[8][0] = 0x26A
    for x, y, m in ((6, 4, 0x24A), (5, 4, 0x24A), (5, 3, 0x22A), (13, 10, 0x24A), (14, 10, 0x242), (14, 9, 0x231), (15, 10, 0x242), (15, 9, 0x231), (13, 11, 0x24A), (6, 3, 0x22A)): g[y][x] = box(m)
    put(g, boxes(TABLE), 1, 9); 
    g[11][0] = 0x25D; g[3][1] = FLOOR; g[11][6] = 0x25D
    return g


def ball(im, x, y):
    b = Image.open(os.path.join(ROOT, 'graphics', 'object_events', 'pics', 'misc', 'ball_poke.png')); a = b.convert('RGBA'); z = Image.new('L', b.size); z.putdata([255 if v else 0 for v in b.tobytes()]); a.putalpha(z)
    a = a.crop((0, 0, 16, a.height)); im.paste(a, (x * 16, y * 16 + 16 - a.height), a)


def install_city():
    """the awning shop, the flats, the shrubs and the office's door. Squares that already have them are left alone"""
    l, v = layout('UbeCity'); w = l['width']; g = city(); v = list(v)
    for y, r in enumerate(g):
        for x, m in enumerate(r):
            if m != v[y * w + x] & 1023: v[y * w + x] = m | (0x3000 if m in (PAVE, ROAD) else 0x400)
    v[9 * w + 22] = 0x3B0                                        # the office's door: open, at no height
    open(os.path.join(ROOT, l['blockdata_filepath']), 'wb').write(struct.pack('<%dH' % len(v), *v)); print('installed UbeCity')


SILPH = {'UbeCity_SilphCo_1F': first, 'UbeCity_SilphCo_2F': second}
WALK = {(13, 1): 0, (13, 2): 3}                                  # the stairs, and the step in front of them


def install_silph():
    """gTileset_SilphCoTiksi (the lab's tiles with its furniture on this office's floor) and the two floors. Stops if a floor has been edited since"""
    import hashlib, json
    h = lambda b: hashlib.sha1(b).hexdigest(); log = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'installed_maps.json'); had = json.load(open(log))
    L = tsio.Tileset('secondary/lab'); mt, at, own = [tuple(m) for m in L.metatiles], list(L.attrs), {}
    def number(m):
        if isinstance(m, int): return m
        t = m[1][0]
        if not any(L.metatiles[t - 512][4:]): return m[0]
        if t not in own: own[t] = 512 + len(mt); mt.append(tuple(L.metatiles[FLOOR - 512][:4]) + tuple(L.metatiles[t - 512][4:])); at.append(L.attrs[t - 512])
        return own[t]
    out = {}
    for name, f in SILPH.items():
        g = f(); v = []
        for y, r in enumerate(g):
            for x, m in enumerate(r):
                n = number(m); up = WALK.get((x, y))
                if up is None: up = 0 if n in (0x206, 0x207) else 3 if n in (FLOOR, SIDE) or (name.endswith('2F') and y == 8 and 1 <= x <= 3) else None
                v.append(n | 0x400 if up is None else n | up << 12)
        out[name] = struct.pack('<%dH' % len(v), *v)
    d = lambda n: os.path.join(ROOT, 'data', 'layouts', n)
    for n, b in out.items():
        if os.path.exists(d(n) + '/map.bin') and h(open(d(n) + '/map.bin', 'rb').read()) not in (had.get(n), h(b)): sys.exit(n + ' was edited since it was last written, so nothing was changed')
    for n, b in out.items():
        os.makedirs(d(n), exist_ok=True); open(d(n) + '/map.bin', 'wb').write(b); open(d(n) + '/border.bin', 'wb').write(struct.pack('<4H', *[0x201] * 4)); had[n] = h(b)
    t = os.path.join(TS, 'secondary', 'silph_co_tiksi'); os.makedirs(t, exist_ok=True)
    open(t + '/metatiles.bin', 'wb').write(b''.join(struct.pack('<8H', *m) for m in mt)); open(t + '/metatile_attributes.bin', 'wb').write(struct.pack('<%dH' % len(at), *at))
    json.dump(had, open(log, 'w'), indent=1); print('installed the Silph Co. office,', len(own), 'pieces added to the lab')


if __name__ == '__main__':
    if '--install' in sys.argv: {'city': install_city, 'silph': install_silph}[sys.argv[sys.argv.index('--install') + 1]](); sys.exit()
    t = ube(); c = paint(t, city())
    for p in (('man_3', 20, 11), ('woman_5', 8, 10), ('old_man', 16, 17), ('boy_1', 13, 14), ('devon_employee', 24, 10), ('hawker_f', 7, 16), ('man_4', 14, 24), ('woman_2', 25, 24)): person(c, *p)
    c.save(OUT + '/ube_city.png')
    t = Tiles('lab', 'building'); a, b = paint(t, first()), paint(t, second())
    for x, y in ((1, 5), (2, 5), (3, 5), (1, 8), (3, 8)): ball(a, x, y)
    for p in (('devon_employee', 6, 3), ('scientist_1', 4, 7), ('gentleman', 12, 7), ('port_worker', 14, 5)): person(a, *p)
    for p in (('devon_employee', 12, 6), ('scientist_1', 7, 8), ('gentleman', 2, 8), ('woman_5', 6, 10)): person(b, *p)
    o = Image.new('RGB', (a.width * 2 + 24, a.height), (24, 26, 34)); o.paste(a, (0, 0)); o.paste(b, (a.width + 24, 0)); o.save(OUT + '/silph_co.png'); print(o.size)
