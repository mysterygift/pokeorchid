"""Routes carved out of woodland and rock, rather than trees put on a lawn. Read only.

Everything is wood or cliff until it is opened. A way is a curve through points, each with its own width; sections are where ways swell. Land
at another height is a wandering outline (climb.py makes its faces and corners), and the only ways between heights are the steps.
"""
from wild import *
import math


def curve(pts, closed=False, step=.2):
    """a smooth line through the points; every number after x and y (a width) is eased along with them"""
    n = len(pts); o = []; P = lambda i: pts[i % n] if closed else pts[min(max(i, 0), n - 1)]
    for i in range(n if closed else n - 1):
        a, b, c, d = P(i - 1), P(i), P(i + 1), P(i + 2); k = max(2, int(math.dist(b[:2], c[:2]) / step))
        for j in range(k):
            t = j / k; o.append(tuple(.5 * (2 * q + (r - p) * t + (2 * p - 5 * q + 4 * r - s) * t * t + (3 * q - p - 3 * r + s) * t ** 3) for p, q, r, s in zip(a, b, c, d)))
    return o + ([] if closed else [tuple(map(float, pts[-1]))])


def pad(n, h, x0, y0, x1, y1): return n, h, [(x0, y0), (x1, y0), (x1, y1), (x0, y1)]              # a straight bit of brink, for steps or a waterfall


class Land(Wild):
    def __init__(s, *a, **k): super().__init__(*a, **k); s.K = s.rnd.random() * 99; s.room = set(); s.raw = {}; s.z = {}; s.held = set()
    def nz(s, x, y, f=1.0): return (math.sin(x * .31 * f + s.K) * math.cos(y * .27 * f - s.K) + .6 * math.sin(x * .63 * f - y * .51 * f + 2 * s.K) + .4 * math.sin(x * 1.1 * f + y * .9 * f - s.K)) / 1.6
    def outline(s, pts, wob=1.2):
        c = curve(pts, True); return [(x + wob * s.nz(x, y, 1.6), y + wob * s.nz(y + 40, x, 1.6)) for x, y in c]
    def ground(s, terraces, bare=()):
        """[(name, height, points)]: grassy on top, except those named in bare"""
        t = s.rock([(n, h, s.outline(p) if len(p) > 4 else p) for n, h, p in terraces])
        for n in {n for n, _, _ in terraces} - set(bare): t.turf(n)
        return t
    def steps(s, x, y, reach=9):
        """stone stairs on the nearest straight piece of face; gives back the square above and the square below"""
        best = []
        for b in range(1, s.H):
            for a in range(1, s.W - 2):
                d = abs(a - x) + abs(b - y)
                if d > reach or not all(s.g[b][a + i] in (0x079, 0x07C) for i in (-1, 0, 1, 2)): continue
                e = b
                while e + 1 < s.H and s.g[e + 1][a] in (0x079, 0x07C) and s.g[e + 1][a + 1] in (0x079, 0x07C): e += 1
                if e + 1 < s.H and all(not s.solid[e + 1][a + i] and not s.solid[b - 1][a + i] and s.L[b - 1][a + i] > s.L[e + 1][a + i] for i in (0, 1)): best.append((d, a, b, e))
        if not best: s.err.append(('no face for stairs near', x, y)); return (x, y - 2), (x, y + 2)
        _, a, b, e = min(best)
        for q in range(b, e + 1): s.put(a, q, 0x0AF, 0); s.put(a + 1, q, 0x0CF, 0)
        s.room |= {(a + i, q) for i in range(-1, 3) for q in range(b - 3, e + 4)}; return (a, b - 2), (a, e + 1)
    # ---- shapes ----
    def swath(s, pts, wob=.35):
        o = set()
        for x, y, r in curve(pts):
            r = max(1.3, r * (1 + wob * s.nz(x * 1.3, y * 1.3, 1.5))); R_ = int(r) + 1
            for b in range(int(y) - R_, int(y) + R_ + 1):
                for a in range(int(x) - R_, int(x) + R_ + 1):
                    if (a + .5 - x - .5) ** 2 + (b - y) ** 2 <= r * r and 0 <= a < s.W and 0 <= b < s.H: o.add((a, b))
        return o
    def blob(s, x, y, rx, ry, wob=.3): return {(a, b) for b in range(max(0, int(y - ry * 1.6)), min(s.H, int(y + ry * 1.6) + 2)) for a in range(max(0, int(x - rx * 1.6)), min(s.W, int(x + rx * 1.6) + 2)) if math.hypot((a - x) / rx, (b - y) / ry) < 1 + wob * s.nz(a * 1.4, b * 1.4, 1.7)}
    exits = ()                                                               # squares round which the map's edge is open: (x, y, how far)
    def open(s, *ways):
        c = set().union(*(s.swath(w) for w in ways))
        s.room |= {(x, y) for x, y in c if 4 <= x < s.W - 4 and 4 <= y < s.H - 4 or any(abs(x - a) <= r and abs(y - b) <= max(r, 4) if b in (0, s.H - 1) else abs(y - b) <= r and abs(x - a) <= max(r, 4) for a, b, r in s.exits)}
    def water(s, *shapes):
        c = set().union(*(s.swath(w) if isinstance(w[0], (tuple, list)) else s.blob(*w) for w in shapes)); c = {q for q in s.smooth(c, 0, 3) if s.g[q[1]][q[0]] == G and (q in s.held or not any(s.g[min(max(q[1] + j, 0), s.H - 1)][min(max(q[0] + i, 0), s.W - 1)] in STONE for i in (-1, 0, 1) for j in (-2, -1, 0, 1)))}
        c = s.smooth(c, 0, 3)
        for q in c: s.put(*q, WATER, 1); s.wet.add(q)
        s.room |= {(x + i, y + j) for x, y in c for i in (-1, 0, 1) for j in (-2, -1, 0, 1)}; return c
    def trail(s, *lines, kind='sand', w=2):
        """a path as a brush leaves it, w squares wide; it stops at rock and water"""
        c = set()
        for l in lines:
            for q in curve(l): x, y = round(q[0]), round(q[1]); c |= {(x + i, y + j) for i in range(w) for j in range(w)}
        c = {q for q in c if 0 <= q[0] < s.W and 0 <= q[1] < s.H and s.g[q[1]][q[0]] == G and q not in s.way}
        on = lambda q: q in c or not (0 <= q[0] < s.W and 0 <= q[1] < s.H)
        for _ in range(4): c = {(x, y) for x, y in c if any(all(on((x + i - a, y + j - b)) for i in (0, 1) for j in (0, 1)) for a in (0, 1) for b in (0, 1))}
        if kind == 'pave':
            for x, y in c: s.put(x, y, PAVE[(0 if on((x - 1, y)) else -1) or (0 if on((x + 1, y)) else 1), (0 if on((x, y - 1)) else -1) or (0 if on((x, y + 1)) else 1)], 0)
        else: s.patch(c, kind)
        s.way |= c; s.room |= {(x + i, y + j) for x, y in c for i in (-1, 0, 1) for j in (-1, 0, 1)}; return c
    def tall(s, *blobs): s.grass_raw(set().union(*(s.blob(*b) for b in blobs)), TALL)
    def bloom(s, *blobs): s.grass_raw({q for b in blobs for q in s.blob(*b) if (q[0] * 5 + q[1] * 3) % 7}, FLOW)
    def grass_raw(s, c, v):
        for x, y in c:
            if s.g[y][x] == G and (x, y) not in s.wood and (x, y) not in s.way and (x, y) in s.room: s.put(x, y, v, 0)
    def forest(s, thin=.05):
        """trees wherever nothing was opened. Rows start where the land lets them, so they don't line up; only the outermost ones keep step with the border"""
        shut = {(x, y) for y in range(s.H) for x in range(s.W) if (x, y) not in s.room and s.g[y][x] == G and (x, y) not in s.way}
        def grow(x, y):
            k = {(x + a, y + b) for a in (0, 1) for b in (0, 1)}
            if not {q for q in k if q[1] < s.H} <= shut or not s.can(x, y) or ((x, y - 1) in s.wood) != ((x + 1, y - 1) in s.wood): return 0
            s.tree((x, y)); s.wood.update(k); return 1
        for x in range(0, s.W, 2): grow(x, 0); grow(x, s.H - 2)
        for y in range(2, s.H - 2, 2): grow(0, y); grow(s.W - 2, y)
        for y in range(1, s.H - 2):
            x = 1; run = False
            while x < s.W - 1:
                if not run and s.rnd.random() < .5: x += 1
                if grow(x, y): run = True; x += 2; x += s.rnd.random() < thin
                else: run = False; x += 1
        for x, y in sorted(shut - s.wood):                                   # what is left between trees: a bush here and there
            if s.g[y][x] == G and s.rnd.random() < .10 and not s.near_tip(x, y): s.put(x, y, (0x0F2, 0x0F3, 0x0F5)[(x * 3 + y) % 3], 1)
    def near_tip(s, x, y): return any((x - i, y + 1) in s.T for i in (0, 1))
    def solids(s, *pts):
        for x, y in pts:
            if s.g[y][x] == G and (x, y) in s.room: s.put(x, y, 0x0E0, 1)
            elif s.g[y][x] == 0x071: s.put(x, y, 0x0E1, 1)
    def lamps(s, *pts):
        """on a paved square of its own beside the path; (x, y, which column the post stands in)"""
        for x, y, r in pts:
            for i in (0, 1):
                for j in (0, 1): s.put(x + i, y + j, 0x211 if s.g[y + j][x + i] == G else s.g[y + j][x + i], 0); s.way.add((x + i, y + j)); s.room.add((x + i, y + j))
            s.put(x + r, y, s.p('lamp', 0x2ED), 1); s.put(x + r, y + 1, s.p('lamp', 0x302), 1)
    def fall(s, x, reach=8, w=4):
        """a waterfall down the nearest face w wide, and the squares of water under it; gives back the row it lands on"""
        for d in sorted(range(-reach, reach + 1), key=abs):
            for b in range(2, s.H - 4):
                c = range(x + d, x + d + w)
                if min(c) < 1 or max(c) > s.W - 2 or not all(s.g[b][a] in (0x079, 0x07C) for a in (min(c) - 1, *c, max(c) + 1)) or not all(s.L[b + 1][a] == 0 for a in c): continue
                t = b
                while all(s.g[t - 1][a] in (0x079, 0x07C) for a in c): t -= 1
                s.crag.falls(min(c), max(c), t, b)  if b > t else s.crag.falls(min(c), max(c), b, b + 1)
                for q in range(b + 1 + (b == t), b + 5):
                    for a in c: s.put(a, q, WATER, 1); s.wet.add((a, q)); s.held.add((a, q))
                return min(c), b + 4
        s.err.append(('nowhere for a waterfall', x)); return x, 10
