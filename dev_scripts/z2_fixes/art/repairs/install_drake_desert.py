#!/usr/bin/env python3
"""Mt. Drake edge, part 3: gTileset_TiksiDesert gets the West Face's five new edge pieces (0x3D4-0x3D8) at the same ids,
because Route 403 (TiksiDesert) draws West Face's top rows, where (27,1-3) are 0x3D7, across the map join with its own
tileset. TiksiDesert already uses tile slots 220-238, so the 15 tiles go into its free blank slots (9 of them, then a new row
of 16 at the sheet's end) and the copied entries are repointed there. Primary tiles are General_Tiksi's, the same on both sides; palette 09 is Tiksi's.
Run after install_drake.py. Close Porymap first.

    .venv/bin/python dev_scripts/z2_fixes/art/repairs/install_drake_desert.py [--write]
"""
import os, struct, sys
import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "..", ".."))
T = os.path.join(ROOT, "data/tilesets/secondary/tiksi")
D = os.path.join(ROOT, "data/tilesets/secondary/tiksi_desert")
IDS = range(0x3D4, 0x3D9)


def metas(d):
    b = open(os.path.join(d, "metatiles.bin"), "rb").read()
    return [list(struct.unpack("<8H", b[i:i + 16])) for i in range(0, len(b), 16)]


def attrs(d):
    b = open(os.path.join(d, "metatile_attributes.bin"), "rb").read()
    return list(struct.unpack("<%dH" % (len(b) // 2), b))


def tile(a, s):
    w = a.shape[1] // 8
    return a[s // w * 8:s // w * 8 + 8, s % w * 8:s % w * 8 + 8]


def main(write):
    tm, ta, dm, da = metas(T), attrs(T), metas(D), attrs(D)
    assert len(dm) == 357 and len(da) == 357, "TiksiDesert has changed since this was written (%d metatiles)" % len(dm)
    assert open(os.path.join(D, "palettes/09.pal"), "rb").read() == open(os.path.join(T, "palettes/09.pal"), "rb").read()
    new = [list(tm[i - 512]) for i in IDS]
    src = sorted({(e & 0x3FF) - 512 for m in new for e in m if e & 0x3FF >= 512})
    used = {(e & 0x3FF) - 512 for m in dm for e in m if e & 0x3FF >= 512}
    ti = np.array(Image.open(os.path.join(T, "tiles.png")))
    dimg = Image.open(os.path.join(D, "tiles.png")); assert dimg.mode == "P"
    di = np.array(dimg); w = di.shape[1] // 8; n = di.shape[0] // 8 * w
    free = [s for s in range(1, min(n, 496)) if s not in used and tile(di, s).max() == 0]
    while len(free) < len(src):                              # grow the sheet a row of blank tiles at a time
        assert n + w <= 496, "no room below slot 496"
        di = np.vstack([di, np.zeros((8, di.shape[1]), di.dtype)]); free += list(range(n, n + w)); n += w
    remap = dict(zip(src, free))
    for s, d in remap.items():
        di[d // w * 8:d // w * 8 + 8, d % w * 8:d % w * 8 + 8] = tile(ti, s)
    for m in new:
        for k, e in enumerate(m):
            if e & 0x3FF >= 512:
                m[k] = (e & 0xFC00) | (512 + remap[(e & 0x3FF) - 512])
    pad = (IDS[0] - 512) - len(dm)
    dm += [[0] * 8] * pad + new
    da += [0] * pad + [ta[i - 512] for i in IDS]
    print("tiles", remap, "| metatiles 0x%X-0x%X (+%d blank before them)" % (IDS[0], IDS[-1], pad))
    if write:
        out = Image.fromarray(di, "P"); out.putpalette(dimg.getpalette())
        out.save(os.path.join(D, "tiles.png"), bits=4, optimize=False)
        open(os.path.join(D, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m in dm))
        open(os.path.join(D, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(da), *da))
        print("written")


if __name__ == "__main__":
    main("--write" in sys.argv)
