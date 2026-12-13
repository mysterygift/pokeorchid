"""Orchard Avenue's six new shop signs (see docs/orchid/orchard_avenue.md).

Each icon is cut from an existing 24x24 item icon (or the Egg's menu icon, or the ball thrown in battle): trimmed,
sampled down to the hawker centre's 14x10 sign panel and matched to the stall's palette. Nothing is redrawn. The frames
are the hawker centre's own sign tiles. Cafe and Florist keep the hawker centre's kopi and berry signs.

Writes signs.png: one 48x16 sign per row in SIGNS order, RGB, every colour from PALETTES below.

usage: .venv/bin/python dev_scripts/orchard_avenue/signs.py
"""
import os, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts/hawker_tileset"))
import kit as K            # noqa: E402
import art_stalls as H     # noqa: E402

PURPLE = ((104, 64, 144), (152, 104, 192), (208, 176, 232))

# The hawker centre's stall palettes with the dropped dishes' colours replaced by the icons' own. 11 and 12 are
# unchanged. Ramp A is a/A/h, ramp B is g/G/j.
PALETTES = {
    9: K.stall_pal(K.ORANGE, K.GREEN, dict(u=(48, 104, 160), U=(96, 184, 240), c=(248, 248, 176), y=(216, 216, 104))),
    10: K.stall_pal(K.YELLOW, PURPLE, dict(v=(64, 104, 104), V=(88, 136, 136), x=(120, 120, 120), X=(168, 168, 168))),
    11: K.P3,
    12: K.P4,
}
ITEM = "graphics/items/icons/%s.png"
SIGNS = [  # shop, palette, ramp, source, size on the sign, palette colours the icon may use
    ("Raffle", 9, "A", ITEM % "ss_ticket", (14, 10), "KuUlW"),
    ("Salon", 10, "B", ITEM % "ribbon_sweet", (13, 10), "KgGj"),
    ("Dojo", 11, "A", ITEM % "punching_glove", (11, 10), "KaAoW"),
    ("Market", 12, "B", "graphics/balls/poke.png", (10, 10), "KrdlW"),
    ("Antiques", 10, "A", ITEM % "relic_vase", (10, 10), "KvVxX"),
    ("Nursery", 9, "B", "graphics/pokemon/egg/icon_gba.png", (9, 10), "KcygGj"),
]


def cut(path, w, h):
    """the first frame (up to 32x32, square) of an indexed picture, trimmed and sampled to w x h; None = transparent"""
    im = Image.open(os.path.join(ROOT, path))
    side = min(32, *im.size)
    im = im.crop((0, 0, side, side))
    px, pal = im.load(), im.getpalette()
    rows = [[tuple(pal[px[x, y] * 3:px[x, y] * 3 + 3]) if px[x, y] else None for x in range(im.width)]
            for y in range(im.height)]
    ys = [y for y, r in enumerate(rows) if any(r)]
    xs = [x for x in range(im.width) if any(r[x] for r in rows)]
    sw, sh = xs[-1] - xs[0] + 1, ys[-1] - ys[0] + 1
    return [[rows[ys[0] + int((y + .5) * sh / h)][xs[0] + int((x + .5) * sw / w)] for x in range(w)] for y in range(h)]


def nearest(c, colours):
    return min(colours, key=lambda p: 2 * (c[0] - p[0]) ** 2 + 4 * (c[1] - p[1]) ** 2 + 3 * (c[2] - p[2]) ** 2)


def match(c, leg, colours):
    """an icon's colour -> the nearest of the palette colours it may use; its outline -> the kit's"""
    return leg["K"] if max(c) < 90 else nearest(c, [leg[k] for k in colours])


def sign(pal, ramp, path, size, colours):
    """a whole 48x16 sign; path None = no icon"""
    leg, names = PALETTES[pal], H.RAMP[ramp]
    out = Image.new("RGB", (48, 16), leg["K"])
    for col, part in enumerate((H.SIGN_L, H.SIGN_M, H.SIGN_R)):
        for y, row in enumerate(part.strip("\n").split("\n")):
            for x, ch in enumerate(row):
                if ch != ".":
                    # the art's first line is blank, so row 0 is the strip above the sign
                    out.putpixel((col * 16 + x, y), leg[names.get(ch, ch)])
    icon = cut(path, *size) if path else []
    ox, oy = 16 + (16 - size[0]) // 2, 3
    for y, row in enumerate(icon):
        for x, c in enumerate(row):
            if c:
                out.putpixel((ox + x, oy + y), match(c, leg, colours))
    return out


def main():
    sheet = Image.new("RGB", (48, 16 * len(SIGNS)))
    for i, (_, *spec) in enumerate(SIGNS):
        sheet.paste(sign(*spec), (0, i * 16))
    sheet.save(os.path.join(HERE, "signs.png"))


if __name__ == "__main__":
    main()
