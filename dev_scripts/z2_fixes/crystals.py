#!/usr/bin/env python3
"""Z2: the Heart and Space chambers' crystals (gTileset_TanobyChamber 0x326/0x327/0x348/0x349 and
0x31E/0x31F/0x34A/0x34B) sat on a darker square of floor drawn into their own tiles. Put the chamber's floor
(0x333) behind each crystal instead: crystal pixels stay, the dark shading touching them stays, every other
background pixel becomes the floor's pixel at the same place. Edits the crystal tiles in place (only these
metatiles use them; 0x348-0x34F are the same tiles flipped).

    python crystals.py [--write]
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import copymeta as C

CRYSTALS = {"heart": (0x2AC, 0x2AD, 0x2BC, 0x2BD, 0x2AE, 0x2AF, 0x2BE, 0x2BF),
            "space": (0x28C, 0x28D, 0x29C, 0x29D, 0x28E, 0x28F, 0x29E, 0x29F)}
GEMS = {"heart": {0x8, 0xC, 0xD, 0xE}, "space": {0x8, 0x9, 0xA, 0xB}}
FLOOR = (0x2C2, 0x2C3, 0x2D2, 0x2D3)             # 0x333's tiles, top left, top right, bottom left, bottom right
SHADE = {6, 7}


def main(write):
    s = C.Sec("tanoby_chamber")
    own = {}
    for i, m in enumerate(s.metas):
        for e in m:
            own.setdefault(e & 1023, set()).add(512 + i)
    changed = 0
    for name, tiles in CRYSTALS.items():
        for half in (tiles[:4], tiles[4:]):
            # the 16x16 picture of one crystal metatile, so shading can be checked across tile edges
            big = [[0] * 16 for _ in range(16)]
            for q, t in enumerate(half):
                assert own[t] <= {0x326, 0x327, 0x348, 0x349, 0x31E, 0x31F, 0x34A, 0x34B, 0x34C, 0x34D, 0x34E, 0x34F}, (hex(t), own[t])
                px = s.tile(t - 512)
                for y in range(8):
                    for x in range(8):
                        big[q // 2 * 8 + y][q % 2 * 8 + x] = px[y][x]
            gem = {(x, y) for y in range(16) for x in range(16) if big[y][x] in GEMS[name]}
            near = {(x + dx, y + dy) for x, y in gem for dx in (-1, 0, 1) for dy in (-1, 0, 1)}
            for q, t in enumerate(half):
                fl = s.tile(FLOOR[q] - 512)
                new = []
                for y in range(8):
                    row = []
                    for x in range(8):
                        X, Y = q % 2 * 8 + x, q // 2 * 8 + y
                        v = big[Y][X]
                        keep = (X, Y) in gem or ((X, Y) in near and v in SHADE)
                        row.append(v if keep else fl[y][x])
                    new.append(tuple(row))
                new = tuple(new)
                if new != s.tile(t - 512):
                    changed += 1
                    s.put(t - 512, new)
    print("tiles changed", changed)
    if write:
        s.save()


if __name__ == "__main__":
    main("--write" in sys.argv)
