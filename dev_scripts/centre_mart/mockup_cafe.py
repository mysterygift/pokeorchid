#!/usr/bin/env python3
"""Mockup: the Centre's cafe corner with pieces after Lo8jd's station cafe: a coffee machine on the
counter, a drinks cabinet, and a glass-topped table with plates and blue chairs.
Same footprint and barista spot as now; nothing is installed. Uses the Centre's existing palettes.

Round 2 also redraws the nurse's and the cafe's counters after the station counter in the same map:
coloured top, darker lip, pale inset base. (Round 1, cafe_r1.png, kept the old counters.)

Option B (the Centre's own red) is installed by install_cafe.py. This draws over the room as it was
before that, so restore the tileset and map.bin before re-rendering.

    python mockup_cafe.py      # writes mockups/cafe_r2.png (now / two reds)
"""
import json
import os
import struct
import sys

from PIL import Image, ImageDraw

import centre_interior as CI
from mock import ROOT, Art, Stage, check

sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
from tsio import Pair  # noqa: E402

F = CI.FURN                                         # K W l m d  r1-3  g1-3  y o
HERE = os.path.dirname(os.path.abspath(__file__))

# Seen from above and in front: round hopper lid on top, dark front with the brew light below.
MACHINE = """
.....KKKKKK.....
...KKWWWWWWKK...
..KWWWWWWWWWlK..
.KWWWWWWWKWKWlK.
.KWWWWWWWWKWWlK.
.KlWWWWWWKWKllK.
.KmlWWWWWWWllmK.
..KmllllllllmK..
..KdKKmmmmKKdK..
..KldmKKKKmddK..
..KlmmmmmmmddK..
..KlmKKKKKKmdK..
..KlKKKKKKKKdK..
..KmKKyKKoKKdK..
..KmKKKyyKKKdK..
..KmdKKKKKKddK..
..KmdKWWWKdddK..
..KmmKWbWKdddK..
..KKmmKKKmddKK..
...KKKKKKKKKK...
"""
# Supplied by the owner, traced pixel for pixel (h light, n shade and the lit outline, K dark outline).
CHAIR = """
.nnn........
Khhhn.......
Khhhn.......
Khhhn.......
Khhhnnnnnnn.
Khhhnhhhhhhn
Khhhnhhhhhhn
KnnnKhhhhhhn
KnnnKhhhhhhn
KnnnKhhhhhhn
.KKKnhhhhhhn
..KnnnnnnnnK
..KnnnnnnnnK
..KKKKKKKKKK
..KnK....KnK
...K......K.
"""
PLATE = """
...KKKKKK...
.KKWWWWWWKK.
.KWWlWWlWWK.
KWWllyylWWWK
KWlWyoyylWmK
KWWlllllWWmK
KWWWWWWWWmmK
.KlWWWWWmmK.
.KKllmmmmKK.
...KKKKKK...
"""


def table(t, x0, y0):
    """32x24: glass top in a white frame, short front edge, two legs."""
    t.rect(x0, y0, x0 + 31, y0 + 19, F["K"])
    t.rect(x0 + 1, y0 + 1, x0 + 30, y0 + 15, F["W"])
    t.rect(x0 + 3, y0 + 3, x0 + 28, y0 + 13, F["m"])
    t.rect(x0 + 4, y0 + 4, x0 + 28, y0 + 13, F["g1"])
    for sx in (x0 + 8, x0 + 21):                    # slanted glints in the glass
        for i in range(8):
            t.put(sx + 7 - i, y0 + 5 + i, F["W"])
            t.put(sx + 6 - i, y0 + 5 + i, F["W"])
    t.rect(x0 + 1, y0 + 16, x0 + 30, y0 + 16, F["l"])
    t.rect(x0 + 1, y0 + 17, x0 + 30, y0 + 18, F["m"])
    for lx in (x0 + 1, x0 + 26):
        t.rect(lx, y0 + 19, lx + 4, y0 + 23, F["K"])
        t.rect(lx + 1, y0 + 19, lx + 3, y0 + 22, F["d"])


def drinks(t, x0, y0):
    """Open-fronted drinks cabinet against the right wall, seen side-on: glass to the left."""
    t.rect(x0, y0, x0 + 15, y0 + 23, F["K"])
    t.rect(x0 + 1, y0 + 1, x0 + 14, y0 + 4, F["W"])              # top
    t.hline(x0 + 1, x0 + 14, y0 + 5, F["m"])
    t.rect(x0 + 1, y0 + 6, x0 + 3, y0 + 18, F["g1"])             # glass edge
    t.vline(x0 + 3, y0 + 6, y0 + 18, F["g2"])
    t.rect(x0 + 4, y0 + 6, x0 + 14, y0 + 18, F["l"])
    for sy, cols in ((y0 + 6, ("r2", "y", "r2")), (y0 + 12, ("g2", "r1", "g2"))):
        for i, c in enumerate(cols):
            x = x0 + 5 + i * 3
            t.rect(x, sy, x + 1, sy + 4, F[c])
            t.hline(x, x + 1, sy, F["W"])
            t.hline(x, x + 1, sy + 4, F["d"])
        t.hline(x0 + 4, x0 + 14, sy + 5, F["m"])
    t.rect(x0 + 1, y0 + 19, x0 + 14, y0 + 22, F["m"])            # base
    t.hline(x0 + 1, x0 + 14, y0 + 19, F["W"])
    t.hline(x0 + 3, x0 + 12, y0 + 21, F["d"])


# Supplied by the owner, pixel for pixel (its soft top edge and the last row of its shadow are
# left out: they would land on the counter's outline and lip).
# Palette 10, whose vanilla greys are the nearest to the original's.
COFFEE = """
.KWWWK...
KWgggWK..
KWKKKWWK.
KWKKKWKWK
KgWWWgKWK
KgggggWK.
.KgggKK..
..KKKss..
"""
FLOWERS = """
...UU..UU...
..UWWrUWWU..
.UWrWWWUWUU.
.rWWrWrWWUr.
.WrWWrWWrWW.
..rWrWWrWr..
.V.vrWWrv.V.
..vvVvvVvv..
.KKtVvVTTKK.
KbttTTTTBBbK
.KbTTTTBBbK.
...KKKKKK...
"""
D = CI.DECO                                         # K W l  y g v V  U  t T B b  o r m
#        edge highlight, top, lip, base lit / mid / shade
CORAL = dict(K=F["K"], e=F["y"], top=F["r1"], lip=F["r2"], W=F["W"], l=F["l"], m=F["m"])
RED = dict(K=F["K"], e=F["r1"], top=F["r2"], lip=F["r3"], W=F["W"], l=F["l"], m=F["m"])
BROWN = dict(K=D["K"], e=D["t"], top=D["B"], lip=D["b"], W=D["W"], l=D["l"], m=D["m"])


def counter(t, c, x0, x1, right_arm):
    """Counter on map rows 2-3 (y 32-63) with a 16 px arm on the left, and one on the right or,
    without right_arm, running into the right wall."""
    arms = [x0] + ([x1 - 15] if right_arm else [])
    for a in arms:
        t.rect(a, 32, a + 15, 49, c["K"])
        t.rect(a + 1, 33, a + 14, 49, c["top"])
        t.vline(a + 1, 33, 56, c["e"])
        t.vline(a + 14, 33, 48, c["lip"])
    t.rect(x0, 48, x1, 63, c["K"])
    t.rect(x0 + 1, 49, x1 - 1, 56, c["top"])
    for a in arms:                                  # open the corners where the arms meet the front
        t.rect(a + 1, 48, a + 14, 49, c["top"])
    t.vline(x0 + 1, 33, 56, c["e"])
    if right_arm:
        t.vline(x1 - 14, 33, 48, c["e"])
        t.vline(x1 - 1, 33, 56, c["lip"])
    t.rect(x0 + 1, 57, x1 - 1, 58, c["lip"])
    t.rect(x0 + 2, 60, x1 - (2 if right_arm else 0), 62, c["l"])
    for x in range(x0 + 2, x1 - 1):                 # the shadow line breaks up, as in the reference
        if (x - x0) % 8 in (0, 1, 2):
            t.put(x, 59, c["m"])
    t.hline(x0 + 2, x1 - (2 if right_arm else 0), 62, c["m"])
    ends = [(x0, 1)] + ([(x1, -1)] if right_arm else [])
    for ex, s in ends:                              # white end panel and the cut corner
        t.put(ex + s, 60, c["W"]), t.put(ex + s, 61, c["W"])
        t.put(ex + 2 * s, 60, c["W"]), t.put(ex + 2 * s, 61, c["W"]), t.put(ex + 2 * s, 62, c["W"])
        t.put(ex + 4 * s, 60, c["m"]), t.put(ex + 4 * s, 61, c["m"])
    if not right_arm:
        t.vline(x1, 49, 56, c["top"]), t.vline(x1, 57, 58, c["lip"])


def paper(t, x, y):
    t.rect(x, y, x + 9, y + 4, F["W"])
    t.hline(x, x + 9, y + 5, F["m"])


FLOOR, FLOOR_BACK = 0x221, 0x217                    # plain floor; floor in the wall's shadow


def scene(red):
    """red = None: as installed."""
    pair = Pair("primary/building", "secondary/orchid_centre")
    layout = next(l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
                  if l.get("id") == "LAYOUT_POKEMON_CENTER_1F")
    raw = open(os.path.join(ROOT, layout["blockdata_filepath"]), "rb").read()
    cells = [c & 0x3FF for c in struct.unpack("<140H", raw)]
    if red:                                         # clear the table, its stools and the urn
        for x, y in [(x, y) for y in (6, 7) for x in (10, 11, 12, 13)] + [(10, 8), (11, 8), (12, 8)]:
            cells[y * 14 + x] = FLOOR
        cells[2 * 14 + 13] = FLOOR_BACK
    im = Image.new("RGB", (224, 160))
    for i, c in enumerate(cells):
        pair.render_meta(im, c, i % 14 * 16, i // 14 * 16)
    if red:
        for x0, x1 in ((164, 174), (178, 206), (210, 220)):   # baked floor shadows
            for y in range(126, 129):
                for x in range(x0, x1 + 1):
                    c = im.getpixel((x, y))
                    im.putpixel((x, y), CI.SHADE.get(c, c))
        pals = {"pal %d" % k: {i: c for i, c in enumerate(pair.pal(k)[1:16]) if any(c)} for k in (8, 9, 10)}
        pals["pal 8"].update({14: F["c1"], 15: F["c2"]})
        layers = {"counters (bottom layer)": Art(224, 160), "props (top layer)": props()}
        counters = layers["counters (bottom layer)"]
        counter(counters, red, 64, 159, True)
        counter(counters, BROWN, 176, 223, False)
        for a in layers.values():
            im.paste(a.image(), (0, 0), a.image())
        check(layers, pals, "counters + cafe")
    st = Stage(im)
    st.npc("nurse.png", "npc_1.pal", 0, 7, 2)
    st.npc("old_man.png", "npc_4.pal", 0, 12, 2)
    st.npc("brendan/walking.png", "brendan.pal", 1, 10, 4)
    return st.render().convert("RGB").crop((32, 0, 224, 144))


def props():
    """Everything standing on the counters, and the dining set."""
    top = Art(224, 160)
    legend = dict(F, h=F["g1"], g=F["g2"], B=F["g3"], b=F["r3"])
    top.stamp(D, FLOWERS, 66, 42)
    top.stamp(D, FLOWERS, 146, 42)
    paper(top, 84, 50)
    top.stamp({"K": F["K"], "y": F["y"], "o": F["o"], "W": F["W"]}, "..KK..\n.KyyK.\nKyWyoK\nKyyyoK\nKKKKKK", 131, 50)
    top.stamp(legend, MACHINE, 176, 26)
    drinks(top, 208, 24)
    coffee = dict(K=(80, 80, 104), W=(248, 248, 248), g=(200, 200, 192), s=(144, 144, 144))
    top.stamp(coffee, COFFEE, 180, 49)
    top.stamp(coffee, COFFEE, 196, 49)
    top.stamp(D, CI.JAR, 214, 48)
    table(top, 176, 103)                            # dining set, on the old table's row
    top.stamp(legend, PLATE, 180, 105)
    top.stamp(legend, PLATE, 193, 108)
    chair = dict(K=F["K"], h=F["c1"], n=F["c2"])
    top.stamp(chair, CHAIR, 163, 112)
    top.stamp(chair, CHAIR, 209, 112, flip=True)
    return top


def main():
    s, lab = 4, 26
    shots = (("Now", None), ("A: coral top, as in the picture", CORAL), ("B: the Centre's own red", RED))
    ims = [scene(c) for _, c in shots]
    w, h = ims[0].width * s, ims[0].height * s
    out = Image.new("RGB", (w * 2 + 12, (h + lab) * 2), (32, 32, 40))
    d = ImageDraw.Draw(out)
    for (im, (name, _), (i, j)) in zip(ims, shots, ((0, 0), (0, 1), (1, 1))):
        x, y = i * (w + 12), j * (h + lab)
        d.text((x + 8, y + 7), name, fill=(255, 255, 255))
        out.paste(im.resize((w, h), 0), (x, y + lab))
    for i, box in enumerate(((30, 26, 158, 68), (140, 26, 192, 68))):   # A's counters, close up
        zoom = ims[1].crop(box)
        out.paste(zoom.resize((zoom.width * 6, zoom.height * 6), 0), (w + 12, lab + i * 270))
    d.text((w + 20, 7), "A, close up: nurse's counter, cafe counter", fill=(255, 255, 255))
    out.save(os.path.join(HERE, "mockups", "cafe_r2.png"))


if __name__ == "__main__":
    main()
