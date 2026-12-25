#!/usr/bin/env python3
"""Z2 repair: Holon Village still had the old 4-wide Mart's cells (from before 367a7ef7da), so it drew
the 5x5 Mart's pieces in the wrong places. Lay the 5x5 Mart at (9..13, 31..35), as in every other
town (cells and collision as in Changu City), with the door on (11,35). The second door warp goes, and
warp ids into Holon Village after it shift down by one, as dev_scripts/mart_5x5/install.py did.

    python holon_mart.py --write     (runs once: it checks the old cells first)
"""
import glob, json, os, struct, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
IDS = json.load(open(os.path.join(ROOT, "dev_scripts/mart_5x5/installed.json")))["ids"]
MAP = os.path.join(ROOT, "data/layouts/HolonVillage/map.bin")
X0, Y0, DOOR = 9, 31, (11, 35)
OLD_TOP = [0x04A, 0x04B, 0x050, 0x051]                  # the old Mart's top row, as found


def main(write):
    lay = next(l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
               if l and l["id"] == "LAYOUT_HOLON_VILLAGE")
    w = lay["width"]
    cells = list(struct.unpack("<%dH" % (len(open(MAP, "rb").read()) // 2), open(MAP, "rb").read()))
    top = [cells[Y0 * w + X0 + i] & 0x3FF for i in range(4)]
    assert top == OLD_TOP, "Holon's Mart cells are not the old ones any more: %s" % [hex(t) for t in top]
    for y in range(5):
        for x in range(5):
            cx, cy = X0 + x, Y0 + y
            bits = 0x0400 if (cx, cy) == DOOR else (0x3000 if y == 0 else 0x3400)
            cells[cy * w + cx] = IDS["mart_%d_%d" % (x, y)] | bits
    mj = os.path.join(ROOT, "data/maps/HolonVillage/map.json")
    j = json.load(open(mj))
    warps = j["warp_events"]
    mart = [i for i, wp in enumerate(warps) if wp["dest_map"] == "MAP_HOLON_VILLAGE_MART"]
    assert [(warps[i]["x"], warps[i]["y"]) for i in mart] == [(10, 35), (11, 35)], mart
    keep, gone = mart
    warps[keep]["x"], warps[keep]["y"] = DOOR
    del warps[gone]
    changed = {mj: j}
    for f in glob.glob(os.path.join(ROOT, "data/maps/*/map.json")):
        k = json.load(open(f)) if f != mj else j
        hit = False
        for wp in k.get("warp_events") or []:
            if wp["dest_map"] == "MAP_HOLON_VILLAGE" and int(wp["dest_warp_id"]) > gone:
                wp["dest_warp_id"] = str(int(wp["dest_warp_id"]) - 1); hit = True
        if hit:
            changed[f] = k
    print("renumbered:", sorted(os.path.basename(os.path.dirname(f)) for f in changed if f != mj))
    if write:
        open(MAP, "wb").write(struct.pack("<%dH" % len(cells), *cells))
        for f, k in changed.items():
            open(f, "w").write(json.dumps(k, indent=2, ensure_ascii=False) + "\n")


if __name__ == "__main__":
    main("--write" in sys.argv)
