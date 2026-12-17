"""B1F's puzzle: the power rule turned round. The generator makes 15 MW with nowhere to go; "spare" is what isn't sent to a town yet.
A breaker in each wing reconnects (or cuts) a line. An ARC blocks a way while spare is at or above its number; a BLAST DOOR only has the power to stay
up while spare is at or above its number. Shelly is past the last arc. Senoko's own line (1 MW) is thrown after her, and Inka's is dead.
solve() walks every state; search() looked for the numbers."""
import random, sys
from collections import deque
LINES = {"Tosa Port and Moongrove": 3, "Timah and Faber": 3, "Pinestamp": 3, "Telok, Juran and Corral": 3, "Changu and Bura": 2}
TOTAL = 15
WAYS = [("Lobby", "Control room"), ("Lobby", "Crew room"), ("Lobby", "Cable gallery"), ("Cable gallery", "Transformer hall"), ("Cable gallery", "Switchgear room"),
        ("Transformer hall", "Battery room"), ("Switchgear room", "Pump room"), ("Battery room", "Stores"), ("Pump room", "Torrent's stash"), ("Stores", "Cable tunnel"), ("Torrent's stash", "Cable tunnel"), ("Cable tunnel", "Generator chamber")]
FLAT = {("Lobby", "Control room"), ("Lobby", "Crew room"), ("Stores", "Cable tunnel"), ("Torrent's stash", "Cable tunnel")}      # ways that run sideways: no blast doors there
# the chosen board: way -> (kind, number), and which room each line's breaker is in
GATES = {("Cable tunnel", "Generator chamber"): ("arc", 2), ("Cable gallery", "Transformer hall"): ("arc", 13), ("Cable gallery", "Switchgear room"): ("blast", 12),
         ("Transformer hall", "Battery room"): ("blast", 9), ("Switchgear room", "Pump room"): ("arc", 13), ("Battery room", "Stores"): ("arc", 8), ("Pump room", "Torrent's stash"): ("blast", 7),
         ("Stores", "Cable tunnel"): ("arc", 14), ("Torrent's stash", "Cable tunnel"): ("arc", 14)}
BREAKERS = {"Tosa Port and Moongrove": "Crew room", "Timah and Faber": "Control room", "Pinestamp": "Battery room", "Telok, Juran and Corral": "Stores", "Changu and Bura": "Switchgear room"}


def solve(gates, brk):
    names = list(LINES); start = ("Lobby", 0); prev, back, q, goals = {start: None}, {}, deque([start]), []
    near = {}
    for a, b in WAYS: near.setdefault(a, []).append((b, (a, b))); near.setdefault(b, []).append((a, (a, b)))
    at = {}
    for n, r in brk.items(): at.setdefault(r, []).append(names.index(n))
    while q:
        s = q.popleft(); r, on = s
        if r == "Generator chamber": goals.append(s); continue
        spare = TOTAL - sum(LINES[n] for i, n in enumerate(names) if on >> i & 1); out = []
        for b, w in near[r]:
            k = gates.get(w)
            if k is None or (spare < k[1] if k[0] == "arc" else spare >= k[1]): out.append(((b, on), "to the " + b))
        for i in at.get(r, []): out.append(((r, on ^ 1 << i), ("cut " if on >> i & 1 else "reconnect ") + names[i]))
        for o, how in out:
            back.setdefault(o, []).append(s)
            if o not in prev: prev[o] = (s, how); q.append(o)
    if not goals: return None
    ok, q = set(goals), deque(goals)
    while q:
        for s in back.get(q.popleft(), []):
            if s not in ok: ok.add(s); q.append(s)
    path, s = [], goals[0]
    while prev[s]: path.append(prev[s][1]); s = prev[s][0]
    path = path[::-1]
    return dict(states=len(prev), trapped=len(prev) - len(ok), path=path, press=sum(not p.startswith("to ") for p in path), cuts=sum(p.startswith("cut") for p in path), full=all(g[1] == 31 for g in goals),
                rooms=len({p for p in path if p.startswith("to ")}))


def search(secs, seed):
    import time
    rg = random.Random(seed); t = time.time(); best = None
    rooms = ["Control room", "Transformer hall", "Switchgear room", "Battery room", "Pump room", "Stores", "Torrent's stash", "Cable tunnel", "Crew room"]
    while time.time() - t < secs:
        g = {WAYS[-1]: ("arc", 2)}
        for w in WAYS[1:-1]:
            if w == ("Lobby", "Cable gallery") or w == ("Lobby", "Crew room"): continue
            if rg.random() < .85: g[w] = ("arc", rg.choice((4, 5, 7, 8, 10, 11, 13, 14))) if w in FLAT or rg.random() < .6 else ("blast", rg.choice((3, 4, 6, 7, 9, 10, 12, 13)))
        b = dict(zip(LINES, rg.sample(rooms, 5)))
        r = solve(g, b)
        if not r or r["trapped"] or not r["full"]: continue
        score = -abs(r["press"] - 9) * 2 + r["rooms"] * 1.5 - max(0, len(r["path"]) - 32) + 3 * min(r["cuts"], 2) + len(g) * .4
        if not best or score > best[0]: best = (score, g, b, r); print(round(score, 1), r["press"], r["cuts"], len(r["path"]), r["rooms"], flush=True)
    return best


if __name__ == "__main__":
    if len(sys.argv) > 1: b = search(float(sys.argv[1]), int(sys.argv[2])); print(b[1]); print(b[2]); print(" > ".join(b[3]["path"]), b[3]["states"])
    else:
        r = solve(GATES, BREAKERS); print(r["states"], "positions,", r["trapped"], "trapped,", r["press"], "breakers thrown,", r["cuts"], "of them cuts"); print(" > ".join(r["path"]))
