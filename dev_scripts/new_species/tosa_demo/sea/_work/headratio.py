#!/usr/bin/env python3
"""Head-height / front-height ratio of a 3D design: imports the design script as a module and
counts the rows owned by the given head part(s) (and their paints) in the front pose.

    .venv/bin/python dev_scripts/new_species/tosa_demo/sea/_work/headratio.py moolaut3d head
"""
import importlib
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
mod = importlib.import_module(sys.argv[1])
heads = set(sys.argv[2].split(","))
pose = mod.d._front
owner = pose.geometry()[0]
rows_all, rows_head = set(), set()
for y, row in enumerate(owner):
    for x, p in enumerate(row):
        if p is None:
            continue
        rows_all.add(y)
        if (p.clip or p.name) in heads:
            rows_head.add(y)
th = max(rows_all) - min(rows_all) + 1
hh = max(rows_head) - min(rows_head) + 1
print("front height %d, head %d (rows %d-%d), ratio %.2f" % (th, hh, min(rows_head), max(rows_head), hh / th))
