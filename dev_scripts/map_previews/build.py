"""Render the mockups.  .venv/bin/python -B dev_scripts/map_previews/build.py OUT_DIR [scene ...] [--v2 | --v3 | --new | --sevii | --sevii-old | --plants | --special]"""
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
import scenes_sevii
import scenes_sevii_old
import scenes_plants
import scenes_special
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

SEVII = [("bronze_shrine", "Bronze Shrine"), ("tin_shrine", "Tin Shrine"), ("soval_trench", "Soval Trench"), ("magma_pass", "Magma Pass"), ("nine_island", "Nine Island"),
         ("eight_island", "Eight Island")]
SEVII_OLD = scenes_sevii_old.PLACES                               # the places that came from FireRed and LeafGreen, drawn again
SPECIAL = scenes_special.PLACES                                   # the special places added on dev after the Sevii ones
PLANTS = scenes_plants.PLACES                                     # both drawn again from their finished maps; these replace the older two


# average colour strength for each, read off the originals: 0.11 to 0.2 for buildings, about 0.2 for rock, 0.3 to 0.45 for woods
SAT = dict(hidden_base=.20, control_tower=.19, desalination_plant=.24, desalination_rebuilt=.26, cold_storage=.22, moongrove_marsh=.20, rimba_wood=.34, route410=.32, route409=.11,
           route403=.26, regolis_shrine=.32, old_tunnels=.26, gavani_path=.17, ferrum_shrine=.15, lake_ingat=.28, lake_rasa=.21, lake_tekad=.22,
           challengers_trail=.26, pokemon_league=.34, allotments=.36,
           bronze_shrine=.22, tin_shrine=.28, soval_trench=.34, magma_pass=.46, nine_island=.32, eight_island=.30,
           mt_ember=.28, berry_forest=.34, pattern_bush=.34, icefall_cave=.46, lost_cave=.24, dotted_hole=.30, tanoby_chambers=.30, rocket_warehouse=.26, power_plant=.27,
           battle_garden=.30, resort_gorgeous=.28, navel_rock=.30, sevii_lab=.18, abyssal_ruins=.44, kantu_cave=.36,
           battle_park=.30, battle_spire=.26, battle_club=.26, battle_dungeon=.28, battle_factory=.30, battle_market=.32, battle_resort=.26, resort_boardwalk=.28, night_safari=.30, night_safari_day=.30)

DARK = dict(soval_trench=(1.42, .90))                             # (gamma, strength): the finished colours, all of them darker and just as rich


class NEWER:
    """Every scene of the newer files under one name."""


for _m in (scenes_tosa, scenes_tiksi, scenes_home, scenes_sevii, scenes_sevii_old):
    for _k, _v in vars(_m).items():
        if callable(_v) and _k in dict(NEW + SEVII + SEVII_OLD):
            setattr(NEWER, _k, staticmethod(_v))


class PLANT:
    desalination_plant, desalination_rebuilt, power_plant = (staticmethod(f) for f in (scenes_plants.desalination_plant, scenes_plants.desalination_rebuilt, scenes_plants.power_plant))

class SPEC:
    """The special places' scenes."""


for _k, _n in SPECIAL:
    setattr(SPEC, _k, staticmethod(getattr(scenes_special, _k)))


if __name__ == "__main__":
    args = [v for v in sys.argv[1:] if v not in ("--v2", "--v3", "--new", "--sevii", "--sevii-old", "--plants", "--special")]     # --v2: second pass; --v3: its rock scenes with lighter darks
    src_new = "--new" in sys.argv or "--sevii" in sys.argv or "--sevii-old" in sys.argv
    if "--new" in sys.argv:                                       # the places added after the first eight
        NAMES, src = NEW, None
    if "--sevii" in sys.argv:                                     # the Sevii arc's, whose maps aren't in the game yet
        NAMES, src = SEVII, None
    if "--sevii-old" in sys.argv:
        NAMES, src = SEVII_OLD, None
    src = scenes_v3 if "--v3" in sys.argv else scenes_v2 if "--v2" in sys.argv else NEWER if src_new else scenes
    if "--plants" in sys.argv:
        NAMES, src = PLANTS, PLANT
    if "--special" in sys.argv:
        NAMES, src = SPECIAL, SPEC
    out = args[0]
    os.makedirs(out, exist_ok=True)
    shots = {}
    for key, name in NAMES:
        if (args[1:] and key not in args[1:]) or not hasattr(src, key):
            continue
        rock3d.DITHER = .05 if src in (NEWER, PLANT, SPEC) else .022
        kit.SOFT_BANDS = src in (NEWER, PLANT, SPEC)
        art = getattr(src, key)()
        if src in (NEWER, PLANT, SPEC):
            world.finish(art, SAT.get(key, .25))
        if src is NEWER and key in DARK:
            g, v = DARK[key]
            art.pal = {k: tuple((lambda n: n << 3 | n >> 2)(round(31 * v * (q / 255) ** g)) for q in c) for k, c in art.pal.items()}
        print(key, "colours %d, tiles %d, checker %.1f%%" % kit.stats(art))
        shot = kit.frame(art, name)
        shot.save(os.path.join(out, key + ".png"))
        shots[key if name in shots else name] = shot                # one place can have two pictures
    if len(shots) == len(NAMES):                                  # 2x contact sheet
        ims = list(shots.values())
        groups = {"sheet": ims} if src is not NEWER or "--sevii" in sys.argv or "--sevii-old" in sys.argv else {"sheet_1_tosa": ims[:5], "sheet_2_routes": ims[5:15], "sheet_3_dungeons": ims[15:24], "sheet_4_tosa": ims[24:]}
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
