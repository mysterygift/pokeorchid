#!/usr/bin/env python3
"""Render every building in kit.json from the installed tileset files (a round-trip check).
usage: .venv/bin/python dev_scripts/station_gatehouse/render_kit.py OUT.png"""
import json, os, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
os.chdir(ROOT)
from tsio import Pair
kit = json.load(open(os.path.join(HERE, "kit.json")))
pairs = {"tosa": Pair("primary/general", "secondary/tosa_port"),
         "general": Pair("primary/general", "secondary/tosa_port")}
items = [(g, n, k) for g in ("tosa", "general") for n, k in kit.get(g, {}).items()]
W = sum(k["size"][0] * 16 + 48 for _, _, k in items)
H = max(k["size"][1] * 16 for _, _, k in items) + 32
im = Image.new("RGB", (W, H), (255, 255, 255))
x = 16
for g, n, k in items:
    for my, row in enumerate(k["rows"]):
        for mx, v in enumerate(row):
            pairs[g].render_meta(im, 1, x + mx * 16, 16 + my * 16)
            if v is not None:
                pairs[g].render_meta(im, v & 0x3FF, x + mx * 16, 16 + my * 16)
    x += k["size"][0] * 16 + 48
im.resize((im.width * 3, im.height * 3), Image.NEAREST).save(sys.argv[1])
