#!/usr/bin/env python3
"""Mt. Drake edge, part 4: the five edge pieces 0x3D4-0x3D8 draw from the same tile slots (423-437) in all three tilesets
that hold them: gTileset_Tiksi (the West Face), gTileset_DrakeCamp (North Face) and gTileset_TiksiDesert (Route 403).
Crossing a map join keeps the squares already on screen with their old tile numbers while the new tileset loads, so
the numbers must agree, not just the pictures (dev_scripts/tiksi/seams.py checks this). TiksiDesert's copy already
sits in 423-437 (part 3), because its 220-238 are taken; Tiksi and DrakeCamp grow to 448 slots and move theirs there,
and their old slots 220-238, used by nothing else, are cleared. Run after parts 1-3. Close Porymap first.

    .venv/bin/python dev_scripts/z2_fixes/art/repairs/install_drake_slots.py [--write]
"""
import os, struct, sys
import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "..", ".."))
SEC = os.path.join(ROOT, "data/tilesets/secondary")
IDS = range(0x3D4, 0x3D9)
OLD = [220, 221, 222, 223, 227, 228, 229, 230, 231, 233, 234, 235, 236, 237, 238]
NEW = list(range(423, 438))
MOVE = dict(zip(OLD, NEW))


def load(d):
    b = open(os.path.join(SEC, d, "metatiles.bin"), "rb").read()
    m = [list(struct.unpack("<8H", b[i:i + 16])) for i in range(0, len(b), 16)]
    img = Image.open(os.path.join(SEC, d, "tiles.png")); assert img.mode == "P"
    return m, img, np.array(img)


def tile(a, s):
    w = a.shape[1] // 8
    return a[s // w * 8:s // w * 8 + 8, s % w * 8:s % w * 8 + 8]


def put(a, s, t):
    w = a.shape[1] // 8
    a[s // w * 8:s // w * 8 + 8, s % w * 8:s % w * 8 + 8] = t


def main(write):
    dm, _, da = load("tiksi_desert")
    want = [dm[i - 512] for i in IDS]
    for d in ("tiksi", "drake_camp"):
        m, img, a = load(d)
        mine = [m[i - 512] for i in IDS]
        if mine == want:
            print(d, "already moved"); continue
        others = {(e & 0x3FF) - 512 for i, x in enumerate(m) if 512 + i not in IDS for e in x if e & 0x3FF >= 512}
        assert not others & set(OLD), "%s: slots %s are used by other pieces" % (d, sorted(others & set(OLD)))
        for x in mine:
            for k, e in enumerate(x):
                if e & 0x3FF >= 512:
                    x[k] = (e & 0xFC00) | (512 + MOVE[(e & 0x3FF) - 512])
        assert mine == want, "%s's pieces differ from TiksiDesert's beyond the slot numbers" % d
        w = a.shape[1] // 8
        while a.shape[0] // 8 * w < NEW[-1] + 1:
            a = np.vstack([a, np.zeros((8, a.shape[1]), a.dtype)])
        for s in NEW:
            assert s >= len(others) or s not in others
            assert tile(a, s).max() == 0, "%s: slot %d isn't blank" % (d, s)
            put(a, s, tile(da, s))
        for s in OLD:
            put(a, s, np.zeros((8, 8), a.dtype))
        for i, x in zip(IDS, mine):
            m[i - 512] = x
        print(d, "pieces moved to slots 423-437; sheet now %d slots" % (a.shape[0] // 8 * w))
        if write:
            out = Image.fromarray(a, "P"); out.putpalette(img.getpalette())
            out.save(os.path.join(SEC, d, "tiles.png"), bits=4, optimize=False)
            open(os.path.join(SEC, d, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *x) for x in m))
    if write:
        print("written")


if __name__ == "__main__":
    main("--write" in sys.argv)
