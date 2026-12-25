"""V1 against V2 of every new piece, each in place on a real map, 3x: `python -B compare.py outdir`.

Writes v1_v2.png (all pieces) and, for the page, one strip per piece (cmp_<piece>.png)."""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

import art
import art_v2
import kit
import maps
import ns

S = 3


def font(n):
    for p in ("/System/Library/Fonts/Supplemental/Arial Bold.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(p):
            return ImageFont.truetype(p, n)
    return ImageFont.load_default()


def ns_board():
    """a N-S span over the canopy, between two summits"""
    b = ns.Board(6, 10)
    b.rect("ground", 0, 0, 5, 9, "forest")
    b.rect("hgt", 0, 0, 5, 2, 1); b.rect("hgt", 0, 7, 5, 9, 1)
    b.rect("ground", 0, 0, 5, 2, "grass"); b.rect("ground", 0, 7, 5, 9, "grass")
    b.tidy_forest()
    kit.bridge_ns(b, 2, 3, 6)
    return b


def stocked(b):
    for (x, y) in getattr(b, "feeders", []):
        st, p = b.props[(x, y - 1)] if (x, y - 1) in b.props else (None, None)
        if st:
            b.props[(x, y - 1)] = ([s if s != ("n", "feeder_top") else ("n", "feeder_top_full") for s in st], p)
    return b


# (name, title, board maker, crop in cells x0, y0, x1, y1)
SCENES = [
    ("road", "Tram road, lamps and the parked tram (Plaza)", lambda: maps.plaza(), (8, 8, 27, 17)),
    ("feeder", "Berry feeder, empty and stocked (Riverbank)", None, (4, 12, 11, 18)),
    ("bridge", "Swaying bridge and its summit landings (Ridge, the gusty one)", lambda: maps.ridge(), (18, 1, 34, 7)),
    ("bridge_ns", "Swaying bridge, north-south (not on a map yet)", ns_board, (0, 0, 6, 10)),
]


def render(maker, crop, version):
    (art_v2.build if version == 2 else art.build)()
    ns._IMG.clear() if hasattr(ns, "_IMG") else None
    b = maker()
    im = ns.render(b.cells())
    x0, y0, x1, y1 = crop
    return im.crop((x0 * 16, y0 * 16, x1 * 16, y1 * 16)).resize(((x1 - x0) * 16 * S, (y1 - y0) * 16 * S), Image.NEAREST)


def feeder_pair(version):
    crop = (4, 12, 11, 18)
    a = render(maps.riverbank, crop, version)
    b = render(lambda: stocked(maps.riverbank()), crop, version)
    out = Image.new("RGB", (a.width * 2 + 12, a.height), (28, 30, 38))
    out.paste(a, (0, 0)); out.paste(b, (a.width + 12, 0))
    return out


def strip(name, title, maker, crop):
    v1 = feeder_pair(1) if name == "feeder" else render(maker, crop, 1)
    v2 = feeder_pair(2) if name == "feeder" else render(maker, crop, 2)
    f = font(20)
    W = v1.width + v2.width + 60
    out = Image.new("RGB", (W, v1.height + 50), (28, 30, 38))
    d = ImageDraw.Draw(out)
    d.text((20, 12), "V1", fill=(240, 220, 140), font=f)
    d.text((v1.width + 40, 12), "V2", fill=(240, 220, 140), font=f)
    out.paste(v1, (20, 42)); out.paste(v2, (v1.width + 40, 42))
    return out


def main(out):
    os.makedirs(out, exist_ok=True)
    strips = []
    for name, title, maker, crop in SCENES:
        im = strip(name, title, maker, crop)
        im.save(os.path.join(out, "cmp_%s.png" % name))
        strips.append((title, im))
    W = max(im.width for _, im in strips)
    H = sum(im.height + 40 for _, im in strips)
    sheet = Image.new("RGB", (W, H), (28, 30, 38))
    d = ImageDraw.Draw(sheet)
    y = 0
    for title, im in strips:
        d.text((20, y + 10), title, fill=(220, 225, 235), font=font(22))
        sheet.paste(im, (0, y + 36)); y += im.height + 40
    sheet.save(os.path.join(out, "v1_v2.png"))


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "mockups/round2")
