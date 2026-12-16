"""Writes the farm into the game: PinestampAllotments' map.bin from world.farm("new"), and the town's west road opened to meet it.

Run:   .venv/bin/python dev_scripts/pinestamp_allotments/install_map.py            -> checks only
       ... install_map.py --install    -> writes both map.bins. Close Porymap first, and rm build/emerald/data/maps.o before make.

The town is edited where it stands: only the 12 cells of its west edge change, and only if they still hold what was there before.
The map's people, signs and berry trees are in data/maps/PinestampAllotments/map.json, not here.
"""
import os, struct, sys
import world as W
import town_layouts as T

ROOT = W.ROOT
FARM, TOWN = (os.path.join(ROOT, "data/layouts", n) for n in ("PinestampAllotments", "PinestampTown"))
OPEN, WALL = (0, 3), (1, 0)
# General's blocks that can't be walked on: trees, the bank, fences are the kit's own; plus the sign and rocks
BLOCKED = {0x1d4, 0x1d5, 0x1dc, 0x1dd, 0x1e4, 0x1e5, 0x0d5, 0x087, 0x0d6, 0x0e0, 0x003,
           0x0c8, 0x0c9, 0x0ca, 0x0d0, 0x0d1, 0x0d2, 0x0d8, 0x0d9, 0x0da}         # General's puddle, which is our pond: nobody walks on that
CROPS = range(0x220, 0x238)
CONNECTION = 11                                                             # the farm's row 0 is the town's row 11
GOALS = {"the road east": (47, 15), "Uncle Seng": (36, 17), "the cottage door": (38, 12), "the board": (36, 15), "the bed, back row": (33, 20), "the bed, walk": (33, 22),
         "the berries, top row": (30, 6), "the berries, bottom row": (30, 8), "the seed sacks": (29, 23), "the miller": (43, 14), "the seed merchant": (45, 14), "the Combee": (35, 6), "the neighbour's plot": (33, 33)}
OBJECTS = {(37, 17), (43, 13), (45, 13), (34, 6)} | {(x, y) for x in range(29, 34) for y in (5, 7)}


def kit_cells():
    out = {}
    for rows in W.KIT["pinestamp_allotments"]["prefabs"].values():
        for r in rows:
            for c in r:
                m, a, b = c.split("/"); out.setdefault(int(m, 16), (int(a), int(b)))
    return out


def farm_cells():
    w, kit, g = W.farm("new", people=False), kit_cells(), {}
    for (x, y), m in w.g.items():
        if any(x0 <= x <= x1 and y0 <= y <= y1 for r in W.LAND.values() for x0, y0, x1, y1 in r):
            c = WALL                                                        # elevation 0 as well, so Cut can't mow it before it's meant to
        elif m in CROPS:
            c = WALL
        elif m == 0x14c:                                                    # under a berry tree
            c = (1, 3)
        elif m > 511:
            c = kit[m]
        else:
            c = WALL if m in BLOCKED else OPEN
        g[x, y] = (m,) + c
    return w, g


def reach(g, start):
    seen, todo = {start}, [start]
    while todo:
        x, y = todo.pop()
        for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if n in g and n not in seen and g[n][1] == 0 and n not in OBJECTS:
                seen.add(n); todo.append(n)
    return seen


def pack(g, w, h):
    return struct.pack("<%dH" % (w * h), *(g[x, y][0] | g[x, y][1] << 10 | g[x, y][2] << 12 for y in range(h) for x in range(w)))


def main():
    w, g = farm_cells()
    seen = reach(g, (47, 15))
    lost = [n for n, c in GOALS.items() if c not in seen]
    assert not lost, lost
    assert all(x < 48 and not any(x0 <= x <= x1 and y0 <= y <= y1 for r in W.LAND.values() for x0, y0, x1, y1 in r) for x, y in seen)
    old, new = T.town_b("normal"), T.town_b("normal", farm=True)
    path = os.path.join(TOWN, "map.bin"); raw = open(path, "rb").read()
    town = {(i % old.w, i // old.w): (v & 1023, v >> 10 & 3, v >> 12) for i, v in enumerate(struct.unpack("<%dH" % (old.w * old.h), raw))}
    change = {k: new.g[k][:3] for k in old.g if old.g[k][:3] != new.g[k][:3]}
    assert all(town[k] in (tuple(old.g[k][:3]), tuple(v)) for k, v in change.items()), "the town's west edge has been edited"
    town.update({k: tuple(v) for k, v in change.items()})
    open_ = [y for y in range(CONNECTION, old.h) if town[0, y][1] == 0 and g[47, y - CONNECTION][1] == 0]
    assert open_ == [26, 27, 28, 29][:len(open_)] and len(open_) > 1, ("the road should be the only way across", open_)
    print("farm: %d cells to walk on, %d goals reached. Town: %d cells differ." % (len(seen), len(GOALS), len(change)))
    if "--install" in sys.argv:
        os.makedirs(FARM, exist_ok=True)
        open(os.path.join(FARM, "map.bin"), "wb").write(pack(g, w.w, w.h))
        open(os.path.join(FARM, "border.bin"), "wb").write(open(os.path.join(TOWN, "border.bin"), "rb").read())
        open(path, "wb").write(pack(town, old.w, old.h))
        print("written")


if __name__ == "__main__":
    main()
