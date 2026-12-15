"""Corral City Gym (Marina, Water): the three layouts and the checks on them. Every Gym here is two maps of one size, the pool
hall and the sea floor under it; cell (x, y) of one lies over cell (x, y) of the other, as the engine's dive connection wants.

  surface:  #  wall or solid roof   f  floor or deck   w  water   d  dark water you can dive in   g  glass floor
  sea floor:  #  rock   .  dark floor, no surfacing   o  lit floor, B surfaces here   v  bubble vent (option C)
              s  the wreck's floor   X  the wreck's hull

    python3 dev_scripts/corral_gym/plans.py        prints every check; exits 1 if one fails
"""
import random
import sys
from collections import deque

DIRS = ((0, -1), (0, 1), (-1, 0), (1, 0))
FACE = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}


class Plan:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.top = [["#"] * w for _ in range(h)]
        self.sea = [["#"] * w for _ in range(h)]
        self.gates, self.keepers, self.divers, self.finds, self.pools = [], [], [], [], {}

    def t(self, x, y):
        return self.top[y][x] if 0 <= x < self.w and 0 <= y < self.h else "#"

    def s(self, x, y):
        return self.sea[y][x] if 0 <= x < self.w and 0 <= y < self.h else "#"

    def box(self, grid, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                grid[y][x] = c

    def patch(self, x0, y0, x1, y1):
        self.box(self.top, x0, y0, x1, y1, "d")
        self.box(self.sea, x0, y0, x1, y1, "o")

    def step(self, state, blocked):
        """every move from (layer, x, y): swim or walk one cell, dive, surface"""
        lay, x, y = state
        at = self.t if lay == 0 else self.s
        for i, j in DIRS:
            if at(x + i, y + j) not in "#X" and (lay, x + i, y + j) not in blocked:
                yield lay, x + i, y + j
        if lay == 0 and self.t(x, y) == "d" or lay == 1 and self.s(x, y) == "o":
            yield 1 - lay, x, y

    def reach(self, start, blocked=()):
        prev, q = {start: None}, deque([start])
        while q:
            p = q.popleft()
            for n in self.step(p, blocked):
                if n not in prev:
                    prev[n] = p
                    q.append(n)
        return prev

    def route(self, a, b, blocked=()):
        prev = self.reach(a, blocked)
        if b not in prev:
            return None
        out = [b]
        while prev[out[-1]]:
            out.append(prev[out[-1]])
        return out[::-1]

    def sight(self, d):
        x, y, face, n = d[:4]
        i, j = FACE[face]
        out = []
        for _ in range(n):
            x, y = x + i, y + j
            if self.s(x, y) in "#X":
                break
            out.append((1, x, y))
        return out

    def check_art(self):
        """dive water sits exactly over lit floor, and every rock wall is at least two cells thick (the tileset needs it)"""
        bad = []
        for y in range(self.h):
            for x in range(self.w):
                if (self.t(x, y) == "d") != (self.s(x, y) == "o"):
                    bad.append(("patch", x, y))
                if self.s(x, y) == "#":
                    for i, j in ((0, 1), (1, 0)):
                        if self.s(x - i, y - j) not in "#" and self.s(x + i, y + j) not in "#" and 0 < x < self.w - 1 and 0 < y < self.h - 1:
                            bad.append(("thin", x, y))
        return bad


def parked(p, d, solid, goals):
    """a beaten diver stays beside the spot where it caught you. Does it ever shut you off from a goal?"""
    cells = p.sight(d)
    for k, c in enumerate(cells):
        at = cells[k - 1] if k else (1, d[0], d[1])
        seen = p.reach(c, (solid - {(1, d[0], d[1])}) | {at})
        if not all(any(g in seen for g in gs) for gs in goals):
            return False
    return True


def say(ok, what):
    print(("  ok    " if ok else "  FAIL  ") + what)
    FAILS.append(what) if not ok else None


FAILS = []

# ------------------------------------------------------------------ A: Lost and found
A_BASINS = {                                                      # top row on the map -> sea floor, 21 cells wide
    8: """.....................
          ...XXXXXXXXXXXXXXX...
          ...XXXXXXXXXXXXXXX...
          ...XsssXssXssssssX...
          oo.XsssXssXssXsssX.oo
          oo.XsssXssXssXssss.oo
          ...ssssXssXssXsssX...
          ...XsssXssXssXsssX...
          ...XssssssXssXsssX...
          ...XXXXXXXXXXXXXXX...
          .....................""",
    21: """....................#
          .####################
          .####################
          oo##...........##.oo.
          oo##.####.ooo.###.oo.
          ####.####.ooo.###....
          ####################.
          ...#################.
          .....................""",
    32: """.....####.....####...
          .....####.....####...
          ##.######.....####...
          ##.######.....######.
          ##..#########.######.
          ##.ooo..#####..ooo...
          ##.ooo..#####..ooo...
          #####...#############
          #####.###############"""}


def plan_a():
    p = Plan(25, 45)
    p.box(p.top, 2, 2, 22, 5, "f")                                # Marina's deck, then three basins, then the lobby
    for y0, sea in A_BASINS.items():
        rows = sea.split()
        for j, r in enumerate(rows):
            assert len(r) == 21, (y0, j, len(r))
            for i, c in enumerate(r):
                p.sea[y0 + j][2 + i] = c
                p.top[y0 + j][2 + i] = "d" if c == "o" else "w"
        p.box(p.top, 11, y0, 13, y0, "f")                         # the landing by the gate in the basin's north wall
        p.top[y0 - 1][12] = p.top[y0 - 2][12] = "f"
        if y0 != 32:
            p.box(p.top, 11, y0 + len(rows) - 1, 13, y0 + len(rows) - 1, "f")
    p.box(p.top, 2, 41, 22, 44, "f")
    p.start, p.marina = (0, 12, 44), (0, 12, 3)
    p.gates = [(0, 12, 31), (0, 12, 20), (0, 12, 7)]              # where each keeper stands, in order
    p.keepers = [("Wei Jie", "Pearl"), ("Nadia", "Heart Scale"), ("Uncle Raj", "Relic Vase")]
    p.finds = [                                                   # basin, item, icon, cell
        (0, "Shoal Shell", "shoal_shell", (4, 32)), (0, "Pearl", "pearl", (21, 33)), (0, "Star Piece", "star_piece", (13, 33)),
        (0, "Nugget", "nugget", (7, 40)),
        (1, "Dragon Scale", "dragon_scale", (21, 21)), (1, "Deep Sea Scale", "deep_sea_scale", (15, 24)),
        (1, "Shoal Shell", "shoal_shell", (6, 26)), (1, "Heart Scale", "heart_scale", (2, 28)),
        (2, "Relic Crown", "relic_crown", (6, 11)), (2, "Relic Band", "relic_band", (10, 11)),
        (2, "Relic Vase", "relic_vase", (13, 16)), (2, "Relic Statue", "relic_statue", (18, 16))]
    p.divers = [(4, 28, "down", 1), (8, 11, "down", 3), (16, 16, "up", 4)]
    return p


def check_a(p):
    print("A  Lost and found")
    start = p.start
    solid = {(1, *c) for _, _, _, c in p.finds} | {(1, d[0], d[1]) for d in p.divers}   # a find is an object: you stand beside it
    for n in range(4):                                            # with the first n keepers satisfied
        shut = set(p.gates[n:])
        seen = p.reach(start, shut | solid)
        say((p.marina in seen) == (n == 3), "%d keepers satisfied: Marina %s be reached" % (n, "can" if n == 3 else "can't"))
        if n < 3:
            x, y = p.gates[n][1:]
            say((0, x, y + 1) in seen, "  keeper %d (%s) can be spoken to" % (n + 1, p.keepers[n][0]))
            for b, item, _, (fx, fy) in p.finds:
                near = any((1, fx + i, fy + j) in seen for i, j in DIRS)
                if b == n:
                    say(near, "  %s can be picked up" % item)
                elif b > n:
                    say(not near, "  %s (basin %d) is still out of reach" % (item, b + 1))
        say(all(start in p.reach(q, shut | solid) for q in list(seen)[::37]), "  the door can be reached from anywhere you can get to")
    legs, at, total, must = [], start, 0, set()
    for n in range(3):
        shut, goal = set(p.gates[n:]) | solid, next(c for b, i, _, c in p.finds if b == n and i == p.keepers[n][1])
        eyes = {c for d in p.divers[1:] for c in p.sight(d)}      # show the way that slips round the two in the wreck
        leg = min((r for r in (p.route(at, (1, goal[0] + i, goal[1] + j), shut | eyes) for i, j in DIRS) if r), key=len)
        back = p.route(leg[-1], (0, p.gates[n][1], p.gates[n][2] + 1), shut | eyes)
        legs += [leg, back]
        at = back[-1]
        for k, d in enumerate(p.divers):                          # would the keeper's find be reachable unseen by diver k?
            free = p.reach(start, shut | set(p.sight(d)))
            if not any((1, goal[0] + i, goal[1] + j) in free for i, j in DIRS):
                must.add(k)
    legs.append(p.route(at, p.marina, solid))
    print("  route %d cells, %d dives; divers you can't avoid: %s" % (
        sum(map(len, legs)), sum(a[0] == 0 and b[0] == 1 for l in legs for a, b in zip(l, l[1:])), [k + 1 for k in sorted(must)]))
    p.legs = legs
    goals = [[start]] + [[(1, x + i, y + j) for i, j in DIRS] for _, _, _, (x, y) in p.finds]
    say(all(parked(p, d, solid, goals[:1] + [g for g, f in zip(goals[1:], p.finds) if f[0] == b]) for d, b in zip(p.divers, (1, 2, 2))),
        "no beaten diver is ever left standing in the way")
    say(not p.check_art(), "walls and dive water fit the tileset %s" % p.check_art()[:6])


# ------------------------------------------------------------------ lattice mazes (B and C): corridors one cell wide, rock two
def carve(p, a, b):
    (x0, y0), (x1, y1) = sorted((a, b))
    p.box(p.sea, x0, y0, x1, y1, ".")


def tree(rng, cells, start, twin=None):
    """a random spanning tree over lattice cells three apart: every pair joined by exactly one way. twin: joined to start first"""
    seen, stack, links = {start}, [start], []
    if twin:
        seen, stack, links = {start, twin}, [start, twin], [(start, twin)]
    while stack:
        x, y = stack[-1]
        nb = [(x + i * 3, y + j * 3) for i, j in DIRS if (x + i * 3, y + j * 3) in cells and (x + i * 3, y + j * 3) not in seen]
        if not nb:
            stack.pop()
            continue
        n = rng.choice(nb)
        seen.add(n)
        links.append(((x, y), n))
        stack.append(n)
    return links


# ------------------------------------------------------------------ B: Through the glass
B_COLS = [2, 5, 8, 11, 14, 17]
B_GALS = [(33, 39), (21, 30), (9, 18)]                            # first and last corridor row of each gallery


def plan_b():
    best = None
    for seed in range(4000):
        rng = random.Random(seed)
        p = Plan(21, 44)
        p.seed = seed
        ends = [(8, 39), (rng.choice(B_COLS[:-1]), 30), (rng.choice(B_COLS[:-1]), 18), (8, 6)]   # each gallery's pool, then Marina's
        ways, sides = [], []
        for k, (y0, y1) in enumerate(B_GALS):
            cells = {(x, y) for x in B_COLS for y in range(y0, y1 + 1, 3)}
            links = tree(rng, cells, ends[k], (ends[k][0] + 3, ends[k][1]))
            for a, b in links:
                carve(p, a, b)
            out = ends[k + 1]
            x = out[0] + rng.choice((0, 3))
            p.under = getattr(p, "under", []) + [(x, out[1] + 2)]
            carve(p, (x, y0), (x, out[1]))                        # under the wall, up to the next pool
        for x, y in ends:
            p.patch(x, y, x + 3, y)
        for k, (x, y) in enumerate(ends):
            p.pools["S23M"[k]] = (x, y)
        p.start, p.marina = (0, 10, 43), (0, 10, 3)
        r = p.route((1, *ends[0]), (1, *ends[3]))
        if any(("thin" in b) for b in p.check_art()):
            continue
        # score: every gallery's way is long, and wrong turnings are many and real
        cut = [next(i for i, c in enumerate(r) if p.s(*c[1:]) == "o" and c[2] == e[1]) for e in ends]
        lens = [b - a for a, b in zip(cut, cut[1:])]
        if not (17 <= lens[0] <= 30 and 24 <= lens[1] <= 45 and 27 <= lens[2] <= 48):
            continue
        dead = [(x, y) for y in range(p.h) for x in range(p.w) if p.s(x, y) == "." and sum(p.s(x + i, y + j) != "#" for i, j in DIRS) == 1]
        onway = {c[1:] for c in r}
        dead = [d for d in dead if d not in onway]
        turns = sum(1 for i in range(1, len(r) - 1) if (r[i][1] - r[i - 1][1], r[i][2] - r[i - 1][2]) != (r[i + 1][1] - r[i][1], r[i + 1][2] - r[i][2]))
        score = len(dead) * 3 + turns - abs(lens[1] - 33) * .5 - abs(lens[2] - 39) * .5
        if best is None or score > best[0]:
            best = (score, p, r, lens, dead, onway)
    _, p, r, p.lens, dead, onway = best
    p.way = r
    p.box(p.top, 2, 2, 18, 6, "f")
    for (y0, y1) in B_GALS:
        p.box(p.top, 2, y0, 18, y1, "g")
    p.box(p.top, 2, 40, 18, 43, "f")
    for x, y in p.pools.values():
        p.box(p.top, max(2, x - 1), y - 1, min(17, x + 4), y, "w")
        p.patch(x, y, x + 3, y)
    # a diver waits at the end of the wrong turnings, watching as far as the last cell before the right way
    divers = []
    for x, y in dead:
        for face, (i, j) in FACE.items():
            n = 0
            while p.s(x + i * (n + 1), y + j * (n + 1)) == "." and (x + i * (n + 1), y + j * (n + 1)) not in onway:
                n += 1                                        # no farther than the first fork, or he'd park across it
                if sum(p.s(x + i * n + a, y + j * n + b) != "#" for a, b in DIRS) > 2:
                    break
            if n:
                gal = next(k for k, (a, b) in enumerate(B_GALS) if a <= y <= b)
                divers.append((gal, n, (x, y, face, min(n, 4))))
    take = []
    for gal, want in ((0, 1), (1, 2), (2, 2)):
        c = sorted((d for d in divers if d[0] == gal), key=lambda d: -d[1])
        while want and c:
            d = c.pop(0)
            if all(abs(d[2][0] - t[0]) + abs(d[2][1] - t[1]) > 5 for t in take):
                take.append(d[2])
                want -= 1
    p.divers = take
    p.dead = dead
    return p


def check_b(p):
    print("B  Through the glass   (maze seed %d)" % p.seed)
    solid = {(1, d[0], d[1]) for d in p.divers}
    seen = p.reach(p.start, solid)
    say(p.marina in seen, "Marina can be reached")
    say(all(p.start in p.reach(q, solid) for q in list(seen)[::41]), "the door can be reached from anywhere")
    say(p.marina not in {q for q in p.reach(p.start, {(1, x, y) for y in range(p.h) for x in range(p.w)})}, "without diving she can't")
    for k, (a, b) in enumerate(zip("S23", "23M")):                # each stretch is needed: cut the link under its wall
        x, y = p.under["23M".index(b)]
        say(p.marina not in p.reach(p.start, solid | {(1, x, y)}), "no way round the stretch to pool %s" % b)
    view = set().union(*(set(p.sight(d)) for d in p.divers))
    say(p.marina in p.reach(p.start, solid | view), "a player who remembers the way meets no one (%d divers wait in wrong turnings)" % len(p.divers))
    say(all(parked(p, d, solid, [[p.start], [p.marina]]) for d in p.divers), "no beaten diver is ever left standing in the way")
    print("  strokes in each gallery: %s; %d dead ends" % (p.lens, len(p.dead)))
    p.full = p.route(p.start, p.marina, solid | view)
    say(not p.check_art(), "walls and dive water fit the tileset %s" % p.check_art()[:6])


# ------------------------------------------------------------------ C: One breath
C_BREATH = 24
C_ROWS = list(range(9, 43, 3))                                    # corridor rows 9 .. 42


def air(p, start, goal, breath=C_BREATH, vents=True, pools=True):
    """fewest strokes from pool to pool when a breath lasts so many strokes; lit floor (pools) and vents give it back"""
    best, q = {(start, breath): None}, deque([(start, breath)])
    top = {start: breath}
    while q:
        (x, y), b = q.popleft()
        if (x, y) == goal:
            out, k = [], ((x, y), b)
            while k:
                out.append(k)
                k = best[k]
            return out[::-1]
        if b == 0:
            continue
        for i, j in DIRS:
            n = (x + i, y + j)
            c = p.s(*n)
            if c == "#":
                continue
            m = breath if (c == "o" and pools or c == "v" and vents) else b - 1
            if top.get(n, -1) < m:
                top[n] = m
                best[(n, m)] = ((x, y), b)
                q.append((n, m))
    return None


def plan_c():
    best = None
    for seed in range(6000):
        rng = random.Random(seed)
        cells = {(x, y) for x in B_COLS for y in C_ROWS}
        links = tree(rng, cells, (8, 42))
        nodes = sorted(cells)
        loops = []
        for _ in range(7):                                        # a few loops, so there are routes to weigh up
            a = rng.choice(nodes)
            b = (a[0] + 3, a[1]) if rng.random() < .5 else (a[0], a[1] + 3)
            if b in cells and (a, b) not in links and (b, a) not in links:
                loops.append((a, b))
        rooms = []
        spots = [c for c in nodes if 5 <= c[0] <= 14]
        rng.shuffle(spots)
        for c in spots:
            x = min(max(c[0], 4), 15)
            if 15 <= c[1] <= 36 and all(abs(x - r[0]) >= 7 or abs(c[1] - r[2]) >= 8 for r in rooms):
                rooms.append((x, c, c[1]))
            if len(rooms) == 5:
                break
        if len(rooms) < 5:
            continue
        p = Plan(21, 47)
        for a, b in links + loops:
            carve(p, a, b)
        carve(p, (8, 9), (8, 6))
        free = [n for n in nodes if n not in [r[1] for r in rooms] and n != (8, 42) and n[1] < 40]
        vents = rng.sample(free, 3)
        for x, y in vents:
            p.sea[y][x] = "v"
        for _, (x, y), _ in rooms:
            p.sea[y][x] = "o"
        p.sea[42][8] = p.sea[6][8] = "o"
        r = air(p, (8, 42), (8, 6))
        if not r or air(p, (8, 42), (8, 6), vents=False) or air(p, (8, 42), (8, 6), pools=False):
            continue
        used = [c for (c, b) in r if p.s(*c) in "ov"]
        stops = len(used) - 2
        if stops < 4 or any(p.sea[a[1] + (b[1] > a[1]) - (b[1] < a[1])][a[0] + (b[0] > a[0]) - (b[0] < a[0])] == "#" for a, b in []):
            continue
        tight = min(b for (c, b) in r)
        decoy = [c for _, c, _ in rooms if c not in used]
        if not decoy:
            continue
        score = stops * 4 + len(r) / 8 + len(decoy) * 3 - tight
        if best is None or score > best[0]:
            best = (score, p, r, rooms, vents, used, seed)
    _, p, p.way, p.rooms, p.vents, p.used, p.seed = best
    p.box(p.top, 2, 2, 18, 6, "f")
    p.box(p.top, 2, 41, 18, 46, "f")
    for x, (cx, cy), _ in p.rooms:
        p.box(p.top, x - 2, cy - 1, x + 2, cy + 1, "f")
        p.box(p.top, x - 1, cy - 1, x + 1, cy, "w")
    p.box(p.top, 7, 5, 9, 6, "w")
    p.box(p.top, 7, 41, 9, 42, "w")
    for y in range(p.h):
        for x in range(p.w):
            if p.s(x, y) == "o":
                p.top[y][x] = "d"
    p.start, p.marina = (0, 10, 46), (0, 10, 3)
    return p


def check_c(p):
    print("C  One breath   (maze seed %d, %d strokes to a breath)" % (p.seed, C_BREATH))
    a, b = (8, 42), (8, 6)
    say(p.way[-1][0] == b, "Marina's pool can be reached: %d strokes, air at %s" % (len(p.way) - 1, p.used[1:-1]))
    say(air(p, a, b, vents=False) is None, "not without the vents")
    say(air(p, a, b, pools=False) is None, "not without coming up")
    say(p.marina not in p.reach(p.start, {(1, x, y) for y in range(p.h) for x in range(p.w)}), "not without diving")
    back = [air(p, c, a) is not None for _, c, _ in p.rooms]
    print("  pools you can swim back to the start from: %d of %d (out of breath, the Guide's Wailmer brings you back anyway)" % (sum(back), len(back)))
    say(not p.check_art(), "walls and dive water fit the tileset %s" % p.check_art()[:6])


if __name__ == "__main__":
    for make, check in ((plan_a, check_a), (plan_b, check_b), (plan_c, check_c)):
        pl = make()
        check(pl)
        print()
    sys.exit(bool(FAILS))
