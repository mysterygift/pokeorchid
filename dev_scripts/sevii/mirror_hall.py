"""Lostelle's Gym, Two Island: the Mirror Hall (S2). Mossdeep Gym's tiles, standing mirrors, a glass wall and a sliding glass door.

The rooms and their solver are in puzzles.py (ROOM1 takes 12 steps at least, ROOM2 20, and no step can't be undone). src/sevii_gyms.c moves the
reflection. usage: .venv/bin/python -B dev_scripts/sevii/mirror_hall.py [shot.png]
"""
import sys
from PIL import Image, ImageDraw
import kit as K
import puzzles as Z
import gyms_depth as D2                                             # the second pass: what goes in the game
from gyms import ROOM1, ROOM2, stand

PAL10 = [(123, 180, 189), (248, 144, 88), (152, 72, 56), (168, 216, 240), (232, 248, 248), (88, 136, 192), (144, 136, 160), (200, 232, 248), (200, 104, 72), (56, 96, 152), (128, 184, 224), (248, 184, 136), (112, 48, 48), (255, 255, 255), (64, 72, 104), (184, 200, 224)]
PLAN = ['cap', 'wall', 'top', 'top', 'top', 'land', 'cap', 'wall'] + ['r2'] * 7 + ['land', 'cap', 'wall'] + ['r1'] * 7 + ['land', 'cap', 'wall'] + ['hall'] * 3
W = 11


def mirror():
    """a standing mirror: its own square, and the 16 pixels above"""
    im = Image.new('RGBA', (16, 32)); stand(ImageDraw.Draw(im), 0, 1); return im.crop((0, 16, 16, 32)), im.crop((0, 0, 16, 16))


def glass(end=False, start=False):
    im = Image.new('RGBA', (16, 16)); d = ImageDraw.Draw(im); t = 8 if start else 0; b = 11 if end else 15
    d.rectangle((4, t, 11, b), fill=PAL10[3]); d.line((4, t, 4, b), fill=PAL10[4]); d.line((11, t, 11, b), fill=PAL10[5]); d.line((6, t + 11 if not start else 15, 9, t + 4 if not start else 10), fill=PAL10[4])
    if start: d.line((4, 8, 11, 8), fill=PAL10[4])
    if end: d.rectangle((4, 12, 11, 15), fill=PAL10[5])
    return im


def door(k):
    im = Image.new('RGBA', (16, 16)); d = ImageDraw.Draw(im); d.rectangle((0, 0, 15, 15), fill=PAL10[3]); d.line((0, 0, 0, 15), fill=PAL10[5]); d.line((15, 0, 15, 15), fill=PAL10[5]); d.line((1, 0, 1, 15), fill=PAL10[7])
    if k == 0: d.line((0, 0, 15, 0), fill=PAL10[5]); d.line((1, 1, 14, 1), fill=PAL10[4]); d.line((8, 15, 12, 9), fill=PAL10[4]); d.line((9, 15, 12, 11), fill=PAL10[4])
    else: d.line((0, 14, 15, 14), fill=PAL10[5]); d.line((0, 15, 15, 15), fill=PAL10[9]); d.line((4, 8, 8, 0), fill=PAL10[4]); d.line((4, 11, 9, 1), fill=PAL10[4])
    return im


def main():
    s = K.Set('mossdeep_gym', 'mirror_hall'); s.palette(10, D2.PAL10)
    s.palette(9, [tuple(int(a + (b - a) * .28) for a, b in zip(c, (120, 168, 224))) for c in s.pals[6]])
    F, BLUE, YEL = 0x20A, 0x25D, 0x254; blue = lambda m: tuple(e & 0xFFF | 9 << 12 if e >> 12 == 6 else e for e in m)            # noqa: E731
    floor = s.pair.meta(F)[:4]; tint = blue(floor); half = (floor[0], tint[1], floor[2], tint[3]); wall, cap = s.pair.meta(0x216)[4:], s.pair.meta(0x20E)[4:]; own, top = D2.mirror(); bown, btop = D2.mirror(D2.SHT)
    N = {'tint': s.add(tint)}
    for k, lo, o, u in (('', floor, own, top), ('t', tint, bown, btop)):
        N['M' + k] = s.add(lo, o, 10); N['B' + k] = s.add(lo, Image.alpha_composite(o, u), 10); N['T' + k] = s.add(lo, u, 10, K.NORMAL)
    N['WT'] = s.add(wall, top, 10, K.NORMAL); N['WG'] = s.add(wall, D2.glass(start=True), 10); N['G'] = s.add(half, D2.glass(post=False), 10); N['GP'] = s.add(half, D2.glass(), 10); N['GE'] = s.add(half, D2.glass(end=True), 10)
    N['SHUT'] = s.add(floor, D2.doorway(True), 10); N['OPEN'] = s.add(floor, D2.doorway(False), 10, K.NORMAL); N['GAP'] = s.add(floor, D2.opening(), 10, K.NORMAL); N['OVER'] = s.add(floor, cap, kind=K.NORMAL)
    m = s.pair.meta(BLUE); N['BLUE'] = s.add(blue(m[:4]), m[4:]); m = s.pair.meta(YEL); N['YEL'] = s.add(tint, m[4:])
    s.save()
    walk, solid, VOID = 0x3000, 0x400, 0x208; g = []
    for k in PLAN: g.append([VOID | solid] + [(0x20E if k == 'cap' else 0x216) | solid if k in ('cap', 'wall') else (0x209 if i == 0 else F) | walk for i in range(9)] + [VOID | solid])
    tops = [i for i, k in enumerate(PLAN) if k == 'cap'][1:]
    for y in tops:                                                    # a doorway: the wall's top runs on over it, and hides whoever is under it
        g[y][4], g[y + 1][4] = N['OVER'] | walk, N['GAP'] | walk; g[y + 1][3], g[y + 1][5] = 0x217 | solid, 0x215 | solid
    for k, room, pad in (('r2', ROOM2, (YEL, N['YEL'])), ('r1', ROOM1, (BLUE, N['BLUE']))):
        y0 = PLAN.index(k); at = lambda i, j: 0 <= j < 7 and 0 <= i < 9 and room[j][i] == '#'               # noqa: E731
        for j in range(-1, 8):
            for i in range(9):
                x, y = i + 1, y0 + j; t = 't' if i > 4 else ''
                if i == 4: g[y][x] = (N['WG'] if j < 0 else N['GP' if j % 2 else 'G'] if j < 7 else N['GE']) | solid; continue
                if j < 0:
                    if at(i, 0): g[y][x] = N['WT'] | solid
                    continue
                if t: g[y][x] = N['tint'] | (walk if j < 7 else solid)
                if at(i, j): g[y][x] = N[('B' if at(i, j + 1) else 'M') + t] | solid
                elif at(i, j + 1): g[y][x] = N['T' + t] | g[y][x] & 0xFC00
                if j < 7 and room[j][i] in 'ab': g[y][x] = pad[room[j][i] == 'b'] | walk
        g[y0 - 1][4] = N['SHUT'] | solid
    n = len(g)
    for j, r in ((1, (0x228, 0x229)), (2, (0x218, 0x219, 0x21A, 0x21B)), (3, (0x220, 0x221, 0x222, 0x223))):
        for i, v in enumerate(r): g[j][(4 if j == 1 else 3) + i + 0] = v | (solid if j == 1 else walk)
    for x in (2, 8): g[n - 3][x], g[n - 2][x] = 0x204 | solid, 0x20C | solid
    g[n - 1][5], g[n - 1][6] = 0x006 | walk, 0x007 | walk
    cells = [v for r in g for v in r]; K.layout('TwoIsland_Gym', cells, W, 'gTileset_Building', 'gTileset_MirrorHall', [VOID | solid] * 4); K.tileset('MirrorHall', 'mirror_hall', note="Lostelle's Gym (dev_scripts/sevii/mirror_hall.py)")
    print({k: hex(v) for k, v in N.items()}, 'r1 at', PLAN.index('r1'), 'r2 at', PLAN.index('r2'), 'rows', n, [Z.mirror(r)[4:] for r in (ROOM1, ROOM2)])
    if len(sys.argv) > 1: s.draw(cells, W, 2).save(sys.argv[1])


if __name__ == '__main__': main()
