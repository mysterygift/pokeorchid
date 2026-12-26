"""G4: Bura City's library inside. Writes mockups/02_inside.png and 03_new_pieces_v1_v2.png.

One room, 18 x 13, on a new secondary gTileset_BuraLibrary (on gTileset_Building), from vanilla pieces still in
the project:
  * gTileset_PokemonSchool (no map uses it): walls with windows, the clock, the blackboard, the floor, desks;
  * gTileset_Lab: the bookshelves;
  * gTileset_LilycoveMuseum: a glass case (2F), for the rare books and the Unown book;
  * gTileset_OceanicMuseum: the U-shaped counter (the librarian's desk);
  * gTileset_TVStudio: armchairs;
and two new pieces (art_library.py), each V1 then V2: the front-page stand and the Unown book.

    python3 dev_scripts/g4_bura_library/inside.py
"""
import os
import sys

HERE = os.path.dirname(__file__)
sys.path.insert(0, os.path.join(HERE, "..", "g3_city_hall"))
from common import *  # noqa
import art_library as al

OUT = os.path.join(HERE, "mockups")
SCH = "gTileset_PokemonSchool"
LAB = "gTileset_Lab"
LMS = "gTileset_LilycoveMuseum"
OCE = "gTileset_OceanicMuseum"
TV = "gTileset_TVStudio"

SEG = [[0x208, 0x209, 0x209], [0x210, 0x211, 0x212], [0x218, 0x219, 0x21A], [0x220, 0x221, 0x221]]
CLOCK = [[0x208], [0x20B], [0x218], [0x221]]
BOARD = [[0x209] * 4, [0x228, 0x229, 0x22A, 0x22B], [0x230, 0x231, 0x232, 0x233], [0x238, 0x21C, 0x21D, 0x239]]
PILLAR = [[0x208], [0x210], [0x218], [0x221]]
FLOOR = 0x201
SHELF = [[0x22C, 0x22D], [0x234, 0x235]]
CASE = [[0x286, 0x26E, 0x26E, 0x26F], [0x28E, 0x258, 0x259, 0x277], [0x27C, 0x27D, 0x27E, 0x27F]]
CASE_KEY = [[0x268 if (x + y) % 2 == 1 else 0x269 for x in range(1, 5)] for y in range(5, 8)]
U = [[0x222, 0x223, 0x223, 0x224], [0x255, 0x248, 0x249, 0x256], [0x23E, 0x244, 0x203, 0x23E], [0x260, 0x243, 0x201, 0x260]]
V = 2


def wall(r):
    x = 0
    for blk in (SEG, CLOCK, BOARD, SEG, SEG, SEG, PILLAR):
        r.block(SCH, blk, x, 0)
        x += len(blk[0])
    return x


def room(version=V):
    W, H = 18, 13
    r = Room(W, H)
    r.home = SCH
    r.floor(SCH, FLOOR, (0, 4, W, H))
    wall(r)
    # the stacks: two rows of shelves in the west
    for y in (6, 9):
        for x in (0, 2, 4):
            r.block(LAB, SHELF, x, y, key=0x202)
    # story hour at the blackboard
    # the glass case with the rare books, and the Unown book open under the glass
    r.block(LMS, CASE, 8, 6, key=CASE_KEY)
    case_top = r.im.crop((10 * 16, 6 * 16, 11 * 16, 7 * 16))
    r.art(al.unown_book(version, case_top), 10, 6, under=case_top)
    # reading desks
    for x in (8, 10):
        r.put(SCH, 0x20D if x == 8 else 0x20C, x, 10).put(SCH, 0x214, x, 11)
    # the newspaper corner: today's front page on its stand, armchairs, a desk with the paper
    fl = r.im.crop((13 * 16, 4 * 16, 15 * 16, 6 * 16))
    r.art(al.front_page(version, fl), 13, 4, under=fl)
    for (x, y) in ((12, 6), (12, 7), (16, 6), (16, 7)):
        r.put(TV, 0x21A, x, y, key=0x214)
    r.put(SCH, 0x20D, 14, 7).put(SCH, 0x214, 14, 8)
    # the librarian's desk by the door
    for j, row in enumerate(U):
        for i, m in enumerate(row):
            r.put(OCE, m, 13 + i, 9 + j, key=[0x201, 0x203], by_colour=True)
    r.put(SCH, 0x006, 8, 12).put(SCH, 0x007, 9, 12)
    # people
    r.npc("woman_5", 5, 4, "S")
    for x, n in ((4, "little_boy"), (5, "little_girl"), (6, "school_kid_f"), (7, "twin")):
        r.npc(n, x, 5, "N")
    r.npc("expert_m", 3, 8, "N").npc("man_5", 1, 11, "N")
    r.npc("old_man_1", 13, 7, "E").npc("gentleman", 15, 6, "W")
    r.npc("woman_3", 14, 10, "S")
    r.npc("hex_maniac", 10, 11, "N")
    r.npc("player", 9, 9, "N")
    r.label("story hour", 4, 3.2).label("the stacks", 0.1, 8.2).label("rare books + Unown book", 7.6, 9.1)
    r.label("today's paper", 12.6, 3.3).label("librarian", 13.4, 12.3).label("trade", 10.6, 12.3)
    return r


def main():
    r = room()
    prim = tset(SCH)
    b = set_budget([r], SCH, (6, 7), prim, fit=False)
    tail = ("gTileset_BuraLibrary (new secondary on gTileset_Building): %d tiles of 512 (%d vanilla cells' own, %d for "
            "borrowed and new pieces in the top layer), %d palettes of 7 (the school's two kept as they are, the rest "
            "the pieces' own vanilla colours), clashes %d, %d tiles left." % (b["tiles"], b["vanilla"], b["pieces"],
                                                                            b["palettes"], b["clashes"],
                                                                            512 - b["tiles"]))
    compose([("", r.render())], "G4  Bura City's library, inside (18 x 13, 3x)", [
        "Story hour at the Pokémon School's blackboard (children choose how the tale ends). The stacks in the west: "
        "a line from each shelf. The museum's glass case holds the rare books, with the Unown book open under the "
        "glass: nobody can read it yet. Reading desks in the middle; one reader offers a trade.",
        "The newspaper corner in the east: today's front page on a stand (new); its picture and headline change after "
        "each big event, and the old pages are on the desk. The librarian sits in the Oceanic Museum's counter by the "
        "door.",
        "Choice: one room as drawn, or the newspaper corner as a room of its own through a door in the east wall "
        "(one more map, no more tiles).",
        tail,
    ], os.path.join(OUT, "02_inside.png"))
    # new pieces sheet
    rv = [room(1), room(2)]
    crops = []
    for rr in rv:
        crops.append(up(rr.im.crop((8 * 16, 6 * 16, 13 * 16, 9 * 16)), 5))
        crops.append(up(rr.im.crop((12 * 16, 4 * 16, 16 * 16, 6 * 16)), 5))
    compose([("Unown book in the case, V1", crops[0]), ("V2", crops[2]),
             ("Front-page stand, V1", crops[1]), ("V2", crops[3])],
            "G4  New pieces, V1 then V2, in place on the vanilla case and floor (5x)", [
                "V1: flat. V2: the book lies open, its pages curving down to a grey spine, the cover's edge below; the "
                "stand leans back on two legs (lit top rail, dark foot rail, page darker at its foot) with short floor "
                "shadows along the foot and right side.",
                "The masthead is the invented alphabet (sign_font.txt); the Unown book's marks are Unown shapes. Colours: "
                "the school's palette 7 (stand) and the museum's palette 8 (book) only.",
            ], os.path.join(OUT, "03_new_pieces_v1_v2.png"), cols=2)
    print(tail)


if __name__ == "__main__":
    main()
