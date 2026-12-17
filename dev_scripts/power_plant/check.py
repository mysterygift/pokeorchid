"""The drawn rooms against the puzzle models (board.py), then the tile and palette counts of every map."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(HERE, "..", "senoko_gym")]
import interior as I, board as B, kit as gym


def flood(walk, start):
    seen, q = {start}, [start]
    while q:
        x, y = q.pop()
        for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if c in walk and c not in seen: seen.add(c); q.append(c)
    return seen


def joined(f, spots, shut=()):
    walk = set(f.walk)
    for n in shut:
        x, y = f.gatecells[n]; walk -= {(x, y), (x, y + 1)}
    out = set()
    for a, p in spots.items():
        assert p in walk, (a, p, "not floor"); r = flood(walk, p)
        out |= {tuple(sorted((a, b))) for b, c in spots.items() if a != b and c in r}
    return out


def want(model, spots, opened=()):
    ways = {}
    for w in model["ways"] + [g[:2] for g in model["gated"] if g[2] in opened]:
        a, b = w
        if a in spots and b in spots: ways.setdefault(a, set()).add(b); ways.setdefault(b, set()).add(a)
    out = set()
    for a in spots:
        seen, q = {a}, [a]
        while q:
            for b in ways.get(q.pop(), ()):
                if b not in seen: seen.add(b); q.append(b)
        out |= {tuple(sorted((a, b))) for b in seen if b != a}
    return out


def floors():
    st = {"Entry": (6, 17), "Fan room": (8, 7), "Pit, west side": (16, 15), "Pit, east side": (24, 15), "Exit": (33, 16)}
    f = I.station(people=False); ok = True
    for op in ((), ("green",), ("green", "blue")):
        a, b = joined(f, st, [n for n in ("green", "blue") if n not in op]), want(B.STATION, st, op); ok &= a == b; print("Station, open:", op or "none", "ok" if a == b else (a ^ b))
    m1 = {"Lobby": (24, 29), "Generator hall": (24, 18), "Store": (6, 29), "Cooling room": (42, 30), "Workshop": (6, 18), "Control room": (41, 18)}
    f = I.main1(people=False); G = ("Workshop barrier", "Control barrier", "Store barrier", "Cooling barrier")
    for op in ((), *[(g,) for g in G], G):
        a, b = joined(f, m1, [n for n in G if n not in op]), want(B.MAIN, m1, op); ok &= a == b; print("Main 1F, open:", op or "none", "ok" if a == b else (a ^ b))
    r = flood(f.walk - {(x, y) for x, y in f.walk if y > 8}, (24, 5)); print("the north gallery is cut off from the rest of 1F:", (24, 18) not in flood(f.walk, (24, 5))); ok &= (24, 18) not in flood(f.walk, (24, 5))
    m2 = {"West gantry": (12, 17), "East gantry": (35, 17), "Island 1": (19, 17), "Island 2": (28, 17), "North gantry": (25, 10)}
    for op in ((), ("Crane bridge",), ("North bridge",), ("Crane bridge", "North bridge")):
        a, b = joined(I.main2(people=False, bridges=op), m2), want(B.MAIN, m2, op); ok &= a == b; print("Main 2F, out:", op or "none", "ok" if a == b else (a ^ b))
    import basement_board as BB
    spots = {"Lobby": (30, 8), "Control room": (14, 9), "Crew room": (50, 9), "Cable gallery": (30, 17), "Transformer hall": (9, 27), "Switchgear room": (51, 27), "Battery room": (9, 40), "Pump room": (51, 43), "Stores": (9, 52), "Torrent's stash": (51, 52), "Cable tunnel": (30, 52), "Generator chamber": (30, 41)}
    names = list(BB.LINES)
    for bits in range(32):                                      # every mix of lines, all gates worked out from the drawing
        on = [n for i, n in enumerate(names) if bits >> i & 1]; spare = BB.TOTAL - sum(BB.LINES[n] for n in on); f = I.basement(people=False, on=on)
        ways = [w for w in BB.WAYS if w not in BB.GATES or (spare < BB.GATES[w][1] if BB.GATES[w][0] == "arc" else spare >= BB.GATES[w][1])]
        a, b = joined(f, spots), want(dict(ways=ways, gated=[]), spots)
        if a != b: ok = False; print("B1F", on, "differs:", sorted(a ^ b)[:4])
        r = flood(f.walk, (30, 8)); r = r | set().union(*[flood(f.walk, p) for p in spots.values()])
        for n, (x, y) in I.BREAKERS.items():
            if not any(c in r for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1))): ok = False; print("B1F breaker out of reach:", n)
    print("B1F: all 32 mixes of lines match the puzzle" if ok else "B1F: see above"); return ok


def counts():
    import exterior as E
    a = {}
    for k in (dict(f=0), dict(f=0, lit=True)): gym.tiles_of(E.render(people=False, **k), a)
    print("exterior: %d tiles in the two flat pictures; %d different metatiles of %s; new pieces %d" % (len(a), len({t for t in E.used}), sorted({t[0] for t in E.used if isinstance(t, tuple)}), len(E.new_art)))
    nm = {}
    for f in (I.station(people=False), I.main1(people=False, shut=("Workshop barrier", "Control barrier")), I.main2(people=False), I.main2(people=False, bridges=("Crane bridge", "North bridge"))): gym.tiles_of(f.im, nm)
    print("Station, 1F and 2F together, flattened: %d tiles" % len(nm)); b1_count()


def b1_count():
    """B1F as the game would hold it: the base's own tiles, the new pieces on the layer above (a cable's colours are one set of tiles in three palettes), and the glow"""
    import base_art as BA, ppkit as K
    metas, new, glow, own = set(), {}, {}, set(); put, piece, trunk = I.Floor.put, I.Floor.piece, BA.trunk_v2
    def p2(self, x, y, m, walk=None, base=False):
        metas.add(m) if base else None; return put(self, x, y, m, walk, base)
    def q2(self, a, x, y, solid=(), dy=0):
        gym.tiles_of(getattr(a, "same", a).image(), new); return piece(self, a, x, y, solid, dy)
    def t2(kind, state="hot", **k):
        a = trunk(kind, state, **k); a.same = trunk(kind, "hot", **k); return a
    I.Floor.put, I.Floor.piece, BA.trunk_v2 = p2, q2, t2
    warm = I.basement(people=False); cold = I.basement(people=False, over=True); pr = K.P("gTileset_ChanguBase")
    for m in metas:
        for e in pr.meta(m)[:8]:
            a = tuple(map(tuple, pr.tile(e & 1023))); h = tuple(r[::-1] for r in a); own.add(min(a, h, a[::-1], h[::-1]))
    for f in (0, 1):
        for q in (True, False): gym.tiles_of(BA.arc_v2(q, True, f).image(), new)
    for y in range(24 * 16, 44 * 16, 8):
        for x in range(19 * 16, 42 * 16, 8):
            t, c = (z.im.crop((x, y, x + 8, y + 8)) for z in (warm, cold))
            if {v for _, v in t.getcolors()} & {(min(255, r + d), g + e, max(0, b - w)) for _, (r, g, b) in c.getcolors() for d, e, w in ((28, 0, 14), (56, 4, 24))}: gym.tiles_of(t.convert("RGBA"), glow)
    print("B1F: %d of the base's own tiles, %d new, at most %d for the glow" % (len(own), len(new), len(glow)))
    I.Floor.put, I.Floor.piece, BA.trunk_v2 = put, piece, trunk


if __name__ == "__main__":
    print("ALL OK" if floors() else "PROBLEMS"); counts()
