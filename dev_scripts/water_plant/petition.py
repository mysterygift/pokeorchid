"""The petition's table in five towns (docs/orchid/water_plant.md, W2). These are the mockups. Look C was picked, and install_petition.py puts it in the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/petition.py"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(1, os.path.join(HERE, "..", "desalination_plant"))
import kit  # noqa: E402
import petition_art as A  # noqa: E402

kit.OUT = os.path.join(HERE, "mockups")
PINE = json.load(open("dev_scripts/pinestamp_tileset/kit.json"))["pinestamp"]["prefabs"]
# where the table's middle square is, and everybody who comes with it: sprite, x, y, facing. The same numbers are used in the towns' map.json
TOWNS = {
    "ChanguCity": ("Changu City, outside the station", (21, 13), (13, 6, 33, 20), [
        ("man_1", 20, 12, "down"), ("clerk", 22, 12, "down"), ("woman_2", 19, 15, "right"), ("old_man", 23, 15, "up"), ("pokemon_ranger_m", 24, 14, "left"), ("gentleman", 26, 13, "left")]),
    "FaberTown": ("Faber Town, by the road up to the falls", (24, 9), (13, 3, 33, 17), [
        ("clerk", 24, 8, "down"), ("meru", 22, 10, "right"), ("old_woman", 25, 11, "up")]),
    "PinestampTown": ("Pinestamp Town, by the road south", (13, 30), (5, 23, 25, 36), [
        ("clerk", 13, 29, "down"), ("farmer_m", 11, 31, "right"), ("farmer_f", 15, 31, "left")]),
    "TelokTown": ("Telok Town, outside Palm's lab", (29, 8), (19, 1, 39, 15), [
        ("clerk", 29, 7, "down"), ("prof_birch", 32, 8, "left")]),
    "TimahCity": ("Timah City, by the Reserve's gatehouse", (16, 32), (8, 24, 28, 37), [
        ("clerk", 16, 31, "down"), ("pokemon_ranger_f", 14, 33, "right"), ("hana", 18, 33, "left")]),
}

BOARD = {"FaberTown": (23, 8)}                                          # two to the left of the table's middle, but there it would block Faber's road


def town(name, look="B", people=True):
    title, (tx, ty), (x0, y0, x1, y1), who = TOWNS[name]
    g, s, sec = kit.grid(name)
    m = kit.Room(x1 - x0 + 1, y1 - y0 + 1, sec, 0x001)
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            m.block(x - x0, y - y0, g[y][x], s[y][x])
    if look == "A":
        rows = PINE["Stall: Flowers"][:2] + [PINE["Stall, packed up"][1]] + [PINE["Stall: The player's pitch"][3]]
        for j, r in enumerate(rows):
            for i, c in enumerate(r):
                n = int(c.split("/")[0], 16)
                im = kit.lift(kit.meta("pinestamp", n), [kit.meta("pinestamp", 0x001)])
                px, py = (tx - 1 + i - x0) * 16, (ty - len(rows) + 1 + j - y0) * 16
                m.topim.alpha_composite(im, (px, py)) if j != 2 else m.im.alpha_composite(im, (px, py))
        m.topim.alpha_composite(A.papers(), ((tx - 1 - x0) * 16, (ty - y0) * 16 - 2))
    else:
        m.who(A.table() if look != "V1" else A.table_one(), tx - x0, ty - y0)
        if look == "C":
            bx, by = BOARD.get(name, (tx - 2, ty))
            assert not s[by][bx], (name, "the board would stand in something")
            m.who(A.board(), bx - x0, by - y0)
    for i in (-1, 0, 1):
        assert not s[ty][tx + i], (name, "the table would stand in something", tx + i, ty)
    for n, x, y, f in who if people else ():
        assert not s[y][x], (name, n, "would stand in something", x, y)
        if look == "A" and (x, y) == (20, 12):
            x, y = 18, 12
        if look == "A" and (x, y) == (22, 12):
            x = 21
        m.who(kit.person(n, f), x - x0, y - y0)
    m.who(kit.person("brendan/walking", "up"), tx - x0, ty + 1 - y0, False)
    return m.render()


if __name__ == "__main__":
    cells = [("%s, %s" % (k, t), town("ChanguCity", k)) for k, t in (("A", "Pinestamp's market stall, nothing new drawn"), ("B", "a folding table with a cloth"), ("C", "B with a board beside it"))]
    kit.sheet("10_petition_table_looks.png", "The petition's table: three looks, on the day it starts in Changu", cells, 2, 3)
    kit.sheet("11_petition_towns.png", "The table in the other four towns (look C)", [(TOWNS[n][0], town(n, "C")) for n in TOWNS if n != "ChanguCity"], 2, 2)
    r = kit.Room(5, 3, "tosa_port", 0x001)
    cells = []
    for t, f in (("V1", A.table_one()), ("V2", A.table()), ("The board", A.board())):
        r = kit.Room(5, 3, "tosa_port", 0x001)
        r.who(f, 2, 1)
        cells.append((t, r.render()))
    kit.sheet("12_petition_table_close.png", "The table close up", cells, 4, 3)
