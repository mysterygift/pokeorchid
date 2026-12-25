"""G4 round 3: the library inside with the perspective pass on every piece (art_library3.py). Writes
mockups/08_inside_depth.png (the room, V2, with people) and 09_inside_depth_v1_v2.png (each piece in place, V1 against V2).

V1 is round 2's room as approved and built (inside2.room(2)); V2 the same plan, cells and collision, every piece redrawn:
the bookcases, the reading desks and their lamps, the Unown case, the rope, the counter, the trolley, the armchairs, the
newspaper rack, today's front page and the back-issues desk. The rugs, walls, windows, clock, blackboard and floor stay.

    .venv/bin/python dev_scripts/g4_bura_library/inside3.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "g3_city_hall"))
from common import *  # noqa
import art_library2 as a2
import art_library3 as a3
import inside2 as I

OUT = os.path.join(HERE, "mockups")


def piece(r, fn, x, y, w, h, *args):
    X, Y = x * 16, y * 16
    under = r.im.crop((X, Y, X + w * 16, Y + h * 16))
    r.art(fn(under, *args), x, y, under=under)


def room():
    r = Room(I.W, I.H)
    r.home = I.SCH
    r.floor(I.SCH, I.FLOOR, (0, 4, I.W, I.H))
    I.wall(r)
    I.on_floor(r, a2.rug(2, 6, 3), 6, 5)
    for j, y in enumerate((9, 12, 15)):
        piece(r, a3.bookcases, 0, y, 10, 2, 5, j * 5)
    piece(r, a3.case, 12, 6, 4, 3)
    piece(r, a3.rope, 11, 9, 6, 1)
    for y in (12, 15):
        for x in (12, 14, 16):
            piece(r, a3.desk, x, y, 1, 2, "lamp")
    I.on_floor(r, a2.rug(2, 5, 4), 21, 6)
    piece(r, a3.stand, 22, 4, 2, 2)
    piece(r, a3.rack, 25, 4, 2, 2)
    l7 = list(a2.L7.values())
    for (x, y) in ((21, 7), (21, 8), (25, 7), (25, 8)):         # the TV studio's armchairs as they are, with a shadow
        box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
        rug = r.im.crop(box)
        r.put(I.TV, 0x21A, x, y, key=0x214)
        r.layer.paste(snap(r.layer.crop(box), l7), box[:2])
        r.art(a3.cast_shadow(rug, r.im.crop(box)), x, y, under=rug)
    piece(r, a3.desk, 20, 4, 1, 2, "papers")
    piece(r, a3.counter, 20, 14, 4, 4)
    piece(r, a3.trolley, 25, 15, 1, 2)
    r.put(I.SCH, 0x006, 13, 18).put(I.SCH, 0x007, 14, 18)
    return r


def room_mix():
    """The owner's pick (25 Dec 2026): round 2's room (V1) with only the Unown case and its rope from the perspective pass."""
    def case(r):
        piece(r, a3.case, 12, 6, 4, 3)
        piece(r, a3.rope, 11, 9, 6, 1)
    return I.room(2, case=case)


def people(r):
    r.npc("woman_5", 9, 4, "S")
    for x, n in ((7, "little_boy"), (8, "little_girl"), (9, "school_kid_m"), (10, "twin")):
        r.npc(n, x, 7, "N")
    r.npc("expert_m", 3, 11, "N").npc("man_5", 14, 14, "N").npc("old_man_1", 1, 17, "E")
    r.npc("gentleman", 14, 10, "N")
    r.npc("hex_maniac", 12, 14, "N").npc("woman_3", 16, 17, "N")
    r.npc("old_man_1", 22, 8, "E").npc("gentleman", 24, 6, "N")
    r.npc("woman_3", 21, 15, "S")
    r.npc("player", 13, 17, "N")
    return r


def main():
    v2 = room()
    prim = tset(I.SCH)
    b = set_budget([v2], I.SCH, (6, 7), prim, fit=False)
    tail = ("gTileset_BuraLibrary with V2: %d tiles of 512 (round 2 as built: 206), %d palettes of 7, clashes %d." % (
        b["tiles"], b["palettes"], b["clashes"]))
    compose([("", people(room()).render())], "G4  The library inside, V2: the perspective pass (3x)", [
        "Every piece seen from above and in front, lit from the top left, its shadow on the floor to the right and below "
        "inside its own cells. Same plan, cells, collision and people as the room that's built.", tail,
    ], os.path.join(OUT, "08_inside_depth.png"))
    v1 = I.room(2)
    crops = [("the stacks", (0, 9, 6, 14)), ("the Unown case and rope", (11, 5, 17, 10)),
             ("reading desks", (11, 11, 18, 17)), ("the newspaper corner", (19, 3, 28, 10)),
             ("the counter and trolley", (19, 13, 27, 18))]
    panels = []
    for name, (x0, y0, x1, y1) in crops:
        for v, rr in ((1, v1), (2, v2)):
            panels.append(("%s, V%d" % (name, v), up(rr.im.crop((x0 * 16, y0 * 16, x1 * 16, y1 * 16)), 4)))
    compose(panels, "G4  The library's pieces, V1 (built) against V2 (perspective pass), in place (4x)", [
        "Stacks: the top seen from above with a lip, three shelves set back (dark under the plank, books standing on a "
        "shelf you can see the top of, its lit edge), the plinth darkest at the floor. Desks: the top and its leather "
        "seen from above, the lamp at the back with its shadow, the apron and legs, the chair pushed in with its back to "
        "you. Case: the book lies open under the glass top, its cushion seen through the front, brass corners, a "
        "reflection, a plinth with a sunk panel and a plaque in the invented script. Rope: turned posts on oval feet.",
        "Counter: one wooden U, every top seen from above, the back bar's front facing the librarian's gap, the arms' "
        "ends facing you, panelled. Armchairs: Emerald's own, as V1, now with a shadow on the rug. Rack: round "
        "uprights, papers folded over the rails. Every solid shades the floor (or rug) right and below.",
        tail,
    ], os.path.join(OUT, "09_inside_depth_v1_v2.png"), cols=2)
    print(tail)


if __name__ == "__main__":
    main()
