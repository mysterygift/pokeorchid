"""G15: Ashfall Cave's spot on the Holon Town Map, without running the whole voyages exporter (its Sevii part is
out of date with later Sevii edits). Regenerates only the Holon pieces from export_region_maps.py's SINGLES["HOLON"] and
HOLON_ROUTES: the terrain / Dex art (node markers baked into the Dex copy), the Holon v2 block of
orchid_map_v2_voyages.h, the Holon cursor grid and Ashfall Cave's x/y in region_map_sections.json.
Needs graphics/pokenav/region_map/*.gbapal from a build (copy them in, then delete them). Idempotent.

usage: <venv python> dev_scripts/g15_holon/inst_townmap.py
"""
import json, os, re, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "voyages"))
import export_region_maps as X  # noqa: E402

print("holon art (terrain / dex tiles, colours):", X.export_holon())
frame = X.frame_tiles()
sheet_path = os.path.join(X.RM, "orchid_frame_voyages.png")
from PIL import Image  # noqa: E402
old_sheet = Image.open(sheet_path)
for i in range(len(frame), old_sheet.width // 8 * (old_sheet.height // 8)):   # tube shapes the voyage sheet added
    frame.append(old_sheet.crop((i % 16 * 8, i // 16 * 8, i % 16 * 8 + 8, i // 16 * 8 + 8)).convert("P"))
n_before = len(frame)
places = X.SINGLES["HOLON"]
txt, nn, nt = X.v2_region("Holon", [(m, c, lm) for m, c, lm in places if lm is not None], {}, frame, X.HOLON_ROUTES)
assert len(frame) == n_before, "a new tube shape: write orchid_frame_voyages.png too (%d -> %d)" % (n_before, len(frame))
p = os.path.join(X.DATA, "orchid_map_v2_voyages.h")
s = open(p).read()
a = s.index("static const struct OrchidMapNode sOrchidMapNodes_Holon[]")
b = s.index("#define ORCHID_V2_TUBES_Holon")
b = s.index("\n", b) + 1
s = s[:a] + txt.rstrip("\n") + "\n" + s[b:]
open(p, "w").write(s)
g = X.empty_grid()
for m, (x, y), _ in places:
    g[y][x] = m
p = os.path.join(X.DATA, "region_map_layout_voyages.h")
s = open(p).read()
s = re.sub(r"static const mapsec_u8_t sRegionMapSections_Holon\[MAP_HEIGHT\]\[MAP_WIDTH\] = \{.*?\n\};\n",
           lambda _: X.grid_c("sRegionMapSections_Holon", g), s, count=1, flags=re.S)
open(p, "w").write(s)
data = json.load(open(X.SECTIONS))
for e in data["map_sections"]:
    for m, (x, y), _ in places:
        if e["id"] == m:
            new = {"id": e["id"], "name": e["name"], "x": x, "y": y, "width": 1, "height": 1}
            e.clear(); e.update(new)
with open(X.SECTIONS, "w") as f:
    json.dump(data, f, indent=2, ensure_ascii=False)
    f.write("\n")
print("Holon nodes %d, tube cells %d" % (nn, nt))
