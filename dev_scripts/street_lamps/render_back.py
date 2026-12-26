#!/usr/bin/env python3
"""Render the installed lamps and cones back out of a tree's tileset files, day and night (check after install.py).

    render_back.py TREE OUTDIR
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock as M  # noqa: E402
import ts  # noqa: E402

AREAS = [
    ("TosaPort_Layout", (19, 26, 28, 38), "Tosa Port jetty"),
    ("TimahCity_Layout", (16, 5, 27, 12), "Timah Gym steps"),
    ("TimahCity_Layout", (30, 11, 38, 18), "Timah east"),
    ("TimahCity_Layout", (10, 25, 33, 37), "Timah south"),
    ("TimahCity_Layout", (11, 15, 19, 21), "Timah west"),
    ("NightSafari_Plaza_Layout", (5, 1, 36, 21), "Night Safari Plaza"),
    ("NightSafari_RainforestTrail_Layout", None, "Night Safari Rainforest"),
    ("UbeCity_Layout", (8, 9, 22, 19), "Ube City"),
    ("JuranCity_Layout", (34, 7, 67, 30), "Juran City"),
    ("HolonVillage_Layout", (8, 32, 25, 39), "Holon Village"),
    ("ChanguAirport_Layout", None, "Changu Airport cones"),
    ("InkaCity_Layout", None, "Inka City cones"),
    ("ColdStorageTest_Layout", None, "Cold store cones"),
]


def main():
    tree, out = ts.Tree(sys.argv[1]), sys.argv[2]
    os.makedirs(out, exist_ok=True)
    M.load_player(tree)
    rows = []
    for layout, area, cap in AREAS:
        L = tree.layouts[layout]
        if area is None:
            area = (0, 0, min(L["width"], 40), min(L["height"], 30))
        sc = M.Scene(tree, layout, area, cap)
        rows.append([(cap + ", day", sc.render(False, False)), ("night", sc.render(True, False))])
    for i in range(0, len(rows), 3):
        M.grid_sheet("Z7 installed, rendered back from the tileset files", rows[i:i + 3],
                     f"{out}/z7_installed_{i // 3 + 1}.png", scale=2)
    print(out)


if __name__ == "__main__":
    main()
