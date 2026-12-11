#!/usr/bin/env python3
"""
Swap the old 6 x 5 Tosa Rail station for S2 ("station_nocanopy" in kit.json, 9 x 6) in every town
that has one.

Per town:
  * the old building and its two-tile path cap are cleared to grass;
  * S2 goes in one row lower (its door row is the old cap row), its three doors over a path that
    is widened to three columns on whichever side has room, down to the road it joins;
  * the path's edge pieces in the area are re-picked from their neighbours (the towns' own rule:
    corners and edges outside, plain cobble for inner corners);
  * warp 0 moves to the centre door, warp 1 to the left door, and a third warp (appended, so no
    other warp ids move) covers the right door; all three lead to the station's warp 0;
  * anything else S2 now covers (trees, NPCs) is reported, and fixed by the per-town patches below.

usage: .venv/bin/python dev_scripts/station_gatehouse/relay.py [--dry]
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)  # noqa: E731

GRASS = 1 | 3 << 12
FAMILIES = {  # TL T TR / L M R / BL B BR
    "cobble": (520, 521, 522, 528, 529, 530, 536, 537, 538),
    "sand": (280, 281, 282, 288, 289, 290, 296, 297, 298),
}
OLD_TOP = None


def u16(path):
    d = open(path, "rb").read()
    return list(struct.unpack("<%dH" % (len(d) // 2), d))


def piece(fam, n, s, w, e):
    tl, t, tr, l, m, r, bl, b, br = fam
    if not n:
        return tl if not w else tr if not e else t
    if not s:
        return bl if not w else br if not e else b
    if not w:
        return l
    if not e:
        return r
    return m


class Town:
    def __init__(self, layout, mapdir, x, y):
        self.l, self.mapdir, self.x, self.y = layout, mapdir, x, y
        self.w, self.h = layout["width"], layout["height"]
        self.b = u16(P(layout["blockdata_filepath"]))

    def get(self, x, y):
        return self.b[y * self.w + x] if 0 <= x < self.w and 0 <= y < self.h else None

    def mid(self, x, y):
        v = self.get(x, y)
        return None if v is None else v & 0x3FF

    def put(self, x, y, v):
        self.b[y * self.w + x] = v


def towns():
    old = json.load(open(P("dev_scripts", "tosa_maps", "station_kit.json")))
    top = old["rows"][0][0] & 0x3FF
    maps = {}
    for d in os.listdir(P("data", "maps")):
        p = P("data", "maps", d, "map.json")
        if os.path.exists(p):
            maps[json.load(open(p))["layout"]] = d
    for l in json.load(open(P("data", "layouts", "layouts.json")))["layouts"]:
        if l.get("secondary_tileset") != "gTileset_TosaPort":
            continue
        b = u16(P(l["blockdata_filepath"]))
        hits = [i for i, v in enumerate(b) if v & 0x3FF == top]
        if hits:
            yield Town(l, maps[l["id"]], hits[0] % l["width"], hits[0] // l["width"])


def check_rule():
    """How many existing path cells the autotile rule would change (should be ~0)."""
    bad = 0
    for t in towns():
        for fam in FAMILIES.values():
            isp = lambda x, y: t.mid(x, y) in fam  # noqa: E731
            for y in range(t.h):
                for x in range(t.w):
                    if isp(x, y):
                        want = piece(fam, isp(x, y - 1) or t.get(x, y - 1) is None,
                                     isp(x, y + 1) or t.get(x, y + 1) is None,
                                     isp(x - 1, y) or t.get(x - 1, y) is None,
                                     isp(x + 1, y) or t.get(x + 1, y) is None)
                        if want != t.mid(x, y):
                            bad += 1
    return bad


def move(t, x0, y0, w, h, dx, dy):
    """Move a block of cells (a tree, a house) by (dx, dy), leaving grass behind."""
    cells = {(x, y): t.get(x, y) for y in range(y0, y0 + h) for x in range(x0, x0 + w)}
    for (x, y) in cells:
        t.put(x, y, GRASS)
    for (x, y), v in cells.items():
        t.put(x + dx, y + dy, v)


def repath(t, fam, add=(), remove=(), area=None):
    """Add/remove path cells, then re-pick the edge pieces of every path cell in `area`."""
    x0, y0, x1, y1 = area
    for (x, y) in remove:
        t.put(x, y, GRASS)
    for (x, y) in add:
        t.put(x, y, fam[4] | 3 << 12)
    isp = lambda x, y: t.mid(x, y) in fam or t.get(x, y) is None  # noqa: E731
    new = {}
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if t.mid(x, y) in fam:
                new[(x, y)] = piece(fam, isp(x, y - 1), isp(x, y + 1), isp(x - 1, y), isp(x + 1, y))
    for (x, y), m in new.items():
        t.put(x, y, m | (t.get(x, y) & ~0x3FF))


def warp_at(mj, x, y):
    return next(w for w in mj["warp_events"] if (w["x"], w["y"]) == (x, y))


def pre_timah(t, mj):
    move(t, 16, 7, 2, 3, 0, 1)                         # tree beside the station: one row down


def pre_senoko(t, mj):
    move(t, 16, 7, 2, 3, 0, 1)
    move(t, 24, 7, 2, 3, 0, 1)


def pre_changu(t, mj):
    o = next(o for o in mj["object_events"] if (o["x"], o["y"]) == (25, 7))
    o["x"] = 27


def pre_corral(t, mj):
    # the road along the station's front moves down a row (rows 8-9), joining the spur
    cob = FAMILIES["cobble"]
    repath(t, cob, add=[(x, 9) for x in range(10, 25)] + [(24, 8)],
           remove=[(x, 7) for x in range(12, 24)], area=(8, 5, 26, 15))


def pre_juran(t, mj):
    # the house right of the station path moves one column right so the path can widen
    move(t, 32, 13, 4, 4, 1, 0)
    warp_at(mj, 33, 16)["x"] = 34
    t.put(35, 17, t.get(34, 17))                       # flower pot one column right
    repath(t, FAMILIES["cobble"], add=[(34, 17)], area=(28, 16, 38, 20))


PRE = {"TimahCity": pre_timah, "SenokoCity": pre_senoko, "ChanguCity": pre_changu,
       "CorralCity": pre_corral, "JuranCity": pre_juran}


def relay(t, kit, dry):
    st = kit["tosa"]["station_nocanopy"]
    x, y = t.x, t.y
    R = y + 5                                          # new door row (old path cap row)
    mj = json.load(open(P("data", "maps", t.mapdir, "map.json")))
    if t.mapdir in PRE:
        PRE[t.mapdir](t, mj)
    fam = next(f for f in FAMILIES.values() if t.mid(x + 2, R + 1) in f)
    isfam = lambda v: v in fam  # noqa: E731
    # where the spur meets its road: first row below the cap whose spur cells are not plain edges
    J = R + 1
    while t.mid(x + 2, J) == fam[3] and t.mid(x + 3, J) == fam[5]:
        J += 1

    def run(col):
        n = 0
        for yy in range(R + 1, J + 1):
            v = t.mid(col, yy)
            if v == 1 or (yy == J and isfam(v)):
                n += 1
            else:
                break
        return n
    right, left = run(x + 4), run(x + 1)
    side = "right" if right >= left and right else "left" if left else None
    E = x + 4 if side == "right" else x + 1 if side == "left" else None
    L = x - 1 if side != "left" else x - 2
    n_extra = max(right, left) if side else 0
    report = []
    # 1. clear the old building and its cap
    for yy in range(y, y + 5):
        for xx in range(x, x + 6):
            t.put(xx, yy, GRASS)
    t.put(x + 2, R, GRASS)
    t.put(x + 3, R, GRASS)
    # 2. stamp S2
    for my, row in enumerate(st["rows"]):
        for mx, v in enumerate(row):
            if v is None:
                continue
            xx, yy = L + mx, y + my
            if t.get(xx, yy) not in (GRASS, None) and t.mid(xx, yy) not in (1, 4):
                report.append("covers %d at (%d,%d)" % (t.mid(xx, yy), xx, yy))
            t.put(xx, yy, v)
    # 3. widen the path, then re-pick edge pieces round it
    path = set()
    for yy in range(R + 1, J + 2):
        for xx in range(L - 1, L + 10):
            if isfam(t.mid(xx, yy)):
                path.add((xx, yy))
    for k in range(n_extra):
        path.add((E, R + 1 + k))
    pathval = {}
    for yy in range(R + 1, J + 2):
        for xx in range(L - 1, L + 10):
            if (xx, yy) not in path:
                continue
            isp = lambda a, b_: (a, b_) in path or isfam(t.mid(a, b_)) and not (R + 1 <= b_ <= J + 1 and L - 1 <= a <= L + 9) or t.get(a, b_) is None  # noqa: E731
            pathval[(xx, yy)] = piece(fam, isp(xx, yy - 1), isp(xx, yy + 1), isp(xx - 1, yy), isp(xx + 1, yy))
    for (xx, yy), m in pathval.items():
        old = t.get(xx, yy)
        if old is not None and not isfam(old & 0x3FF) and (old & 0x3FF) != 1:
            report.append("path over %d at (%d,%d)" % (old & 0x3FF, xx, yy))
        t.put(xx, yy, m | 3 << 12)
    # 4. warps and NPCs
    ws = mj["warp_events"]
    st_w = [i for i, wv in enumerate(ws) if wv["dest_map"].endswith("_STATION")]
    dest = ws[st_w[0]]["dest_map"]
    doors = [(L + 4, R), (L + 3, R), (L + 5, R)]
    for i, (dx, dy) in zip(st_w[:2], doors[:2]):
        ws[i].update({"x": dx, "y": dy})
    if len(st_w) < 3:
        ws.append({"x": doors[2][0], "y": doors[2][1], "elevation": 0, "dest_map": dest, "dest_warp_id": "0"})
    else:
        ws[st_w[2]].update({"x": doors[2][0], "y": doors[2][1]})
    for o in mj.get("object_events", []) + mj.get("bg_events", []):
        if L <= o["x"] <= L + 8 and y <= o["y"] <= R:
            report.append("%s at (%d,%d)" % (o.get("graphics_id", o.get("type")), o["x"], o["y"]))
    print("%-16s S2 at (%d,%d) doors %d-%d row %d, path %s +%d rows, road row %d%s" % (
        t.mapdir, L, y, L + 3, L + 5, R, side, n_extra, J, "".join("\n      ! " + r for r in report)))
    if not dry:
        open(P(t.l["blockdata_filepath"]), "wb").write(struct.pack("<%dH" % len(t.b), *t.b))
        with open(P("data", "maps", t.mapdir, "map.json"), "w") as f:
            json.dump(mj, f, indent=2)
            f.write("\n")


def main():
    dry = "--dry" in sys.argv
    if "--check" in sys.argv:
        print("path cells the autotile rule disagrees with:", check_rule())
        return
    kit = json.load(open(os.path.join(HERE, "kit.json")))
    for t in towns():
        relay(t, kit, dry)


if __name__ == "__main__":
    main()
