"""Second look for the Senoko Gym's switch (tosa.cabinet): the same box seen from above, so its whole top shows. Same cell, same colours,
and the bulb still says whether the place it feeds has power. v1 keeps the old front; v2 puts the bulb on top and a lever on the front.
The owner picked V2 (17 December 2026).
Installed: install.py uses v2. To draw the sheet again: GRID=<solver> .venv/bin/python -W ignore -B dev_scripts/senoko_gym/switch_depth.py   (writes mockups/14_switch_before_after.png)"""
import os

from PIL import Image, ImageDraw, ImageFont

import tosa
from tosa import INK, OCH, PAL, STL, WHT, YEL, rows

OFF = (41, 65, 139)                                                             # the bulb's own dark blue, as installed
GLASS = (65, 90, 189)                                                          # its glint when it is out
V1 = """................ ...kkkkkkkkkk... ..kwwwwwwwwwwk.. ..kwppppppppsk.. ..kwppppppppsk.. ..kwppppppppsk.. ..kwwwwwwwwwwk.. ..kpsskkkksssk..
        ..kpskooooksskss ..kpkobboodkskss ..kpkobboodkskss ..kpkoooodDkskss ..kpskdDDDksskss ..kpsskkkksssks. ..kkkkkkkkkkkk.. ................"""
V2 = """......kkkk...... .....kobbok..... .....kobodk..... ..kkkkodDkkkkk.. ..kwwwwkkwwwwk.. ..kwpppsspppsk.. ..kwppppppppsk.. ..kwwwwwwwwwwk..
        ..kpsskkkksssk.. ..kpsskuuksssk.. ..kpsskuukssskss ..kpsskvvkssskss ..kpsskvvkssskss ..kpsskkkksssks. ..kkkkkkkkkkkk.. ................"""


def colours(on):
    return {"k": INK, "w": WHT, "p": PAL, "s": STL, "o": YEL if on else OFF, "b": WHT if on else GLASS, "d": OCH if on else OFF, "D": OCH if on else OFF}


def v1(on):
    return rows(V1, colours(on))


def v2(on):
    """the lever's handle: up and yellow with power, down and white without"""
    return rows(V2, {**colours(on), "u": YEL if on else INK, "v": INK if on else WHT})


def board(cabinet, lit):
    """a corner of the real Gym: every district lit, or only the port"""
    tosa.cabinet = cabinet
    t = tosa.Tosa()
    fr = t.layers(set(lit), set(range(12)) if len(lit) == 12 else (), 0)
    im = fr[0].convert("RGBA")
    for l in fr[1:]:
        im.alpha_composite(l)
    return im.convert("RGB")


if __name__ == "__main__":
    old, looks = tosa.cabinet, []
    for tag, f in (("Now", old), ("V1", v1), ("V2", v2)):
        for on in (True, False):
            cols = {c[:3] for _, c in f(on).getcolors() if c[3]}
            fits = [i for i, p in enumerate(tosa.DISTRICT) if cols <= {tuple(c) for c in p}]
            print(tag, "lit" if on else "dark", "palettes it fits:", fits)
        looks.append((tag, f, board(f, range(12)), board(f, {8})))
    font = lambda n: ImageFont.truetype("/System/Library/Fonts/Helvetica.ttc", n)
    w, h = 112, 64
    sheet = Image.new("RGB", (3 * (w * 5 + 20) + 20, 1010), (32, 32, 44))
    d = ImageDraw.Draw(sheet)
    d.text((20, 12), "Senoko Gym switch", fill=(240, 240, 240), font=font(26))
    for k, (tag, f, lit, dark) in enumerate(looks):
        x = 20 + k * (w * 5 + 20)
        d.text((x, 54), tag, fill=(248, 216, 120), font=font(20))
        for q, on in enumerate((True, False)):
            tile = Image.new("RGBA", (16, 16), tuple(PAL) + (255,) if len(PAL) == 3 else PAL)
            tile.alpha_composite(f(on))
            sheet.paste(tile.convert("RGB").resize((240, 240), 0), (x + q * 250, 82))
        for j, pic in enumerate((lit, dark)):
            sheet.paste(pic.crop((48, 376, 48 + w, 376 + h)).resize((w * 5, h * 5), 0), (x, 340 + j * (h * 5 + 10)))
    sheet.save(os.path.join(os.path.dirname(os.path.abspath(__file__)), "mockups", "14_switch_before_after.png"))
