"""Before / after sheet for the fare gates, drawn in the Tosa Port gatehouse.
"Before" is whatever the tileset holds now; "after" is concourse.py's art.

usage: .venv/bin/python dev_scripts/station_tileset/mockup_fare_gates.py out.png
"""
import os
import struct
import sys

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "rail_tileset"))
import concourse as C  # noqa: E402
from tsio import ROOT, Pair  # noqa: E402

PAIR = Pair("primary/building", "secondary/urban_interior")
W, H, X1, Y0, Y1 = 14, 11, 8, 1, 9
CELLS = struct.unpack("<%dH" % (W * H), open(os.path.join(ROOT, "data/layouts/TosaPort_Station/map.bin"), "rb").read())
PIECES = {0x2C4: C.gate_cabinet, 0x2C5: C.gate_passage, 0x2C6: C.gate_open, 0x2C7: C.fence_h}


class Block:
    def __init__(self):
        self.px = [[None] * 16 for _ in range(16)]

    def put(self, x, y, c):
        if 0 <= x < 16 and 0 <= y < 16:
            self.px[y][x] = c

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)


def new_art(m):
    """The redrawn metatile, or None when m is not a fare gate piece."""
    v = "B" if m >= 0x2D0 else "A"
    f = PIECES.get(m - 12 if v == "B" else m)
    return f(Block, v).px if f else None


def sprite(frame):
    im = Image.open(os.path.join(ROOT, "graphics/object_events/pics/people/brendan/walking.png"))
    pal = im.getpalette()
    out = Image.new("RGBA", (16, 32))
    for y in range(32):
        for x in range(16):
            i = im.getpixel((frame * 16 + x, y))
            if i:
                out.putpixel((x, y), tuple(pal[i * 3:i * 3 + 3]) + (255,))
    return out


def scene(redraw, opened):
    img = Image.new("RGB", (X1 * 16, (Y1 - Y0) * 16))
    for y in range(Y0, Y1):
        for x in range(X1):
            m = CELLS[y * W + x] & 0x3FF
            if opened and (x, y) == (4, 5):
                m = 0x2D2
            px = new_art(m) if redraw else None
            if px:
                for j in range(16):
                    for i in range(16):
                        img.putpixel((x * 16 + i, (y - Y0) * 16 + j), px[j][i])
            else:
                PAIR.render_meta(img, m, x * 16, (y - Y0) * 16)
    x = 3 if opened else 5                                  # just through the open gate / waiting at the shut one
    s = sprite(2)
    img.paste(s, (x * 16, (5 - Y0) * 16 - 16), s)
    return img


def tile_report():
    seen = {tuple(map(tuple, t)) for t in PAIR.s.tiles}
    cols = {c: i for i, c in reversed(list(enumerate(PAIR.s.pals[12]))) if i}
    new, off = set(), 0
    for f in PIECES.values():
        for v in "AB":
            px = f(Block, v).px
            off += sum(c not in cols for r in px for c in r)
            g = [[cols.get(c, 0) for c in r] for r in px]
            for q in range(4):
                t = tuple(tuple(g[q // 2 * 8 + y][q % 2 * 8:q % 2 * 8 + 8]) for y in range(8))
                fl = [t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1])]
                if not any(k in seen or k in new for k in fl):
                    new.add(t)
    print("palette 12 only, %d off-palette pixels; %d new tiles; %d of 496 in use" % (off, len(new), len(PAIR.s.tiles)))


def main(out):
    pics = [scene(r, o) for r in (False, True) for o in (False, True)]
    w, h, s = pics[0].width, pics[0].height, 4
    sheet = Image.new("RGB", ((w * 2 + 6) * s, (h * 2 + 6) * s + 60), (32, 32, 40))
    d = ImageDraw.Draw(sheet)
    for i, p in enumerate(pics):
        x, y = i % 2 * (w + 6) * s, i // 2 * ((h + 6) * s + 30)
        d.text((x + 8, y + 8), ("AFTER" if i > 1 else "BEFORE") + (", lower gate open" if i % 2 else ", gates shut"), fill=(255, 255, 255))
        sheet.paste(p.resize((w * s, h * s), 0), (x, y + 30))
    sheet.save(out)
    tile_report()


if __name__ == "__main__":
    main(sys.argv[1])
