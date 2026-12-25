"""G9, option B (approved), after the detail and perspective pass. Writes mockups/04_pass_v1_v2.png (each new piece,
V1 = the approved first pass against V2, in place at 5x) and mockups/05_3f_b_v2.png (the whole floor at 3x).

    python3 dev_scripts/g9_silph_office/inside_v2.py
"""
import os
import sys

HERE = os.path.dirname(__file__)
sys.path.insert(0, os.path.join(HERE, "..", "g3_city_hall"))
sys.path.insert(0, HERE)            # first, so `inside` is G9's (G3 has an inside.py too)
from common import *  # noqa
import inside as v1
import art_silph2 as a2

OUT = os.path.join(HERE, "mockups")
SIL, FLOOR = v1.SIL, v1.FLOOR


def _on(r, art, x, y):
    """New art over what is there already; only the pixels that differ go in the counted layer."""
    w, h = art.size
    under = r.im.crop((x * 16, y * 16, x * 16 + w, y * 16 + h))
    top = under.copy()
    top.alpha_composite(art)
    r.art(top, x, y, under=under)


def floor_3f_b2():
    r = Room(16, 12)
    v1.shell(r)
    _on(r, a2.window(), 5, 1)
    _on(r, a2.sea_chart(), 3, 1)
    r.block(SIL, v1.DESK, 6, 4)
    _on(r, a2.orders(), 7, 4)
    r.put(SIL, v1.SIDE, 10, 4)
    _on(r, a2.tea_tray(), 10, 4)
    # packing boxes where the shelves stood, and more by the east wall
    _on(r, a2.box_stack(), 1, 2)
    _on(r, a2.box_open(), 2, 3)
    _on(r, a2.box_taped(), 1, 4)
    _on(r, a2.box_stack(), 15, 5)
    _on(r, a2.box_open(), 14, 6)
    _on(r, a2.box_taped(), 14, 7)
    _on(r, a2.box_taped(), 15, 7)
    r.block(SIL, v1.PAIR, 12, 8)
    for (x, y) in ((2, 8), (3, 8), (2, 9), (11, 6)):
        _on(r, a2.cable_drum(), x, y)
    r.npc("gentleman", 7, 3, "S")
    r.npc("player", 7, 7, "N")
    r.label("open window", 5.8, 0.15).label("chart: five marks", 2.3, 0.15).label("cold tea", 10, 5.3)
    r.label("boxes", 0.2, 5.4).label("cable drums", 1.4, 10.9).label("the orders", 5.6, 6.1)
    return r


def crop(r, x0, y0, x1, y1, s=5):
    return up(r.im.crop((x0 * 16, y0 * 16, x1 * 16, y1 * 16)), s)


def main():
    b2 = floor_3f_b2()
    b1, a1 = v1.floor_3f_b(2), v1.floor_3f_a(2)
    cost = v1.budget_3f([b2])
    old = v1.budget_3f([v1.floor_3f_b(2)])
    tail = ("New tiles for option B after the pass: %d (the first pass: %d), against the Lab's tiles.png shared with "
            "gTileset_Lab (%d free), so %d left. Palettes: the set's own 7 (window, chart, orders, tea) and 8 (drums, "
            "boxes, as the vanilla boxes); no new palette, 11 and 12 stay free. Clashes %d; tiles put onto a palette "
            "they didn't fit: %d." % (cost["new"], old["new"], cost["free"], cost["free"] - cost["new"],
                                      cost["clashes"], cost["remapped"]))
    pairs = [
        ("window", crop(b1, 5, 0, 10, 3), crop(b2, 5, 0, 10, 3)),
        ("chart", crop(b1, 1, 1, 3, 3), crop(b2, 3, 1, 5, 3)),
        ("orders on the desk", crop(b1, 6, 4, 9, 6), crop(b2, 6, 4, 9, 6)),
        ("tea", crop(a1, 11, 4, 12, 5), crop(b2, 10, 4, 11, 5)),
        ("cable drums", crop(b1, 2, 8, 4, 10), crop(b2, 2, 8, 4, 10)),
        ("boxes (V1: vanilla)", crop(b1, 1, 2, 4, 5), crop(b2, 1, 2, 4, 5)),
    ]
    panels = []
    for n, p1, p2 in pairs:
        panels.append((n + ", V1", p1))
        panels.append(("V2", p2))
    compose(panels, "G9  Silph Co. Ube 3F, option B: the detail and perspective pass, V1 then V2 (5x)", [
        "Window: the right casement now stands open on its hinge at the mullion, swung out so its free edge is further "
        "away (narrower and higher), and the curtain blows in over the sill; the left casement is shut, its curtain "
        "tied back, two glints on the glass. Through it, Mt. Drake with snow on top and its right flank in shade, and "
        "dry hills with lit crests and brown slopes; the lintel shades the top of the glass, the sill throws a shadow "
        "on the wall.",
        "Chart: Torrent's chart of Tiksi on two pins, the sea with shallows along the coast, a ship's track from the "
        "south, a compass, Mt. Drake ringed, the five shrines crossed in red, its corner curling forward; a shadow on "
        "the wall. Orders: two sheets lying flat, the lower one askew, writing, a blue signature, a red stamp, a pen "
        "across the corner, shadows in the desk's own stone. Tea: three cups seen from above on a tray that fits the "
        "small table's top, tea in each with a highlight, a dry spoon.",
        "Cable drums: wooden drums on their sides, flanges seen almost edge-on (the near one shows a sliver of its face "
        "and the axle hole, the far one only its rim), cable wound between and lit along the top, a loose end on the "
        "floor. Boxes (new): packing boxes in 3/4 view with lit tops, parcel tape and labels; one stack of two, and "
        "open ones with files and books inside. Floor shadows along the foot and right side in the vanilla boxes' "
        "grey.",
        tail,
    ], os.path.join(OUT, "04_pass_v1_v2.png"), cols=4)
    compose([("B  after the pass", b2.render())], "G9  Silph Co. Ube, 3F, option B with the new pieces (16 x 12, 3x)", [
        "As approved, with the pieces redrawn. The tea moves to the small table beside the desk and one drum moves "
        "to make room; the chart moves one cell east so the boxes can stand where the shelves were.",
        tail,
    ], os.path.join(OUT, "05_3f_b_v2.png"))
    print(tail)


if __name__ == "__main__":
    main()
