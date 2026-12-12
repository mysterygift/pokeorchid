"""Draw a Gen 3 back sprite by hand from a finished 2D front (owner art shrunk by downscale.py).

The usual way pixel artists make a back sprite from a front:

  1. mirror it, so it faces up-right towards the enemy, like every Gen 3 back;
  2. grow it about 1.1x (vanilla backs are ~1.22x the front's area) and sit it low in the box;
  3. paint the face and belly over with the back's colours (fur, shell, back of the head);
  4. reshade the repainted areas with top-left light;
  5. hand-draw what only shows from behind (back of the ears, tail crossing in front, mane,
     back markings, shell spikes, the back of a hat) as small ASCII pixel patches.

Every colour must come from the front's palette, because front and back share one palette. You
can add colours while there is room (15 max): see `add_colour`.

Coordinates are the 64x64 back box: x right, y down. Run `b.preview(path)` often. It writes
the front and back side by side at 6x with a coordinate grid, so you can read pixel positions
off it for the next edit.

    from backkit import Back
    b = Back("gen3/tigercub")              # loads front.png + normal.pal
    b.mirror().grow(1.1).place(cx=32, bottom=62)
    body = b.ramp("#f4e735", "#e1b417", "#a4732b")     # light -> dark, palette colours
    b.paint(b.flood(30, 40, same=True), body)          # repaint a region
    b.paint(b.ellipse(30, 30, 10, 8), body, shade=True)   # and reshade it as a dome
    b.patch(40, 20, '''
        .KK.
        KyyK
        .KK.''', K="#101010", y="#f4e735")
    b.save()                                # writes back.png into the same folder
"""
import os
import warnings

from PIL import Image, ImageDraw

warnings.filterwarnings("ignore", category=DeprecationWarning)

KEY = (152, 208, 160)


def _hex(c):
    if isinstance(c, str):
        c = c.lstrip("#")
        return tuple(int(c[i:i + 2], 16) for i in (0, 2, 4))
    return tuple(c)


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
    return sum((A[i] - B[i]) ** 2 for i in range(3))


def _load_indexed(path):
    im = Image.open(path)
    idx = im.load()
    rgb = im.convert("RGB").load()
    w, h = im.size
    return [[rgb[x, y] if idx[x, y] != 0 else None for x in range(w)] for y in range(h)]


class Back:
    def __init__(self, design_dir):
        self.dir = design_dir
        self.front = _load_indexed(os.path.join(design_dir, "front.png"))
        self.pal = []
        with open(os.path.join(design_dir, "normal.pal")) as f:
            lines = f.read().split()
        vals = [int(v) for v in lines[3:]]
        cols = [tuple(vals[i:i + 3]) for i in range(0, len(vals), 3)][1:]
        used = {c for r in self.front for c in r if c is not None}
        self.pal = [c for c in cols if c in used]
        self.g = [row[:] for row in self.front]

    # ---- whole-sprite steps -------------------------------------------------------------
    def mirror(self):
        self.g = [row[::-1] for row in self.g]
        return self

    def _bbox(self):
        ys = [y for y, r in enumerate(self.g) if any(c is not None for c in r)]
        xs = [x for x in range(len(self.g[0])) if any(r[x] is not None for r in self.g)]
        return min(xs), min(ys), max(xs), max(ys)

    def crop(self):
        x0, y0, x1, y1 = self._bbox()
        self.g = [r[x0:x1 + 1] for r in self.g[y0:y1 + 1]]
        return self

    def grow(self, scale=1.1):
        """Enlarge by duplicating the rows/columns where a copy shows least: rows that cross
        no horizontal edge, so outlines stay 1 px."""
        self.crop()
        self.g = _grow_cols(self.g, round(len(self.g[0]) * scale))
        self.g = _T(_grow_cols(_T(self.g), round(len(self.g) * scale)))
        return self

    def place(self, cx=32, bottom=62):
        """Centre on x=cx with the lowest pixel on row `bottom`. Bottom > 63 cuts the sprite
        off at the box edge, which big vanilla backs do."""
        self.crop()
        w, h = len(self.g[0]), len(self.g)
        ox, oy = round(cx - w / 2), bottom + 1 - h
        out = [[None] * 64 for _ in range(64)]
        for y in range(h):
            for x in range(w):
                X, Y = x + ox, y + oy
                if 0 <= X < 64 and 0 <= Y < 64:
                    out[Y][X] = self.g[y][x]
        self.g = out
        return self

    # ---- colours ------------------------------------------------------------------------
    def colour(self, c):
        """Snap a colour (hex or tuple) to the nearest palette colour."""
        c = _hex(c)
        return c if c in self.pal else min(self.pal, key=lambda p: _dist(c, p))

    def add_colour(self, c):
        c = _hex(c)
        if c not in self.pal:
            if len(self.pal) >= 15:
                raise ValueError("palette full (15): reuse a colour")
            self.pal.append(c)
        return c

    def ramp(self, *cols):
        """A light-to-dark list of palette colours for painting and shading."""
        return [self.colour(c) for c in cols]

    def colours(self):
        """Print the palette with pixel counts in the front, darkest first."""
        cnt = {}
        for r in self.front:
            for c in r:
                if c is not None:
                    cnt[c] = cnt.get(c, 0) + 1
        for c in sorted(self.pal, key=_lum):
            print("  #%02x%02x%02x  %4d px" % (c + (cnt.get(c, 0),)))

    # ---- regions (sets of (x, y)) -------------------------------------------------------
    def flood(self, x, y, same=True, colours=None, box=None):
        """Connected region from (x, y): same=True keeps to the start pixel's colour;
        colours=[...] keeps to any of those colours; box=(x0,y0,x1,y1) limits it."""
        start = self.g[y][x]
        ok = {start} if same and colours is None else {self.colour(c) for c in (colours or [])}
        seen, st = set(), [(x, y)]
        while st:
            p = st.pop()
            if p in seen:
                continue
            px, py = p
            if not (0 <= px < 64 and 0 <= py < 64) or self.g[py][px] not in ok:
                continue
            if box and not (box[0] <= px <= box[2] and box[1] <= py <= box[3]):
                continue
            seen.add(p)
            st += [(px + 1, py), (px - 1, py), (px, py + 1), (px, py - 1)]
        return seen

    def ellipse(self, cx, cy, rx, ry, inside=True):
        """Pixels of an ellipse; inside=True keeps only opaque pixels."""
        out = set()
        for y in range(int(cy - ry) - 1, int(cy + ry) + 2):
            for x in range(int(cx - rx) - 1, int(cx + rx) + 2):
                if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1.0 and 0 <= x < 64 and 0 <= y < 64:
                    if not inside or self.g[y][x] is not None:
                        out.add((x, y))
        return out

    def box(self, x0, y0, x1, y1, inside=True):
        return {(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)
                if 0 <= x < 64 and 0 <= y < 64 and (not inside or self.g[y][x] is not None)}

    def of(self, *cols, region=None):
        """All pixels of the given colours (inside region if given)."""
        cs = {self.colour(c) for c in cols}
        pts = region if region is not None else {(x, y) for y in range(64) for x in range(64)}
        return {(x, y) for x, y in pts if self.g[y][x] in cs}

    def inner(self, region, depth=1):
        """The region minus the silhouette outline: drops pixels within `depth` px of
        transparency. Face features, inner lines and belly marks inside it are kept, so
        paint(..., keep_outline=False) repaints them."""
        out = set()
        for x, y in region:
            ok = True
            for dy in range(-depth, depth + 1):
                for dx in range(-depth, depth + 1):
                    if abs(dx) + abs(dy) > depth:
                        continue
                    X, Y = x + dx, y + dy
                    if not (0 <= X < 64 and 0 <= Y < 64) or self.g[Y][X] is None:
                        ok = False
            if ok:
                out.add((x, y))
        return out

    # ---- painting -----------------------------------------------------------------------
    def paint(self, region, ramp, shade=True, light=(-0.55, -0.75), keep_outline=True,
              weights=None):
        """Repaint a region. With shade=True it is shaded as a dome lit from the top-left:
        ramp[0] (lightest) at the top-left, ramp[-1] at the bottom-right, in Gen 3 proportions
        (mostly mid-tone; weights=(...) overrides). keep_outline leaves very dark pixels alone:
        pass keep_outline=False with b.inner(region) to paint over eyes and mouths."""
        ramp = [self.colour(c) if not isinstance(c, tuple) or c not in self.pal else c for c in ramp]
        pts = [p for p in region if not (keep_outline and self.g[p[1]][p[0]] is not None
                                         and _lum(self.g[p[1]][p[0]]) < 36)]
        if not pts:
            return self
        if not shade or len(ramp) == 1:
            for x, y in pts:
                self.g[y][x] = ramp[0] if len(ramp) == 1 else ramp[len(ramp) // 2]
            return self
        xs = [p[0] for p in pts]
        ys = [p[1] for p in pts]
        cx, cy = (min(xs) + max(xs)) / 2, (min(ys) + max(ys)) / 2
        rx, ry = max(1, (max(xs) - min(xs)) / 2 + 0.5), max(1, (max(ys) - min(ys)) / 2 + 0.5)
        lx, ly = light
        n = len(ramp)
        vals = []
        for x, y in pts:
            nx, ny = (x - cx) / rx, (y - cy) / ry
            nz = max(0.0, 1 - nx * nx - ny * ny) ** 0.5
            vals.append((lx * nx + ly * ny + 0.35 * nz, (x, y)))
        vals.sort(key=lambda t: -t[0])
        # Gen 3 tone split: a small highlight, mostly mid-tone, a rim of shadow
        w = {2: (0.4, 0.6), 3: (0.22, 0.53, 0.25), 4: (0.12, 0.38, 0.3, 0.2),
             5: (0.08, 0.22, 0.35, 0.22, 0.13)}.get(n, [1.0 / n] * n)
        if weights:
            w = weights
        cuts, acc = [], 0.0
        for f in w:
            acc += f
            cuts.append(acc * len(vals))
        for i, (_, (x, y)) in enumerate(vals):
            k = next((j for j, c in enumerate(cuts) if i < c), n - 1)
            self.g[y][x] = ramp[k]
        return self

    def set(self, region, colour):
        c = self.colour(colour) if colour is not None else None
        for x, y in region:
            self.g[y][x] = c
        return self

    def erase(self, region):
        return self.set(region, None)

    def patch(self, x0, y0, art, **legend):
        """Paste ASCII pixel art with its top-left at (x0, y0). '.' = leave as is,
        ' ' (inside a row) = leave as is, '_' = make transparent; letters map to colours
        via legend, e.g. K="#101010"."""
        rows = [r.strip() for r in art.strip("\n").split("\n")]
        cmap = {k: (self.colour(v) if v is not None else None) for k, v in legend.items()}
        for dy, row in enumerate(rows):
            for dx, ch in enumerate(row):
                if ch in ". ":
                    continue
                X, Y = x0 + dx, y0 + dy
                if 0 <= X < 64 and 0 <= Y < 64:
                    self.g[Y][X] = None if ch == "_" else cmap[ch]
        return self

    def outline(self, colour="dark", region=None):
        """Draw a 1 px outline round the silhouette (or round `region`) on transparent pixels
        that touch it. colour='dark' uses the palette's darkest colour."""
        c = min(self.pal, key=_lum) if colour == "dark" else self.colour(colour)
        src = region if region is not None else {(x, y) for y in range(64) for x in range(64)
                                                if self.g[y][x] is not None}
        add = set()
        for x, y in src:
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                X, Y = x + dx, y + dy
                if 0 <= X < 64 and 0 <= Y < 64 and self.g[Y][X] is None:
                    add.add((X, Y))
        for x, y in add:
            self.g[y][x] = c
        return self

    def edge(self, region, colour="dark"):
        """Turn the outer ring of a region into an outline (an inner contour line, e.g. where
        a tail now crosses in front of the body)."""
        c = min(self.pal, key=_lum) if colour == "dark" else self.colour(colour)
        for x, y in region:
            if any((x + dx, y + dy) not in region for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                self.g[y][x] = c
        return self

    # ---- output -------------------------------------------------------------------------
    def preview(self, path, zoom=6, grid=True):
        """Front (as drawn) and back side by side at `zoom`, with faint coordinate lines every
        8 px (labelled) so you can read positions for the next edit."""
        S = zoom

        def img(g):
            im = Image.new("RGB", (64, 64), (250, 250, 244))
            px = im.load()
            for y in range(64):
                for x in range(64):
                    if g[y][x] is not None:
                        px[x, y] = g[y][x]
            return im.resize((64 * S, 64 * S), Image.NEAREST)
        o = Image.new("RGB", (64 * S * 2 + 40, 64 * S + 20), (236, 236, 228))
        d = ImageDraw.Draw(o)
        for k, g in enumerate((self.front, self.g)):
            ox = 20 + k * (64 * S + 10)
            o.paste(img(g), (ox, 16))
            if grid:
                for v in range(8, 64, 8):
                    for t in range(0, 64 * S, 3):      # dotted lines, so pixels stay visible
                        o.putpixel((ox + v * S, 16 + t), (220, 90, 90))
                        o.putpixel((ox + t, 16 + v * S), (220, 90, 90))
                    d.text((ox + v * S - 4, 3), str(v), fill=(160, 40, 40))
                    d.text((ox - 16, 16 + v * S - 5), str(v), fill=(160, 40, 40))
        o.save(path)
        return path

    def check(self):
        """Vanilla back rules: area 1.1-1.6x the front (median 1.22), lowest pixel at y >= 54
        or cut by the bottom edge, centred near x = 32, at most 15 colours."""
        def stats(g):
            pts = [(x, y) for y in range(64) for x in range(64) if g[y][x] is not None]
            xs = [p[0] for p in pts]
            ys = [p[1] for p in pts]
            return len(pts), (min(xs), min(ys), max(xs), max(ys)), sum(xs) / len(xs)
        fa, fb, _ = stats(self.front)
        ba, bb, bcx = stats(self.g)
        cols = {c for r in self.g for c in r if c is not None} | {c for r in self.front for c in r if c is not None}
        msgs = []
        r = ba / fa
        if not 1.05 <= r <= 1.7:
            msgs.append("area ratio %.2f (want 1.1-1.6)" % r)
        if bb[3] < 54:
            msgs.append("bottom y=%d (want >= 54, or cut by the edge)" % bb[3])
        if not 26 <= bcx <= 38:
            msgs.append("mass centre x=%.0f (want ~32)" % bcx)
        if len(cols) > 15:
            msgs.append("%d colours (max 15)" % len(cols))
        print("back %dx%d at %s, area ratio %.2f, %d colours: %s" % (
            bb[2] - bb[0] + 1, bb[3] - bb[1] + 1, bb, r, len(cols), "; ".join(msgs) or "OK"))
        return not msgs

    def save(self, out_dir=None):
        out_dir = out_dir or self.dir
        used = {c for r in self.g for c in r if c is not None}
        bad = [c for c in used if c not in self.pal]
        if bad:
            raise ValueError("colours not in palette: %s" % bad)
        # the front keeps its indices; colours added for the back go into free slots
        with open(os.path.join(out_dir, "normal.pal")) as f:
            vals = [int(v) for v in f.read().split()[3:]]
        old = [tuple(vals[i:i + 3]) for i in range(0, len(vals), 3)]
        fr_used = {c for r in self.front for c in r if c is not None}
        slots = old[:]
        taken = {i for i in range(1, 16) if slots[i] in fr_used}
        for c in self.pal:
            if not any(slots[i] == c for i in taken):
                i = next(i for i in range(1, 16) if i not in taken)
                slots[i] = c
                taken.add(i)
        flat = []
        for c in slots:
            flat += list(c)
        im = Image.new("P", (64, 64), 0)
        im.putpalette(flat + [0] * (768 - len(flat)))
        p = im.load()
        for y in range(64):
            for x in range(64):
                c = self.g[y][x]
                if c is not None:
                    p[x, y] = next(i for i in sorted(taken) if slots[i] == c)
        im.save(os.path.join(out_dir, "back.png"), transparency=0)
        if slots != old:       # palette grew: rewrite front with the same indices + the pal file
            fim = Image.open(os.path.join(out_dir, "front.png"))
            fim.putpalette(flat + [0] * (768 - len(flat)))
            fim.save(os.path.join(out_dir, "front.png"), transparency=0)
            with open(os.path.join(out_dir, "normal.pal"), "w") as f:
                f.write("JASC-PAL\r\n0100\r\n16\r\n")
                for c in slots:
                    f.write("%d %d %d\r\n" % c)
        return os.path.join(out_dir, "back.png")


def _T(g):
    return [list(r) for r in zip(*g)]


def _grow_cols(g, target):
    w = len(g[0])
    k = target - w
    if k <= 0:
        return g

    def cost(x):        # how visible a duplicate of column x is: pixels that differ from x-1
        c = 0
        for row in g:
            a, b = row[x], row[x - 1] if x > 0 else None
            c += a != b
        return c
    seg = w / k
    dup = []
    for i in range(k):
        lo, hi = max(1, int(i * seg)), min(w - 2, int((i + 1) * seg) - 1)
        cands = [x for x in range(lo, hi + 1) if not dup or x > dup[-1] + 1] or [min(w - 2, (dup or [0])[-1] + 2)]
        dup.append(min(cands, key=lambda x: (cost(x), abs(x - (lo + hi) / 2))))
    ds = set(dup)
    return [[c for x, c in enumerate(row) for _ in range(2 if x in ds else 1)] for row in g]
