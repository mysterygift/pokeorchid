"""Writes the first version of the bakery in Pinestamp (PinestampTown_Bakery), out of the hawker centre's kitchen and tables
(gTileset_HawkerCentre). No new art.

Run:   .venv/bin/python dev_scripts/pinestamp_allotments/bakery.py
It won't write over a room that's already there: after the first time, edit the room in Porymap.
"""
import os, struct, sys

DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../data/layouts/PinestampTown_Bakery")
WALK = {0x200, 0x201, 0x203, 0x21e, 0x217}      # floors, the kitchen's and the step down to the door. Everything else is solid
ROOM = """
208 218 218 218 218 218 218 218 218 218 208
22b 21d 21c 21b 219 21d 21c 219 21a 21a 22c
22b 25c 21e 21e 268 21e 25c 269 21e 23a 22c
22b 26a 26b 26b 26a 26b 26b 220 21e 23b 22c
22b 203 201 201 201 201 201 201 201 201 22c
22b 200 200 200 200 200 200 200 200 200 22c
22b 22d 230 22e 200 200 200 22d 236 239 22c
22b 200 200 200 200 200 200 200 200 23d 22c
208 209 209 209 209 217 209 209 209 209 208
"""


def main():
    rows = [[int(c, 16) for c in r.split()] for r in ROOM.strip().split("\n")]
    assert {len(r) for r in rows} == {11} and len(rows) == 9
    if os.path.exists(os.path.join(DIR, "map.bin")):
        sys.exit("The room's already there. Edit it in Porymap.")
    os.makedirs(DIR, exist_ok=True)
    cells = [m | ((0, 3) if m in WALK else (1, 0))[0] << 10 | ((0, 3) if m in WALK else (1, 0))[1] << 12 for r in rows for m in r]
    open(os.path.join(DIR, "map.bin"), "wb").write(struct.pack("<99H", *cells))
    open(os.path.join(DIR, "border.bin"), "wb").write(struct.pack("<4H", *[0x208] * 4))


main()
