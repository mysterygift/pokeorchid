"""G4: the gatehouse across the East Tosa Reserve / Bura City join (mockup, round 2). Writes mockups/11_gatehouse_split.png
and prints every cell that would change.

The owner, 25 Dec 2026: "need to have gatehouse buildings on both sides of the map connection, i recommend them bisecting
the gatehouse building across the map connection boundary". This supersedes round 1 (gatehouse.py, the maps unjoined).

  * The route gatehouse (station_gatehouse/kit.json, checkpoint_ns, 9 x 7), the art it already has in gTileset_TosaReserve.
    Rows 0-3 (the back canopy and the roof) at the bottom of the Reserve, x 32-40, y 76-79; rows 4-6 (the eaves and the
    front with its door) at the top of Bura, x 16-24, y 0-2. The join's offset is 16, so they are one building.
  * The maps stay joined. Each map draws its own cells and the other's across the join with its own tileset, so every
    piece needs the same id in both: 32 ids that neither tileset draws, the Reserve's pointing at the tiles it already has,
    Bura's at 48 tiles copied in (2 of the 50 are there already).
  * In at the back door on the Reserve side, out at the front door into Bura, and the reverse.

    .venv/bin/python -B dev_scripts/g4_bura_library/gatehouse2.py
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "g3_city_hall"))
from common import *  # noqa

OUT = os.path.join(HERE, "mockups")
KIT = json.load(open(os.path.join(HERE, "..", "station_gatehouse", "kit.json")))["tosa"]["checkpoint_ns"]
OFF = 16                         # Reserve x = Bura x + 16
RX, RY = 32, 76                  # kit (0, 0) in the Reserve
SPLIT = 4                        # kit rows 0-3 in the Reserve, 4-6 in Bura (y 0-2)
BX = RX - OFF
GRASS = 0x3001
LIB = (2, 1, 14, 6)              # Bura's cells the treeline table draws as forest from other tilesets
CROWN, TRUNK = 0x1D4, 0x1E4


def plan():
    R, B = Layout("EastTosaReserve"), Layout("BuraCity")
    rg = [row[:] for row in R.cells]
    bg = [row[:] for row in B.cells]
    rch, bch = {}, {}

    def put(g, ch, x, y, v, why):
        if g[y][x] != v:
            ch[(x, y)] = (g[y][x], v, why)
            g[y][x] = v
    for j, row in enumerate(KIT["rows"]):
        for i, v in enumerate(row):
            if v is None:
                continue
            if j < SPLIT:
                put(rg, rch, RX + i, RY + j, v, "gatehouse, row %d" % j)
            else:
                put(bg, bch, BX + i, j - SPLIT, v, "gatehouse, row %d" % j)
    for y in (77, 78, 79):
        put(rg, rch, RX + 9, y, GRASS, "the half tree east of the gatehouse")
    for y in (0, 1):
        put(bg, bch, BX + 9, y, GRASS, "the half tree east of the gatehouse")
    return R, B, rg, bg, rch, bch


def border(L):
    return struct.unpack("<4H", open(os.path.join(ROOT, L.l["border_filepath"]), "rb").read()[:8])


def building(home, x, y, built):
    """Is this one of the gatehouse's cells (by position, in the plan drawn)?"""
    if not built:
        return False
    for j, row in enumerate(KIT["rows"]):
        for i, v in enumerate(row):
            if v is not None and (home, x, y) == (("R", RX + i, RY + j) if j < SPLIT else ("B", BX + i, j - SPLIT)):
                return True
    return False


def view(R, B, rg, bg, side, copied=True):
    """The scene as one map's buffer has it: its own cells and 7 rows of the other's, all in its own tileset."""
    own = R if side == "R" else B
    if side == "R":
        y0, y1, x0, x1 = 64, 80 + 7, 20, 50
    else:
        y0, y1, x0, x1 = 80 - 7, 80 + 12, 20, 50
    im = Image.new("RGBA", ((x1 - x0) * 16, (y1 - y0) * 16))
    for y in range(y0, y1):
        for x in range(x0, x1):
            if y < 80:
                v = rg[y][x] if 0 <= x < R.w else border(own)[(x & 1) + (y & 1) * 2]
                cx, cy, home = x, y, "R"
            else:
                bx, by = x - OFF, y - 80
                v = bg[by][bx] if 0 <= bx < B.w else border(own)[(x & 1) + (y & 1) * 2]
                cx, cy, home = bx, by, "B"
                if side == "R" and LIB[0] <= bx <= LIB[2] and LIB[1] <= by <= LIB[3]:
                    v = ((TRUNK if by & 1 else CROWN) + (bx & 1))          # the treeline table, as on dev
            mid = v & 0x3FF
            ts = own.ts
            if building(home, cx, cy, rg is not R.cells) and copied:
                ts = R.ts                                              # the same pieces in both tilesets
            im.alpha_composite(ts.metatile(mid), ((x - x0) * 16, (y - y0) * 16))
    return Scene(im), x0, y0


def main():
    R, B, rg, bg, rch, bch = plan()
    panels = []
    s, x0, y0 = view(R, B, R.cells, B.cells, "R")
    panels.append(("East Tosa Reserve now (Bura's library drawn as trees by the table on dev)", s.out()))
    s, x0, y0 = view(R, B, rg, bg, "R")
    s.put(player(0), 36 - x0, 75 - y0)
    panels.append(("1. From the Reserve: the back of the gatehouse at the join; down the path onto the back door", s.out()))
    s, x0, y0 = view(R, B, R.cells, B.cells, "B")
    panels.append(("Bura City now: the road runs up into the Reserve", s.out()))
    s, x0, y0 = view(R, B, rg, bg, "B")
    s.put(player(0), 20 + OFF - x0, 80 + 3 - y0)
    panels.append(("3. From Bura: the front of the same building, its door on the road; out at (20, 3)", s.out()))
    s, x0, y0 = view(R, B, rg, bg, "B", copied=False)
    panels.append(("Bura without the pieces copied in: its tileset has other art at the Reserve's gatehouse ids", s.out()))
    inside = Scene(Layout("Gateway_NorthSouth").render())
    inside.put(npc("link_receptionist", 3), 1, 5).put(player(0), 4, 2)
    panels.append(("2. Inside (the map that's there): in at the north door, out at the south mat", inside.out()))
    notes = [
        "The walk: down the Reserve's path onto the back door (36, 76), DOWN: inside at (4, 1); down past the attendant to "
        "the mat (4, 9): out of the front door at Bura (20, 2), onto the road at (20, 3). Back: UP into the door (20, 2), "
        "up through the gatehouse, out at (36, 76) and up the path.",
        "Reserve, %d cells: the canopy at x 35-37, y 76 (over the path's last row) and the roof at x 32-40, y 77-79 (over "
        "two trees, the path's end and the grass gap); the half tree left at x 41, y 77-79 becomes grass." % len(rch),
        "Bura, %d cells: the eaves and front at x 16-24, y 0-2 (over two trees, the road's top three rows and the grass "
        "beside it); the half tree left at x 25, y 0-1 becomes grass. x 41 / x 25 is then a strip one cell wide from "
        "the Reserve down into Bura, ending at the Pokemon Centre's roof: harmless, but a way across without the "
        "gatehouse." % len(bch),
        "Warps (appended, every old one stays on its square): the Reserve's warp 0 at (36, 76), a south arrow -> the "
        "gatehouse's warp 1; Bura's warp 11 at (20, 2), the door -> the gatehouse's warp 0; the gatehouse's warp 0 (4, 9) "
        "-> Bura 11, warp 1 (4, 1) -> the Reserve 0. Connections stay. Nobody moves; no signs; the attendant keeps her "
        "one greeting.",
        "Tilesets: 32 new blocks at the same ids in both (ids neither draws: 275 free). gTileset_TosaReserve: 0 new tiles, "
        "they point at the gatehouse it already has. gTileset_BuraCity: 48 new tiles (80 of its 128 free slots left). "
        "All the building's colours are General's palettes 0, 2, 3 and 5, so no palette changes.",
        "The library: the Reserve still sees Bura's top rows west of the building (x 2-14 of Bura from the Reserve's "
        "x 18-31), so the treeline table on dev is still needed (the owner's \"drop treeline\" was for round 1, where "
        "the maps no longer joined). The other way would be three more rows of trees along the Reserve's south edge "
        "west of the building, over its long grass.",
    ]
    compose(panels, "G4  Round 2: the gatehouse across the East Tosa Reserve / Bura City join (3x)", notes,
            os.path.join(OUT, "11_gatehouse_split.png"), cols=2)
    for name, ch in (("Reserve", rch), ("Bura", bch)):
        print(name, len(ch), "cells")
        for (x, y), (a, b, why) in sorted(ch.items(), key=lambda t: (t[0][1], t[0][0])):
            print("  (%d, %d) 0x%04X -> 0x%04X  %s" % (x, y, a, b, why))


if __name__ == "__main__":
    main()
