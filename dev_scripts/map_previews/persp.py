"""Second-pass tools: a tiny perspective ray-caster for man-made things, and a better rock brush.

World units are arbitrary: x right, y up, z into the picture. The camera may turn (yaw) but never tilts, so
walls and pillars stay upright. Every paint function returns a palette colour name, or None for a hole.
"""
import math

from kit import H, W, _h, noise


class Cam:
    def __init__(self, art, pos=(0, 1.6, 0), yaw=0.0, f=150.0, vx=120, vy=56):
        self.a, self.pos, self.yaw, self.f, self.vx, self.vy = art, pos, yaw, f, vx, vy
        self.z = [[1e9] * W for _ in range(H)]

    def ray(self, x, y):
        X, Y = (x + .5 - self.vx) / self.f, -(y + .5 - self.vy) / self.f
        c, s = math.cos(self.yaw), math.sin(self.yaw)
        return X * c + s, Y, -X * s + c

    def view(self, p):
        dx, dy, dz = (p[i] - self.pos[i] for i in range(3))
        c, s = math.cos(self.yaw), math.sin(self.yaw)
        return dx * c - dz * s, dy, dx * s + dz * c

    def to(self, p):
        """World point -> (screen x, screen y, depth)."""
        X, Y, Z = self.view(p)
        Z = max(Z, .05)
        return self.vx + X / Z * self.f, self.vy - Y / Z * self.f, Z

    def put(self, x, y, z, c):
        x, y = int(x), int(y)
        if c and 0 <= x < W and 0 <= y < H and z < self.z[y][x]:
            self.a.set(x, y, c)
            self.z[y][x] = z

    def quad(self, o, u, v, paint, bias=0.0):
        """Parallelogram at o with edges u and v. paint(s, t, px) gets lengths along each edge and the
        world size of one pixel there."""
        lu, lv = math.sqrt(sum(k * k for k in u)), math.sqrt(sum(k * k for k in v))
        pts = [self.view(tuple(o[i] + a * u[i] + b * v[i] for i in range(3))) for a, b in ((0, 0), (1, 0), (1, 1), (0, 1))]
        if max(p[2] for p in pts) < .1:
            return
        if min(p[2] for p in pts) < .1:
            x0, x1, y0, y1 = 0, W, 0, H
        else:
            xs = [self.vx + p[0] / p[2] * self.f for p in pts]
            ys = [self.vy - p[1] / p[2] * self.f for p in pts]
            x0, x1 = max(0, int(min(xs)) - 1), min(W, int(max(xs)) + 2)
            y0, y1 = max(0, int(min(ys)) - 1), min(H, int(max(ys)) + 2)
        n = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
        w = [o[i] - self.pos[i] for i in range(3)]
        num = sum(n[i] * w[i] for i in range(3))
        uu, vv, uv = lu * lu, lv * lv, sum(u[i] * v[i] for i in range(3))
        den = uu * vv - uv * uv
        for y in range(y0, y1):
            for x in range(x0, x1):
                d = self.ray(x, y)
                k = sum(n[i] * d[i] for i in range(3))
                if abs(k) < 1e-9:
                    continue
                t = num / k
                if t <= .05 or t + bias >= self.z[y][x]:
                    continue
                q = [d[i] * t - w[i] for i in range(3)]
                qu, qv = sum(q[i] * u[i] for i in range(3)), sum(q[i] * v[i] for i in range(3))
                a, b = (qu * vv - qv * uv) / den, (qv * uu - qu * uv) / den
                if -1e-6 <= a <= 1 and -1e-6 <= b <= 1:
                    c = paint(a * lu, b * lv, t / self.f)
                    if c:
                        self.a.set(x, y, c)
                        self.z[y][x] = t + bias

    def box(self, x0, y0, z0, x1, y1, z1, front=None, left=None, right=None, top=None):
        w, h, d = x1 - x0, y1 - y0, z1 - z0
        if front:
            self.quad((x0, y0, z0), (w, 0, 0), (0, h, 0), front)
        if left:
            self.quad((x0, y0, z1), (0, 0, -d), (0, h, 0), left)
        if right:
            self.quad((x1, y0, z0), (0, 0, d), (0, h, 0), right)
        if top:
            self.quad((x0, y1, z0), (w, 0, 0), (0, 0, d), top)

    def ground(self, gy, paint, far=60.0, y0=0):
        for y in range(y0, H):
            for x in range(W):
                d = self.ray(x, y)
                if d[1] >= -1e-6:
                    continue
                t = (gy - self.pos[1]) / d[1]
                if 0 < t < far and t < self.z[y][x]:
                    c = paint(self.pos[0] + d[0] * t, self.pos[2] + d[2] * t, t / self.f)
                    if c:
                        self.a.set(x, y, c)
                        self.z[y][x] = t

    def cyl(self, cx, cz, r, y0, y1, paint, cap=None):
        """Upright cylinder. paint(s, y, px): s runs -1 (left edge) to 1 (right edge) as seen on screen."""
        X, _, Z = self.view((cx, 0, cz))
        if Z - r < .1:
            return
        px = Z / self.f
        sx = self.vx + X / Z * self.f
        hw = r / Z * self.f
        for x in range(max(0, int(sx - hw)), min(W, int(sx + hw) + 1)):
            s = (x + .5 - sx) / hw
            if abs(s) > 1:
                continue
            zz = Z - r * math.sqrt(1 - s * s)
            for y in range(H):
                wy = self.pos[1] - (y + .5 - self.vy) / self.f * zz
                top = y1(s) if callable(y1) else y1
                if y0 <= wy <= top and zz < self.z[y][x]:
                    c = paint(s, wy, px)
                    if c:
                        self.a.set(x, y, c)
                        self.z[y][x] = zz
                elif cap and wy > top and not callable(y1):       # the flat top, seen from above
                    zb = (self.pos[1] - y1) / max(1e-6, (y + .5 - self.vy) / self.f)
                    if y + .5 > self.vy and Z - r < zb < Z + r and math.hypot((x + .5 - self.vx) / self.f * zb - X, zb - Z) <= r and zb < self.z[y][x]:
                        self.a.set(x, y, cap)
                        self.z[y][x] = zb

    def tube(self, p, q, r0, r1, ramp, light=(-.6, .75)):
        """Rounded rod between two world points, shaded by a ramp dark..light."""
        a, b = self.to(p), self.to(q)
        n = int(max(abs(a[0] - b[0]), abs(a[1] - b[1]), 1) * 1.5) + 1
        for i in range(n + 1):
            t = i / n
            z = 1 / ((1 - t) / a[2] + t / b[2])
            x, y = a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t
            r = (r0 + (r1 - r0) * t) * self.f / z
            self.ball(x, y, r, z, ramp, light)

    def ball(self, x, y, r, z, ramp, light=(-.6, .75)):
        if r < .75:
            self.put(x, y, z - .01, ramp[len(ramp) // 2])
            return
        for yy in range(int(y - r), int(y + r) + 1):
            for xx in range(int(x - r), int(x + r) + 1):
                dx, dy = (xx + .5 - x) / r, (yy + .5 - y) / r
                d = dx * dx + dy * dy
                if d <= 1:
                    v = (dx * light[0] - dy * light[1]) * .5 + .5
                    self.put(xx, yy, z - .02 * math.sqrt(1 - d) * r / 4, ramp[max(0, min(len(ramp) - 1, int(v * len(ramp))))])

    def sphere(self, p, r, ramp):
        x, y, z = self.to(p)
        self.ball(x, y, r * self.f / z, z, ramp)

    def path(self, pts, c, w=1, dy=0):
        for p, q in zip(pts, pts[1:]):
            a, b = self.to(p), self.to(q)
            n = int(max(abs(a[0] - b[0]), abs(a[1] - b[1]), 1)) + 1
            for i in range(n + 1):
                t = i / n
                for k in range(w):
                    self.put(a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t + k + dy, a[2] + (b[2] - a[2]) * t - .05, c)


# ------------------------------------------------------------------ rock
def _vor(x, y, sx, sy, seed, jit, p):
    gi, gj = math.floor(x / sx), math.floor(y / sy)
    b1 = b2 = None
    for j in range(gj - 2, gj + 3):
        for i in range(gi - 2, gi + 3):
            cx = (i + .5 + (j % 2) * .5 + (_h(i, j, seed) - .5) * 2 * jit) * sx
            cy = (j + .5 + (_h(i, j, seed + 1) - .5) * 2 * jit) * sy
            dx, dy = (x - cx) / sx, (y - cy) / sy
            d = (abs(dx) ** p + abs(dy) ** p) ** (1 / p) / (.72 + .56 * _h(i, j, seed + 2))
            if b1 is None or d < b1[0]:
                b1, b2 = (d, dx, dy, i, j), b1
            elif b2 is None or d < b2[0]:
                b2 = (d, dx, dy, i, j)
    return b1, b2


def crag(a, m, ramp, size=(30, 24), seed=1, p=2.8, form=None, small=.45, jit=.4, tilt=0.0, round_=False):
    """Rock of mixed sizes: big blocks, some of them shattered into chips, with whole blocks in shade.

    ramp = crack, shadow, dark, mid, light, highlight (6). form(x, y) in -1..1 is the light on the cliff's
    overall shape: it decides which masses fall into shadow."""
    sx, sy = size
    ct, st = math.cos(tilt), math.sin(tilt)
    n = len(ramp) - 1
    for x, y in m:
        u0, v0 = x * ct + y * st, -x * st + y * ct
        w = (noise(x / 7, y / 7, seed + 20) - .5) * 3
        b, b2 = _vor(u0 + w, v0 - w * .6, sx, sy, seed, jit, p)
        edge, scale = b2[0] - b[0], 1.0
        h1 = _h(b[3], b[4], seed + 3)
        base = (_h(b[3], b[4], seed + 7) - .5) * .9
        if h1 < small:
            c, c2 = _vor(u0 + w, v0, sx / 2.6, sy / 2.9, seed + 40, .42, p)
            if edge > .05:
                edge, b, scale = (c2[0] - c[0]) * .5, c, .55
        d, dx, dy, i, j = b
        ha, hb = _h(i, j, seed + 4), _h(i, j, seed + 5)
        wob = (noise(x / 4.5, y / 3, seed + 9) - .5) * .5
        f = (form(x, y) if form else 0) + base * (.55 if scale == 1 else .3)
        top = dx * (.1 + .9 * ha) + dy * (1.1 + .4 * hb) + wob * .6
        side = dx * (1.0 + .4 * hb) + dy * (.5 * ha - .1) + wob * .5
        if round_:
            v = -(dx * .75 + dy * 1.0) * 1.25 + wob * .8
            t = 3 + (1 if v > .28 else 0) - (1 if v < -.12 else 0) - (1 if v < -.5 else 0)
            if v > .62:
                t = 5
        else:
            t = 4 if top < -.2 else 3 if side < .24 else 2
            if top > .42:
                t = 2 if side < .24 else 1
            if top < -.46 and side < .1:
                t = 5
        t += 1 if f > .42 else -1 if f < -.3 else 0
        if f < -.75:
            t -= 1
        if abs(f + .3) < .05 and (x + y) % 2:
            t += 1
        deep = noise(x / 10, y / 8, seed + 12)
        cw = (.06 if scale == 1 else .035) * (.5 + 1.4 * deep)
        lower = dy > .05 or dx > .25
        if edge < cw * (1.6 if lower else .6):
            t = (0 if deep > .45 or scale == 1 else 1) if lower else max(1, t - 2)
        elif edge < cw * 2.6 and not lower and t < n and f > -.3:
            t += 1                                              # lit arris beside the crack
        a.set(x, y, ramp[max(0, min(n, t))])


def darker(a, m, ramp, n=1, dither=False):
    """Cast shadow: step every ramp colour in m down by n."""
    for x, y in m:
        c = a.get(x, y)
        if c in ramp and (not dither or (x + y) % 2):
            a.set(x, y, ramp[max(0, ramp.index(c) - n)])


def blades(a, x0, x1, base, length, lean, ramp, seed=1, n=None, width=2.2):
    """A thick stand of long grass, each blade curving over with a lit edge. ramp = dark, mid, light."""
    import random
    rnd = random.Random(seed)
    n = n or int((x1 - x0) * .55)
    for k in range(n):
        x = x0 + (x1 - x0) * rnd.random()
        y = (base(x) if callable(base) else base) + 3
        ln = length * rnd.uniform(.55, 1.15)
        an = (lean(x) if callable(lean) else lean) + rnd.uniform(-.28, .28)
        bend = rnd.uniform(.01, .035) * (1 if an >= 0 else -1)
        steps = int(ln * 1.4)
        back = k < n * .4
        for i in range(steps):
            t = i / steps
            w = width * (1 - t) ** .7
            for q in range(int(w) + 1):
                c = ramp[1] if back else ramp[2] if q == 0 else ramp[1] if q < w - .6 else ramp[0]
                if t < .18:
                    c = ramp[0]
                a.set(x + q, y, c)
            x += math.sin(an) * .72
            y -= math.cos(an) * .72
            an += bend


def leaves(a, pts, ramp, seed=1, size=5):
    """Broad leaves hanging from a branch: pts = [(x, y, angle)]."""
    for k, (x, y, an) in enumerate(pts):
        ln = size * (.8 + .5 * _h(k, 1, seed))
        ux, uy = math.cos(an), math.sin(an)
        for i in range(int(ln * 2) + 1):
            t = i / (ln * 2)
            w = ln * .3 * math.sin(math.pi * min(1, t * .9 + .1)) ** .8
            for q in range(-int(w * 2), int(w * 2) + 1):
                v = q / 2
                c = ramp[2] if v < -.2 else ramp[0] if v > w * .55 else ramp[1]
                a.set(x + ux * t * ln - uy * v, y + uy * t * ln + ux * v, c)
