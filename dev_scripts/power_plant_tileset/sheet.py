"""The turbines as Porymap places them: mockups/01_prefabs.png, drawn from the installed files.
usage: .venv/bin/python -B dev_scripts/power_plant_tileset/sheet.py"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "senoko_gym"))
import kit  # noqa: E402
import tsio  # noqa: E402
from PIL import Image, ImageDraw  # noqa: E402

pair = tsio.Pair("primary/general", "secondary/wind_power_plant")
fabs = [p for p in json.load(open(os.path.join(kit.ROOT, "prefabs.json"))) if p["secondary_tileset"] == "gTileset_WindPowerPlant"]
fabs.sort(key=lambda p: ("sea" in p["name"], -p["width"]))
K, x, y = 2, 28, 144
sh = kit.Sheet(28 + sum(p["width"] * 32 + 24 for p in fabs) + 28, y + 14 * 32 + 70, "Wind turbines for Porymap", "Six prefabs, drawn from the installed files. Red cells block you; blank corners leave your map as it is.")
for p in fabs:
    im = Image.new("RGB", (p["width"] * 16, p["height"] * 16), (30, 33, 41))
    for c in p["metatiles"]:
        pair.render_meta(im, c["metatile_id"], c["x"] * 16, c["y"] * 16)
    im = im.resize((im.width * K, im.height * K), Image.NEAREST)
    d = ImageDraw.Draw(im)
    for c in p["metatiles"]:
        d.rectangle((c["x"] * 32, c["y"] * 32, c["x"] * 32 + 31, c["y"] * 32 + 31), outline=(60, 80, 90))
    for c in p["metatiles"]:
        if c["collision"]:
            d.rectangle((c["x"] * 32, c["y"] * 32, c["x"] * 32 + 31, c["y"] * 32 + 31), outline=(226, 60, 70), width=2)
    sh.im.paste(im, (x, y + (14 - p["height"]) * 32))
    sh.d.text((x, y + 14 * 32 + 10), p["name"].split(": ")[1].split(",")[0].capitalize() + (", sea" if "sea" in p["name"] else ", grass"), fill=kit.FG, font=kit.font(18, True))
    x += im.width + 24
out = os.path.join(HERE, "mockups", "01_prefabs.png")
sh.im.save(out)
print(out)
