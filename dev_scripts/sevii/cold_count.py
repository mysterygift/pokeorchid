"""Lorelei's Gym, Four Island: the Cold Count (S3). Sootopolis Gym's ice and snow, with ridges of ice, stoves, and snow that melts round a lit one.

The hall and its solver are in stoves.py; src/sevii_gyms.c counts the steps and lights the stoves. Every square within one of a stove is a pair of
metatiles, an even one with the stove out and the odd one after it with the stove lit, so the game only has to turn a bit on or off.
The ridges and stoves are solids (tile_depth's Stage). usage: .venv/bin/python -B dev_scripts/sevii/cold_count.py [shot.png]
"""
import math, sys
from PIL import Image
import kit as K
import stoves as Z
from depth_kit import *

TOP = """
#####.........#####
###.............###
##...............##
#.................#
##...............##
""".split()
W = len(TOP[0]) + 2
HALL = 2 + len(TOP) + 2                                              # the map row of ROOM's first line but one: ROOM's own first line is the wall
LOBBY = 4

# ---------------------------------------------------------------- colours. 10: snow, ice and wet stone. 11: the stoves
SNOW, SNOW2, SHADE, SHADE2 = (255, 255, 255), (230, 246, 255), (197, 222, 238), (164, 197, 222)
I0, I1, I2, I3, I4 = (222, 246, 255), (172, 222, 246), (123, 180, 222), (74, 131, 189), (41, 90, 148)
W0, W1, W2, W3 = (213, 205, 197), (189, 180, 180), (156, 148, 156), (123, 115, 131)
PAL10 = [(123, 180, 189), SNOW, SNOW2, SHADE, SHADE2, I0, I1, I2, I3, I4, W0, W1, W2, W3, (246, 222, 180), (222, 197, 172)]
GLOW, GLOW2 = PAL10[14], PAL10[15]
F0, F1, F2, F3, F4, F5 = (222, 222, 230), (164, 164, 180), (115, 115, 131), (82, 82, 98), (57, 57, 74), (41, 41, 57)
Y, O1, O2, RED, BRASS, COALS = (255, 246, 156), (255, 205, 74), (246, 148, 49), (205, 74, 41), (205, 164, 82), (24, 24, 41)
PAL11 = [(123, 180, 189), F0, F1, F2, F3, F4, F5, COALS, Y, O1, O2, RED, BRASS, (148, 106, 57), (164, 197, 222), (106, 49, 49)]


def ice(a, cells):
    """ridges of clear ice, 8 high: long facets on top, cracks and a darker front"""
    def top(x, y, e):
        if e: return SNOW if e == 'lit' else I3
        v = (x + 2 * (y % 8)) % 16; return SNOW if v in (3, 4) else I0 if v < 8 else I1
    def side(x, z, f):
        if z == 7: return I1
        if z == 0: return I4
        v = (x * 2 + z) % 16; return (I2 if v < 5 else I3) if f != 'r' else I4 if v > 8 else I3
    ridge(a, cells, 8, top, side)


def stove(lit):
    """a pot-bellied iron stove, 16x32: short feet, a round belly with a door in it, a flat top, and a pipe at the back"""
    a = Art(16, 32); st = Stage(a, 16); body = (F1, F2, F3, F3, F4, F5)
    for x, y in ((4, 12), (11, 12), (3, 11), (12, 11)): st.block({(x, y)}, 0, 3, F4, F5)
    turned(st, 8, 9, [5.2, 6.0, 6.5, 6.8, 6.8, 6.8, 6.5, 6.0, 5.4], 2, body)
    turned(st, 8, 9, [7.0, 7.0], 11, (F1, F2, F2, F3, F4, F5))                                         # the plate on top: an oval you look down on
    for x, y in oval(14, 9):                                           # its top, matte, with the ring of a hob at the front
        st.dot(x + 1, y + 5, 13, F1 if y < 2 or x < 3 else F2 if (x - 8.5) ** 2 / 9 + (y - 5.2) ** 2 / 3.2 > 1 else F4 if (x - 8.5) ** 2 / 9 + (y - 5.2) ** 2 / 3.2 > .5 else F3)
    turned(st, 8, 7, [2.1] * 8 + [2.8, 2.8], 13, (F1, F2, F3, F4, F5))                                 # the pipe, with a collar at the top
    door = ("kbbbbbbk b988889b bo9889ob br9oo9rb kbbbbbbk" if lit else "kbbbbbbk b777777b b7d77d7b b777777b kbbbbbbk").split()
    for j, r in enumerate(door):
        for i, c in enumerate(r): st.dot(4 + i, 16, 10 - j, {'k': F5, 'b': BRASS if lit else F2, '8': Y, '9': O1, 'o': O2, 'r': RED, '7': COALS, 'd': F4}[c])
    return a


def bucket():
    """a tin bucket of coal, and a heap beside it, 16x16"""
    a = Art(); st = Stage(a, 2)
    turned(st, 11, 8, [4.6, 4.4, 3.9, 3.2, 2.2, 1.2], 0, (F3, F4, F5, F5, COALS, COALS))
    turned(st, 5, 10, [3.4, 3.6, 3.9, 4.1, 4.4, 4.6, 4.8], 0, (F0, F0, F1, F2, F3))
    for x, y in oval(8, 5): st.dot(x + 1, y + 7, 7, COALS if (x * 5 + y * 3) % 7 else F3)
    for x, y, z in ((10, 9, 4), (12, 9, 2), (9, 11, 1), (13, 8, 2)): st.dot(x, y + 2, z, F2)
    return a


def melted(cx, cy):
    """the snow's gone within a square of a lit stove: wet flagstones in a hollow, its far edge showing as a bank. 48x48"""
    out = {}
    def inside(x, y): w = 1.6 * math.sin(x * .55) + 1.3 * math.sin(y * .7 + 1); return ((x - 23.5) / (22.5 + w * .5)) ** 4 + ((y - 24) / (22.5 - w * .5)) ** 4 < 1
    for y in range(48):
        for x in range(48):
            if not inside(x, y): continue
            if not inside(x, y - 1): c = I2
            elif not inside(x, y - 2) or not inside(x, y - 3): c = SHADE2
            elif not inside(x + 1, y) or not inside(x, y + 1): c = SHADE
            elif not inside(x - 1, y): c = SHADE2
            else:
                r = y // 8; u, v = (x + (r % 2) * 4) % 12, y % 8; near = math.hypot(x - 23.5, (y - 33) * 1.4)
                c = W2 if u == 0 or v == 7 else GLOW if near < 8 else GLOW2 if near < 12 else W0 if v == 0 or u == 1 else W1
            out[cx * 16 - 16 + x, cy * 16 - 16 + y] = c
    return out


def gauge():
    """the thermometer in the corner of the screen: 14 heights of red, the last few of them blue. 16x32 each, one under the other"""
    pal = [(123, 180, 189), (41, 41, 66), (74, 82, 115), (238, 246, 255), (189, 205, 222), (222, 74, 66), (255, 139, 115), (74, 148, 222), (148, 205, 255), (148, 41, 49), (41, 90, 156)]
    im = Image.new('P', (16, 32 * Z.WARMTH + 32), 0); im.putpalette([v for c in pal + [(0, 0, 0)] * (256 - len(pal)) for v in c])
    for k in range(Z.WARMTH + 1):
        red, light, dark = (5, 6, 9) if k > 4 else (7, 8, 10); p = {}
        for y in range(1, 31):
            for x in range(1, 15):
                if (x, y) not in ((1, 1), (14, 1), (1, 30), (14, 30)): p[x, y] = 1 if x in (1, 14) or y in (1, 30) else 2
        for x, y in oval(8, 8): p[x + 3, y + 21] = 3                   # the bulb
        for x, y in oval(6, 6): p[x + 4, y + 22] = light if x + y < 3 else dark if x + y > 7 else red
        for y in range(3, 23):                                         # the glass, and what's in it
            full = y >= 22 - round(k * 17 / Z.WARMTH)
            for x, c in ((5, 3), (6, light if full else 4), (7, red if full else 3), (8, dark if full else 4), (9, 3)): p[x, y] = c
        p[5, 3] = p[9, 3] = 2
        for y in range(6, 22, 4): p[11, y] = p[12, y] = 3
        for (x, y), c in p.items(): im.putpixel((x, k * 32 + y), c)
    im.save(K.P('graphics/misc/sevii_cold_gauge.png'), bits=4)


def main():
    s = K.Set('sootopolis_gym', 'cold_count'); V = dict(snow=0x211, wall=0x209, cap=0x226, l=0x25D, r=0x25E, tl=0x225, tr=0x227, bl=0x21D, br=0x21E, lip=0x219, step=0x20F, outl=0x235, outr=0x237, orb=0x217, plate=0x21F)
    snow_pic = s.img(V['snow']); orb, plate = s.img(V['orb'], (1,)), s.img(V['plate'], (1,))
    s.keep(set(V.values())); s.attrs[V['step'] - 512] = 0               # in Sootopolis the steps slide you back down
    s.palette(10, PAL10); s.palette(11, PAL11); walk, solid = 0x3000, 0x400
    rows = [list(r) for r in TOP] + [None, None] + [list(r) for r in Z.ROOM[1:]]; w, h = W * 16, len(rows) * 16
    cells = {(x + 1, y): c for y, r in enumerate(rows) if r for x, c in enumerate(r)}
    for c in ((5, 3), (15, 3)): cells[c] = 'L'                         # Lorelei's own two, always lit
    ground = Image.new('RGBA', (w, h)); pale = snow_pic.copy(); px = pale.load()
    for y in range(16):
        for x in range(16): px[x, y] = (*(SNOW if sum(px[x, y][:3]) > 745 else SNOW2), 255)
    for c in cells: ground.paste(pale, (c[0] * 16, c[1] * 16))
    a = Art(w, h); ice(a, {c for c, v in cells.items() if v == '#'}); ice_im = a.img(); covered = {(x, y) for y in range(h) for x in range(w) if a.px[y][x]}
    st = [c for c, v in cells.items() if v in 'SToL']; foot = {(x * 16 + i, y * 16 + j) for x, y in st for i in range(2, 14) for j in range(4, 14)}
    shade = floor_shade(a, covered, 3); cold = ground.copy(); warm = ground.copy(); cp, wp = cold.load(), warm.load()
    for x, y in st:
        for p, c in melted(x, y).items():
            if (p[0] // 16, p[1] // 16) in cells: wp[p] = (*c, 255)
    for p in floor_shade(a, foot, 2): wp[p] = (*W3, 255) if wp[p][:3] in (W0, W1, W2, GLOW, GLOW2) else (*SHADE2, 255); cp[p] = (*SHADE2, 255)
    for p in shade: cp[p] = (*SHADE, 255); wp[p] = (*W2, 255) if wp[p][:3] in (W0, W1, GLOW, GLOW2) else (*SHADE2, 255) if wp[p][:3] in (W2, W3) else (*SHADE, 255)
    cold.alpha_composite(ice_im); warm.alpha_composite(ice_im); off, on = stove(False).img(), stove(True).img(); known = {}; out = {}
    near = {(x + i, y + j) for x, y in st for i in (-1, 0, 1) for j in (-1, 0, 1)} & set(cells)
    def part(im, c): return im.crop((c[0] * 16, c[1] * 16, c[0] * 16 + 16, c[1] * 16 + 16))
    for c in sorted(cells, key=lambda c: (c[1], c[0])):
        v = cells[c]; t = (None, None); kind = K.COVERED
        if c in st: t = (off.crop((0, 16, 16, 32)), on.crop((0, 16, 16, 32)))
        elif (c[0], c[1] + 1) in st: t = (off.crop((0, 0, 16, 16)), on.crop((0, 0, 16, 16))); kind = K.NORMAL
        a0, a1 = part(cold, c), part(warm, c); key = (a0.tobytes(), a1.tobytes() if c in near else None, t[0] and t[0].tobytes())
        if key not in known:
            if c in near:
                if len(s.metas) % 2: s.add(a0, None, 10)                # the pair has to start on an even number
                known[key] = s.add(a0, t[0], 11, kind, lowpal=10); s.add(a1, t[1], 11, kind, lowpal=10)
            else: known[key] = s.add(a0, None, 10)
        out[c] = known[key] | (solid if v == '#' or c in st else walk)
    V2 = {}; S0 = s.add(pale, None, 10)
    g = [[V['cap'] | solid] * W, [V['tl'] | solid] + [V['wall'] | solid] * (W - 2) + [V['tr'] | solid]]
    for y, r in enumerate(rows):
        if r: g.append([V['l'] | solid] + [out[x, y] for x in range(1, W - 1)] + [V['r'] | solid])
        elif rows[y + 1] is None: g.append([V['outl'] | solid, V['bl'] | solid] + [V['lip'] | solid] * (W - 4) + [V['br'] | solid, V['outr'] | solid])
        else: g.append([V['tl'] | solid] + [V['wall'] | solid] * (W - 2) + [V['tr'] | solid])
    for y in (HALL - 2, HALL - 1): g[y][10] = V['step'] | walk          # ROOM's way out
    mid = 11; g.append([V['outl'] | solid, V['bl'] | solid] + [V['lip'] | solid] * (W - 4) + [V['br'] | solid, V['outr'] | solid])
    g.append([V['cap'] | solid] * (mid - 4) + [V['tl'] | solid] + [V['wall'] | solid] * 7 + [V['tr'] | solid] + [V['cap'] | solid] * (W - mid - 5))
    for y in (-2, -1): g[y][mid] = V['step'] | walk
    for _ in range(LOBBY): g.append([V['cap'] | solid] * (mid - 4) + [V['l'] | solid] + [S0 | walk] * 7 + [V['r'] | solid] + [V['cap'] | solid] * (W - mid - 5))
    n = len(g); o, p, b = s.add(S0, orb, 8), s.add(S0, plate, 8), s.add(S0, bucket().img(), 11)
    for x in (mid - 2, mid + 2): g[n - 3][x], g[n - 2][x] = o | solid, p | solid
    g[n - 4][mid + 3] = b | solid; g[n - 1][mid], g[n - 1][mid + 1] = 6 | walk, 7 | walk
    cells_ = [v for r in g for v in r]; s.save(); K.layout('FourIsland_Gym', cells_, W, 'gTileset_Building', 'gTileset_ColdCount', [V['cap'] | solid] * 4)
    K.tileset('ColdCount', 'cold_count', note="Lorelei's Gym (dev_scripts/sevii/cold_count.py)")
    print(len(s.metas), 'metatiles', len(s.tiles), 'tiles,', len(s.free), 'free;', W, 'by', n, 'ROOM row 1 at', HALL, 'bucket', (mid + 3, n - 4))
    return s, g, st


if __name__ == '__main__':
    gauge(); s, g, st = main()
    if len(sys.argv) > 1:
        a = s.draw([v for r in g for v in r], W, 2); t = [r[:] for r in g]
        for x, y in st:
            for i in (-1, 0, 1):
                for j in (-1, 0, 1):
                    v = t[y + 2 + j][x + i]
                    if (x + i) in range(1, W - 1) and v & 1023 >= 512 + 122: t[y + 2 + j][x + i] = v | 1
        b = s.draw([v for r in t for v in r], W, 2); o = Image.new('RGB', (a.width * 2 + 10, a.height)); o.paste(a, (0, 0)); o.paste(b, (a.width + 10, 0)); o.save(sys.argv[1])
