"""Moongrove Marsh: the labyrinth, and the proof that nobody can get stuck in it.

Built as Tork's Gym is (dev_scripts/moongrove_gym/maze.py): one character = a block two squares wide, rows of trees three tall, rows of
water two. The maze is grown from SEED, then its blind ends are given their jobs.

  #  mangroves     .  water      > < ^ v  strong current      L  dry ground      T  tall grass
  M  mudflat: mud to walk on at low tide, water at high
  r l u d  a race: mud at low tide, at high tide a strong current pushing out (right, left, up, down)

Tides: at high tide a race keeps the boat out of a pocket that can be walked into at low tide ("low" pockets); a mudflat with open water
behind it keeps walkers and boats out at low tide ("high" pockets). The tide never turns while the player's on the map.

    python3 dev_scripts/moongrove_marsh/marsh_maze.py [first seed] [how many]     searches; without arguments, checks and prints SEED
"""
import random
import sys
from collections import deque

BW, BH = 29, 23
OX, OY = 10, 2
W, H = OX + BW * 2 + 2, OY + 58 + 2
SEED = 218
STEP = {"n": (0, -1), "s": (0, 1), "w": (-1, 0), "e": (1, 0)}
FLOW = {">": "e", "<": "w", "^": "n", "v": "s"}
RACE = {"r": ">", "l": "<", "u": "^", "d": "v"}
HOME = (13, 20)                                                          # on the landing
MOORING = (14, 20)


def top(j):
    return OY + j // 2 * 5 + (3 if j % 2 else 0)


def height(j):
    return 2 if j % 2 else 3


ROW_OF = {y: j for j in range(BH) for y in range(top(j), top(j) + height(j))}


class Stuck(Exception):
    pass


class Marsh:
    def __init__(self, seed):
        self.seed, R = seed, random.Random(seed)
        b = [["#"] * BW for _ in range(BH)]
        rooms = {(x, y) for x in range(14) for y in range(11)} - {(0, 2), (0, 3), (0, 4)}
        lake = {(x, y) for x in (6, 7, 8) for y in (4, 5, 6)}
        links = {}                                                       # room -> rooms it opens on

        def link(p, q, c="."):
            links.setdefault(p, set()).add(q), links.setdefault(q, set()).add(p)
            b[p[1] + q[1] + 1][p[0] + q[0] + 1] = c

        for x, y in rooms:
            b[y * 2 + 1][x * 2 + 1] = "."
        for y in range(9, 14):                                           # the heron lake and its island
            for x in range(13, 18):
                b[y][x] = "."
        ring = sorted(lake - {(7, 5)})
        for p in ring:
            for q in ring:
                if abs(p[0] - q[0]) + abs(p[1] - q[1]) == 1:
                    links.setdefault(p, set()).add(q)
        b[10][14:17] = "###"
        b[11][14:17] = b[12][14:17] = "LLL"
        # a winding tree of rooms: grown from its newest end, turning more often than not
        done, stack = set(lake) | {(1, 3)}, [((1, 3), None)]
        doors = 0
        while stack:
            p, came = stack[-1]
            ways = [d for d in STEP.values() if (p[0] + d[0], p[1] + d[1]) in rooms - done]
            if not ways:
                near = [d for d in STEP.values() if (p[0] + d[0], p[1] + d[1]) in ring]
                if near and doors < 3 and R.random() < .5:
                    d = R.choice(near)
                    link(p, (p[0] + d[0], p[1] + d[1]))
                    doors += 1
                stack.pop()
                continue
            turn = [d for d in ways if d != came]
            d = R.choice(turn if turn and R.random() < .7 else ways)
            q = (p[0] + d[0], p[1] + d[1])
            link(p, q)
            done.add(q)
            stack.append((q, d))
            if R.random() < .12:                                         # start again further back, for more blind ends
                stack.insert(R.randrange(len(stack)), stack.pop())
        if doors < 2:
            raise Stuck("the lake is hard to find")
        b[7][2] = "."                                                    # out of the landing
        for y in range(5, 10):
            b[y][0] = b[y][1] = "L"
        self.b, self.links = b, links
        far = {(1, 3): 0}
        todo = deque(far)
        while todo:
            p = todo.popleft()
            for q in links[p]:
                if q not in far:
                    far[q] = far[p] + 1
                    todo.append(q)
        ends = sorted((p for p in far if len(links[p]) == 1 and p not in lake and p != (1, 3)), key=lambda p: -far[p])
        # a pocket: a blind end with two plain rooms in front of it
        pockets = []
        for e in ends:
            (r,) = links[e]
            if len(links[r]) == 2 and r not in lake:
                (o,) = links[r] - {e}
                if o not in lake and o != (1, 3):
                    pockets.append((e, r, o))
        if len(pockets) < 4 or len(ends) < 12:
            raise Stuck("too few blind ends")
        R.shuffle(pockets)
        used = set()
        self.jobs = {}                                                   # room -> job
        mid = lambda p, q: (p[0] + q[0] + 1, p[1] + q[1] + 1)            # noqa: E731
        kinds = ["high", "high", "low", "low"]
        for e, r, o in pockets:
            if not kinds or {e, r, o} & used:
                continue
            k = kinds.pop(0)
            used |= {e, r, o}
            x, y = mid(o, r)
            x2, y2 = mid(r, e)
            b[e[1] * 2 + 1][e[0] * 2 + 1] = "L"
            b[r[1] * 2 + 1][r[0] * 2 + 1] = "M"
            if k == "high":
                b[y][x], b[y2][x2] = "M", "."
            else:
                out = {(1, 0): "r", (-1, 0): "l", (0, 1): "d", (0, -1): "u"}[(o[0] - r[0], o[1] - r[1])]
                b[y][x], b[y2][x2] = out, "M"
            self.jobs[e] = k
        if kinds:
            raise Stuck("no room for the tide pockets")
        rest = [e for e in ends if e not in used]
        groves = [e for e in rest if e[1] > 0 and 0 < e[0] < 13]         # a seam needs trees on both sides of the bank's north shore
        groves = [e for e in groves if b[e[1] * 2][e[0] * 2 + 1] == "#"]
        if len(groves) < 2 or len(rest) < 6:
            raise Stuck("too few plain blind ends")
        g1 = groves[0]
        g2 = max(groves[1:], key=lambda e: abs(e[0] - g1[0]) + abs(e[1] - g1[1]))
        for e, n in ((g1, "grove2"), (g2, "grove3")):
            self.jobs[e] = n
            b[e[1] * 2 + 1][e[0] * 2 + 1] = "L"
        for e in [e for e in rest if e not in (g1, g2)][:4]:
            self.jobs[e] = "open"
            b[e[1] * 2 + 1][e[0] * 2 + 1] = "L"
        # loops, so it weaves instead of only branching
        busy = used | set(self.jobs) | lake | {(1, 3)}
        walls = [(p, q) for p in sorted(rooms) for q in ((p[0] + 1, p[1]), (p[0], p[1] + 1))
                 if q in rooms and not {p, q} & busy and q not in links[p]]
        R.shuffle(walls)
        for p, q in walls[:11]:
            link(p, q)
        # currents: one way through, wherever that strands nobody
        gaps = [(p, q) for p in sorted(links) for q in sorted(links[p]) if p < q and not {p, q} & (used | lake | set(self.jobs) | {(1, 3)})]
        R.shuffle(gaps)
        self.scan()
        n = m = 0
        for p, q in gaps:
            x, y = mid(p, q)
            if n < 13:
                ways = "><" if p[1] == q[1] else "^v"
                for c in R.sample(ways, 2):
                    b[y][x] = c
                    self.scan()
                    if self.sound(quick=True):
                        n += 1
                        break
                    b[y][x] = "."
            elif m < 6:                                                  # and mudflats across the ways round
                b[y][x] = "M"
                self.scan()
                if self.sound(quick=True):
                    m += 1
                else:
                    b[y][x] = "."
        self.scan()
        if n < 9 or m < 3:
            raise Stuck("too little moves")
        for y in range(3, BH, 2):                                        # a tree in a water row needs trees behind it
            for x in range(BW):
                if b[y][x] == "#" and b[y - 1][x] != "#":
                    raise Stuck("a tree with nothing behind it")

    # -------------------------------------------------------------- squares
    def scan(self):
        self.cell = {(x, y): self.at(x, y) for x in range(W) for y in range(H)}

    def at(self, x, y):
        if x < OX:
            return "L" if x >= 2 and 16 <= y <= 24 or x >= 8 and 15 <= y <= 26 or 18 <= y <= 22 else "#"   # the way in from the city
        i, j = (x - OX) // 2, ROW_OF.get(y)
        return self.b[j][i] if j is not None and i < BW else "#"

    def kind(self, p, tide):
        """wet, dry, solid, or the way a current runs"""
        c = self.cell.get(p, "#")
        if c in "LT":
            return "dry"
        if c in "Mrlud":
            return "dry" if tide == "low" else FLOW[RACE[c]] if c in RACE else "wet"
        return "wet" if c == "." else FLOW.get(c, "solid")

    def graph(self, tide, block=()):
        """states: ('boat', square) or ('foot', bank, square the boat's moored on)"""
        kind = {p: self.kind(p, tide) for p in self.cell}
        for p in block:
            kind[p] = "solid"
        bank = {}
        for p in self.cell:
            if kind[p] == "dry" and p not in bank:
                todo = [p]
                bank[p] = p
                while todo:
                    q = todo.pop()
                    for d in STEP.values():
                        r = (q[0] + d[0], q[1] + d[1])
                        if kind.get(r) == "dry" and r not in bank:
                            bank[r] = p
                            todo.append(r)
        shore = {}
        for p, k in bank.items():
            for d in STEP.values():
                r = (p[0] + d[0], p[1] + d[1])
                if kind.get(r, "solid") not in ("dry", "solid"):
                    shore.setdefault(k, set()).add(r)

        def ways(s):
            if s[0] == "foot":
                return [("boat", s[2])] if s[2] in shore.get(s[1], ()) else []
            out = []
            for d in STEP.values():
                q, n = s[1], 0
                while True:
                    r = (q[0] + d[0], q[1] + d[1])
                    k = kind.get(r, "solid")
                    if k == "solid":
                        break
                    if k == "dry":
                        if n:
                            raise Stuck("a current runs aground at %s" % (r,))
                        out.append(("foot", bank[r], q))
                        break
                    q, n = r, n + 1
                    if k == "wet":
                        break
                    if n > 200:
                        raise Stuck("a whirlpool")
                    d = STEP[k]
                if n:
                    out.append(("boat", q))
            return out
        return ways, bank

    def explore(self, tide, starts, block=()):
        ways, bank = self.graph(tide, block)
        seen, back, todo = {}, {}, deque()
        for s in starts(bank):
            seen[s] = 0
            todo.append(s)
        while todo:
            s = todo.popleft()
            for t in ways(s):
                back.setdefault(t, []).append(s)
                if t not in seen:
                    seen[t] = seen[s] + 1
                    todo.append(t)
        return seen, back, bank

    def banks(self):
        """{room with a job: its squares}"""
        return {e: [(OX + e[0] * 4 + 2 + i, top(e[1] * 2 + 1) + j) for i in (0, 1) for j in (0, 1)] for e in self.jobs}

    def island(self):
        return [(x, y) for x in range(OX + 28, OX + 34) for y in range(top(11), top(13))]

    def berth(self, squares, tide=None):
        """where the boat waits for somebody coming out of a grove: still water beside the bank at either tide"""
        out = [(p[0] + d[0], p[1] + d[1]) for p in squares for d in STEP.values()]
        out = [p for p in out if self.cell.get(p) == "."]
        return out[0] if out else None

    def sound(self, quick=False, block=()):
        """every state that can be reached can get home, at both tides, also from beside each grove"""
        groves = [sq for e, sq in self.banks().items() if self.jobs[e].startswith("grove")] + [self.island()]
        try:
            for tide in ("high", "low"):
                def starts(bank):
                    out = [("foot", bank[HOME], MOORING)]
                    for sq in groves:
                        p = self.berth(sq)
                        if p is None:
                            raise Stuck("no berth")
                        out.append(("foot", bank[sq[-1]], p))
                    return out
                seen, back, bank = self.explore(tide, starts, block)
                home = {s for s in seen if s[0] == "foot" and s[1] == bank[HOME]}
                ok, todo = set(home), list(home)
                while todo:
                    for s in back.get(todo.pop(), ()):
                        if s not in ok:
                            ok.add(s)
                            todo.append(s)
                if len(ok) < len(seen):
                    return False
                on = {}
                first, _, _ = self.explore(tide, lambda bank: [("foot", bank[HOME], MOORING)], block)
                for s, n in first.items():
                    if s[0] == "foot":
                        on[s[1]] = min(on.get(s[1], 9999), n)
                self.far = getattr(self, "far", {})
                for e, sq in self.banks().items():
                    n = on.get(bank[sq[0]])
                    if (n is not None) != (self.jobs[e] not in ("high", "low") or self.jobs[e] == tide):
                        return False
                    self.far[e, tide] = n
                n = on.get(bank[self.island()[0]])
                if n is None:
                    return False
                self.far["island", tide] = n
        except Stuck:
            return False
        return True

    def score(self):
        """higher is better: finds near and far, none a slog, groves well apart, as many turns of the current as will fit"""
        n = sorted(v for v in self.far.values() if v)
        spread = -sum(abs(a - b) for a, b in zip(n, [30 + 175 * i / (len(n) - 1) for i in range(len(n))])) / len(n)
        g = [sq[0] for e, sq in self.banks().items() if self.jobs[e].startswith("grove")] + [self.island()[0]]
        apart = min(abs(p[0] - q[0]) + abs(p[1] - q[1]) for p in g for q in g if p != q)
        return spread + min(apart, 30) + sum(c in FLOW for r in self.b for c in r)

    def show(self):
        print("seed %d, %d x %d squares, score %.1f" % (self.seed, W, H, self.score()))
        for j, r in enumerate(self.b):
            print("".join("░" if c == "." else c for c in r))
        for e, k in sorted(self.jobs.items(), key=lambda t: t[1]):
            print("  %-7s room %s at %s: %s strokes at low tide, %s at high" % (k, e, self.banks()[e][0], self.far[e, "low"], self.far[e, "high"]))
        print("  grove1  the lake's island: %s and %s" % (self.far["island", "low"], self.far["island", "high"]))


if __name__ == "__main__":
    if len(sys.argv) > 1:
        a, n = int(sys.argv[1]), int(sys.argv[2])
        best, why = [], {}
        for s in range(a, a + n):
            try:
                m = Marsh(s)
                if m.sound():
                    best.append((m.score(), s))
                else:
                    why["unsound"] = why.get("unsound", 0) + 1
            except Stuck as e:
                why[str(e)] = why.get(str(e), 0) + 1
        print(sorted(best)[-5:], len(best), why)
    else:
        m = Marsh(SEED)
        assert m.sound(), "somebody can get stuck"
        m.show()
