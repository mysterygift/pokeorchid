"""Cliffs, spires and boulders as solid shapes, ray-marched, so their edges turn away from us.

A shape is a signed distance function f(x, y, z). The rock pattern is a 3D cell pattern in world space, so
blocks foreshorten on faces that turn away, and shadows are real. Colours still come from a short ramp.
"""
import math
import multiprocessing as mp

from kit import H, W, noise


def h3(i, j, k, s):
    n = (i * 374761393 + j * 668265263 + k * 1440662683 + s * 974634777 + 1013904223) & 0xFFFFFFFF
    n = ((n ^ (n >> 13)) * 1274126177) & 0xFFFFFFFF
    return ((n ^ (n >> 16)) & 0xFFFF) / 65535


def cells(x, y, z, sz, seed):
    """Nearest block: (edge distance, offset from its centre, id)."""
    x, y, z = x / sz[0], y / sz[1], z / sz[2]
    gi, gj, gk = math.floor(x), math.floor(y), math.floor(z)
    d1 = d2 = 9e9
    b = None
    for j in (gj - 1, gj, gj + 1):
        for i in (gi - 1, gi, gi + 1):
            for k in (gk - 1, gk, gk + 1):
                dx = x - i - .15 - .7 * h3(i, j, k, seed)
                dy = y - j - .15 - .7 * h3(i, j, k, seed + 1)
                dz = z - k - .15 - .7 * h3(i, j, k, seed + 2)
                d = dx * dx + dy * dy + dz * dz
                if d < d1:
                    d2, d1, b = d1, d, (dx, dy, dz, i, j, k)
                elif d < d2:
                    d2 = d
    return math.sqrt(d2) - math.sqrt(d1), b


DITHER = .022                                                     # how wide the checker is where one rock tone meets the next


# ---- shapes
def wall(zf, top, sl=.62, bottom=-9):
    """A mass behind the front line z = zf(x), as high as top(x, z)."""
    return lambda x, y, z: max((zf(x) - z + (y * .10)) * sl, (y - top(x, z)) * .8)


def spire(cx, cz, r, h, lean=0.0, p=1.0, squash=1.0):
    """A tapering stack: radius r at the foot, nothing at height h."""
    def f(x, y, z):
        t = min(1, max(0, y / h))
        rr = r * (1 - t ** p) ** .8 + .02
        dx, dz = x - cx - lean * y, (z - cz) * squash
        rr *= 1 + .5 * (noise(math.atan2(dz, dx) * 1.3 + 9, y / 2.6, int(cx * 7) + 50) - .5)
        return max((math.hypot(dx, dz) - rr) * .6, (y - h) * .8)
    return f


def ball(cx, cy, cz, rx, ry, rz):
    m = min(rx, ry, rz)
    return lambda x, y, z: (math.sqrt(((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 + ((z - cz) / rz) ** 2) - 1) * m


def tunnel(cx, cz, w, h, ang, ln=9, base=0.0):
    """An arched hole to cut away: starts at (cx, cz) and runs in along ang (0 = straight away from us)."""
    s, c = math.sin(ang), math.cos(ang)

    def f(x, y, z):
        dx, dz = x - cx, z - cz
        u, v = dx * c - dz * s, dx * s + dz * c
        w2 = w * (1 + .16 * (noise(y * 1.3, v * .8, 5) - .5))
        arch = math.hypot(u, max(0, y - base - h + w) * 1.0) - w2
        return max(arch, -v - 2.5, v - ln)
    return f


def union(*fs):
    return lambda x, y, z: min(f(x, y, z) for f in fs)


def cut(a, b):
    return lambda x, y, z: max(a(x, y, z), -b(x, y, z))


def render(c, f, ramp, size=(2.6, 2.0, 2.6), seed=1, light=(-.6, .62, -.5), bulge=.35, top=None, top_at=.62, small=.42, dark=None,
           far=60.0, near=3.0, rows=(0, H), ambient=.0, crack=.07, shadows=True, gain=1.0, haze=None, tops_rag=.25, floor=0.0):
    """March every pixel of camera c against shape f. ramp = crack, shadow, dark, mid, light, highlight.

    top(x, y, z, lit) paints ground-like surfaces (grass, snow). dark(x, y, z, depth) may override deep inside caves."""
    L = math.sqrt(sum(v * v for v in light))
    lx, ly, lz = (v / L for v in light)
    n_r = len(ramp) - 1
    sm = tuple(v / 2.5 for v in size)

    def rock(x, y, z):
        y += .20 * x + .13 * z                                  # no bedding line runs dead level
        e, b = cells(x + .5 * (noise(y * .9, z * .9, seed) - .5), y, z + .4 * (noise(x * .9, y * .9, seed + 3) - .5), size, seed)
        sc = 1.0
        if h3(b[3], b[4], b[5], seed + 5) < small and e > .06:
            e2, b2 = cells(x, y, z, sm, seed + 30)
            e, b, sc = e2 * .55, b2, .5
        return e, b, sc

    def line(y):
        out = []
        for x in range(W):
            dx, dy, dz = c.ray(x, y)
            ln = math.sqrt(dx * dx + dy * dy + dz * dz)
            zmax = min(far, c.z[y][x])
            t, hit = near, False
            for _ in range(130):
                px, py, pz = c.pos[0] + dx * t, c.pos[1] + dy * t, c.pos[2] + dz * t
                if py < floor and dy < 0:                     # below the water or the sand
                    break
                d = f(px, py, pz)
                if d < bulge + .02:
                    e, b, sc = rock(px, py, pz)
                    d -= bulge * min(1, e * 2.6) * (1 if sc == 1 else .75)
                    if d < .02 + t * .0008:
                        hit = True
                        break
                t += max(.03, d * .8) / ln
                if t > zmax:
                    break
            if not hit:
                continue
            eps = .16
            f0 = f(px, py, pz)
            nx, ny, nz = f(px + eps, py, pz) - f0, f(px, py + eps, pz) - f0, f(px, py, pz + eps) - f0
            q = math.sqrt(nx * nx + ny * ny + nz * nz) or 1
            nx, ny, nz = nx / q, ny / q, nz / q
            sh = False
            if shadows and nx * lx + ny * ly + nz * lz > -.1:
                s = bulge + .25
                for _ in range(22):
                    d = f(px + nx * .3 + lx * s, py + ny * .3 + ly * s, pz + nz * .3 + lz * s)
                    if d < .03:
                        sh = True
                        break
                    s += max(.2, d)
                    if s > 14:
                        break
            if dark:
                k = dark(px, py, pz)
                if k:
                    out.append((x, t, k))
                    continue
            if top and ny > top_at + tops_rag * (noise(px * 1.7, pz * 1.7, seed + 8) - .5):
                k = top(px, py, pz, not sh)
                if k:
                    out.append((x, t, k))
                    continue
            ux, uy, uz = b[0] * 1.5 + .7 * (h3(b[3], b[4], b[5], seed + 6) - .5), b[1] * 1.7 + .5 * (h3(b[3], b[4], b[5], seed + 7) - .5), b[2] * 1.5
            q = ux * nx + uy * ny + uz * nz                     # keep the block's tilt, drop the part along the face
            mx, my, mz = nx + (ux - q * nx) * 1.15, ny + (uy - q * ny) * 1.15, nz + (uz - q * nz) * 1.15
            q = math.sqrt(mx * mx + my * my + mz * mz)
            v = (mx * lx + my * ly + mz * lz) / q
            v = v * gain + ambient + .10 * (noise(px * 2.1 + pz, py * 2.1, seed + 9) - .5)
            if sh:
                v = min(v, .9) * .35 - .18
            g = 1 if v < -.12 else 2 if v < .24 else 3 if v < .58 else 4 if v < .88 else 5
            for lim in (.24, .58):
                if abs(v - lim) < DITHER and (x + y) % 2:
                    g += 1 if v < lim else 0
            cw = crack * (.7 + .9 * noise(px * .7 + pz * .5, py * .7, seed + 11)) * (1 if sc == 1 else .8)
            if e < cw:
                g = 0 if b[1] < .1 else max(1, g - 2)
            elif e < cw * 2.3 and b[1] > .12 and not sh:
                g = min(5, g + 1)
            col = ramp[max(0, min(n_r, g))]
            out.append((x, t, haze(col, t, x, y) if haze else col))
        return y, out
    global _LINE
    _LINE = line
    with mp.get_context("fork").Pool() as pool:
        got = pool.map(_run, range(*rows), chunksize=4)
    done = set()
    for y, out in got:
        for x, t, col in out:
            if t < c.z[y][x]:
                c.z[y][x] = t
                c.a.set(x, y, col)
                done.add((x, y))
    tidy(c.a, done)
    return done


_LINE = None


def _run(y):
    return _LINE(y)


def tidy(a, m, passes=2):
    """Pixel-art clean-up: a lone pixel that matches none of its neighbours takes their commonest colour."""
    for _ in range(passes):
        todo = []
        for x, y in m:
            c = a.get(x, y)
            near = [a.get(x + i, y + j) for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))]
            diag = [a.get(x + i, y + j) for i, j in ((1, 1), (-1, 1), (1, -1), (-1, -1))]
            if near.count(c) == 0 and diag.count(c) < 3:
                todo.append((x, y, max(near, key=near.count)))
            elif near.count(c) == 1 and diag.count(c) == 0 and len(set(near)) == 2:
                todo.append((x, y, max(near, key=near.count)))
        for x, y, c in todo:
            a.set(x, y, c)
