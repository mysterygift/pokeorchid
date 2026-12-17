"""Proof for the outdoor power puzzle. Regions come from the drawing's own walls (exterior.py), not from a list typed by hand.
A gate is open while it has power. A panel beside it switches it on (refused if it would pass the supply) or off. Turbines only ever start."""
import sys
from collections import deque
import exterior as E

GATES = {n: (q["mw"], q["cells"], q["panels"]) for n, q in E.gates.items()}
GATES["Station door"] = (2, [], [(47, 31)])
GATES["Hall door"] = (4, [], [(63, 15)])
TURB = {"T1": (1, (27, 18)), "T2": (1, (5, 31)), "T3": (2, (10, 49)), "T4": (1, (37, 56)), "T5": (2, (64, 57))}
START, STATION_W, STATION_E, HALL = (34, 8), (45, 31), (53, 31), (61, 15)


def regions():
    wall = [r[:] for r in E.solid]
    for n, (mw, cells, _) in GATES.items():
        for x, y in cells: wall[y][x] = True
    reg, k = {}, 0
    for y in range(E.H):
        for x in range(E.W):
            if wall[y][x] or (x, y) in reg: continue
            q = deque([(x, y)]); reg[x, y] = k
            while q:
                a, b = q.popleft()
                for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    c = (a + i, b + j)
                    if 0 <= c[0] < E.W and 0 <= c[1] < E.H and not wall[c[1]][c[0]] and c not in reg: reg[c] = k; q.append(c)
            k += 1
    return reg


def near(reg, x, y):
    return {reg[c] for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)) if c in reg}


def build():
    reg = regions(); names = list(GATES)
    gates = {}
    for n in names:
        mw, cells, panels = GATES[n]
        sides = set().union(*[near(reg, *c) for c in cells]) if cells else {reg[STATION_W], reg[STATION_E]} if n == "Station door" else set()
        gates[n] = (mw, sides, set().union(*[near(reg, *p) for p in panels]))
    return reg, names, gates, {t: (mw, near(reg, *c)) for t, (mw, c) in TURB.items()}


def solve(verbose=True, leave=False):
    """leave: you can also black out or fly off at any time, and come back in by the gatehouse with every board as you left it"""
    reg, names, gates, turb = build(); T = list(turb)
    if verbose:
        for n, g in gates.items(): print("%-14s %d MW joins %s, panels in %s" % (n, g[0], sorted(g[1]), sorted(g[2])))
        for t, g in turb.items(): print("%-14s %d MW in %s" % (t, g[0], sorted(g[1])))
        print("start", reg[START], "hall", reg[HALL])
    start = (reg[START], 0, 0)
    prev, back, q, goal = {start: None}, {}, deque([start]), []
    def step(s):
        r, lit, tu = s
        sup = sum(turb[T[i]][0] for i in range(len(T)) if tu >> i & 1); load = sum(gates[n][0] for i, n in enumerate(names) if lit >> i & 1)
        for i, t in enumerate(T):
            if not tu >> i & 1 and r in turb[t][1]: yield (r, lit, tu | 1 << i), "start " + t
        for i, n in enumerate(names):
            mw, sides, pan = gates[n]
            if lit >> i & 1 and r in sides:
                for o in sides - {r}: yield (o, lit, tu), "through " + n
            if r in pan:
                if lit >> i & 1: yield (r, lit ^ 1 << i, tu), "cut " + n
                elif load + mw <= sup: yield (r, lit | 1 << i, tu), "light " + n
    while q:
        s = q.popleft()
        if s[1] >> names.index("Hall door") & 1 and s[0] == reg[HALL]: goal.append(s); continue
        for o, how in step(s):
            back.setdefault(o, []).append(s)
            if o not in prev: prev[o] = (s, how); q.append(o)
        if leave:
            lit, tu = s[1:]; bit = lambda n: 1 << names.index(n)
            spare = sum(turb[T[i]][0] for i in range(len(T)) if tu >> i & 1) - sum(gates[n][0] for i, n in enumerate(names) if lit >> i & 1)
            if not lit & bit("South gate") and spare < 1: lit &= ~bit("Station door")      # PowerPlant_Init does the same
            o = (reg[START], lit, tu)
            if o not in prev: prev[o] = (s, "leave, come back"); q.append(o)
    ok, q = set(goal), deque(goal)
    while q:
        for s in back.get(q.popleft(), []):
            if s not in ok: ok.add(s); q.append(s)
    path = []
    if goal:
        s = goal[0]
        while prev[s]: path.append(prev[s][1]); s = prev[s][0]
    return dict(states=len(prev), trapped=len(prev) - len(ok), path=path[::-1], allturb=min((bin(s[2]).count("1") for s in goal), default=None))


def views():
    """no stopped turbine may share the screen with a turning one of its size: the blades of a size share their tiles"""
    rot = {"medium": (0, 0, 5, 5), "big": (0, 0, 9, 9)}; land = [t for t in E.turb if not t[4]]
    for i, a in enumerate(land):
        for b in land[i + 1:]:
            if a[1] == b[1]:
                w, h = rot[a[1]][2:]
                dx, dy = abs(a[2] - b[2]), abs(a[3] - b[3])
                print(a[0], b[0], "apart", dx, dy, "never on one screen" if dx - w + 2 > 15 or dy - h + 2 > 10 else "CAN SHARE A SCREEN")


if __name__ == "__main__":
    r = solve(); print(r["states"], "states,", r["trapped"], "trapped;", len(r["path"]), "actions"); print(" > ".join(r["path"])); print("fewest turbines", r["allturb"])
    r = solve(False, True); print("leaving and coming back at any time:", r["states"], "states,", r["trapped"], "trapped"); views()
