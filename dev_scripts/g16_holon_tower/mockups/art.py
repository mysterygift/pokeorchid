"""G16 (Holon's Research Tower): the new pieces, as palette indices, V1 (first pass) and V2 (perspective, shading, colour).

Read only. Every piece is a 16x16 grid of indices into one of gTileset_Lab's palettes, so the counts on the sheets are what an
install would cost. Reused, not redrawn: the lab's floor, walls, stairs, desks, shelves and the round machine (gTileset_HolonLab),
and the lake's sphere (an object, OBJ_EVENT_GFX_HOLON_SPHERE).

Palettes (gTileset_Lab's; checked: nothing in Lab, HolonLab or SilphCoTiksi draws with these entries):
  10  the floor (entries 1-4, 7, 9). Free entries 5, 6, 8, 10, 11 become the cable: 5 glow, 6 core, 8 shine, 10 and 11 the slot.
  11  unused but for one black pixel (entry 15): the floor's colours again, cable 2.
  12  unused: the floor's colours again, cable 3.
The three cables are the same tiles in palettes 10, 11 and 12, so switching a machine off only rewrites its cable's three
colours (a callnative): no tiles or metatiles change. The machines' dark domes are new tiles in palette 8 (its own greys).
"""
import math, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'g15_holon', 'mockups'))
import hr                                                                       # noqa: E402

PAIR = hr.pair_of('gTileset_Building', 'gTileset_HolonLab')

# ---------------------------------------------------------------- palettes
def lab_pal(n): return [tuple(c[:3]) for c in PAIR.pal(n)]


LIT = {5: (72, 168, 232), 6: (168, 240, 248), 8: (240, 248, 248)}             # the lake sphere's glow ramp
DEAD = {5: (74, 74, 90), 6: (106, 106, 123), 8: (139, 139, 148)}
SLOT = {10: (90, 90, 106), 11: (57, 57, 74)}


def cable_pal(lit=True):
    p = lab_pal(10)
    for k, v in {**(LIT if lit else DEAD), **SLOT}.items(): p[k] = v
    return p


F = [[int(c, 16) for c in r] for r in ('99999993', '99999993', '99999993', '99999993', '99999993', '99999993', '99999993', '33333331')]


def floor():
    return [[F[y % 8][x % 8] for x in range(16)] for y in range(16)]


# ---------------------------------------------------------------- cable in a floor slot
L = (-0.7071, -0.7071)                       # towards the light: top left


def _shade(o, nx, ny, v2):
    """a pixel o px across the slot (n points across it, + side), V1 flat or V2 lit from the top left"""
    a = abs(o)
    if v2:
        if a <= 2.6:                                                          # the cable: a tube
            s = (nx * L[0] + ny * L[1]) * (o / 2.6)
            return 8 if s > 0.55 else 6 if s > -0.25 else 5
        if a <= 3.6:                                                          # the slot's walls
            face = (-nx * math.copysign(1, o), -ny * math.copysign(1, o))     # the wall's face points back across the slot
            lit = face[0] * L[0] + face[1] * L[1]
            return 3 if lit > 0.3 else 11
        if a <= 4.6:                                                          # the lip
            face = (nx * math.copysign(1, o), ny * math.copysign(1, o))
            return 4 if face[0] * L[0] + face[1] * L[1] < -0.3 else 10
        return None
    if a <= 1.5: return 6
    if a <= 2.6: return 5
    if a <= 3.6: return 11
    return None


def channel(kind, v2=True):
    """kind: h, v, or a corner named by the two sides it joins: ws, es, wn, en"""
    g = floor()
    for y in range(16):
        for x in range(16):
            px, py = x + 0.5, y + 0.5
            if kind == 'h': o, n = py - 8, (0, 1)
            elif kind == 'v': o, n = px - 8, (1, 0)
            else:
                cx = 0 if 'w' in kind else 16; cy = 16 if 's' in kind else 0
                dx, dy = px - cx, py - cy; r = math.hypot(dx, dy)
                if r == 0: continue
                o, n = r - 8, (dx / r, dy / r)
            c = _shade(o, n[0], n[1], v2)
            if c is not None: g[y][x] = c
    if v2 and kind in ('h', 'v'):                                             # glass lid: one glint a cell
        if kind == 'h':
            for i in range(3): g[4 + i // 2][3 + i] = 4 if g[4 + i // 2][3 + i] == 10 else g[4 + i // 2][3 + i]
        else:
            for i in range(3): g[3 + i][4] = 4 if g[3 + i][4] == 3 else g[3 + i][4]
    return g


def end(side, v2=True):
    """the slot coming out from under a machine on side (n/s/e/w) and stopping at the cell's middle: never needed when a
    cable runs from machine to machine, kept for the hatch"""
    raise NotImplementedError


# ---------------------------------------------------------------- the riser: a pillar's cable up through the floor
def tube(g, path, R, v2, lit_ends=False):
    """a cable along path [(x, y)], half as thick as R, shaded by its normal (V2) or flat (V1)"""
    pts = []
    for (x0, y0), (x1, y1) in zip(path, path[1:]):
        n = max(1, int(math.hypot(x1 - x0, y1 - y0) * 4))
        tx, ty = (x1 - x0), (y1 - y0); l = math.hypot(tx, ty) or 1; tx, ty = tx / l, ty / l
        for i in range(n + 1):
            pts.append((x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n, -ty, tx))
    for y in range(16):
        for x in range(16):
            px, py = x + 0.5, y + 0.5
            best = min(pts, key=lambda q: (px - q[0]) ** 2 + (py - q[1]) ** 2)
            d = math.hypot(px - best[0], py - best[1])
            if d > R: continue
            o = (px - best[0]) * best[2] + (py - best[1]) * best[3]
            if v2:
                s_ = (best[2] * L[0] + best[3] * L[1]) * (o / R)
                c = 8 if s_ > 0.5 else 6 if s_ > -0.3 else 5
                if d > R - 0.9 and s_ < -0.2: c = 11
            else:
                c = 6 if d < R * 0.55 else 5
            g[y][x] = c


def arc(cx, cy, r, a0, a1, n=12):
    return [(cx + r * math.cos(a0 + (a1 - a0) * i / n), cy + r * math.sin(a0 + (a1 - a0) * i / n)) for i in range(n + 1)]


def riser(towards='e', v2=True):
    """a hatch in the floor with the pillar's thick cable coming up out of it and bending into the machine beside it.
    Drawn for each side (not mirrored), so the light stays top left"""
    g = floor()
    M = (lambda x: x) if towards == 'e' else (lambda x: 16 - x)
    hx = sorted((M(1), M(11))); x0, x1, y0, y1 = hx[0], hx[1], 9, 15
    for y in range(y0, y1):
        for x in range(x0, x1):
            if v2: g[y][x] = 4 if (y == y0 or x == x0) else 7 if (y == y1 - 1 or x == x1 - 1) else 11 if y == y0 + 1 else 10
            else: g[y][x] = 7 if (y in (y0, y1 - 1) or x in (x0, x1 - 1)) else 10
    if v2:
        for x in range(x0 + 1, min(16, x1 + 1)): g[y1][x] = 3 if g[y1][x] == 9 else 1
    path = [(6.0, 13.5), (6.0, 9.0)] + arc(10.0, 9.0, 4.0, math.pi, 1.5 * math.pi)[1:] + [(16.5, 5.0)]
    tube(g, [(M(x), y) for x, y in path], 2.6, v2)
    if v2:                                                                    # a collar where it leaves the hatch, a band at the machine
        for x in range(16):
            if 3 <= M(x) <= 9 and g[12][x] in (5, 6, 8, 11): g[12][x] = 7
        bx = int(M(14)) if towards == 'e' else int(M(14)) - 1
        for y in range(2, 9):
            if g[y][bx] in (5, 6, 8, 11): g[y][bx] = 7
    return g


# ---------------------------------------------------------------- the round machine, switched off
def machine_quads():
    """the four metatiles of the lab's round machine (0x214 0x215 / 0x21C 0x21D)"""
    return [0x214, 0x215, 0x21C, 0x21D]


def dead_dome(v2=True):
    """the machine's top layer tiles (palette 8) with the red dome turned to its own greys: {sec tile: 8x8 indices}"""
    pal8 = lab_pal(8)
    out = {}
    for m in (0x214, 0x215, 0x21C, 0x21D):
        for e in PAIR.meta(m)[4:]:
            t = e & 1023
            if t < 512 or t in out: continue
            tile = [list(r) for r in PAIR.tile(t)]
            if not any(v in (12, 15, 13) and pal8[v][0] > 150 and pal8[v][1] < 110 for r in tile for v in r) and \
               not any(v in (12, 15) for r in tile for v in r):
                continue
            new = []
            for r in tile:
                row = []
                for v in r:
                    if v == 15: row.append(9 if v2 else 2)        # bright red -> mid grey
                    elif v == 12: row.append(1 if v2 else 9)      # dark red -> deep grey
                    elif v == 4 and v2: row.append(3)             # the glint dims
                    else: row.append(v)
                new.append(row)
            out[t] = (e >> 10 & 3, new)
    return out


# ---------------------------------------------------------------- the sphere's cradle (Faba's collector): 3 cells
def cradle(v2=True):
    """a low round stand under the sphere, three cells wide, in palette 10's greys: [left, mid, right]"""
    w, h = 48, 16
    g = [[F[y % 8][x % 8] for x in range(w)] for y in range(h)]
    cx = 24
    for y in range(h):
        for x in range(w):
            dx, dy = (x + 0.5 - cx) / 20.0, (y + 0.5 - 6.5) / 5.5
            top = dx * dx + dy * dy <= 1
            side = abs(x + 0.5 - cx) <= 20 * math.sqrt(max(0, 1 - min(1, ((y + 0.5 - 6.5 - 4) / 5.5) ** 2))) and 6.5 <= y + 0.5 <= 13.5
            if top:
                g[y][x] = (4 if dy < -0.55 and v2 else 9 if dx < 0.2 or not v2 else 3)
                if dx * dx + dy * dy > 0.72: g[y][x] = 3 if v2 else 7
            elif side:
                g[y][x] = (2 if x < cx - 10 else 1 if x < cx + 8 else 7) if v2 else 7
    # the inlet the last cable runs into, on the right
    for y in range(8, 12):
        for x in range(42, 47): g[y][x] = 11 if v2 and y == 8 else 10
    # the floor's shadow: right and down
    if v2:
        for y in range(13, 16):
            for x in range(8, 46):
                if g[y][x] in (9, 3) and abs(x + 0.5 - (cx + 2)) < 19 - (y - 13) * 2: g[y][x] = 3 if g[y][x] == 9 else 1
    return [[r[i * 16:i * 16 + 16] for r in g] for i in range(3)]


# ---------------------------------------------------------------- display plinths (1F): 3 cells wide, 2 tall
def _font():
    out, cur = {}, None
    for line in open(os.path.join(ROOT, 'dev_scripts', 'gateways', 'sign_font.txt')):
        line = line.rstrip('\n')
        if line.startswith('//') or not line.strip(): continue
        if line.startswith(':'): cur = line[1:]; out[cur] = []
        elif cur: out[cur].append(line)
    return out


SIGN = _font()                                 # the invented letters (5 x 7). Avoid r and o, which read as 9 and E
GL = [["111", "1..", "11.", "..1", "11."], ["1.1", "1.1", "111", "..1", "..1"], ["111", "..1", ".1.", "1..", "1.1"],
      ["11.", "1.1", "111", "1..", "1.."], [".1.", "1.1", "1.1", ".11", "..1"], ["1..", "11.", "1.1", "1.1", "111"]]


def plinth(word='tkmh', v2=True):
    """a white display stand, all in palette 10 (the floor's greys and white, the slot's darks): [top x3, front x3]"""
    W, H = 48, 32
    g = [[F[y % 8][x % 8] for x in range(W)] for y in range(H)]
    top0, top1, front1 = 3, 16, 27                                            # top face rows 3-15, front 16-26
    x0, x1 = 2, 45
    for y in range(H):
        for x in range(W):
            if top0 <= y < top1 and x0 <= x <= x1:
                if v2:
                    if (x - x0) + (y - top0) < 2 or (x1 - x) + (y - top0) < 2: continue
                    g[y][x] = 4 if y == top0 or x == x0 else 3 if x == x1 else 9
                else:
                    g[y][x] = 4 if y in (top0, top1 - 1) or x in (x0, x1) else 9
            elif top1 <= y < front1 and x0 <= x <= x1:
                if v2:
                    g[y][x] = 3 if x < x0 + 2 else 7 if x > x1 - 2 else 2
                    if y == top1: g[y][x] = 4
                    if y == front1 - 1: g[y][x] = 10
                else:
                    g[y][x] = 3 if y < front1 - 1 else 1
    letters = [SIGN[ch] for ch in word]                                      # the plate, with the letters
    tw = sum(len(l[0]) for l in letters) + len(letters) - 1
    px0, py0, pw = 24 - (tw + 4) // 2, 17, tw + 4
    for y in range(py0, py0 + 9):
        for x in range(px0, px0 + pw): g[y][x] = 11 if v2 else 7
    if v2:
        for y in range(py0, py0 + 9): g[y][px0 + pw] = 4
        for x in range(px0 + 1, px0 + pw + 1): g[py0 + 9][x] = 4
    x = px0 + 2
    for l in letters:
        for gy, line in enumerate(l):
            for gx, ch in enumerate(line):
                if ch == '#': g[py0 + 1 + gy][x + gx] = 9 if v2 else 4
        x += len(l[0]) + 1
    if v2:                                                                    # shadow on the floor, right and down
        for y in range(front1, min(H, front1 + 2)):
            for xx in range(x0 + 2, min(W, x1 + 3)): g[y][xx] = {9: 3, 3: 1, 1: 1}.get(g[y][xx], g[y][xx])
        for y in range(top0 + 3, front1):
            for xx in range(x1 + 1, W): g[y][xx] = {9: 3, 3: 1, 1: 1}.get(g[y][xx], g[y][xx])
    return [[r[cx * 16:cx * 16 + 16] for r in g[cy * 16:cy * 16 + 16]] for cy in range(2) for cx in range(3)]


# ---------------------------------------------------------------- metatiles as layers of indices
def layers(m):
    """metatile m -> [bottom, top]: 16x16 grids of (palette, index); index 0 of the top layer is clear"""
    out = []
    for li in range(2):
        g = [[None] * 16 for _ in range(16)]
        for q in range(4):
            e = PAIR.meta(m)[li * 4 + q]; t = PAIR.tile(e & 1023); hf, vf, p = e >> 10 & 1, e >> 11 & 1, e >> 12
            for y in range(8):
                for x in range(8):
                    g[q // 2 * 8 + y][q % 2 * 8 + x] = (p, t[7 - y if vf else y][7 - x if hf else x])
        out.append(g)
    return out


def machine(off=False, v2=True):
    """the lab's round machine, 32x32, as [bottom, top] layers; off: its dome in palette 8's greys"""
    L4 = [layers(m) for m in (0x214, 0x215, 0x21C, 0x21D)]
    big = [[[None] * 32 for _ in range(32)] for _ in range(2)]
    for i, (b, t) in enumerate(L4):
        for y in range(16):
            for x in range(16):
                big[0][i // 2 * 16 + y][i % 2 * 16 + x] = b[y][x]; big[1][i // 2 * 16 + y][i % 2 * 16 + x] = t[y][x]
    if v2:                                                                    # set on the grey floor, not the tan one
        for y in range(32):
            for x in range(32): big[0][y][x] = (10, F[y % 8][x % 8])
    if off:
        for y in range(32):
            for x in range(32):
                p, v = big[1][y][x]
                if p == 8 and v in (12, 15): big[1][y][x] = (8, {12: 1, 15: 9}[v] if v2 else {12: 9, 15: 2}[v])
                elif p == 8 and v == 4 and y < 12 and v2: big[1][y][x] = (8, 3)
    return big


def collector(v2=True):
    """Faba's collector: the round machine made three cells wide, its dome taken out for the sphere to sit in. 48x32"""
    m = machine()
    big = [[[None] * 48 for _ in range(32)] for _ in range(2)]
    for li in range(2):
        for y in range(32):
            for x in range(48):
                sx = x if x < 16 else x - 16 if x >= 32 else 15 + (x - 16) % 2     # the middle: the centre two columns again
                big[li][y][x] = m[li][y][sx]
    # the dome out: an empty ring the sphere sits in
    cx, cy = 24, 9.5
    for y in range(32):
        for x in range(48):
            p, v = big[1][y][x]
            dx, dy = (x + 0.5 - cx) / 17.0, (y + 0.5 - cy) / 7.0
            if dx * dx + dy * dy <= 1 and p == 8 and (v in (12, 15, 13, 4) or y < 15):
                if v2:
                    big[1][y][x] = (8, 1 if dy < 0.1 else 9 if dy < 0.6 else 2)     # dark far wall, lit near wall
                    if dx * dx + dy * dy > 0.8 and dy > 0.2: big[1][y][x] = (8, 3)
                else:
                    big[1][y][x] = (8, 1)
    for y in range(32):                                                       # what's left of the dome's red rim
        for x in range(48):
            p, v = big[1][y][x]
            if p == 8 and v in (12, 15): big[1][y][x] = (8, 2 if v == 12 else 3)
    return big


# ---------------------------------------------------------------- round 2: the Power Plant basement's floor cables, adapted
# The owner (26 Dec): "Find existing cable tiles in the rom that you can adapt". The reactor room of PowerPlant_Basement
# (gTileset_PowerPlantBasement, Orchid's own) has a fat floor cable: straights, straights with a joint band, four bends, and a
# grille where it dives into the floor. Same shapes, pixel for pixel; only the colours change: its dark floor becomes the
# lab's floor, its red ramp the Holon glow (palette 10's free entries 5, 6, 8, 13: the four that a switched-off cable rewrites),
# its navy outline a coloured sel-out (lit side the floor's mid grey, shaded side the slot dark), the band and grille the
# lab's own greys.
BASE = hr.pair_of('gTileset_PowerPlantBasement', 'gTileset_PowerPlantBasement2')
SRC = {'h': 0x030, 'hb': 0x031, 'v': 0x0D4, 'vb': 0x0E9, 'es': 0x0C7, 'ws': 0x0D3, 'wn': 0x0EA, 'en': 0x0EB, 'g': 0x02F}
RAMP = {(205, 65, 82): 5, (222, 106, 98): 6, (238, 148, 115): 8, (255, 189, 131): 13}
METAL = {(106, 123, 123): 7, (131, 131, 139): 1, (164, 172, 222): 3, (222, 222, 222): 9, (213, 222, 246): 4}
OUTLINE = (32, 32, 48)
LIT2 = {5: (40, 104, 192), 6: (72, 168, 232), 8: (136, 216, 248), 13: (216, 248, 248)}
DEAD2 = {5: (82, 82, 100), 6: (106, 106, 123), 8: (131, 131, 148), 13: (156, 156, 172)}


def _src_rgb(n):
    from PIL import Image
    im = Image.new('RGBA', (16, 16)); BASE.draw(im, n, 0, 0)
    return [[im.getpixel((x, y))[:3] for x in range(16)] for y in range(16)]


_FLOOR_SRC = None


def cable2(kind, v2=True):
    """a basement cable piece, recoloured onto the lab floor (palette 10)"""
    global _FLOOR_SRC
    if _FLOOR_SRC is None: _FLOOR_SRC = {c for r in _src_rgb(0x010) for c in r}
    s = _src_rgb(SRC[kind]); g = floor()
    body = lambda x, y: 0 <= x < 16 and 0 <= y < 16 and (s[y][x] in RAMP or s[y][x] in METAL)     # noqa: E731
    for y in range(16):
        for x in range(16):
            c = s[y][x]
            if c in _FLOOR_SRC:
                if kind == 'g': g[y][x] = {(72, 72, 96): 11, (88, 88, 112): 10, (104, 104, 128): 7}[c]   # the grate's own dark
                continue
            if c in RAMP: g[y][x] = RAMP[c]
            elif c in METAL: g[y][x] = METAL[c]
            elif c == OUTLINE:
                # sel-out: the cable lies above or to the left of this pixel -> its shaded side (dark), else its lit side (mid)
                shaded = body(x, y - 1) or body(x - 1, y)
                g[y][x] = 11 if (shaded or not v2) else 7
    if v2:                                                                    # a 1 px floor shadow right and below the outline
        for y in range(16):
            for x in range(16):
                if s[y][x] in _FLOOR_SRC and ((y and s[y - 1][x] == OUTLINE) or (x and s[y][x - 1] == OUTLINE)):
                    g[y][x] = {9: 3, 3: 1, 1: 1}.get(g[y][x], g[y][x])
    return g


def cable2_pal(lit=True):
    p = lab_pal(10)
    for k, v in {**(LIT2 if lit else DEAD2), **SLOT}.items(): p[k] = v
    return p
