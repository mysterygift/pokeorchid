"""The carriage with Palm and the player on the bench, by day, in the evening and at night, and the train it's the inside of.

usage: .venv/bin/python dev_scripts/train_carriage/mockup.py [out.png]
"""
import os
import sys

from PIL import Image

import art

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
PEOPLE = os.path.join(ROOT, "graphics", "object_events", "pics", "people")


def person(path):
    a = Image.open(os.path.join(PEOPLE, path))
    pal, o = a.getpalette(), Image.new("RGBA", (16, 32))
    for y in range(32):
        for x in range(16):
            v = a.getpixel((x, y)) & 15
            if v:
                o.putpixel((x, y), tuple(pal[v * 3:v * 3 + 3]) + (255,))
    return o


def train():
    a = Image.open(os.path.join(ROOT, "graphics", "train", "train.png")).convert("RGBA")
    back, o = a.getpixel((0, 0)), Image.new("RGBA", (192, 64))
    for i in range(3):
        o.paste(a.crop((0, 64 * i, 64, 64 * i + 64)), (64 * i, 0))
    for y in range(64):
        for x in range(192):
            if o.getpixel((x, y)) == back:
                o.putpixel((x, y), (0, 0, 0, 0))
    return o


def main(out):
    shots = []
    for sky in art.SKIES:
        im = Image.new("RGB", (art.W, art.H))
        im.putdata([c for row in art.flat(art.room(0, sky)) for c in row])
        for who, x in (("brendan/walking.png", 7), ("prof_birch.png", 8)):
            p = person(who)
            im.paste(p, (x * 16, 4 * 16), p)
        shots.append(im.crop((24, 40, 216, 128)))
    o = Image.new("RGB", (192, 88 * 3 + 48))
    for i, im in enumerate(shots):
        o.paste(im, (0, 88 * i))
    t = train()
    o.paste(t, (0, 88 * 3 - 18), t)
    o.resize((o.width * 4, o.height * 4), 0).save(out)


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "mockups", "02_carriage_small.png"))
