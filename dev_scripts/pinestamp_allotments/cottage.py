"""Writes the first version of the farm cottage's room (PinestampCottage), from Hoenn's own house tiles (gTileset_GenericBuilding).

Run:   .venv/bin/python dev_scripts/pinestamp_allotments/cottage.py
It won't write over a room that's already there: after the first time, edit the room in Porymap.
"""
import os, struct, sys

DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../data/layouts/PinestampCottage")
WALL, FLOOR, MAT = (1, 0), (0, 3), (0, 0)
SOLID = {0x25a, 0x25b, 0x262, 0x263, 0x24a, 0x24b, 0x252, 0x253, 0x22a}           # bed, table, the plant's pot
ROOM = """
205 205 207 205 205 205 279 27a 26e 26f
20d 20d 20f 20d 20d 20d 281 282 276 277
25a 25b 224 224 224 224 289 28a 27e 27f
262 263 223 223 223 223 223 223 223 223
239 223 223 223 223 22b 24a 24b 223 223
239 223 223 223 223 223 252 253 223 223
239 223 223 223 223 223 223 223 223 223
239 223 223 223 223 223 223 223 223 222
239 223 223 223 208 209 223 223 223 22a
"""


def main():
    rows = [[int(c, 16) for c in r.split()] for r in ROOM.strip().split("\n")]
    assert {len(r) for r in rows} == {10} and len(rows) == 9
    if os.path.exists(os.path.join(DIR, "map.bin")):
        sys.exit("The room's already there. Edit it in Porymap.")
    os.makedirs(DIR, exist_ok=True)
    cells = []
    for y, r in enumerate(rows):
        for m in r:
            c = WALL if y < 2 or m in SOLID else MAT if m in (0x208, 0x209) else FLOOR
            cells.append(m | c[0] << 10 | c[1] << 12)
    open(os.path.join(DIR, "map.bin"), "wb").write(struct.pack("<90H", *cells))
    open(os.path.join(DIR, "border.bin"), "wb").write(struct.pack("<4H", *[1] * 4))


main()
