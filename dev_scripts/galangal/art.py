"""New art for Galangal Forest, in General's palette 2 (grass greens, wood browns, peach and red), so it costs no palette.

V1 is the first pass. V2 is the perspective, shading and colour pass: light from the top left, each piece outlined in the deep
tone of its own ramp (never black), the dark tone only where it meets the ground, and a short ground shadow right and down in the
grass's own shade colours. The tent is Drake Base Camp's (dev_scripts/tiksi/camp.py), redrawn in palette 2's peach and red.
"""
import math, os, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from kit import ROOT, NEW, ts  # noqa
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'rail_tileset'))
import tsio  # noqa

PAL = tsio.Tileset('primary/general').pals[2]
# palette 2 by role
LEAF = (1, 2, 3, 4)              # light to deep green
WOOD = (9, 5, 7, 6, 8)           # peach (lit), light brown, mid, grey-brown, deepest
RED, DEEPRED = 10, 11
GROUND_SHADE = 14                # the grass's own darker tone (65,180,131) for shadows
GRASS_BG = 0x01


def to_img(px, w, h):
    im = Image.new('RGBA', (w, h), (0, 0, 0, 0)); p = im.load()
    for (x, y), v in px.items():
        if 0 <= x < w and 0 <= y < h and v: p[x, y] = PAL[v] + (255,)
    return im


def cells(im, name):
    """cut a picture into 16 x 16 cells named name_x_y, each drawn over grass"""
    out = {}
    for cy in range(im.height // 16):
        for cx in range(im.width // 16):
            c = ts().img(GRASS_BG).convert('RGBA').copy(); c.alpha_composite(im.crop((cx * 16, cy * 16, cx * 16 + 16, cy * 16 + 16)))
            NEW['%s_%d_%d' % (name, cx, cy)] = c; out[cx, cy] = c
    return out


def shadow(px, pts):
    for p in pts:
        if p not in px: px[p] = GROUND_SHADE


# ---------- galangal: a clump of tall lance leaves on reddish stems, pink-peach rhizome knuckles at the foot ----------
def galangal(v, w=16, h=32):
    """1 x 2 squares: four stems, leaves alternating up each one, red at the foot, rhizome knuckles in the soil"""
    px = {}
    stems = [(4, 9, -0.12), (7, 4, -0.04), (10, 6, 0.06), (12, 11, 0.15)]      # foot x, top y, lean per pixel
    foot = 28
    def leaf(x0, y0, side, length, k):
        for t in range(length):
            f = t / (length - 1)
            x = x0 + side * (t * 0.95); y = y0 - t * 0.55 - f * f * 1.5
            wd = 1.3 * math.sin(math.pi * min(1, 0.15 + f * 0.95))
            for u in range(-2, 3):
                if abs(u) > wd + 0.15: continue
                xx, yy = int(round(x)), int(round(y + u))
                if v == 1: c = LEAF[1] if u <= 0 else LEAF[2]
                else: c = LEAF[0] if u < 0 and 0.2 < f < 0.8 else LEAF[1] if u <= 0 else LEAF[2]
                if 0 <= xx < w: px[xx, yy] = c
            if v == 2:
                xx, yy = int(round(x)), int(round(y + wd + 0.9))
                if 0 <= xx < w and px.get((xx, yy)) != LEAF[0]: px[xx, yy] = LEAF[3]
    for k, (fx, top, lean) in enumerate(stems):
        for y in range(top, foot + 1):
            x = int(round(fx + (foot - y) * lean))
            px[x, y] = RED if y > foot - 4 else (LEAF[2] if v == 1 else LEAF[3] if k % 2 else LEAF[2])
        side = -1 if k % 2 else 1
        for y0 in range(top + 2, foot - 5, 4):
            x = fx + (foot - y0) * lean
            leaf(x, y0, side, 6 if y0 < foot - 10 else 5, k); side = -side
        leaf(fx + (foot - top) * lean, top, 1 if lean >= 0 else -1, 4, k)   # the leaf that tops the stem
    for x, y in ((3, 30), (6, 29), (9, 30), (12, 29)):              # rhizome knuckles
        px[x, y] = WOOD[0]; px[x + 1, y] = WOOD[1]; px[x + 1, y + 1] = WOOD[2] if v == 2 else WOOD[1]
        if v == 2: px[x, y - 1] = WOOD[0]
    if v == 2: shadow(px, [(x, 31) for x in range(4, 16)] + [(14, y) for y in range(24, 31)] + [(15, y) for y in range(26, 31)])
    return to_img(px, w, h)


# ---------- dug root bed: a turned patch of soil with pale roots lifted out, a trowel's worth of sprouts ----------
def root_bed(v, w=32, h=16):
    px = {}
    cx, cy, rx, ry = w / 2 - .5, h / 2, w / 2 - 1.5, h / 2 - 2
    for y in range(h):
        for x in range(w):
            d = ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2
            if d <= 1:
                if v == 1: px[x, y] = WOOD[2] if (x + y) % 5 else WOOD[3]
                else:
                    top = ((x - cx) / rx) ** 2 + ((y - cy + 1.2) / ry) ** 2 > 1   # the lit back rim
                    px[x, y] = WOOD[1] if top and y < cy else WOOD[3] if d > .78 and y > cy else WOOD[2]
    if v == 2:
        for y in range(h):
            for x in range(w):
                if (x, y) in px and ((x, y + 1) not in px) and y > cy: px[x, y] = WOOD[4]
        shadow(px, [(x, y + 1) for (x, y) in list(px) if y > cy and (x, y + 1) not in px])
    roots = [(5, 7, 9, 6), (12, 9, 17, 8), (20, 6, 25, 7), (15, 5, 18, 4)]
    for x0, y0, x1, y1 in roots:
        n = max(abs(x1 - x0), abs(y1 - y0))
        for t in range(n + 1):
            x = round(x0 + (x1 - x0) * t / n); y = round(y0 + (y1 - y0) * t / n)
            px[x, y] = WOOD[0]; px[x, y + 1] = WOOD[1] if v == 2 else WOOD[0]
            if v == 2 and t in (0, n): px[x, y - 1] = WOOD[0]
    for x, y in ((8, 4), (22, 10), (27, 6)):     # sprouts
        px[x, y] = LEAF[1]; px[x - 1, y - 1] = LEAF[1]; px[x + 1, y - 1] = LEAF[2] if v == 2 else LEAF[1]
        if v == 2: px[x, y + 1] = LEAF[3]
    return to_img(px, w, h)


# ---------- drying rack: two posts and a pole, herb bundles hung head down, a basket of roots at the foot ----------
def drying_rack(v, w=32, h=32):
    px = {}
    def rect(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1): px[x, y] = c
    for x0 in (3, 27):                                            # posts
        rect(x0, 6, x0 + 1, 29, WOOD[2])
        if v == 2: rect(x0, 6, x0, 29, WOOD[1]); rect(x0 + 1, 8, x0 + 1, 29, WOOD[3]); px[x0, 29] = px[x0 + 1, 29] = WOOD[4]
    rect(1, 5, 30, 6, WOOD[2])                                    # pole
    if v == 2: rect(1, 4, 30, 4, WOOD[1]); rect(1, 6, 30, 6, WOOD[3]); px[1, 5] = px[30, 5] = WOOD[3]
    for k, bx in enumerate((7, 12, 17, 22)):                      # bundles
        px[bx + 1, 7] = RED; px[bx + 1, 8] = RED if v == 1 else DEEPRED
        for y in range(9, 18):
            half = min(3, 1 + (y - 9) // 2)
            for x in range(bx + 1 - half, bx + 2 + half):
                if v == 1: c = LEAF[1] if (x + y + k) % 3 else LEAF[2]
                else: c = LEAF[0] if x < bx + 1 - half + 2 and y < 14 else LEAF[1] if x <= bx + 1 else LEAF[2]
                px[x, y] = c
        if v == 2:
            for y in range(10, 18): px[bx + 2 + min(3, 1 + (y - 9) // 2), y] = LEAF[3]
            for x in range(bx - 2, bx + 5): px[x, 18] = LEAF[3]
    # basket
    for y in range(22, 30):
        for x in range(9, 23):
            if y == 22: px[x, y] = WOOD[1] if v == 2 else WOOD[0]
            elif y == 29: px[x, y] = WOOD[4]
            else: px[x, y] = WOOD[0] if (x + y) % 3 == 0 else WOOD[1] if v == 1 else (WOOD[1] if (x + y) % 2 else WOOD[2])
    for x in range(11, 21, 3): px[x, 21] = WOOD[0]; px[x + 1, 21] = WOOD[1]; px[x, 20] = WOOD[0]   # roots in it
    if v == 2:
        for y in range(23, 30): px[22, y] = WOOD[3]
        shadow(px, [(23, y) for y in range(24, 31)] + [(x, 30) for x in range(10, 24)] + [(5, y) for y in range(20, 31)] + [(29, y) for y in range(20, 31)])
    return to_img(px, w, h)


# ---------- the rack's depth pass (V2): solids in plan with tile_depth's Stage, light from the top left ----------
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'tile_depth'))
import depth  # noqa


class Art:
    def __init__(s, w, h): s.w, s.h = w, h; s.px = [[None] * w for _ in range(h)]
    def put(s, x, y, c):
        if 0 <= x < s.w and 0 <= y < s.h: s.px[y][x] = c


def rack_depth(w=32, h=32):
    """two posts and a pole seen from above and in front, four bundles hung head down from it, a round basket of roots
    in front. Plan: x across, y towards you, z up; screen row = 30 + y - z"""
    a = Art(w, h); st = depth.Stage(a, 26)
    post = lambda x, z, f: WOOD[1] if f == 'l' else WOOD[3] if f == 'r' else WOOD[2]
    for x0 in (3, 26):
        st.block(depth.chamfer(x0, x0 + 2, 0, 2, 1), 0, 21, WOOD[0], post)
    depth.tube(st, 2, 1, 21, 0, 28, 1.3, [WOOD[0], WOOD[1], WOOD[2], WOOD[3]])        # the pole
    for k, bx in enumerate((8.5, 13.5, 18.5, 23.5)):                                   # bundles, tied at the top
        prof = [1.6, 2.4, 2.9, 3.0, 2.9, 2.7, 2.4, 2.0, 1.6, 1.2, 0.9]
        tie = lambda x, y, z, i: (RED if i < 2 else DEEPRED) if z >= 18 else None
        depth.turned(st, bx, 1.5, prof + [0.8, 0.7], 8, [LEAF[0], LEAF[1], LEAF[1], LEAF[2], LEAF[2], LEAF[3]], paint=tie)
    # the basket, in front, with roots heaped in it
    depth.turned(st, 15.5, 5, [4.6, 5.2, 5.6, 5.8, 5.9], 0, [WOOD[0], WOOD[1], WOOD[1], WOOD[2], WOOD[3]])
    for x in range(9, 23):                                                              # its open top: dark inside a lit rim
        for y in range(1, 10):
            X, Y = (x + .5 - 15.5) / 4.4, (y + .5 - 5) / (4.4 * .62)
            if X * X + Y * Y <= 1: st.dot(x, y, 5, WOOD[3] if Y < .2 else WOOD[2])
    for x, y, c in ((12, 5, WOOD[0]), (13, 5, WOOD[1]), (15, 4, WOOD[0]), (16, 4, WOOD[0]), (17, 4, WOOD[1]), (18, 5, WOOD[0]),
                    (19, 5, WOOD[1]), (14, 6, WOOD[0]), (15, 6, WOOD[1]), (13, 4, WOOD[2]), (17, 6, WOOD[2]), (16, 6, RED)):
        st.dot(x, y, 6, c)
    # outline the dark side in each ramp's own deep tone, then a short shadow right and down in the grass's shade
    px = {(x, y): a.px[y][x] for y in range(h) for x in range(w) if a.px[y][x]}
    for (x, y), c in list(px.items()):
        if (x + 1, y) not in px and c in WOOD[1:4]: px[x, y] = WOOD[4] if c == WOOD[3] else WOOD[3]
        if (x + 1, y) not in px and c in LEAF[1:3]: px[x, y] = LEAF[3]
    foot = [(x, y) for (x, y) in px if y >= 22]
    shadow(px, [(x + d, y) for x, y in foot for d in (1, 2) if y >= 24] + [(x + 1, y + 1) for x, y in foot if y >= 27])
    return to_img(px, w, h)


# ---------- the herbalist's tent: Drake Base Camp's, in palette 2's peach-to-red ----------
def tent(v):
    sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'tiksi'))
    import camp
    o = camp.tent((1, 2, 3, 4), second=(v == 2))
    MAP = {1: PAL[9], 2: PAL[5], 3: PAL[10], 4: PAL[11], 9: PAL[8], 13: PAL[6], 15: PAL[GROUND_SHADE]}
    im = Image.new('RGBA', (48, 48), (0, 0, 0, 0)); p = im.load()
    for y in range(48):
        for x in range(48):
            c = o[y][x]
            if c: p[x, y] = (MAP.get(c) or min(PAL[1:], key=lambda q: sum((a - b) ** 2 for a, b in zip(q, camp.COLOURS[c])))) + (255,)
    return im


def mouth(k, base=GRASS_BG):
    """the woods' mouth: grass shaded k steps darker along palette 2's own ramp (k 0 at the road, 3 at the trees)"""
    RAMP = [12, 13, 14, 15, 3, 4]
    g = ts().img(base).convert('RGBA'); p = g.load(); inv = {PAL[i]: i for i in range(1, 16)}
    for y in range(16):
        for x in range(16):
            c = p[x, y][:3]; i = inv.get(c)
            if i in RAMP:
                n = RAMP[min(len(RAMP) - 1, RAMP.index(i) + k + (1 if k and (x * 7 + y * 3) % 11 == 0 else 0))]
                p[x, y] = PAL[n] + (255,)
    return g


# ---------- Challenger's Trail: a chain bolted down the rock (palette 3's greys over its rock) ----------
P3 = tsio.Tileset('primary/general').pals[3]
STEEL = (2, 3, 4, 5, 8)          # lit .. deepest
ROCK_SHADE = 13


def chain(v, top=False):
    """16 x 16 overlay. Links alternate: one seen face on (an oval ring), one edge on (a bar). top: the bolt plate it hangs from"""
    im = Image.new('RGBA', (16, 16), (0, 0, 0, 0)); p = im.load()
    put = lambda x, y, i: 0 <= x < 16 and 0 <= y < 16 and p.__setitem__((x, y), P3[i] + (255,))
    if v == 3:                                                        # V3: a strip of rock worn pale by climbers, in the ledges' own
        for y in range(0, 16):                                        # colours, so the way up reads from far off; dark footholds
            for x in range(2, 14):
                put(x, y, 12 if x in (2, 13) else 11 if x in (3, 12) or (x + y) % 5 == 0 else 10)
        for y0, x0 in ((3, 3), (11, 10)):                             # a foothold each side: a dark notch with a lit lip
            for x in range(x0, x0 + 3): put(x, y0, 9 if False else 11); put(x, y0 + 1, 13); put(x, y0 + 2, 14)
        v = 2
    for k, y0 in enumerate(range(-2 if not top else 6, 16, 5)):
        if (k + (0 if not top else 1)) % 2 == 0:                     # ring: 5 wide, 6 tall, open middle
            for y in range(y0, y0 + 6):
                for x in range(5, 10):
                    edge = x in (5, 9) or y in (y0, y0 + 5)
                    if not edge or (x in (5, 9) and y in (y0, y0 + 5)): continue
                    if v == 1: put(x, y, 3)
                    else: put(x, y, STEEL[0] if x == 5 or y == y0 else STEEL[3] if x == 9 or y == y0 + 5 else STEEL[1])
            if v == 2:
                for y in range(y0 + 1, y0 + 6): put(10, y, ROCK_SHADE)
        else:                                                         # bar
            for y in range(y0, y0 + 6):
                put(7, y, 2 if v == 1 else STEEL[0]); put(8, y, 4 if v == 1 else STEEL[2])
            if v == 2:
                for y in range(y0 + 1, y0 + 6): put(9, y, ROCK_SHADE)
    if top:                                                           # bolt plate and ring
        for y in range(1, 6):
            for x in range(4, 11):
                if v == 1: put(x, y, 4)
                else: put(x, y, STEEL[0] if y == 1 or x == 4 else STEEL[3] if y == 5 or x == 10 else STEEL[1])
        put(5, 2, STEEL[4] if v == 2 else 8); put(9, 2, STEEL[4] if v == 2 else 8); put(7, 3, STEEL[4] if v == 2 else 8)
        if v == 2:
            for x in range(5, 12): put(x, 6, ROCK_SHADE)
            for y in range(2, 7): put(11, y, ROCK_SHADE)
    return im


def make(v):
    NEW['chain%d' % v] = chain(v); NEW['chain_top%d' % v] = chain(v, True)
    NEW['chain3'] = chain(3); NEW['chain_top3'] = chain(3, True)
    for k in range(4): NEW['mouth%d' % k] = mouth(k)
    pieces = {'galangal': galangal(v), 'rack': drying_rack(1) if v == 1 else rack_depth()}     # the tent is Drake Base Camp's own metatiles (forest_mock.TENT)
    for n, im in pieces.items(): cells(im, '%s%d' % (n, v))
    return pieces


if __name__ == '__main__':
    from kit import OUT, label, font
    from PIL import ImageDraw
    rows = []
    for v in (1, 2):
        p = make(v)
        strip = Image.new('RGBA', (16 * 3 * 10, 48 * 3 + 20), (24, 24, 28, 255)); d = ImageDraw.Draw(strip); x = 8
        for n, im in p.items():
            bg = Image.new('RGBA', im.size); g = ts().img(GRASS_BG).convert('RGBA')
            for yy in range(0, im.height, 16):
                for xx in range(0, im.width, 16): bg.paste(g, (xx, yy))
            bg.alpha_composite(im); big = bg.resize((bg.width * 3, bg.height * 3), Image.NEAREST)
            strip.alpha_composite(big, (x, 18)); d.text((x, 2), n, font=font(13, True), fill=(255, 255, 255)); x += big.width + 16
        rows.append(label(strip, 'V%d' % v))
    out = Image.new('RGBA', (max(r.width for r in rows), sum(r.height for r in rows)), (24, 24, 28, 255)); y = 0
    for r in rows: out.alpha_composite(r, (0, y)); y += r.height
    out.save(os.path.join(OUT, 'art_test.png'))
