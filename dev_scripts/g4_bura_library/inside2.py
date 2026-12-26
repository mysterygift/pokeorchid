"""G4 round 2: Bura City's library inside, much bigger, with a detail pass. Writes mockups/06_inside_big.png and
07_inside_pieces_v1_v2.png.

The owner, on round 1's 18 x 13 room: "much bigger, with a detail pass done of the internals but general layout looks
good". So the same plan, 28 x 19 (2.3 times the floor): story hour at the blackboard in the north-west, the stacks in
the west (now three long rows of bookcases), the Unown case in the middle behind a rope, the reading desks south of it
with lamps, the newspaper corner in the east, the librarian's counter by the door with the returns trolley.

The new secondary gTileset_BuraLibrary (on gTileset_Building) keeps the Pokémon School's walls, windows, clock,
blackboard, floor and desks; the Lilycove Museum's glass case, the Oceanic Museum's counter and the TV studio's
armchairs come in as they are. The Lab's metal shelves of round 1 are gone: the bookcases are new (art_library2.py).

    python3 dev_scripts/g4_bura_library/inside2.py
"""
import os
import sys

HERE = os.path.dirname(__file__)
sys.path.insert(0, os.path.join(HERE, "..", "g3_city_hall"))
from common import *  # noqa
import art_library as al
import art_library2 as a2

OUT = os.path.join(HERE, "mockups")
SCH = "gTileset_PokemonSchool"
LMS = "gTileset_LilycoveMuseum"
OCE = "gTileset_OceanicMuseum"
TV = "gTileset_TVStudio"

SEG = [[0x208, 0x209, 0x209], [0x210, 0x211, 0x212], [0x218, 0x219, 0x21A], [0x220, 0x221, 0x221]]
CLOCK = [[0x208], [0x20B], [0x218], [0x221]]
BOARD = [[0x209] * 4, [0x228, 0x229, 0x22A, 0x22B], [0x230, 0x231, 0x232, 0x233], [0x238, 0x21C, 0x21D, 0x239]]
PILLAR = [[0x208], [0x210], [0x218], [0x221]]
FLOOR = 0x201
CASE = [[0x286, 0x26E, 0x26E, 0x26F], [0x28E, 0x258, 0x259, 0x277], [0x27C, 0x27D, 0x27E, 0x27F]]
CASE_KEY = [[0x268 if (x + y) % 2 == 1 else 0x269 for x in range(1, 5)] for y in range(5, 8)]
U = [[0x222, 0x223, 0x223, 0x224], [0x255, 0x248, 0x249, 0x256], [0x23E, 0x244, 0x203, 0x23E], [0x260, 0x243, 0x201, 0x260]]
W, H = 28, 19


def wall(r):
    x = 0
    for blk in (PILLAR, SEG, SEG, BOARD, SEG, CLOCK, SEG, SEG, SEG, PILLAR, SEG):
        r.block(SCH, blk, x, 0)
        x += len(blk[0])
    assert x == W


def on_floor(r, im, x, y):
    """new art standing on the floor (or laid on a piece already there): the pixels it shares are left out"""
    X, Y = int(x * 16), int(y * 16)
    under = r.im.crop((X, Y, X + im.width, Y + im.height))
    top = under.copy()
    top.alpha_composite(im)
    r.art(top, x, y, under=under)


def room(v=2, case=None):
    """case: a function drawing the Unown case and its rope instead of this round's (inside3.room_mix uses V2's)."""
    r = Room(W, H)
    r.home = SCH
    r.floor(SCH, FLOOR, (0, 4, W, H))
    wall(r)
    # story hour: a rug in front of the blackboard
    on_floor(r, a2.rug(v, 6, 3), 6, 5)
    # the stacks: three long rows of bookcases in the west
    for j, y in enumerate((9, 12, 15)):
        for i, x in enumerate((0, 2, 4, 6, 8)):
            on_floor(r, a2.bookcase(v, (i + j) % 2), x, y)
    # the Unown case behind its rope
    if case:
        case(r)
    else:
        r.block(LMS, CASE, 12, 6, key=CASE_KEY)
        case_top = r.im.crop((14 * 16, 6 * 16, 15 * 16, 7 * 16))
        r.art(al.unown_book(v, case_top), 14, 6, under=case_top)
        on_floor(r, a2.rope(v, 6), 11, 9)
    # the reading desks, two rows of three, each with its lamp
    for y in (12, 15):
        for x in (12, 14, 16):
            r.put(SCH, 0x20C, x, y).put(SCH, 0x214, x, y + 1)
            on_floor(r, a2.lamp(v), x, y)
    # the newspaper corner
    on_floor(r, a2.rug(v, 5, 4), 21, 6)
    fl = r.im.crop((22 * 16, 4 * 16, 24 * 16, 6 * 16))
    r.art(a2.front_page2(v, fl), 22, 4, under=fl)
    on_floor(r, a2.rack(v), 25, 4)
    l7 = list(a2.L7.values())
    for (x, y) in ((21, 7), (21, 8), (25, 7), (25, 8)):
        r.put(TV, 0x21A, x, y, key=0x214)
        box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
        r.layer.paste(snap(r.layer.crop(box), l7), box[:2])   # the armchairs onto the Lab's palette 7: one palette less
    r.put(SCH, 0x20D, 20, 4).put(SCH, 0x214, 20, 5)   # the back issues, on a desk beside the stand
    # the librarian's counter by the door, the returns trolley
    for j, row in enumerate(U):
        for i, m in enumerate(row):
            r.put(OCE, m, 20 + i, 14 + j, key=[0x201, 0x203], by_colour=True)
    on_floor(r, a2.counter_top(v), 22, 14.4)
    on_floor(r, a2.trolley(v), 25, 15)
    r.put(SCH, 0x006, 13, 18).put(SCH, 0x007, 14, 18)
    # people
    r.npc("woman_5", 9, 4, "S")
    for x, n in ((7, "little_boy"), (8, "little_girl"), (9, "school_kid_f"), (10, "twin")):
        r.npc(n, x, 7, "N")
    r.npc("expert_m", 3, 11, "N").npc("man_5", 7, 14, "N").npc("old_man_1", 1, 17, "E")
    r.npc("gentleman", 14, 10, "N")
    r.npc("hex_maniac", 12, 14, "N").npc("woman_3", 16, 17, "N")
    r.npc("old_man_1", 22, 8, "E").npc("gentleman", 24, 6, "N")
    r.npc("woman_3", 21, 15, "S")
    r.npc("player", 13, 17, "N")
    r.label("story hour", 6.2, 4.3).label("the stacks", 0.2, 8.2).label("the Unown case", 11.2, 5.2)
    r.label("reading desks", 12.2, 11.2).label("today's paper", 21.6, 3.3).label("newspaper corner", 21, 10.2)
    r.label("librarian", 20.2, 18.2).label("returns", 25, 17.2).label("trade", 15.4, 18.2)
    return r


def main():
    r = room()
    prim = tset(SCH)
    b = set_budget([r], SCH, (6, 7), prim, fit=False)
    tail = ("gTileset_BuraLibrary (new secondary on gTileset_Building): %d tiles of 512 (%d vanilla cells' own, %d for "
            "the borrowed and new pieces in the top layer), %d palettes of 7, clashes %d, %d tiles left." % (
                b["tiles"], b["vanilla"], b["pieces"], b["palettes"], b["clashes"], 512 - b["tiles"]))
    compose([("", r.render())], "G4  Bura City's library inside, round 2: 28 x 19 (3x), detail pass", [
        "The same plan as round 1, at 2.3 times the floor. Story hour on a rug at the blackboard; the stacks are three "
        "rows of five bookcases with aisles between; the Unown book open in the museum's case behind a rope; two rows of "
        "reading desks, each with a green lamp; the newspaper corner on its own rug, with today's front page, the rack of "
        "back issues and four armchairs; the librarian behind the counter (books, the bell, the date stamp) and the "
        "returns trolley, by the door. One reader in the desks offers a trade.",
        "Choice: one big room as drawn, or a gallery: stairs by the stacks up to a second floor of bookcases round the "
        "walls (one more map, no more tiles for the shelves, the stairs and rail from the Lilycove Museum).",
        tail,
    ], os.path.join(OUT, "06_inside_big.png"))
    # the pieces, V1 against V2, in place
    rv = {v: room(v) for v in (1, 2)}
    crops = [("bookcases", (0, 9, 4, 11)), ("rug (story hour)", (5, 4, 12, 8)), ("the Unown case and rope", (11, 5, 17, 10)),
             ("desks and lamps", (11, 11, 18, 14)), ("front page and rack", (21, 3, 28, 6)), ("the counter and trolley", (19, 13, 27, 18))]
    panels = []
    for name, (x0, y0, x1, y1) in crops:
        for v in (1, 2):
            rr = rv[v]
            panels.append(("%s, V%d" % (name, v), up(rr.im.crop((x0 * 16, y0 * 16, x1 * 16, y1 * 16)), 4)))
    compose(panels, "G4  The library's new pieces, V1 then V2, in place (4x, no people)", [
        "Bookcases (two mixes of books): V1 a wooden front with three shelves. V2 the top seen from above with its lip, the "
        "sides lit left and dark right, each shelf set back with a shadow under the plank, books of different heights and "
        "widths with lit and dark edges and a gilt band, one leaning into a gap, the plinth dark at the floor.",
        "Rugs: V2 adds a fringe at both ends, a border lit at the far edge, and a diamond in each cell lit on its upper "
        "left (one middle cell repeats). Lamps: a brass foot and stem lit on the left, the green shade's top seen from "
        "above, its rim, the light under it, a glint, a shadow on the desk. Rope: brass posts with balls and feet, the "
        "rope in two tones, shadows. Rack: uprights lit and dark, papers folded over the poles with the fold in shadow. "
        "The front page: a taller board on splayed legs, a date strip, a photograph of a Pokémon on the beach, two "
        "columns, pins. Counter: a pile of books as slabs with their page edges, the bell, the stamp and pad; the "
        "trolley with two shelves and wheels.",
        "Colours, all vanilla: the Lab's palette 7 for the bookcases, rugs, rope, rack, trolley and counter things; the "
        "school's palette 7 for the lamps and the stand; the TV studio's armchairs moved onto the Lab's palette 7 (the "
        "same orange), which saves a palette. Lettering only in the invented alphabet.",
    ], os.path.join(OUT, "07_inside_pieces_v1_v2.png"), cols=4)
    print(tail)


if __name__ == "__main__":
    main()
