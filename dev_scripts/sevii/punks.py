"""The punks' den: Team Rocket's old warehouse on Five Isle Meadow (S4), square for square the room it was, painted over by local kids.

gTileset_PunkDen is gTileset_BikeShop with what this room doesn't use thrown out, so its walls, crates and machines are the same. The paint goes only on the
fronts of walls and crates, which face the player, so it lies flat. The sofa, the stereo, the stools and the litter are solids (tile_depth).
The tags are in the region's made-up letters (dev_scripts/gateways/sign_font.txt). usage: .venv/bin/python -B dev_scripts/sevii/punks.py [shot.png]
"""
import json, math, struct, sys
from PIL import Image
import kit as K
from depth_kit import Art, Stage, chamfer, oval, turned, depth, floor_shade

ID, NAME, W, H = 'LAYOUT_FIVE_ISLAND_ROCKET_WAREHOUSE', 'FiveIsland_RocketWarehouse', 30, 28
h = lambda s: tuple(int(s[i:i + 2], 16) // 8 * 8 for i in (0, 2, 4))     # noqa: E731
INK, WHITE = h('414a6a'), h('ffffff')
TAN, RIVET, FOOT, LIP, FLOORS = h('acac8b'), h('cdcdb4'), h('947b6a'), h('eeeede'), [h(c) for c in ('83948b', 'acbdac', 'cdcdcd', 'd5ded5')]
PINK, PINK2, PINK0, CYAN, CYAN2, GOLD, GOLD2, PLUM, RED = [h(c) for c in ('d9529c', '94396b', 'f69cc5', '5abdc5', '31738b', 'f6c552', 'cd7b31', '7b5a9c', 'bd4141')]
WALL = [INK, FOOT, TAN, RIVET, LIP, PINK, PINK2, PINK0, CYAN, CYAN2, GOLD, GOLD2, PLUM, RED, WHITE]
SOFA = [h(c) for c in ('d5846a', 'b45a52', '8b4152', '5a3148')]; TIN = [h(c) for c in ('bdc5cd', '8b94a4', '5a6273', '394152')]
THINGS = [INK, *FLOORS, WHITE, *SOFA, *TIN[:3], GOLD, CYAN]
CRATE = [h(c) for c in ('9c735a', 'd5a44a', 'f6c55a', 'f6e67b')]
FONT = {}
for _l in K.rd('dev_scripts/gateways/sign_font.txt').split('\n'):
    if _l[:1] == ':': _k = _l[1:]; FONT[_k] = []
    elif _l and _l[:2] != '//': FONT[_k].append(_l)


# ---------------------------------------------------------------- paint
def piece(word, size=2, ink=(PINK, PINK0, PINK2), halo=CYAN, wild=1.0):
    """a word in fat letters that lean on each other: lit along the top, dark at the foot, a line round it and a halo round that. {(x, y): colour}"""
    solid = set(); x0 = 4
    for i, c in enumerate(word):
        g = FONT[c]; up = round(wild * math.sin(i * 2.1) * 1.5)
        for j, r in enumerate(g):
            for k, v in enumerate(r):
                if v == '#':
                    for a in range(size + 1):
                        for b in range(size): solid.add((x0 + k * size + a + (6 - j) // 3, 3 + j * size + b + up))
        x0 += len(g[0]) * size + 1
    out = {}
    for x, y in solid:
        out[x, y] = ink[1] if (x, y - 1) not in solid else ink[2] if (x, y + 1) not in solid or (x + 1, y) not in solid else ink[0]
    edge = {(x + i, y + j) for x, y in solid for i in (-1, 0, 1) for j in (-1, 0, 1)} - solid
    for p in edge: out[p] = INK
    if halo:
        for p in {(x + i, y + j) for x, y in edge for i, j in ((-1, 0), (1, 0), (0, 1), (0, -1), (1, 1), (2, 1))} - edge - solid: out[p] = halo
    return out


def tag(word, c):
    """quick letters, a finger wide, with a line under them"""
    out = {}; x0 = 0
    for i, w in enumerate(word):
        for j, r in enumerate(FONT[w]):
            for k, v in enumerate(r):
                if v == '#': out[x0 + k + (6 - j) // 3, j + i % 2] = c
        x0 += len(FONT[w][0]) + 1
    for x in range(-1, x0 + 2): out[x, 9 + (x > x0 // 2)] = c
    return out


def rows(art, key): return {(x, y): key[v] for y, r in enumerate(art) for x, v in enumerate(r) if v != '.'}


KOFFING = rows(['...kkkkkkk....', '..kppppppPk.c.', '.kppPppppPPk.c', 'kpppppppppPPk.', 'kpwwppppwwpPk.', 'kpwkppppwkpPk.', 'kppppPpppppPk.', 'kpkwkwkwkwkPk.', '.kpkwkwkwkPPk.', 'c.kpppPppPPk..', '.c.kkkkkkkk...'],
               {'k': INK, 'p': PLUM, 'P': PINK2, 'w': WHITE, 'c': CYAN})
CROWN = rows(['g...g...g', 'gg.ggg.gg', 'ggggggggg', 'gogogogog', 'ooooooooo'], {'g': GOLD, 'o': GOLD2})
OLD_R = rows(['rrrrrrr..', 'rrrrrrrr.', 'rrr..rrrr', 'rrr...rrr', 'rrr..rrrr', 'rrrrrrrr.', 'rrrrrrr..', 'rrrrrrr..', 'rrr.rrrr.', 'rrr..rrrr', 'rrr...rrr'], {'r': RED})
FACE = rows(['p....p....', 'pp..ppp...', '..........', '.p.....p..', '..pppppp..', '...ppp....'], {'p': CYAN})


def drips(art, every=5):
    for x, y in [p for p in art if (p[0], p[1] + 1) not in art and p[0] % every == 2]:
        for k in range(1, 2 + x * 7 % 4): art.setdefault((x, y + k), art[x, y])
    return art


def spray(im, x0, y0, art, on=(TAN, RIVET, FOOT)):
    """paint sticks to the fronts of walls and nothing else"""
    px = im.load()
    for (x, y), c in art.items():
        p = x0 + x, y0 + y
        if 0 <= p[0] < im.width and 0 <= p[1] < im.height and px[p][:3] in on: px[p] = (*c, 255)


# ---------------------------------------------------------------- things
def sofa():
    """three seats and a patch, its stuffing coming out: 48x32"""
    a = Art(48, 32); st = Stage(a, 12); L, M, D, X = SOFA
    side = lambda lo, hi: lambda x, z, f: L if f == 'l' else X if f == 'r' or z < 1 else M if z > hi - 2 else D                # noqa: E731
    st.block(chamfer(3, 44, 2, 7, 1), 0, 13, lambda x, y: L if y < 4 or x in (4, 17, 31) else M, side(0, 13))                  # the back
    st.block(chamfer(5, 42, 7, 17, 1), 0, 6, lambda x, y: X if x in (17, 30) else L if y < 10 or x in (6, 18, 31) else M, side(0, 6))
    for x0 in (1, 41): st.block(chamfer(x0, x0 + 5, 5, 17, 2), 0, 9, lambda x, y, x0=x0: L if x < x0 + 3 else M, side(0, 9))   # the arms
    for x, y in oval(6, 4): st.dot(34 + x, 11 + y, 6, GOLD if (x + y) % 2 else L)                                              # the patch
    for x, y in ((9, 12), (10, 12), (11, 13), (10, 11)): st.dot(x, y, 6, WHITE)                                                # and the hole
    depth.sel_out(a, {L: D, M: D, D: X, X: INK, GOLD: D, WHITE: D}, {L: M, M: D}); return a


def stereo():
    """a stereo as wide as a doorway, standing on the floor: 32x32"""
    a = Art(32, 32); st = Stage(a, 18); L, M, D, X = TIN
    for x0, x1 in ((1, 10), (20, 29)): st.block(chamfer(x0, x1, 3, 10, 1), 0, 18, lambda x, y: L if y < 6 else M, lambda x, z, f: M if f == 'l' else X if f == 'r' or z < 1 else D)
    st.block(chamfer(10, 20, 2, 9, 0), 0, 12, lambda x, y: L if y < 5 else M, lambda x, z, f: X if z < 1 else M if z > 9 else D)
    for cx in (5, 24):                                                # two cones in each box, set back: dark at the top, a lit rim below
        for r, z in ((3, 5), (2, 13)):
            for i in range(-r, r + 1):
                for j in range(-r, r + 1):
                    d = math.hypot(i, j)
                    if d <= r + .4: st.dot(cx + i + 1, 11, z + j, X if d > r - .6 and j > 0 else L if d > r - .6 else M if d < 1 else INK)
    for x in range(12, 19): st.dot(x, 10, 9, INK); st.dot(x, 10, 8, (CYAN, GOLD, CYAN, CYAN, GOLD, CYAN, GOLD)[x - 12])          # the lights
    for x in (12, 14, 16, 18): st.dot(x, 10, 5, L); st.dot(x, 10, 3, WHITE if x == 14 else L)
    for x, y in ((13, 4), (14, 4), (15, 5), (16, 5)): st.dot(x, y + 1, 12, WHITE)                                               # a tape left on top
    depth.sel_out(a, {L: D, M: X, D: X, X: INK}, {L: M, M: D}); return a


def litter(k):
    """0: cans, one on its side. 1: a pizza box, open. 2: spray cans, and where they've dripped. 16x16"""
    a = Art(); st = Stage(a, 0); L, M, D, X = TIN
    if k == 0:
        turned(st, 5, 7, [2.2] * 5, 0, (WHITE, SOFA[0], SOFA[1], SOFA[2])); turned(st, 5, 7, [1.6], 5, (L, L, M))
        for i in range(6):
            for z, c in ((0, TIN[2]), (1, CYAN), (2, WHITE)): st.dot(8 + i, 12, z, c)
        st.dot(14, 12, 1, D); st.dot(14, 12, 0, X); st.dot(14, 12, 2, L)
        for x, y in ((2, 13), (3, 13), (3, 14), (12, 4), (13, 5)): st.dot(x, y, 0, WHITE)
    elif k == 1:
        st.block(chamfer(2, 13, 7, 14, 0), 0, 2, lambda x, y: WHITE if x in (2, 13) or y in (7, 14) else GOLD if (x - 7) ** 2 + (y - 11) ** 2 * 2 < 14 and x < 9 else FLOORS[2], lambda x, z, f: M)
        for x in range(2, 14):
            for z in range(2, 7): st.dot(x, 6, z, WHITE if z == 6 or x == 2 else FLOORS[3])
        for x, y in ((5, 10), (7, 12), (5, 12)): st.dot(x, y, 2, SOFA[1])
    else:
        for x, y in oval(9, 5): st.dot(x + 5, y + 9, 0, CYAN)
        for x, y in ((3, 12), (4, 13), (14, 12), (12, 7)): st.dot(x, y, 0, CYAN)
        for cx, cy, c in ((4, 8, GOLD), (9, 10, SOFA[1])):
            turned(st, cx, cy, [2.0] * 6, 0, (WHITE, c, c, D)); turned(st, cx, cy, [1.2, .9], 6, (L, M, D))
    depth.sel_out(a, {WHITE: D, L: D, M: D, GOLD: SOFA[2], SOFA[0]: SOFA[2], SOFA[1]: SOFA[3], FLOORS[2]: D}, {WHITE: M, L: M}); return a


def flat():
    """the sofa and the stereo as anybody would first draw them, for comparison"""
    a = Art(48, 32); a.rect(2, 8, 45, 28, INK); a.rect(3, 9, 44, 16, SOFA[1]); a.rect(3, 18, 44, 27, SOFA[1])
    b = Art(32, 32); b.rect(1, 8, 30, 28, INK); b.rect(2, 9, 29, 27, TIN[1])
    for cx in (7, 24):
        for x, y in oval(8, 8): b.put(cx - 4 + x, 14 + y, INK)
    return a, b


# ---------------------------------------------------------------- the room
FLOOR_AT = (1, 19)
BIKES = {(26, 16): (0x24D, 0x24E), (25, 23): (0x253, 0x254)}             # Bike Shop's own, on this floor
PLACES = dict(sofa=(8, 18), stereo=(11, 20))                           # top left squares. Litter: LITTER
LITTER = {(7, 20): 0, (10, 21): 1, (4, 10): 2, (14, 12): 0, (25, 15): 2, (16, 25): 1, (2, 9): 0}
TAGGED = {(5, 18): 0, (11, 17): 1, (17, 17): 0, (7, 22): 1, (24, 21): 1, (10, 24): 0, (13, 24): 1, (5, 12): 1, (11, 5): 0, (3, 5): 1}


def paint(im):
    spray(im, 49, 120, drips(piece('kuvo', 2))); spray(im, 108, 122, KOFFING)                                                  # Zed's, the long wall
    spray(im, 162, 122, tag('tek', PLUM)); spray(im, 181, 121, CROWN); spray(im, 218, 121, drips(piece('a', 1, (GOLD, WHITE, GOLD2), None))); spray(im, 233, 121, tag('i', RED))
    spray(im, 50, 9, KOFFING); spray(im, 66, 10, tag('aro', CYAN2)); spray(im, 88, 9, drips(CROWN)); spray(im, 128, 9, tag('e', RED)); spray(im, 160, 10, tag('uk', PINK)); spray(im, 200, 9, FACE)
    spray(im, 238, 8, OLD_R); spray(im, 236, 10, FACE); spray(im, 234, 15, tag('ke', CYAN2)); spray(im, 254, 9, drips(piece('ok', 1, (GOLD, WHITE, GOLD2), None))); spray(im, 280, 10, tag('va', PINK))
    spray(im, 400, 9, drips(CROWN)); spray(im, 418, 10, tag('to', PLUM))
    spray(im, 393, 121, KOFFING); spray(im, 410, 122, tag('it', PINK))
    spray(im, 350, 200, drips(piece('ta', 2, (CYAN, WHITE, CYAN2), PLUM))); spray(im, 380, 202, tag('e', RED)); spray(im, 420, 202, tag('uva', PINK))
    spray(im, 313, 249, drips(piece('ko', 1, (PINK, PINK0, PINK2), None))); spray(im, 334, 250, tag('v', CYAN2)); spray(im, 316, 297, drips(CROWN)); spray(im, 328, 298, tag('ek', PLUM))
    spray(im, 314, 346, tag('oto', CYAN2)); spray(im, 318, 393, KOFFING)
    spray(im, 22, 424, drips(piece('tokevi', 2, (GOLD, WHITE, GOLD2), PINK2), 7)); spray(im, 112, 426, KOFFING); spray(im, 130, 426, tag('are', RED))
    spray(im, 152, 424, drips(piece('uk', 2, (CYAN, WHITE, CYAN2), None))); spray(im, 190, 426, tag('ito', PINK)); spray(im, 214, 425, CROWN); spray(im, 226, 426, tag('vek', PLUM))
    spray(im, 250, 424, drips(piece('ko', 2, (PLUM, PINK0, PINK2), GOLD))); spray(im, 284, 427, FACE)


def floor_paint():
    """what somebody has sprayed on the floor with a whole can: a Koffing, as wide as a car. 48x48"""
    out = {}
    for x in range(48):
        for y in range(48):
            d = math.hypot(x - 23, (y - 23) * 1.15)
            if 18.5 <= d <= 21 or (math.hypot(x - 15, (y - 18) * 1.1) < 3.2 or math.hypot(x - 31, (y - 18) * 1.1) < 3.2) or (12 <= x <= 34 and abs(y - 31 - (3 if x % 6 < 3 else 0)) < 1.3): out[x, y] = CYAN
    for x, y in ((3, 6), (4, 7), (44, 9), (42, 40), (4, 38), (45, 11), (8, 43)): out[x, y] = CYAN
    return out


def main():
    sys.path.insert(0, K.P('dev_scripts/rail_tileset')); f = K.P('data/layouts', NAME, 'map.bin')
    orig = __import__('subprocess').run(['git', 'show', '6dc7ee0f5e:data/layouts/%s/map.bin' % NAME], capture_output=True, cwd=K.ROOT, check=True).stdout
    g = [list(struct.unpack('<30H', orig[y * 60:y * 60 + 60])) for y in range(H)]; s = K.Set('bike_shop', 'punk_den', 'general')
    room = Image.new('RGB', (W * 16, H * 16))
    for y in range(H):
        for x in range(W): s.pair.render_meta(room, g[y][x] & 1023, x * 16, y * 16)
    room = room.convert('RGBA'); new = room.copy(); new.putdata([(*[v // 8 * 8 for v in p[:3]], 255) for p in new.getdata()]); clean = new.copy()
    s.keep({v & 1023 for r in g for v in r if v & 1023 >= 512} | {i for b in BIKES.values() for i in b})
    s.palette(12, [(0, 0, 0)] + WALL); s.palette(11, [(0, 0, 0)] + THINGS + [(0, 0, 0)] * (15 - len(THINGS))); s.pals[8][13], s.pals[8][14] = PINK, CYAN
    assert len(THINGS) <= 15 and len(WALL) <= 15, (len(THINGS), len(WALL)); known = {}

    def part(im, x, y): return im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))

    def use(x, y, pic, pal, hard):
        """only the quarters that have changed get the new palette. The rest of the square stays as it was"""
        was = g[y][x] & 1023; old, k = part(clean, x, y), (pic.tobytes(), pal, was)
        if k not in known:
            m, e = list(s.pair.meta(was)), s.cut(pic, pal)
            for q in range(4):
                box = (q % 2 * 8, q // 2 * 8, q % 2 * 8 + 8, q // 2 * 8 + 8)
                if pic.crop(box).tobytes() != old.crop(box).tobytes(): m[q], m[q + 4] = e[q], 0
            known[k] = s.add(tuple(m[:4]), tuple(m[4:]), None, (s.pair.p.attrs + s.attrs)[was] & 0xF000 if was < 512 else s.attrs[was - 512] & 0xF000)
        g[y][x] = known[k] | (g[y][x] & 0xF000 | 0x0C00 * hard)
    paint(new); px, cl = new.load(), clean.load()
    for y in range(0, H * 16, 8):                                      # no paint on a quarter that has something else in it
        for x in range(0, W * 16, 8):
            if {cl[x + i, y + j][:3] for i in range(8) for j in range(8)} - set(WALL):
                for i in range(8):
                    for j in range(8): px[x + i, y + j] = cl[x + i, y + j]
    print('palettes in use', sorted({e >> 12 for m in s.metas for e in m if e & 1023}))
    for y in range(H):
        for x in range(W):
            if part(new, x, y).tobytes() != part(clean, x, y).tobytes(): use(x, y, part(new, x, y), 12, bool(g[y][x] & 0xC00))
    fl = clean.copy(); px = fl.load(); X, Y = FLOOR_AT
    for (x, y), c in floor_paint().items():
        if px[X * 16 + x, Y * 16 + y][:3] in FLOORS[1:] and (x * 7 + y * 13) % 11: px[X * 16 + x, Y * 16 + y] = (*c, 255)
    for y in range(Y, Y + 3):
        for x in range(X, X + 3):
            assert not g[y][x] & 0xC00, (x, y)
            if part(fl, x, y).tobytes() != part(clean, x, y).tobytes(): use(x, y, part(fl, x, y), 11, False)
    # tags on crates: a cross, or a letter
    for (x, y), k in TAGGED.items():
        p = part(clean, x, y); px = p.load(); art = {(5 + i, 8 + j): PINK if k else CYAN for j, r in enumerate(FONT['t' if k else 'k']) for i, v in enumerate(r) if v == '#'} if k else {q: PINK for i in range(6) for q in ((5 + i, 8 + i), (10 - i, 8 + i))}
        for (i, j), c in art.items():
            if px[i, j][:3] in CRATE: px[i, j] = (*c, 255)
        assert g[y][x] & 0xC00, (x, y); use(x, y, p, 8, True)
    # the things, over the floor, with one shade for everything
    for n, (x, y) in PLACES.items():
        a = dict(sofa=sofa, stereo=stereo)[n](); w, hh = a.w // 16, a.h // 16; base = {(i, j) for j in range(a.h) for i in range(a.w) if a.px[j][i] and j > a.h - 12}; under = clean.crop((x * 16, y * 16, (x + w) * 16, (y + hh) * 16)); px = under.load()
        for p in floor_shade(a, base, 2): px[p] = (*FLOORS[0 if px[p][:3] == FLOORS[0] else 1], 255)
        under.alpha_composite(a.img())
        for j in range(hh):
            for i in range(w):
                assert not g[y + j][x + i] & 0xC00, (n, x + i, y + j)
                use(x + i, y + j, under.crop((i * 16, j * 16, i * 16 + 16, j * 16 + 16)), 11, j > 0)
    for (x, y), k in LITTER.items():
        assert not g[y][x] & 0xC00, (x, y); a = litter(k); u = part(clean, x, y); px = u.load()
        for p in floor_shade(a, {(i, j) for j in range(16) for i in range(16) if a.px[j][i]}, 1): px[p] = (*FLOORS[0 if px[p][:3] == FLOORS[0] else 1], 255)
        u.alpha_composite(a.img()); use(x, y, u, 11, False)
    for (x, y), b in BIKES.items():
        for i in (0, 1):
            assert not g[y][x + i] & 0xC00, (x + i, y); g[y][x + i] = s.add(s.pair.meta(g[y][x + i] & 1023)[:4], s.pair.meta(b[i])[4:]) | 0x3C00
    s.save(); cells = [v for r in g for v in r]; open(f, 'wb').write(struct.pack('<%dH' % len(cells), *cells))
    open(K.P('data/layouts', NAME, 'border.bin'), 'wb').write(struct.pack('<4H', *[0x208 | 0x400] * 4))     # it was a bit of wall, over and over
    f = 'data/layouts/layouts.json'; t = K.rd(f); i = t.index('"id": "%s"' % ID); j = t.index('}', i); K.wr(f, t[:i] + t[i:j].replace('gTileset_BikeShop', 'gTileset_PunkDen') + t[j:])
    K.tileset('PunkDen', 'punk_den', note="the punks' den in the old Rocket Warehouse (dev_scripts/sevii/punks.py)")
    print(len(s.metas), 'metatiles', len(s.tiles), 'tiles', len(s.free), 'free'); return s, cells, g, clean


def people():
    from kit import obj, sign
    from phase2 import trainer
    note = 'Sevii: the punks in the Rocket Warehouse'
    trainer('DOYLE', 'Doyle', 'Biker Frlg', 'Biker Frlg', 'Male', 'Intense', [('Weezing', 60, 'Sludge Bomb, Will-O-Wisp, Assurance, Explosion', 'Levitate'), ('Scrafty', 61, 'Crunch, Drain Punch, Dragon Dance, Head Smash', 'Intimidate')], note)
    trainer('KAZ', 'Kaz', 'Punk', 'Punk', 'Male', 'Intense', [('Toxtricity-Amped', 61, 'Overdrive, Sludge Bomb, Boomburst, Protect', 'Punk Rock'), ('Obstagoon', 61, 'Night Slash, Facade, Obstruct, Parting Shot', 'Guts')], note)
    trainer('MOSS', 'Moss', 'Biker Frlg', 'Biker Frlg', 'Male', 'Intense', [('Revavroom', 61, 'Gunk Shot, Iron Head, Shift Gear, High Horsepower'), ('Arbok', 61, 'Gunk Shot, Crunch, Glare, Earthquake', 'Intimidate')], note)
    trainer('RUDI', 'Rudi', 'Punk', 'Punk', 'Male', 'Intense', [('Garbodor', 61, 'Gunk Shot, Body Slam, Toxic Spikes, Explosion'), ('Krookodile', 62, 'Earthquake, Crunch, Stone Edge, Swagger', 'Intimidate')], note)
    trainer('ZED', 'Zed', 'Punk', 'Punk', 'Male', 'Intense', [('Grafaiai', 62, 'Gunk Shot, Knock Off, U-turn, Encore', 'Prankster'), ('Muk-Alola', 62, 'Gunk Shot, Crunch, Minimize, Shadow Sneak', 'Poison Touch')], note)
    f = f'data/maps/{NAME}/map.json'; d = json.loads(K.rd(f)); E = NAME + '_EventScript_'; B = 'FiveIsland_Meadow_EventScript_'
    d['object_events'] = [obj('BIKER', 24, 17, E + 'Doyle', 'FACE_DOWN', trainer='NORMAL', sight=4), obj('PUNK', 16, 20, E + 'Kaz', 'LOOK_AROUND', trainer='NORMAL', sight=3), obj('BIKER', 3, 15, E + 'Moss', 'FACE_DOWN_AND_UP', trainer='NORMAL', sight=3),
        obj('PUNK', 16, 11, E + 'Rudi', 'FACE_DOWN', trainer='NORMAL', sight=3), obj('PUNK', 5, 9, E + 'Zed', 'FACE_UP', id='LOCALID_WAREHOUSE_ZED'), obj('PUNK', 9, 19, E + 'Osk'), obj('PUNK', 25, 10, E + 'Nev', 'FACE_UP')] + [o for o in d['object_events'] if o['graphics_id'] == 'OBJ_EVENT_GFX_ITEM_BALL']
    solid = struct.unpack('<%dH' % (W * H), open(K.P('data/layouts', NAME, 'map.bin'), 'rb').read()); s = [o for o in d['bg_events'] if o['type'] != 'sign']
    s += [sign(x, y, E + 'Crate') for x, y in ((4, 3), (5, 3), (7, 5), (8, 5), (10, 5), (11, 5), (10, 17), (11, 17), (12, 16), (5, 15), (5, 20))] + [sign(x, 8, E + 'Graffiti', 'NORTH') for x in (3, 4, 5, 6, 7, 10, 14)] + [sign(x, 13, E + 'Graffiti', 'NORTH') for x in (22, 23, 26, 27)]
    s += [sign(15, 1, E + 'OldSign', 'NORTH'), sign(11, 21, E + 'Stereo'), sign(12, 21, E + 'Stereo'), sign(15, 10, E + 'HolonCrate'), sign(26, 8, E + 'Computer', 'NORTH')]; d['bg_events'] = s
    for b in s: assert b['type'] != 'sign' or solid[b['y'] * W + b['x']] & 0xC00, b
    for o in d['object_events']: assert not solid[o['y'] * W + o['x']] & 0xC00 or o['script'].endswith('Osk'), o
    K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    f = 'data/maps/FiveIsland_Meadow/map.json'; d = json.loads(K.rd(f))
    for o in d['object_events']:
        for a, b in (('Rocket1', 'Punk1'), ('Rocket2', 'Punk2'), ('Rocket3', 'Punk3')):
            if o['script'] == B + a: o.update(script=B + b, graphics_id='OBJ_EVENT_GFX_PUNK')
    d['bg_events'] = [b for b in d['bg_events'] if not b.get('script', '').endswith('WarehouseDoor')]; K.wr(f, json.dumps(d, indent=2, ensure_ascii=False) + '\n')


if __name__ == '__main__':
    s, cells, g, clean = main(); people()
    if len(sys.argv) > 1: s.draw(cells, W, 2).save(sys.argv[1])
