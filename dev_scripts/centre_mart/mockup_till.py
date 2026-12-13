#!/usr/bin/env python3
"""Mockup: the Mart's checkout machine turned round, so its screen and keys face the clerk and the player sees its back.

The monitor stands at the near edge with its back to us; the keys run away from us beside it. Same 13x14 spot on the counter,
same palette (mart_goods). C (PRICE) was picked and is
mart_depth.TILL now. Writes mockups/till_r1.png; never touches the tileset.

    python mockup_till.py
"""
import os
import sys

from PIL import Image

import install_depth as I
import mart_depth as MD
from mock import ROOT, Stage

sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "tile_depth"))
import depth                                                           # noqa: E402

# the first version, facing the player
FRONT = """
....dddddddK.
....dssssbDK.
....dsWsbbDK.
....dsssbbDK.
.dddDDDDDDDdd
dWWWWllmKllmK
dWKWKWKlllllK
dWWWWWWllllmK
dWKWKWKlKKlmK
dlllllllllllK
dWWWWWWWWWWmK
dllllKKKlllmK
dmmmmmmmmmmdK
.KKKKKKKKKKK.
"""
# turned half round, so the monitor that stood back right is now front left: top edge, then its back, then the foot
BLUE = """
.DDDDDDD.....
DsssssssK....
DsssssssK....
DbbbbbbDKddd.
DbDDDDbDKWWlK
DbbbbbbDKKKlK
DbDDDDbDKWWlK
DbbbbbbDKKKlK
KDDDDDDKKWWlK
dlKddKmmmWWlK
dWWddlWWWWWlK
dWWWWWWWWWWmK
dmmmmmmmmmmdK
.KKKKKKKKKKK.
"""
GREY = BLUE.translate(str.maketrans("Dsb", "dWm"))
# with the little price read-out a shop till shows the customer
PRICE = BLUE.replace("DbDDDDbDKWWlK\nDbbbbbbDKKKlK\nDbDDDDbDKWWlK",
                     "DbKKKKbDKWWlK\nDbKEEKbDKKKlK\nDbKKKKbDKWWlK")


def room(till):
    was, MD.TILL = MD.TILL, till
    art, ts, rows = I.mart(False)                                                # also checks palettes and collision
    MD.TILL = was
    im = Image.new("RGBA", (224, 144))
    im.alpha_composite(art["base"].image()), im.alpha_composite(art["top"].image())
    print("%d tiles of 512, %d metatiles" % (len(ts.bank.tiles), len(ts.meta)))
    st = Stage(im)
    st.npc("mart_employee.png", "npc_1.pal", 0, 1, 2), st.npc("brendan/walking.png", "brendan.pal", 1, 1, 4)
    return st.render().convert("RGB")


if __name__ == "__main__":
    names = ("NOW", "A: BLUE BACK", "B: GREY BACK", "C: PRICE READ-OUT")
    ims = [room(t) for t in (FRONT, BLUE, GREY, PRICE)]
    out = depth.sheet("Checkout machine, turned to face the clerk", "same spot on the counter; 5x, then 12x",
                      [("", [i.crop((0, 8, 80, 88)) for i in ims])], 5, names)
    zoom = [i.crop((28, 38, 50, 60)).resize((264, 264), 0) for i in ims]
    full = Image.new("RGB", (out.width, out.height + 290), (32, 32, 44))
    full.paste(out, (0, 0))
    for k, z in enumerate(zoom):
        full.paste(z, (14 + k * 414, out.height))
    full.save(os.path.join(os.path.dirname(os.path.abspath(__file__)), "mockups", "till_r1.png"))
