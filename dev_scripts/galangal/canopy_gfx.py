"""The canopy's sprite graphic (canopy B, picked by the owner 26 December 2026): graphics/field_effects/canopy/canopy.png and canopy.pal.

The owner's picture (supplied/eterna_canopy.png, cut as canopy.classes() does it) is too big for sprite memory, so its blobs, ring and
all, are lifted whole and laid on a 128 x 128 tile that repeats without a seam (a blob crossing an edge carries on at the other side).
Nothing is redrawn. The tile goes in as four 64 x 64 frames stacked in one 64 x 256 picture: (0,0), (1,0), (0,1), (1,1).

Colours: the GBA blends a semi-transparent sprite as eva/16 of its colour plus evb/16 of the map. src/orchid_canopy.c uses
eva 8, evb 10, so each colour is chosen for that mix to match the mockup's (0.42 of the shade, 0.5 of the ring, 0.42 of the light)
over the forest's mid green.
usage: .venv/bin/python -B dev_scripts/galangal/canopy_gfx.py [--write]
"""
import os, sys, random
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import canopy
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
DST = os.path.join(ROOT, 'graphics', 'field_effects', 'canopy')
N = 128
EVA, EVB = 8, 10
MAPMID = (98, 156, 90)          # the forest floor's middle green, for matching the mix
ALPHA = (0.42, 0.5, 0.42)


def blobs(cl):
    """connected runs of ring/light, each as a set of (x, y, class), offset to its own box"""
    h, w = len(cl), len(cl[0]); seen = set(); out = []
    for y in range(h):
        for x in range(w):
            if cl[y][x] == 0 or (x, y) in seen: continue
            st = [(x, y)]; seen.add((x, y)); pts = []; edge = False
            while st:
                a, b = st.pop(); pts.append((a, b, cl[b][a]))
                if a in (0, w - 1) or b in (0, h - 1): edge = True
                for c, d in ((a + 1, b), (a - 1, b), (a, b + 1), (a, b - 1)):
                    if 0 <= c < w and 0 <= d < h and (c, d) not in seen and cl[d][c]:
                        seen.add((c, d)); st.append((c, d))
            if edge or len(pts) < 30: continue            # cut by the picture's edge, or a crumb
            x0, y0 = min(p[0] for p in pts), min(p[1] for p in pts)
            out.append([(a - x0, b - y0, k) for a, b, k in pts])
    return out


def tile(seed=7):
    cl, cols = canopy.classes(); h, w = len(cl), len(cl[0])
    density = sum(v != 0 for r in cl for v in r) / (w * h)
    bs = blobs(cl); r = random.Random(seed); r.shuffle(bs)
    g = [[0] * N for _ in range(N)]; used = set()
    def fits(b, ox, oy):
        for a, c, _ in b:
            for dx in (-2, -1, 0, 1, 2):
                for dy in (-2, -1, 0, 1, 2):
                    if ((a + ox + dx) % N, (c + oy + dy) % N) in used: return False
        return True
    filled = 0
    for b in bs * 3:
        if filled / (N * N) >= density: break
        for _ in range(60):
            ox, oy = r.randrange(N), r.randrange(N)
            if fits(b, ox, oy):
                for a, c, k in b:
                    p = ((a + ox) % N, (c + oy) % N); g[p[1]][p[0]] = k; used.add(p)
                filled += len(b); break
    return g, cols, density, filled / (N * N)


def gba(c): return tuple(max(0, min(248, round(v / 8) * 8)) for v in c)


def colours(cols):
    """sprite colour per class, so 8/16 of it plus 10/16 of the map matches the mockup's mix over MAPMID"""
    out = []
    for c, a in zip(cols, ALPHA):
        want = [(1 - a) * m + a * v for m, v in zip(MAPMID, c)]
        out.append(gba([(wv - EVB / 16 * m) * 16 / EVA for wv, m in zip(want, MAPMID)]))
    return out


def write(g, pal):
    os.makedirs(DST, exist_ok=True)
    im = Image.new('P', (64, 256)); full = [(0, 0, 0)] * 16
    full[0] = (0, 0, 0); full[1:4] = pal
    flat = []
    for c in full: flat += list(c)
    im.putpalette(flat + [0] * (768 - len(flat)))
    p = im.load()
    for f, (fx, fy) in enumerate(((0, 0), (1, 0), (0, 1), (1, 1))):
        for y in range(64):
            for x in range(64): p[x, f * 64 + y] = g[fy * 64 + y][fx * 64 + x] + 1
    im.save(os.path.join(DST, 'canopy.png'))
    with open(os.path.join(DST, 'canopy.pal'), 'w') as fh:
        fh.write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in full))


if __name__ == '__main__':
    g, cols, d0, d1 = tile(); pal = colours(cols)
    print('source density %.2f, tile %.2f, colours %s' % (d0, d1, pal))
    prev = Image.new('RGB', (N * 2, N * 2)); q = prev.load()
    for y in range(N * 2):
        for x in range(N * 2):
            k = g[y % N][x % N]; m = MAPMID
            q[x, y] = tuple(int(EVA / 16 * a + EVB / 16 * b) for a, b in zip(pal[k], m))
    prev.resize((N * 6, N * 6), Image.NEAREST).save(os.path.join(ROOT, 'dev_scripts', 'galangal', 'mockups', 'canopy_tile.png'))
    if '--write' in sys.argv: write(g, pal); print('wrote', DST)
