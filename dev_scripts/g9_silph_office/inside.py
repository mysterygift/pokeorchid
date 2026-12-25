"""G9: the Silph Co. office in Ube City, its closed top floor. Writes mockups/01_2f_stairs.png,
02_3f_options.png and 03_new_pieces_v1_v2.png.

Beat 5 of the Tiksi story (story_plan.md section 6): the staff say the President hasn't been himself since his holiday,
and he has had the top floor closed. His office gives him away; he battles you and escapes through the window. On his
desk: orders for cable and for Silph's signal-through-rock machine, signed in the real President's hand.

The new floor, UbeCity_SilphCo_3F (16 x 12, like the two below), is built in gTileset_SilphCoTiksi itself, from its own
walls, floor and furniture, plus five new pieces (art_silph.py), each V1 then V2. 2F gets a stair up in place of its
two shelves (moved one cell along), with a member of staff in front of it until the story opens the floor.

    python3 dev_scripts/g9_silph_office/inside.py
"""
import os
import struct
import sys

HERE = os.path.dirname(__file__)
sys.path.insert(0, os.path.join(HERE, "..", "g3_city_hall"))
from common import *  # noqa
from common import _tiles_of, _flipkey
import art_silph as ar

OUT = os.path.join(HERE, "mockups")
SIL = "gTileset_SilphCoTiksi"
Room.home = SIL   # the set's own cells are vanilla (not counted); only new art and lifted pieces are
ROOT_ = os.path.join(HERE, "..", "..")
FLOOR = 0x252
STAIRS = [[0x27C, 0x27D, 0x27E], [0x284, 0x285, 0x286], [0x28C, 0x28D, 0x28E]]
SHELF = [[0x22C, 0x22D], [0x234, 0x235]]
DESK = [[0x29F, 0x2A0, 0x2A1], [0x2A2, 0x2A3, 0x2A4]]       # the white table (1F's samples table), the President's desk
PAIR = [[0x260, 0x261], [0x253, 0x254], [0x28A, 0x28B]]   # two desks with screens
BOX, BOX2, BOX_LOW = 0x2A6, 0x2A7, 0x2A8
SIDE = 0x2A5                                              # the small yellow table
PLANT = 0x29E
CHAIR_L, CHAIR_R = 0x25E, 0x256
V = 2


def shell(r, stairs_x=12):
    """Back wall (rows 0-2), left wall, floor, as the floors below."""
    r.floor(SIL, FLOOR, (0, 3, 16, 12))
    for x in range(16):
        r.put(SIL, 0x25F, x, 0).put(SIL, 0x267, x, 1).put(SIL, 0x27A, x, 2)
    r.put(SIL, 0x26A, 0, 2)
    for y in range(3, 12):
        r.put(SIL, 0x272, 0, y)
    r.block(SIL, STAIRS, stairs_x, 0)
    r.put(SIL, 0x25D, 6, 11).put(SIL, 0x25D, 9, 11).put(SIL, 0x25D, 15, 11)


def window(r, version):
    wall = r.im.crop((5 * 16, 16, 9 * 16, 48))
    r.art(ar.window(version), 5, 1, under=wall)


def chart(r, version, x):
    wall = r.im.crop((x * 16, 16, x * 16 + 32, 48))
    piece = Image.new("RGBA", (32, 32), (0, 0, 0, 0))
    piece.alpha_composite(ar.sea_chart(version), (1, 3))
    under = wall.copy()
    under.alpha_composite(piece)
    r.art(under, x, 1, under=wall)


def on(r, art, x, y, dx=0, dy=0):
    """New art laid on a cell that's already there (a desk, a box, the floor)."""
    cell = r.im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))
    top = cell.copy()
    top.alpha_composite(art, (dx, dy))
    r.art(top, x, y, under=cell)


def floor_3f_a(version=V):
    """A: the office kept as it was. Nothing is out of place except what he brought."""
    r = Room(16, 12)
    shell(r)
    r.block(SIL, SHELF, 1, 1)
    r.block(SIL, SHELF, 3, 1)
    window(r, version)
    chart(r, version, 9)
    r.block(SIL, DESK, 6, 4)
    on(r, ar.orders(version), 7, 4, 2, 2)
    r.put(SIL, CHAIR_L, 5, 7).put(SIL, CHAIR_R, 9, 7)
    r.put(SIL, SIDE, 11, 4)
    on(r, ar.tea_tray(version), 11, 4, 0, 1)
    r.put(SIL, PLANT, 1, 10).put(SIL, PLANT, 14, 10)
    r.npc("gentleman", 7, 3, "S")
    r.npc("player", 7, 7, "N")
    r.label("open window", 5.2, 0.15).label("sea chart", 9, 3.0).label("cold tea", 11, 5.3)
    r.label("the orders", 5.6, 6.1).label("stairs down", 12.1, 3.1)
    return r


def floor_3f_b(version=V):
    """B: the office half emptied. The shelves are gone, the desks pushed aside, cable drums on the floor."""
    r = Room(16, 12)
    shell(r)
    window(r, version)
    chart(r, version, 1)
    r.block(SIL, DESK, 6, 4)
    on(r, ar.orders(version), 7, 4, 2, 2)
    # boxes where the shelves were, more stacked by the wall
    for (x, y, m) in ((1, 3, BOX2), (2, 3, BOX), (1, 4, BOX_LOW), (3, 3, BOX), (14, 6, BOX2), (15, 6, BOX2),
                      (15, 7, BOX_LOW), (14, 7, BOX)):
        r.put(SIL, m, x, y)
    on(r, ar.tea_tray(version), 3, 3, 0, 0)
    # the desks pushed against the wall, one screen face down
    r.block(SIL, PAIR, 12, 8)
    for (x, y) in ((2, 8), (3, 8), (2, 9), (10, 5)):
        on(r, ar.cable_drum(version), x, y, 1, 1)
    r.npc("gentleman", 7, 3, "S")
    r.npc("player", 7, 7, "N")
    r.label("open window", 5.2, 0.15).label("chart: five marks", 1, 3.0).label("cold tea", 3.1, 4.3)
    r.label("cable drums", 1.4, 10.9).label("the orders", 5.6, 6.1)
    return r


def floor_2f():
    """2F as it is, with its two shelves moved one cell east and a stair up in their place."""
    L = Layout("UbeCity_SilphCo_2F")
    r = Room(16, 12)
    for y in range(12):
        for x in range(16):
            r.put(SIL, L.mid(x, y), x, y)
    r.put(SIL, 0x267, 1, 1).put(SIL, 0x27A, 1, 2)
    r.block(SIL, STAIRS, 1, 0)
    r.block(SIL, SHELF, 4, 1)
    r.block(SIL, SHELF, 6, 1)
    r.npc("devon_employee", 2, 3, "S")
    r.npc("player", 2, 5, "N")
    r.label("new stair up (to 3F)", 0.2, 3.9).label("stair down", 12.1, 3.1)
    return r


def _used_tiles(path):
    d = open(path, "rb").read()
    return {struct.unpack("<H", d[i:i + 2])[0] & 0x3FF for i in range(0, len(d), 2)} - set(range(512))


def budget_3f(rooms):
    """New tiles for the pieces, against what the Lab and Silph pair can already draw (they share one tiles.png)."""
    ts = tset(SIL)
    known = known_tiles(ts)
    pals = [[c for c in ts.pals[p][1:] if c != (0, 0, 0)] for p in range(6, 11)]
    new, remapped = {}, 0
    for r in rooms:
        r.layer, n = fit_tiles(r.layer, pals, keep_prim=ts.pals[:6])
        remapped += n
        for pos, rows in _tiles_of(r.layer).items():
            k = _flipkey(rows)
            if k not in known:
                new.setdefault(k, rows)
    clashes = 0
    for rows in new.values():
        cols = {c for row in rows for c in row if c is not None}
        if not any(cols <= set(p) for p in pals):
            clashes += 1
    sec = "data/tilesets/secondary/"
    used = _used_tiles(os.path.join(ROOT_, sec, "lab/metatiles.bin")) | _used_tiles(
        os.path.join(ROOT_, sec, "silph_co_tiksi/metatiles.bin"))
    free = 512 - len(used) - 16  # 496-511 stay for opening doors
    metas = os.path.getsize(os.path.join(ROOT_, sec, "silph_co_tiksi/metatiles.bin")) // 16
    return dict(new=len(new), remapped=remapped, clashes=clashes, free=free, metas=metas)


def main():
    a, b = floor_3f_a(), floor_3f_b()
    ba = budget_3f([a])
    bb = budget_3f([b])
    f2 = floor_2f()
    tail = ("gTileset_SilphCoTiksi draws from the Lab's tiles.png (shared with gTileset_Lab: %d tiles free between them, "
            "%d of 512 metatiles used). New tiles: A %d, B %d, every one in the set's palette 7 (no new palette; 11 and "
            "12 stay free), clashes %d. Left after A: %d; after B: %d." %
            (ba["free"], ba["metas"], ba["new"], bb["new"], ba["clashes"] + bb["clashes"], ba["free"] - ba["new"],
             bb["free"] - bb["new"]))
    compose([("A  as he found it", a.render()), ("B  half emptied (my pick)", b.render())],
            "G9  Silph Co. Ube, 3F: the President's office (16 x 12, 3x)", [
                "The floor he had closed. Both: the big window behind the desk with its right sash open and the "
                "curtain blowing out (he leaves that way after the battle); the orders for cable and the signal "
                "machine on the desk, signed in the real President's hand; three cups of tea, poured and cold (he "
                "can't remember how he takes it); a Torrent sea chart on the wall.",
                "A: the office looks as it always did, with shelves, plants and chairs for visitors; the chart and the "
                "tea are the only wrong notes. Subtle: the player has to look.",
                "B: he's been packing. The shelves have gone into boxes, the desks are pushed against the wall, and "
                "drums of cable stand on the floor. The chart has five red marks, the five giants' shrines. It reads at "
                "a glance and points at the orders. My pick, as it carries the story without a line of dialogue.",
                tail,
            ], os.path.join(OUT, "02_3f_options.png"), cols=2)
    compose([("2F with the stair up", f2.render())], "G9  Silph Co. Ube, 2F: a way up (16 x 12, 3x)", [
        "The two shelves move one cell east and a stair up (the same metatiles as the stair down) takes their place. "
        "A member of staff stands in front of it: \"The President's had the top floor closed.\" He steps aside once "
        "the staff have told you about the holiday. Map changes only: no new tiles.",
    ], os.path.join(OUT, "01_2f_stairs.png"))
    # pieces sheet
    rows = []
    for v in (1, 2):
        ra, rb = floor_3f_a(v), floor_3f_b(v)
        rows.append([("window", up(ra.im.crop((4 * 16, 0, 10 * 16, 3 * 16)), 5)),
                     ("chart", up(rb.im.crop((1 * 16, 16, 3 * 16, 3 * 16)), 5)),
                     ("orders on the desk", up(ra.im.crop((6 * 16, 4 * 16, 9 * 16, 6 * 16)), 5)),
                     ("tea", up(ra.im.crop((11 * 16, 4 * 16, 12 * 16, 5 * 16)), 5)),
                     ("cable drums", up(rb.im.crop((2 * 16, 8 * 16, 4 * 16, 10 * 16)), 5))])
    panels = [("%s, V%d" % (n, v + 1), im) for v in (0, 1) for (n, im) in rows[v]]
    compose(panels, "G9  New pieces, V1 (top) then V2, in place on the Silph walls, desk and floor (5x)", [
        "V1: flat. V2: the window's open sash seen edge-on with a lit edge, the curtain in two tones with folds, a glint "
        "on the closed pane, the sill lit on top with a shadow below; the chart's marks doubled, a ring round Mt. Drake "
        "and soundings at sea, pins at the corners; the cups as short cylinders you look into, with the tray's back lip "
        "lit and a shadow at its foot; the drum standing on its rim, its top flange an oval with the hole, cable in "
        "bands, a floor shadow along the foot and right side; the orders as two sheets, one over the other, with a pen.",
        "All in the set's palette 7. The writing is lines only.",
    ], os.path.join(OUT, "03_new_pieces_v1_v2.png"), cols=5)
    print(tail)


if __name__ == "__main__":
    main()
