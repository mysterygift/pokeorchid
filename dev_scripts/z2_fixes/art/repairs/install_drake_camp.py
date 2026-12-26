#!/usr/bin/env python3
"""Mt. Drake edge, part 2: gTileset_DrakeCamp gets the West Face's five new edge pieces (0x3D4-0x3D8) at the same ids,
drawn from the same tile slots (220-238, blank and unreferenced in both sets), because North Face (DrakeCamp) draws
West Face's columns 26-27 across the map join with its own tileset. Run after install_drake.py. Palettes untouched
(DrakeCamp's 09 is Tiksi's). Close Porymap first.

    .venv/bin/python dev_scripts/z2_fixes/art/repairs/install_drake_camp.py [--write]
"""
import os, struct, sys
import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "..", ".."))
T = os.path.join(ROOT, "data/tilesets/secondary/tiksi")
C = os.path.join(ROOT, "data/tilesets/secondary/drake_camp")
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
    tm, ta, cm, ca = metas(T), attrs(T), metas(C), attrs(C)
    assert len(cm) == 427 and len(ca) == 427, "DrakeCamp has changed since this was written (%d metatiles)" % len(cm)
    new = [tm[i - 512] for i in IDS]
    slots = sorted({(e & 0x3FF) - 512 for m in new for e in m if e & 0x3FF >= 512})
    used = {(e & 0x3FF) - 512 for m in cm for e in m if e & 0x3FF >= 512}
    ti = np.array(Image.open(os.path.join(T, "tiles.png")))
    cimg = Image.open(os.path.join(C, "tiles.png")); assert cimg.mode == "P"
    ci = np.array(cimg)
    for s in slots:
        assert s not in used and s < 496, "slot %d is in use in DrakeCamp" % s
        assert tile(ci, s).max() == 0, "slot %d isn't blank in DrakeCamp" % s
        w = ci.shape[1] // 8
        ci[s // w * 8:s // w * 8 + 8, s % w * 8:s % w * 8 + 8] = tile(ti, s)
    pad = (IDS[0] - 512) - len(cm)
    cm += [[0] * 8] * pad + new
    ca += [0] * pad + [ta[i - 512] for i in IDS]
    print("tile slots", slots, "| metatiles 0x%X-0x%X (+%d blank before them)" % (IDS[0], IDS[-1], pad))
    if write:
        out = Image.fromarray(ci, "P"); out.putpalette(cimg.getpalette())
        out.save(os.path.join(C, "tiles.png"), bits=4, optimize=False)
        open(os.path.join(C, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m in cm))
        open(os.path.join(C, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(ca), *ca))
        print("written")


if __name__ == "__main__":
    main("--write" in sys.argv)
