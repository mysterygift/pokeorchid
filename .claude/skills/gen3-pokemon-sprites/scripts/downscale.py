"""Shrink owner-supplied pixel art into a Gen 3 64x64 front (and optionally re-palette a back).

  downscale.py REF.png OUT_DIR [--scale 0.8] [--back BACK.png]

The owner's concept sprites are usually drawn at Gen 4/5 scale (80-96 px box). Gen 3 is 0.8x
of Gen 4. A plain resize breaks 1 px outlines and drops eye pixels, so this shrinks the way a
pixel artist would:

  - It removes one column (or row) in every ~1/(1-scale) run, choosing the column in that run
    that is most like its right-hand neighbour (the cheapest one to lose).
  - It does not delete that column outright: it MERGES it with its neighbour pixel by pixel.
    Opaque beats transparent (thin parts survive) and the darker pixel beats the lighter one
    (outlines, eyes, mouths and markings survive). A diagonal outline stays connected.

The palette is kept as is: reference colours in, the same colours out. If there are more than
15, the closest pair in Lab, weighted by pixel count, is merged until 15 remain.

Output:
  - front.png: 64x64, indexed, index 0 transparent; centred on x=32, standing on row 60 like
    the 3D fits.
  - normal.pal: JASC.
  - back.png (if --back): the back image with every colour snapped to the nearest front
    palette colour (Lab), since front and back share one palette.
"""
import argparse
import os
import warnings

from PIL import Image

warnings.filterwarnings("ignore", category=DeprecationWarning)


def _lum(c):
    return 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]


def _lab(c):
    def f(u):
        u /= 255.0
        return ((u + 0.055) / 1.055) ** 2.4 if u > 0.04045 else u / 12.92
    r, g, b = (f(v) for v in c[:3])
    x = (0.4124 * r + 0.3576 * g + 0.1805 * b) / 0.9505
    y = 0.2126 * r + 0.7152 * g + 0.0722 * b
    z = (0.0193 * r + 0.1192 * g + 0.9505 * b) / 1.089

    def h(t):
        return t ** (1 / 3) if t > 0.008856 else 7.787 * t + 16 / 116
    return 116 * h(y) - 16, 500 * (h(x) - h(y)), 200 * (h(y) - h(z))


def _dist(a, b):
    A, B = _lab(a), _lab(b)
    return (A[0] - B[0]) ** 2 + (A[1] - B[1]) ** 2 + (A[2] - B[2]) ** 2


def _pick(a, b):
    """Merge two pixels (None = transparent): keep the one carrying detail."""
    if a == b:
        return a
    if a is None:
        return b
    if b is None:
        return a
    return a if _lum(a) <= _lum(b) else b


def _col_cost(g, x):
    """How much is lost by merging column x into x+1."""
    cost = 0.0
    for row in g:
        a, b = row[x], row[x + 1]
        if a != b:
            cost += 1.0 if (a is None or b is None) else 0.5 + min(1.0, _dist(a, b) / 2500)
    return cost


def _shrink_cols(g, target):
    w = len(g[0])
    k = w - target
    if k <= 0:
        return g
    seg = w / k
    drop = []
    for i in range(k):
        lo, hi = int(i * seg), min(w - 2, int((i + 1) * seg) - 1)
        cands = [x for x in range(lo, hi + 1) if not drop or x > drop[-1] + 1]
        if not cands:
            cands = [min(w - 2, drop[-1] + 2)]
        drop.append(min(cands, key=lambda x: (_col_cost(g, x), abs(x - (lo + hi) / 2))))
    out = []
    for row in g:
        new, x = [], 0
        ds = set(drop)
        while x < w:
            if x in ds:
                new.append(_pick(row[x], row[x + 1]))
                x += 2
            else:
                new.append(row[x])
                x += 1
        out.append(new)
    return out


def _T(g):
    return [list(r) for r in zip(*g)]


def shrink(im, scale):
    im = im.convert("RGBA")
    w, h = im.size
    px = im.load()
    g = [[px[x, y][:3] if px[x, y][3] >= 128 else None for x in range(w)] for y in range(h)]
    g = _shrink_cols(g, round(w * scale))
    g = _T(_shrink_cols(_T(g), round(h * scale)))
    return g


def _palette(g, limit=15):
    counts = {}
    for row in g:
        for c in row:
            if c is not None:
                counts[c] = counts.get(c, 0) + 1
    cols = dict(counts)
    remap = {c: c for c in cols}
    while len(cols) > limit:
        ks = list(cols)
        best = None
        for i in range(len(ks)):
            for j in range(i + 1, len(ks)):
                d = _dist(ks[i], ks[j]) * min(cols[ks[i]], cols[ks[j]])
                if best is None or d < best[0]:
                    best = (d, ks[i], ks[j])
        _, a, b = best
        keep, lose = (a, b) if cols[a] >= cols[b] else (b, a)
        cols[keep] += cols.pop(lose)
        for c in remap:
            if remap[c] == lose:
                remap[c] = keep
        print("  merged %s into %s" % (lose, keep))
    pal = sorted(cols, key=_lum)
    return pal, remap


def _save_indexed(g, pal, path, ox, oy):
    im = Image.new("P", (64, 64), 0)
    flat = [0, 0, 0]                      # index 0: transparent; real colour set below
    flat[0:3] = [152, 208, 160]           # a vanilla-like key colour for index 0
    for c in pal:
        flat += list(c)
    im.putpalette(flat + [0] * (768 - len(flat)))
    p = im.load()
    for y, row in enumerate(g):
        for x, c in enumerate(row):
            if c is not None and 0 <= x + ox < 64 and 0 <= y + oy < 64:
                p[x + ox, y + oy] = pal.index(c) + 1
    im.save(path, transparency=0)


def _bbox(g):
    ys = [y for y, r in enumerate(g) if any(c is not None for c in r)]
    xs = [x for x in range(len(g[0])) if any(r[x] is not None for r in g)]
    return min(xs), min(ys), max(xs), max(ys)


def convert(ref, out_dir, scale=0.8, back=None, bottom=60):
    os.makedirs(out_dir, exist_ok=True)
    g = shrink(Image.open(ref), scale)
    x0, y0, x1, y1 = _bbox(g)
    g = [r[x0:x1 + 1] for r in g[y0:y1 + 1]]
    w, h = len(g[0]), len(g)
    if w > 64 or h > 64:
        raise SystemExit("%s: %dx%d after scaling, too big: lower --scale" % (ref, w, h))
    pal, remap = _palette(g)
    g = [[remap[c] if c is not None else None for c in r] for r in g]
    ox = 32 - (w + 1) // 2
    oy = min(64 - h, max(0, bottom + 1 - h))
    _save_indexed(g, pal, os.path.join(out_dir, "front.png"), ox, oy)
    with open(os.path.join(out_dir, "normal.pal"), "w") as f:
        f.write("JASC-PAL\r\n0100\r\n16\r\n")
        for c in [(152, 208, 160)] + pal + [(0, 0, 0)] * (15 - len(pal)):
            f.write("%d %d %d\r\n" % c)
    print("%s: %dx%d -> %dx%d, %d colours" % (os.path.basename(ref), *Image.open(ref).size, w, h, len(pal)))
    if back:
        bim = Image.open(back)
        if bim.mode == "P":
            idx = bim.load()
            rgb = bim.convert("RGB").load()
            bg = [[rgb[x, y] if idx[x, y] != 0 else None for x in range(64)] for y in range(64)]
        else:
            bim = bim.convert("RGBA").load()
            bg = [[bim[x, y][:3] if bim[x, y][3] >= 128 else None for x in range(64)] for y in range(64)]
        near = {}
        for r in bg:
            for c in r:
                if c is not None and c not in near:
                    near[c] = min(pal, key=lambda p: _dist(c, p))
        bg = [[near[c] if c is not None else None for c in r] for r in bg]
        _save_indexed(bg, pal, os.path.join(out_dir, "back.png"), 0, 0)
    return pal


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("ref")
    ap.add_argument("out_dir")
    ap.add_argument("--scale", type=float, default=0.8)
    ap.add_argument("--back")
    a = ap.parse_args()
    convert(a.ref, a.out_dir, a.scale, a.back)
