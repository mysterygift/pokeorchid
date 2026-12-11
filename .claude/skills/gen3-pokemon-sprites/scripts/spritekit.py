#!/usr/bin/env python3
"""spritekit: build Gen 3-style Pokemon battle sprites from shapes.

You describe a pose as layered parts (ellipses, polygons, tapered tubes, ASCII patches), each
with a colour ramp. spritekit gives every part rounded form shading lit from the top-left,
shadow where nearer parts overlap, dark lines between overlapping parts, a selective outline
(the material's own dark tone on lit edges, near-black on shadow edges), and then packs the front
and back into one shared 16-colour palette. The numbers behind these rules are in
references/sprite_style.md.

Minimal use (see examples/ for whole designs):

    from spritekit import Design
    d = Design("Pebblit")
    body = d.ramp("body", "#8a9cb0")             # 4 tones + coloured outline tone, auto
    eye  = d.color("eye", "#f8f8f8")
    f = d.front()
    f.ellipse("body", 32, 44, 14, 11, body)
    f.eye(26, 41, "bead")
    b = d.back()
    b.ellipse("body", 30, 50, 20, 15, body)
    d.save("out/pebblit")                        # front/back/pals/icon/footprint/preview

Coordinates are pixels on the 64x64 canvas, x right, y down.
"""
import colorsys
import math
import os

from PIL import Image, ImageDraw

W = H = 64
LIGHT = (-0.55, -0.75, 1.0)          # top-left, towards the viewer
_l = math.sqrt(sum(c * c for c in LIGHT))
LIGHT = tuple(c / _l for c in LIGHT)
LIGHT2D = (-0.6, -0.8)
BLACK = (16, 16, 16)                  # vanilla Gen 3 near-black (247 of 385 sprites)
TRANSPARENT = (152, 208, 160)         # index 0 key colour (any unused colour works)


# ---------------------------------------------------------------- colour helpers

def rgb(c):
    if isinstance(c, str):
        c = c.lstrip("#")
        return tuple(int(c[i:i + 2], 16) for i in (0, 2, 4))
    return tuple(int(v) for v in c)


def lum(c):
    return 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]


def snap5(c):
    """GBA colours are 5 bits per channel: snap to the values the game will really show."""
    return tuple(min(255, (v >> 3) << 3) for v in c)


def _tone(base, target_l, dsat, dhue):
    h, s, v = colorsys.rgb_to_hsv(*(x / 255 for x in base))
    h = (h + dhue / 360) % 1
    s = max(0, min(1, s + dsat))
    lo, hi = 0.0, 1.0
    for _ in range(24):                # solve V for the target luminance
        mid = (lo + hi) / 2
        c = colorsys.hsv_to_rgb(h, s, mid)
        if lum([x * 255 for x in c]) < target_l:
            lo = mid
        else:
            hi = mid
    c = colorsys.hsv_to_rgb(h, s, (lo + hi) / 2)
    return snap5([round(x * 255) for x in c])


def _hue_towards(base, target_deg, amount):
    h = colorsys.rgb_to_hsv(*(x / 255 for x in base))[0] * 360
    d = (target_deg - h + 180) % 360 - 180
    return max(-abs(amount), min(abs(amount), d))


class Ramp:
    """Colours of one material, dark -> light. tones[0] is the material's own outline tone."""

    def __init__(self, name, tones, outline=None):
        self.name = name
        self.tones = [snap5(rgb(t)) for t in tones]
        # does tones[0] serve as the coloured outline / line tone?
        self.outline = (len(self.tones) >= 4) if outline is None else outline

    @classmethod
    def auto(cls, name, base, n=4, outline=True, step=32, hue_shift=8, highlight_desat=0.12):
        """base = the mid tone. n = body tones (3-5) not counting the outline tone.

        Measured on the 385 vanilla sprites: 3-4 tones per material, about 32 luminance per step,
        the light end ~0.2 less saturated than the dark end, hue drifting a few degrees warm
        (towards yellow) as it lightens and cool (towards blue) as it darkens.
        """
        base = rgb(base)
        L = lum(base)
        # where the base sits in the ramp: n=3 -> [shadow, base, light]; n=4 adds a highlight;
        # n=5 adds a deep shadow below the shadow.
        offsets = {1: [0], 2: [0, 1], 3: [-1, 0, 1], 4: [-1, 0, 1, 2], 5: [-2, -1, 0, 1, 2]}[n]
        tones = []
        for k in offsets:
            if k == 0:
                tones.append(snap5(base))
                continue
            tl = max(18, min(246, L + k * step - (6 if k > 1 else 0)))
            if k > 0:
                tones.append(_tone(base, tl, -highlight_desat * k / 2, _hue_towards(base, 60, hue_shift * k / 2)))
            else:
                tones.append(_tone(base, tl, 0.08 * -k, _hue_towards(base, 240, hue_shift * -k / 2)))
        if outline:
            tl = max(14, min(L * 0.38, tones[0] and lum(tones[0]) - 26))
            tones.insert(0, _tone(base, tl, 0.18, _hue_towards(base, 240, hue_shift)))
        return cls(name, tones, outline)

    def __len__(self):
        return len(self.tones)


# ---------------------------------------------------------------- shapes (masks)

class Mask:
    __slots__ = ("b",)

    def __init__(self, b=None):
        self.b = b if b is not None else [[False] * W for _ in range(H)]

    def __or__(self, o):
        return Mask([[a or c for a, c in zip(r1, r2)] for r1, r2 in zip(self.b, o.b)])

    def __and__(self, o):
        return Mask([[a and c for a, c in zip(r1, r2)] for r1, r2 in zip(self.b, o.b)])

    def __sub__(self, o):
        return Mask([[a and not c for a, c in zip(r1, r2)] for r1, r2 in zip(self.b, o.b)])

    def get(self, x, y):
        return 0 <= x < W and 0 <= y < H and self.b[y][x]

    def count(self):
        return sum(sum(r) for r in self.b)

    def pixels(self):
        return [(x, y) for y in range(H) for x in range(W) if self.b[y][x]]

    def shift(self, dx, dy):
        m = Mask()
        for x, y in self.pixels():
            if 0 <= x + dx < W and 0 <= y + dy < H:
                m.b[y + dy][x + dx] = True
        return m

    def mirror(self, axis_x=31.5):
        m = Mask()
        for x, y in self.pixels():
            nx = int(round(2 * axis_x - x))
            if 0 <= nx < W:
                m.b[y][nx] = True
        return m


def _from_test(test, bbox=(0, 0, W - 1, H - 1)):
    m = Mask()
    x0, y0, x1, y1 = bbox
    for y in range(max(0, int(y0)), min(H, int(math.ceil(y1)) + 1)):
        for x in range(max(0, int(x0)), min(W, int(math.ceil(x1)) + 1)):
            if test(x + 0.5, y + 0.5):
                m.b[y][x] = True
    return m


def ellipse(cx, cy, rx, ry, rot=0):
    """Pixel-centre ellipse. cx/cy may be .5 for even widths. rot in degrees."""
    c, s = math.cos(math.radians(rot)), math.sin(math.radians(rot))
    r = max(rx, ry) + 1

    def t(x, y):
        dx, dy = x - cx - 0.5, y - cy - 0.5
        u, v = dx * c + dy * s, -dx * s + dy * c
        return (u / rx) ** 2 + (v / ry) ** 2 <= 1.0

    return _from_test(t, (cx - r, cy - r, cx + r, cy + r))


def poly(points):
    """Filled polygon (even-odd), points as (x, y) in pixel units."""
    pts = [(px + 0.5, py + 0.5) for px, py in points]   # so integer coords hit pixel centres

    def t(x, y):
        inside = False
        j = len(pts) - 1
        for i in range(len(pts)):
            xi, yi = pts[i]
            xj, yj = pts[j]
            if (yi > y) != (yj > y) and x < (xj - xi) * (y - yi) / (yj - yi + 1e-9) + xi:
                inside = not inside
            j = i
        return inside

    xs = [p[0] for p in points]
    ys = [p[1] for p in points]
    return _from_test(t, (min(xs) - 1, min(ys) - 1, max(xs) + 1, max(ys) + 1))


def _catmull(points, steps=8):
    if len(points) < 3:
        out = []
        (x0, y0), (x1, y1) = points[0], points[-1]
        for i in range(steps + 1):
            t = i / steps
            out.append((x0 + (x1 - x0) * t, y0 + (y1 - y0) * t))
        return out
    p = [points[0]] + list(points) + [points[-1]]
    out = []
    for i in range(1, len(p) - 2):
        for k in range(steps):
            t = k / steps
            t2, t3 = t * t, t * t * t
            out.append(tuple(0.5 * ((2 * p[i][d]) + (-p[i - 1][d] + p[i + 1][d]) * t +
                                    (2 * p[i - 1][d] - 5 * p[i][d] + 4 * p[i + 1][d] - p[i + 2][d]) * t2 +
                                    (-p[i - 1][d] + 3 * p[i][d] - 3 * p[i + 1][d] + p[i + 2][d]) * t3)
                             for d in (0, 1)))
    out.append(points[-1])
    return out


def tube(points, radii):
    """Tapered tube along a smooth curve through `points` (limbs, tails, necks, tentacles).
    radii: one number, or one per point (interpolated along the curve)."""
    if not isinstance(radii, (list, tuple)):
        radii = [radii] * len(points)
    path = _catmull(points, 10)
    n = len(path)
    rs = []
    for i in range(n):
        t = i / max(1, n - 1) * (len(radii) - 1)
        a = int(t)
        b = min(a + 1, len(radii) - 1)
        rs.append(radii[a] + (radii[b] - radii[a]) * (t - a))
    xs = [p[0] for p in path]
    ys = [p[1] for p in path]
    R = max(rs) + 1

    def t(x, y):
        for (px, py), r in zip(path, rs):
            if (x - px - 0.5) ** 2 + (y - py - 0.5) ** 2 <= r * r:
                return True
        return False

    return _from_test(t, (min(xs) - R, min(ys) - R, max(xs) + R, max(ys) + R))


def blob(points, steps=6):
    """Smooth closed outline through control points (Catmull-Rom). The main tool for organic
    bodies, heads and tufts: put points where the contour should bulge or pinch."""
    pts = list(points)
    n = len(pts)
    out = []
    for i in range(n):
        p0, p1, p2, p3 = pts[i - 1], pts[i], pts[(i + 1) % n], pts[(i + 2) % n]
        for k in range(steps):
            t = k / steps
            t2, t3 = t * t, t * t * t
            out.append(tuple(0.5 * ((2 * p1[d]) + (-p0[d] + p2[d]) * t +
                                    (2 * p0[d] - 5 * p1[d] + 4 * p2[d] - p3[d]) * t2 +
                                    (-p0[d] + 3 * p1[d] - 3 * p2[d] + p3[d]) * t3) for d in (0, 1)))
    return poly(out)


def spiky(cx, cy, rx, ry, spikes=8, depth=0.35, start=0, end=360, phase=0.0, rot=0):
    """Ellipse whose rim between angles start..end (degrees, 0 = right, 90 = down) is cut
    into `spikes` points: fur tufts, manes, leaf edges, flames, crystal crowns."""
    pts = []
    c, s_ = math.cos(math.radians(rot)), math.sin(math.radians(rot))
    N = 96
    for i in range(N):
        a = 360 * i / N
        r = 1.0
        rel = (a - start) % 360
        span = (end - start) % 360 or 360
        if rel <= span:
            f = (rel / span * spikes + phase) % 1.0
            r = 1.0 - depth * abs(2 * f - 1)        # tip at f = 0.5, notch at 0 / 1
        u, v = rx * r * math.cos(math.radians(a)), ry * r * math.sin(math.radians(a))
        pts.append((cx + u * c - v * s_, cy + u * s_ + v * c))
    return poly(pts)


class Transform:
    """Reuse coordinates at another size or mirrored: T = Transform(0.8, anchor=(32, 56)).
    T.pt(x, y), T.pts([...]), T.r(radius). Handy for drawing a pose at one scale, or for
    sizing an evolution from its pre-evolution's sketch. Pixel patches (eyes) are not scaled:
    place them with T.pt and redraw them at the new size."""

    def __init__(self, scale=1.0, anchor=(32, 56), dx=0, dy=0, mirror=False):
        self.s, self.a, self.dx, self.dy, self.m = scale, anchor, dx, dy, mirror

    def pt(self, x, y):
        X = self.a[0] + (x - self.a[0]) * self.s
        if self.m:
            X = 2 * self.a[0] - X
        return (X + self.dx, self.a[1] + (y - self.a[1]) * self.s + self.dy)

    def ipt(self, x, y):
        X, Y = self.pt(x, y)
        return int(round(X)), int(round(Y))

    def pts(self, ps):
        return [self.pt(x, y) for x, y in ps]

    def r(self, v):
        return [x * self.s for x in v] if isinstance(v, (list, tuple)) else v * self.s


def rect(x0, y0, x1, y1):
    m = Mask()
    for y in range(max(0, y0), min(H, y1 + 1)):
        for x in range(max(0, x0), min(W, x1 + 1)):
            m.b[y][x] = True
    return m


def ascii_mask(x, y, rows, on="#"):
    """Exact pixel mask from strings: rows of '#' (on) and anything else (off)."""
    m = Mask()
    for j, row in enumerate(rows):
        for i, ch in enumerate(row):
            if ch in on and 0 <= x + i < W and 0 <= y + j < H:
                m.b[y + j][x + i] = True
    return m


# ---------------------------------------------------------------- shading

def _distance(mask):
    """Chamfer distance (in px) from each inside pixel to the nearest outside pixel."""
    INF = 1e9
    d = [[(INF if mask.b[y][x] else 0.0) for x in range(W)] for y in range(H)]
    a, b = 1.0, 1.4142
    for y in range(H):
        for x in range(W):
            if d[y][x]:
                v = d[y][x]
                for dx, dy, w in ((-1, 0, a), (0, -1, a), (-1, -1, b), (1, -1, b)):
                    nx, ny = x + dx, y + dy
                    v = min(v, (d[ny][nx] if 0 <= nx < W and 0 <= ny < H else 0) + w)
                d[y][x] = v
    for y in range(H - 1, -1, -1):
        for x in range(W - 1, -1, -1):
            if d[y][x]:
                v = d[y][x]
                for dx, dy, w in ((1, 0, a), (0, 1, a), (1, 1, b), (-1, 1, b)):
                    nx, ny = x + dx, y + dy
                    v = min(v, (d[ny][nx] if 0 <= nx < W and 0 <= ny < H else 0) + w)
                d[y][x] = v
    return d


def _normals(mask, bulge=None, profile="round"):
    """Normal per pixel from a height field built on the distance transform.
    round: pillow / sphere (default). flat: only a thin rolled rim. cyl_h / cyl_v: cylinder
    running horizontally / vertically (bands, not a dome)."""
    d = _distance(mask)
    maxd = max((max(r) for r in d), default=1) or 1
    R = bulge or max(2.0, maxd * 0.95)
    if profile == "flat":
        R = min(R, 2.5)

    def h(x, y):
        if not mask.get(x, y):
            return 0.0
        t = min(d[y][x], R) / R
        return R * math.sqrt(max(0.0, 1 - (1 - t) ** 2))

    n = {}
    for x, y in mask.pixels():
        gx = (h(x + 1, y) - h(x - 1, y)) / 2
        gy = (h(x, y + 1) - h(x, y - 1)) / 2
        if profile == "cyl_h":
            gx *= 0.25
        elif profile == "cyl_v":
            gy *= 0.25
        nx, ny, nz = -gx, -gy, 1.0
        L = math.sqrt(nx * nx + ny * ny + nz * nz)
        n[(x, y)] = (nx / L, ny / L, nz / L)
    return n


class Part:
    def __init__(self, name, mask, ramp, z, **o):
        self.name, self.mask, self.z = name, mask, z
        self.ramp = ramp.name if isinstance(ramp, Ramp) else ramp
        self.profile = o.get("profile", "round")       # round | flat | cyl_h | cyl_v
        self.bulge = o.get("bulge")                    # px of rounding; None = whole part
        self.line = o.get("line", "tone")              # line where it overlaps parts behind it:
        #                                                tone (own dark) | black | soft | none
        self.outline = o.get("outline", "selective")   # selective | tone | black
        self.clip = o.get("clip")                      # part name: marking painted on that part
        self.dither = o.get("dither")                  # None = auto (big parts only)
        self.shade = o.get("shade", True)              # False = flat base tone (eyes, gems)
        self.tone = o.get("tone")                      # force one tone index (flat parts)
        self.cast = o.get("cast", True)                # throws shadow on parts behind it
        self.light = o.get("light", 0)                 # +/- tone bias (e.g. -1 for a far limb)
        self.shadow = o.get("shadow", 0.36)            # share of the form in shadow tone
        self.deep = o.get("deep", 0.10)                # share in deep shadow (5-tone ramps)
        self.lightfrac = o.get("lightfrac", 0.20)      # share in light tone (incl. highlight)
        self.hi = o.get("hi", 0.04)                    # share in highlight tone
        self.cast_on = o.get("cast_on", True)          # receives shadow from nearer parts
        self.cover = o.get("cover", 0.45)              # 3D: share of a pixel a part must
        #                                                cover to show (lower for thin parts)


class Pose:
    """One 64x64 sprite (front or back) built from parts."""

    def __init__(self, design, kind):
        self.d = design
        self.kind = kind
        self.parts = []
        self.details = []      # (x, y, colour) drawn last, inside or outside the silhouette
        self._z = 0

    # ---- adding parts. Later calls draw in front unless z is given.
    def add(self, name, mask, ramp, z=None, **o):
        if z is None:
            self._z += 1
            z = self._z
        else:
            self._z = max(self._z, z)
        p = Part(name, mask, ramp, z, **o)
        self.parts.append(p)
        return p

    def ellipse(self, name, cx, cy, rx, ry, ramp, rot=0, **o):
        return self.add(name, ellipse(cx, cy, rx, ry, rot), ramp, **o)

    def poly(self, name, points, ramp, **o):
        return self.add(name, poly(points), ramp, **o)

    def tube(self, name, points, radii, ramp, **o):
        return self.add(name, tube(points, radii), ramp, **o)

    def shape(self, name, mask, ramp, **o):
        return self.add(name, mask, ramp, **o)

    def mark(self, name, on, mask, ramp, **o):
        """Marking (stripe, spot, belly patch) clipped to part `on`, lit like it."""
        o.setdefault("line", "none")
        return self.add(name, mask, ramp, clip=on, **o)

    def part(self, name):
        for p in self.parts:
            if p.name == name:
                return p
        raise KeyError(name)

    # ---- details (exact pixels, drawn after shading and outline)
    def px(self, x, y, colour):
        self.details.append((int(x), int(y), colour))

    def line(self, points, colour):
        for (x0, y0), (x1, y1) in zip(points, points[1:]):
            x0, y0, x1, y1 = int(round(x0)), int(round(y0)), int(round(x1)), int(round(y1))
            dx, dy = abs(x1 - x0), -abs(y1 - y0)
            sx, sy = (1 if x0 < x1 else -1), (1 if y0 < y1 else -1)
            err = dx + dy
            while True:
                self.px(x0, y0, colour)
                if x0 == x1 and y0 == y1:
                    break
                e2 = 2 * err
                if e2 >= dy:
                    err += dy
                    x0 += sx
                if e2 <= dx:
                    err += dx
                    y0 += sy

    def patch(self, x, y, rows, legend):
        """ASCII pixels. legend maps a character to a colour ref; '.' and ' ' are skipped."""
        for j, row in enumerate(rows):
            for i, ch in enumerate(row):
                if ch in legend:
                    self.px(x + i, y + j, legend[ch])

    EYES = {
        # K outline/pupil, W white glint/sclera, I iris (pass iris=colour ref)
        "dot": ["KK", "KK"],
        "bead": [".K.", "KWK", "KKK", ".K."],
        "bead_s": ["KW", "KK", "KK"],
        "round": [".KKK.", "KWWIK", "KWIIK", "KIIKK", ".KKK."],
        "big": [".KKKK.", "KWWIIK", "KWIIIK", "KIIKKK", "KIIKKK", ".KKKK."],
        "angry": ["KK...", "KKKK.", "KWIKK", ".KKKK"],
        "sleepy": ["KKKK", ".KK."],
        "slit": [".K.", "KIK", "KKK", "KIK", ".K."],
    }

    def eye(self, x, y, style="bead", iris=None, mirror=False, dark="black", white="white"):
        """Stock Gen 3 eyes. (x, y) = top-left. Glint sits top-left (the light side)."""
        rows = self.EYES[style]
        if mirror:
            rows = [r[::-1] for r in rows]
        self.patch(x, y, rows, {"K": dark, "W": white, "I": iris or dark})


class Design:
    """A species: shared ramps/colours, a front pose and a back pose, and a shiny recolour."""

    def __init__(self, name):
        self.name = name
        self.ramps = {}
        self.colors = {"black": BLACK, "white": (248, 248, 248)}
        self.shiny = {}
        self.meta = {}          # species data: see references/balance.md (written to species.json)
        self.refs = []          # vanilla folders to show beside the design for scale
        self.footprint = "none"
        self.elevation = 0      # px the front floats above the ground (flyers / floaters)
        self._front = Pose(self, "front")
        self._back = Pose(self, "back")

    def ramp(self, name, base=None, tones=None, n=4, outline=True, **kw):
        r = Ramp(name, tones, kw.pop("has_outline", None)) if tones else Ramp.auto(name, base, n=n, outline=outline, **kw)
        self.ramps[name] = r
        return r

    def color(self, name, c):
        self.colors[name] = snap5(rgb(c))
        return name

    def shiny_ramp(self, name, base=None, tones=None, **kw):
        """Shiny version of a ramp: same number of tones, new colours."""
        r = self.ramps[name]
        if tones:
            new = Ramp(name, tones)
        else:
            has_outline = kw.pop("outline", True)
            n = len(r) - (1 if has_outline else 0)
            new = Ramp.auto(name, base, n=n, outline=has_outline, **kw)
        assert len(new) == len(r), "shiny ramp %s needs %d tones" % (name, len(r))
        self.shiny[name] = new.tones

    def shiny_color(self, name, c):
        self.shiny["@" + name] = [snap5(rgb(c))]

    def front(self):
        return self._front

    def front3d(self, model, height, **kw):
        """Front pic rendered from a model3d.Model with the Gen 3 front camera.
        height: target px (by stage: references/sprite_style.md)."""
        from model3d import make_pose
        self._front = make_pose(self, "front", model, height=height, **kw)
        return self._front

    def back3d(self, model, **kw):
        """Back pic from the same model with the Gen 3 back camera (call after front3d)."""
        from model3d import make_pose
        self._back = make_pose(self, "back", model, **kw)
        return self._back

    def back(self):
        return self._back

    # ------------------------------------------------------------ rendering

    # measured on all 386 vanilla fronts (references/sprite_style.md, "Edge shading"):
    # lit edges (up / up-left / left) are black only 9-15% of the time; mostly a darker tone
    # of the pixel just inside (median luminance ratio 0.6). Shadow edges (right / down) are
    # black 61-72%. The diagonals between are mixed (~40% black).
    FEATHER_RATIO = 0.58

    def _feather(self, inner, facing, bias=0.0):
        """Colour key for an edge pixel next to interior key `inner`. facing = outward normal
        . direction to the light (-1 shadow side .. +1 lit side)."""
        f = facing + bias
        if inner is None or inner[0] != "ramp" or f < -0.25:
            return ("col", "black", 0)
        ramp = self.ramps[inner[1]]
        i = inner[2]
        if f < 0.25 and i <= (2 if ramp.outline else 1):     # mixed zone: dark tones go black
            return ("col", "black", 0)
        if i == 0:
            return ("col", "black", 0)
        li = lum(ramp.tones[i])
        target = li * self.FEATHER_RATIO
        j = min(range(i), key=lambda k: abs(lum(ramp.tones[k]) - target))
        if lum(ramp.tones[j]) > li * 0.85 and j > 0:
            j -= 1
        if lum(ramp.tones[j]) > li * 0.85:
            return ("col", "black", 0)
        return ("ramp", inner[1], j)

    def _resolve(self, ref, ramp=None):
        """Colour refs: 'black' / named colour, ('ramp', i), or a Ramp tone index int."""
        if isinstance(ref, tuple) and len(ref) == 2 and isinstance(ref[0], str):
            r = self.ramps[ref[0]]
            return ("ramp", ref[0], ref[1] % len(r))
        if isinstance(ref, str):
            if ref in self.colors:
                return ("col", ref, 0)
            if ":" in ref:
                a, b = ref.split(":")
                return ("ramp", a, int(b) % len(self.ramps[a]))
        raise ValueError("unknown colour %r" % (ref,))

    def render(self, pose):
        """Returns a 64x64 grid of colour keys (None = transparent)."""
        three_d = hasattr(pose, "geometry")
        if three_d:
            owner, pnormal, zbuf, shadowed = pose.geometry()
            parts = list(pose.model.parts.values())
            byname = {p.name: p for p in parts}
            for p in parts:
                m = Mask()
                for y in range(H):
                    for x in range(W):
                        if owner[y][x] is p:
                            m.b[y][x] = True
                p.mask = p._eff = m
        else:
            parts = sorted(pose.parts, key=lambda p: p.z)
            byname = {p.name: p for p in parts}
            owner = [[None] * W for _ in range(H)]
            for p in parts:
                m = p.mask & byname[p.clip].mask if p.clip else p.mask
                p._eff = m
                for x, y in m.pixels():
                    owner[y][x] = p
            # normals: markings use their host's field so they wrap round the form
            normals = {}
            for p in parts:
                if not p.clip:
                    normals[p.name] = _normals(p.mask, p.bulge, p.profile)

        def nearer(q, qx, qy, p, x, y):
            """Is part q (at qx, qy) in front of part p (at x, y)?"""
            if three_d:
                return zbuf[qy][qx] > zbuf[y][x] + 0.8
            return q.z > p.z
        self._nearer = nearer
        key = [[None] * W for _ in range(H)]
        sil = Mask()
        for y in range(H):
            for x in range(W):
                if owner[y][x]:
                    sil.b[y][x] = True
        # 1) light value t per pixel: Lambert on the surface normal, minus cast shadow from
        #    nearer parts (3D: a real shadow ray; 2D: a nearer part up-left of the pixel)
        tval = {}
        for p in parts:
            host = p
            while host.clip:
                host = byname[host.clip]
            for x, y in p._eff.pixels():
                if owner[y][x] is not p:
                    continue
                if three_d:
                    n = pnormal.get((x, y), (0, 0, 1))
                else:
                    n = normals[host.name].get((x, y), (0, 0, 1))
                t = n[0] * LIGHT[0] + n[1] * LIGHT[1] + n[2] * LIGHT[2] - LIGHT[2]
                if p.cast_on:
                    if three_d:
                        if (x, y) in shadowed:
                            t -= 0.45
                    else:
                        for k in (1, 2):
                            q = owner[y - k][x - k] if x - k >= 0 and y - k >= 0 else None
                            if q is not None and q is not p and q.z > p.z and q.cast and q.clip != p.name \
                                    and q.clip != host.name and not (p.clip and q is host):
                                t -= 0.35 if k == 1 else 0.2
                                break
                tval[(x, y)] = t
        # 2) thresholds by rank, per host form: Gen 3 gives about a third of a form to the
        #    shadow tone, a fifth to the light tone and a few pixels to the highlight
        thr = {}
        for p in parts:
            if p.clip:
                continue
            ts = sorted(tval[(x, y)] for x, y in p.mask.pixels() if (x, y) in tval and owner[y][x] is p)
            if not ts:
                ts = [0.0]
            n = len(ts)

            def at(f):
                return ts[min(n - 1, max(0, int(f * n)))]
            small = n < 45
            thr[p.name] = (at(p.deep), at(p.shadow), at(1 - p.lightfrac),
                           at(1 - (0 if small else p.hi)) if not small and p.hi > 0 else 9e9)
        for p in parts:
            host = p
            while host.clip:
                host = byname[host.clip]
            ramp = self.ramps[p.ramp]
            first = 1 if ramp.outline else 0
            body = list(range(first, len(ramp)))           # usable body tones dark->light
            dz, sz, lz, hz = thr[host.name]
            for x, y in p._eff.pixels():
                if owner[y][x] is not p:
                    continue
                if p.tone is not None:
                    key[y][x] = ("ramp", ramp.name, p.tone)
                    continue
                if not p.shade:
                    key[y][x] = ("ramp", ramp.name, body[min(len(body) - 1, 1)])
                    continue
                t = tval[(x, y)]
                nb = len(body)
                # body roles: 2 = [shadow, base]; 3 = [shadow, base, light];
                # 4 = [shadow, base, light, highlight]; 5 = [deep, shadow, base, light, highlight]
                roles = {1: ["b"], 2: ["s", "b"], 3: ["s", "b", "l"], 4: ["s", "b", "l", "h"],
                         5: ["d", "s", "b", "l", "h"]}[min(nb, 5)]
                role = "b"
                if t < sz:
                    role = "s"
                if t < dz and "d" in roles:
                    role = "d"
                if t >= lz and "l" in roles:
                    role = "l"
                if t >= hz and "h" in roles:
                    role = "h"
                i = (roles.index(role) if role in roles else roles.index("b")) + p.light
                key[y][x] = ("ramp", ramp.name, body[max(0, min(nb - 1, i))])
        # clean up 1-2 px tone islands inside each part (keeps Gen 3's clean bands)
        for _ in range(2):
            for p in parts:
                if p.tone is not None or not p.shade:
                    continue
                for x, y in p._eff.pixels():
                    if owner[y][x] is not p:
                        continue
                    k = key[y][x]
                    nb = [key[y + dy][x + dx] for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))
                          if 0 <= x + dx < W and 0 <= y + dy < H and owner[y + dy][x + dx] is p]
                    if nb and k not in nb:
                        same8 = sum(1 for dx in (-1, 0, 1) for dy in (-1, 0, 1)
                                    if (dx or dy) and 0 <= x + dx < W and 0 <= y + dy < H
                                    and key[y + dy][x + dx] == k)
                        if same8 == 0:
                            key[y][x] = max(set(nb), key=nb.count)
        # dither: a sparse checker where shadow meets base on big parts
        for p in parts:
            big = p._eff.count() > 380
            if not (p.dither if p.dither is not None else big) or not p.shade or p.tone is not None:
                continue
            ramp = self.ramps[p.ramp]
            for x, y in p._eff.pixels():
                if owner[y][x] is not p or (x + y) % 2:
                    continue
                k = key[y][x]
                for dx, dy in ((1, 0), (0, 1)):
                    nx, ny = x + dx, y + dy
                    if 0 <= nx < W and 0 <= ny < H and owner[ny][nx] is p:
                        k2 = key[ny][nx]
                        if k2 and k2[2] == k[2] - 1 and (x // 2 + y) % 2 == 0:
                            key[y][x] = k2
                            break
        # surface texture (3D poses): scales, feathers, fur, plates, stripes, spots
        if three_d and getattr(pose.model, "textures", None):
            pose.texture(self, key, owner)
        # lines where a part overlaps a part behind it
        lined = [[False] * W for _ in range(H)]
        for p in parts:
            if p.line == "none" or p.clip:
                continue
            ramp = self.ramps[p.ramp]
            for x, y in p._eff.pixels():
                if owner[y][x] is not p:
                    continue
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    nx, ny = x + dx, y + dy
                    if not (0 <= nx < W and 0 <= ny < H):
                        continue
                    q = owner[ny][nx]
                    if q is None or q is p or q.clip == p.name or p.clip == q.name or lined[ny][nx]:
                        continue
                    if (q.clip or q.name) == (p.clip or p.name):
                        continue
                    if not nearer(p, x, y, q, nx, ny):
                        continue
                    if p.line == "black":
                        key[y][x] = ("col", "black", 0)
                    elif p.line == "soft":
                        key[y][x] = ("ramp", ramp.name, 1 if ramp.outline else 0)
                    elif p.line == "tone":
                        lit = dx * LIGHT2D[0] + dy * LIGHT2D[1] > 0.1
                        key[y][x] = ("ramp", ramp.name, 0) if (lit and ramp.outline) else ("col", "black", 0)
                    else:                       # feather (default): darker tone of itself
                        fac = -(dx * LIGHT2D[0] + dy * LIGHT2D[1])
                        key[y][x] = self._feather(key[y][x], fac, bias=0.15)
                    lined[y][x] = True
                    break
        # selective outline: 1 px outside the silhouette
        out = {}
        for y in range(H):
            for x in range(W):
                if sil.b[y][x]:
                    continue
                touch = []
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    if sil.get(x + dx, y + dy):
                        touch.append((owner[y + dy][x + dx], x + dx, y + dy))
                if not touch:
                    continue
                vx = vy = 0                     # outward normal from a 5x5 window (smooth)
                for dy in range(-2, 3):
                    for dx in range(-2, 3):
                        if sil.get(x + dx, y + dy):
                            vx -= dx
                            vy -= dy
                if three_d:
                    p = max(touch, key=lambda t: zbuf[t[2]][t[1]])[0]
                else:
                    p = max(touch, key=lambda t: t[0].z)[0]
                if p.clip:                      # markings take their host's outline tone
                    p = byname[p.clip] if self.ramps[p.ramp].outline is False else p
                ramp = self.ramps[p.ramp]
                L = math.hypot(vx, vy) or 1
                facing = (vx * LIGHT2D[0] + vy * LIGHT2D[1]) / L
                mode = p.outline
                if mode == "black":
                    out[(x, y)] = ("col", "black", 0)
                elif mode == "tone":
                    out[(x, y)] = ("ramp", ramp.name, 0) if ramp.outline else ("col", "black", 0)
                elif mode == "hard":            # old rule: outline tone on the lit side
                    out[(x, y)] = ("ramp", ramp.name, 0) if (facing > 0.35 and ramp.outline) else ("col", "black", 0)
                else:                           # feather / selective (default)
                    inner = max(touch, key=lambda t: lum(self._colour(key[t[2]][t[1]])) if key[t[2]][t[1]] else -1)
                    out[(x, y)] = self._feather(key[inner[2]][inner[1]], facing)
        for (x, y), k in out.items():
            key[y][x] = k
        for x, y, c in pose.details:
            if 0 <= x < W and 0 <= y < H:
                key[y][x] = None if c is None else self._resolve(c)
        return key

    # ------------------------------------------------------------ palette and files

    def _colour(self, k, shiny=False):
        kind, name, i = k
        if kind == "col":
            if shiny and "@" + name in self.shiny:
                return self.shiny["@" + name][0]
            return self.colors[name]
        if shiny and name in self.shiny:
            return self.shiny[name][i]
        return self.ramps[name].tones[i]

    def build(self):
        fk = self.render(self._front)
        bk = self.render(self._back)
        used = []
        for grid in (fk, bk):
            for row in grid:
                for k in row:
                    if k is not None and k not in used:
                        used.append(k)
        # merge keys that land on the same RGB (normal) - they must share an index
        rgb_to_keys = {}
        for k in used:
            rgb_to_keys.setdefault(self._colour(k), []).append(k)
        if len(rgb_to_keys) > self.max_colours:
            fk, bk, rgb_to_keys = self._reduce(fk, bk, rgb_to_keys)

        def order(c):
            ks = rgb_to_keys[c]
            k = ks[0]
            names = list(self.ramps)
            if k[0] == "ramp":
                return (names.index(k[1]), k[2])
            return (len(names) + (0 if k[1] == "black" else 1), lum(c))

        cols = sorted(rgb_to_keys, key=order)
        index = {}
        for i, c in enumerate(cols, 1):
            for k in rgb_to_keys[c]:
                index[k] = i
        pal = [TRANSPARENT] + cols
        shiny = [TRANSPARENT] + [self._colour(rgb_to_keys[c][0], True) for c in cols]
        pal += [(0, 0, 0)] * (16 - len(pal))
        shiny += [(0, 0, 0)] * (16 - len(shiny))
        self.palette, self.shiny_palette, self.index = pal, shiny, index
        self.front_idx = [[index[k] if k else 0 for k in row] for row in fk]
        self.back_idx = [[index[k] if k else 0 for k in row] for row in bk]
        return self

    max_colours = 15          # GBA: 16 per palette, index 0 transparent

    def _reduce(self, fk, bk, rgb_to_keys):
        """Impose the palette limit: merge the closest pair of colours (Lab distance weighted by
        how many pixels the rarer one covers) until it fits. Black and white are never merged
        away; tones of the same ramp merge before different materials. Reports what merged."""
        from collections import Counter
        from build_assets import _lab
        cnt = Counter()
        for g in (fk, bk):
            for row in g:
                for k in row:
                    if k:
                        cnt[self._colour(k)] += 1
        groups = {c: list(ks) for c, ks in rgb_to_keys.items()}
        fixed = {self.colors["black"], self.colors["white"]}
        merged = []
        while len(groups) > self.max_colours:
            best = None
            cols = list(groups)
            for a in range(len(cols)):
                for b in range(a + 1, len(cols)):
                    ca, cb = cols[a], cols[b]
                    if ca in fixed and cb in fixed:
                        continue
                    la, lb = _lab(ca), _lab(cb)
                    d = math.sqrt(sum((u - v) ** 2 for u, v in zip(la, lb)))
                    same = groups[ca][0][1] == groups[cb][0][1]
                    cost = d * (0.7 if same else 1.0) * (min(cnt[ca], cnt[cb]) + 20) ** 0.5
                    if best is None or cost < best[0]:
                        best = (cost, ca, cb)
            _, ca, cb = best
            keep, drop = (ca, cb) if (ca in fixed or (cb not in fixed and cnt[ca] >= cnt[cb])) else (cb, ca)
            groups[keep] += groups.pop(drop)
            cnt[keep] += cnt.pop(drop)
            merged.append("%s->%s" % ("#%02x%02x%02x" % drop, "#%02x%02x%02x" % keep))
        remap = {}
        for c, ks in groups.items():
            for k in ks:
                remap[k] = ks[0]
        fk = [[remap[k] if k else None for k in row] for row in fk]
        bk = [[remap[k] if k else None for k in row] for row in bk]
        print("%s: palette reduced to %d colours (merged %s). Fewer ramp tones or materials "
              "would avoid the merge." % (self.name, len(groups), ", ".join(merged)))
        return fk, bk, {c: [ks[0]] for c, ks in groups.items()}

    def _usage(self, fk, bk):
        from collections import Counter
        c = Counter(k for g in (fk, bk) for r in g for k in r if k)
        return ", ".join("%s%s:%d" % (k[1], "" if k[0] == "col" else "[%d]" % k[2], n) for k, n in c.most_common())

    @staticmethod
    def _img(idx, pal, w=W, h=H):
        im = Image.new("P", (w, h))
        flat = []
        for c in pal:
            flat += list(c)
        im.putpalette(flat + [0] * (768 - len(flat)))
        im.putdata([v for row in idx for v in row])
        return im

    def save(self, outdir, icon=True):
        from build_assets import write_jasc, make_icon, make_footprint, preview
        self.build()
        os.makedirs(outdir, exist_ok=True)
        self._img(self.front_idx, self.palette).save(os.path.join(outdir, "front.png"))
        self._img(self.back_idx, self.palette).save(os.path.join(outdir, "back.png"))
        write_jasc(os.path.join(outdir, "normal.pal"), self.palette)
        write_jasc(os.path.join(outdir, "shiny.pal"), self.shiny_palette)
        if icon:
            make_icon(self, os.path.join(outdir, "icon.png"))
            make_footprint(self, os.path.join(outdir, "footprint.png"))
        self._write_meta(os.path.join(outdir, "species.json"))
        preview(self, os.path.join(outdir, "preview.png"))
        return outdir

    def _write_meta(self, path):
        import json

        def box(idx):
            pts = [(x, y) for y, r in enumerate(idx) for x, v in enumerate(r) if v]
            xs, ys = [p[0] for p in pts], [p[1] for p in pts]
            w = max(xs) - min(xs) + 1
            h = max(ys) - min(ys) + 1
            up8 = lambda v: min(64, (v + 7) // 8 * 8)
            return [up8(w), up8(h)], 63 - max(ys)
        warn = []
        for pz in (self._front, self._back):
            warn += getattr(pz, "warnings_static", []) + getattr(pz, "warnings", [])
        fs, fy = box(self.front_idx)
        bs, by = box(self.back_idx)
        m = dict(self.meta)
        m.setdefault("name", self.name)
        if warn:
            m["warnings"] = sorted(set(warn))
        else:
            m.pop("warnings", None)
        m.update({"frontPicSize": fs, "frontPicYOffset": fy, "backPicSize": bs, "backPicYOffset": by,
                  "enemyMonElevation": self.elevation, "iconPalIndex": getattr(self, "icon_pal_index", 0),
                  "footprint": self.footprint, "refs": self.refs})
        with open(path, "w") as f:
            json.dump(m, f, indent=1)
