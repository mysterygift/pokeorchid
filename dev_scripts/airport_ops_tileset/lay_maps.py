"""One-off: lay the rooms out. ChanguAirport_Cargo keeps its layout and gets the new walls; ChanguAirport_Tower (blank
until now) gets the hall and cab of rooms.tower(); ChanguAirport_TowerLift is new. It refuses to touch a map that has
been edited since, so it can't undo work done in Porymap.

usage: .venv/bin/python dev_scripts/airport_ops_tileset/lay_maps.py
"""
import hashlib
import json
import os
import struct

import carried
import rooms
from kit import ROOT

KIT = json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "kit.json")))
UNTOUCHED = ("5bbd7e23cd8a5204d8b1413a7154ba42", "8fcf61ad32cb4b2c9614659178045bd8", "0722c494fb9e2d7f80e5df8cae8daca8")       # the blank tower, then its and the lift's first versions


def path(m, f):
    return os.path.join(ROOT, "data/layouts/ChanguAirport_" + m, f)


def cells(name, room):
    out = []
    for y in range(room.h):
        for x in range(room.w):
            n, i, j = room.at[x, y]
            out.append(int(KIT[name][n][j].split()[i], 16))
    return out


def save(m, name, room, border):
    os.makedirs(os.path.dirname(path(m, "")), exist_ok=True)
    open(path(m, "map.bin"), "wb").write(struct.pack("<%dH" % (room.w * room.h), *cells(name, room)))
    b = int(KIT[name][border][0].split()[0], 16)
    open(path(m, "border.bin"), "wb").write(struct.pack("<4H", *[b] * 4))


raw = list(struct.unpack("<280H", open(path("Cargo", "map.bin"), "rb").read()))
if any(c & 1023 in (768, 769, 770) for c in raw):                    # still the terminal's wall
    keep = set(carried.IDS.values())
    for i, c in enumerate(raw):
        if c & 1023 not in keep:
            assert i < 40, (i, c)
            piece = "sliding wall panel" if i % 20 == 16 else "wall"
            raw[i] = c & 0xFC00 | int(KIT["cargo"][piece][i // 20], 16) & 1023      # your collision and elevation
    open(path("Cargo", "map.bin"), "wb").write(struct.pack("<280H", *raw))
    print("cargo: walls changed")


def untouched(m):
    f = path(m, "map.bin")
    return not os.path.exists(f) or hashlib.md5(open(f, "rb").read()).hexdigest() in UNTOUCHED


if untouched("Tower"):
    save("Tower", "tower", rooms.tower(False)[0], "tower edge void")
    print("tower: laid out")
if untouched("TowerLift"):
    save("TowerLift", "tower", rooms.car()[0], "tower edge void")
    print("lift: laid out")
if not os.path.exists(path("TowerFloors", "map.bin")):
    save("TowerFloors", "tower", rooms.floors()[0], "tower edge void")
    print("floors: laid out")
