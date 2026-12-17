"""Render the mockups.  .venv/bin/python -B dev_scripts/map_previews/build.py OUT_DIR [scene ...] [--v2 | --v3 | --new]"""
import os
import sys

from PIL import Image, ImageDraw

import kit
import scenes
import scenes_v2
import scenes_v3
import scenes_tosa
import scenes_tiksi
import scenes_home
import rock3d
import world

NAMES = [("kantu_falls", "Kantu Falls"), ("mt_batok", "Mt. Batok"), ("abandoned_house", "Abandoned House"),
         ("railway_tunnels", "Railway Tunnels"), ("power_plant", "Power Plant"), ("mt_drake", "Mt. Drake"),
         ("frigo_cave", "Frigo Cave"), ("tiksi_temple", "Tiksi Temple")]


def compare(out, la, folder, lb, shots, names, fn):
    """Two versions side by side: the older one from its folder, the newer one as just drawn."""
    if not os.path.exists(os.path.join(folder, names[0][0] + ".png")):
        return
    sheet = Image.new("RGB", (2 * 480 + 36, len(names) * 288 + 30), (52, 56, 66))
    d = ImageDraw.Draw(sheet)
    d.text((12, 8), la, fill=(255, 255, 255)); d.text((504, 8), lb, fill=(255, 255, 255))
    for i, (key, name) in enumerate(names):
        old = Image.open(os.path.join(folder, key + ".png")).convert("RGB")
        for k, im in enumerate((old, shots[name])):
            sheet.paste(im.crop((0, 0, 240, 138)).resize((480, 276), Image.NEAREST), (12 + k * 492, 26 + i * 288))
    sheet.save(os.path.join(out, fn))


TOSA = [("moongrove_marsh", "Moongrove Marsh"), ("hidden_base", "Hidden Base"), ("control_tower", "Control Tower"), ("desalination_plant", "Desalination Plant"),
        ("cold_storage", "Cold Storage")]
HOME = [("challengers_trail", "Challenger's Trail"), ("pokemon_league", "Pokémon League"), ("allotments", "Allotments")]
NEW = TOSA + [(k, n) for k, n in scenes_tiksi.PLACES] + HOME


# average colour strength for each, read off the originals: 0.11 to 0.2 for buildings, about 0.2 for rock, 0.3 to 0.45 for woods
SAT = dict(hidden_base=.20, control_tower=.19, desalination_plant=.20, cold_storage=.22, moongrove_marsh=.20, rimba_wood=.34, route410=.32, route409=.11,
           route403=.26, regolis_shrine=.32, old_tunnels=.26, gavani_path=.17, ferrum_shrine=.15, lake_ingat=.28, lake_rasa=.21, lake_tekad=.22,
           challengers_trail=.26, pokemon_league=.34, allotments=.36)


class NEWER:
    """Every scene of the newer files under one name."""


for _m in (scenes_tosa, scenes_tiksi, scenes_home):
    for _k, _v in vars(_m).items():
        if callable(_v) and _k in dict(NEW):
            setattr(NEWER, _k, staticmethod(_v))

if __name__ == "__main__":
    args = [v for v in sys.argv[1:] if v not in ("--v2", "--v3", "--new")]     # --v2: second pass; --v3: its rock scenes with lighter darks
    if "--new" in sys.argv:                                       # the places added after the first eight
        NAMES, src = NEW, None
    src = scenes_v3 if "--v3" in sys.argv else scenes_v2 if "--v2" in sys.argv else NEWER if "--new" in sys.argv else scenes
    out = args[0]
    os.makedirs(out, exist_ok=True)
    shots = {}
    for key, name in NAMES:
        if (args[1:] and key not in args[1:]) or not hasattr(src, key):
            continue
        rock3d.DITHER = .05 if src is NEWER else .022
        kit.SOFT_BANDS = src is NEWER
        art = getattr(src, key)()
        if src is NEWER:
            world.finish(art, SAT.get(key, .25))
        print(key, "colours %d, tiles %d, checker %.1f%%" % kit.stats(art))
        shots[name] = kit.frame(art, name)
        shots[name].save(os.path.join(out, key + ".png"))
    if len(shots) == len(NAMES):                                  # 2x contact sheet
        ims = list(shots.values())
        groups = {"sheet": ims} if src is not NEWER else {"sheet_1_tosa": ims[:5], "sheet_2_routes": ims[5:15], "sheet_3_dungeons": ims[15:24], "sheet_4_tosa": ims[24:]}
        for fn, part in groups.items():
            sheet = Image.new("RGB", (2 * 480 + 36, (len(part) + 1) // 2 * 332 + 12), (52, 56, 66))
            for i, im in enumerate(part):
                sheet.paste(im.resize((480, 320), Image.NEAREST), (12 + i % 2 * 492, 12 + i // 2 * 332))
            sheet.save(os.path.join(out, fn + ".png"))
        if src is scenes_v2:
            for part in range(2):
                compare(out, "V1", os.path.join(out, ".."), "V2", shots, NAMES[part * 4:part * 4 + 4], "v1_v2_%d.png" % (part + 1))
    if src is scenes_v3 and len(shots) == len(scenes_v3.TONES):
        compare(out, "V2", os.path.join(out, "..", "v2"), "V3", shots, [n for n in NAMES if n[1] in shots], "v2_v3.png")
