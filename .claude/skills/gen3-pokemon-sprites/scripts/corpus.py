#!/usr/bin/env python3
"""Load the Gen 1-3 GBA battle sprites (the *_gba.png files) plus their species data.

Used by study_corpus.py (numbers) and contact_sheets.py (pictures), and by validate.py
for reference ranges. Run from the repo root with .venv/bin/python.
"""
import os
import re
from PIL import Image

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), *[".."] * 4))
GFX = os.path.join(REPO, "graphics", "pokemon")
SPECIES_INFO = os.path.join(REPO, "src", "data", "pokemon", "species_info")


def pixels(im):
    """Flat pixel list (Pillow 12+ renamed getdata)."""
    f = getattr(im, "get_flattened_data", None)
    return list(f() if f else im.getdata())


def norm(s):
    return re.sub(r"[^a-z0-9]", "", s.lower())


def dex_order():
    """National dex names 1..386 in order (NATIONAL_DEX_BULBASAUR ... DEOXYS)."""
    names = []
    with open(os.path.join(REPO, "include", "constants", "pokedex.h")) as f:
        for line in f:
            m = re.match(r"\s*NATIONAL_DEX_(\w+),", line)
            if m and m.group(1) != "NONE":
                names.append(m.group(1))
            if len(names) == 386:
                break
    return names


def folder_for(dexname):
    want = norm(dexname)
    for d in os.listdir(GFX):
        if norm(d) == want and (os.path.exists(os.path.join(GFX, d, "anim_front_gba.png"))
                                or os.path.exists(os.path.join(GFX, d, "front_gba.png"))):
            return d
    return None


def parse_species():
    """Base stats / types / growth etc. for every species block in gen_1..3 files."""
    out = {}
    for fn in ("gen_1_families.h", "gen_2_families.h", "gen_3_families.h"):
        txt = open(os.path.join(SPECIES_INFO, fn)).read()
        # inline simple #define constants (e.g. CHARIZARD_SP_ATK) so the field regexes see numbers
        defs = dict(re.findall(r"#define (\w+)\s+(.+)", txt))
        for _ in range(2):
            txt = re.sub(r"(= )([A-Z][A-Z0-9_]+)(,)",
                         lambda m: m.group(1) + defs.get(m.group(2), m.group(2)).strip("() ") + m.group(3), txt)
        for m in re.finditer(r"\[SPECIES_(\w+)\]\s*=\s*\{(.*?)\n    \},", txt, re.S):
            name, body = m.group(1), m.group(2) + "\n"
            d = {"species": name}
            for k in ("baseHP", "baseAttack", "baseDefense", "baseSpeed", "baseSpAttack",
                      "baseSpDefense", "catchRate", "expYield", "eggCycles", "height", "weight"):
                mm = re.search(r"\.%s\s*=\s*(?:[^;\n]*\?\s*)?(\d+)" % k, body)
                if mm:
                    d[k] = int(mm.group(1))
            mm = re.search(r"\.expYield = ([^\n]*),\n", body)
            if mm:
                v = mm.group(1)
                nums = re.findall(r"\?\s*(\d+)", v) or re.findall(r"^(\d+)$", v.strip())
                if nums:
                    d["expYield"] = int(nums[0])
            mm = re.search(r"\.types = MON_TYPES\(([^)]*)\)", body)
            if mm:
                d["types"] = [t.strip().replace("TYPE_", "") for t in mm.group(1).split(",")]
            mm = re.search(r"\.natDexNum = NATIONAL_DEX_(\w+)", body)
            d["dex"] = mm.group(1) if mm else None
            mm = re.search(r"\.growthRate = GROWTH_(\w+)", body)
            d["growth"] = mm.group(1) if mm else None
            mm = re.search(r"\.categoryName = _\(\"([^\"]*)\"\)", body)
            d["category"] = mm.group(1) if mm else None
            mm = re.search(r"\.evolutions = EVOLUTION\((.*?)\),\n", body, re.S)
            d["evos"] = re.findall(r"SPECIES_(\w+)\}", mm.group(1)) if mm else []
            for key in ("frontPicSize", "backPicSize"):
                mm = re.search(r"\.%s = (?:P_GBA_STYLE_SPECIES_GFX \? )?MON_COORDS_SIZE\((\d+), (\d+)\)" % key, body)
                if mm:
                    d[key] = (int(mm.group(1)), int(mm.group(2)))
            for key in ("frontPicYOffset", "backPicYOffset", "enemyMonElevation"):
                mm = re.search(r"\.%s = (?:P_GBA_STYLE_SPECIES_GFX \? )?(\d+)" % key, body)
                if mm:
                    d[key] = int(mm.group(1))
            mm = re.search(r"\.frontAnimId = (\w+)", body)
            d["frontAnim"] = mm.group(1) if mm else None
            mm = re.search(r"\.backAnimId = (\w+)", body)
            d["backAnim"] = mm.group(1) if mm else None
            d["form"] = "_" in name and d["dex"] and norm(name) != norm(d["dex"])
            out[name] = d
    return out


def load_pal(path):
    lines = open(path).read().split()
    n = int(lines[2])
    vals = list(map(int, lines[3:3 + 3 * n]))
    return [tuple(vals[i:i + 3]) for i in range(0, 3 * n, 3)]


class Sprite:
    """One indexed 64x64 frame. px[y][x] = palette index, 0 = transparent."""

    def __init__(self, img, pal, top=0):
        self.pal = pal
        self.w = 64
        self.h = 64
        data = pixels(img)
        W = img.size[0]
        self.px = [[data[(top + y) * W + x] for x in range(64)] for y in range(64)]

    def opaque(self, x, y):
        return 0 <= x < 64 and 0 <= y < 64 and self.px[y][x] != 0


def load_species_sprites():
    """[(dexnum, folder, front Sprite, front frame2 Sprite, back Sprite)] for 1..386."""
    res = []
    for i, name in enumerate(dex_order(), 1):
        f = folder_for(name)
        if not f:
            continue
        d = os.path.join(GFX, f)
        pal = load_pal(os.path.join(d, "normal_gba.pal"))
        fp = os.path.join(d, "anim_front_gba.png")
        if not os.path.exists(fp):
            fp = os.path.join(d, "front_gba.png")
        fr = Image.open(fp)
        bk = Image.open(os.path.join(d, "back_gba.png"))
        f2 = Sprite(fr, pal, 64) if fr.size[1] >= 128 else None
        res.append((i, f, Sprite(fr, pal, 0), f2, Sprite(bk, pal, 0)))
    return res
