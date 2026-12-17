"""Janine's Gym, Three Island: the Bramble Garden (S3). Timah Gym's walled garden with raked gravel, clipped hedges, thorns and five flower beds.

Five people look like Janine, one to a bed, and exactly two of them tell the truth (STATEMENTS; solve() finds the one answer that fits). Thorns
join the alcoves: they can be pushed through, and they poison the team (SeviiBrambleGarden_Thorns in src/sevii_gyms.c).
The hedges, thorns and beds are solids (tile_depth's Stage) drawn over the whole room, then cut into squares.
usage: .venv/bin/python -B dev_scripts/sevii/bramble_garden.py [shot.png]
"""
import itertools, random, sys
from collections import deque
from PIL import Image
import kit as K
from depth_kit import *

ROOM = """
##RRR##PPP##BBB##
#.....%...%.....#
#.#####...#####.#
#.#WWW##.##YYY#.#
#.#....%.%....#.#
#.#.####.####.#.#
#.#.#.......#.#.#
#...%.#####.%...#
#.###.......###.#
#.###.#####.###.#
#...............#
#.####.....####.#
#...............#
#####.......#####
#####.......#####
""".split()
BEDS = 'RPBWY'
STATEMENTS = {'R': ('is', 'P'), 'P': ('isnt', 'W'), 'B': ('janine lies',), 'W': ('or', 'P', 'Y'), 'Y': ('lies', 'B')}     # what the one at each bed says


def holds(s, janine, true):
    k, *a = s
    return {'is': lambda: janine == a[0], 'isnt': lambda: janine != a[0], 'or': lambda: janine in a, 'lies': lambda: not true[a[0]], 'janine lies': lambda: not true[janine]}[k]()


def solve(tellers=2):
    """every (bed Janine's at, who's telling the truth) that fits"""
    out = []
    for j in BEDS:
        for t in itertools.combinations(BEDS, tellers):
            true = {b: b in t for b in BEDS}
            if all(holds(STATEMENTS[b], j, true) == true[b] for b in BEDS): out.append((j, t))
    return out


# ---------------------------------------------------------------- colours
PLUM, BROWN, TAN = (98, 65, 82), (131, 90, 90), (156, 115, 115)
G0, G1, G2, G3, G4 = (180, 255, 131), (156, 222, 115), (131, 197, 98), (57, 139, 49), (57, 82, 0)
DEEP = (41, 123, 57)
GRAVEL, RAKE, SHADE, GLINT = (222, 222, 206), (205, 205, 189), (172, 172, 164), (238, 238, 230)
STONE, STONE_LIT, STONE_MID, STONE_DARK = (189, 189, 189), (222, 222, 222), (148, 148, 156), (106, 106, 123)
PAL6 = {11: RAKE, 12: SHADE, 13: RAKE, 14: GRAVEL, 15: GLINT}         # Timah's sand, now raked gravel
PAL12 = [(255, 0, 255), G4, (131, 131, 139), G3, (24, 164, 106), G2, G1, G0, (238, 208, 90), (172, 180, 205), (230, 230, 246), (255, 255, 255), (74, 98, 172), (98, 148, 230), (164, 205, 255), PLUM]   # white and blue flowers


CLIP = "11212111 12321211 11213111 21111123 13211211 11112112 11231121 21112111".split()


def leaf(x, y, tones): return tones[int(CLIP[y % 8][x % 8]) - 1]       # clipped leaves: 8 to a side, so the hedges share their tiles


def hedge(a, cells):
    """clipped tops, darker leaves below them at the front, 7 high"""
    ridge(a, cells, 7, lambda x, y, e: G1 if e == 'lit' else DEEP if e else leaf(x, y - 7, (G2, G1, G3)),
          lambda x, z, f: G4 if z == 0 else G3 if z == 6 else leaf(x, z, (G4, DEEP, G4) if f == 'r' else (G3 if f == 'l' else DEEP, G3, G4)))


def bed(a, st, x0, r, flowers):
    """a stone-edged bed three squares wide: the kerb's top all the way round, soil set down inside it, three clumps of flowers"""
    x0 *= 16; y0 = r * 16; plan = chamfer(x0 + 1, x0 + 46, y0 + 4, y0 + 17, 2); soil = chamfer(x0 + 4, x0 + 43, y0 + 7, y0 + 14, 1)
    st.block(plan - soil, 0, 4, lambda x, y: STONE_LIT if y < y0 + 6 or x < x0 + 3 else STONE, lambda x, z, f: STONE_DARK if z == 0 else STONE_MID)
    for x, y in soil: st.dot(x, y, 2, PLUM if y < y0 + 9 else BROWN if (x * 3 + y * 5) % 7 else TAN)


CANES = """
.....t....t.....
..t.OOO..OOOt...
...OoooOOoooO.t.
.tOoddGgdddooO..
.OodGgGdOOOddoOt
tOdGGddOoooOddoO
OodddtOoddGoOddo
OdPpdOodGgGdoOdd
odpqdOdPpGdddOot
dGgddOdpqdtOOdOd
GgGdtOodddOoooOd
dGddOoOdGgodddoO
OdtOodoOgGOdPpdo
oOOoddtoOOodpqdd
.oodddddooddddd.
..dD.dDDd.DDdd..
"""


def thorns():
    """a thicket of arching canes, 16x16: thorns all along, with leaves and dark berries"""
    key = dict(O=(156, 115, 115), o=(131, 90, 90), d=(98, 65, 82), D=(98, 65, 82), t=(156, 115, 115), g=G2, G=G3, P=(230, 205, 246), p=(172, 131, 213), q=(123, 82, 172)); a = Art()
    for y, r in enumerate(CANES.split()):
        for x, c in enumerate(r):
            if c != '.': a.put(x, y, key[c])
    return a.img()


def paint(s):
    """the whole garden: (gravel with shade, what stands on it) as two pictures"""
    w, h = len(ROOM[0]) * 16, len(ROOM) * 16; ground = Image.new('RGBA', (w, h)); sand = s.img(0x21E)
    for y in range(len(ROOM)):
        for x in range(len(ROOM[0])): ground.paste(sand, (x * 16, y * 16))
    H = {(x, y) for y, r in enumerate(ROOM) for x, c in enumerate(r) if c == '#'}
    a = Art(w, h); hedge(a, H); b = Art(w, h); st = Stage(b, 0)
    for y, r in enumerate(ROOM):
        for c in BEDS:
            if c * 3 in r: bed(b, st, r.index(c), y, c)
    gp = ground.load(); solid = {(x, y) for y in range(h) for x in range(w) if a.px[y][x]} | {(x, y) for y in range(h) for x in range(w) if b.px[y][x]}
    solid |= {(x * 16 + i, y * 16 + j) for y, r in enumerate(ROOM) for x, c in enumerate(r) if c == '%' for i in range(1, 15) for j in range(5, 15)}
    for p in floor_shade(a, solid): gp[p] = (*SHADE, 255)
    return ground, a.img(), b.img()


def main():
    assert solve() == [('R', ('P', 'B'))], solve()
    s = K.Set('timah_gym', 'bramble_garden'); old = {k: list(s.pals[k]) for k in range(16)}
    def recolour(im, f):
        im = im.copy(); px = im.load()
        for y in range(16):
            for x in range(16):
                if px[x, y][3]: px[x, y] = (*f(px[x, y][:3]), 255)
        return im
    white = {old[7][9]: PAL12[9], old[7][10]: PAL12[10], old[7][11]: PAL12[11]}; blue = {old[7][9]: PAL12[12], old[7][10]: PAL12[13], old[7][11]: PAL12[14]}
    red = s.img(0x213, (1,)); pic = {'R': (red, 7), 'P': (s.img(0x214, (1,)), 8), 'Y': (s.img(0x219, (1,)), 9), 'W': (recolour(red, lambda c: white.get(c, c)), 12), 'B': (recolour(red, lambda c: blue.get(c, c)), 12)}
    six = list(s.pals[6])
    for i, c in PAL6.items(): six[i] = c
    s.palette(6, six)
    seven = list(s.pals[7]); seven[12] = DEEP; s.palette(7, seven); ten = list(s.pals[10]); ten[9], ten[10], ten[11], ten[13] = (90, 57, 57), (139, 90, 57), (180, 131, 82), (213, 172, 115); ten[3], ten[4] = (238, 230, 205), (255, 246, 222); s.palette(10, ten)      # dark timber and paper walls
    s.palette(12, PAL12); s.pals[11][:] = s.pals[11]
    # the beds' stone goes in pal 11 (Timah's statues): greys and the soil's browns are there
    ground, green, stone = paint(s); W, H = len(ROOM[0]), len(ROOM); N = {}; cells = {}; bush = thorns()
    walk, solid = 0x3000, 0x400
    for y, r in enumerate(ROOM):
        for x, c in enumerate(r):
            box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16); g = ground.crop(box); t = green.crop(box); b = stone.crop(box)
            if c in BEDS:                                              # kerb and soil under, flowers over
                low = Image.alpha_composite(g, b); n = s.add(low, pic[c][0], pic[c][1], K.COVERED, lowpal=11) | solid
            elif c == '%': n = s.add(g, bush, 8, K.NORMAL, lowpal=6) | walk
            elif t.getbbox(): n = s.add(g, t, 7, K.COVERED, lowpal=6) | (solid if c == '#' else walk)
            else: n = s.add(g, None, 6, K.COVERED) | walk
            cells[x, y] = n
    # the room round it: Timah's walls and doorway, and its statues on gravel instead of grass
    w = W + 2; g = [[0x20C | solid] + [cells[x, y] for x in range(W)] + [0x20C | solid] for y in range(H)]; mid = w // 2; gravel = cells[8, 12]
    g.insert(0, [v | solid for v in [0x206, 0x207] + [0x208] * (w - 4) + [0x20A, 0x20B]]); g.insert(0, [v | solid for v in [0x200, 0x201] + [0x202] * (w - 4) + [0x204, 0x205]])
    for x in (4, 5, 13, 14): g[0][x], g[1][x] = 0x203 | solid, 0x209 | solid
    bar, foot = (s.add(s.pair.meta(gravel & 0x3FF)[:4], s.pair.meta(v)[4:]) for v in (0x24D, 0x24E))
    for x in (mid - 2, mid + 2): g[H - 1][x], g[H][x] = bar | solid, foot | solid                    # rows 12 and 13 of ROOM
    g[-1][0] = g[-1][-1] = 0x251 | solid; g[-2][0] = g[-2][-1] = 0x24F | solid
    for i, v in enumerate((0x253, 0x254, 0x255)): g[-1][mid - 1 + i] = v | walk
    out = [v for r in g for v in r]; K.layout('ThreeIsland_Gym', out, w, 'gTileset_Building', 'gTileset_BrambleGarden', [1, 1, 1, 1])
    s.save(); K.tileset('BrambleGarden', 'bramble_garden', note="Janine's Gym (dev_scripts/sevii/bramble_garden.py)"); return s, out, w


if __name__ == '__main__':
    print(solve()); s, cells, w = main(); print(len(s.metas), 'metatiles', len(s.tiles), 'tiles', w, 'by', len(cells) // w)
    if len(sys.argv) > 1: s.draw(cells, w, 2).save(sys.argv[1])
