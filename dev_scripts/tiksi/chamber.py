"""Inside Tanoby Delta (phase 10): gTileset_TanobyChamber, the five Unown chambers and the Chamber of Origin.

The rock is gTileset_Cave's pale rock in the delta's own sandstone. The pillars and the doorway are the ones that stand outside (gTileset_TanobyDelta), lifted as they are. The only new piece is the
slab that shuts the doorway.

usage: .venv/bin/python -B dev_scripts/tiksi/chamber.py <folder>       draws the three rooms, and mockups/tanoby_chambers.png with both passes of the door
       .venv/bin/python -B dev_scripts/tiksi/chamber.py --install
"""
from cavern import *

STONE = {1: (248, 248, 224), 2: (240, 232, 184), 3: (224, 208, 152), 4: (208, 188, 136), 5: (176, 148, 96), 6: (128, 100, 76), 7: (72, 56, 64)}
PAL = 12
DELTA = tsio.Tileset('secondary/tanoby_delta')


def lift(m):
    """one of the delta's pieces as 16 x 16 slots of its own palette. Whatever isn't in that palette is ground or cliff, and is left out"""
    o = [[0] * 16 for _ in range(16)]
    for i, e in enumerate(DELTA.metatiles[m - 512]):
        if e >> 12 != 6: continue
        for y in range(8):
            for x in range(8):
                v = DELTA.tiles[(e & 1023) - 512][7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                if v: o[(i >> 1 & 1) * 8 + y][(i & 1) * 8 + x] = v
    return o


EYE = ("..####..", ".#....#.", "#..##..#", "#..##..#", ".#....#.", "..####..")


def slab(second=True):
    """the shut door, 16 x 32: what can be seen of it is everything the doorway shows as dark. Slots: 9 cream, 7 and 8 the sandstone's middle, 10 and 11 lit gold, 5 and 4 the delta's dark blue"""
    top, foot = lift(0x207), lift(0x20A); im = [r[:] for r in top + foot]; hole = [(x, y) for y in range(32) for x in range(16) if im[y][x] == 5 and y > 6]
    y0, y1 = min(y for _, y in hole), max(y for _, y in hole)
    for y in range(y0, 32):
        for x in range(16): im[y][x] = 6
    y1 = 31
    for y in range(y0, y1 + 1):
        for x in range(16):
            if second:
                if y < y0 + 2: im[y][x] = 5                                   # it's set back, so the lintel's shadow falls on it
                elif y == y0 + 2: im[y][x] = 7
                elif x == 0: im[y][x] = 9
                elif x == 15: im[y][x] = 8
                elif y >= 30: im[y][x] = 5 if y == 31 else 8
                elif y in (y0 + 5, 27): im[y][x] = 8
                elif y in (y0 + 6, 28): im[y][x] = 1 if 0 else 9
            else:
                if y == y0 or y == y1 or x in (0, 15): im[y][x] = 5
    cy = (y0 + 7 + 27) // 2 - 3
    for j, r in enumerate(EYE):
        for i, c in enumerate(r):
            if c == '#':
                im[cy + j][4 + i] = 5 if not second else 4 if j < 3 else 5
                if second and j + 1 < len(EYE) + 1 and (j == len(EYE) - 1 or EYE[j + 1][i] != '#'): im[cy + j + 1][4 + i] = 9          # cut into the stone, so the lower lip catches the light
    return im


def tiles(second=True):
    """gTileset_TanobyChamber"""
    d = Derived({7: STONE}, quiet=True); d.pals[PAL] = [tuple(c) for c in DELTA.pals[6]]; d.pals[PAL][0] = (0, 0, 0)
    floor, wall = SKIN['pale']['floor'], SKIN['pale']['s'][1]
    n = d.add('face', None, d.flat(wall, 7), 7); d.metas[n - 512] = d.metas[n - 512][4:] + (0,) * 4; wall = n          # the wall on one layer, so the door can go over it
    for n, m in (('pillar top', 0x20C), ('pillar', 0x20D), ('pillar foot', 0x20E)): d.add(n, floor, lift(m), PAL, over=n == 'pillar top')
    for n, m in (('lintel w', 0x206), ('lintel', 0x207), ('lintel e', 0x208), ('post w', 0x209), ('open', 0x20A), ('post e', 0x20B)): d.add(n, wall, lift(m), PAL, MB['MB_NON_ANIMATED_DOOR'] if n == 'open' else 0)
    s = slab(second); d.add('shut top', wall, s[:16], PAL); d.add('shut', wall, s[16:], PAL)
    return d


# p pillar, D the inner door (its foot, in the wall's lowest row), e and E ways out to the south, o item, 1 to 9 the Unown, abc the three stones in the middle chamber
CHAMBER = """
###################
###################
###################
#####.........#####
####...,,,,,...####
####..,,,o,,,..####
####..,,,,,,,..####
####..,,,,,,,..####
####...,,,,,...####
#####..,,,,,..#####
######...e...######
###################
###################
###################
###......D......###
###.............###
###.p.........p.###
###.............###
###.............###
###.............###
###.p.........p.###
###.............###
####...........####
#####....E....#####
###################
###################
"""
MIDDLE = """
#######################
#######################
#######################
#######################
####.......F.......####
####...............####
####..p.........p..####
####...............####
###....,,,...,,,....###
###...,,,,...,,,,...###
###...,,,,.p.,,,,...###
###....,,,...,,,....###
####...............####
#####.............#####
#######....e....#######
#######################
#######################
#######################
####.......D.......####
###.................###
###.p.............p.###
###.................###
###.................###
###.................###
###.................###
###.p.............p.###
###.................###
####...............####
#####......E......#####
#######################
#######################
"""
ORIGIN = """
#########################
#########################
#########################
#########################
#######...........#######
######.............######
#####..p.+++++++.p..#####
#####....+++++++....#####
#####....+++++++....#####
#####....+++++++....#####
#####....++sss++....#####
#####...............#####
#####..p.........p..#####
#####...............#####
######.............######
######.............######
######.p.........p.######
######.............######
#######...........#######
#######...........#######
#######.p.......p.#######
#######...........#######
########.........########
########.........########
########.p.....p.########
########.........########
#########.......#########
##########..E..##########
#########################
#########################
"""


def room(text, d, shut=True):
    r = Room(text, SKIN['pale'], 3); N = d.names; r.out = {}
    for x, y in r.find('p'):
        for k, n in enumerate(('pillar foot', 'pillar', 'pillar top')): r.put(x, y - k, N[n], k < 2)
    for c in 'DF':
        for x, y in r.find(c):                                      # the door stands in the wall above this square
            for i, (a, b) in enumerate((('lintel w', 'post w'), ('shut top' if shut else 'lintel', 'shut' if shut else 'open'), ('lintel e', 'post e'))):
                r.put(x - 1 + i, y - 2, N[a]); r.put(x - 1 + i, y - 1, N[b])
            r.out[c] = (x, y - 1)
    for c in 'eE':
        for x, y in r.find(c): r.out[c] = r.mat(x, y)
    return r


ROOMS = {'Chamber': CHAMBER, 'Middle': MIDDLE, 'Origin': ORIGIN}
if __name__ == '__main__':
    d = tiles(); R = {k: room(t, d) for k, t in ROOMS.items()}
    if '--install' in sys.argv:
        d.save('tanoby_chamber')
        for k, r in R.items(): write_map('TanobyDelta_' + k, *r.cells(), [SKIN["pale"]["floor"] | 1 << 10] * 4)
    else:
        for k, r in R.items(): ids, col = r.cells(); picture(d.view(), ids).save(f'{sys.argv[1]}/tanoby_{k}.png'); print(k, r.w, r.h, r.out, {c: r.find(c) for c in 'abcoeEDF'})
        P = []
        for second in (False, True):
            e = tiles(second); q = room(CHAMBER, e); P.append(picture(e.view(), q.cells()[0]).crop((32, 160, 272, 288)).resize((720, 384), 0))
        im = Image.new('RGB', (1460, 420), (40, 40, 56)); t = ImageDraw.Draw(im); f = font(18)
        for i, p in enumerate(P): im.paste(p, (i * 740, 36)); t.text((i * 740 + 8, 8), ('First pass: a flat slab', 'Second pass: set back under the lintel, lit from the left, and the eye cut in')[i], fill='white', font=f)
        im.save(OUT + '/tanoby_chambers.png')
