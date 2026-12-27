"""Farmer M after the owner's notes of 2026-12-27: a smaller smile, and a walking sprite without the hoe, for everyone (the battle sprite keeps it).

Works from the pixels in graphics/, so run it once: the smile rows are checked against the old ones before anything is changed.
.venv/bin/python -B dev_scripts/trainer_classes/farmers/smile_and_plain.py        mock-ups into out/
.venv/bin/python -B dev_scripts/trainer_classes/farmers/smile_and_plain.py --write B   installs mouth A, B or C"""
import os
import sys

from PIL import Image

import farmers as V1
import v3 as V3

ROOT = os.path.abspath(os.path.join(V1.HERE, "..", "..", ".."))
FRONT = os.path.join(ROOT, "graphics/trainers/front_pics/farmer_m.png")
PEOPLE = os.path.join(ROOT, "graphics/object_events/pics/people")
OLD = {18: (30, "21121112234"), 19: (30, "34555554234"), 20: (31, "245554234")}
MOUTHS = {
    "A": {18: (30, "21121112234"), 19: (30, "32144412234"), 20: (31, "222222234")},      # a short closed line
    "B": {18: (30, "21121142234"), 19: (30, "32144422234"), 20: (31, "222322234")},      # the same, one corner turned up, lip shade
    "C": {18: (30, "21121112234"), 19: (30, "32455422234"), 20: (31, "223442234")},      # a small open smile
}


def put(im, x, y, row):
    for i, v in enumerate(row):
        im.putpixel((x + i, y), int(v, 16))


def front(which):
    im = Image.open(FRONT)
    for y, (x, row) in OLD.items():
        assert "".join("%x" % im.getpixel((x + i, y)) for i in range(len(row))) == row, "the smile has already been changed"
    for y, (x, row) in MOUTHS[which].items():
        put(im, x, y, row)
    return im


def calm(im):
    """the walking sprite's white grin becomes two shaded pixels"""
    for i, view in enumerate(V1.VIEW):
        y = 20 + (i >= 3)
        if view == "down":
            put(im, 16 * i + 6, y, "2332")
        elif view == "left":
            put(im, 16 * i + 4, y, "32")
    return im


def plain():
    real = V1.stamp
    keep = V1.ow

    def no_props(base, colour, heads, hat, props, hat_y=9):
        return keep(base, colour, heads, hat, lambda *a: None, hat_y)
    V1.ow = no_props
    try:
        c = V3.ow_b()
    finally:
        V1.ow, V1.stamp = keep, real
    slots = {v: i + 1 for i, (v, _) in enumerate(V1.PAL["farmer_ow3"])}
    im = Image.open(os.path.join(PEOPLE, "farmer_m.png")).copy()
    im.putdata([0 if v == "." else slots[v] for r in c for v in r])
    return calm(im)


if __name__ == "__main__":
    write = sys.argv[1:2] == ["--write"]
    bare = plain()
    if write:
        front(sys.argv[2]).save(FRONT, bits=4)
        bare.save(os.path.join(PEOPLE, "farmer_m.png"), bits=4)
    else:
        for k in MOUTHS:
            front(k).save(os.path.join(V1.OUT, "farmer_m_smile_%s.png" % k), bits=4)
        bare.save(os.path.join(V1.OUT, "farmer_m_plain_ow.png"), bits=4)
