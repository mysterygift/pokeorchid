#!/usr/bin/env python3
"""Install Battle Resort's islet and the boardwalk to it: two tilesets and two maps' squares. The maps are drawn in resort.py and packed by pack.py.

Once the maps have been edited in Porymap, don't run it again: it would put them back as drawn here.
.venv/bin/python -B dev_scripts/battle_resort/install_resort.py [--dry]"""
import os
import struct
import sys

import resort as R

R.IMPASSABLE_SOUTH = 0x33                                         # MB_IMPASSABLE_SOUTH, checked against the headers
import kit                                                        # noqa: E402
import mockups as m                                               # noqa: E402
import pack                                                       # noqa: E402

# the doors, by what stands behind them. Only the open ones have a warp
DOORS = dict(cafe=(51, 49), exchange=(44, 33), house2=(54, 33), furniture=(37, 33), inn=(37, 18), house1=(44, 19), palace=(55, 24), contest=(54, 9), villa=(13, 11))
SHUT = ("furniture", "palace", "contest", "villa")
LIT = {"c": "window", "C": "window, pale"}


def slots(n):
    return R.zero, list(kit.PALS[n].values())


LAMPS = R.zero, [tuple(c) for c in pack.TOSA.pal(8)[1:]]
RESORT = {R.MISC: (R.zero, R.MISC_COLS), R.WHITE: slots("white"), R.GREY: slots("grey"), R.POOL: slots("pool"), R.LAMP: LAMPS,
          R.PALACE: (R.zero, R.PALACE_COLS), R.GRAVEL: (R.zero, R.GRAVEL_COLS)}
ROUTE = {**{k: (R.zero, v) for k, v in R.ROUTE_PALS.items()}, R.LAMP: LAMPS, R.GRAVEL: (R.zero, R.GRAVEL_COLS)}
DECK = range(984, 993)                                            # Tosa Port's decking, at its own numbers: the two maps meet on it


def compiled():
    out = []
    for name, pals, draw in (("battle_resort", RESORT, R.islet), ("resort_boardwalk", ROUTE, R.route)):
        p, r = pack.Pack(pals, DECK), draw()
        rows = p.compile(r.ground(), r.lay())
        assert not p.by["NO ROOM"] and not p.bent, (name, p.by["NO ROOM"], p.bent)
        out.append((name, p, rows))
        print(name, "tiles", len(p.tiles), "of 496, blocks", len(p.meta))
    rows = out[0][2]
    for n, (x, y) in DOORS.items():
        i = rows[y][x] & 1023
        assert out[0][1].attr[i] & 0xFF == pack.DOOR, (n, x, y)
        if n in SHUT:
            rows[y][x] |= 1 << 10
    return out


def glow(tone):
    ks = list(kit.PALS[tone])
    return "the windows", [ks.index(k) + 1 for k in LIT if k in ks]


def main():
    both = compiled()
    for name, p, rows in both:
        d = {"battle_resort": "BattleResort", "resort_boardwalk": "ResortBoardwalk"}[name]
        p.picture(rows).save(m.OUT + f"installed_{d}.png")
        if "--dry" in sys.argv:
            continue
        p.write("data/tilesets/secondary/" + name, {R.WHITE: glow("white"), R.GREY: glow("grey")} if name == "battle_resort" else {})
        os.makedirs("data/layouts/" + d, exist_ok=True)
        open(f"data/layouts/{d}/map.bin", "wb").write(struct.pack("<%dH" % (len(rows) * len(rows[0])), *(v for r in rows for v in r)))
        open(f"data/layouts/{d}/border.bin", "wb").write(struct.pack("<4H", *[368 | 1 << 12] * 4))      # open sea


if __name__ == "__main__":
    main()
