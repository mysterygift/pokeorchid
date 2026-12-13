"""Fare gate flap options: raised paddles that come out of the grey face of the gate blocks.

The flaps now sit at waist height: they start on the grey face, have a front edge of their own, and
throw a shadow that is clear of them. The lower flap is nearer the viewer than someone in the gate, so
it goes in the top layer and draws over their feet. Option A was installed (concourse.gate_flaps); "NOW"
is whatever the tileset holds, so it shows option A from then on. Nothing is exported.

usage: .venv/bin/python dev_scripts/station_tileset/mockup_flaps.py out.png
"""
import sys

from PIL import Image, ImageDraw

import mockup_fare_gates as G
from concourse import BLUE, BLUE_D, GREEN, OUT, P0, P1, P_HI, S1, S2, S3, SHADOW, WHITE

CX0, CX1, CY0, CY1 = 2, 7, 2, 7                         # map cells shown
GX, GATES, BLOCKS = 4, (3, 5), (2, 4, 6)


class Layer:
    """Canvas in map pixels, clipped to nothing: one for under the player, one for over."""

    def __init__(self):
        self.px = {}

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.px[x, y] = c


def tall_block(t, x, y):
    """Gate block with a deeper grey face: rows 0-6 top, 7 lip, 8-14 front."""
    t.rect(x, y, x + 15, y + 15, OUT)
    t.rect(x + 1, y, x + 14, y, S2)
    t.rect(x + 1, y + 1, x + 14, y + 6, S3)
    t.rect(x + 1, y + 1, x + 14, y + 1, WHITE)
    t.rect(x + 1, y + 1, x + 1, y + 6, WHITE)
    t.rect(x + 4, y + 2, x + 9, y + 5, BLUE_D)
    t.rect(x + 5, y + 3, x + 8, y + 4, BLUE)
    t.rect(x + 11, y + 3, x + 12, y + 4, GREEN)
    t.rect(x + 1, y + 7, x + 14, y + 7, S1)
    t.rect(x + 1, y + 8, x + 13, y + 14, S2)
    t.rect(x + 14, y + 8, x + 14, y + 14, S1)


def paddle(t, x0, x1, y0, y1, face):
    """Raised panel running north-south: lit top y0..y1, then its front edge, `face` rows deep."""
    t.rect(x0, y0, x0, y1 + face, S1)
    t.rect(x1, y0, x1, y1 + face, OUT)
    t.rect(x0 + 1, y0, x1 - 1, y1, BLUE)
    t.rect(x0 + 1, y0, x0 + 1, y1, WHITE)
    if face:
        t.rect(x0 + 1, y1, x1 - 1, y1, WHITE)
        t.rect(x0 + 1, y1 + 1, x1 - 1, y1 + face, BLUE_D)
        t.rect(x0 + 1, y1 + face + 1, x1 - 1, y1 + face + 1, OUT)


def gate(under, over, sh, x, y, opened, o):
    """One gate; y = top of the gate tile. o: x0/x1 paddle sides, top = row the paddle leaves the grey
    face on, face = front edge depth, slot = draw the dark slot it slides out of."""
    x0, x1, top, face = x + o["x0"], x + o["x1"], y + o["top"], o["face"]
    end = y - 2 if opened else y + 3                    # last lit row of the upper paddle
    if o["slot"]:
        under.rect(x0 - 1, top - 1, x1 + 1, y - 2, OUT)
    paddle(under, x0, x1, top, end, face)
    lift = o["lift"]                                    # floor shadow, clear of the paddle
    sh.rect(x0 + 2, y, x1 + 2, end + face + 1 + lift, SHADOW)
    start = y + 13 if opened else end + face + 2        # lower paddle: only its top shows
    paddle(over, x0, x1, start + 1, y + 15, 0)
    over.rect(x0 + 1, start, x1 - 1, start, S1)
    over.rect(x0 + 1, start + 1, x1 - 1, start + 1, WHITE)
    sh.rect(x1 + 1, start + lift, x1 + 2, y + 15, SHADOW)


OPTIONS = (
    ("A: slim paddles", dict(x0=5, x1=10, top=-5, face=3, lift=2, slot=False, tall=False)),
    ("B: broader paddles, sliding out of a dark slot", dict(x0=4, x1=11, top=-3, face=3, lift=2, slot=True, tall=False)),
    ("C: as B, with taller gate blocks", dict(x0=4, x1=11, top=-4, face=4, lift=2, slot=True, tall=True)),
)


def scene(o, opened, px):
    """px = the player's map column."""
    img = Image.new("RGB", ((CX1 - CX0) * 16, (CY1 - CY0) * 16))
    for y in range(CY0, CY1):
        for x in range(CX0, CX1):
            m = G.CELLS[y * G.W + x] & 0x3FF
            if o is None and opened and (x, y) == (GX, 5):
                m = 0x2D2
            if o and x == GX and y in GATES:
                m = G.CELLS[y * G.W + GX - 1] & 0x3FF    # plain paving, same row
            G.PAIR.render_meta(img, m, (x - CX0) * 16, (y - CY0) * 16)
    under, over, sh = Layer(), Layer(), Layer()
    if o:
        for by in BLOCKS if o["tall"] else ():
            tall_block(under, GX * 16, by * 16)
        for gy in GATES:
            gate(under, over, sh, GX * 16, gy * 16, opened and gy == 5, o)

    def put(layer, shade=False):
        for (x, y), c in layer.px.items():
            p = (x - CX0 * 16, y - CY0 * 16)
            if not shade or img.getpixel(p) in (P_HI, P0, P1):
                img.putpixel(p, c)
    put(sh, True)
    put(under)
    s = G.sprite(2)
    img.paste(s, ((px - CX0) * 16, (5 - CY0) * 16 - 16), s)
    put(over)
    return img


def main(out):
    s, lab, gap = 4, 26, 12
    panels = (("NOW", None),) + OPTIONS
    w, h = (CX1 - CX0) * 16 * s, (CY1 - CY0) * 16 * s
    pw = w * 3 + 8
    sheet = Image.new("RGB", (pw * 2 + gap, (h + lab) * 2), (32, 32, 40))
    d = ImageDraw.Draw(sheet)
    for i, (name, o) in enumerate(panels):
        x, y = i % 2 * (pw + gap), i // 2 * (h + lab)
        d.text((x + 8, y + 7), name + "   (shut / player in the open gate / open, player through)", fill=(255, 255, 255))
        for j, (opened, px) in enumerate(((False, GX + 1), (True, GX), (True, GX - 1))):
            sheet.paste(scene(o, opened, px).resize((w, h), 0), (x + j * (w + 4), y + lab))
    sheet.save(out)


if __name__ == "__main__":
    main(sys.argv[1])
