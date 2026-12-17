"""Indoor power puzzles: the Gym's rule (a thing works while it has power; switching on is refused past the supply; a switch in one
place feeds another) for barriers, sliding bridges and a lift. solve() walks every state. search() looks for switch positions."""
import random, sys
from collections import deque

# name: supply; loads {name: (MW, on at the start)}; open ways (a, b); gated ways (a, b, load); falls (from, to); sets {name: (MW, place)}; panels {place: [loads]}
STATION = dict(supply=2, loads=dict(fans=(1, True), green=(1, False), blue=(2, False)),
               ways=[("Entry", "Fan room"), ("Pit, west side", "Pit, east side"), ("Pit cellar", "Pit, west side")], gated=[("Entry", "Pit, west side", "green"), ("Pit, east side", "Exit", "blue")],
               falls=[("Pit, west side", "Pit cellar")], sets={}, panels={"Entry": ["green"], "Fan room": ["fans"], "Pit, east side": ["green", "blue"]}, start="Entry", goal="Exit")
MAIN = dict(supply=5, loads={"Store barrier": (1, False), "Cooling barrier": (2, False), "Workshop barrier": (2, False), "Control barrier": (1, False), "Crane bridge": (2, False), "North bridge": (2, False), "Lift": (3, False)},
            ways=[("Lobby", "Generator hall"), ("Workshop", "West gantry"), ("Control room", "East gantry"), ("West gantry", "Island 1"), ("Island 2", "East gantry"), ("North gantry", "Gallery")],
            gated=[("Lobby", "Store", "Store barrier"), ("Lobby", "Cooling room", "Cooling barrier"), ("Generator hall", "Workshop", "Workshop barrier"), ("Generator hall", "Control room", "Control barrier"), ("Island 1", "Island 2", "Crane bridge"), ("Island 2", "North gantry", "North bridge")],
            falls=[("West gantry", "Generator hall"), ("East gantry", "Generator hall"), ("Island 1", "Generator hall"), ("Island 2", "Generator hall")],
            sets={"Standby set 1": (1, "Store"), "Standby set 2": (1, "Cooling room")}, panels={"Lobby": ["Workshop barrier"], "Generator hall": ["Control barrier"], "Store": ["Cooling barrier", "North bridge"], "Workshop": ["Cooling barrier"], "East gantry": ["Crane bridge"], "Island 1": ["Store barrier"], "Gallery": ["Lift"]}, start="Lobby", goal="LIFT")


def solve(B):
    L, S = list(B["loads"]), list(B["sets"]); mw = [B["loads"][n][0] for n in L]
    ways = {}
    for a, b in B["ways"]: ways.setdefault(a, []).append((b, None)); ways.setdefault(b, []).append((a, None))
    for a, b, g in B["gated"]: ways.setdefault(a, []).append((b, L.index(g))); ways.setdefault(b, []).append((a, L.index(g)))
    for a, b in B["falls"]: ways.setdefault(a, []).append((b, -1))
    s0 = (B["start"], sum(1 << i for i, n in enumerate(L) if B["loads"][n][1]), 0)
    prev, q, back, goals, refused = {s0: None}, deque([s0]), {}, [], 0
    done = lambda s: s[0] == B["goal"] or B["goal"] == "LIFT" and s[0] == "Gallery" and s[1] >> L.index("Lift") & 1
    while q:
        s = q.popleft(); p, lit, st = s
        if done(s): goals.append(s); continue
        out = [((b, lit, st), "fall to %s" % b if g == -1 else "go to %s" % b) for b, g in ways.get(p, []) if g in (None, -1) or lit >> g & 1]
        sup = B["supply"] + sum(B["sets"][n][0] for i, n in enumerate(S) if st >> i & 1); load = sum(m for i, m in enumerate(mw) if lit >> i & 1)
        for n in B["panels"].get(p, []):
            i = L.index(n)
            if lit >> i & 1: out.append(((p, lit ^ 1 << i, st), "cut " + n))
            elif load + mw[i] <= sup: out.append(((p, lit | 1 << i, st), "power " + n))
            else: refused += 1
        for i, n in enumerate(S):
            if B["sets"][n][1] == p and not st >> i & 1: out.append(((p, lit, st | 1 << i), "start " + n))
        for o, how in out:
            back.setdefault(o, []).append(s)
            if o not in prev: prev[o] = (s, how); q.append(o)
    if not goals: return dict(states=len(prev), trapped=len(prev), path=[], press=0)
    ok, q = set(goals), deque(goals)
    while q:
        for s in back.get(q.popleft(), []):
            if s not in ok: ok.add(s); q.append(s)
    path, s = [], goals[0]
    while prev[s]: path.append(prev[s][1]); s = prev[s][0]
    path = path[::-1]
    return dict(states=len(prev), trapped=len(prev) - len(ok), path=path, press=sum(not h.startswith(("go", "fall")) for h in path), refused=refused)


def search(B, secs=60, seed=1):
    import time
    rg = random.Random(seed); places = ["Lobby", "Generator hall", "Store", "Cooling room", "Workshop", "Control room", "West gantry", "East gantry", "Island 1", "Island 2", "Gallery"]
    best, t = None, time.time()
    while time.time() - t < secs:
        pan = {p: [] for p in places}
        for n in B["loads"]:
            if n == "Lift": continue
            for _ in range(rg.choice((1, 1, 2))):
                p = rg.choice(places)
                if n not in pan[p] and len(pan[p]) < 2: pan[p].append(n)
        pan["Gallery"] = (pan["Gallery"] + ["Lift"])[:3]
        C = dict(B, panels={k: v for k, v in pan.items() if v}, supply=rg.choice((4, 4, 5)))
        r = solve(C)
        if not r["path"] or r["trapped"]: continue
        seen = {h.split(" ", 2)[-1] for h in r["path"]}
        # a little shorter than the Gym's 15 switches, as there are battles and bridges too
        score = -8 * abs(r["press"] - 10) - 3 * max(0, len(r["path"]) - 26) + 8 * sum("start" in h for h in r["path"]) + 8 * any("fall" in h for h in r["path"]) + 3 * len({h for h in r["path"] if h.startswith("cut")}) - sum(len(v) for v in C["panels"].values())
        if best is None or score > best[0]: best = score, C, r
    return best


if __name__ == "__main__":
    for n, B in (("station", STATION), ("main building", MAIN)):
        r = solve(B); print(n, r["states"], "positions,", r["trapped"], "trapped,", r["press"], "switches:", " > ".join(r["path"]))
    
    if len(sys.argv) > 1:
        for seed in range(4):
            s, C, r = search(MAIN, float(sys.argv[1]), seed); print(s, C["supply"], C["panels"], r["states"], r["trapped"], r["press"], len(r["path"]), "\n   ", " > ".join(r["path"]))
