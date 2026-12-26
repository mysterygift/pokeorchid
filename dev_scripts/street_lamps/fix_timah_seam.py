#!/usr/bin/env python3
"""One-shot fix after install.py (2026-12-26): Timah City's southern lamp, foot (18,35), sat three rows above the join
to North Tosa Reserve. Across a join the game draws Timah with Tosa Reserve's tilesets, so the foot showed as a wrong
square from Tosa Reserve's top row. This moves the lamp one up and one right (foot (19,34), head over the path at
(20,32)), clear of Hana at (18,33), and puts the cells it leaves back to grass.

    fix_timah_seam.py TREE [--write]

Never rerun it: it checks the cells are still as install.py left them.
"""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import install as I  # noqa: E402
import mock as M  # noqa: E402
import pieces as P  # noqa: E402
import ts  # noqa: E402
from tsedit import Ed  # noqa: E402

BASE = "9e3d60a980"          # origin/dev before Z7: the palette the install fitted the lamp to


def base_pal6(tree):
    def show(p):
        return subprocess.check_output(["git", "-C", tree.root, "show", f"{BASE}:{p}"]).decode()
    pal = show("data/tilesets/secondary/lilycove/palettes/06.pal").split()
    vals = list(map(int, pal[3:3 + 48]))
    cols = [tuple(vals[i:i + 3]) for i in range(0, 48, 3)]
    try:
        pla = [int(v) for v in show("data/tilesets/secondary/lilycove/palettes/06.pla").split() if v.isdigit()]
    except subprocess.CalledProcessError:
        pla = []
    return cols, pla


def main():
    tree = ts.Tree(sys.argv[1])
    write = "--write" in sys.argv
    ed = Ed(tree, "gTileset_Lilycove")
    prim = tree.ts("gTileset_General")
    lay = I.Layout(tree, "TimahCity_Layout")
    want = {(18, 33): 0x3B8, (19, 33): 0x3BC, (18, 34): 0x3BA, (18, 35): 0x3BB}
    got = {c: lay.mid(*c) for c in want}
    if got != want:
        raise SystemExit(f"cells not as install.py left them: {({c: hex(v) for c, v in got.items()})}")
    cols, pla = base_pal6(tree)
    lp = M.LampPalette(6, cols, pla, free=list(range(10, 16)), extra_pool=M.GENERAL_GREYS)
    mapping = lp.map(M.LAMP_SRC + P.GLASS_LIT, lit=P.GLASS_LIT, lit_slots=(1, 2))
    if [tuple(c) for c in lp.cols] != [tuple(c) for c in ed.pals[6]]:
        raise SystemExit("palette 6 is no longer what install.py made: the mapping would differ")
    for c in want:                                  # the old cells go back to grass, walkable
        lay.set(c[0], c[1], 0x001, coll=0, elev=3)
    x0, y0, foot = 19, 32, (19, 34)
    grounds = {}
    for (c, r) in P.LAMPS["overhang right"]:
        x, y = x0 + c, y0 + r
        grounds[(x, y)] = lay.mid(x, y)
    print("grounds:", {k: hex(v) for k, v in grounds.items()})
    ids = I.unused_ids(tree, ed)
    I.place_lamp(tree, ed, prim, lay, "overhang right", x0, y0, grounds, mapping, 6, ids, foot)
    print(f"{ed.new_tiles} new tiles, {len(ed.free_slots())} tile slots left")
    if write:
        ed.write()
        lay.write()
        print("written")
    else:
        print("dry run (add --write)")


if __name__ == "__main__":
    main()
