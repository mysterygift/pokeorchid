"""Farmer M with open eyes (owner, 2026-12-27), on top of smile_and_plain.py. Edits the pixels in graphics/.
    open_eyes.py             mock-ups into out/
    open_eyes.py --write 1   installs battle eyes 1, 2 or 3, and the walking sprite's"""
import os
import sys

from PIL import Image

import farmers as V1
from smile_and_plain import FRONT, PEOPLE, put

OW = os.path.join(PEOPLE, "farmer_m.png")
# (x, y, row): the far eye starts at x 30, the near one at x 35. 4 brow, f pupil, d white. Built as vanilla's Youngster, Camper and
# Pokemon Breeder: pupils two tall on the inside, whites on the outside
EYES = {
    "1": [(30, 15, "43"), (30, 16, "df"), (30, 17, "df"), (35, 15, "34"), (35, 16, "fd"), (35, 17, "fd")],      # short brows
    "2": [(30, 15, "44"), (30, 16, "df"), (30, 17, "df"), (35, 15, "444"), (35, 16, "fd"), (35, 17, "fd")],     # full lids
    "3": [(30, 15, "44"), (30, 16, "df"), (30, 17, "2f"), (35, 15, "444"), (35, 16, "fd"), (35, 17, "f2")],     # full lids, smaller whites
}


def front(k):
    im = Image.open(FRONT)
    assert [im.getpixel((x, 16)) for x in (30, 31, 35, 36)] == [4] * 4, "the eyes have already been changed"
    for x, y, row in EYES[k]:
        put(im, x, y, row)
    return im


def walk():
    """pupils two tall, in the same columns as the vanilla Camper's"""
    im = Image.open(OW)
    for i, view in enumerate(V1.VIEW):
        y = 18 + (i >= 3)
        if view == "down":
            put(im, 16 * i + 4, y, "21a11a23")
            put(im, 16 * i + 4, y + 1, "21a11a23")
        elif view == "left":
            put(im, 16 * i + 3, y, "2a13")
            put(im, 16 * i + 3, y + 1, "2a12")
    return im


if __name__ == "__main__":
    ow = walk()
    if sys.argv[1:2] == ["--write"]:
        front(sys.argv[2]).save(FRONT, bits=4)
        ow.save(OW, bits=4)
    else:
        for k in EYES:
            front(k).save(os.path.join(V1.OUT, "farmer_m_eyes_%s.png" % k), bits=4)
        ow.save(os.path.join(V1.OUT, "farmer_m_eyes_ow.png"), bits=4)
