"""Tycoon Lee's private jet, for the farewell at Changu Airport. 128 x 64, three frames: parked with the stairs down, rolling, flying.
Run: .venv/bin/python -B dev_scripts/juran_casino/jet.py            draws the liveries on the runway into mockups/jet.png
     ... jet.py --install a|b|c    writes graphics/object_events/pics/misc/private_jet.png and its palette"""
import os
import struct
import sys

from PIL import Image, ImageDraw
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, "..", "..")
W, H = 128, 64
# Seen from above as the S.S. Anne is: the whole top lit, the side in flat shade, and most of its greys
# ink, soft ink, white, pale, shade, side, glass, glint, trim's dark, mid and light, metal's dark and light, tyre, shadow
BASE = [(65, 65, 82), (106, 106, 139), (255, 255, 255), (213, 213, 238), (172, 180, 213), (131, 139, 172), (32, 40, 64), (49, 131, 197)]
END = [(48, 48, 56), (74, 74, 99)]
GOLD = [(189, 123, 32), (246, 205, 74)]
LIVERY = {
    "a": ("Jade and gold, as on his cane", BASE + [(24, 90, 74), (41, 148, 115), (131, 213, 172)] + GOLD + END),
    "b": ("Cream and burgundy, like the casino", [(74, 57, 65), (131, 98, 106), (255, 255, 246), (246, 230, 205), (222, 197, 172), (180, 148, 139), (41, 32, 57), (49, 131, 197),
                                                    (98, 24, 49), (164, 41, 74), (230, 123, 139)] + GOLD + END),
    "c": ("Midnight and gold", [(24, 24, 49), (41, 49, 90), (139, 156, 205), (98, 115, 172), (74, 90, 148), (57, 65, 115), (16, 16, 32), (246, 230, 156),
                                (164, 115, 41), (222, 172, 65), (246, 222, 139)] + GOLD + END),
}
INK, SOFT, WHITE, PALE, SHADE, SIDE, GLASS, GLINT, TRIM_D, TRIM, TRIM_L, METAL_D, METAL, TYRE, SHADOW = range(1, 16)


def line(pts, x):
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        if x0 <= x <= x1:
            return y0 + (y1 - y0) * (x - x0) / (x1 - x0)


TOP = [(5, 33), (12, 30), (28, 26), (96, 25), (104, 26), (112, 29), (118, 33), (122, 37)]
EDGE = [(5, 34), (12, 34), (28, 35), (96, 35), (108, 36), (116, 37), (122, 38)]          # where the top turns over into the side
BOTTOM = [(5, 36), (18, 40), (38, 45), (102, 45), (112, 44), (118, 42), (122, 39)]


def frame(kind):
    im = Image.new("P", (W, H), 0)
    d = ImageDraw.Draw(im)

    def part(pts, fill, edge=INK):
        d.polygon(pts, fill=fill, outline=edge)

    def slab(pts, thick, fill, side, edge=INK):
        """a flat thing seen from above, with the edge of it that faces us below"""
        for k in range(thick, 0, -1):
            d.polygon([(x, y + k) for x, y in pts], fill=side, outline=edge if k == thick else side)
        part(pts, fill, edge)
    if kind != "fly":                                              # its shadow, straight down
        d.polygon([(14, 42), (36, 48), (104, 49), (116, 46), (112, 52), (72, 53), (44, 63), (30, 63), (42, 53), (20, 48)], fill=SHADOW)
    # the far wing, its tip and the far engine, behind the body
    slab([(76, 27), (53, 27), (38, 10), (46, 9)], 1, PALE, SIDE, SOFT)
    d.line((75, 26, 47, 10), fill=WHITE), d.line((74, 26, 46, 10), fill=WHITE)
    d.line((58, 26, 42, 10), fill=SHADE)
    part([(46, 9), (38, 10), (35, 3), (39, 3)], TRIM, TRIM_D)
    part([(24, 23), (27, 20), (38, 19), (41, 21), (41, 27), (24, 27)], WHITE, SOFT)
    d.line((38, 20, 38, 26), fill=METAL_D), d.line((39, 20, 39, 26), fill=METAL)
    # the body: the top lit, the side in shade
    for x in range(5, 123):
        t, e, b = (round(line(q, x)) for q in (TOP, EDGE, BOTTOM))
        for y in range(t, b + 1):
            im.putpixel((x, y), INK if y in (t, b) else PALE if y == t + 1 or y == e else WHITE if y < e else SHADE if y == e + 1 else SIDE)
    d.line((122, 37, 122, 39), fill=INK), d.line((5, 33, 5, 36), fill=INK)
    for x in range(10, 121):                                       # the stripe, along the side from nose to tail
        b = round(line(BOTTOM, x))
        y = 41 if x > 30 else round(41 - (30 - x) * .3)
        for k, c in ((0, TRIM), (1, TRIM_D), (2, METAL)):
            if y + k < b:
                im.putpixel((x, y + k), c)
    for x in range(47, 88, 6):                                     # windows, each with a lit sill, as on the ship
        d.rectangle((x, 37, x + 2, 38), fill=GLASS), d.line((x, 39, x + 2, 39), fill=PALE)
    # the windscreen wraps round the front of the nose: two panes facing forwards, then two along the side
    part([(112, 30), (115, 31), (117, 33), (116, 35), (112, 37), (103, 37), (105, 34), (110, 34), (112, 33)], GLASS, GLASS)
    d.line((114, 31, 116, 33), fill=GLINT), d.line((113, 31, 114, 32), fill=GLINT)
    d.line((106, 35, 108, 35), fill=GLINT), d.point(((111, 35), (112, 35)), fill=GLINT)
    d.line((113, 34, 115, 36), fill=PALE), d.line((109, 34, 109, 37), fill=PALE)
    # wheels
    if kind != "fly":
        for x, y in ((62, 48), (105, 46)):
            d.line((x, 45, x, y), fill=SOFT), d.line((x + 1, 45, x + 1, y), fill=SIDE)
            d.rectangle((x - 2, y, x + 3, y + 3), fill=TYRE), d.line((x - 1, y, x + 2, y), fill=SOFT)
    # the fin, with the three waves that are on all his crates, and the tail across the top of it
    part([(32, 27), (12, 31), (5, 11), (16, 10)], SHADE, INK)
    d.line((31, 26, 17, 11), fill=WHITE), d.line((30, 26, 16, 11), fill=PALE)
    for k in range(3):
        for x in range(8 + k, 26):
            y = 15 + k * 4 + (0, 0, 1, 1)[(x + k) % 4]
            if im.getpixel((x, y)) == SHADE and im.getpixel((x, y + 1)) == SHADE:
                im.putpixel((x, y), TRIM), im.putpixel((x, y + 1), TRIM_D)
    part([(19, 9), (7, 9), (1, 1), (7, 1)], PALE, SOFT)
    d.line((18, 8, 8, 2), fill=WHITE)
    slab([(19, 9), (7, 9), (2, 18), (9, 18)], 1, WHITE, SIDE)
    d.line((8, 10, 4, 17), fill=PALE), d.line((11, 10, 6, 17), fill=SHADE)
    # the near engine: a barrel, lit along its top, with the rim of the intake
    part([(19, 30), (22, 27), (38, 26), (42, 28), (42, 35), (38, 38), (22, 36), (19, 34)], WHITE, INK)
    d.rectangle((21, 32, 37, 33), fill=SHADE), d.line((20, 31, 37, 31), fill=PALE), d.rectangle((22, 34, 37, 35), fill=SIDE), d.line((28, 36, 37, 36), fill=SIDE)
    d.line((37, 27, 37, 37), fill=METAL_D), d.rectangle((38, 27, 39, 37), fill=METAL), d.line((38, 35, 39, 35), fill=METAL_D), d.line((38, 36, 39, 36), fill=METAL_D)
    d.rectangle((40, 28, 41, 35), fill=GLASS), d.line((20, 30, 20, 34), fill=SOFT)
    # the door, and the stairs while it's parked
    if kind == "parked":
        d.rectangle((91, 33, 98, 45), fill=INK), d.rectangle((92, 34, 97, 45), fill=TRIM_D), d.line((92, 34, 97, 34), fill=GLASS), d.line((92, 35, 92, 45), fill=GLASS)
        for k in range(5):                                         # each step: its top, and the front below it
            y = 45 + k * 3
            d.rectangle((91, y, 98, y + 1), fill=WHITE if k % 2 == 0 else PALE), d.line((91, y + 2, 98, y + 2), fill=SIDE)
        for x in (90, 99):
            d.line((x, 44, x, 59), fill=METAL), d.point((x, 59), fill=METAL_D)
        d.line((91, 60, 98, 60), fill=INK)
    else:
        d.line((91, 33, 91, 40), fill=SOFT), d.line((98, 33, 98, 40), fill=SOFT), d.line((92, 32, 97, 32), fill=SHADE)
        d.rectangle((94, 37, 95, 38), fill=GLASS), d.line((94, 39, 95, 39), fill=PALE)
    # the near wing, nearly flat on to us
    slab([(80, 41), (49, 41), (25, 59), (36, 59)], 2, WHITE, SIDE)
    d.polygon([(54, 42), (50, 42), (27, 58), (31, 58)], fill=PALE)
    d.line((55, 42, 32, 58), fill=SHADE), d.line((43, 47, 47, 47), fill=SHADE), d.line((35, 53, 38, 53), fill=SHADE)
    d.line((50, 42, 78, 42), fill=PALE), d.line((80, 41, 37, 59), fill=SOFT)
    part([(36, 60), (26, 60), (22, 50), (27, 50)], TRIM, TRIM_D)
    d.line((28, 51, 35, 59), fill=TRIM_L)
    return im


def coloured(im, pal, sc=1):
    out = Image.new("RGBA", im.size)
    out.putdata([(*pal[v - 1], 255) if v else (0, 0, 0, 0) for v in im.tobytes()])
    return out.resize((im.width * sc, im.height * sc), 0)


def sprite(name):
    s = Image.open(os.path.join(ROOT, "graphics/object_events/pics", name))
    p = s.getpalette()
    return s, p


def runway(x0, y0, w, h):
    sys.path[:0] = [os.path.join(ROOT, "dev_scripts/rail_tileset")]
    import tsio
    P = tsio.Pair("primary/general", "secondary/changu_airport")
    m = struct.unpack("<3100H", open(os.path.join(ROOT, "data/layouts/ChanguAirport/map.bin"), "rb").read())
    im = Image.new("RGB", (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            P.render_meta(im, m[(y0 + y) * 50 + x0 + x] & 1023, x * 16, y * 16)
    return im.convert("RGBA")


def person(name, f, flip=False):
    s, p = sprite(f"people/{name}.png")
    c = s.crop((f * 16, 0, f * 16 + 16, 32))
    o = Image.new("RGBA", (16, 32))
    o.putdata([(*p[v * 3:v * 3 + 3], 255) if v else (0, 0, 0, 0) for v in c.tobytes()])
    return o.transpose(Image.FLIP_LEFT_RIGHT) if flip else o


def mockup():
    sys.path.insert(0, HERE)
    from scene import font
    parked, roll, fly = (frame(k) for k in ("parked", "roll", "fly"))
    sc, cw, ch = 3, 15, 10
    sheet = Image.new("RGB", (24 + 3 * (cw * 16 * 2 + 16) + 8, 1010), (30, 28, 44))
    d = ImageDraw.Draw(sheet)
    d.text((24, 14), "Tycoon Lee's private jet", (255, 255, 255), font(30, True))
    d.text((24, 54), "A was picked. The windscreen wraps round the nose. The three waves on the fin are the mark on all his crates. This is one screen of the game at Changu Airport", (190, 186, 214), font(17))
    for i, (k, (name, pal)) in enumerate(LIVERY.items()):
        x = 24 + i * (cw * 32 + 16)
        bg = runway(18, 38, cw, ch)
        bg.alpha_composite(coloured(parked, pal), (40, 76))
        for who, f, flip, px, py in (("hotelier", 2, True, 9, 4), ("policeman", 2, True, 8, 3), ("brendan/walking", 0, False, 7, 4)):
            bg.alpha_composite(person(who, f, flip), (px * 16, py * 16 - 16 + 8))
        d.text((x, 92), f"{k.upper()}. {name}", (255, 255, 255), font(20, True))
        sheet.paste(bg.resize((cw * 32, ch * 32), 0).convert("RGB"), (x, 120))
        for j, f in enumerate((parked, roll, fly)):
            t = Image.new("RGBA", (W, H), (99, 99, 123, 255) if j < 2 else (115, 197, 164, 255))
            t.alpha_composite(coloured(f, pal))
            sheet.paste(t.resize((W * sc, H * sc), 0).convert("RGB"), (x + 40, 456 + j * (H * sc - 10)))
    os.makedirs(os.path.join(HERE, "mockups"), exist_ok=True)
    sheet.save(os.path.join(HERE, "mockups/jet.png"))


def install(k):
    pal = [(115, 197, 164)] + LIVERY[k][1]
    im = Image.new("P", (W, H * 3))                                # one above the other, as it's cut up 64 x 32 at a time
    for i, f in enumerate(("parked", "roll", "fly")):
        im.paste(frame(f), (0, H * i))
    im.putpalette([v for c in pal for v in c])
    im.save(os.path.join(ROOT, "graphics/object_events/pics/misc/private_jet.png"), bits=4)
    with open(os.path.join(ROOT, "graphics/object_events/palettes/private_jet.pal"), "w", newline="") as f:
        f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in pal))


if __name__ == "__main__":
    install(sys.argv[2]) if "--install" in sys.argv else mockup()
