"""Drawing kit for FRLG-style map preview art (240x112 picture, 15 colours, no black outlines).

Rules measured from the 21 vanilla previews: 14-16 colours, 3-5 tones per material, facets lit from the
top left, pale hazy distance, slate-navy cave mouths, checker dithering on only 1-4% of the picture.
"""
import math
import os
import random
import sys

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "orchid_ui"))
W, H = 240, 112


def _h(x, y, s):
    n = (x * 374761393 + y * 668265263 + s * 2147483647 + 1013904223) & 0xFFFFFFFF
    n = ((n ^ (n >> 13)) * 1274126177) & 0xFFFFFFFF
    return ((n ^ (n >> 16)) & 0xFFFF) / 65535


def noise(x, y, s=0):
    xi, yi = math.floor(x), math.floor(y)
    fx, fy = x - xi, y - yi
    fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
    a, b = _h(xi, yi, s), _h(xi + 1, yi, s)
    c, d = _h(xi, yi + 1, s), _h(xi + 1, yi + 1, s)
    return (a + (b - a) * fx) * (1 - fy) + (c + (d - c) * fx) * fy


SOFT_BANDS = False                                                # the later scenes turn this on


class Art:
    def __init__(self, pal):
        self.pal = {k: tuple(int(v[i:i + 2], 16) for i in (0, 2, 4)) for k, v in pal.items()}
        assert len(set(self.pal.values())) <= 15, len(set(self.pal.values()))
        self.b = [[next(iter(pal))] * W for _ in range(H)]

    def set(self, x, y, c):
        x, y = int(x), int(y)
        if c and 0 <= x < W and 0 <= y < H:
            self.b[y][x] = c

    def get(self, x, y):
        return self.b[y][x] if 0 <= x < W and 0 <= y < H else None

    # ---- masks: sets of pixels
    def mask(self, pts):
        im = Image.new("1", (W, H))
        ImageDraw.Draw(im).polygon([tuple(p) for p in pts], fill=1, outline=1)
        px = im.load()
        return {(x, y) for y in range(H) for x in range(W) if px[x, y]}

    def ell(self, cx, cy, rx, ry):
        return {(x, y) for y in range(max(0, int(cy - ry)), min(H, int(cy + ry) + 2))
                for x in range(max(0, int(cx - rx)), min(W, int(cx + rx) + 2))
                if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1}

    def under(self, f, y1=H):
        """Everything below the height line f(x)."""
        return {(x, y) for x in range(W) for y in range(max(0, int(f(x))), y1)}

    def fill(self, m, c):
        for x, y in m:
            self.set(x, y, c(x, y) if callable(c) else c)

    def poly(self, pts, c):
        self.fill(self.mask(pts), c)

    def rect(self, x, y, w, h, c):
        for j in range(int(h)):
            for i in range(int(w)):
                self.set(x + i, y + j, c)

    def line(self, x0, y0, x1, y1, c, w=1):
        n = int(max(abs(x1 - x0), abs(y1 - y0), 1))
        for i in range(n + 1):
            x, y = x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n
            for j in range(w):
                self.set(round(x) + (j if abs(y1 - y0) >= abs(x1 - x0) else 0),
                         round(y) + (0 if abs(y1 - y0) >= abs(x1 - x0) else j), c)

    def bands(self, stops, m=None):
        """Flat sky bands with one row of checker where two meet. stops = [(y, colour), ...]"""
        for y in range(H):
            for x in range(W):
                if m is not None and (x, y) not in m:
                    continue
                c = [k for yy, k in stops if yy <= y][-1]
                nx = [k for yy, k in stops if yy in (y + 1, y + 2)]
                if nx and (x + y) % 2:
                    c = nx[0]
                if SOFT_BANDS:                                    # two thinner rows either side, as in the originals' skies
                    nx = [k for yy, k in stops if yy in (y + 3, y + 4, y + 5, y + 6)]
                    pv = [(yy, i) for i, (yy, k) in enumerate(stops) if yy in (y, y - 1, y - 2, y - 3) and i]
                    if nx and ((y % 2 == 0 and (x + y // 2 * 2) % 4 == 0) or ((nx and [1 for yy, k in stops if yy in (y + 3, y + 4)]) and (x + y) % 2 and y % 2)):
                        c = nx[0]
                    if pv and y % 2 and (x + y) % 4 == 1:
                        c = stops[pv[0][1] - 1][1]
                self.set(x, y, c)

    # ---- materials
    def rocks(self, m, ramp, size=(20, 14), seed=1, p=2.6, light=None, crack=0.07, jitter=0.36, tex=0.5, merge=0.42):
        """Faceted boulders. ramp = crack, dark, mid, light, highlight."""
        sx, sy = size
        pts = {}

        def pt(i, j):
            if (i, j) not in pts:
                pts[i, j] = ((i + .5 + (j % 2) * .5 + (_h(i, j, seed) - .5) * 2 * jitter) * sx,
                             (j + .5 + (_h(i, j, seed + 1) - .5) * 2 * jitter) * sy,
                             .82 + .36 * _h(i, j, seed + 2), _h(i, j, seed + 3), _h(i, j, seed + 4))
            return pts[i, j]
        for x, y in m:
            gi, gj = int(x // sx), int(y // sy)
            near = []
            for j in range(gj - 2, gj + 3):
                for i in range(gi - 2, gi + 3):
                    cx, cy, r, a, b = pt(i, j)
                    dx, dy = (x - cx) / sx, (y - cy) / sy
                    near.append(((abs(dx) ** p + abs(dy) ** p) ** (1 / p) / r, dx, dy, a, b, (i, j)))
            near.sort()
            d, dx, dy, a, b, (ci, cj) = near[0]
            edge = near[1][0] - d
            ni, nj = near[1][5]
            joined = _h(min(ci, ni) * 3 + max(ci, ni), min(cj, nj) * 3 + max(cj, nj), seed + 6) < merge
            wob = (noise(x / 5, y / 3.2, seed + 9) - .5) * tex
            k = (light(x, y) if light else 0)
            up = dx * (.25 + .9 * a) + dy * 1.25 + wob * .55 - k * .5      # top facet
            rt = dx * 1.15 + dy * (.1 + .6 * b) + wob * .5 - k * .5        # right facet
            deep = noise(x / 9, y / 7, seed + 12)
            if edge < crack * (1.5 if dy > .1 or dx > .3 else .7) * (1.5 if deep > .62 else .8) and not (joined and deep < .7):
                t = 0 if deep > .42 and (dy > -.1 or dx > .2) else 1
            elif rt > .34 or up > .5:
                t = 1
            elif up < -.3 + .12 * b:
                t = 3
            else:
                t = 2
                if up < -.2 + .12 * b and (x + y) % 2 and a > .45:
                    t = 3
            if t == 3 and len(ramp) > 4 and up < -.52 and dx < .15:
                t = 4
            if k < -.6:
                t = max(0, t - 1)
            self.set(x, y, ramp[t])

    def cliff(self, m, ramp, seed=1, sx=4, sy=26, slant=0.0, light=None):
        """Vertical striations, as on the far cliffs of Rock Tunnel. ramp = dark .. light."""
        n = len(ramp)
        for x, y in m:
            u = x + y * slant
            v = .62 * noise(u / sx, y / sy, seed) + .38 * noise(u / (sx * 2.7), y / (sy * .45), seed + 5)
            v = (v - .5) * 1.7 + .5 + (light(x, y) if light else 0)
            self.set(x, y, ramp[max(0, min(n - 1, int(v * n)))])

    def bush(self, f, ramp, y1=H, seed=1, r=9, x0=0, x1=W, teeth=2.2):
        """Leafy mass below f(x): overlapping clumps with sawtooth edges. ramp = dark, mid, light."""
        rnd = random.Random(seed)
        clumps = []
        y = -r
        while y < H + r:
            x = x0 - r
            while x < x1 + r:
                cx, cy = x + rnd.uniform(-3, 3), y + rnd.uniform(-2, 2)
                if 0 <= cx < W or x0 <= cx < x1:
                    top = f(max(0, min(W - 1, cx)))
                    if cy > top + r * .55 and cy < y1 + r:
                        clumps.append((cy, cx, r * rnd.uniform(.8, 1.25)))
                x += r * 1.15
            y += r * .62
        for x in range(max(0, int(x0)), min(W, int(x1))):      # solid body
            for yy in range(int(f(x) + r * .8), y1):
                self.set(x, yy, ramp[0])
        for cy, cx, rr in sorted(clumps):
            for yy in range(int(cy - rr - 3), int(cy + rr * .7)):
                for xx in range(int(cx - rr * 1.25 - 3), int(cx + rr * 1.25 + 4)):
                    if not (x0 <= xx < x1 and yy < y1):
                        continue
                    ang = math.atan2(yy - cy, xx - cx)
                    saw = (((ang * rr / 2.6) % 1) - .5) * teeth + (_h(xx // 2, yy // 2, seed) - .5) * 1.6
                    d = math.hypot((xx - cx) / 1.25, yy - cy) + saw
                    if d > rr:
                        continue
                    leaf = (_h((xx + (yy // 2) % 2) // 2, yy // 2, seed + 3) - .5)
                    u = ((xx - cx) * .45 + (yy - cy)) / rr + leaf * .75
                    self.set(xx, yy, ramp[2] if u < -.42 else ramp[1] if u < .28 else ramp[0])

    def tuft(self, x, y, ramp, n=9, length=22, spread=1.2, seed=1, width=3.0):
        """A fern / agave clump, blades fanning from (x, y). ramp = dark, mid, light."""
        rnd = random.Random(seed)
        blades = [(-spread + 2 * spread * i / (n - 1) + rnd.uniform(-.08, .08)) for i in range(n)]
        for a in sorted(blades, key=lambda v: -abs(v)):
            ln = length * rnd.uniform(.75, 1.1) * (1 - .18 * abs(a))
            px, py, ang = x, y, a * .55
            steps = int(ln * 1.6)
            for i in range(steps):
                t = i / steps
                w = max(.6, width * math.sin(math.pi * min(1, .25 + t * .78)))
                for k in range(-int(w), int(w) + 1):
                    nx, ny = math.cos(ang), math.sin(ang)
                    c = ramp[2] if k <= -int(w) and w > 1 else ramp[0] if k >= int(w) and w > 1 else ramp[1]
                    if (a > 0) and w > 1:
                        c = ramp[2] if k <= -int(w) + 0 else ramp[0] if k >= int(w) else ramp[1]
                    self.set(px + k * nx * .6, py + k * ny * .6, c)
                px += math.sin(ang) * .63
                py -= math.cos(ang) * .63
                ang += a * .045 + (.02 if a > 0 else -.02)

    def grass(self, x0, x1, y, ramp, hgt=6, seed=1):
        """A fringe of short blades standing on y (number or function)."""
        rnd = random.Random(seed)
        for x in range(x0, x1):
            yy = y(x) if callable(y) else y
            h = hgt * rnd.uniform(.3, 1)
            c = rnd.choice(ramp)
            for i in range(int(h)):
                self.set(x + (i * rnd.choice((-1, 0, 0, 1)) // 4), yy - i, c)

    def cloud(self, blobs, light, shade=None, edge=None):
        """blobs = [(cx, cy, rx, ry)]; flat light body, shade on the lower right, soft checker rim."""
        for cx, cy, rx, ry in blobs:
            if edge:
                for x, y in self.ell(cx, cy, rx + 1.6, ry + 1.2):
                    if (x + y) % 2:
                        self.set(x, y, edge)
        if shade:
            for cx, cy, rx, ry in blobs:
                self.fill(self.ell(cx, cy, rx, ry), shade)
        for cx, cy, rx, ry in blobs:
            o = (1.2, 1.6) if shade else (0, 0)
            self.fill(self.ell(cx - o[0], cy - o[1], max(1, rx - o[0]), max(1, ry - o[1])), light)

    def cave(self, pts, dark, rim=None, seed=3):
        """Cave mouth: one flat slate shape with a broken rim."""
        m = self.mask(pts)
        if rim:
            for x, y in m:
                for dx, dy in ((-2, 0), (2, 0), (0, -2), (-1, -1), (1, -1), (3, 1), (-3, 1)):
                    q = (x + dx, y + dy)
                    if q not in m:
                        self.set(*q, rim)
        self.fill(m, dark)
        return m

    # ---- output
    def image(self):
        im = Image.new("RGB", (W, H))
        px = im.load()
        for y in range(H):
            for x in range(W):
                px[x, y] = self.pal[self.b[y][x]]
        return im


class _Cv:
    def __init__(self, im):
        self.px = im.load()

    def set(self, x, y, c):
        self.px[x, y] = c


def frame(art, name):
    """The whole 240x160 screen as the game shows it: black bars, name box, ROM font."""
    from gamefont import draw_text, text_width
    t = Image.open(os.path.join(ROOT, "docs/tutorials/img/map_preview_screen/templates/map_preview_template.png"))
    out = t.convert("RGB").crop((0, 0, 240, 160))
    out.paste(art.image() if isinstance(art, Art) else art, (0, 24))
    draw_text(_Cv(out), (104 - text_width(name)) // 2, 2, name, (65, 74, 90), (213, 213, 213))
    return out


def stats(art):
    im = art.image()
    tiles = {im.crop((x, y, x + 8, y + 8)).tobytes() for y in range(0, H, 8) for x in range(0, W, 8)}
    px = im.load()
    d = sum(1 for y in range(H - 1) for x in range(W - 1)
            if px[x, y] == px[x + 1, y + 1] != px[x + 1, y] == px[x, y + 1])
    return len(im.getcolors()), len(tiles), 100 * d / (W * H)
