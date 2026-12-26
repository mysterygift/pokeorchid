"""G4 round 2, the library inside: new pieces for the detail pass, each V1 (first pass) then V2 (perspective, shading,
colour). Colours are vanilla: the Lab's palette 7 (L7: woods, spines, rug, paper) and palette 7 only (L7), and the
lamp in the school's own palette 7 (S7), so the pieces need two palettes at most.

    bookcase(v, kind)   2 x 2 cells, standing on the floor: dark wood, three shelves of books (kind 0 or 1 vary them)
    lamp(v)             1 cell, on a reading desk: a green banker's lamp
    rug(v, w, h)        w x h cells: a red rug with a border (corners, edges and a repeating middle)
    rope(v, w)          w cells: brass posts and a sagging red rope in front of the Unown case
    rack(v)             2 x 2 cells: the newspaper rack, papers folded over its poles
    trolley(v)          1 x 2 cells: the returns trolley
    counter_top(v)      2 cells wide, laid on the counter: a pile of books, the bell, the date stamp
    front_page2(v, floor2x2)  the front-page stand again: V1 is round 1's V2, V2 the detail pass
"""
import os
import sys

from PIL import Image

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "g3_city_hall"))
from common import sign_letters  # noqa: E402

L7 = dict(ink=(65, 65, 82), grey=(106, 106, 115), stone=(189, 189, 164), white=(255, 255, 255), lilac=(230, 222, 246),
          sky=(98, 148, 197), sky2=(189, 189, 246), red=(197, 74, 65), orange=(230, 123, 65), gold=(255, 197, 74),
          blue=(98, 98, 197), pink=(255, 106, 98), brown=(148, 115, 90), tan=(213, 180, 106), yellow=(255, 246, 123))
# the lamp in the school's own palette 7, so it costs no palette; the rope's brass in the Lab's palette 7
S7 = dict(ink=(65, 74, 106), slate=(115, 115, 131), white=(246, 246, 230), green=(115, 164, 98), green2=(139, 189, 115),
          brass2=(230, 180, 41), brass=(197, 148, 8), brass4=(197, 148, 8), brass3=(180, 115, 32), cream=(238, 238, 180))
R7 = dict(brass2=(255, 246, 123), brass=(255, 197, 74), brass4=(230, 123, 65), brass3=(148, 115, 90),
          white=(255, 255, 255), slate=(106, 106, 115), red=(197, 74, 65), red2=(255, 106, 98))


class Px:
    def __init__(self, w, h):
        self.im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
        self.a = self.im.load()
        self.w, self.h = w, h

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h and c is not None:
            self.a[x, y] = c + (255,)

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)

    def get(self, x, y):
        p = self.a[x, y]
        return p[:3] if p[3] else None


SPINES = [L7["red"], L7["blue"], L7["tan"], L7["red"], L7["sky"], L7["blue"], L7["stone"]]
DARK = {L7["red"]: L7["brown"], L7["blue"]: L7["ink"], L7["gold"]: L7["orange"], L7["sky"]: L7["blue"],
        L7["orange"]: L7["red"], L7["pink"]: L7["red"], L7["lilac"]: L7["stone"], L7["tan"]: L7["brown"],
        L7["white"]: L7["stone"], L7["stone"]: L7["grey"], L7["yellow"]: L7["gold"]}
LIT = {L7["red"]: L7["pink"], L7["blue"]: L7["sky"], L7["gold"]: L7["yellow"], L7["sky"]: L7["sky2"],
       L7["orange"]: L7["gold"], L7["pink"]: L7["white"], L7["lilac"]: L7["white"], L7["tan"]: L7["yellow"], L7["stone"]: L7["white"]}


def _books(p, x0, x1, ytop, ybot, v, seed):
    """a shelf of books standing on ybot, between x0 and x1; V2: heights vary, each spine lit left, dark right, a band
    near its head, one book leaning, a gap"""
    x = x0
    i = seed
    while x <= x1:
        wdt = (3, 4, 3, 3, 4, 2, 3, 4)[i % 8] if v == 2 else 3
        col = SPINES[(i * 2 + seed) % len(SPINES)]
        hgt = (ybot - ytop + 1) - ((0, 1, 0, 2, 1, 0, 3, 1)[i % 8] if v == 2 else 0)
        if v == 2 and i % 11 == 7 and x + 3 <= x1:          # a gap, then a book leaning on its neighbour
            for k in range(hgt - 1):
                p.put(x + 1 + (k * 2) // hgt, ybot - k, col)
                p.put(x + 2 + (k * 2) // hgt, ybot - k, DARK[col])
            x += 4
            i += 1
            continue
        for dx in range(min(wdt, x1 - x + 1)):
            for k in range(hgt):
                c = col
                if v == 2:
                    if dx == 0 and wdt > 1:
                        c = LIT[col]
                    elif dx == wdt - 1:
                        c = DARK[col]
                    if k == hgt - 2 and wdt > 2 and i % 3 == 0:
                        c = L7["gold"] if col not in (L7["gold"], L7["yellow"]) else L7["brown"]
                p.put(x + dx, ybot - k, c)
        x += wdt
        i += 1


def bookcase(v, kind=0):
    """32 x 32, standing on the floor. V1: a wooden front and three shelves of books. V2: the top seen from above
    (lit, with a lip), the sides lit left and dark right, each shelf set back (shadow under the plank above), the
    books varied, the plinth dark at the floor."""
    p = Px(32, 32)
    W, B, T, K = L7["brown"], L7["tan"], L7["yellow"], L7["ink"]
    if v == 1:
        p.rect(0, 0, 31, 31, W)
        p.rect(0, 0, 31, 3, B)
        for y0 in (5, 14, 23):
            p.rect(2, y0, 29, y0 + 7, K)
            _books(p, 2, 29, y0 + 1, y0 + 7, 1, kind * 5)
        return p.im
    p.rect(0, 0, 31, 5, B)                              # the top, seen from above
    p.rect(1, 1, 30, 1, T)                              # its lit back edge
    p.rect(0, 5, 31, 5, W)                              # the lip where it turns over
    p.rect(0, 6, 31, 31, W)                             # the front frame
    p.rect(0, 6, 0, 31, B)                              # lit left side
    p.rect(31, 6, 31, 31, K)                            # dark right side
    for y0 in (7, 15, 23):
        p.rect(2, y0, 29, y0 + 6, K)                    # the back of the shelf, in shadow
        p.rect(2, y0, 29, y0, L7["grey"])               # the shadow under the plank above
        _books(p, 2, 29, y0 + 1, y0 + 6, 2, kind * 5 + y0)
        p.rect(1, y0 + 7, 30, y0 + 7, B)                # the shelf's front edge, lit
    p.rect(0, 31, 31, 31, K)                            # the plinth at the floor
    p.rect(1, 30, 30, 30, W)
    return p.im


def lamp(v):
    """16 x 16, laid on a desk top: a brass foot and stem, a green shade seen from above and in front"""
    p = Px(16, 16)
    if v == 1:
        p.rect(5, 11, 10, 12, S7["brass4"])
        p.rect(7, 6, 8, 10, S7["brass4"])
        p.rect(3, 3, 12, 6, S7["green"])
        return p.im
    p.rect(5, 12, 10, 13, S7["brass"])                  # the foot: an oval, lit on top
    p.rect(6, 12, 9, 12, S7["brass2"])
    p.rect(5, 13, 10, 13, S7["brass4"])
    p.rect(6, 14, 11, 14, S7["slate"])                  # its shadow on the desk
    p.rect(7, 7, 7, 11, S7["brass2"])                   # the stem, lit left
    p.rect(8, 7, 8, 11, S7["brass3"])
    p.rect(3, 3, 12, 4, S7["green2"])                   # the shade's top, seen from above
    p.rect(2, 5, 13, 7, S7["green"])                    # its front
    p.rect(13, 5, 13, 7, S7["brass3"])
    p.rect(2, 7, 13, 7, S7["brass4"])                   # the brass rim
    p.rect(4, 8, 11, 8, S7["brass2"])                   # the light under it
    p.put(4, 3, S7["white"])                            # a glint
    return p.im


def rug(v, w, h):
    """w x h cells, laid on the floor (it covers it). A red field, a gold border, a pattern in the middle that repeats
    every 16 px, so the rug costs its corners, edges and one middle cell. V2: a fringe at both ends, the border in two
    tones, the field lit at the far end"""
    p = Px(w * 16, h * 16)
    R, P_, G, O, K, Y = L7["red"], L7["pink"], L7["gold"], L7["orange"], L7["ink"], L7["yellow"]
    p.rect(0, 0, p.w - 1, p.h - 1, R)
    if v == 1:
        p.rect(0, 0, p.w - 1, 2, G), p.rect(0, p.h - 3, p.w - 1, p.h - 1, G)
        p.rect(0, 0, 2, p.h - 1, G), p.rect(p.w - 3, 0, p.w - 1, p.h - 1, G)
        for cy in range(8, p.h - 4, 16):
            for cx in range(8, p.w - 4, 16):
                for d in range(4):
                    p.put(cx - d, cy, O), p.put(cx + d, cy, O), p.put(cx, cy - d, O), p.put(cx, cy + d, O)
        return p.im
    fr = 2
    for x in range(p.w):                                # the fringe
        for y in (0, 1):
            p.put(x, y, L7["white"] if x % 2 == 0 else None)
            p.put(x, p.h - 1 - y, L7["stone"] if x % 2 == 0 else None)
    p.rect(0, fr, p.w - 1, fr, Y)                       # the border: lit at the far edge, darker near
    p.rect(0, fr + 1, p.w - 1, fr + 3, G)
    p.rect(0, p.h - fr - 4, p.w - 1, p.h - fr - 2, O)
    p.rect(0, p.h - fr - 1, p.w - 1, p.h - fr - 1, K)
    p.rect(0, fr, 2, p.h - fr - 1, G), p.rect(p.w - 3, fr, p.w - 1, p.h - fr - 1, O)
    p.rect(0, fr, 0, p.h - fr - 1, Y), p.rect(p.w - 1, fr, p.w - 1, p.h - fr - 1, K)
    for cy in range(8, p.h - 4, 16):                    # a diamond in each cell, lit on its upper left
        for cx in range(8, p.w - 4, 16):
            for d in range(5):
                for s in (-1, 1):
                    p.put(cx + s * (4 - d), cy - d, P_ if s < 0 else O)
                    p.put(cx + s * (4 - d), cy + d, O)
            p.put(cx, cy, G)
    return p.im


def rope(v, w):
    """w cells wide, 16 tall: a brass post at each end, a red rope sagging between them (front of the Unown case)"""
    p = Px(w * 16, 16)
    for px in (3, w * 16 - 5):
        if v == 1:
            p.rect(px, 4, px + 1, 14, R7["brass4"])
            p.rect(px - 1, 2, px + 2, 3, R7["brass"])
        else:
            p.rect(px - 1, 14, px + 2, 14, R7["brass3"])    # the foot
            p.rect(px - 2, 13, px + 3, 13, R7["brass"])
            p.rect(px, 4, px, 12, R7["brass2"])             # the post, lit left
            p.rect(px + 1, 4, px + 1, 12, R7["brass3"])
            p.rect(px - 1, 1, px + 2, 3, R7["brass"])        # the ball, lit top-left
            p.put(px - 1, 1, R7["brass2"]), p.put(px, 1, R7["white"]), p.put(px + 2, 3, R7["brass3"])
            p.rect(px, 15, px + 3, 15, R7["slate"])          # its shadow on the floor
    a, b = 4, w * 16 - 5
    for x in range(a, b + 1):
        t = (x - a) / (b - a)
        y = int(round(5 + 5 * 4 * t * (1 - t)))
        p.put(x, y, R7["red2"] if v == 1 else R7["red2"])
        if v == 2:
            p.put(x, y + 1, R7["red"])
    return p.im


def rack(v):
    """32 x 32: the newspaper rack, a wooden frame with three poles, a paper folded over each"""
    p = Px(32, 32)
    W, B, K, S, Wh = L7["brown"], L7["tan"], L7["ink"], L7["stone"], L7["white"]
    if v == 1:
        p.rect(1, 2, 2, 31, W), p.rect(29, 2, 30, 31, W)
        for i, y in enumerate((4, 13, 22)):
            p.rect(1, y, 30, y, W)
            p.rect(4 + i * 2, y + 1, 26 - i, y + 7, Wh)
        return p.im
    p.rect(1, 1, 2, 2, B), p.rect(29, 1, 30, 2, B)           # the uprights' tops, seen from above
    p.rect(1, 3, 1, 30, B), p.rect(2, 3, 2, 30, W)           # left upright, lit
    p.rect(29, 3, 29, 30, W), p.rect(30, 3, 30, 30, K)       # right upright, dark side
    p.rect(1, 31, 3, 31, K), p.rect(29, 31, 31, 31, K)       # the feet
    for i, y in enumerate((4, 13, 22)):
        p.rect(3, y, 28, y, B)                               # the pole, lit
        x0, x1 = 5 + i * 2, 26 - i
        p.rect(x0, y + 1, x1, y + 7, Wh)                      # the paper folded over it
        p.rect(x0, y + 1, x1, y + 1, S)                      # the fold's shadow under the pole
        p.rect(x1, y + 2, x1, y + 7, S)                      # its right edge
        p.rect(x0, y + 8, x1, y + 8, L7["grey"])             # the paper's foot, in shadow
        for k in (3, 5):
            p.rect(x0 + 2, y + k, x1 - 3, y + k, L7["sky2"] if (i + k) % 2 else S)
        p.rect(x0 + 2, y + 2, x0 + 6, y + 2, K)              # a headline
    return p.im


def trolley(v):
    """16 x 32: the returns trolley, two shelves of books, wheels"""
    p = Px(16, 32)
    W, B, K = L7["brown"], L7["tan"], L7["ink"]
    if v == 1:
        p.rect(1, 8, 14, 9, W), p.rect(1, 20, 14, 21, W), p.rect(1, 8, 1, 28, W), p.rect(14, 8, 14, 28, W)
        _books(p, 2, 13, 2, 7, 1, 3), _books(p, 2, 13, 14, 19, 1, 6)
        p.rect(1, 29, 2, 30, K), p.rect(13, 29, 14, 30, K)
        return p.im
    p.rect(0, 6, 15, 7, B), p.rect(0, 8, 15, 8, W)            # the top tray, lit, its lip
    _books(p, 2, 13, 0, 6, 2, 3)
    p.rect(0, 9, 0, 27, B), p.rect(15, 9, 15, 27, K)          # the frame, lit left, dark right
    p.rect(1, 9, 14, 19, K)                                   # the lower shelf, set back
    _books(p, 2, 13, 11, 19, 2, 9)
    p.rect(1, 20, 14, 20, B), p.rect(1, 21, 14, 21, W)
    p.rect(1, 27, 14, 27, W)
    p.rect(1, 28, 3, 30, K), p.rect(12, 28, 14, 30, K)        # wheels
    p.put(2, 28, L7["grey"]), p.put(13, 28, L7["grey"])
    p.rect(4, 31, 15, 31, L7["grey"])                         # shadow
    return p.im


def counter_top(v):
    """32 x 16, laid on the librarian's counter: a pile of books, the bell, the date stamp and its pad"""
    p = Px(32, 16)
    if v == 1:
        for i, c in enumerate((L7["red"], L7["blue"], L7["gold"])):
            p.rect(3, 9 - i * 3, 13, 11 - i * 3, c)
        p.rect(20, 6, 25, 10, L7["gold"])
        p.rect(27, 8, 30, 11, L7["ink"])
        return p.im
    for i, c in enumerate((L7["red"], L7["blue"], L7["gold"], L7["sky"])):    # each book a slab: top, then spine
        y = 11 - i * 3
        x0 = 3 + (i % 2)
        p.rect(x0, y - 1, x0 + 10, y - 1, LIT[c])
        p.rect(x0, y, x0 + 10, y + 1, c)
        p.rect(x0 + 10, y - 1, x0 + 10, y + 1, DARK[c])
        p.rect(x0 + 1, y, x0 + 9, y, L7["white"] if i % 2 else L7["stone"])  # the pages' edge
    p.rect(4, 13, 15, 13, L7["grey"])                                         # shadow on the counter
    p.rect(20, 9, 25, 10, L7["gold"])                                         # the bell: a dome on a foot
    p.rect(21, 6, 24, 8, L7["gold"]), p.rect(21, 6, 22, 7, L7["yellow"])
    p.rect(22, 5, 23, 5, L7["orange"]), p.rect(25, 9, 25, 10, L7["orange"])
    p.rect(21, 11, 26, 11, L7["grey"])
    p.rect(27, 9, 30, 11, L7["ink"]), p.rect(27, 9, 30, 9, L7["grey"])         # the stamp pad
    p.rect(28, 5, 29, 8, L7["brown"]), p.rect(28, 4, 29, 4, L7["tan"])         # the stamp
    return p.im


def front_page2(v, floor2x2):
    """the front-page stand. V1 is round 1's V2; V2 the detail pass: a taller board on splayed legs with feet, the
    masthead larger with a rule and a date strip, a photo of a Pokémon on the beach, two columns, pins at the corners"""
    import art_library as al
    if v == 1:
        return al.front_page(2, floor2x2)
    S = al.SC
    im = floor2x2.copy()
    p = Px(28, 25)
    p.rect(0, 0, 27, 24, S["wood"])
    p.rect(0, 0, 27, 0, S["wood_hi"])                        # top rail lit
    p.rect(0, 0, 0, 24, S["wood_hi"])
    p.rect(27, 1, 27, 24, S["wood_dk"])
    p.rect(0, 24, 27, 24, S["wood_dk"])
    p.rect(2, 2, 25, 22, S["paper"])
    p.rect(2, 21, 25, 22, S["paper2"])                       # the page darker at its foot
    font = sign_letters()
    x = 4
    for ch in "nvs":
        for gy, line in enumerate(font[ch]):
            for gx, c in enumerate(line):
                if c == "#":
                    p.put(x + gx, 3 + gy, S["ink"])
        x += len(font[ch][0]) + 1
    p.rect(4, 11, 23, 11, S["ink"])                          # the rule
    p.rect(17, 4, 23, 4, S["ink2"]), p.rect(17, 6, 23, 6, S["ink2"])   # the date strip
    p.rect(4, 13, 13, 20, S["green2"])                       # the photograph: sky, sand, a Pokémon
    p.rect(4, 17, 13, 20, S["sand"])
    for (a, b) in ((7, 15), (8, 14), (9, 14), (10, 15), (7, 16), (8, 16), (9, 16), (10, 16), (8, 17), (9, 17)):
        p.put(a, b, S["ink2"])
    p.put(8, 15, S["white"])
    for y in range(13, 21, 2):                               # two columns of type
        p.rect(15, y, 18, y, S["ink2"]), p.rect(20, y, 23, y, S["ink2"])
    for (a, b) in ((2, 2), (25, 2)):                         # the pins
        p.put(a, b, S["ink"])
    im.alpha_composite(p.im, (2, 0))
    o = im.load()
    for lx, dx in ((6, -1), (24, 1)):                        # splayed legs, lit left, with feet
        for k in range(7):
            x = lx + (dx if k > 3 else 0)
            o[x, 25 + k] = (S["wood"] if dx < 0 else S["wood_dk"]) + (255,)
        o[lx + 2 * dx, 31] = S["wood_dk"] + (255,)
        o[lx + dx, 31] = S["wood_dk"] + (255,)
    return im
