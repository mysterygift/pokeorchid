"""Moongrove City Gym: the three maze layouts and the checks on them. One character = a block of metatiles, 2 wide. Rows of
trees are 3 tall (the supplied tree's own height, so a tree never leans over water and hides a boat); rows of water are 2.

  #  mangroves      .  water       W  back wall      D  Tork's stilt deck      d  its steps down to the water
  L  boathouse floor               B  the boat's mooring (water)
  > < ^ v  water with a current that carries the boat that way (the engine's own sea-route currents)

Trainers sit in boats: (block x, block y, dx, dy, facing, sight in metatiles, must fight?); dx, dy pick the metatile.

    python3 dev_scripts/moongrove_gym/maze.py        prints every check; exits 1 if one fails
"""
import sys
from collections import deque

STEP = {"n": (0, -1), "s": (0, 1), "w": (-1, 0), "e": (1, 0)}
FLOW = {">": "e", "<": "w", "^": "n", "v": "s"}
HEIGHT = [2, 2, 2] + [3, 2] * 5 + [3] + [2, 2]                   # of each row of blocks; 38 in all
ROW_OF = [j for j, h in enumerate(HEIGHT) for _ in range(h)]      # metatile row -> block row
TOP_OF = [sum(HEIGHT[:j]) for j in range(len(HEIGHT))]           # block row -> its first metatile row
TOP = "WWWWWWWWWWWWW\n###DDDDDDD###\n###DDDdDDD###\n"
END = "######B######\nLLLLLLLLLLLLL\nLLLLLLLLLLLLL\n"


class Maze:
    def __init__(self, key, name, sub, rows, trainers):
        self.key, self.name, self.sub = key, name, sub
        self.b = (TOP + rows.strip() + "\n" + END).split()
        assert {len(r) for r in self.b} == {13}, [len(r) for r in self.b]
        assert len(self.b) == len(HEIGHT), len(self.b)
        for j in range(4, len(self.b) - 3, 2):                       # a tree standing in a water row needs trees behind it
            assert all(self.b[j][i] != "#" or self.b[j - 1][i] == "#" for i in range(13)), (key, j)
        self.w, self.h = 26, sum(HEIGHT)
        self.trainers = [dict(x=bx * 2 + dx, y=TOP_OF[by] + dy, face=f, sight=s, must=m) for bx, by, dx, dy, f, s, m in trainers]
        self.start = [(x, y) for y in range(self.h) for x in range(26) if self.at(x, y) == "B"][-2]   # beside the boathouse floor
        self.goals = {(12, 6), (13, 6)}                              # the water at the foot of Tork's steps
        self.spots = {(t["x"], t["y"]) for t in self.trainers}

    def at(self, x, y):
        return self.b[ROW_OF[y]][x // 2] if 0 <= x < 26 and 0 <= y < self.h else "#"

    def wet(self, x, y):
        return self.at(x, y) in ".B<>^v"

    def moves(self, p, block):
        """where one push in each direction ends up: a current carries the boat on until still water or something solid"""
        out = []
        for d in STEP.values():
            q, trail, n = p, [], 0
            while True:
                r = (q[0] + d[0], q[1] + d[1])
                if not self.wet(*r) or r in block:
                    break
                q = r
                trail.append(q)
                n += 1
                if self.at(*q) not in FLOW or n > 60:
                    break
                d = STEP[FLOW[self.at(*q)]]
            if q != p:
                out.append((q, trail))
        return out

    def reach(self, a, block=()):
        """{place: (came from, squares rowed over)}; block is never entered"""
        seen, q = {a: None}, deque([a])
        while q:
            p = q.popleft()
            for r, trail in self.moves(p, block):
                if r not in seen:
                    seen[r] = (p, trail)
                    q.append(r)
        return seen

    def route(self):
        seen = self.reach(self.start, self.spots)
        g = min((p for p in self.goals if p in seen), key=lambda p: len(self.back(seen, p)))
        return self.back(seen, g)

    def back(self, seen, p):
        out = [p]
        while seen[p]:
            q, trail = seen[p]
            out = [q] + trail + out[1:] if trail[-1] == out[0] else [q] + out
            p = q
        return out

    def view(self, t):
        out, (dx, dy) = [], STEP[t["face"]]
        for n in range(1, t["sight"] + 1):
            p = (t["x"] + dx * n, t["y"] + dy * n)
            if not self.wet(*p) or p in self.spots:
                break
            out.append(p)
        return out

    def arms(self):
        """blind arms: water blocks with a single way out"""
        n = 0
        for y, r in enumerate(self.b):
            for x, c in enumerate(r):
                if c == "." and sum(self.b[y + j][x + i] in ".Bd<>^v" for i, j in STEP.values()) == 1:
                    n += 1
        return n

    def check(self):
        """(report lines, problems)"""
        bad, lines = [], []
        path = self.route()
        all_ = self.reach(self.start, self.spots)
        lines.append("solved: %d squares from the mooring to Tork, %d blind arms" % (len(path) - 1, self.arms()))
        stuck = [p for p in all_ if self.start not in self.reach(p, self.spots) or not self.goals & set(self.reach(p, self.spots))]
        if stuck:
            bad.append("%d squares where the boat gets stuck, such as %s" % (len(stuck), stuck[0]))
        dry = {p for y in range(self.h) for x in range(26) if self.at(x, y) in "LDd" for p in [(x, y)]}
        shore = {(x, y) for x, y in dry for i, j in STEP.values() if self.wet(x + i, y + j)}
        if {self.at(*p) for p in shore} - {"L", "d"}:
            bad.append("the boat can land somewhere other than the boathouse and the steps")
        seen_by = {}
        for i, t in enumerate(self.trainers):
            v = self.view(t)
            for p in v:
                if p in seen_by:
                    bad.append("trainers %d and %d both see %s" % (seen_by[p] + 1, i + 1, p))
                seen_by[p] = i
            got = self.reach(self.start, self.spots | set(v))
            must = not self.goals & set(got)
            t["seen"] = v
            if must != t["must"]:
                bad.append("trainer %d should be %s" % (i + 1, "unavoidable" if t["must"] else "avoidable"))
            near = {(t["x"] + i_, t["y"] + j) for i_, j in STEP.values()}
            if not near & set(all_):
                bad.append("trainer %d can never be reached" % (i + 1))
        m = [str(i + 1) for i, t in enumerate(self.trainers) if t["must"]]
        o = [str(i + 1) for i, t in enumerate(self.trainers) if not t["must"]]
        lines.append("unavoidable trainers: %s; avoidable: %s" % (", ".join(m) or "none", ", ".join(o) or "none"))
        return lines, bad


A = Maze("A", "A   The creek", "One winding creek with blind arms off it. The classic maze: one way through, easy to lose your bearings.", """
######.######
#...##....#.#
#.#.###.#.#.#
#.#...#.#...#
#.###.#####.#
#...#...#...#
###.###.#.#.#
#.#.#.#...#.#
#.#.#.#####.#
#.......#...#
""", [(4, 12, 0, 0, "s", 1, True), (5, 10, 0, 0, "s", 3, False), (11, 5, 0, 0, "s", 4, True), (11, 12, 1, 1, "n", 5, False),
      (7, 5, 0, 1, "n", 3, True)])

B = Maze("B", "B   The lagoon", "Open water round mangrove islands. Many ways through, so most trainers can be rowed around.", """
######.######
#....#.#....#
#.##.#.#.##.#
#.#.......#.#
#.#.#####.#.#
#.....#.....#
###.#.#.#.###
#...#...#...#
#.###.#.###.#
#...........#
""", [(3, 8, 0, 0, "s", 4, False), (9, 8, 1, 0, "s", 4, False), (6, 6, 0, 1, "w", 3, False), (6, 5, 0, 1, "e", 1, True)])

C = Maze("C", "C   The streams", "Currents carry the boat one way. A wrong turn sweeps you back; the right ones open the next pool.", """
######.######
#.#..v......#
#.#.#v###.###
#...#...#...#
#.#####.###^#
#.#.....#...#
#^#####.#.#.#
#...#.#...#.#
###.#.#v###.#
#.........#.#
""", [(2, 6, 0, 0, "s", 1, True), (11, 12, 0, 1, "n", 4, False), (8, 10, 0, 0, "s", 1, True), (11, 4, 1, 0, "w", 3, False)])

ALL = [A, B, C]

if __name__ == "__main__":
    fail = 0
    for m in ALL:
        lines, bad = m.check()
        print(m.name, "|", m.w, "x", m.h)
        for s in lines:
            print("   ", s)
        for s in bad:
            print("    PROBLEM:", s)
            fail = 1
    sys.exit(fail)
