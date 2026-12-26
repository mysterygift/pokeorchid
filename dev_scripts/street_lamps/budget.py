#!/usr/bin/env python3
"""Tile, metatile and palette room in the street-lamp / cone target tilesets.

usage: budget.py TREE [gTileset_X ...]

free tiles: slots below 496 not drawn by any of the set's own metatiles (496-511 are door frames: never used).
pal slots: per secondary palette (6-12), indices no metatile of the set draws (candidates for lamp glow colours).
"""
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from collections import defaultdict

import ts

TARGETS = ["gTileset_TosaPort", "gTileset_Lilycove", "gTileset_Lilycove_Tiksi", "gTileset_NightSafari",
           "gTileset_UbeCity_Tiksi", "gTileset_JuranCity", "gTileset_HolonVillage", "gTileset_ChanguAirport",
           "gTileset_ColdStorage", "gTileset_DesalinationPlant", "gTileset_DesalinationSite",
           "gTileset_KantuFallsBuilding", "gTileset_KantuFallsDigging", "gTileset_TosaReserveWells",
           "gTileset_InkaGym", "gTileset_PowerPlantTurbines", "gTileset_Rustboro"]


def usage(T, name):
    t = T.ts(name)
    used = set()
    pal_idx = defaultdict(set)
    for m in t.metas:
        for e in m:
            idx, pn = e & 0x3FF, e >> 12
            if idx >= 512:
                j = idx - 512
                used.add(j)
                if j < len(t.tiles):
                    pal_idx[pn].update(t.tiles[j])
    return t, used, pal_idx


def main():
    T = ts.Tree(sys.argv[1])
    for name in sys.argv[2:] or TARGETS:
        t, used, pal_idx = usage(T, name)
        n_tiles = len(t.tiles)
        free = [j for j in range(min(n_tiles, 496)) if j not in used and j != 0] + list(range(n_tiles, 496))
        spare = {pn: sorted(set(range(1, 16)) - pal_idx.get(pn, set())) for pn in range(6, 13)}
        print(f"{name}: {len(t.metas)} metatiles (512 max), tiles.png {n_tiles}, free tiles {len(free)}; "
              f"lights {t.pla}")
        print("   unused pal indices: " + "  ".join(f"{pn}:{v}" for pn, v in spare.items() if v))


if __name__ == "__main__":
    main()
