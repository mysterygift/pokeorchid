"""Battle backgrounds for Tosa's towns and cities (and two Tiksi villages), each drawn from its finished map.

Every scene keeps the town back behind open ground (a plaza, a green, a beach) where the two pads sit, with the
buildings' roofs seen from a little above, lit windows and lamps at night, and the place's own landmark up and
to the right, around the enemy.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from persp import blades
from scenes_v2 import cumulus, hip, mountain
from world import fbm, gable, poly3, puff, tree, water
from scenes_v1 import palm


# ------------------------------------------------------------------ shared pieces
def in_rect(x, z, r):
    return r[0] <= x <= r[2] and r[1] <= z <= r[3]


def facade(body, rects=(), bands=()):
    """A wall face: rects = [(s0, t0, s1, t1, colour or paint(u, v, w, h, px))] (first match wins),
    bands = [(t0, t1, colour)] across the whole face; body = colour or paint(s, t, px)."""
    def p(s, t, px):
        for s0, t0, s1, t1, k in rects:
            if s0 <= s <= s1 and t0 <= t <= t1:
                return k(s - s0, t - t0, s1 - s0, t1 - t0, px) if callable(k) else k
        for t0, t1, k in bands:
            if t0 <= t <= t1:
                return k
        return body(s, t, px) if callable(body) else body
    return p


def glass(gl, sill, frame=None, shine=None):
    """A window: glass with a pale sill under it and a pale mullion down the middle when it's wide enough;
    shine = a lit pane at the top left."""
    def k(u, v, w, h, px):
        if v < max(.1, px * 1.1):
            return sill
        if frame and (v > h - px * .9 or u < px * .7 or u > w - px * .7):
            return frame
        if w > px * 4.5 and abs(u - w / 2) < px * .55:
            return sill
        if shine and u < w / 2 and v > h * .55:
            return shine
        return gl
    return k


def windows(s0, s1, n, t0, t1, k, skip=()):
    """n windows evenly spaced across s0..s1, each half as wide as its bay."""
    out = []
    bay = (s1 - s0) / n
    for i in range(n):
        if i in skip:
            continue
        m = s0 + bay * (i + .5)
        out.append((m - bay * .27, t0, m + bay * .27, t1, k))
    return out


def tiles_paint(ramp, row=.5, joint=.8, lit=True):
    """Roof tiles in rows along the eave: ramp = dark, mid, light (front) and the shaded sides one step down."""
    def p(s, t, px, edge, v):
        if edge < max(.08, px * .9):
            return ramp[2]                                        # the hips catch the light
        q = (t % row) / row
        if px > .32:
            return ramp[1] if q > .3 else ramp[0]
        if q < .22:
            return ramp[0]
        if q > .78 and lit:
            return ramp[2]
        if (s + (int(t / row) % 2) * joint / 2) % joint < max(.05, px * .7):
            return ramp[0]
        return ramp[1]
    return p


def hiproof(c, cx, z0, w, d, y0, rise, front, side, eave=.35, top=None, ridge=0.0):
    """A hipped roof over a w x d footprint whose front is at z0. ridge = how much of the width stays a ridge."""
    w0, d0 = w + 2 * eave, d + 2 * eave
    w1 = max(ridge, w0 - d0) if ridge >= 0 else 0
    hip(c, cx, z0 + d / 2, w0, d0, y0, w1, 0.01, y0 + rise, front, side)
    if top:
        c.quad((cx - w1 / 2, y0 + rise, z0 + d / 2 - .02), (w1, 0, 0), (0, .02, .04), top)


def house(c, cx, z0, w, d, h, wall, side, roof, rise=1.7, eave=.35, rects=(), bands=(), shadow="k"):
    """A Gen 3 house: walls, an eave shadow, a hipped tiled roof. roof = (dark, mid, light)."""
    x0, x1 = cx - w / 2, cx + w / 2
    sh = ((h - .32, h, shadow),) if shadow else ()
    foot = ((0, .22, side),)
    c.box(x0, 0, z0, x1, h, z0 + d, facade(wall, rects, tuple(bands) + sh + foot), facade(side, (), sh), facade(side, (), sh), None)
    hiproof(c, cx, z0, w, d, h - .05, rise, tiles_paint(roof), tiles_paint((roof[0], roof[0], roof[1]), lit=False), eave)


def lamp(c, x, z, h, post, head, y=0.0):
    c.tube((x, y, z), (x, y + h, z), .07, .06, post)
    c.box(x - .17, y + h, z - .17, x + .17, y + h + .34, z + .17, lambda s, t, px: head, lambda s, t, px: head, lambda s, t, px: head,
          lambda s, t, px: post[0])
    c.box(x - .22, y + h + .34, z - .22, x + .22, y + h + .42, z + .22, lambda s, t, px: post[0], None, lambda s, t, px: post[0], lambda s, t, px: post[1])


def cobble(x, z, px, cols, size=.62, seed=3):
    """Paving stones in staggered rows, the joints a pixel wide wherever they show: cols = joint, body, lit."""
    row = int(math.floor(z / size))
    u = x / (size * 1.25) + (row % 2) * .5
    if px < size / 4.2 and ((z / size) % 1 < px * 1.05 / size or u % 1 < px * 1.05 / (size * 1.25)):
        return cols[0]
    return cols[2] if _h(int(math.floor(u)), row, seed) > .62 else cols[1]


def foot_shadow(rects, x, z, w=.8):
    """The building-style shadow on the ground: along the foot and out to the right side of each footprint."""
    for x0, z0, x1, z1 in rects:
        if x1 <= x <= x1 + w and z0 + .2 <= z <= z1 + .1:
            return True
        if x0 <= x <= x1 + w and z0 - .25 <= z <= z0:
            return True
    return False


def treeline(c, x0, x1, z0, z1, n, ramp, trunk, seed, h=(5, 7.5), skip=None, shape="tall"):
    for k in range(n):
        x = x0 + (x1 - x0) * _h(k, 1, seed)
        z = z0 + (z1 - z0) * _h(k, 2, seed)
        if skip and skip(x, z):
            continue
        tree(c, x, z, h[0] + (h[1] - h[0]) * _h(k, 3, seed), ramp, trunk, k + seed, 0, shape)


def hedge(c, x0, x1, z, ramp, seed=1, r=.55, y=0.0):
    k = 0
    x = x0
    while x <= x1:
        puff(c, (x, y + r, z), r, ramp, seed + k, 1.3)
        x += r * 1.5
        k += 1


def flowers(c, pts, cols, size=.13):
    for k, (x, z) in enumerate(pts):
        for j in range(5):
            X, Y, Z = c.to((x + .35 * math.cos(j * 2.4 + k), .12, z + .25 * math.sin(j * 2.4 + k)))
            c.put(X, Y, Z - .3, cols[(j + k) % len(cols)])


def lit_windows(a, names, warm="f8d878"):
    for n in names:
        a.night[n] = warm


def keep_pads(a):
    return {q: a.get(*q) for m in a.pads.values() for q in m}


FIT_LOG = {}


def fit(a, groups, name=None):
    """Make every 8x8 tile keep to one palette: each tile takes the group that already covers most of its pixels,
    and its few stray pixels (where a roof meets the sky, a lamp meets the trees) move to the nearest colour in
    that group. Every group is at most 15 colours and holds whole soften families (g0-g3 etc.), so finish()
    can't undo it."""
    groups = [set(g) for g in groups]
    for g in groups:
        assert len(g) <= B.PAL_COLOURS, (name, len(g), sorted(g))
        assert all(k in a.pal for k in g), (name, [k for k in g if k not in a.pal])
    used = {k for row in a.b for k in row}
    FIT_LOG[name, "dropped"] = sorted(k for k in used if not any(k in g for g in groups))
    d2 = lambda p, q: 3 * (p[0] - q[0]) ** 2 + 4 * (p[1] - q[1]) ** 2 + 2 * (p[2] - q[2]) ** 2
    moved = 0
    for ty in range(H // 8):
        for tx in range(W // 8):
            cnt = {}
            for j in range(8):
                for i in range(8):
                    k = a.b[ty * 8 + j][tx * 8 + i]
                    cnt[k] = cnt.get(k, 0) + 1
            if any(set(cnt) <= g for g in groups):
                continue
            g = max(groups, key=lambda g: sum(n for k, n in cnt.items() if k in g))
            for j in range(8):
                for i in range(8):
                    k = a.b[ty * 8 + j][tx * 8 + i]
                    if k not in g:
                        a.b[ty * 8 + j][tx * 8 + i] = min(g, key=lambda q: d2(a.pal[k], a.pal[q]))
                        moved += 1
    FIT_LOG[name] = moved
    return moved


SOFT_FAMILIES = ("g", "s", "f", "k", "m")                        # world.soften steps within these (g0 -> g1 ...)


def auto_groups(a, n=3, limit=B.PAL_COLOURS, must=()):
    """Work out n colour groups of at most `limit` that cover the tiles as well as they can. Soften families
    (g0..g3) go in whole. A colour counts by how many tiles it shows in (sqrt of its pixels there), so small
    things (lamps, windows) hold their place against big plain areas. must = names every group should hold."""
    fam = lambda k: k[0] if len(k) == 2 and k[0] in SOFT_FAMILIES and k[1].isdigit() else k
    members = {}
    for k in {k for row in a.b for k in row}:
        members.setdefault(fam(k), set()).add(k)
    for u in list(members):                                       # the whole family, even shades not drawn yet
        if len(u) == 1 and u in SOFT_FAMILIES:
            members[u] = {k for k in a.pal if fam(k) == u}
    size = {u: len(m) for u, m in members.items()}
    must_u = {fam(k) for k in must if fam(k) in members}
    tiles = []
    for ty in range(H // 8):
        for tx in range(W // 8):
            cnt = {}
            for j in range(8):
                for i in range(8):
                    u = fam(a.b[ty * 8 + j][tx * 8 + i])
                    cnt[u] = cnt.get(u, 0) + 1
            tiles.append((ty, {u: 1 + math.sqrt(v) / 4 for u, v in cnt.items()}))

    def build(ts):
        wt = {}
        for _, t in ts:
            for u, v in t.items():
                wt[u] = wt.get(u, 0) + v
        g, room = set(must_u), limit - sum(size[u] for u in must_u)
        for u in sorted(wt, key=lambda u: -wt[u]):
            if u not in g and size[u] <= room:
                g.add(u)
                room -= size[u]
        return g
    bands = [(0, 4), (4, 7), (7, 99)] if n == 3 else [(i * 14 // n, (i + 1) * 14 // n) for i in range(n)]
    groups = [build([t for t in tiles if lo <= t[0] < hi]) for lo, hi in bands]
    for _ in range(10):
        parts = [[] for _ in groups]
        for t in tiles:
            best = max(range(len(groups)), key=lambda i: (sum(v for u, v in t[1].items() if u in groups[i]), -i))
            parts[best].append(t)
        new = [build(pt) if pt else g for pt, g in zip(parts, groups)]
        if new == groups:
            break
        groups = new
    # nothing drawn may drop out altogether: put it where it shows most, in place of a colour another group has too
    for u in members:
        if any(u in g for g in groups):
            continue
        where = [sum(t[1].get(u, 0) for t in pt) for pt in parts]
        i = max(range(len(groups)), key=lambda i: where[i])
        wt = {}
        for _, t in parts[i]:
            for q, v in t.items():
                wt[q] = wt.get(q, 0) + v
        spare = sorted((q for q in groups[i] if q not in must_u and any(q in g for j, g in enumerate(groups) if j != i)), key=lambda q: wt.get(q, 0))
        room = limit - sum(size[q] for q in groups[i])
        while room < size[u] and spare:
            q = spare.pop(0)
            groups[i].discard(q)
            room += size[q]
        if room >= size[u]:
            groups[i].add(u)
    # then improve by swapping colours in and out of groups while fewer pixels would have to move
    px_tiles = []
    for ty in range(H // 8):
        for tx in range(W // 8):
            cnt = {}
            for j in range(8):
                for i in range(8):
                    u = fam(a.b[ty * 8 + j][tx * 8 + i])
                    cnt[u] = cnt.get(u, 0) + 1
            px_tiles.append(cnt)
    uniq = {}
    for t in px_tiles:
        key = tuple(sorted(t.items()))
        uniq[key] = uniq.get(key, 0) + 1
    uniq = [(dict(k), m) for k, m in uniq.items()]

    def cost(gs):
        tot = 0
        for t, m in uniq:
            tot += m * (64 - max(sum(v for u, v in t.items() if u in g) for g in gs))
        missing = sum(1 for u in members if not any(u in g for g in gs))
        return tot + 500 * missing
    best = cost(groups)
    for _ in range(4):
        better = False
        for i in range(len(groups)):
            for out in [None] + sorted(groups[i]):
                if out in must_u:
                    continue
                base = groups[i] - ({out} if out else set())
                room = limit - sum(size[q] for q in base)
                for inn in members:
                    if inn in base or size[inn] > room:
                        continue
                    trial = groups[:i] + [base | {inn}] + groups[i + 1:]
                    c_ = cost(trial)
                    if c_ < best:
                        best, groups, better = c_, trial, True
                        break
        if not better:
            break
    return [set().union(*(members[u] for u in g)) for g in groups]


def autofit(a, name, must=(), n=3):
    """fit() with groups from auto_groups(); if install.py's greedy packer still can't find n palettes, tighten
    the groups a colour at a time so it has room to spare."""
    moved = 0
    for limit in range(B.PAL_COLOURS, 10, -1):
        moved += fit(a, auto_groups(a, n, limit, must=must), name)
        try:
            if len(B.pack(a)) <= n:
                break
        except (AssertionError, ValueError):
            pass
    FIT_LOG[name] = moved
    return moved


def put_back(a, keep):
    for q, k in keep.items():
        a.set(*q, k)


# ------------------------------------------------------------------ Changu City
def changu_city():
    """Changu City's south side, looking towards the airport: the cobbled crossroads, a purple-roofed and a red-roofed
    house, the cafe's striped awning, the ring of trees, and the airport's control tower over them on the right.
    Map: data/maps/ChanguCity."""
    a = BArt(dict(sky="84bcec", sk2="b8dcf6", white="fffcf4",
                  g0="2c6c48", g1="3c8c50", g2="64ac5c", g3="94cc74",
                  p0="a4a4b0", p1="c4c4cc", p2="dcdce0",
                  w0="b08c64", w1="d8b47c",
                  u0="584c7c", u1="7c6ca4", u2="a494c4",
                  r0="883838", r1="c05048", r2="e07c60",
                  gl="78a8d8", k="6c6c78", tg="58a8a8", y="f8d070"))
    hz = 26
    a.bands([(0, "sky"), (14, "sk2")])
    cumulus(a, sx(150), 13, 22, 6, ["sk2", "white", "white"], 6)
    cumulus(a, sx(20), 16, 26, 6, ["sk2", "white", "white"], 3)
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    foots = [(-17.5, 28.5, -8.5, 33.5), (-6, 30, 3, 35)]
    road = lambda x, z: abs(x + 2.5 - .12 * z) < 2.6 or 14 < z < 26.5 + 1.2 * noise(x / 5, 1, 3)

    def ground(x, z, px):
        if foot_shadow(foots, x, z):
            return "p0" if road(x, z) else "g1"
        if road(x, z):
            return cobble(x, z, px, ("p1", "p2", "p2"), .7)
        n = fbm(x / 2.2, z / 2.2, 5)
        return "g3" if n > .64 else "g2"
    c.ground(0, ground, 160)

    # the airport's control tower far off on the right, over the trees
    tx, tz = 48, 70
    c.cyl(tx, tz, 1.0, 0, 11.5, lambda s, y, px: "p2" if s < -.2 else "p1" if s < .55 else "k")
    c.cyl(tx, tz, 2.4, 11.5, 12.0, lambda s, y, px: "p2" if s < .3 else "p1")
    c.cyl(tx, tz, 2.1, 12.0, 13.6, lambda s, y, px: "tg" if (s * 3 + .5) % 1 > .25 else "u0")
    c.cyl(tx, tz, 2.4, 13.6, 14.2, lambda s, y, px: "p2" if s < .3 else "p1")
    c.tube((tx, 14.2, tz), (tx, 16.2, tz), .08, .08, ("k", "p1", "p2"))

    # the trees round the town, behind the houses
    treeline(c, -50, 60, 40, 50, 64, ("g0", "g1", "g2"), ("w0", "w0", "w1"), 11, (5.5, 7.5))
    for x, z, h, sd in ((-24, 31, 6.5, 2), (8.5, 36, 7, 4), (31, 30, 7.5, 5), (-31, 24, 7, 6)):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("w0", "w0", "w1"), sd, 0, "tall")

    # the houses: purple roof on the left, red behind the crossroads
    lw = glass("gl", "white")
    house(c, -13, 28.5, 9, 5, 3.2, "w1", "w0", ("u0", "u1", "u2"), 2.0,
          rects=[(5.2, 0, 6.3, 2.0, "r1")] + windows(.5, 4.6, 2, 1.1, 2.4, lw) + windows(6.8, 8.7, 1, 1.1, 2.4, lw))
    house(c, -1.5, 30, 9, 5, 3.2, "w1", "w0", ("r0", "r1", "r2"), 2.0,
          rects=[(1.2, 0, 2.3, 2.0, "u1")] + windows(3.2, 8.6, 2, 1.1, 2.4, lw))
    # the cafe: a striped awning on four posts over two tables, out on the right
    ax, az = 16.5, 27.5
    for px_, pz in ((ax - 2.4, az), (ax + 2.4, az), (ax - 2.4, az + 3), (ax + 2.4, az + 3)):
        c.tube((px_, 0, pz), (px_, 2.5, pz), .08, .08, ("w0", "w1", "p2"))
    stripe = lambda s, t, px: "r1" if int(s / .6) % 2 else "white"
    poly3(c, [(ax - 2.8, 2.5, az - .3), (ax + 2.8, 2.5, az - .3), (ax + 2.8, 3.3, az + 1.6), (ax - 2.8, 3.3, az + 1.6)], stripe)
    poly3(c, [(ax - 2.8, 2.5, az - .3), (ax + 2.8, 2.5, az - .3), (ax + 2.8, 2.15, az - .32), (ax - 2.8, 2.15, az - .32)],
          lambda s, t, px: "r0" if int(s / .6) % 2 else "p1")
    for tx_ in (ax - 1.1, ax + 1.2):
        c.cyl(tx_, az + 1.5, .6, .8, .92, lambda s, y, px: "p2", "p2")
        c.tube((tx_, 0, az + 1.5), (tx_, .8, az + 1.5), .07, .07, ("k", "k", "p1"))

    # lamps by the road and a low hedge with flowers
    for x, z in ((-6.5, 21), (5.5, 24)):
        lamp(c, x, z, 2.6, ("k", "p1", "p2"), "y")
    hedge(c, -25, -10, 23, ("g0", "g1", "g2"), 4)
    flowers(c, [(-21, 22.2), (-16, 22.2), (-12.5, 22.2)], ("r2", "y", "white"))
    B.draw_pads(a, c, ("p0", "p1", "p2", "white", "white"))
    B.pad_rims(a, "p0", "k")
    a.glow |= {"y"}
    lit_windows(a, ["gl"])
    a.night.update(sky="1c2c58", sk2="2c4474", white="c4cce0", tg="f0d888")
    autofit(a, "changu")
    return a


# ------------------------------------------------------------------ more shared pieces
def emblem(top, bottom, ring, bg):
    """The Poke Ball sign over a Pokemon Center's door."""
    def k(u, v, w, h, px):
        r = min(w, h) / 2
        d = math.hypot(u - w / 2, v - h / 2)
        if d > r:
            return bg
        if d > r - px * .9 or abs(v - h / 2) < px * .5:
            return ring
        return top if v > h / 2 else bottom
    return k


def center(c, cx, z0, roof, wall, side, gl, sill, ring, w=7.6, d=5.0, h=3.4, rise=1.6):
    """A Pokemon Center: pale walls, red roof, glass doors under the Poke Ball sign (Mart: pass a blue roof, no ball)."""
    m = w / 2
    rects = [(m - 1.1, 0, m + 1.1, 2.1, glass(gl, sill, ring)), (m - .55, 2.35, m + .55, 3.15, emblem(roof[1], sill, ring, wall))]
    rects += windows(.4, m - 1.4, 1, 1.0, 2.4, glass(gl, sill)) + windows(m + 1.4, w - .4, 1, 1.0, 2.4, glass(gl, sill))
    house(c, cx, z0, w, d, h, wall, side, roof, rise, rects=rects, bands=[(2.2, 2.32, roof[1])])


def mart(c, cx, z0, roof, wall, side, gl, sill, ring, w=6.4, d=4.6, h=3.2, rise=1.5):
    m = w / 2
    rects = [(m - 1.0, 0, m + 1.0, 2.1, glass(gl, sill, ring))] + windows(.3, m - 1.3, 1, 1.0, 2.3, glass(gl, sill)) + \
        windows(m + 1.3, w - .3, 1, 1.0, 2.3, glass(gl, sill))
    house(c, cx, z0, w, d, h, wall, side, roof, rise, rects=rects, bands=[(2.35, 2.75, roof[1])])


def flat_block(c, x0, z0, x1, z1, h, front, side, top, rim=None, y=0.0):
    """A flat-roofed block; its top shows when the camera is above it. rim = the parapet's lit edge."""
    c.box(x0, y, z0, x1, y + h, z1, front, side, side, lambda s, t, px: rim if rim and (t < px * 1.2 or s < px * 1.2) else top)


def striped(cols, w=.55):
    return lambda s, t, px: cols[int(s / w) % len(cols)]


def willow(c, x, z, h, ramp, trunk, seed=1):
    """A weeping willow: a leaning trunk, a broad crown, and curtains of strands hanging nearly to the ground."""
    c.tube((x, 0, z), (x + .2 * h, h * .55, z), h * .06, h * .045, trunk)
    for k in range(5):
        puff(c, (x + .2 * h + (k - 2) * h * .16, h * (.72 + .08 * _h(k, 1, seed)), z - .05 * k), h * .22, ramp, seed + k, 1.5)
    for k in range(int(h * 7)):
        an = 2 * math.pi * _h(k, 2, seed)
        r = h * (.30 + .14 * _h(k, 3, seed))
        top = (x + .2 * h + r * math.cos(an), h * (.66 + .1 * _h(k, 4, seed)), z + .5 * r * math.sin(an))
        ln = h * (.35 + .25 * _h(k, 5, seed))
        X, Y, Z = c.to(top)
        n = int(ln * c.f / Z)
        col = ramp[2] if math.cos(an) < -.2 and math.sin(an) < .3 else ramp[1] if _h(k, 6, seed) > .4 else ramp[0]
        for i in range(n):
            c.put(X + .02 * i * math.cos(an) * c.f / Z, Y + i, Z - .1 - .01 * math.sin(an), col if i < n - 1 else ramp[0])


def ferris(c, x, y, z, r, rim, spoke, cab, hub, n=16):
    """A Ferris wheel facing us: the rim, spokes, little cabins round it, the A-frame legs."""
    pts = [(x + r * math.cos(2 * math.pi * k / 64), y + r * math.sin(2 * math.pi * k / 64), z) for k in range(65)]
    for p, q in zip(pts, pts[1:]):
        c.tube(p, q, r * .025, r * .025, rim)
    for k in range(n):
        an = 2 * math.pi * k / n
        c.tube((x, y, z + .1), (x + r * math.cos(an), y + r * math.sin(an), z + .1), r * .012, r * .012, spoke)
        c.sphere((x + r * math.cos(an), y + r * math.sin(an) - r * .07, z - .2), r * .065, cab if k % 2 else (cab[0], hub, hub))
    for sg in (-1, 1):
        c.tube((x + sg * r * .5, y - r - r * .15, z + .3), (x, y, z + .3), r * .03, r * .03, spoke)
    c.sphere((x, y, z - .1), r * .06, (hub, hub, hub))


def sailboat(c, x, z, s, hull, sail, mast):
    poly3(c, [(x - 1.2 * s, .1, z), (x + 1.4 * s, .1, z), (x + 1.0 * s, -.25 * s, z), (x - .9 * s, -.25 * s, z)], hull[0])
    poly3(c, [(x - 1.3 * s, .35 * s, z - .05), (x + 1.6 * s, .35 * s, z - .05), (x + 1.4 * s, .1, z - .05), (x - 1.2 * s, .1, z - .05)], hull[1])
    c.tube((x, .3 * s, z), (x, 2.9 * s, z), .03 * s, .03 * s, mast)
    poly3(c, [(x + .08 * s, .55 * s, z - .1), (x + .08 * s, 2.8 * s, z - .1), (x + 1.3 * s, .55 * s, z - .1)], sail[0])
    poly3(c, [(x - .08 * s, .7 * s, z - .1), (x - .08 * s, 2.4 * s, z - .1), (x - .85 * s, .7 * s, z - .1)], sail[1])


def sea_rock(c, x, z, r, ramp, seed=1, hgt=1.0):
    f = R3.ball(x, .2 * r, z, r * 1.1, r * hgt, r)
    R3.render(c, f, ramp, (r, r * .8, r), seed, (-.6, .6, -.5), .2, far=200, near=3, small=0, ambient=.06, shadows=False)


def foam(c, pts, cols, seed=1):
    """Surf round rocks and along a shore: short white dashes lying on the water."""
    for k, (x, z, w) in enumerate(pts):
        for j in range(int(w * 6)):
            u = (j / (w * 6) - .5) * w * 2
            X, Y, Z = c.to((x + u, .02, z - .3 * math.cos(u / w * 1.4)))
            c.put(X, Y, Z - .2, cols[0] if _h(j, k, seed) > .3 else cols[1])
            c.put(X + 1, Y, Z - .2, cols[1])


# ------------------------------------------------------------------ Corral City
def corral_city():
    """Corral City's seafront, looking out over the beach: the cobbled promenade, palms, two of the town's houses
    along the shore on the left, the sea, and far off on the right the Battle Resort's coral and white Ferris wheel
    on the far shore. Map: data/maps/CorralCity (the Gym under the sea keeps its own background)."""
    a = BArt(dict(sky="78b8f0", sk2="b4dcf8", white="ffffff",
                  w0="3c78c0", w1="5c9cdc", w2="98ccf0",
                  s0="c8a878", s1="e0c890", s2="f4e0b0",
                  p0="a8a4a8", p1="c8c4c4", p2="e4e0dc",
                  g0="2c6c48", g1="3c8c50", g2="6cb060", g3="a0d080",
                  q0="b08c64", q1="d8b47c", u0="584c7c", u1="7c6ca4", u2="a494c4",
                  t0="6c5040", t1="9c7454", gl="78a8d8", k="6c6c78",
                  c0="d0605c", c1="f09c88", y="f8d070"))
    hz = 26
    a.bands([(0, "sky"), (15, "sk2")])
    cumulus(a, sx(60), 18, 36, 8, ["sk2", "white", "white"], 5)
    cumulus(a, sx(170), 12, 16, 4, ["sk2", "white", "white"], 2)
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    shore = lambda x: 33 + 1.2 * math.sin(x / 4.5) + .5 * noise(x / 2, 1, 5) + max(0, -x - 6) * .7

    def ground(x, z, px):
        e = shore(x) - z
        if e < 0:
            return None
        if e < .6 and noise(x * 1.3, z, 4) > .3:
            return "white"
        if e < 1.6:
            return "s0" if noise(x * 1.2, z, 7) > .5 else "s1"
        if z > 19 + .8 * math.sin(x / 3.3) or x < -13 + .1 * z:
            return "s2" if fbm(x / 2.5, z / 2.5, 4) > .52 else "s1"
        if z > 18.2 + .8 * math.sin(x / 3.3):
            return "p0"
        return cobble(x, z, px, ("p1", "p2", "p2"), .7)
    c.ground(0, ground, 200)
    # the far coast on the right, the resort's wheel on it
    hill = lambda x, z: 2.6 * max(0, 1 - ((x - 95) / 60) ** 2) * min(1, max(0, (z - 100) / 14))
    mountain(a, hill, ["g1", "g1", "g2", "g2"], hz, c.f, 3.0, 100, 230, sx(120), hz + 1, step=.04, keep=lambda x, y: c.z[y][x] > 1e8)
    ferris(c, 68, 9.5, 108, 7.0, ("c0", "c1", "white"), ("p1", "p1", "p2"), ("c0", "c1", "white"), "y")
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "c1": "w2", "g2": "w1"}, .76, 9)
    for y in range(hz, hz + 2):
        for x in range(W):
            if c.z[y][x] > 1e8 or a.get(x, y) in ("w0", "w1"):
                a.set(x, y, "w2" if (x + y) % 3 else "w1")
    foam(c, [(x, shore(x) + .3, 1.8) for x in range(-30, 40, 4)], ("white", "w2"), 3)

    # the houses along the shore on the left, palms in front of them
    lw = glass("gl", "white")
    house(c, -25, 34, 7.5, 4.6, 3.1, "q1", "q0", ("u0", "u1", "u2"), 1.8,
          rects=[(1.2, 0, 2.2, 2.0, "c0")] + windows(3, 7, 2, 1.0, 2.3, lw))
    house(c, -15.5, 27, 7.5, 4.6, 3.1, "q1", "q0", ("u0", "u1", "u2"), 1.8,
          rects=[(4.4, 0, 5.4, 2.0, "c0")] + windows(.5, 4.0, 2, 1.0, 2.3, lw))
    for x, z, h, l, sd in ((-9, 22, 6.2, .12, 1), (-30, 26, 5.4, -.1, 2), (15, 34, 6.0, -.14, 3), (23, 31, 5.0, .1, 4)):
        palm(c, x, z, h, l, ("g0", "g1", "g3"), ("t0", "t1", "s1"), sd)
    for x, z in ((-7.5, 17.5), (-3.2, 25)):
        lamp(c, x, z, 2.5, ("k", "p1", "p2"), "y")
    B.draw_pads(a, c, ("p0", "p1", "p2", "white", "white"))
    B.pad_rims(a, "p0", "k")
    a.glow |= {"y"}
    lit_windows(a, ["gl"])
    a.night.update(sky="1c2c58", sk2="2c4474", white="c4cce0", w0="102448", w1="1c3864", w2="34548c", c1="f0b0a0")
    autofit(a, "corral")
    return a


# ------------------------------------------------------------------ Juran City
def juran_city():
    """Juran City's plaza in front of the casino: pale brick paving, lamps and planted trees, the red-and-gold
    casino with its marquee and golden dome, glass office towers either side, the apartment blocks on the left.
    Map: data/maps/JuranCity (its own tileset)."""
    a = BArt(dict(sky="88bcec", sk2="c0e0f8", white="fffcf4",
                  p0="9c9488", p1="b8b0a2", p2="ccc4b6",
                  c0="6c2028", c1="a02c30", c2="c8443c", c3="e8705c",
                  y0="b08428", y1="e8b840", y2="fce488",
                  b0="5874a8", b1="8cacdc", b2="c4d8f4", gl="5c84c4", bd="34487c",
                  o0="c0704c", o1="e8986c", q0="d8c8a8", q1="f4e8cc",
                  k="4c4c5c", g0="2c6c48", g1="3c8c50", g2="6cb060", lt="fcf0a8"))
    hz = 22
    a.bands([(0, "sky"), (12, "sk2")])
    cumulus(a, sx(108), 12, 24, 5, ["sk2", "white", "white"], 4)
    c = B.cam(a, 4.5, hz)
    pe, pp = B.pads(c)

    def ground(x, z, px):
        if foot_shadow([(-2, 36, 22, 46)], x, z, 1.2):
            return "p0"
        for qx, qz in ((-8, 26), (26, 27)):                       # planters
            if abs(x - qx) < 1.1 and abs(z - qz) < 1.1:
                return "g1" if abs(x - qx) < .85 and abs(z - qz) < .85 else "p0"
        return cobble(x, z, px, ("p1", "p2", "p2"), .5, 6)
    c.ground(0, ground, 220)

    def tower(x0, z0, x1, z1, h, sd, heli=False):
        """A glass office tower: bands of blue glass between pale floors, the shaded side darker."""
        def face(shade):
            def p(s, t, px):
                if t % 1.3 < max(.25, px * 1.2):
                    return "b1" if not shade else "b0"
                if (s % 1.1) < max(.12, px):
                    return "b1" if not shade else "b0"
                lit = _h(int(s / 1.1), int(t / 1.3), sd) > .55
                return ("gl" if lit else "bd") if shade else ("b2" if (s + t * .4) % 3.5 < .6 else "gl" if lit else "b0")
            return p
        flat_block(c, x0, z0, x1, z1, h, face(False), face(True), "b1", "b2")
        flat_block(c, x0 + .8, z0 + .8, x1 - .8, z1 - .8, 1.2, lambda s, t, px: "b1", lambda s, t, px: "b0", "b2", None, h)
    def flats(x0, z0, x1, z1, h, body, light, sd):
        def p(s, t, px):
            if t > h - .4:
                return "q1"
            if t % 1.25 < .5 and (s % 1.2) < .7:
                return "gl" if _h(int(s / 1.2), int(t / 1.25), sd) > .5 else "b0"
            if t % 1.25 < .62 and (s % 1.2) < .82:
                return "q1"
            return body
        flat_block(c, x0, z0, x1, z1, h, p, lambda s, t, px: "o0" if body == "o1" else "q0", "q0", light)

    # behind: towers either side of the casino, the apartments on the left
    tower(31, 44, 39, 52, 17, 3)
    tower(-15, 50, -8, 58, 15, 5)
    flats(-32, 36, -21, 42, 11, "o1", "q1", 7)
    flats(-19, 40, -12, 45, 12, "q1", "white", 9)
    treeline(c, -60, 70, 66, 74, 40, ("g0", "g1", "g2"), ("k", "k", "o0"), 4, (5, 7))

    # the casino: three red tiers, the marquee along the bottom, the golden dome on top
    cx, cz = 10, 37

    def red(tier):
        def p(s, t, px):
            if tier == 0 and t < 2.1:
                if t > 1.75:
                    return "lt" if int(s / .5) % 2 else "y1"                 # the marquee's bulbs
                if 1.2 < t:
                    return "y1" if t > 1.6 else "y0"
                if abs(s - 7) < 1.2:
                    return "c0" if abs(s - 7) < .15 else "lt" if t > 1.0 else "y0"
                return "y0" if (s % 1.4) < .2 else "c0" if t < .3 else "c1"
            if t % 1.2 > .45 and (s % .9) < .45:
                return "lt" if _h(int(s / .9), int(t / 1.2) + tier * 9, 7) > .78 else "c0"
            if (s % .9) < .55 and t % 1.2 > .38:
                return "c3"
            return "c2"
        return p
    sh = lambda s, t, px: "c1" if t % 1.2 > .45 and (s % .9) < .45 else "c0" if t < .3 else "c1"
    flat_block(c, cx - 7, cz, cx + 7, cz + 7, 4.0, red(0), sh, "p1", "p2")
    flat_block(c, cx - 5.2, cz + 1.4, cx + 5.2, cz + 6, 3.0, red(1), sh, "p1", "p2", 4.0)
    flat_block(c, cx - 3.4, cz + 2.4, cx + 3.4, cz + 5.4, 2.0, red(2), sh, "p1", "p2", 7.0)
    for k in range(10):                                           # the dome, ribbed gold
        t = k / 9
        c.cyl(cx, cz + 3.9, 2.3 * math.sqrt(max(0, 1 - t * t)) + .05, 9.0 + 2.4 * t, 9.0 + 2.4 * (t + 1 / 9),
              lambda s, y, px: "y2" if s < -.45 else "y1" if s < .35 else "y0" if (s * 5) % 1 > .2 else "y1")
    c.tube((cx, 11.3, cz + 3.9), (cx, 12.4, cz + 3.9), .08, .06, ("y0", "y1", "y2"))
    # lamps and trees in planters out on the plaza
    for x, z in ((-3.5, 30), (22, 31), (-14, 28)):
        lamp(c, x, z, 3.0, ("k", "k", "p0"), "lt")
    for x, z, sd in ((-8, 26, 3), (26, 27, 5)):
        tree(c, x, z, 4.6, ("g0", "g1", "g2"), ("k", "k", "o0"), sd, 0, "round")
    B.draw_pads(a, c, ("p0", "p1", "p2", "white", "white"))
    B.pad_rims(a, "p0", "k")
    a.glow |= {"lt", "y2"}
    lit_windows(a, ["gl"], "f0d070")
    a.night.update(sky="141c44", sk2="243464", white="c0c8e0", y1="e8b040", y0="9c6c30")
    autofit(a, "juran")
    return a


# ------------------------------------------------------------------ Moongrove City
def moongrove_city():
    """Moongrove City by the marsh: the green with its square pond, two purple-roofed houses and the Mart behind,
    and on the right the marsh's willows standing in the mist. Map: data/maps/MoongroveCity."""
    a = BArt(dict(sky="a8c4d8", h0="c4d4dc", h1="dce6e8",
                  g0="2c6450", g1="3c8458", g2="68a868", g3="98c884",
                  p0="a8a4a8", p1="c8c4c4", p2="e0dcd8",
                  w0="4c7cb4", w1="78a8d8", w2="b4d8f0", e0="7c6c64", e1="a89888",
                  q0="b08c64", q1="d8b47c", u0="584c7c", u1="7c6ca4", u2="a494c4",
                  b0="38609c", b1="5888c8", gl="78a8d8", k="6c6c78", white="fcfcf8",
                  t0="5c4c44", t1="806c5c", r1="c05048", y="f8d070"))
    hz = 26
    a.bands([(0, "sky"), (14, "h0"), (22, "h1")])
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    pond = (-17, 12.5, -8.5, 17)
    road = lambda x, z: 20 < z < 23.5 or abs(x - 3 + .05 * z) < 2.2 and z < 21

    def ground(x, z, px):
        if in_rect(x, z, pond):
            return None
        if in_rect(x, z, (pond[0] - .45, pond[1] - .45, pond[2] + .45, pond[3] + .45)):
            return "e1" if z < pond[1] or x > pond[2] else "e0"
        if foot_shadow([(-15, 30, -8, 35), (-4, 31, 3, 36), (5, 30, 11.4, 34.6)], x, z):
            return "g1"
        if road(x, z):
            return cobble(x, z, px, ("p1", "p2", "p2"), .7)
        n = fbm(x / 2.2, z / 2.2, 5)
        return "g3" if n > .64 else "g2"
    c.ground(0, ground, 160)
    # the marsh beyond: low willows in the mist
    for k in range(18):
        x, z = 6 + 60 * _h(k, 1, 4), 44 + 30 * _h(k, 2, 4)
        willow(c, x, z, 5 + 2 * _h(k, 3, 4), ("h0", "h0", "h1"), ("h0", "h0", "h1"), k)
    treeline(c, -60, 4, 42, 52, 34, ("g0", "g1", "g2"), ("t0", "t0", "t1"), 9, (5.5, 7.5))
    lw = glass("gl", "white")
    house(c, -11.5, 30, 7, 5, 3.1, "q1", "q0", ("u0", "u1", "u2"), 1.9, rects=[(4.0, 0, 5.0, 2.0, "r1")] + windows(.4, 3.6, 2, 1.0, 2.3, lw))
    house(c, -.5, 31, 7, 5, 3.1, "q1", "q0", ("u0", "u1", "u2"), 1.9, rects=[(1.0, 0, 2.0, 2.0, "r1")] + windows(2.6, 6.6, 2, 1.0, 2.3, lw))
    mart(c, 8.2, 30, ("b0", "b1", "w1"), "white", "p1", "gl", "white", "k")
    # the big willows at the marsh's edge, on the right, and a nearer one by the pond
    willow(c, 21, 33, 8.5, ("g0", "g1", "g2"), ("t0", "t1", "t1"), 3)
    willow(c, 28, 29, 7.5, ("g0", "g1", "g2"), ("t0", "t1", "t1"), 7)
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "h1": "w2", "g2": "w1", "u1": "w0"}, .74, 5)
    hedge(c, -20, -15, 24, ("g0", "g1", "g2"), 5)
    flowers(c, [(-6, 24), (-4.5, 24.4), (12, 25)], ("r1", "y", "white"))
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "g3"))
    B.pad_rims(a, "g0", "t0")
    # mist lying over the marsh
    for y in range(18, 32):
        for x in range(sx(150), W):
            v = noise(x / 30 + y * .03, y / 4, 6)
            if c.z[y][x] > 36 and (v > .52 or (v > .46 and (x + y) % 2)):
                a.set(x, y, "h1")
    a.glow |= {"y"}
    lit_windows(a, ["gl"])
    a.night.update(sky="1c2848", h0="2c3c58", h1="3c4c68", w0="102448", w1="1c3864", w2="34548c")
    autofit(a, "moongrove")
    return a


# ------------------------------------------------------------------ Timah City
def timah_city():
    """Timah City under its cliff: tan paving, a thatched house on the left, the brown cliff with the stair up to
    the station's red roof, and on the right the Orchid Gym behind its fenced garden of orchids.
    Map: data/maps/TimahCity (the Lilycove tileset)."""
    a = BArt(dict(sky="80b8ec", sk2="b8dcf8", white="fffcf0",
                  p0="b0946c", p1="d0b48c", p2="e8d0a8",
                  r0="7c5048", r1="a06c58", r2="c48c6c", r3="e0b08c",
                  g0="2c6c48", g1="3c8c50", g2="6cb060", g3="a0d080",
                  h0="9c7438", h1="d0a050", h2="f0cc78",
                  q0="b8a890", q1="e4d8c0", x0="b83c34", x1="e87058",
                  f0="b84c9c", f1="e890d0", gl="78a8d8", k="5c6070", y="f8d070"))
    hz = 26
    a.bands([(0, "sky"), (14, "sk2")])
    cumulus(a, sx(40), 16, 30, 7, ["sk2", "white", "white"], 8)
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)

    def ground(x, z, px):
        if foot_shadow([(-17, 22, -9, 27), (10, 30.5, 18, 35)], x, z):
            return "p0"
        if 7.5 < x < 22 and 26 < z < 30.4:
            if abs(x - 7.5) < .12 or abs(z - 26) < .12:
                return "p0"
            n = noise(x * 2.6, z * 2.6, 3)
            return "f1" if n > .66 else "f0" if n > .44 else "g2" if (x * 2.3 + z) % 1.2 > .5 else "g1"
        return cobble(x, z, px, ("p1", "p2", "p2"), .8)
    c.ground(0, ground, 160)
    # the cliff across the back, grass on its top, the stair up the middle, the station's roof over its edge
    cliff = lambda x: 36 + .6 * math.sin(x / 2.7) + (abs(x + 3) < 2.6) * 0
    top = lambda x, z: 4.2
    stair = lambda x, y, z: max(abs(x + 3) - 2.0, z - 36.5, y - 4.25, -y, (33.0 + (y / 4.25) * 3.4) - z)
    R3.render(c, R3.wall(cliff, top), ["r0", "r0", "r1", "r1", "r2", "r3"], (2.0, 1.4, 2.0), 3, (-.6, .6, -.5), .3,
              lambda x, y, z, lit: "g2" if lit else "g1", .5, .3, far=80, near=20, rows=(0, 60), floor=-2, ambient=.1)
    for k in range(9):                                            # the steps
        y0, z0 = 4.25 * k / 9, 33 + 3.4 * k / 9
        c.box(-5, y0, z0, -1, y0 + 4.25 / 9, z0 + .4, lambda s, t, px: "q0" if t < px * 1.4 else "q1", None, lambda s, t, px: "r0", lambda s, t, px: "p2")
    st = striped(("x0", "x1"), .6)
    c.box(-11, 4.2, 42, 8, 7.2, 48, lambda s, t, px: "k" if (abs(s - 9.5) < 2 and t < 2.0) else "q1" if t > .5 else "q0", None, lambda s, t, px: "q0", None)
    hiproof(c, -1.5, 42, 19, 6, 7.1, 2.0, lambda s, t, px, e, v: "x1" if int(s / .6) % 2 else "x0", lambda s, t, px, e, v: "x0", .4)
    treeline(c, -60, 60, 52, 60, 40, ("g0", "g1", "g2"), ("r0", "r0", "r1"), 3, (5.5, 7), shape="round")

    # a thatched house on the left
    def thatch(sd):
        def p(s, t, px, e, v):
            if v > .9:
                return "h0"
            q = (t * 2.2 + .3 * noise(s * 3, t, sd)) % 1
            return "h2" if q > .7 else "h1" if q > .2 else "h0"
        return p
    x0 = -13
    c.box(x0 - 4, 0, 22, x0 + 4, 3.0, 27, facade("q1", [(4.6, 0, 5.6, 2.0, "r1")] + windows(.5, 4.1, 2, 1.0, 2.2, glass("gl", "white")),
          [(2.7, 3.0, "k"), (0, .22, "q0")]), facade("q0"), facade("q0"), None)
    hiproof(c, x0, 22, 8, 5, 2.95, 2.4, thatch(2), lambda s, t, px, e, v: "h0" if v > .9 else "h1" if (t * 2.2) % 1 > .6 else "h0", .45)
    # the Gym on the right behind its garden: tan roof, glass doors
    c.box(10, 0, 30.5, 18, 3.4, 35, facade("q1", [(3, 0, 5, 2.1, glass("gl", "white", "k"))] + windows(.4, 2.6, 1, 1.0, 2.4, glass("gl", "white")) +
          windows(5.4, 7.6, 1, 1.0, 2.4, glass("gl", "white")), [(3.08, 3.4, "k"), (2.4, 2.7, "h0"), (0, .22, "q0")]), facade("q0"), facade("q0"), None)
    hiproof(c, 14, 30.5, 8, 4.5, 3.35, 1.6, tiles_paint(("h0", "h1", "h2")), tiles_paint(("h0", "h0", "h1"), lit=False), .35)
    for k in range(int(14.5 / .7) + 1):                           # the garden fence
        x = 7.5 + k * .7
        c.box(x - .05, 0, 25.9, x + .05, .8, 26, lambda s, t, px: "k")
    c.box(7.5, .55, 25.85, 22, .65, 25.9, lambda s, t, px: "k")
    for x, z in ((-6.5, 31), (3.5, 31.5)):
        lamp(c, x, z, 2.8, ("k", "k", "q0"), "y")
    hedge(c, -9, -5.5, 24, ("g0", "g1", "g2"), 4)
    B.draw_pads(a, c, ("p0", "p1", "p2", "white", "white"))
    B.pad_rims(a, "p0", "r0")
    a.glow |= {"y"}
    lit_windows(a, ["gl"])
    a.night.update(sky="1c2c58", sk2="2c4474", white="c4cce0")
    autofit(a, "timah")
    return a


def ship(c, x0, x1, z, cols):
    """A ferry moored side-on: dark hull with a band, white decks stepping back, a funnel. cols: hull, band, deck,
    deck shade, window, funnel, funnel band."""
    hull, band, deck, dsh, win, fun, fb = cols
    L = x1 - x0

    def side(s, t, px):
        if t > 2.55:
            return deck
        if abs(t - 2.0) < .2:
            return band
        if t < .35:
            return dsh
        return hull
    poly3(c, [(x0 + 1.2, -.3, z), (x1 - 2.6, -.3, z), (x1, 2.8, z), (x0, 2.8, z)], side)
    for i, (a0, a1, y0, h) in enumerate(((.10, .74, 2.8, 1.5), (.18, .62, 4.3, 1.3), (.26, .50, 5.6, 1.1))):
        xa, xb = x0 + L * a0, x0 + L * a1
        c.box(xa, y0, z + .6 + i * .5, xb, y0 + h, z + 4 - i * .4,
              lambda s, t, px, h=h: dsh if t < px * 1.2 else win if .35 * h < t < .7 * h and (s % 1.0) < .62 else deck, None,
              lambda s, t, px: dsh, lambda s, t, px: deck)
    fx = x0 + L * .38
    c.cyl(fx, z + 2.2, .8, 6.7, 8.6, lambda s, y, px: fb if y > 8.0 else fun if s < .4 else hull)


def warehouse(c, x0, z0, x1, z1, h, wall, wall2, roof, door, rise=1.2):
    """A corrugated shed: ribbed walls, a roller door, a shallow ribbed roof."""
    rib = lambda s, t, px: (wall2 if (s % .4) < max(.12, px) else wall) if px < .2 else wall
    dw = (x1 - x0) * .36
    front = lambda s, t, px: (door[0] if (t % .3) < px else door[1]) if abs(s - (x1 - x0) / 2) < dw / 2 and t < h * .72 else rib(s, t, px)
    c.box(x0, 0, z0, x1, h, z1, front, rib, lambda s, t, px: wall2, None)
    gable(c, x0, z0, x1, z1, h, 0, rise, lambda s, t, px: wall, lambda s, t, px: wall2,
          lambda s, t, px: roof[0] if (s % .5) < max(.1, px) else roof[1], .3)


# ------------------------------------------------------------------ Tosa Port
def tosa_port():
    """Tosa Port's quay: grey concrete slabs and bollards, the sea with yachts at anchor, the S.S. Tidal moored on the
    right, and the port's sheds, the blue cold store and the station's red roof along the shore on the left.
    Map: data/maps/TosaPort."""
    a = BArt(dict(sky="7cb8ec", sk2="b8dcf8", white="ffffff",
                  w0="3870b8", w1="5894d4", w2="94c4ec",
                  p0="8c8c98", p1="b0b0b8", p2="cccccc", p3="e4e4e0",
                  k="4c505c", d0="2c3c64", d1="4c6cb0",
                  b0="4c78b0", b1="7ca4d4", b2="b4d0ec",
                  e0="9c9ca4", e1="c4c4c8",
                  r0="a83830", r1="d86048", r2="f09070",
                  g0="2c6c48", g1="3c8c50", g2="6cb060", gl="80b4e0", y="f8d070"))
    hz = 26
    a.bands([(0, "sky"), (15, "sk2")])
    cumulus(a, sx(60), 17, 30, 7, ["sk2", "white", "white"], 2)
    cumulus(a, sx(196), 9, 18, 4, ["sk2", "white", "white"], 9)
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    edge = lambda x: 30.5 if x > -9 else 30.5 + (-9 - x) * 1.4

    def ground(x, z, px):
        if z > edge(x):
            return None
        if z > edge(x) - .45:
            return "p3" if z > edge(x) - .2 else "p1"
        sz = 2.4
        if px < .14 and ((z / sz) % 1 < px * 1.05 / sz or ((x / sz) % 1) < px * 1.05 / sz):
            return "p1"
        return "p2" if _h(int(math.floor(x / sz)), int(math.floor(z / sz)), 5) > .3 else "p3"
    c.ground(0, ground, 200)
    # the sheds along the shore on the left, the station's roof and the trees behind them
    treeline(c, -70, -10, 64, 72, 26, ("g0", "g1", "g2"), ("k", "k", "e0"), 7, (5, 6.5))
    warehouse(c, -34, 44, -24, 52, 4.2, "e1", "e0", ("e0", "e1"), ("k", "e0"))
    c.box(-22.5, 0, 46, -12, 4.0, 53, lambda s, t, px: "b1" if (s % .45) > max(.12, px) else "b0", None, lambda s, t, px: "b0", None)
    gable(c, -22.5, 46, -12, 53, 4.0, 0, 1.0, lambda s, t, px: "b1", lambda s, t, px: "b0", lambda s, t, px: "b2" if (s % .5) > .12 else "b1", .3)
    for x in (-19.5, -15):
        c.quad((x, .3, 45.98), (2.2, 0, 0), (0, 1.6, 0), lambda s, t, px: "gl" if t > px * 1.3 else "white")
    c.box(-46, 0, 52, -36, 4.6, 58, lambda s, t, px: "e1", None, lambda s, t, px: "e0", None)
    hiproof(c, -41, 52, 10, 6, 4.55, 2.0, lambda s, t, px, e, v: "r2" if int(s / .6) % 2 else "r1", lambda s, t, px, e, v: "r0", .4)
    # the sea, yachts at anchor, the ferry moored on the right
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "e1": "w2", "p3": "w2", "b1": "w1"}, .76, 9)
    for y in range(hz, hz + 2):
        for x in range(W):
            if c.z[y][x] > 1e8 or a.get(x, y) in ("w0", "w1"):
                a.set(x, y, "w2" if (x + y) % 3 else "w1")
    ship(c, 6, 40, 47, ("d0", "d1", "white", "e1", "gl", "r1", "white"))
    for x, z, s_ in ((-6, 64, .9), (-15, 80, .8), (46, 72, .8)):
        sailboat(c, x, z, s_ * 1.3, ("e0", "white"), ("white", "e1"), ("k", "k", "e0"))
    # bollards along the edge
    for x in (-6, 0, 6, 12, 18, 24):
        c.cyl(x, edge(x) - .9, .28, 0, .55, lambda s, y, px: "k" if s > -.2 else "p0", "p0")
    for x, z in ((-9.5, 22),):
        lamp(c, x, z, 3.0, ("k", "k", "p0"), "y")
    B.draw_pads(a, c, ("p0", "p1", "p2", "p3", "white"))
    B.pad_rims(a, "p0", "k")
    a.glow |= {"y"}
    lit_windows(a, ["gl"])
    a.night.update(sky="1c2c58", sk2="2c4474", white="c4cce0", w0="102448", w1="1c3864", w2="34548c")
    autofit(a, "tosa_port")
    return a


# ------------------------------------------------------------------ Wavebreak Town
def wavebreak_town():
    """Wavebreak Town on its sandy shore: the sea on the left with its dark sea stacks and the surf breaking round
    them, the fishermen's wooden jetty, purple-roofed houses on the right under the dense forest.
    Map: data/maps/WavebreakTown."""
    a = BArt(dict(sky="80b8ec", sk2="b8dcf8", white="ffffff",
                  w0="3468b0", w1="5490d0", w2="90c0ec",
                  s0="c4a474", s1="dcc08c", s2="f0dcac", s3="fcecc8",
                  g0="245c40", g1="347c48", g2="5c9c54", g3="8cc070",
                  k0="5c4440", k1="80605c", k2="a8847c",
                  t0="6c5040", t1="9c7454",
                  q0="b08c64", q1="d8b47c", u0="584c7c", u1="7c6ca4", u2="a494c4",
                  gl="78a8d8", k="6c6c78", r1="c05048"))
    hz = 26
    a.bands([(0, "sky"), (16, "sk2")])
    cumulus(a, sx(30), 19, 34, 8, ["sk2", "white", "white"], 4)
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    shore = lambda z: -3 - .3 * z - max(0, 14 - z) * .7 + .8 * math.sin(z / 2.6) + .4 * noise(z, 1, 2)

    def ground(x, z, px):
        e = x - shore(z)
        if e < 0:
            return None
        if e < .5 and noise(z * 1.6, x, 4) > .35:
            return "white"
        if e < 1.4:
            return "s0" if noise(x * 1.4, z, 9) > .5 else "s1"
        n = fbm(x / 2.4, z / 2.4, 7)
        if z > 33 + 2 * noise(x / 4, 1, 2):
            return "g2" if n > .5 else "g3"
        return "s3" if n > .64 else "s2"
    c.ground(0, ground, 200)
    # the forest behind the town, right down to the sea
    treeline(c, -70, 60, 40, 54, 90, ("g0", "g1", "g2"), ("t0", "t0", "t1"), 13, (6, 8.5), skip=lambda x, z: x < shore(z) + 2)
    lw = glass("gl", "white")
    house(c, 6.5, 33, 7, 4.8, 3.1, "q1", "q0", ("u0", "u1", "u2"), 1.8, rects=[(3.0, 0, 4.0, 2.0, "r1")] + windows(.4, 2.6, 1, 1.0, 2.3, lw) + windows(4.4, 6.6, 1, 1.0, 2.3, lw))
    house(c, 18, 30, 7, 4.8, 3.1, "q1", "q0", ("u0", "u1", "u2"), 1.8, rects=[(1.0, 0, 2.0, 2.0, "r1")] + windows(2.6, 6.6, 2, 1.0, 2.3, lw))
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "g2": "w0", "g1": "w0"}, .74, 6)
    # the stacks in the sea and the surf round them
    stacks = [(-12.5, 16, .9), (-17, 26, 1.3), (-21.5, 40, 1.8), (-29, 56, 2.2), (-31, 33, 1.5)]
    for x, z, r in stacks:
        sea_rock(c, x, z, r, ["k0", "k0", "k1", "k1", "k2", "k2"], int(x), 1.5)
    foam(c, [(x, z - r * .9, r * 1.1) for x, z, r in stacks] + [(shore(z) - .3, z, .7) for z in range(8, 40, 3)], ("white", "w2"), 5)
    # the jetty out into the sea
    for k in range(9):
        x0 = shore(15) - 1.2 * (k + 1)
        c.box(x0, .45, 14, x0 + 1.15, .62, 17, lambda s, t, px: "t0", None, lambda s, t, px: "t0", lambda s, t, px: "t1" if s > .12 else "t0")
        if k % 2 == 0:
            for z in (14.1, 16.9):
                c.tube((x0, -.6, z), (x0, .9, z), .08, .08, ("t0", "t0", "t1"))
    hedge(c, 1, 3, 31.5, ("g0", "g1", "g2"), 3)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    lit_windows(a, ["gl"])
    a.night.update(sky="1c2c58", sk2="2c4474", white="c4cce0", w0="102448", w1="1c3864", w2="34548c")
    autofit(a, "wavebreak")
    return a


# ------------------------------------------------------------------ Telok Town
def telok_town():
    """Telok Town: sandy paths across the grass, two small brown-roofed houses among the trees, and on the right
    Palm's Labs, the long grey-roofed building behind its fenced vegetable garden, the river past it.
    Map: data/maps/TelokTown."""
    a = BArt(dict(sky="84bcec", sk2="bcdcf6", white="fffcf0",
                  s0="c4a070", s1="dcbc88", s2="ecd4a0",
                  g0="2c6c48", g1="3c8c50", g2="64ac5c", g3="94cc74",
                  q0="c4ac88", q1="ece0c4", n0="6c4c3c", n1="a06c4c", n2="c88c60",
                  e0="6c7480", e1="98a0ac", e2="c4ccd4",
                  gl="78a8d8", k="5c6070", t0="6c5040", t1="9c7454",
                  w0="4c7cb4", w1="7cacdc", v0="3c8c3c", v1="8cc860", r1="c05048"))
    hz = 26
    a.bands([(0, "sky"), (15, "sk2")])
    cumulus(a, sx(70), 15, 26, 6, ["sk2", "white", "white"], 6)
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    path = lambda x, z: abs(z - 22 - .8 * math.sin(x / 5)) < 3.4 + .6 * noise(x / 3, 2, 5) or (abs(x + 7 + .1 * z) < 2.2 and z < 22)
    garden = (12.5, 27.2, 25, 31.2)

    def ground(x, z, px):
        if x > 31 + .5 * math.sin(z / 3):
            return None
        if x > 30 + .5 * math.sin(z / 3):
            return "e1" if x < 30.6 + .5 * math.sin(z / 3) else "e0"
        if in_rect(x, z, garden):
            return "n1" if (z - garden[1]) % 1 < .45 else "n0"
        if foot_shadow([(-21, 31, -14, 35.5), (-11, 33, -4, 37.5), (4, 32, 24, 37)], x, z):
            return "g1"
        if path(x, z):
            return "s2" if fbm(x / 2, z / 2, 3) > .55 else "s1"
        n = fbm(x / 2.2, z / 2.2, 5)
        return "g3" if n > .64 else "g2"
    c.ground(0, ground, 160)
    treeline(c, -60, 34, 42, 52, 70, ("g0", "g1", "g2"), ("t0", "t0", "t1"), 21, (6, 8.5))
    treeline(c, 33, 60, 34, 44, 20, ("g0", "g1", "g2"), ("t0", "t0", "t1"), 22, (6, 8))
    water(a, c, hz, ("w0", "w1", "white"), {"g2": "w0", "g1": "w0", "white": "w1"}, .8, 4)
    lw = glass("gl", "white")

    def brownroof(s, t, px, e, v):
        if e < max(.08, px):
            return "n2"
        return "n2" if (t % .45) > .32 else "n1" if (s % .9) > .1 else "n0"
    for cx, z0, door in ((-17.5, 31, 4.5), (-7.5, 33, 1.2)):
        c.box(cx - 3.5, 0, z0, cx + 3.5, 2.9, z0 + 4.5, facade("q1", [(door, 0, door + 1, 1.9, "n0")] + windows(2.6 if door < 2 else .4, 6.6 if door < 2 else 4.0, 2 if door < 2 else 1, 1.0, 2.2, lw), [(2.58, 2.9, "k"), (0, .22, "q0")]),
              facade("q0"), facade("q0"), None)
        hiproof(c, cx, z0, 7, 4.5, 2.85, 1.9, brownroof, lambda s, t, px, e, v: "n0" if (t % .45) < .2 else "n1", .35)
    # Palm's Labs: long, pale, slate grey roof, big windows, a green door
    lx0, lx1, lz = 4, 24, 32
    c.box(lx0, 0, lz, lx1, 3.4, lz + 5, facade("q1", [(9.4, 0, 10.6, 2.1, "v0")] + windows(.4, 9, 4, .9, 2.5, glass("gl", "white", "e1")) + windows(11, 19.6, 4, .9, 2.5, glass("gl", "white", "e1")),
          [(3.08, 3.4, "k"), (0, .22, "q0")]), facade("q0"), facade("q0"), None)
    hiproof(c, (lx0 + lx1) / 2, lz, lx1 - lx0, 5, 3.35, 1.7, tiles_paint(("e0", "e1", "e2"), .45), tiles_paint(("e0", "e0", "e1"), .45, lit=False), .4)
    for k in range(int((garden[2] - garden[0]) / .8) + 1):        # the garden's fence and its rows of greens
        x = garden[0] + k * .8
        c.box(x - .05, 0, garden[1] - .1, x + .05, .75, garden[1], lambda s, t, px: "e2" if s < .05 else "e1")
    c.box(garden[0], .5, garden[1] - .12, garden[2], .6, garden[1] - .08, lambda s, t, px: "e2")
    for z in (28.2, 29.6):
        for k in range(14):
            x = garden[0] + .6 + k * .85
            puff(c, (x, .22, z), .3, ("v0", "v0", "v1"), k, 1.3)
    flowers(c, [(-12, 26.5), (-1, 27.5), (2, 27)], ("r1", "white", "s2"))
    B.draw_pads(a, c, ("s0", "s1", "s2", "white", "white"))
    B.pad_rims(a, "s0", "s0")
    lit_windows(a, ["gl"])
    a.night.update(sky="1c2c58", sk2="2c4474", white="c4cce0", w0="102448", w1="1c3864")
    autofit(a, "telok")
    return a


# ------------------------------------------------------------------ Tanglyn Town
def tanglyn_town():
    """Tanglyn Town in the south of Tiksi: dry sand, ochre trees, a blue-roofed stone house on the left, and on
    the right the Mural Hall, white and columned at the top of its grand stair on the rock terrace, the sea
    beyond. Map: data/maps/TanglynTown."""
    a = BArt(dict(sky="a4c4e4", sk2="dce4e4", white="fffcf0",
                  s0="c0a06c", s1="d8bc84", s2="ecd4a0", s3="f8e8c0",
                  r0="6c4440", r1="905c50", r2="b47c64", r3="d4a080",
                  o0="7c6428", o1="b08c34", o2="d8b450",
                  q0="a8a8a8", q1="d0d0cc", m0="b4b8c0", m1="dcdee0",
                  d0="384c7c", d1="5070a8", d2="7c98c8",
                  w0="4070b4", w1="70a0d8", gl="6c9cd0", k="54586c", t0="5c4c3c"))
    hz = 26
    a.bands([(0, "sky"), (17, "sk2")])
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)

    def ground(x, z, px):
        if x > 40 and z > 60:
            return None
        if foot_shadow([(-20, 27, -12, 32)], x, z):
            return "s0"
        n = fbm(x / 2.4, z / 2.4, 4)
        return "s3" if n > .66 else "s2" if n > .3 else "s1"
    c.ground(0, ground, 200)
    water(a, c, hz, ("w0", "w1", "white"), {"white": "w1", "sk2": "w1"}, .8, 4)
    # the rock terrace across the back, the hall on it at the right
    hx, hz0, Y = 23, 40, 2.6
    lip = lambda x: 33 + .5 * math.sin(x / 2.4)
    top = lambda x, z: 2.6
    R3.render(c, R3.wall(lip, top), ["r0", "r0", "r1", "r1", "r2", "r3"], (2.2, 1.4, 2.2), 6, (-.6, .6, -.5), .3,
              lambda x, y, z, lit: "s2" if lit else "s1", .5, .3, far=90, near=20, rows=(0, 60), floor=-2, ambient=.1)

    def hallf(s, t, px):
        if t > 4.6:
            return "m1" if t < 5.2 else "d1"
        if abs(t - 2.5) < .22:
            return "m0"
        if (s % 1.6) < .42:
            return "white"                                         # the columns
        if 3.0 < t < 4.2 or .6 < t < 2.0:
            return "gl" if (s % 1.6) < 1.2 else "m0"
        return "m1"
    c.box(hx - 6.2, Y, hz0, hx + 6.2, Y + 5.2, hz0 + 7, hallf, lambda s, t, px: "m0", lambda s, t, px: "m0", None)
    hiproof(c, hx, hz0, 12.4, 7, Y + 5.15, 2.2, tiles_paint(("d0", "d1", "d2")), tiles_paint(("d0", "d0", "d1"), lit=False), .5)
    for k in range(6):                                            # the grand stair down the front of the terrace
        y1, z0 = Y * (6 - k) / 6, lip(hx) - .2 - 1.0 * (k + 1)
        c.box(hx - 2.4, 0, z0, hx + 2.4, y1, z0 + 1.0, lambda s, t, px, y1=y1: "white" if t > y1 - px * 1.2 else "q1", lambda s, t, px: "q0",
              lambda s, t, px: "q0", lambda s, t, px: "white")
    # the ochre trees of Tiksi's south
    for x, z, h, sd in ((-26, 38, 6.5, 2), (-6, 42, 6, 3), (-2, 44, 6.5, 4), (8, 45, 6, 5), (12, 40, 6.5, 6), (-34, 30, 7, 7)):
        tree(c, x, z, h, ("o0", "o1", "o2"), ("t0", "t0", "r1"), sd, top(x, z) if z > lip(x) else 0, "tall")
    # a blue-roofed stone house on the left
    lw = glass("gl", "white")
    house(c, -16, 27, 8, 5, 3.2, facade("q1", (), [(0, 0, "q0")]), "q0", ("d0", "d1", "d2"), 1.8, rects=[(1.2, 0, 2.2, 2.0, "t0")] + windows(3, 7.6, 2, 1.0, 2.4, lw))
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    lit_windows(a, ["gl"])
    a.night.update(sky="1c2448", sk2="2c3858", white="c8c8d8", w0="102448", w1="1c3864")
    autofit(a, "tanglyn")
    return a


# ------------------------------------------------------------------ Pinestamp Town
def pinestamp_town():
    """Pinestamp's village green and its farmland: the green where the market stalls stand under their blue
    awnings, a power line along the lane, the fenced allotments with their rows of greens and a turf-roofed
    log cabin on the right and, far off over the woods, the rice terraces' cliff with its falls.
    Maps: data/maps/PinestampTown, PinestampAllotments, PinestampTerraces, PinestampRanch."""
    a = BArt(dict(sky="80b8ec", sk2="b8dcf6", white="fffcf0",
                  g0="2c6c48", g1="3c8c50", g2="64ac5c", g3="94cc74",
                  s0="c4a070", s1="dcbc88", s2="ecd4a0",
                  n0="5c3c30", n1="8c5c40", n2="b8845c",
                  v0="3c7c3c", v1="68a848", v2="a0cc68",
                  b0="38609c", b1="5888c8", r1="d05040", y="f0a840",
                  r0="7c6860", rm="9c887c", r2="bca898", w1="9cc4e8", k="5c5c68", gl="78a8d8"))
    hz = 22
    a.bands([(0, "sky"), (12, "sk2")])
    cumulus(a, sx(70), 13, 30, 9, ["sk2", "white", "white"], 7)
    c = B.cam(a, 4.5, hz)
    pe, pp = B.pads(c)
    lane = lambda x, z: abs(z - 30 - .4 * math.sin(x / 6)) < 1.5 or (abs(x + 5.5 - .1 * z) < 1.6 and z < 30)
    plots = [(1, 34, 10, 44), (12, 34, 21, 44), (3, 46.5, 21, 52)]

    def ground(x, z, px):
        for p in plots:
            if in_rect(x, z, p):
                return "n1" if (z - p[1]) % 1.1 < .5 else "n0"
        if foot_shadow([(23, 36, 31, 41)], x, z):
            return "g1"
        if lane(x, z):
            return "s2" if fbm(x / 2, z / 2, 3) > .55 else "s1"
        n = fbm(x / 3.6, z / 3.6, 5)
        return "g3" if n > .66 else "g2"
    c.ground(0, ground, 200)
    # the terraces' cliff far off on the right, the falls down its face
    cl = lambda x: 92 + 2 * math.sin(x / 5)
    R3.render(c, R3.wall(cl, lambda x, z: 13 + .8 * math.sin(x / 3.1) - max(0, 22 - x) * .9), ["r0", "r0", "rm", "rm", "r2", "r2"], (4, 3, 4), 4,
              (-.6, .6, -.5), .3, lambda x, y, z, lit: "v1" if lit else "v0", .5, .3, far=140, near=60, rows=(0, 40), floor=-2, ambient=.1)
    for k, x in enumerate((30, 37, 44, 52)):
        X0, Y0, _ = c.to((x, 12.4, cl(x) - .6))
        X1, Y1, _ = c.to((x, 0, cl(x) - .6))
        for y in range(int(Y0), int(Y1)):
            if c.z[y][int(X0)] > 80:
                a.set(X0, y, "white" if (y + k) % 3 else "w1")
    treeline(c, -70, 18, 58, 68, 60, ("g0", "g1", "g2"), ("n0", "n0", "n1"), 5, (6, 8.5))
    treeline(c, 18, 90, 60, 70, 40, ("g0", "g1", "g2"), ("n0", "n0", "n1"), 6, (4, 5.5))

    # the market stalls on the green: blue awnings over trestles of fruit
    for k in range(4):
        x0 = -16 + k * 3.4
        z0 = 25
        for px_ in (x0 + .15, x0 + 3.05):
            c.tube((px_, 0, z0), (px_, 2.3, z0), .06, .06, ("k", "k", "white"))
        aw = lambda s, t, px: "b1" if int(s / .5) % 2 else "white"
        poly3(c, [(x0, 2.3, z0 - .4), (x0 + 3.2, 2.3, z0 - .4), (x0 + 3.2, 2.9, z0 + 1.2), (x0, 2.9, z0 + 1.2)], aw)
        poly3(c, [(x0, 2.3, z0 - .4), (x0 + 3.2, 2.3, z0 - .4), (x0 + 3.2, 1.95, z0 - .42), (x0, 1.95, z0 - .42)],
              lambda s, t, px: "b0" if int(s / .5) % 2 else "b1")
        c.box(x0 + .3, 0, z0 + .2, x0 + 2.9, .85, z0 + 1.0, lambda s, t, px: "n1" if t < .7 else "n2", None, None, None)
        for j in range(6):
            c.sphere((x0 + .6 + j * .38, .98, z0 + .45), .17, ("r1", "r1", "y") if (j + k) % 2 else ("y", "y", "white"))
    for x in (-13.5, -7):                                         # benches
        c.box(x - 1, .45, 21.5, x + 1, .55, 22, lambda s, t, px: "n2", None, lambda s, t, px: "n1", lambda s, t, px: "n2")
        c.box(x - 1, .55, 22, x + 1, 1.0, 22.1, lambda s, t, px: "n1")

    # a log cabin with a turf roof on the right, past the allotments
    logs = lambda s, t, px: "n0" if (t % .42) < max(.1, px) else "n2" if (t % .42) > .3 else "n1"
    c.box(23, 0, 36, 31, 2.9, 41, facade(logs, [(5.0, 0, 6.0, 1.9, "n0")] + windows(.6, 4.4, 2, 1.0, 2.2, glass("gl", "n2"))), lambda s, t, px: "n0" if (t % .42) < px else "n1",
          lambda s, t, px: "n0" if (t % .42) < px else "n1", None)
    gable(c, 22.6, 36, 31.4, 41, 2.85, 0, 1.6, logs, lambda s, t, px: "n0" if (t % .42) < px else "n1",
          lambda s, t, px: "v2" if t < .25 else "v1" if noise(s * 2, t * 2, 4) > .4 else "v0", .45)

    # the allotments: low fences round two plots, rows of greens
    for p in plots:
        for k in range(int((p[2] - p[0]) / .8) + 1):
            x = p[0] + k * .8
            c.box(x - .05, 0, p[1] - .1, x + .05, .8, p[1], lambda s, t, px: "n2" if s < .05 else "n1")
        c.box(p[0], .55, p[1] - .12, p[2], .65, p[1] - .08, lambda s, t, px: "n2")
        for zr in [p[1] + .8 + 1.1 * i for i in range(int((p[3] - p[1]) / 1.1))]:
            for k in range(int((p[2] - p[0]) / .9)):
                puff(c, (p[0] + .5 + k * .9, .28, zr), .38, ("v0", "v1", "v2"), k + int(zr * 3), 1.3)
    # the power line down the lane
    poles = [(-10.5, 17), (-13, 34), (-15, 52)]
    for x, z in poles:
        c.tube((x, 0, z), (x, 5.2, z), .12, .1, ("n0", "n0", "n1"))
        c.box(x - 1, 4.7, z - .05, x + 1, 4.85, z + .05, lambda s, t, px: "n0")
    for (x0, z0), (x1, z1) in zip(poles, poles[1:]):
        for sgn in (-1, 1):
            pts = []
            for k in range(25):
                t = k / 24
                pts.append((x0 + (x1 - x0) * t + sgn * .9, 4.85 - .9 * math.sin(math.pi * t), z0 + (z1 - z0) * t))
            c.path(pts, "k")
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "g3"))
    B.pad_rims(a, "g0", "n0")
    lit_windows(a, ["gl"])
    a.night.update(sky="1c2c58", sk2="2c4474", white="c4cce0", w1="5c7cb0")
    autofit(a, "pinestamp")
    return a


# ------------------------------------------------------------------ Furong Village
def furong_village():
    """Furong Village on Tiksi's south coast: hot pale sky, sand, ochre trees, two blue-roofed stone houses and the
    Pokemon Center on the left, the wooden pier out over the sea on the right and the big red rock standing off
    the shore. Map: data/maps/FurongVillage."""
    a = BArt(dict(sky="a8c8e4", sk2="e4e4dc", white="fffcf0",
                  s0="c4a06c", s1="dcbc84", s2="ecd4a0", s3="f8e8c4",
                  w0="3c70b0", w1="5c94d0", w2="98c4e8",
                  k0="6c4440", k1="945c50", k2="bc8470",
                  o0="7c6428", o1="b08c34", o2="d8b450",
                  q0="a8a8a8", q1="d4d4d0", d0="384c7c", d1="5070a8", d2="7c98c8",
                  t0="6c5040", t1="9c7454", gl="6c9cd0", r1="c84c40", r2="e88068", k="54586c"))
    hz = 26
    a.bands([(0, "sky"), (17, "sk2")])
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    shore = lambda x: 31 + .8 * math.sin(x / 3.4) + .4 * noise(x / 2, 1, 4) + max(0, -x - 6) * 2.2

    def ground(x, z, px):
        e = shore(x) - z
        if e < 0:
            return None
        if e < .5 and noise(x * 1.3, z, 4) > .35:
            return "white"
        if e < 1.5:
            return "s0" if noise(x * 1.4, z, 9) > .5 else "s1"
        if foot_shadow([(-19, 31, -11, 36), (-31, 39, -23, 44)], x, z):
            return "s0"
        n = fbm(x / 2.4, z / 2.4, 4)
        return "s3" if n > .66 else "s2" if n > .3 else "s1"
    c.ground(0, ground, 200)
    for k in range(28):                                           # ochre trees behind the village, on the left
        x, z = -70 + 60 * _h(k, 1, 6), 46 + 14 * _h(k, 2, 6)
        tree(c, x, z, 5.5 + 2 * _h(k, 3, 6), ("o0", "o1", "o2"), ("t0", "t0", "t1"), k, 0, "tall")
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "k2": "w1"}, .76, 8)
    for y in range(hz, hz + 2):
        for x in range(W):
            if c.z[y][x] > 1e8 or a.get(x, y) in ("w0", "w1"):
                a.set(x, y, "w2" if (x + y) % 3 else "w1")
    foam(c, [(x, shore(x) + .3, 1.8) for x in range(-6, 60, 4)], ("white", "w2"), 2)
    # the big red rock off the shore, on the right
    rk = R3.union(R3.ball(31, 1.2, 52, 3.6, 4.4, 3.2), R3.ball(28.5, .4, 51, 2.2, 2.4, 2.0))
    R3.render(c, rk, ["k0", "k0", "k1", "k1", "k2", "k2"], (1.6, 1.2, 1.6), 5, (-.6, .6, -.5), .25, far=200, near=10, small=.2, ambient=.08, shadows=False)
    foam(c, [(30, 49, 3.4), (27, 48.6, 2)], ("white", "w2"), 6)
    # the pier out along the shore to the right
    for k in range(20):
        x0 = 9 + k * 1.3
        c.box(x0, .5, 32.5, x0 + 1.25, .7, 35.5, lambda s, t, px: "t0", None, lambda s, t, px: "t0", lambda s, t, px: "t1" if s > .12 else "t0")
        if k % 2 == 0:
            c.tube((x0, -.6, 32.6), (x0, 1.1, 32.6), .1, .1, ("t0", "t0", "t1"))
    # the village on the left: two stone houses with blue roofs and the Pokemon Center
    lw = glass("gl", "white")
    house(c, -15, 31, 8, 5, 3.1, "q1", "q0", ("d0", "d1", "d2"), 1.9, rects=[(1.2, 0, 2.2, 2.0, "t0")] + windows(3, 7.6, 2, 1.0, 2.3, lw))
    center(c, -27, 39, ("k0", "r1", "r2"), "white", "q1", "gl", "white", "d0")
    for x, z, h, sd in ((-8, 36, 6, 11), (-35, 30, 6.5, 12)):
        tree(c, x, z, h, ("o0", "o1", "o2"), ("t0", "t0", "t1"), sd, 0, "tall")
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    lit_windows(a, ["gl"])
    a.night.update(sky="1c2448", sk2="2c3858", white="c8c8d8", w0="102448", w1="1c3864", w2="34548c")
    autofit(a, "furong")
    return a


# ------------------------------------------------------------------ Challenger Gate
def challenger_gate():
    """Challenger Gate, the last town before the League: open grass and the cobbled road, on the right the rock
    outcrop with the dark mouth of Challenger's Trail and a purple-roofed house beside it, the mountains behind.
    Map: data/maps/ChallengerGate."""
    a = BArt(dict(sky="7cb4ec", sk2="b4d8f6", white="ffffff",
                  g0="2c6c48", g1="3c8c50", g2="64ac5c", g3="94cc74",
                  p0="a4a4b0", p1="c4c4cc", p2="dcdce0",
                  r0="6c4c48", r1="946858", r2="b88c70", r3="d8b08c",
                  m0="7c8cb0", m1="a0b0cc", m2="c8d4e4",
                  q0="b08c64", q1="d8b47c", u0="584c7c", u1="7c6ca4", u2="a494c4",
                  t0="5c4c3c", gl="78a8d8", k="2c2830", r5="c05048"))
    hz = 26
    a.bands([(0, "sky"), (14, "sk2")])
    cumulus(a, sx(60), 13, 26, 5, ["sk2", "white", "white"], 3)
    far_peaks = [(-18, 30, 7, 3.6, 6, 2), (10, 34, 8, 4.6, 6, 5), (34, 30, 6, 3.2, 6, 8)]
    from scenes_v1 import far_range
    far_range(a, hz - 1, ["m0", "m1", "m2", "white"], far_peaks, cam=1.4)
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    road = lambda x, z: abs(x - 2 - .15 * z) < 2.4 or abs(z - 22 - .5 * math.sin(x / 4)) < 2.2

    def ground(x, z, px):
        if foot_shadow([(26.6, 42, 33.1, 46.5)], x, z):
            return "g1"
        if road(x, z):
            return cobble(x, z, px, ("p1", "p2", "p2"), .7)
        n = fbm(x / 2.2, z / 2.2, 5)
        return "g3" if n > .64 else "g2"
    c.ground(0, ground, 200)
    # the outcrop on the right, the trail's mouth in its face
    ox, oz = 18.5, 36
    rk = R3.union(R3.ball(ox, 1.0, oz + 2, 6.0, 5.4, 3.4), R3.ball(ox + 3.2, .6, oz + 3, 2.6, 3.6, 2.6), R3.ball(ox - 4.5, .2, oz + 3.4, 3.6, 3.2, 2.6))
    R3.render(c, rk, ["r0", "r0", "r1", "r1", "r2", "r3"], (1.6, 1.1, 1.6), 3, (-.6, .6, -.5), .3, lambda x, y, z, lit: "g2" if lit else "g1", .55, .3,
              far=200, near=10, ambient=.1, shadows=False)
    mx, my, mz = ox, 0, oz - 1.0
    X, Y, Z = c.to((mx, my, mz))
    rw, rh = 2.1 * c.f / Z, 2.7 * c.f / Z
    for y in range(int(Y - rh) - 1, int(Y) + 1):
        for x in range(int(X - rw) - 1, int(X + rw) + 2):
            u, v = (x + .5 - X) / rw, (Y - y - .5) / rh
            d = u * u + max(0, v - .35) ** 2 / .42
            if v >= 0 and d < 1 and a.get(x, y) in ("r0", "r1", "r2", "r3", "g1", "g2"):
                a.set(x, y, "k" if d < .7 or v < .2 else "r0")
    treeline(c, -60, 70, 46, 58, 70, ("g0", "g1", "g2"), ("t0", "t0", "r1"), 31, (6, 8.5))
    for x, z, h, sd in ((11, 42, 6.5, 3), (-30, 30, 7, 4), (-6, 40, 6, 5)):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("t0", "t0", "r1"), sd, 0, "tall")
    lw = glass("gl", "white")
    house(c, 29.85, 42, 6.5, 4.5, 3.1, "q1", "q0", ("u0", "u1", "u2"), 1.8, rects=[(4.5, 0, 5.5, 2.0, "r5")] + windows(.4, 3.9, 1, 1.0, 2.3, lw))
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "g3"))
    B.pad_rims(a, "g0", "t0")
    lit_windows(a, ["gl"])
    a.night.update(sky="1c2c58", sk2="2c4474", white="c4cce0", k="1c1820")
    autofit(a, "challenger_gate")
    return a


# ------------------------------------------------------------------ Abandoned House
def abandoned_house():
    """The abandoned house in the fog: the broken flagstone path through the weeds, the grey mansion with its dark,
    broken windows up on its walled terrace, trees standing in the mist (one window lights at night).
    Map: data/maps/AbandonedHouse."""
    a = BArt(dict(s1="a49cbc", s2="c4bcd4", haze="dcdce8", white="f4f4f8",
                  k0="44445c", k1="64647c", w1="948ca4", w2="bcbcc4", w3="dcdccc",
                  st="949c74", g0="3c5c5c", g1="5c8c6c", g2="8cb47c", g3="b0cc94",
                  e0="8c8494", e1="aca4b4", e2="cccad4", lamp="3c3c54"))
    hz = 26
    a.bands([(0, "s1"), (12, "s2"), (22, "haze")])
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    path = lambda x, z: abs(x - 4 - .25 * z + 1.2 * math.sin(z / 4)) < 3.2 or (17 < z < 27 and -3 < x < 18)

    def ground(x, z, px):
        if path(x, z):
            sz = .95
            if px < .22 and ((z / sz) % 1 < px * 1.1 / sz or (x / sz + int(z / sz) % 2 * .5) % 1 < px * 1.1 / sz):
                return "e0"
            q = _h(int(x / sz + int(z / sz) % 2 * .5), int(z / sz), 4)
            return "g1" if q > .9 else "st" if q > .8 else "e2" if q > .45 else "e1"
        n = fbm(x / 2, z / 2, 6)
        return "g2" if n > .6 else "g1" if n > .4 else "g0"
    c.ground(0, ground, 200)
    # the walled terrace and the house on it, up on the right
    lip = lambda x: 31.5 + .3 * math.sin(x / 3)
    T = 2.4

    def kerb(s, t, px):
        if t > T - .14:
            return "white"
        if (t % .5) < px or (s + int(t / .5) * .45) % .9 < px:
            return "e0"
        return "st" if noise(s * 2, t * 3, 5) > .74 else "w2"
    c.box(-40, 0, 31.5, 50, T, 70, kerb, None, None, lambda x, z, px: "g1" if noise(x, z, 3) > .5 else "g0")
    for k in range(6):                                            # steps up the terrace
        y0 = T * k / 6
        c.box(1.5, y0, 31.5 - 2.2 + k * .36, 6.5, y0 + T / 6, 31.6, lambda s, t, px: "e0", None, lambda s, t, px: "k1", lambda s, t, px: "e2")
    hx0, hx1, hz0, HH = 12, 26, 38, 6.6

    def wall(w, shade):
        def p(s, t, px):
            u = HH - t
            stain = noise(s / .5, u / 2.6, 21 + int(w)) - .05 * u
            if u < .3:
                return "white" if not shade else "w2"
            if abs(t - 3.3) < .12:
                return "w1" if not shade else "k1"
            for y0 in (.9, 4.1):
                k_ = (s % 2.0) - 1.0
                if abs(k_) < .42 and y0 < t < y0 + 1.6:
                    if shade:
                        return "k0"
                    hole = _h(int(s / 2), int(y0), 7) > .6
                    if int(s / 2) == 4 and y0 > 2:
                        return "lamp"
                    return "k0" if hole or (k_ + (t - y0) * .6) % .9 > .3 else "k1"
            if stain > .68 and not shade:
                return "st"
            return ("w3" if t > .4 else "w2") if not shade else "w1"
        return p
    c.box(hx0, T, hz0, hx1, T + HH, hz0 + 7, wall(14, False), wall(7, True), wall(7, True), None)
    c.box(hx0 - .15, T + HH, hz0 - .15, hx1 + .15, T + HH + .35, hz0 + 7.2, lambda s, t, px: "white" if t > .15 else "w2", None, lambda s, t, px: "w2",
          lambda s, t, px: "w2")
    c.box(hx0 + 5, T, hz0 - .8, hx0 + 9, T + 2.6, hz0, lambda s, t, px: "k0" if .6 < s < 3.4 and t < 2.3 else "w3", None, lambda s, t, px: "w1", lambda s, t, px: "w2")
    for k in range(40):                                           # trees in the mist
        x, z = -60 + 120 * _h(k, 1, 8), 46 + 20 * _h(k, 2, 8)
        if hx0 - 3 < x < hx1 + 3:
            continue
        far = z > 54
        tree(c, x, z, 6 + 2.5 * _h(k, 3, 8), ("e1", "e1", "e2") if far else ("g0", "g1", "g2"), ("k1", "k1", "w1") if far else ("k0", "k0", "k1"), k, T, "tall")
    for x, z, h, sd in ((-24, 26, 7.5, 3), (-32, 34, 8, 4), (30, 30, 7, 5), (-14, 33, 6.5, 6)):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("k0", "k0", "k1"), sd, T if z > 31.5 else 0, "tall")
    # weeds along the path's edges
    for x, z, sd in ((-6, 14, 2), (11, 12, 3), (-9, 20, 4), (15, 18.5, 5)):
        X, Y, Z = c.to((x, 0, z))
        blades(a, X - 5, X + 6, Y - 1, 8 + 20 / Z, lambda q, X=X: (q - X) / 7, ["g0", "g1", "g2"], sd, 10, 1.4)
    B.draw_pads(a, c, ("e0", "e1", "e2", "w3", "white"))
    B.pad_rims(a, "e0", "k1")
    keep = keep_pads(a)
    for y in range(4, 40):                                        # the fog lying among the far trees
        for x in range(W):
            v = noise(x / 46 + y * .01, y / 9, 3) * .75 + noise(x / 16, y / 6, 4) * .25 + (y - 22) * .012
            if c.z[y][x] > 45 and (v > .58 or (v > .54 and (x + y) % 2)):
                a.set(x, y, "haze")
    put_back(a, keep)
    a.night.update(s1="1c1c38", s2="2c2c48", haze="48485c", lamp="f0d890")
    autofit(a, "abandoned_house")
    return a


PLACES = [("tt_changu_city", "Changu City", changu_city), ("tt_corral_city", "Corral City", corral_city),
          ("tt_juran_city", "Juran City", juran_city), ("tt_moongrove_city", "Moongrove City", moongrove_city),
          ("tt_timah_city", "Timah City", timah_city), ("tt_tosa_port", "Tosa Port", tosa_port),
          ("tt_wavebreak_town", "Wavebreak Town", wavebreak_town), ("tt_telok_town", "Telok Town", telok_town),
          ("tt_tanglyn_town", "Tanglyn Town", tanglyn_town), ("tt_pinestamp_town", "Pinestamp Town", pinestamp_town),
          ("tt_furong_village", "Furong Village", furong_village), ("tt_challenger_gate", "Challenger Gate", challenger_gate),
          ("tt_abandoned_house", "Abandoned House", abandoned_house)]

WHERE = dict(tt_changu_city=["MAPSEC_CHANGU_CITY"], tt_corral_city=["MAPSEC_CORRAL_CITY"], tt_juran_city=["MAPSEC_JURAN_CITY"],
             tt_moongrove_city=["MAPSEC_MOONGROVE_CITY"], tt_timah_city=["MAPSEC_TIMAH_CITY"], tt_tosa_port=["MAPSEC_TOSA_PORT"],
             tt_wavebreak_town=["MAPSEC_WAVEBREAK_TOWN"], tt_telok_town=["MAPSEC_OLDALE_TOWN"], tt_tanglyn_town=["MAPSEC_TANGLYN_TOWN"],
             tt_pinestamp_town=["MAPSEC_PINESTAMP_TOWN"], tt_furong_village=["MAPSEC_FURONG_VILLAGE"],
             tt_challenger_gate=["MAPSEC_CHALLENGER_GATE"], tt_abandoned_house=["MAP_ABANDONED_HOUSE"])
