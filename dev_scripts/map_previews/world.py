"""Shared pieces for the later previews: 3D polygons, trees, water with reflections, caves and props."""
import math

from kit import H, W, _h, noise
import rock3d as R3


def fbm(x, z, s=0):
    return noise(x, z, s) * .62 + noise(x * 2.3, z * 2.3, s + 1) * .38


# ---- solid pieces
def poly3(c, pts, paint, bias=0.0):
    """A flat convex polygon in space. paint(s, t, px): s along the first edge, t across it, in world units."""
    o, u = pts[0], [pts[1][i] - pts[0][i] for i in range(3)]
    v = [pts[-1][i] - o[i] for i in range(3)]
    n = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]
    lu = math.sqrt(sum(k * k for k in u)); u = [k / lu for k in u]
    ln = math.sqrt(sum(k * k for k in n)) or 1; n = [k / ln for k in n]
    w = [n[1] * u[2] - n[2] * u[1], n[2] * u[0] - n[0] * u[2], n[0] * u[1] - n[1] * u[0]]
    flat = [(sum((p[i] - o[i]) * u[i] for i in range(3)), sum((p[i] - o[i]) * w[i] for i in range(3))) for p in pts]
    scr = [c.to(p) for p in pts]
    num = sum(n[i] * (o[i] - c.pos[i]) for i in range(3))
    for y in range(max(0, int(min(p[1] for p in scr)) - 1), min(H, int(max(p[1] for p in scr)) + 2)):
        for x in range(max(0, int(min(p[0] for p in scr)) - 1), min(W, int(max(p[0] for p in scr)) + 2)):
            d = c.ray(x, y)
            k = sum(n[i] * d[i] for i in range(3))
            if abs(k) < 1e-9:
                continue
            t = num / k
            if t < .1 or t + bias >= c.z[y][x]:
                continue
            q = [c.pos[i] + d[i] * t - o[i] for i in range(3)]
            s, r = sum(q[i] * u[i] for i in range(3)), sum(q[i] * w[i] for i in range(3))
            side = [(b[0] - a[0]) * (r - a[1]) - (b[1] - a[1]) * (s - a[0]) for a, b in zip(flat, flat[1:] + flat[:1])]
            if all(e >= -1e-6 for e in side) or all(e <= 1e-6 for e in side):
                col = paint(s, r, t / c.f) if callable(paint) else paint
                if col:
                    c.a.set(x, y, col)
                    c.z[y][x] = t + bias


def drum(c, cx, cz, rings, paint, n=8, turn=.39):
    """A many-sided tower: rings = [(y, radius)]. paint(k, ring, s, t, px), k = which way the side faces (-1 left .. 1 right)."""
    for j, ((y0, r0), (y1, r1)) in enumerate(zip(rings, rings[1:])):
        for i in range(n):
            a0, a1 = turn + 2 * math.pi * i / n, turn + 2 * math.pi * (i + 1) / n
            am = (a0 + a1) / 2
            if abs(y1 - y0) > .01 and math.cos(am) * (c.pos[0] - cx) + math.sin(am) * (c.pos[2] - cz) < -.2:
                continue                                          # faces away
            p = [(cx + r * math.cos(q), y, cz + r * math.sin(q)) for q, y, r in ((a0, y0, r0), (a1, y0, r0), (a1, y1, r1), (a0, y1, r1))]
            poly3(c, p, lambda s, t, px, j=j, k=math.cos(am): paint(k, j, s, t, px))


def gable(c, x0, z0, x1, z1, y0, h, rh, front, end, roof, eave=.3):
    """A building with its ridge along x. Paints get (s, t, px)."""
    zm = (z0 + z1) / 2
    c.quad((x0, y0, z0), (x1 - x0, 0, 0), (0, h, 0), front)
    for x in (x0, x1):
        poly3(c, [(x, y0, z0), (x, y0, z1), (x, y0 + h, z1), (x, y0 + h + rh, zm), (x, y0 + h, z0)], end)
    e = eave
    poly3(c, [(x0 - e, y0 + h - e * rh / (zm - z0), z0 - e), (x1 + e, y0 + h - e * rh / (zm - z0), z0 - e), (x1 + e, y0 + h + rh, zm), (x0 - e, y0 + h + rh, zm)], roof, -.02)
    poly3(c, [(x0 - e, y0 + h - e * rh / (zm - z0), z1 + e), (x1 + e, y0 + h - e * rh / (zm - z0), z1 + e), (x1 + e, y0 + h + rh, zm), (x0 - e, y0 + h + rh, zm)], roof)


def crate(c, x, z, s, y=0.0, body="c1", lit="c2", dark="c0", turn=0.0):
    """A slatted wooden box."""
    def side(base, edge):
        def p(u, t, px):
            e = s * .12
            if u < e or u > s - e or t < e or t > s - e:
                return edge
            return dark if abs((t / s * 4) % 1) < max(.12, px * 4 / s) else base
        return p
    ct, st = math.cos(turn), math.sin(turn)
    P = lambda u, v, w: (x + u * ct - w * st, y + v, z + u * st + w * ct)
    for o, u in ((P(0, 0, 0), (s * ct, 0, s * st)), (P(0, 0, 0), (-s * st, 0, s * ct)), (P(s, 0, 0), (-s * st, 0, s * ct))):
        left = u[0] * 1 < 0 or o == P(0, 0, 0)
        c.quad(o, u, (0, s, 0), side(body, lit) if o == P(0, 0, 0) and u[0] > 0 else side(dark, body))
    c.quad(P(0, s, 0), (s * ct, 0, s * st), (-s * st, 0, s * ct), lambda u, t, px: lit if min(u, t, s - u, s - t) > s * .12 else body)


def slab(c, x, z, w, d, h, y=0.0, ramp=("dark", "mid", "light"), lean=0.0, marks=None, chip=.25, seed=1):
    """A standing stone with a broken top."""
    top = lambda s: h - chip * h * noise(s * 3 / w, 1, seed)

    def face(s, t, px):
        if t > top(s):
            return None
        if marks and marks(s / w, t / h):
            return ramp[0]
        if t > top(s) - .05 * h or s < w * .12:
            return ramp[2]
        return ramp[1] if noise(s * 4 / w, t * 3 / w, seed + 2) < .72 else ramp[0]
    c.quad((x, y, z), (w, 0, 0), (lean * h, h, 0), face)
    c.quad((x + w, y, z), (0, 0, d), (lean * h, h, 0), lambda s, t, px: ramp[0] if t <= top(w) else None)
    c.quad((x, y, z + d), (0, 0, -d), (lean * h, h, 0), lambda s, t, px: ramp[2] if t <= top(0) else None)


# ---- plants
def puff(c, p, r, ramp, seed=1, flat=1.2):
    """A ball of leaves at a world point, hidden by nearer things. ramp = dark, mid, light."""
    sx, sy, z = c.to(p)
    r = r * c.f / z
    if z < 1 or sx < -r * 2 or sx > W + r * 2:
        return
    if r < 1.2:
        c.put(sx, sy, z, ramp[1])
        return
    for x in range(int(sx - r * 1.5), int(sx + r * 1.5) + 1):
        for y in range(int(sy - r - 2), int(sy + r + 3)):
            an = math.atan2(y - sy, x - sx)
            saw = min(2.4, r * .3)
            d = math.hypot((x - sx) / flat, y - sy) + (((an * r / 2.6) % 1) - .5) * saw + (_h(x // 2, y // 2, seed) - .5) * min(1.6, r * .2)
            if d <= r:
                u = ((x - sx) * .45 + (y - sy)) / r + (_h((x + (y // 2) % 2) // 2, y // 2, seed + 3) - .5) * .7
                c.put(x, y, z - .02 * (1 - d / r), ramp[2] if u < -.3 else ramp[1] if u < .38 else ramp[0])


def tree(c, x, z, h, ramp, trunk, seed=1, y=0.0, shape="round"):
    """trunk = (dark, mid, light). shape round: heaped balls; tall: the game's tiered trees; thorn: flat-topped on bare limbs."""
    R = lambda k: _h(k, 7, seed)
    if shape == "thorn":
        tops = []
        for k in range(4):
            q = (x + (k - 1.5) * h * .30 + (R(k) - .5) * h * .1, y + h * (.74 + .16 * R(k + 9)), z + (R(k + 4) - .5) * h * .2)
            m = (x + (k - 1.5) * h * .07, y + h * (.30 + .08 * R(k + 2)), z)
            c.tube(m, q, h * .032, h * .016, trunk)
            tops.append(q)
        c.tube((x - h * .03, y, z), (x, y + h * .40, z), h * .055, h * .042, trunk)
        for k, q in enumerate(tops):
            puff(c, (q[0], q[1] + h * .04, q[2] - .1), h * .135, ramp, seed + k, 1.9)
        return
    c.tube((x, y, z), (x, y + h * .4, z), h * .05, h * .04, trunk)
    if shape == "tall":
        for k in range(4):
            t = k / 3
            puff(c, (x, y + h * (.32 + .52 * t), z - .05 * k), h * (.30 - .17 * t), ramp, seed + k, 1.15)
        return
    for k, (dx, dy, r) in enumerate(((.0, .62, .26), (-.20, .52, .20), (.20, .54, .19), (-.10, .76, .19), (.10, .74, .17), (0, .46, .18))):
        puff(c, (x + dx * h, y + dy * h, z - .04 * k), h * r * (.9 + .25 * R(k)), ramp, seed + k)


# ---- ground and water
def water(a, c, y0, tones, ref=None, glint=.74, size=7.0, seed=4, wob=1.2):
    """Fill every empty pixel from y0 down with still water: streaks that widen towards us, and a mirror of what stands above."""
    n = len(tones) - 1
    for x in range(W):
        line = None
        for y in range(y0, H):
            if c.z[y][x] < 1e8:
                line = None
                continue
            if line is None:
                line = y
            z = c.f / (y + 1 - y0)                                # streaks lie flat on the water and widen towards us
            v = noise((x - c.vx) * z / c.f * 3.6 / size * 5 + 40, 13 * math.log(z) + 60, seed) * .72 + noise((x - c.vx) * z / c.f * 9 + 7, 30 * math.log(z), seed + 1) * .28
            col = tones[n] if v > glint else tones[min(n - 1, 1)] if v > .46 else tones[0]
            if ref and line > y0 + 1:
                s = a.get(int(x + (noise(x / 5, y / 1.3, 8) - .5) * 2 * wob), int(line - (y - line) * 1.15 - 1))
                if s in ref and v < glint and (line - (y - line) * 1.15) > 0:
                    col = ref[s]
            a.set(x, y, col)


def cavern(c, void, ramp, size=(3.4, 2.6, 3.4), seed=1, light=(-.5, .7, -.5), bulge=.35, floor=None, glow=None, **kw):
    """The inside of a cave: rock everywhere that void(x, y, z) is above zero."""
    return R3.render(c, lambda x, y, z: -void(x, y, z), ramp, size, seed, light, bulge, top=floor, dark=glow, shadows=False, near=.6, **kw)


def crystals(c, x, z, h, ramp, n=6, seed=1, y=0.0, spread=.55):
    """A cluster of pointed crystals, each a six-sided rod cut to a tip: lit face, body, shaded face."""
    for k in sorted(range(n), key=lambda k: -abs(k - n / 2 + .5)):
        u = (k - (n - 1) / 2) / max(1, (n - 1) / 2)
        hh = h * (1 - .55 * abs(u)) * (.75 + .4 * _h(k, 3, seed))
        w = h * .13 * (.8 + .5 * _h(k, 4, seed))
        bx, lean = x + u * h * spread * .55, u * .55 + (_h(k, 5, seed) - .5) * .2
        zz = z - .05 * (n / 2 - abs(k - n / 2)) + .0
        tip = (bx + lean * hh, y + hh, zz)
        sh = (bx + lean * hh * .74, y + hh * .76, zz)
        for q0, q1, col in ((-1, -.25, ramp[2]), (-.25, .45, ramp[1]), (.45, 1, ramp[0])):
            poly3(c, [(bx + q0 * w, y - .1, zz), (bx + q1 * w, y - .1, zz), (sh[0] + q1 * w, sh[1], zz), (sh[0] + q0 * w, sh[1], zz)], col, -.01 * k)
            poly3(c, [(sh[0] + q0 * w, sh[1], zz), (sh[0] + q1 * w, sh[1], zz), tip], ramp[3] if q0 == -1 and len(ramp) > 3 else col, -.01 * k)


def haze(a, y0, y1, cols, seed=1, n=.5, sx=34, sy=5):
    """Wisps of blown dust or mist: soft-edged streaks. cols = (body, rim)."""
    for y in range(y0, y1):
        for x in range(W):
            v = noise(x / sx + y * .02, y / sy, seed) * .7 + noise(x / (sx / 3), y / (sy / 1.6), seed + 1) * .3
            if v > n + .06 or (v > n and (x + y) % 2):
                a.set(x, y, cols[0])


def sun(a, x, y, r, disc, halo=None, ring=None):
    if ring:
        a.fill({p for p in a.ell(x, y, r * 2.1, r * 2.1) if sum(p) % 2}, ring)
    if halo:
        a.fill(a.ell(x, y, r * 1.45, r * 1.45), halo)
    a.fill(a.ell(x, y, r, r), disc)


# ---- the last pass: soft edges and Gen 3 colour strength
def soften(a, families=("g", "s", "f", "k", "m"), skip=()):
    """Where two broad tones of one material meet, run a thin checker along the darker side."""
    nxt = {}
    for k in a.pal:
        if len(k) == 2 and k[0] in families and k[1].isdigit() and k not in skip:
            up = k[0] + str(int(k[1]) + 1)
            if up in a.pal:
                nxt[k] = up
    old = [row[:] for row in a.b]
    at = lambda x, y: old[y][x] if 0 <= x < W and 0 <= y < H else None
    for y in range(H):
        for x in range(W):
            lo = old[y][x]
            if lo not in nxt or (x + y) % 2:
                continue
            hi = nxt[lo]
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                run = lambda sgn, k, n, o=0: all(at(x + sgn * dx * q, y + sgn * dy * q) == k for q in range(1 + o, n + 1 + o))
                if run(1, hi, 2) and run(-1, lo, 2):
                    a.set(x, y, hi)
                    break
                if at(x + dx, y + dy) == lo and run(1, hi, 3, 1) and run(-1, lo, 4):      # a second, half-filled step on broad areas
                    a.set(x, y, hi)
                    break
                if x % 2 == 0 and at(x + dx, y + dy) == lo and at(x + 2 * dx, y + 2 * dy) == lo and run(1, hi, 4, 2) and run(-1, lo, 5):
                    a.set(x, y, hi)
                    break


def grade(a, target):
    """Scale the palette's saturation so that the whole picture averages target, as the originals do (0.11 to 0.45)."""
    import colorsys
    hsv = {k: colorsys.rgb_to_hsv(*[v / 255 for v in c]) for k, c in a.pal.items()}
    n = {k: 0 for k in a.pal}
    for row in a.b:
        for k in row:
            n[k] += 1
    mean = sum(hsv[k][1] * n[k] for k in n) / (W * H)
    f = min(1, target / max(mean, .01))
    for k, (h, s_, v) in hsv.items():
        q = s_ * f
        v2 = v * (1 - .5 * .45 * (s_ - q))                        # keep the brightness from creeping up as the colour goes
        a.pal[k] = tuple((c << 3 | c >> 2) for c in (min(31, round(t * 31)) for t in colorsys.hsv_to_rgb(h, q, v2)))


def finish(a, target=.22):
    soften(a)
    grade(a, target)
    return a


def sprite(path, pal, size=64, frame=0):
    """A game sprite as rows of (r, g, b) or None."""
    from PIL import Image
    im = Image.open(path)
    cols = None
    if pal:
        rows = open(pal).read().split("\n")[3:]
        cols = [tuple(int(v) for v in r.split()) for r in rows if r.strip()]
    px = im.load()
    out = []
    for y in range(size):
        row = []
        for x in range(size):
            i = px[x, y + frame * size]
            row.append(None if i % 16 == 0 else cols[i % 16] if cols else im.convert("RGB").getpixel((x, y)))
        out.append(row)
    return out
