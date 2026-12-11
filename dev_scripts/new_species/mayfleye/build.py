#!/usr/bin/env python3
"""Mayfleye: index the owner-supplied art (src_front.png / src_back.png, 512x512 = 8x) onto one
shared 16-colour palette, add a shiny palette, and write the install assets + preview sheet.

    .venv/bin/python dev_scripts/new_species/mayfleye/build.py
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
    # body (yellow)              -> pale rain-blue
    ((255, 239, 156), (214, 239, 255)),
    ((231, 214, 90), (156, 206, 239)),
    ((198, 181, 82), (115, 165, 214)),
    ((123, 107, 33), (57, 90, 140)),
    # underside (tan)            -> blue-grey
    ((165, 148, 107), (132, 140, 165)),
    # wings / legs (olive)       -> deep teal
    ((148, 148, 115), (123, 165, 173)),
    ((82, 82, 41), (49, 82, 99)),
    ((57, 57, 33), (33, 57, 74)),
    ((49, 49, 16), (24, 33, 41)),
    # eyelid (orange)            -> rose
    ((231, 148, 74), (239, 140, 173)),
    ((173, 99, 33), (198, 82, 132)),
    ((123, 82, 41), (140, 57, 99)),
    ((107, 74, 0), (99, 41, 74)),
    # eye shine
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
                        name="Mayfleye", icon_pal=0, footprint="none", elevation=10, refs=["masquerain", "venomoth", "beautifly"])
    # The auto-quantiser sends the yellow body to khaki; shrink with the colours pre-mapped onto
    # icon palette 0 (Masquerain's) so the body stays bright yellow.
    ICON = {(255, 239, 156): (246, 246, 41), (231, 214, 90): (246, 246, 41),
            (198, 181, 82): (189, 164, 65), (123, 107, 33): (98, 98, 90),
            (165, 148, 107): (189, 164, 65), (148, 148, 115): (131, 131, 115),
            (82, 82, 41): (98, 98, 90), (57, 57, 33): (65, 65, 65), (49, 49, 16): (65, 65, 65),
            (231, 148, 74): (246, 148, 41), (173, 99, 33): (213, 98, 65),
            (123, 82, 41): (213, 98, 65), (107, 74, 0): (98, 98, 90)}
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
    meta = {"name": "Mayfleye", "frontPicSize": fs, "frontPicYOffset": fy, "backPicSize": bs,
            "backPicYOffset": by, "enemyMonElevation": d.elevation, "iconPalIndex": d.icon_pal_index,
            "footprint": d.footprint}
    with open(os.path.join(OUT, "species.json"), "w") as f:
        json.dump(meta, f, indent=1)
    print(json.dumps(meta))


if __name__ == "__main__":
    main()
