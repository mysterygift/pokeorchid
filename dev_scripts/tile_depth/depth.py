"""Shared 3/4-view toolkit: turns flat front-elevation props into solids seen from above and in front.

First used for the hawker centre (hawker_tileset/art_depth.py), then the Mart and Pokemon Centre
(centre_mart/depth_pass.py). Nothing here knows about any one tileset: colours are always passed in.
The method, step by step, is in .claude/skills/gen3-building-tiles/SKILL.md, "Depth pass".

    sys.path.insert(0, ".../dev_scripts/tile_depth")
    import depth
    depth.extrude(art, x, y, depth.oval(12, 8), 3, [lit, main], [main, dark], edge, ink, lip=lit)

`art` is anything with put(x, y, colour), px[y][x], w and h (hawker_tileset/kit.Art, centre_mart/mock.Art).
A mask is a set of (x, y): the object's footprint as the camera sees it, i.e. its top face.
"""
from PIL import Image, ImageDraw, ImageFont

DITHER = False                 # flat by default; use `with dithered():` around big plain tops only


class dithered:
    """with depth.dithered(): ... -> the ramps inside are checkered"""

    def __enter__(self):
        global DITHER
        self.was, DITHER = DITHER, True

    def __exit__(self, *_):
        global DITHER
        DITHER = self.was


# ------------------------------------------------------------------ footprints
def oval(w, h):
    return {(x, y) for y in range(h) for x in range(w)
            if ((2 * x + 1 - w) / w) ** 2 + ((2 * y + 1 - h) / h) ** 2 <= 1.0}


def slab(w, h, r=1):
    """rectangle with r px cut off each corner"""
    return {(x, y) for y in range(h) for x in range(w) if min(x, w - 1 - x) + min(y, h - 1 - y) >= r}


def ring(mask):
    """the mask's outermost pixels"""
    return {(x, y) for x, y in mask if any((x + i, y + j) not in mask for i, j in ((-1, 0), (1, 0), (0, -1), (0, 1)))}


# ------------------------------------------------------------------ shading
CUTS = {1: (), 2: (.62,), 3: (.3, .68), 4: (.2, .55, .8)}      # where a ramp of n colours changes


def ramp(v, x, y, cols, cuts, soft=0.09):
    """v (0 lit .. 1 dark) -> one of cols; with DITHER the steps between them are a checker, soft wide each way"""
    soft = soft if DITHER else 0
    if (x + y) % 2:
        v += soft
    else:
        v -= soft
    for c, cut in zip(cols, cuts):
        if v < cut:
            return c
    return cols[-1]


def extrude(a, ox, oy, mask, h, top, side, lit, dark, lip=None):
    """Pull a footprint h px upwards. Covers y = oy .. oy + footprint depth + h - 1.
    top: colours lit to dark (or f(x, y)); side: the same, left to right; lit / dark: outline, top-left / the rest;
    lip: the front edge of the top face, where it turns over"""
    w, d = max(x for x, _ in mask) + 1, max(y for _, y in mask) + 1
    soft = 0.09 if w >= 10 else 0                                                # small things stay flat
    body = {(x, y + k) for x, y in mask for k in range(h + 1)}
    for x, y in sorted(body):
        out = [n for n in ((-1, 0), (0, -1), (1, 0), (0, 1)) if (x + n[0], y + n[1]) not in body]
        if out:
            c = dark if (1, 0) in out or (0, 1) in out else lit
        elif (x, y) in mask:
            if lip and (x, y + 1) not in mask:
                c = lip
            elif callable(top):
                c = top(x, y)
            else:
                c = ramp(0.5 * (x + .5) / w + 0.5 * (y + .5) / d, x, y, top, CUTS[len(top)], soft)
        else:
            c = ramp((x + .5) / w, x, y, side, CUTS[len(side)], soft)
        a.put(ox + x, oy + y, c)
    return a


def darken(a, ox, oy, mask, darker):
    """one step darker under mask, on the ground's own art. darker: {colour: the same ground in shade}"""
    for x, y in mask:
        if 0 <= ox + x < a.w and 0 <= oy + y < a.h:
            a.px[oy + y][ox + x] = darker.get(a.px[oy + y][ox + x], a.px[oy + y][ox + x])
    return a


def ground_shadow(x0, y0, x1, y1, reach=3):
    """cells shaded by a solid whose base covers x0..x1, y0..y1: a strip to the right and below, corners clipped.
    Call darken() once with the union: darkening twice goes two steps."""
    cells = {(x, y) for x in range(x0 + 1, x1 + reach + 1) for y in range(y0 + reach, y1 + reach + 1)}
    return cells - {(x0 + 1, y1 + reach), (x1 + reach, y0 + reach), (x1 + reach, y1 + reach)}


def edge_shade(a, darker, sides=((1, 0), (0, 1))):
    """selective outline for small pixel art: every pixel with nothing to its right or below drops one step in its own ramp,
    so no new outline colour is needed. darker: {colour: next one down}. First used for the Pinestamp stalls' goods"""
    hit = [(x, y) for y in range(a.h) for x in range(a.w) if a.px[y][x] is not None and a.px[y][x] in darker and
           any(not (0 <= x + i < a.w and 0 <= y + j < a.h) or a.px[y + j][x + i] is None for i, j in sides)]
    for x, y in hit:
        a.px[y][x] = darker[a.px[y][x]]
    return a


def sel_out(a, dark, lit, thin=3):
    """coloured outline round a whole piece: its outermost pixels take the deep tone of their own ramp on the left, right and
    bottom, and a softer step along the lit top. dark / lit: {colour: outline colour}. Parts `thin` px or less are left alone,
    or they would be all outline. Never black: pass maroon for red, forest for green, navy for steel and glass"""
    full = {(x, y) for y in range(a.h) for x in range(a.w) if a.px[y][x] is not None}

    def run(x, y, i, j):
        n = 0
        while (x + i * n, y + j * n) in full and n <= thin:
            n += 1
        return n
    todo = {}
    for x, y in full:
        up, down, left, right = [(x + i, y + j) not in full for i, j in ((0, -1), (0, 1), (-1, 0), (1, 0))]
        side = (left and run(x, y, 1, 0) > thin) or (right and run(x, y, -1, 0) > thin)
        if side or (down and run(x, y, 0, -1) > thin):
            todo[x, y] = dark
        elif up and run(x, y, 0, 1) > thin:
            todo[x, y] = lit
    for (x, y), m in todo.items():
        a.px[y][x] = m.get(a.px[y][x], a.px[y][x])
    return a


def cast(a, over, darker, dx=2, dy=1):
    """what `over` (about to be drawn on a) throws onto a: its outline moved right and down, one step darker, nowhere under it"""
    cells = {(x + dx, y + dy) for y in range(over.h) for x in range(over.w) if over.px[y][x] is not None}
    return darken(a, 0, 0, {(x, y) for x, y in cells if 0 <= x < over.w and 0 <= y < over.h and over.px[y][x] is None}, darker)


# ------------------------------------------------------------------ whole buildings: solids placed in plan, then seen from above
def chamfer(x0, x1, y0, y1, c=0):
    """a plan with its four corners cut at 45 degrees: that is what makes the side faces visible"""
    return {(x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1) if min(x - x0, x1 - x) + min(y - y0, y1 - y) >= c}


class Stage:
    """Draws solids given in plan (x across, y towards the camera, z up) the way the game's camera sees them:
    screen row = ground + y - z. Nearer things hide farther ones whatever order they are drawn in, so a building is
    just its footprints at their heights: plinth, hall, columns, roof, ridge."""

    def __init__(self, a, ground):
        self.a, self.g, self.near = a, ground, {}

    def dot(self, x, y, z, c):
        k = (x, self.g + y - z)
        if c and y >= self.near.get(k, -10 ** 6):
            self.near[k] = y
            self.a.put(k[0], k[1], c)

    def block(self, mask, z0, z1, top, side):
        """the plan pulled up from z0 to z1. top(x, y); side(x, z, face) with face l, f or r (left bevel, front, right bevel)"""
        for x, y in mask:
            self.dot(x, y, z1, top(x, y) if callable(top) else top)
        front = {}
        for x, y in mask:
            front[x] = max(y, front.get(x, y))
        for x, y in front.items():
            l, r = front.get(x - 1, y - 1), front.get(x + 1, y - 1)
            face = "l" if l < y and r >= y else "r" if r < y and l >= y else "f"
            face = "l" if r > y else "r" if l > y else face
            for z in range(z0, z1):
                self.dot(x, y, z, side(x, z, face) if callable(side) else side)

    def surface(self, mask, height, colour, edge=()):
        """a sloping or domed top: height(x, y) over the plan, colour(x, y, z). edge: colours down from its front rim, or
        edge(x, n) for n = 1, 2 ..."""
        cols = {}
        for x, y in mask:
            cols.setdefault(x, []).append(y)
        for x, ys in cols.items():
            last = None
            for y in sorted(ys):
                z = int(round(height(x, y)))
                for k in range(z, max(z, last if last is not None else z) + 1):
                    self.dot(x, y, k, colour(x, y, z))
                last = z
            for n in range(1, 9):
                c = edge(x, n) if callable(edge) else edge[n - 1] if n <= len(edge) else None
                if not c:
                    break
                self.dot(x, y, z - n, c)

    def flat(self, x, y, z, rows, key):
        """a small drawing facing the camera (a lantern, a sign): its top left pixel at height z in the plane y"""
        for j, r in enumerate(rows.split()):
            for i, ch in enumerate(r):
                if ch != ".":
                    self.dot(x + i, y, z - j, key[ch])


# ------------------------------------------------------------------ round things (first used for the Tosa Reserve lanterns)
def turned(st, cx, cy, prof, z0, cols, paint=None, squash=.62, flatten=1.0):
    """a solid of revolution, one slice per pixel of height: prof = radius at each height. Every slice is a whole oval, so the
    tops and shoulders are seen from above. Light from the top left. paint(x, y, z, colour index) may return a colour"""
    n = len(prof)
    for k, r in enumerate(prof):
        up = prof[k + 1] if k + 1 < n else 0
        nz = max(0, min(1, (r - up) / 1.6))
        for x in range(int(cx - r - 1), int(cx + r + 2)):
            for y in range(int(cy - r - 1), int(cy + r + 2)):
                X, Y = (x + .5 - cx) / r, (y + .5 - cy) / (r * squash)
                if X * X + Y * Y > 1:
                    continue
                v = .5 + .48 * X + .10 * Y - .42 * nz + (.16 if k < 2 else 0)
                if k + 1 == n:
                    v = .18 + .3 * X + .12 * Y
                i = max(0, min(len(cols) - 1, int(v * flatten * len(cols))))
                st.dot(x, y, z0 + k, (paint and paint(x, y, z0 + k, i)) or cols[i])


def tube(st, x0, y0, z0, ang, length, r, cols, end=None):
    """a pipe lying level, from plan point (x0, y0) at height z0 (its middle), pointing ang degrees from east towards the
    camera (90 = straight at you). One round section per half pixel, so its top is lit and the near ones hide the far ones.
    cols lit .. dark; end: colour of the open end, seen only when it turns towards the camera"""
    import math
    dx, dy = math.cos(math.radians(ang)), math.sin(math.radians(ang)) * .62
    steps = int(length * 2) + 1
    for k in range(steps):
        cx, cy = x0 + dx * k / 2, y0 + dy * k / 2
        for x in range(int(cx - r - 1), int(cx + r + 2)):
            for z in range(int(z0 - r - 1), int(z0 + r + 2)):
                X, Z = (x + .5 - cx) / r, (z + .5 - z0) / r
                if X * X + Z * Z > 1:
                    continue
                v = .45 - .4 * Z + .25 * X
                c = cols[max(0, min(len(cols) - 1, int(v * len(cols))))]
                if end and k == steps - 1 and dy > .3 and X * X + Z * Z < .45:
                    c = end
                st.dot(x, int(round(cy)), z, c)


# ------------------------------------------------------------------ before / after sheets
def sheet(title, sub, cells, scale, names=("BEFORE", "AFTER")):
    """cells: [(caption, [1x image per name])] -> one labelled comparison image"""
    bg, fg, dim, gap, head, cap = (32, 32, 44), (232, 232, 232), (160, 160, 176), 14, 64, 22

    def font(n):
        return ImageFont.load_default(size=n)
    cw = [max(r[1][i].width for r in cells) * scale for i in range(len(names))]
    h = head + 26 + sum(max(i.height for i in r[1]) * scale + cap + gap for r in cells)
    im = Image.new("RGB", (sum(cw) + (len(names) + 1) * gap, h), bg)
    d = ImageDraw.Draw(im)
    d.text((gap, 8), title, fill=fg, font=font(24)), d.text((gap, 38), sub, fill=dim, font=font(14))
    y = head
    for i in range(len(names)):
        d.text((gap + sum(cw[:i]) + gap * i, y), names[i], fill=(248, 216, 120), font=font(16))
    y += 26
    for caption, ims in cells:
        if caption:
            d.text((gap, y), caption, fill=fg, font=font(14))
        y += cap
        for i, one in enumerate(ims):
            im.paste(one.convert("RGB").resize((one.width * scale, one.height * scale), Image.NEAREST),
                     (gap + sum(cw[:i]) + gap * i, y))
        y += max(i.height for i in ims) * scale + gap
    return im
