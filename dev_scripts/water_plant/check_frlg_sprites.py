"""Every map's people against the sprites Emerald has: a graphics id found only inside `#if IS_FRLG` in
src/data/object_events/object_event_graphics_info_pointers.h is a NULL pointer in this game, and the map can reset on entry.

usage, from the repo root: python3 dev_scripts/water_plant/check_frlg_sprites.py [map folder ...]   (default: every map)
Exits 1 and lists them if any map uses one."""
import glob
import json
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
POINTERS = "src/data/object_events/object_event_graphics_info_pointers.h"


def frlg_only():
    """the graphics ids given a pointer only inside the header's #if IS_FRLG blocks"""
    inside, outside, depth = set(), set(), []
    for line in open(os.path.join(ROOT, POINTERS)):
        s = line.strip()
        if s.startswith("#if"):
            depth.append("IS_FRLG" in s and "!" not in s)
        elif s.startswith("#else") and depth:
            depth[-1] = not depth[-1]
        elif s.startswith("#endif") and depth:
            depth.pop()
        for g in re.findall(r"\[(OBJ_EVENT_GFX_\w+)\]", s):
            (inside if any(depth) else outside).add(g)
    return inside - outside


def check(folders=None):
    bad, only = [], frlg_only()
    paths = [os.path.join(ROOT, "data/maps", f, "map.json") for f in folders] if folders else sorted(glob.glob(os.path.join(ROOT, "data/maps/*/map.json")))
    for p in paths:
        for o in json.load(open(p)).get("object_events", []):
            if o.get("graphics_id") in only:
                bad.append((os.path.basename(os.path.dirname(p)), o.get("local_id"), o["graphics_id"], (o.get("x"), o.get("y"))))
    return bad, len(paths), len(only)


if __name__ == "__main__":
    bad, n, k = check(sys.argv[1:])
    for b in bad:
        print("%s: %s uses %s at %s, which Emerald doesn't have" % b)
    print("%d maps checked against %d FRLG-only sprites: %s" % (n, k, "%d to change" % len(bad) if bad else "none used"))
    sys.exit(1 if bad else 0)
