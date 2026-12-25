"""G4 round 3, the library inside: the perspective pass the owner asked for (25 Dec 2026), on every piece of the room.
V1 is what was approved (inside2.room(2), art_library2's V2 and the vanilla desks, case, counter and armchairs); this is V2.

The depth-pass rules (gen3-building-tiles skill): the whole top face seen from above, sides lit left and dark right,
openings set back (a dark strip under the plank above, the books, 2 px of shelf, its lit edge), coloured outlines with
the darkest tone only at the floor, and every solid shading the floor right and down by 2-3 px, inside its own cells.
Colours are the room's own: the Lab's palette 7 (L7, as round 2), the lamp's greens from the school's palette 7, and the
floor's shades from the school's palette 6. Things that people stand in front of stay in their own cells.

Each piece takes the floor under it (an RGBA crop) and returns that crop with the piece and its shadows drawn on.
    bookcases(under, n, seed)  n bookcases side by side, 32 x 32 each; under is (n*32 + 3) x 35 for the shadow
    desk(under, item)          1 x 2 cells: a reading desk (green leather top, lamp or papers) and its chair
    case(under)                4 x 3 cells: the Unown book open in a glass case on a wooden plinth with a plaque
    rope(under)                6 x 1 cells: turned brass posts, the rope sagging, its shadow on the floor
    counter(under)             4 x 4 cells: the librarian's U-shaped wooden counter, books, bell and stamp on it
    trolley(under)             1 x 2 cells
    cast_shadow(under, drawn)  a vanilla piece kept as it is (the armchairs), with its shadow added
    rack(under)                2 x 2 cells: the newspaper rack on round uprights
    stand(under)               2 x 2 cells: today's front page, the board given its thickness
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "tile_depth"))
import depth  # noqa: E402
import art_library2 as a2  # noqa: E402

L7 = a2.L7
INK, GREY, STONE, WHITE = L7["ink"], L7["grey"], L7["stone"], L7["white"]
BROWN, TAN, YELLOW, GOLD, ORANGE = L7["brown"], L7["tan"], L7["yellow"], L7["gold"], L7["orange"]
RED, PINK, LILAC, SKY, SKY2, BLUE = L7["red"], L7["pink"], L7["lilac"], L7["sky"], L7["sky2"], L7["blue"]
GREEN, GREEN2 = (115, 164, 98), (139, 189, 115)            # the school's palette 7 (the lamps and the desk leather)

# one step into shadow, for whatever the floor is: the school's floor, its orange skirting, the rugs
SHADE = {(222, 222, 222): (197, 197, 189), (197, 197, 189): (164, 164, 148), (238, 164, 106): (205, 139, 98),
         RED: BROWN, PINK: RED, GOLD: ORANGE, ORANGE: RED, YELLOW: GOLD, TAN: BROWN}


class Art:
    """the floor crop as rows of colours, drawn on with put(); .im gives it back as RGBA"""

    def __init__(self, under):
        self.w, self.h = under.size
        d = list(under.convert("RGBA").getdata())
        self.px = [[d[y * self.w + x][:3] if d[y * self.w + x][3] else None for x in range(self.w)] for y in range(self.h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h and c is not None:
            self.px[y][x] = c

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)

    def shade(self, cells):
        depth.darken(self, 0, 0, set(cells), SHADE)

    @property
    def im(self):
        out = Image.new("RGBA", (self.w, self.h), (0, 0, 0, 0))
        out.putdata([(c + (255,)) if c else (0, 0, 0, 0) for row in self.px for c in row])
        return out


def box(x0, y0, x1, y1):
    return [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]


# ---------------------------------------------------------------------------------------------------- the stacks
def bookcases(under, n, seed=0):
    """n bookcases in a run, n*32 x 32, everything inside those cells: 5 px of top seen from above (its far edge, lit
    along the back, a lip where it turns over), a frame lit left and dark right, three shelves set back with books
    standing on them, the plinth darkest at the floor; the floor shaded 2 px below and 2 px right."""
    a = Art(under)
    W = n * 32
    a.shade(box(2, 30, W - 1, 31) + box(W - 2, 3, W - 1, 29))
    for i in range(n):
        x0, x1 = i * 32, i * 32 + (31 if i < n - 1 else 29)
        a.rect(x0, 0, x1, 0, BROWN)                         # the far edge of the top
        a.rect(x0, 1, x1, 3, TAN)                           # the top, seen from above
        a.rect(x0 + 1, 1, x1 - 1, 1, YELLOW)                # lit along the back
        a.rect(x0, 1, x0, 3, YELLOW)
        a.rect(x1, 1, x1, 3, BROWN)
        a.rect(x0, 4, x1, 4, YELLOW)                        # the lip where it turns over
        a.rect(x0, 5, x1, 29, BROWN)                        # the frame
        a.rect(x0, 5, x0, 28, TAN)                          # lit left side
        a.rect(x0 + 1, 5, x1 - 1, 5, BROWN)
        a.rect(x1, 5, x1, 28, INK)                          # dark right side
        for k, y in enumerate((5, 13, 21)):
            a.rect(x0 + 2, y, x1 - 2, y + 5, INK)           # the back of the opening, in shadow
            a2._books(a, x0 + 2, x1 - 2, y + 1, y + 5, 2, seed + i * 7 + k * 3)
            a.rect(x0 + 2, y, x1 - 2, y, INK)               # the shadow under the plank above, over the tallest books
            a.rect(x0 + 2, y + 6, x1 - 2, y + 6, TAN)       # the shelf, seen from above
            a.rect(x0 + 1, y + 7, x1 - 1, y + 7, BROWN)     # its front edge, part of the frame
        a.rect(x0, 29, x1, 29, INK)                         # the plinth, darkest at the floor
    return a.im


# ---------------------------------------------------------------------------------------------------- reading desks
def desk(under, item="lamp"):
    """16 x 32: the desk's top (9 px, green leather inset, the lamp or a pile of papers), its apron and legs, and the
    chair pushed in under it, its back towards you. Shadows right and down, inside the two cells."""
    a = Art(under)
    a.shade(box(14, 3, 15, 15) + box(3, 30, 15, 31) + box(14, 16, 15, 31))
    a.rect(1, 1, 13, 8, TAN)                                # the top
    a.rect(1, 0, 13, 0, BROWN)                              # its far edge
    a.rect(1, 1, 1, 8, YELLOW)                              # lit left
    a.rect(13, 1, 13, 8, BROWN)
    a.rect(7, 3, 12, 7, GREEN)                              # the leather pad, an open book on it
    a.rect(7, 3, 12, 3, GREEN2)
    a.rect(8, 4, 9, 6, WHITE), a.rect(10, 4, 11, 6, LILAC), a.rect(8, 7, 11, 7, BROWN)
    a.rect(1, 9, 13, 9, YELLOW)                             # the lip
    a.rect(1, 10, 13, 13, BROWN)                            # the apron
    a.rect(1, 10, 1, 13, TAN), a.rect(13, 10, 13, 13, INK)
    a.rect(2, 13, 12, 13, INK)
    for lx in (1, 12):                                      # the legs
        a.rect(lx, 14, lx, 21, BROWN), a.rect(lx + 1, 14, lx + 1, 21, INK)
    # the chair, pushed in: its back's top rail seen from above, the back, its legs on the floor
    a.rect(3, 17, 11, 18, TAN), a.rect(3, 17, 11, 17, YELLOW)
    a.rect(3, 19, 11, 24, BROWN)
    a.rect(3, 19, 3, 24, TAN), a.rect(11, 19, 11, 24, INK)
    a.rect(5, 20, 9, 23, ORANGE), a.rect(5, 20, 9, 20, GOLD)       # the cushioned back
    a.rect(4, 25, 10, 25, INK)
    for lx in (3, 10):
        a.rect(lx, 26, lx, 29, BROWN), a.rect(lx + 1, 26, lx + 1, 29, INK)
    if item == "lamp":                                      # the lamp at the back left: a shade, stem, foot, shadow
        a.rect(2, 1, 6, 1, GREEN2), a.rect(2, 2, 6, 3, GREEN), a.rect(6, 2, 6, 3, BROWN)
        a.rect(2, 4, 6, 4, GOLD)                                    # its rim, lit underneath
        a.put(3, 1, WHITE)
        a.rect(4, 5, 4, 6, GOLD), a.put(5, 5, BROWN)
        a.rect(3, 7, 5, 7, ORANGE), a.put(6, 7, BROWN)
        a.rect(6, 5, 6, 6, BROWN)                                   # its shadow on the top
    else:                                                   # back issues: papers, folded, in a pile
        for i, y in enumerate((5, 3, 1)):
            x0 = 3 + i % 2
            a.rect(x0, y, x0 + 7, y + 1, WHITE)
            a.rect(x0, y + 2, x0 + 7, y + 2, STONE)
            a.rect(x0 + 7, y, x0 + 7, y + 2, STONE)
            a.rect(x0 + 1, y, x0 + 4, y, INK if i == 2 else SKY2)
        a.rect(4, 8, 12, 8, BROWN)
    return a.im


# ---------------------------------------------------------------------------------------------------- the Unown case
GLYPHS = [".#.##.#.", "#.#..#.#", ".#.##..#", "##.#.##.", "#..#.#.#"]


def case(under):
    """64 x 48: a glass case on a wooden plinth. The glass top shows the Unown book lying open inside (white pages,
    the gutter, rows of little shapes); the glass front shows its red cushion and a reflection; brass at the corners.
    The plinth has a lit lip, a sunk panel and a brass plaque in the invented script."""
    a = Art(under)
    a.shade(box(60, 4, 62, 46) + box(4, 46, 62, 47))
    # the plinth, seen from above round the glass, then its front
    a.rect(1, 9, 59, 21, TAN)
    a.rect(1, 9, 59, 9, BROWN)
    a.rect(1, 22, 59, 22, YELLOW)                                   # its lip
    a.rect(1, 23, 59, 44, BROWN)
    a.rect(1, 9, 1, 44, YELLOW), a.rect(59, 9, 59, 44, INK)
    a.rect(1, 45, 59, 45, INK)
    a.rect(7, 27, 53, 41, BROWN)                                    # the sunk panel: shadow on its top and left
    a.rect(7, 27, 53, 27, INK), a.rect(7, 27, 7, 41, INK)
    a.rect(8, 41, 53, 41, TAN), a.rect(53, 28, 53, 41, TAN)
    a.rect(23, 31, 37, 36, GOLD)                                    # the plaque
    a.rect(23, 31, 37, 31, YELLOW), a.rect(37, 31, 37, 36, ORANGE), a.rect(23, 36, 37, 36, ORANGE)
    for j, row in enumerate(GLYPHS[:2]):
        for i, c in enumerate(row * 2):
            if c == "#" and 25 + i < 36:
                a.put(25 + i, 33 + j, BROWN)
    # the glass box standing on the plinth: its top (seen from above) and its front
    a.rect(4, 1, 56, 12, LILAC)                                     # the glass top
    a.rect(4, 13, 56, 20, SKY2)                                     # the glass front
    a.rect(6, 17, 54, 20, RED), a.rect(6, 17, 54, 17, PINK)         # the cushion, seen through the front
    # the book, open on the cushion, seen through the top
    a.rect(14, 3, 29, 11, WHITE), a.rect(31, 3, 46, 11, WHITE)
    a.rect(30, 2, 30, 12, STONE)                                    # the gutter
    a.rect(14, 12, 46, 12, STONE), a.rect(14, 13, 46, 13, BROWN)    # the pages' edge, the cover
    a.rect(13, 3, 13, 13, BROWN), a.rect(47, 3, 47, 13, BROWN)
    for j, row in enumerate(GLYPHS):
        for i, c in enumerate(row):
            if c == "#":
                a.put(16 + i * 2 - (j % 2), 4 + j * 2 - 1 + 1, INK)
                a.put(33 + i * 2 - (j % 2), 4 + j * 2, INK)
    # brass frame: the top's edges, the front's corner posts (lit left, dark right)
    a.rect(4, 1, 56, 1, YELLOW), a.rect(4, 12, 56, 12, GOLD)
    a.rect(4, 1, 4, 20, GOLD), a.rect(56, 1, 56, 20, ORANGE)
    a.rect(5, 13, 5, 20, YELLOW), a.rect(55, 13, 55, 20, BROWN)
    a.rect(4, 21, 56, 21, ORANGE)
    # reflections: a long streak across the top, two on the front
    for k in range(7):
        a.put(7 + k, 9 - k, WHITE)
    a.rect(9, 14, 9, 19, WHITE), a.rect(11, 14, 11, 16, WHITE)
    return a.im


def rope(under):
    """96 x 16: a turned brass post at each end (oval foot, stem lit left, a ball on top with a glint) and the rope
    sagging between them in two tones; the rope's and the posts' shadows on the floor"""
    a = Art(under)
    W = a.w
    a_, b_ = 4, W - 5
    for x in range(a_, b_ + 1):
        t = (x - a_) / (b_ - a_)
        y = int(round(4 + 5 * 4 * t * (1 - t)))
        a.shade([(x + 2, min(15, y + 6))])
    for px in (3, W - 5):
        a.shade(box(px + 2, 14, px + 5, 15))
        a.rect(px - 2, 12, px + 3, 14, ORANGE)                       # the foot, an oval seen from above
        a.rect(px - 1, 12, px + 2, 12, GOLD)
        a.put(px - 2, 12, None if False else ORANGE)
        a.rect(px - 2, 14, px + 3, 14, BROWN)
        a.rect(px, 4, px, 11, YELLOW), a.rect(px + 1, 4, px + 1, 11, BROWN)   # the stem
        a.rect(px - 1, 0, px + 2, 3, GOLD)                           # the ball
        a.put(px - 1, 0, YELLOW), a.put(px, 0, WHITE), a.put(px + 2, 3, ORANGE), a.put(px + 2, 0, ORANGE)
    for x in range(a_, b_ + 1):
        t = (x - a_) / (b_ - a_)
        y = int(round(4 + 5 * 4 * t * (1 - t)))
        a.put(x, y, PINK), a.put(x, y + 1, RED)
        a.put(x, y + 2, BROWN if 0.15 < t < 0.85 else None)
    return a.im


# ---------------------------------------------------------------------------------------------------- the counter
def counter(under):
    """64 x 64, the librarian's counter: a back bar along the top and an arm down each side, all wood. Every top is
    seen from above with its lit far edge and a lip; the back bar's front faces the opening, the arms' ends face you;
    panelled fronts; the books, the bell and the date stamp on the back bar; shadows inside the U and outside it."""
    a = Art(under)
    a.shade(box(17, 16, 47, 18) + box(62, 3, 63, 61) + box(3, 60, 15, 62) + box(50, 60, 63, 62))

    def top(x0, y0, x1, y1):
        a.rect(x0, y0, x1, y1, TAN)
        a.rect(x0, y0, x1, y0, YELLOW)

    def front(x0, y0, x1, y1):
        a.rect(x0, y0, x1, y1, BROWN)
        for x in range(x0 + 6, x1 - 2, 8):                          # panels: a dark seam, lit on its right
            a.rect(x, y0 + 1, x, y1 - 1, INK), a.rect(x + 1, y0 + 1, x + 1, y1 - 1, TAN)
        a.rect(x0, y1, x1, y1, INK)

    top(1, 0, 62, 8)                                                # the back bar's top
    top(1, 0, 15, 51), top(48, 0, 62, 51)                           # the arms' tops
    a.rect(16, 9, 47, 9, YELLOW)                                    # the back bar's lip
    front(16, 10, 47, 15)                                           # its front, facing the opening
    a.rect(1, 52, 15, 52, YELLOW), a.rect(48, 52, 62, 52, YELLOW)   # the arms' lips
    front(1, 53, 15, 59), front(48, 53, 62, 59)                     # their ends, facing you
    a.rect(1, 0, 1, 52, YELLOW), a.rect(62, 0, 62, 59, INK)         # outer edges: lit left, dark right
    a.rect(15, 10, 15, 52, BROWN), a.rect(48, 10, 48, 52, YELLOW)   # inner edges of the arms
    a.rect(1, 53, 1, 59, TAN)
    a.rect(2, 3, 14, 3, BROWN), a.rect(49, 3, 61, 3, BROWN)         # a seam where the arms meet the bar
    items = Image.new("RGBA", (64, 16), (0, 0, 0, 0))
    items.alpha_composite(a2.counter_top(2), (30, 0))
    d = list(items.getdata())
    for y in range(16):
        for x in range(64):
            c = d[y * 64 + x]
            if c[3] and c[:3] != GREY:
                a.put(x, y - 4, c[:3])
            elif c[3]:
                a.put(x, y - 4, BROWN)                              # their shadows fall on the wood
    return a.im


def trolley(under):
    """16 x 32: the top tray seen from above with books standing in it, the frame lit left, the lower shelf set back,
    wheels seen from above, the shadow right and down"""
    a = Art(under)
    a.shade(box(15, 6, 15, 31) + box(3, 31, 15, 31))
    a.rect(0, 5, 14, 9, TAN), a.rect(0, 5, 14, 5, YELLOW)            # the tray, seen from above
    a2._books(a, 2, 12, 0, 7, 2, 4)
    a.rect(0, 10, 14, 10, YELLOW)                                    # its lip
    a.rect(0, 11, 14, 12, BROWN), a.rect(1, 12, 13, 12, INK)
    a.rect(0, 13, 0, 27, TAN), a.rect(14, 13, 14, 27, INK)           # the uprights
    a.rect(1, 13, 13, 21, GREY), a.rect(1, 13, 13, 13, INK)          # the lower shelf, set back
    a2._books(a, 2, 12, 15, 21, 2, 11)
    a.rect(1, 22, 13, 22, TAN), a.rect(0, 23, 14, 23, YELLOW)
    a.rect(0, 24, 14, 25, BROWN), a.rect(0, 25, 14, 25, INK)
    for wx in (1, 11):                                               # wheels: ovals with a hub
        a.rect(wx, 27, wx + 2, 29, INK), a.put(wx + 1, 27, GREY)
    return a.im


# ---------------------------------------------------------------------------------------------------- the newspaper corner
def cast_shadow(under, drawn, dx=2, dy=1):
    """a piece kept as it is (drawn on under) with its shadow added: under shaded where the piece's outline moved
    right and down lands, inside the cell"""
    a = Art(under)
    u, d = list(under.convert("RGBA").getdata()), list(drawn.convert("RGBA").getdata())
    w = under.width
    mask = {(i % w, i // w) for i in range(len(u)) if u[i] != d[i]}
    a.shade({(x + dx, y + dy) for x, y in mask if x + dx < w and y + dy < under.height} - mask)
    for x, y in mask:
        a.put(x, y, d[y * w + x][:3])
    return a.im


def rack(under):
    """32 x 32: two round uprights (lit left, a ball on top, an oval foot), three rails, a paper folded over each
    (its top fold seen from above, the sheet shading to its right edge, its foot in shadow); shadows right and down"""
    a = Art(under)
    a.shade(box(5, 30, 31, 31) + box(31, 3, 31, 31))
    for ux in (1, 28):
        a.rect(ux, 3, ux, 28, YELLOW), a.rect(ux + 1, 3, ux + 1, 28, TAN), a.rect(ux + 2, 3, ux + 2, 28, BROWN)
        a.rect(ux, 0, ux + 2, 2, GOLD), a.put(ux, 0, WHITE), a.put(ux + 2, 2, ORANGE)
        a.rect(ux - 1, 28, ux + 3, 29, BROWN), a.rect(ux, 28, ux + 2, 28, TAN)
    for i, y in enumerate((4, 13, 22)):
        a.rect(3, y, 28, y, YELLOW), a.rect(3, y + 1, 28, y + 1, BROWN)     # the rail, round: lit top, dark under
        x0, x1 = 5 + i * 2, 26 - i
        a.rect(x0, y - 1, x1, y - 1, WHITE)                                  # the fold over the rail, seen from above
        a.rect(x0, y + 2, x1, y + 7, WHITE)                                  # the sheet hanging in front
        a.rect(x0, y + 2, x1, y + 2, STONE)                                  # in the rail's shadow
        a.rect(x1 - 1, y + 3, x1, y + 7, STONE)                              # turning away on the right
        a.rect(x0, y + 8, x1, y + 8, GREY)                                   # its foot
        for k in (4, 6):
            a.rect(x0 + 2, y + k, x1 - 4, y + k, SKY2 if (i + k) % 2 else STONE)
        a.rect(x0 + 2, y + 3, x0 + 7, y + 3, INK)                            # the headline
    return a.im


def stand(under):
    """32 x 32: today's front page (round 2's board) given its thickness: the board's top edge seen from above and its
    right side, the legs' feet, the shadow"""
    a = Art(under)
    a.shade(box(8, 30, 29, 31) + box(30, 3, 31, 29))
    board = a2.front_page2(2, under)
    d = list(board.convert("RGBA").getdata())
    under_d = list(under.convert("RGBA").getdata())
    for i, c in enumerate(d):
        if c[3] and c != under_d[i]:
            a.put(i % 32, i // 32, c[:3])
    a.rect(30, 1, 30, 24, BROWN), a.rect(31, 2, 31, 24, INK)             # the board's right side
    a.rect(3, 0, 29, 0, TAN)                                             # its top edge, seen from above
    return a.im
