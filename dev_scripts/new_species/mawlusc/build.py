#!/usr/bin/env python3
"""Mawlusc: index the owner-supplied art (src_front.png / src_back.png, 512x512 = 8x) onto one
shared 16-colour palette, add a shiny palette, and write the install assets + preview sheet.

    .venv/bin/python dev_scripts/new_species/mawlusc/build.py
"""
import json
import os
import sys
from types import SimpleNamespace

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.path.insert(0, os.path.join(REPO, ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from build_assets import make_footprint, make_icon, preview, write_jasc  # noqa: E402

OUT = os.path.join(HERE, "out")

# normal colour -> shiny colour, grouped by material ramp (light to dark)
RAMPS = [
    # shell (purple)               -> gunmetal blue
    ((198, 181, 231), (198, 206, 222)),
    ((148, 115, 206), (140, 156, 189)),
    ((115, 82, 156), (99, 115, 148)),
    ((66, 41, 107), (57, 66, 99)),
    ((16, 8, 57), (16, 16, 41)),
    # jaw rims (grey-teal)         -> old gold
    ((206, 214, 214), (239, 222, 165)),
    ((156, 181, 181), (214, 181, 99)),
    ((107, 140, 140), (165, 132, 57)),
    ((66, 107, 107), (107, 82, 33)),
    # inner body (pink)            -> aqua
    ((255, 222, 255), (222, 255, 255)),
    ((239, 173, 214), (156, 230, 230)),
    ((222, 123, 181), (90, 189, 206)),
    # jaw stripes (orange)         -> red
    ((255, 156, 107), (230, 90, 82)),
    # teeth / eye shine
    ((255, 255, 255), (255, 255, 255)),
]
BG = (152, 208, 160)


def downsample(path):
    im = Image.open(path).convert("RGBA")
    s = im.size[0] // 64
    return [[im.getpixel((x * s + s // 2, y * s + s // 2)) for x in range(64)] for y in range(64)]


def index(px, lut):
    out = []
    for row in px:
        r = []
        for c in row:
            if c[3] < 128:
                r.append(0)
            else:
                r.append(lut[c[:3]])
        out.append(r)
    return out


def main():
    os.makedirs(OUT, exist_ok=True)
    pal = [BG] + [n for n, _ in RAMPS]
    spal = [BG] + [s for _, s in RAMPS]
    pal += [(0, 0, 0)] * (16 - len(pal))
    spal += [(0, 0, 0)] * (16 - len(spal))
    lut = {n: i + 1 for i, (n, _) in enumerate(RAMPS)}

    front = index(downsample(os.path.join(HERE, "src_front.png")), lut)
    back = index(downsample(os.path.join(HERE, "src_back.png")), lut)

    def img(idx):
        im = Image.new("P", (64, 64))
        im.putpalette([v for c in pal for v in c] + [0] * (768 - 48))
        im.putdata([v for r in idx for v in r])
        return im

    img(front).save(os.path.join(OUT, "front.png"))
    img(back).save(os.path.join(OUT, "back.png"))
    write_jasc(os.path.join(OUT, "normal.pal"), pal)
    write_jasc(os.path.join(OUT, "shiny.pal"), spal)

    d = SimpleNamespace(front_idx=front, back_idx=back, palette=pal, shiny_palette=spal,
                        name="Mawlusc", footprint="none", elevation=0, refs=["cloyster", "shellder", "huntail"])
    # The auto-pick (pal 5) turns the pink body lavender and the mouth grey; pre-map the colours
    # onto icon palette 0, which has the purples and pinks.
    ICON = {(198, 181, 231): (139, 123, 255), (148, 115, 206): (139, 123, 255),
            (115, 82, 156): (98, 74, 205), (66, 41, 107): (98, 74, 205), (16, 8, 57): (65, 65, 65),
            (206, 214, 214): (189, 189, 189), (156, 181, 181): (189, 189, 189),
            (107, 140, 140): (131, 131, 115), (66, 107, 107): (98, 98, 90),
            (255, 222, 255): (255, 180, 164), (239, 173, 214): (255, 180, 164),
            (222, 123, 181): (238, 115, 156), (255, 156, 107): (246, 148, 41)}
    di = SimpleNamespace(front_idx=front, palette=[ICON.get(c, c) for c in pal], icon_pal=0)
    make_icon(di, os.path.join(OUT, "icon.png"))
    d.icon_pal_index = di.icon_pal_index
    make_footprint(d, os.path.join(OUT, "footprint.png"))
    preview(d, os.path.join(OUT, "preview.png"))

    def box(idx):
        pts = [(x, y) for y, r in enumerate(idx) for x, v in enumerate(r) if v]
        xs, ys = [p[0] for p in pts], [p[1] for p in pts]
        up8 = lambda v: min(64, (v + 7) // 8 * 8)
        return [up8(max(xs) - min(xs) + 1), up8(max(ys) - min(ys) + 1)], 63 - max(ys)

    fs, fy = box(front)
    bs, by = box(back)
    meta = {"name": "Mawlusc", "frontPicSize": fs, "frontPicYOffset": fy, "backPicSize": bs,
            "backPicYOffset": by, "enemyMonElevation": d.elevation, "iconPalIndex": d.icon_pal_index,
            "footprint": d.footprint}
    with open(os.path.join(OUT, "species.json"), "w") as f:
        json.dump(meta, f, indent=1)
    print(json.dumps(meta))


if __name__ == "__main__":
    main()
