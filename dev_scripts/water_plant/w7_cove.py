"""W7, phase C: the anchorage, an outcrop of Route 312 where Matt's ship lies at the top (the owner, 25 December 2026: the player
"should not be able to surf around the boat"; "it should just have ocean/rocks around the top (like the small rocks used to border
ocean routes)").

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/w7_cove.py [--write]
Without --write it proves the anchorage and draws it (sheet 34). --write lays data/layouts/Route312_Anchorage/, its layouts.json entry,
and Route 312's connection to it. Run it after w7_install.py Deck (it copies the deck map's own blocks for the ship). Not after
editing the anchorage in Porymap.

Open ocean. The ship is the deck map's own squares (gTileset_MattShipDeck), so it looks the same from both maps. Round it, a
single line of Emerald's sea rocks as the Sevii sea routes border theirs (dev_scripts/sevii/sea.py: reefs and now and then a brown
rock), each touching the last, in an arc that wanders and swells over the cranes and the tower and comes down onto the hull at bow
and stern (the owner: "stagger that rock border to make it more of an arc, and more varied/naturalistic", "a single layer thick of
rocks on the border with just water behind"). From the bow it runs down and along the channel's far bank, and from the stern along
its near bank, to Route 312. So the only water the player can reach is the channel along the south face, in from the top of Route
312's west side (by Wavebreak Town's shore), and the landing at the foot of the ship's ladder, which runs straight up the hull. The
stern is ten squares from the join, so the ship is never in view across it (Route 312 draws what it sees of the anchorage with Tosa
Port's tiles). Everything else is General's."""
import json
import math
import os
import random
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth"), os.path.join(HERE, "..", "sevii")]
import kit  # noqa: E402
import w7_deck as D  # noqa: E402
from sea import Sea, WATER  # noqa: E402

NAME, LAYOUT, MAP = "Route312_Anchorage", "LAYOUT_ROUTE312_ANCHORAGE", "MAP_ROUTE312_ANCHORAGE"
CH = 10                                        # from the stern to Route 312's edge
X0, Y0 = 3, 5                                  # the deck map's square (0, 0) is the anchorage's (X0, Y0)
W = X0 + 48 + CH
LANDING = (X0 + D.LADDER_GAP[0], Y0 + D.LANDING_ROW)
LOW = LANDING[1]                               # the hull's foot
C0, C1 = LOW + 1, LOW + 5                      # the channel's rows, joined to Route 312's rows 0 to 4 (by Wavebreak's shore)
H = C1 + 4                                     # the channel's far bank wanders over the last three rows
JOIN = C0
SHIP, SOLID = -1, 1 << 10


def ship_squares():
    """the deck map's squares that show the ship (anything that isn't plain sea)"""
    bg, top = D.picture()
    bg.alpha_composite(top)
    sea = kit.meta("tosa_port", 0x170).convert("RGBA").tobytes()
    return {(x, y) for y in range(D.H) for x in range(D.W) if bg.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).tobytes() != sea}


def arc(sh, seed):
    """the rocks' line over the ship, bow to stern: rays from the middle of the hull's foot, each as far as the ship reaches
    (smoothed, so the cranes' tops make a swell rather than a spike) plus a margin that grows over the top and wanders (smooth
    noise), down to a square at the ends, where the rocks come down against the bow and the stern"""
    import math
    r = random.Random(seed)
    foot = LOW - 1                                            # the hull's lowest row (the landing below it is only the ladder's foot)
    xs = [x for x, y in sh if y == foot]
    cx, cy = (min(xs) + max(xs) + 1) / 2, foot + 0.5
    n = 360
    ts = [math.pi * k / n for k in range(n + 1)]
    raw = []
    for t in ts:
        reach = 0
        for i in range(1, 400):                               # how far the ship reaches along this ray
            q = (math.floor(cx + i * 0.25 * math.cos(t)), math.floor(cy - i * 0.25 * math.sin(t)))
            if q in sh:
                reach = i * 0.25
        raw.append(reach)
    taper = [min(1.0, t / 0.35, (math.pi - t) / 0.35) for t in ts]
    env = []
    for k in range(n + 1):                                    # smooth: the most within a few degrees, then averaged (less so at the ends)
        w = int(14 * taper[k])
        env.append(max(raw[max(0, k - w):k + w + 1]))
    env = [max(raw[k], sum(env[max(0, k - int(14 * taper[k])):k + int(14 * taper[k]) + 1]) / len(env[max(0, k - int(14 * taper[k])):k + int(14 * taper[k]) + 1]))
           for k in range(n + 1)]
    waves = [(r.uniform(0.5, 1.0), r.uniform(2.5, 6), r.uniform(0, 6.3)) for _ in range(3)]
    pts = []
    for t, e, tp in zip(ts, env, taper):
        m = max(0.0, 0.6 + 1.3 * math.sin(t) ** 2 + 0.55 * sum(a * math.sin(f * t + p) for a, f, p in waves)) * tp
        rr = e + 1.25 + m                                     # a rock's centre: its near edge on the hull at the ends, further out over the top
        pts.append((cx + rr * math.cos(t) - 1, cy - rr * math.sin(t) - 1))
    return pts, (min(xs), max(xs))


def dense(path, step=0.25):
    """the path's points with the gaps between them filled in"""
    out = []
    for (x0, y0), (x1, y1) in zip(path, path[1:]):
        k = max(1, int(max(abs(x1 - x0), abs(y1 - y0)) / step))
        out += [(x0 + (x1 - x0) * i / k, y0 + (y1 - y0) * i / k) for i in range(k)]
    return out + path[-1:]


def under_ship(sh):
    """the water under the hull's overhang at bow and stern: squares with the ship somewhere above them in their column"""
    top = {}
    for x, y in sh:
        top[x] = min(top.get(x, y), y)
    return lambda p: p[0] in top and p[1] > top[p[0]]


def cove(seed=23):
    """-> the Sea grid (SHIP where the ship is), the channel's rows. One line of rocks, each touching the last: the arc over the ship,
    down off the bow to the channel's far bank, along it to Route 312, and from the stern along the channel's near bank. Only open
    sea behind it"""
    s = Sea(W, H)
    sh = {(X0 + x, Y0 + y) for x, y in ship_squares()}
    for x, y in sh:
        s.g[y][x] = SHIP
    r = random.Random(seed)
    pts, (bow, stern) = arc(sh, seed)
    xmin = min(x for x, y in sh)
    four = lambda x, y: {(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)}
    pts = pts[::-1][::-1]
    west = int(round(pts[-1][0]))                                   # where the arc comes down, off the bow
    chan = {(x, y) for y in range(C0, C1 + 1) for x in range(west + 2, W)}
    path = []
    xe = int(round(pts[0][0]))                                      # the near bank, from Route 312's edge in to the stern's foot
    y = C0 - 2
    for x in range(W - 2, xe, -1):
        path.append((x, y))
    path += pts                                                     # the arc, stern to bow
    bank = C1 + 1                                                   # down off the bow to the far bank, and along it to Route 312
    for yy in range(int(round(pts[-1][1])), bank + 1):
        path.append((west, yy))
    y, run = bank, 0
    for x in range(west, W - 1):
        run += 1
        if run > 3 and r.random() < 0.3:                            # the bank wanders a row in or out now and then
            y = bank + (y == bank)
            run = 0
        if x >= W - 5:                                              # and meets Route 312 on the channel's own rows
            y = bank
        path.append((x, y))
    last = None
    for px, py in dense(path):
        q = (math.floor(px + 0.5), math.floor(py + 0.5))
        if last and max(abs(q[0] - last[0]), abs(q[1] - last[1])) < 2:
            continue                                                # still on the last rock
        if 0 <= q[0] < W - 1 and 0 <= q[1] < H - 1 and s.free(*q) and not four(*q) & chan:
            (s.spire if r.random() < 0.28 else s.reef)(q)
            last = q
    plugs = 0
    s.lost = sum(1 for px, py in pts if not (0 <= px + 0.5 and 0 <= py + 0.5 < H - 1.5 and px + 0.5 < W - 1.5))   # off the map
    for _ in range(20):                                             # a gap the line left (there shouldn't be one)
        bad = leaks(s)
        if not bad:
            break
        x, y = min(bad, key=lambda p: (abs(p[0] - bad[0][0]) + abs(p[1] - bad[0][1])))
        for q in sorted(((x + i, y + j) for i in (-1, 0) for j in (-1, 0)), key=lambda q: -len(four(*q) & set(bad))):
            if s.free(*q) and not four(*q) & chan:
                s.reef(q)
                plugs += 1
                break
        else:
            break
    s.plugs = plugs
    s.under = under_ship(sh)
    return s, (C0, C1)


def reachable(s):
    """the water a player can reach: in from Route 312 at any open square of the east edge it joins (the channel's rows)"""
    seen = set()
    for y in range(C0, C1 + 1):
        if s.open(W - 1, y):
            seen |= s.reach((W - 1, y))
    return seen


def leaks(s, ch=None):
    """water the player can reach beyond the channel: above the hull's foot (but under the hull's overhang at bow and stern),
    or at the map's edges"""
    seen = reachable(s)
    under = getattr(s, "under", None) or under_ship({(x, y) for y in range(H) for x in range(W) if s.g[y][x] == SHIP})
    return sorted(p for p in seen if p[1] in (0, H - 1) or p[0] == 0 or (p[0] == W - 1 and not C0 <= p[1] <= C1)
                  or (p[1] < C0 and not under(p)))


def proof(s, ch):
    seen = reachable(s)
    bad = leaks(s)
    above = [p for p in seen if p[1] < C0 and not s.under(p)]
    at = (LANDING[0], LANDING[1] + 1) in seen
    rocks = sum(1 for row in s.g for v in row if v in (0x150, 0x175))
    print("the anchorage, %d x %d: %d squares of water to reach, the landing %s; %d leaks; %d rocks in one line (%d put in to close a gap)"
          % (W, H, len(seen), "from the channel" if at else "NOT REACHED", len(bad), rocks, s.plugs))
    print("  round the bow, the far side, the stern: %s" % ("reachable at %s" % above[:4] if above else "out of reach"))
    print("  joined to Route 312's rows 0 to 4, by Wavebreak's shore (the anchorage's rows %d to %d)" % (C0, C1))
    near = W - 1 - max(X0 + a for a, b in ship_squares())
    print("  the ship's nearest square is %d squares from the join (at least 8 keeps it out of view)" % near)
    if s.lost:
        print("  the arc runs off the map at %d points" % s.lost)
    return at and not bad and not above and near >= 8 and not s.lost


def cells(s):
    """the anchorage's map.bin: sea and rocks as General has them, the ship as the deck map has it (solid), the landing open"""
    raw = open(os.path.join(ROOT, "data/layouts/MattShip_Deck/map.bin"), "rb").read()
    deck = struct.unpack("<%dH" % (len(raw) // 2), raw)
    out = []
    for y in range(H):
        for x in range(W):
            v = s.g[y][x]
            if (x, y) == LANDING:
                out.append(deck[(y - Y0) * D.W + x - X0] & 0x3FF | 3 << 12)
            elif v == SHIP:
                out.append(deck[(y - Y0) * D.W + x - X0] & 0x3FF | SOLID | 1 << 12)
            elif v == WATER:
                out.append(WATER | 1 << 12)
            else:
                out.append(v | SOLID | 1 << 12)
    return out


def picture(s):
    from PIL import Image
    pr = kit.tsio.Pair("primary/general", "secondary/matt_ship_deck")
    c = cells(s)
    im = Image.new("RGBA", (W * 16, H * 16))
    for y in range(H):
        for x in range(W):
            pr.render_meta(im, c[y * W + x] & 0x3FF, x * 16, y * 16)
    return im


def write(s):
    d = os.path.join(ROOT, "data/layouts", NAME)
    os.makedirs(d, exist_ok=True)
    c = cells(s)
    open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(c), *c))
    open(d + "/border.bin", "wb").write(struct.pack("<4H", *[WATER] * 4))
    p = os.path.join(ROOT, "data/layouts/layouts.json")
    t = open(p).read()
    if '"id": "%s"' % LAYOUT not in t:
        e = {"id": LAYOUT, "name": NAME + "_Layout", "width": W, "height": H, "primary_tileset": "gTileset_General",
             "secondary_tileset": "gTileset_MattShipDeck", "border_filepath": "data/layouts/%s/border.bin" % NAME,
             "blockdata_filepath": "data/layouts/%s/map.bin" % NAME, "layout_version": "emerald"}
        t = t.rstrip()
        assert t.endswith("}\n  ]\n}")
        t = t[:-len("\n  ]\n}")] + ",\n" + "\n".join("    " + q for q in json.dumps(e, indent=2).split("\n")) + "\n  ]\n}\n"
        json.loads(t)
    import re                                                       # an entry already there: its size, in place
    t = re.sub(r'("id": "%s",\s*"name": "[^"]*",\s*"width": )\d+(,\s*"height": )\d+' % LAYOUT, r"\g<1>%d\g<2>%d" % (W, H), t)
    assert '"width": %d,\n      "height": %d' % (W, H) in t[t.index('"id": "%s"' % LAYOUT):][:200]
    open(p, "w").write(t)
    p = os.path.join(ROOT, "data/maps/Route312/map.json")
    m = json.load(open(p))
    m["connections"] = [k for k in m["connections"] if k["map"] != MAP] + [{"map": MAP, "offset": -JOIN, "direction": "left"}]
    open(p, "w").write(json.dumps(m, indent=2) + "\n")
    print("wrote", d, "and Route 312's join, on its west side at the top")


if __name__ == "__main__":
    s, ch = cove()
    ok = proof(s, ch)
    if "--write" in sys.argv and ok:
        write(s)
        picture(s).save(os.path.join(HERE, "mockups", "34_ship_cove.png"))
    sys.exit(0 if ok else 1)
