"""Celio's Gym, One Island: the Switchboard (S2). Mauville Gym's room in steel blue, a board with eight sockets and eight warp pads.

A cord joins two sockets, and their two pads. It reaches two sockets along at most. src/sevii_gyms.c has the rules; this draws the tiles and lays
the rooms. The sockets in order are ROOMS: Lobby, A, A, B, C, B, C, Celio (scratchpad solver: Celio always takes three cords, and the third is in C).

usage: .venv/bin/python -B dev_scripts/sevii/switchboard.py [shot.png]
"""
import sys
from PIL import Image, ImageDraw
import kit as K
import gyms_depth as D2                                             # the second pass: what goes in the game

OUTL, DK, MD, LT, PALE, WHITE, YEL, YDK, RED, RDK, CY, CDK = [(24, 32, 48), (48, 64, 88), (72, 92, 120), (112, 132, 160), (168, 184, 208), (232, 240, 248), (248, 208, 64), (192, 144, 32), (232, 80, 72), (160, 40, 56), (136, 232, 248), (48, 152, 200)]
PAL8 = [(123, 180, 189), OUTL, DK, MD, LT, PALE, WHITE, YEL, YDK, RED, RDK, CY, CDK, (24, 96, 152), (120, 136, 160), (200, 216, 232)]
SHAPES = ['''
..###..
.#...#.
#.....#
#.....#
#.....#
.#...#.
..###..''', '''
...#...
...#...
..#.#..
..#.#..
.#...#.
.#...#.
#######''', '''
#######
#.....#
#.....#
#.....#
#.....#
#.....#
#######''', '''
...#...
..###..
#######
.#####.
..###..
.##.##.
.#...#.''', '''
..###..
.###...
###....
###....
###...#
.#####.
..###..''', '''
..###..
..###..
###.###
###.###
###.###
..###..
..###..''', '''
...#...
..###..
..###..
.#####.
#######
#######
.#####.''', '''
...#...
..###..
.#####.
#######
.#####.
..###..
...#...''']
SHAPES = [s.split() for s in SHAPES]                                 # circle, triangle, square, star, moon, cross, drop, diamond


def shape(im, k, x, y, c):
    for j, r in enumerate(SHAPES[k]):
        for i, v in enumerate(r):
            if v == '#': im.putpixel((x + i, y + j), c + (255,))


def socket(k):
    im = Image.new('RGBA', (16, 16)); d = ImageDraw.Draw(im)
    d.rectangle((0, 2, 15, 15), fill=MD); d.line((0, 2, 15, 2), fill=OUTL); d.line((0, 3, 15, 3), fill=LT)
    if k == 0: d.line((0, 2, 0, 15), fill=OUTL); d.line((1, 4, 1, 15), fill=LT)
    if k == 7: d.line((15, 2, 15, 15), fill=OUTL); d.line((14, 4, 14, 15), fill=DK)
    d.rectangle((3, 4, 12, 12), fill=PALE); d.rectangle((4, 4, 12, 11), fill=WHITE); shape(im, k, 5, 4, OUTL)
    d.rectangle((6, 13, 10, 15), fill=DK); d.rectangle((7, 14, 9, 15), fill=OUTL); return im


def cord(im, x0, n):
    """from the middle of cell x0 to n cells along"""
    d = ImageDraw.Draw(im); a, b = x0 * 16 + 8, (x0 + n) * 16 + 8; c, s = (YEL, YDK) if n == 1 else (RED, RDK); deep = 6 if n == 1 else 9; pts = []
    for x in range(a, b + 1): t = (x - a) / (b - a); pts.append((x, round(3 + deep * (1 - (2 * t - 1) ** 4))))
    for off, col in ((2, OUTL), (1, s), (0, c)):
        for (x, y), (u, v) in zip(pts, pts[1:]): d.line((x, y + off, u, v + off), fill=col)
    for x in (a, b): plug(d, x)


def plug(d, x): d.rectangle((x - 2, 0, x + 2, 4), fill=OUTL); d.rectangle((x - 1, 0, x + 1, 3), fill=PALE); d.line((x - 1, 0, x - 1, 3), fill=WHITE)


def panel(k=None):
    im = Image.new('RGBA', (48, 16)); d = ImageDraw.Draw(im); d.rectangle((0, 0, 47, 13), fill=MD); d.line((0, 13, 47, 13), fill=DK); d.line((0, 14, 47, 14), fill=OUTL); return im


def board():
    """the lower half in its ten ways: nothing, a loose end, short cord's left and right ends, long cord's ends, the long one passing, and passing with a loose end or a long end"""
    def c(*what):
        im = panel()
        for w in what: w(im)
        return im.crop((16, 0, 32, 16))
    loose = lambda im: (ImageDraw.Draw(im).line((24, 4, 24, 9), fill=RDK), ImageDraw.Draw(im).line((25, 4, 25, 10), fill=OUTL), plug(ImageDraw.Draw(im), 24))      # noqa: E731
    s = lambda a, n: lambda im: cord(im, a, n)                         # noqa: E731
    over = s(0, 2)
    return [c(), c(loose), c(s(1, 1)), c(s(0, 1)), c(s(1, 2)), c(s(-1, 2)), c(over), c(over, loose), c(over, s(1, 2)), c(over, s(-1, 2))]


def edge(im, side):
    """the board's own left and right edge"""
    im = im.copy(); d = ImageDraw.Draw(im)
    if side == 'l': d.line((0, 0, 0, 14), fill=OUTL); d.line((1, 0, 1, 12), fill=LT)
    if side == 'r': d.line((15, 0, 15, 14), fill=OUTL); d.line((14, 0, 14, 12), fill=DK)
    return im


def pad(k, on):
    im = Image.new('RGBA', (16, 16)); d = ImageDraw.Draw(im)
    d.rounded_rectangle((0, 0, 15, 15), 3, fill=OUTL); d.rounded_rectangle((1, 1, 14, 13), 2, fill=WHITE if on else PALE); d.rounded_rectangle((2, 2, 14, 13), 2, fill=CDK if on else LT); d.rounded_rectangle((2, 2, 13, 12), 2, fill=CY if on else (120, 136, 160))
    shape(im, k, 4, 4, WHITE if on else DK)
    if on:
        for j, r in enumerate(SHAPES[k]):                              # a dark edge under the lit shape
            for i, v in enumerate(r):
                if v == '#' and (j == 6 or SHAPES[k][j + 1][i] != '#'): im.putpixel((4 + i, 5 + j), (24, 96, 152, 255))
    return im


def tiles():
    s = K.Set('mauville_gym', 'switchboard_gym'); steel = {7: (136, 152, 176), 8: (168, 184, 200), 9: (156, 172, 196), 10: (184, 200, 216), 11: (200, 216, 232), 12: (216, 228, 240), 13: (112, 128, 160)}
    s.palette(6, [steel.get(i, c) for i, c in enumerate(s.pals[6])]); s.palette(8, D2.PAL8)
    wall = lambda n: s.pair.meta(n)[4:]                                # noqa: E731
    first = len(s.metas) + 512
    for k in range(8): s.add(wall(0x213), D2.socket(SHAPES[k], k), 8)                # +0x00
    b = D2.board()
    for side in ' lr':                                                 # +0x08, +0x12, +0x1C: in the middle, at the left end, at the right end
        for im in b: s.add(wall(0x20E), D2.edge(im, side), 8)
    for on in (0, 1):                                                  # +0x26, +0x2E
        for k in range(8): s.add(0x20A, D2.pad(SHAPES[k], k, on), 8)
    def corner(side, left):
        """the side wall's strip turning into the strip under the floor"""
        p, q = s.img(side).load(), s.img(0x244).load(); im = Image.new('RGBA', (16, 16))
        for y in range(16):
            for x in range(16):
                a = 15 - x if left else x; c = p[x, y] if a >= y else q[4, y]; im.putpixel((x, y), c if sum(c[:3]) else (0, 0, 0, 0))
        return im
    for n, left in ((0x20D, True), (0x20F, False)): s.add(s.pair.meta(0x20D)[:4], corner(n, left), 6)                        # +0x36, +0x37
    s.save(); return s, first


PADS = [(14, 27), (2, 14), (6, 14), (12, 14), (22, 14), (16, 14), (26, 14), (14, 9)]                         # in socket order
BOARD = (10, 23)                                                      # the first socket; the cords are the row below
W, H = 29, 34


def lay(first):
    F, VOID = 0x20A, 0x001; walk, solid = 0x3000, 0x400; g = [[VOID | solid] * W for _ in range(H)]
    def room(x, y, w, h):
        """outside size, walls and all: the top two rows are the wall, the last is the strip under the floor"""
        for i in range(x + 1, x + w - 1):
            g[y][i] = 0x213 | solid; g[y + 1][i] = 0x20E | solid; g[y + h - 1][i] = 0x244 | solid
            for j in range(y + 2, y + h - 1): g[j][i] = (0x202 if j == y + 2 else F) | walk
        g[y][x] = 0x212 | solid; g[y][x + w - 1] = 0x207 | solid
        for j in range(y + 1, y + h - 1): g[j][x] = 0x20D | solid; g[j][x + w - 1] = 0x20F | solid
        g[y + h - 1][x], g[y + h - 1][x + w - 1] = first + 0x36 | solid, first + 0x37 | solid
    room(9, 0, 11, 12); room(0, 12, 9, 9); room(10, 12, 9, 9); room(20, 12, 9, 9); room(8, 23, 13, 11)
    return g


def main():
    s, first = tiles(); g = lay(first); walk, solid = 0x3000, 0x400
    bx, by = BOARD
    for k in range(8): g[by][bx + k] = first + k | solid; g[by + 1][bx + k] = first + (0x12 if k == 0 else 0x1C if k == 7 else 8) | solid
    for k, (x, y) in enumerate(PADS): g[y][x] = first + 0x26 + k | walk
    for j, r in enumerate(((0x224, 0x225, 0x226, 0x227), (0x22C, 0x22D, 0x22E, 0x22F))):                     # Celio's platform
        for i, v in enumerate(r): g[2 + j][13 + i] = v | walk
    g[1][14], g[1][15] = 0x252 | solid, 0x253 | solid; g[0][14], g[0][15] = 0x24A | solid, 0x24B | solid
    for x, y in ((10, 4), (18, 4), (10, 8), (18, 8), (1, 18), (7, 18), (11, 18), (17, 18), (21, 18), (27, 18), (9, 25), (19, 25)): g[y][x] = 0x210 | solid; g[y + 1][x] = 0x218 | solid     # coils
    for x in (12, 16): g[30][x] = 0x216 | solid; g[31][x] = 0x21E | solid
    g[32][14], g[32][15] = 0x006 | walk, 0x007 | walk
    cells = [v for r in g for v in r]; K.layout('OneIsland_Gym', cells, W, 'gTileset_Building', 'gTileset_SwitchboardGym', [VOID | solid for VOID in (1, 1, 1, 1)])
    K.tileset('SwitchboardGym', 'switchboard_gym', note="Celio's Gym (dev_scripts/sevii/switchboard.py)")
    print(hex(first), len(s.metas), len(s.tiles))
    if len(sys.argv) > 1: s.draw(cells, W, 2).save(sys.argv[1])


if __name__ == '__main__': main()
