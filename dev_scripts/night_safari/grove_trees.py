"""Smugglers' Grove's woods in the Rainforest Trail's small jungle trees (the owner, 25 Dec 2026: "swap smugglers
nook back to the small trees then seeing as that's what the connecting map uses").

General's two-wide trees become General's jungle block, as ns.Board draws "jungle": 0x0C6 where the cell below is
also tree, 0x016/0x017 along the woods' bottom edge. The canopy tips those trees hung over the ground above them
go back to that ground. Crates, path and clearing are left as they are; the border is jungle too.

    .venv/bin/python -B dev_scripts/night_safari/grove_trees.py            # counts only
    .venv/bin/python -B dev_scripts/night_safari/grove_trees.py --write

Running it again changes nothing.
"""
import os
import struct
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
LAYOUT = os.path.join(ROOT, "data", "layouts", "NightSafari_SmugglersGrove")
W, H = 40, 28

TREES = {0x1D4, 0x1D5, 0x1D6, 0x1D7, *range(0x1DC, 0x1E8), 0x1EC, 0x1ED, 0x1F2, 0x1F3}   # General's two-wide tree
TIPS = {0x1CE: 0x001, 0x1CF: 0x001, 0x1EA: 0x129, 0x1EB: 0x129, 0x1F4: 0x128, 0x1F5: 0x128}  # canopy tip -> its ground
JUNGLE, JUNGLE_FOOT = 0x0C6, (0x016, 0x017)


def main():
    write = "--write" in sys.argv
    path = os.path.join(LAYOUT, "map.bin")
    cells = list(struct.unpack("<%dH" % (W * H), open(path, "rb").read()))
    mid = lambda x, y: cells[y * W + x] & 0x3FF  # noqa: E731
    tree = lambda x, y: y >= H or mid(x, y) in TREES or mid(x, y) in (JUNGLE, *JUNGLE_FOOT)  # noqa: E731
    left = [m for m in set(c & 0x3FF for c in cells) if 0x1C0 <= m < 0x200 and m not in TREES and m not in TIPS]
    assert not left, ("tree pieces this doesn't know", [hex(m) for m in left])
    out, n_tree, n_tip = list(cells), 0, 0
    for y in range(H):
        for x in range(W):
            c = cells[y * W + x]
            m = c & 0x3FF
            if m in TREES:
                assert c >> 10 & 3, ("a walkable tree cell", x, y)
                new = JUNGLE if tree(x, y + 1) else JUNGLE_FOOT[x % 2]
                out[y * W + x] = new | (c & ~0x3FF)
                n_tree += 1
            elif m in TIPS:
                assert not c >> 10 & 3, ("a tip on a blocked cell", x, y)
                out[y * W + x] = TIPS[m] | (c & ~0x3FF)
                n_tip += 1
    print("tree cells %d, tips put back to their ground %d" % (n_tree, n_tip))
    bpath = os.path.join(LAYOUT, "border.bin")
    border = struct.unpack("<4H", open(bpath, "rb").read())
    if write:
        open(path, "wb").write(struct.pack("<%dH" % (W * H), *out))
        open(bpath, "wb").write(struct.pack("<4H", *(JUNGLE | (b & ~0x3FF) for b in border)))
        print("written")


if __name__ == "__main__":
    main()
