"""The petition's table, drawn as a person-like sprite so that no town's tileset changes. Colours: the people's own first palette (npc_1), so it costs no palette either."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from wart import box, dot, new  # noqa: E402

WHITE, SKY, BLUE, NAVY, SAND, OLIVE, DARK, PINK, WINE = (255, 255, 255), (148, 197, 246), (90, 139, 189), (16, 49, 82), (180, 164, 98), (123, 115, 65), (57, 57, 24), (213, 106, 123), (139, 65, 82)
DROP = (".##.", ".##.", "####", "####", "####", ".##.")


def sheets(im, x, y, n):
    """a pile of signed sheets, seen from above: n is how high"""
    box(im, x, y + 5, x + 8, y + 5 + n - 1, SKY), box(im, x + 8, y + 1, x + 8, y + 4 + n, SKY)
    box(im, x, y, x + 7, y + 4, WHITE)
    for j, w in ((1, 5), (3, 4)):
        box(im, x + 1, y + j, x + w, y + j, BLUE)
    box(im, x, y + 5 + n, x + 8, y + 5 + n, NAVY)


def table_one():
    """first pass: a front view"""
    im = new(64, 32)
    box(im, 8, 14, 55, 17, SKY), box(im, 8, 18, 55, 29, BLUE)
    box(im, 8, 13, 55, 13, NAVY), box(im, 8, 30, 55, 30, NAVY), box(im, 7, 14, 7, 29, NAVY), box(im, 56, 14, 56, 29, NAVY)
    for x in (14, 41):
        box(im, x, 10, x + 8, 14, WHITE)
    return im


def table():
    """second pass: the whole top, with the cloth's fall in front. A pile for each answer, a pen, an ink pad, and the Water Board's drop"""
    im = new(64, 32)
    x0, x1, t, e, f = 8, 55, 9, 20, 29                                 # sides, the top's far edge and near edge, the cloth's hem
    box(im, x0 + 1, t, x1 - 1, t, WHITE), box(im, x0, t + 1, x1, e, SKY)
    box(im, x0, t + 1, x0, e, WHITE), box(im, x1, t + 1, x1, e, BLUE)
    box(im, x0, e, x1, e, WHITE)                                       # where the cloth turns over
    box(im, x0, e + 1, x1, f, BLUE)
    for x in (x0 + 5, x0 + 14, x1 - 14, x1 - 5):                       # folds
        box(im, x, e + 3, x, f, NAVY), box(im, x + 1, e + 2, x + 1, f, SKY)
    box(im, x0, e + 1, x0, f, SKY), box(im, x1, e + 1, x1, f, NAVY), box(im, x0, f + 1, x1, f + 1, NAVY)
    for x in range(x0, x1 + 1, 4):
        dot(im, x + 1, f, SKY)
    for j, r in enumerate(DROP):
        for i, c in enumerate(r):
            if c == "#":
                dot(im, 30 + i, e + 2 + j, WHITE)
    sheets(im, x0 + 5, t + 1, 4), sheets(im, x1 - 14, t + 2, 2)
    box(im, 26, t + 4, 33, t + 9, WHITE), box(im, 34, t + 4, 34, t + 9, BLUE), box(im, 26, t + 10, 34, t + 10, BLUE)      # the sheet being signed
    for j in (5, 7):
        box(im, 27, t + j, 31, t + j, BLUE)
    for i in range(5):                                                 # the pen
        dot(im, 32 + i, t + 8 - i, WINE), dot(im, 33 + i, t + 8 - i, PINK)
    box(im, 38, t + 5, 40, t + 8, NAVY), box(im, 38, t + 4, 40, t + 5, WINE), dot(im, 38, t + 4, PINK)                # the ink
    return im


def papers():
    """what lies on a stall's counter for look A: 48 x 16"""
    im = new(48, 16)
    sheets(im, 5, 1, 3), sheets(im, 34, 2, 1)
    box(im, 19, 3, 26, 8, WHITE), box(im, 27, 3, 27, 8, BLUE), box(im, 20, 4, 24, 4, BLUE), box(im, 20, 6, 24, 6, BLUE)
    return im


def board_one():
    """a folding board to stand beside it, first pass: one flat leaf"""
    im = new(16, 32)
    for y in range(11, 30):                                            # legs, spread a little
        k = (y - 11) // 9
        box(im, 2 - k + 1, y, 3 - k + 1, y, OLIVE), box(im, 12 + k - 1, y, 13 + k - 1, y, DARK)
    box(im, 2, 8, 13, 9, SKY), box(im, 2, 8, 13, 8, WHITE)             # its top edge
    box(im, 2, 10, 13, 25, WHITE), box(im, 2, 10, 2, 25, SKY), box(im, 13, 10, 13, 25, BLUE), box(im, 2, 26, 13, 26, NAVY)
    for j, r in enumerate(("..##..", "..##..", ".####.", "######", "######", "######", ".####.")):
        for i, c in enumerate(r):
            if c == "#":
                dot(im, 5 + i, 12 + j, BLUE if not (i == 1 and j in (3, 4)) else SKY)
    for j, w in ((21, 8), (23, 6)):
        box(im, 4, j, 3 + w, j, OLIVE)
    return im


def board():
    """the same from above: two leaves that lean together. The far one shows past the top and down the right, with the gap between them in shade"""
    im = new(16, 32)
    for x, y0, y1, c in ((14, 20, 28, DARK), (4, 27, 30, OLIVE), (11, 27, 30, OLIVE), (5, 28, 30, DARK), (12, 28, 30, DARK)):      # feet: the far leaf's, then ours
        box(im, x, y0, x, y1, c)
    for y in range(8, 25):                                             # the far leaf, leaning away
        k = (y - 8) // 6
        box(im, 13, y, 13 + min(k, 1), y, BLUE if k else SKY)
    box(im, 12, 11, 12, 26, NAVY)                                      # the gap
    box(im, 2, 7, 12, 7, WHITE), box(im, 1, 8, 12, 9, SKY), box(im, 13, 8, 13, 9, BLUE)                                           # both top edges
    for y in range(10, 27):                                            # our leaf comes forward as it comes down
        x = 1
        box(im, x, y, 11, y, WHITE), dot(im, x, y, SKY)
    box(im, 1, 10, 11, 10, WHITE), box(im, 1, 26, 11, 26, SKY), box(im, 1, 27, 11, 27, NAVY), box(im, 4, 28, 4, 30, OLIVE), box(im, 11, 28, 11, 30, OLIVE)
    for j, r in enumerate(("..##..", "..##..", ".####.", "######", "######", "######", ".####.")):
        for i, c in enumerate(r):
            if c == "#":
                dot(im, 3 + i, 12 + j, BLUE if not (i == 1 and j in (3, 4)) else SKY)
    for j, w in ((21, 7), (23, 5)):
        box(im, 3, j, 2 + w, j, OLIVE)
    return im
