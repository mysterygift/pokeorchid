"""Option B, checked a second time and step by step, apart from cable.cpp: every walk, take, plug-in and reel-in a player can do.

State: (node the player stands on, reel whose plug they hold or None, each cable's path). Cost: presses of A, then steps.
python3 cable_steps.py layouts/B_hall1.txt ...   -> presses, steps, states, states with no way on (must be 0)
"""
import heapq
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))


class Hall:
    def __init__(self, path):
        self.reel, self.len, self.sock, self.e = [], [], [], {}
        for l in open(path):
            p = l.split()
            if p[0] == "size":
                self.W, self.H, self.start, self.goal = int(p[1]), int(p[2]), int(p[4]), int(p[6])
            elif p[0] == "reel":
                self.reel.append(int(p[1])), self.len.append(int(p[2]))
            elif p[0] == "sock":
                self.sock.append(int(p[1]))
            else:
                self.e[frozenset((int(p[1]), int(p[2])))] = int(p[3])
        self.adj = {n: [] for n in range(self.W * self.H)}
        for k in self.e:
            a, b = k
            self.adj[a].append(b), self.adj[b].append(a)

    def first(self):
        return self.start, None, ((),) * len(self.reel)

    def live(self, s):
        at, held, c = s
        return sum(1 << self.sock.index(p[-1]) for r, p in enumerate(c) if p and r != held)

    def open(self, s, a, b):
        k = frozenset((a, b))
        return not self.e[k] & ~self.live(s) or any(k == frozenset(q) for p in s[2] for q in zip(p, p[1:]))

    def moves(self, s):
        """(what, presses, steps, new state)"""
        at, held, c = s
        lying = {n for p in c for n in p}
        out = []
        if held is None:
            for r, p in enumerate(c):
                if not p and self.reel[r] == at:
                    out.append(("take", 1, 0, (at, r, c[:r] + ((at,),) + c[r + 1:])))
                if p and p[-1] == at:
                    out.append(("pull", 1, 0, (at, r, c)))
            for n in self.adj[at]:
                if frozenset((at, n)) in {frozenset(q) for p in c for q in zip(p, p[1:])} or not self.open(s, at, n):
                    continue
                if n in lying and n not in [p[-1] for p in c if p]:
                    continue
                out.append(("walk", 0, 2, (n, None, c)))
        else:
            p = c[held]
            if len(p) == 1:
                out.append(("put back", 1, 0, (at, None, c[:held] + ((),) + c[held + 1:])))
            elif at in self.sock:
                out.append(("plug", 1, 0, (at, None, c)))
            if len(p) > 1:
                out.append(("back", 0, 2, (p[-2], held, c[:held] + (p[:-1],) + c[held + 1:])))
            if 2 * len(p) <= self.len[held]:
                for n in self.adj[at]:
                    if n not in lying and self.open(s, at, n):
                        out.append(("lay", 0, 2, (n, held, c[:held] + (p + (n,),) + c[held + 1:])))
        return out


def solve(h):
    s0 = h.first()
    best, back, q, n, done, goal, rev = {s0: (0, 0)}, {}, [(0, 0, 0, s0)], 0, set(), None, {}
    while q:
        a, b, _, s = heapq.heappop(q)
        if s in done:
            continue
        done.add(s)
        if s[0] == h.goal:
            goal = goal or s
            rev.setdefault("goal", []).append(s)
            continue
        for what, pr, st, t in h.moves(s):
            rev.setdefault(t, []).append(s)
            c = (a + pr, b + st)
            if t not in best or c < best[t]:
                best[t], back[t] = c, (s, what)
                n += 1
                heapq.heappush(q, (*c, n, t))
    ok, stack = set(), list(rev.get("goal", []))
    while stack:
        s = stack.pop()
        if s not in ok:
            ok.add(s)
            stack += rev.get(s, [])
    way, s = [], goal
    while s in back:
        way.append((back[s][1], s))
        s = back[s][0]
    return dict(cost=best[goal], states=len(done), stuck=len(done - ok), way=way[::-1])


if __name__ == "__main__":
    for f in sys.argv[1:] or [os.path.join(HERE, "layouts", "B_hall%d.txt" % i) for i in (1, 2, 3)]:
        h = Hall(f)
        r = solve(h)
        print(os.path.basename(f), "presses %d steps %d" % r["cost"], "states", r["states"], "stuck", r["stuck"])
        for w, s in r["way"]:
            if w in ("take", "plug", "pull", "put back"):
                print("   %-9s at %d  held %s  %s" % (w, s[0], s[1], s[2]))
