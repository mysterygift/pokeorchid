#!/usr/bin/env python3
"""Before / after sheets for the Mart and Centre depth pass -> mockups/depth_*.png. Never touches the tilesets.

Both columns are rendered from packed tiles: BEFORE from git HEAD's files, AFTER read back from a dry-run install.

    python mockup_depth.py
"""
import io
import os
import struct
import subprocess
import sys
import tempfile
import zipfile

import install_depth as I
from mock import ROOT, Stage

sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "tile_depth"))
import depth                                                           # noqa: E402

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "mockups")
PATHS = ["data/tilesets/secondary/orchid_mart", "data/tilesets/secondary/orchid_centre", "data/layouts/Mart",
         "data/layouts/PokemonCenter_1F"]
MART_PEOPLE = (("mart_employee.png", "npc_1.pal", 0, 1, 2), ("brendan/walking.png", "brendan.pal", 1, 2, 4),
               ("girl_1.png", "npc_2.pal", 1, 8, 2), ("gentleman.png", "npc_3.pal", 0, 9, 7))
CENTRE_PEOPLE = (("nurse.png", "npc_1.pal", 0, 7, 2), ("old_man.png", "npc_4.pal", 0, 12, 2),
                 ("brendan/walking.png", "brendan.pal", 1, 10, 4), ("woman_1.png", "npc_1.pal", 1, 13, 4),
                 ("little_girl.png", "npc_2.pal", 0, 5, 7))


def head():
    """the rooms as committed"""
    tmp = tempfile.mkdtemp()
    z = subprocess.run(["git", "-C", ROOT, "archive", "--format=zip", "HEAD"] + PATHS, capture_output=True, check=True)
    zipfile.ZipFile(io.BytesIO(z.stdout)).extractall(tmp)
    out = []
    for ts, lay in ((PATHS[0], PATHS[2]), (PATHS[1], PATHS[3])):
        raw = open(os.path.join(tmp, lay, "map.bin"), "rb").read()
        out.append(I.render(I.Pair("primary/building", os.path.join(tmp, ts)), struct.unpack("<%dH" % (len(raw) // 2), raw), 14))
    return out


def people(im, who):
    st = Stage(im)
    for p in who:
        st.npc(*p)
    return st.render().convert("RGB")


if __name__ == "__main__":
    old, new, dith = head(), I.main(False), I.main(False, True)
    mart = [people(a, MART_PEOPLE) for a in (old[0], new[0])]
    centre = [people(a, CENTRE_PEOPLE) for a in (old[1], new[1])]
    depth.sheet("Pokemart", "the shared Mart room, rendered from packed tiles, 4x", [("", mart)], 4).save(
        os.path.join(OUT, "depth_1_mart.png"))
    depth.sheet("Pokemon Centre", "counters, machines, dining set and ferns unchanged, 4x", [("", centre)], 4).save(
        os.path.join(OUT, "depth_2_centre.png"))
    boxes = (("Counter and back shelves", 0, (0, 2, 80, 66)), ("Shelves", 0, (76, 62, 196, 100)),
             ("Coolers, magazines, cash machine", 0, (112, 0, 224, 36)), ("Centre: bench and orchid", 1, (10, 80, 70, 114)),
             ("Centre: cabinet and window", 1, (10, 0, 70, 50)), ("Centre: tablet, cafe wall, stools", 1, (136, 0, 224, 82)))
    depth.sheet("Close up", "6x", [(n, [(old, new)[k][r].crop(b) for k in (0, 1)]) for n, r, b in boxes], 6).save(
        os.path.join(OUT, "depth_3_close.png"))
    b = (76, 58, 196, 100)
    depth.sheet("Shelf tops", "flat, or dithered like the hawker tables, 6x", [("", [new[0].crop(b), dith[0].crop(b)])], 6,
                ("A: FLAT", "B: DITHERED")).save(os.path.join(OUT, "depth_4_tops.png"))
