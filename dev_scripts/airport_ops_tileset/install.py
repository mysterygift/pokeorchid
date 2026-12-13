"""Install the three rooms' tilesets: gTileset_ChanguCargo, gTileset_ChanguTower, gTileset_ChanguBase.

Writes data/tilesets/secondary/changu_{cargo,tower,base}/, the two lift doors in graphics/door_anims/, the labels in
metatile_labels.h, the pieces in prefabs.json (Porymap reads that only when it opens the project) and kit.json (every
piece's metatile ids). Re-running overwrites edits made to these tilesets in Porymap.

usage: .venv/bin/python dev_scripts/airport_ops_tileset/install.py
"""
import json
import os
import re
import shutil
import struct

from PIL import Image

import art_tower
import carried
import sets
from kit import BACKDROP, HERE, ROOT, TOWER, cut

NORMAL, DOOR, LADDER, SOUTH, SPIN, SLIDE, COUNTER = 0, 0x60, 0x61, 0x65, 0x67, 0x69, 0x80     # MB_*
WAYS = {"doorway": DOOR, "sliding wall panel": DOOR, "shutter, open": DOOR, "stairs up": DOOR, "stairs down": DOOR,
        "cab stairs up": DOOR, "cab stairs down": DOOR, "lift, open": DOOR, "lift, shut": SLIDE, "cab lift, shut": SLIDE,
        "blast door, open": DOOR, "ladder": DOOR, "floor hatch, open": LADDER, "warp pad": SPIN,
        "mat l": SOUTH, "mat r": SOUTH, "car mat l": SOUTH, "car mat r": SOUTH}                  # their walk-in cells
DESKS = {"front desk", "dispatch desk"}                                                         # talk across the bottom row
SETS = {"cargo": ("gTileset_ChanguCargo", "Cargo: "), "tower": ("gTileset_ChanguTower", "Tower: "),
        "base": ("gTileset_ChanguBase", "Base: ")}
LABELS = {"lift, shut": "Lift_Door", "cab lift, shut": "CabLift_Door", "car wall 0": "LiftCar_Wall0", "car wall 1": "LiftCar_Wall1",
          "car wall 2": "LiftCar_Wall2", "sliding wall panel": "SlidingPanel"}
DOOR_TILES = {"cargo": 504, "base": 504, "tower": 496}     # the game draws opening doors in the last 8 tiles, double ones in 16


def solid(x, i, j):
    """can a person not stand here? Cells a piece leaves empty are floor; rows drawn over people are walk-behind"""
    s = x.solid if isinstance(x.solid, bool) else x.solid[j * x.w + i] == "#"
    if x.floor and s:
        s = j >= x.over and any(c is not None for r in x.art.px[j * 16:j * 16 + 16] for c in r[i * 16:i * 16 + 16])
    return s


def place(name, pieces):
    """each piece keeps its shape in Porymap's 8-wide list; the cargo pieces carried over keep their old ids"""
    at, used = {}, set()
    for x in pieces:
        if name == "cargo" and x.name in carried.IDS:
            at[x.name] = carried.IDS[x.name] - 512
            used.add(at[x.name])
    if name == "tower":                                      # exit mats: where the tower map already has them
        at["mat l"], at["mat r"] = 974 - 512, 975 - 512
        used |= {462, 463}
    start, group = 0, None
    for x in pieces:
        if x.name in at:
            continue
        n = start
        while n % 8 + x.w > 8 or any(n + i + 8 * j in used for j in range(x.h) for i in range(x.w)):
            n += 1
        assert n + 8 * (x.h - 1) + x.w <= 512, (name, x.name)
        at[x.name] = n
        used |= {n + i + 8 * j for j in range(x.h) for i in range(x.w)}
    return at


def write(name, pack, pieces):
    assert not pack.clash and len(pack.tiles) <= DOOR_TILES[name], (name, pack.clash, len(pack.tiles))
    out = os.path.join(ROOT, "data/tilesets/secondary/changu_" + name)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(os.path.join(out, "palettes"))
    for n in range(16):
        pal = ([BACKDROP] + list(pack.pals.get(n, []))) if n in pack.pals else []
        pal += [(0, 0, 0)] * (16 - len(pal))
        with open(os.path.join(out, "palettes", "%02d.pal" % n), "w", newline="") as f:
            f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in pal))
    im = Image.new("P", (128, 256), 0)
    im.putpalette([17 * (15 - i // 3) for i in range(48)])
    for n, t in enumerate(pack.tiles):
        for y in range(8):
            for x in range(8):
                im.putpixel((n % 16 * 8 + x, n // 16 * 8 + y), t[y][x])
    im.save(os.path.join(out, "tiles.png"), bits=4)
    at = place(name, pieces)
    meta, attr, kit = [[0] * 8 for _ in range(512)], [0] * 512, {}
    for x in pieces:
        rows = []
        for j, row in enumerate(x.ids):
            rows.append([])
            for i, m in enumerate(row):
                cell, layer = pack.metas[m]
                k, s = at[x.name] + i + 8 * j, solid(x, i, j)
                key = x.name.removeprefix("base ")
                way = WAYS.get(x.name, WAYS.get(key, 0)) if not s else COUNTER if x.name in DESKS and j == x.h - 1 else 0
                meta[k] = [e + 512 if e & 1023 else 0 for e in cell]
                attr[k] = way | layer << 12
                door = way in (DOOR, SLIDE)
                rows[-1].append((k + 512) | (1 << 10 if s else 0) | (0 if s or door else 3 << 12))
        kit[x.name] = rows
    last = max(k for k in range(512) if any(meta[k]) or attr[k]) // 8 * 8 + 8
    open(os.path.join(out, "metatiles.bin"), "wb").write(struct.pack("<%dH" % (last * 8), *(e for m in meta[:last] for e in m)))
    open(os.path.join(out, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % last, *attr[:last]))
    print("%-6s %d tiles, %d metatiles used, list ends at 0x%X" % (name, len(pack.tiles), sum(map(any, meta)), 512 + last - 1))
    return kit


def doors():
    """three frames each, a 2 x 2 lift door: left column of the metatiles first. Returns the palettes, tile by tile"""
    pals = {}
    for name, frames in (("changu_lift", [art_tower.lift(g) for g in (3, 6, 9)]),
                         ("changu_cab_lift", [art_tower.cab_lift(g) for g in (3, 6, 9)])):
        top = frames[0].h // 8 - 4
        order = [(mx * 2 + i, top + my * 2 + j) for mx in (0, 1) for my in (0, 1) for j in (0, 1) for i in (0, 1)]
        im = Image.new("P", (16, 192), 0)
        im.putpalette([17 * (i // 3) for i in range(48)])
        pals[name] = []
        for k, (tx, ty) in enumerate(order):
            cells = [cut(f, tx, ty) for f in frames]
            cols = {c for t in cells for r in t for c in r}
            p = min(n for n, pal in TOWER.items() if cols <= set(pal))
            pals[name].append(p)
            for f, t in enumerate(cells):
                for y in range(8):
                    for x in range(8):
                        im.putpixel((k % 2 * 8 + x, f * 64 + k // 2 * 8 + y), TOWER[p].index(t[y][x]) + 1)
        im.save(os.path.join(ROOT, "graphics/door_anims", name + ".png"), bits=4)
    return pals


def labels(kits):
    path = os.path.join(ROOT, "include/constants/metatile_labels.h")
    text = re.sub(r"// gTileset_Changu(Cargo|Tower) \(dev_scripts/airport_ops[^\n]*\n(#define [^\n]*\n)+\n", "", open(path).read())
    new = ""
    for name in ("cargo", "tower"):
        ts = SETS[name][0][9:]
        new += "// gTileset_%s (dev_scripts/airport_ops_tileset/install.py)\n" % ts
        for piece, label in LABELS.items():
            if piece in kits[name]:
                row = kits[name][piece]
                m = row[-1] if "Door" in label or "Panel" in label else row[0]       # doors: the cell you walk into
                ends = [("_L", m[0]), ("_R", m[1])] if "Door" in label else [("", m[0])]
                new += "".join("#define %-49s 0x%X\n" % ("METATILE_%s_%s%s" % (ts, label, e), v & 1023) for e, v in ends)
        new += "\n"
    mark = "// gTileset_OrchardAvenue"
    assert text.count(mark) == 1
    open(path, "w").write(text.replace(mark, new + mark))


def prefabs(kits):
    path = os.path.join(ROOT, "prefabs.json")
    names = {v[0] for v in SETS.values()}
    data = [p for p in json.load(open(path)) if p["secondary_tileset"] not in names]
    n = len(data)
    for name, (ts, tag) in SETS.items():
        for piece, rows in kits[name].items():
            if len(rows) * len(rows[0]) > 1:
                data.append({"name": tag + piece.removeprefix("base "), "width": len(rows[0]), "height": len(rows),
                             "primary_tileset": "", "secondary_tileset": ts,
                             "metatiles": [{"x": x, "y": y, "metatile_id": v & 1023, "collision": v >> 10 & 3, "elevation": v >> 12}
                                           for y, r in enumerate(rows) for x, v in enumerate(r)]})
    json.dump(data, open(path, "w"), indent=2)
    print(len(data) - n, "prefabs")


if __name__ == "__main__":
    KITS = {}
    for NAME in SETS:
        PACK, PIECES = getattr(sets, NAME)()
        KITS[NAME] = write(NAME, PACK, PIECES)
    print("door palettes", doors())
    labels(KITS)
    prefabs(KITS)
    with open(os.path.join(HERE, "kit.json"), "w") as F:
        json.dump({s: {n: [" ".join("%X" % v for v in r) for r in rows] for n, rows in k.items()} for s, k in KITS.items()}, F,
                  indent=1, ensure_ascii=False)
