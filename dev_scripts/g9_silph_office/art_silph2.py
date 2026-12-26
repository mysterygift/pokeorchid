"""G9, option B (approved): the detail and perspective pass on the new pieces. The approved first pass is art_silph.py
(its V2 is this sheet's V1).

Palettes: the window, chart, orders and tea use gTileset_SilphCoTiksi's palette 7; the cable drums and the packing
boxes use its palette 8, the vanilla boxes' own (cardboard yellows, the grey they shade the floor with, book colours).
No new palette.

    window()        64 x 32 on the back wall: the left casement shut (curtain tied back, glint), the right one swung
                    out on its hinge at the mullion, the curtain blowing in over the sill; Mt. Drake beyond
    sea_chart()     32 x 32 on the wall: Torrent's chart of Tiksi, five shrines crossed in red, Mt. Drake ringed
    orders()        16 x 16 on the desk: two sheets and a pen, the top one signed and stamped
    tea_tray()      16 x 16 on the small table (2A5): a tray, three cups seen from above, tea in them, none touched
    cable_drum()    16 x 16 on the floor: a wooden drum on its side, both flanges seen nearly edge-on, cable between
    box_taped()     16 x 16: a packing box, shut and taped, a label on its side
    box_open()      16 x 16: an open box, flaps up, files and books inside
    box_stack()     16 x 32: two taped boxes stacked, the top one turned a little
"""
from PIL import Image, ImageDraw

P7 = dict(ink=(65, 65, 82), grey=(106, 106, 115), stone=(189, 189, 164), white=(255, 255, 255), lilac=(230, 222, 246),
          sky=(98, 148, 197), sky2=(189, 189, 246), red=(197, 74, 65), orange=(230, 123, 65), gold=(255, 197, 74),
          blue=(98, 98, 197), pink=(255, 106, 98), brown=(148, 115, 90), tan=(213, 180, 106), yellow=(255, 246, 123))
P8 = dict(ink=(65, 65, 82), shade=(139, 139, 148), stone=(180, 180, 164), white=(255, 255, 255), card=(230, 213, 74),
          card_lit=(238, 230, 123), card_dk=(115, 98, 41), card_mid=(172, 148, 41), grey=(106, 106, 115),
          green=(82, 180, 65), green_lt=(139, 230, 115), red=(172, 65, 57), blue=(98, 98, 197), blue2=(82, 131, 189),
          red2=(213, 82, 65))


class C:
    """A small RGBA canvas that paints by palette name."""

    def __init__(self, w, h, pal):
        self.im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
        self.d = ImageDraw.Draw(self.im)
        self.p = pal
        self.w, self.h = w, h

    def c(self, k):
        return self.p[k] + (255,)

    def px(self, x, y, k):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.im.putpixel((x, y), self.c(k))

    def rect(self, x0, y0, x1, y1, k):
        self.d.rectangle((x0, y0, x1, y1), fill=self.c(k))

    def line(self, pts, k):
        self.d.line(pts, fill=self.c(k))

    def poly(self, pts, k):
        self.d.polygon(pts, fill=self.c(k))

    def rows(self, x, y, rows, keys):
        for j, r in enumerate(rows):
            for i, ch in enumerate(r):
                if ch in keys:
                    self.px(x + i, y + j, keys[ch])


# ----------------------------------------------------------------------------------------------------- window

def _view(c, x0, x1, glass):
    """The view through one casement: sky, Mt. Drake (snow on its top, shade on its right flank), dry hills in front
    (lit left crests, brown right slopes). `glass`: the shut pane is a shade bluer, with no lilac at the horizon."""
    for y in range(5, 26):
        k = "sky2" if (glass or y < 12) else "lilac"
        c.line([(x0, y), (x1, y)], k)
    clip = Image.new("1", (c.w, c.h), 0)
    ImageDraw.Draw(clip).rectangle((x0, 5, x1, 25), fill=1)
    layer = C(c.w, c.h, c.p)
    # Mt. Drake, seen through the shut pane: snow on top, its right flank in shade
    layer.poly([(4, 23), (16, 10), (19, 7), (22, 9), (36, 23)], "sky")
    layer.poly([(19, 7), (22, 9), (36, 23), (27, 23), (21, 12)], "blue")
    layer.poly([(13, 13), (16, 10), (19, 7), (22, 9), (25, 12), (22, 12), (20, 14), (18, 12), (15, 14)], "white")
    layer.poly([(19, 7), (22, 9), (25, 12), (22, 12), (20, 9)], "lilac")
    # dry hills in front, both panes: lit where they rise, brown where they fall away
    crest = [(4, 21), (9, 18), (15, 20), (21, 19), (27, 22), (34, 22), (40, 19), (45, 17), (51, 20), (55, 19), (60, 21)]
    layer.poly(crest + [(60, 25), (4, 25)], "tan")
    for (p, q) in zip(crest, crest[1:]):
        if q[1] < p[1]:
            layer.line([p, q], "yellow")
        elif q[1] > p[1]:
            layer.line([(p[0], p[1] + 1), (q[0], q[1] + 1)], "brown")
    c.im.paste(layer.im, (0, 0), Image.composite(layer.im.split()[3].point(lambda v: 255 if v else 0),
                                                 Image.new("L", (c.w, c.h), 0), clip.convert("L")))


def window():
    c = C(64, 32, P7)
    # the frame and its reveal: lit top and left, darker right, the lintel's shadow inside
    c.rect(2, 2, 61, 28, "stone")
    c.line([(2, 2), (61, 2)], "white")
    c.line([(2, 2), (2, 28)], "white")
    c.line([(61, 3), (61, 28)], "grey")
    c.rect(4, 4, 59, 26, "grey")
    _view(c, 5, 30, glass=True)
    _view(c, 34, 58, glass=False)
    c.line([(5, 5), (30, 5)], "grey")                       # the lintel's shadow on the glass
    c.line([(34, 5), (58, 5)], "grey")
    # the mullion
    c.rect(31, 4, 33, 26, "stone")
    c.line([(31, 4), (31, 26)], "white")
    c.line([(33, 4), (33, 26)], "grey")
    # the shut pane: two glints
    for i in range(4):
        c.px(24 + i, 10 - i, "white")
        c.px(27 + i, 10 - i, "white")
    # the curtain on the shut side, tied back to the jamb
    c.rect(5, 6, 8, 24, "pink")
    c.line([(5, 6), (5, 24)], "red")
    c.line([(7, 6), (7, 13)], "red")
    c.line([(7, 17), (7, 24)], "red")
    c.poly([(8, 14), (10, 15), (8, 17)], "pink")            # its gather at the tie
    c.line([(5, 15), (9, 15)], "gold")
    # the open casement: hinged at the mullion, swung out, so its free edge is further away (higher, nearer the hinge)
    sash = [(34, 6), (42, 3), (42, 20), (34, 26)]
    c.poly(sash, "stone")
    c.poly([(35, 7), (41, 5), (41, 19), (35, 24)], "sky2")
    c.line([(34, 6), (42, 3)], "white")
    c.line([(42, 3), (42, 20)], "grey")
    for i in range(4):
        c.px(36 + i, 15 - i, "white")
    # the curtain rod over the open side, and the curtain blowing in over the sill
    c.line([(43, 4), (59, 4)], "brown")
    c.px(60, 4, "gold")
    body = [(51, 5), (59, 5), (59, 9), (58, 14), (61, 20), (63, 25), (63, 31), (56, 31), (50, 28), (48, 23), (50, 17),
            (50, 10)]
    c.poly(body, "pink")
    c.line([(54, 5), (53, 12), (52, 19), (52, 25), (55, 30)], "red")    # folds
    c.line([(57, 6), (57, 14), (58, 21), (60, 28)], "red")
    c.line([(59, 5), (59, 9), (58, 14), (61, 20), (63, 25)], "red")    # the shaded right edge
    c.line([(50, 28), (56, 31), (63, 31)], "red")                       # the hem
    c.line([(50, 10), (50, 17), (48, 23)], "orange")                    # the lit edge, catching the light
    # the sill: lit top, dark front, and its shadow on the wall (below and right)
    c.rect(0, 27, 63, 29, "stone")
    c.line([(0, 27), (63, 27)], "white")
    c.line([(0, 29), (63, 29)], "grey")
    c.line([(1, 30), (43, 30)], "grey")
    c.line([(62, 3), (62, 26)], "grey")
    c.poly([(50, 27), (50, 28), (56, 31), (63, 31), (63, 27)], "pink")   # the curtain over the sill
    c.line([(50, 28), (56, 31), (63, 31)], "red")
    c.line([(58, 27), (60, 30)], "red")
    return c.im


# ----------------------------------------------------------------------------------------------------- chart

def sea_chart():
    """32 x 32 (only rows 3-30 drawn). The paper hangs from two pins; its bottom right corner curls forward."""
    c = C(32, 32, P7)
    x0, y0, x1, y1 = 1, 3, 29, 28
    c.rect(x0 + 1, y0 + 1, x1 + 1, y1 + 1, "grey")          # its shadow on the wall
    c.rect(x0, y0, x1, y1, "yellow")
    c.line([(x0, y0), (x1, y0)], "tan")
    c.line([(x0, y0), (x0, y1)], "tan")
    c.line([(x1, y0), (x1, y1)], "brown")
    c.line([(x0, y1), (x1, y1)], "brown")
    # the sea (west and south), shallows along the coast
    c.rect(x0 + 1, y0 + 1, x0 + 8, y1 - 1, "sky")
    c.rect(x0 + 1, y1 - 5, x1 - 1, y1 - 1, "sky")
    land = [(10, 4), (28, 4), (28, 21), (22, 22), (16, 21), (12, 19), (9, 14), (11, 9)]
    c.poly(land, "tan")
    c.line([(10, 4), (11, 9), (9, 14), (12, 19), (16, 21), (22, 22), (28, 21)], "sky2")
    # the land's rises in brown, Mt. Drake white in the middle with a ring round it
    c.line([(13, 8), (16, 7), (18, 8)], "brown")
    c.line([(21, 16), (24, 15), (26, 16)], "brown")
    c.poly([(17, 13), (19, 10), (21, 13)], "white")
    c.line([(19, 10), (21, 13)], "brown")
    for (dx, dy) in ((-4, 0), (4, 0), (0, -4), (0, 4), (-3, -2), (3, -2), (-3, 2), (3, 2), (-2, -3), (2, -3), (-2, 3),
                     (2, 3)):
        c.px(19 + dx, 12 + dy, "blue")
    # the five shrines, crossed in red
    for (x, y) in ((13, 6), (25, 6), (26, 18), (13, 17), (22, 10)):
        for (dx, dy) in ((0, 0), (-1, -1), (1, -1), (-1, 1), (1, 1)):
            c.px(x + dx, y + dy, "red")
    # a ship's track from the south (Wavebreak) to the coast, dashed, and a compass on the sea
    for i, (x, y) in enumerate(((5, 25), (7, 24), (9, 24), (11, 23), (13, 22))):
        c.px(x, y, "white")
    c.line([(5, 6), (5, 10)], "white")
    c.line([(3, 8), (7, 8)], "white")
    c.px(5, 6, "red")
    # the pins, and the curled corner (its back shows, lilac)
    for x in (x0 + 1, x1 - 1):
        c.px(x, y0, "red")
        c.px(x, y0 - 1, "pink")
    c.poly([(x1 - 4, y1), (x1, y1 - 4), (x1, y1)], "lilac")
    c.line([(x1 - 4, y1), (x1, y1 - 4)], "stone")
    c.line([(x1 - 3, y1 + 1), (x1 + 1, y1 - 3)], "grey")
    return c.im


# ----------------------------------------------------------------------------------------------------- desk things

def orders():
    """16 x 16 on the white desk top. Two sheets lying flat (so wider than tall), the lower one askew; the top one has
    lines of writing, a blue signature and a red stamp; a pen across the corner. Shadows in the desk's stone."""
    c = C(16, 16, P7)
    # the lower sheet, turned a little: a lilac edge shows at the left and top
    c.poly([(1, 4), (11, 2), (12, 9), (2, 11)], "lilac")
    c.line([(2, 11), (12, 9)], "stone")
    # the top sheet
    c.rect(3, 4, 13, 10, "white")
    c.line([(3, 4), (13, 4)], "lilac")
    c.line([(14, 5), (14, 11)], "stone")                    # its shadow on the desk
    c.line([(4, 11), (14, 11)], "stone")
    for y in (5, 6):
        c.line([(4, y), (11, y)], "stone")
    c.line([(4, 7), (8, 7)], "stone")
    c.rows(4, 8, ["bb.b.", ".bb.b"], {"b": "blue"})       # the signature
    c.rows(10, 7, [".r.", "r.r", ".r."], {"r": "red"})     # the stamp
    # the pen, across the top right corner: lit top edge, ink nib
    c.line([(9, 1), (14, 3)], "blue")
    c.line([(9, 0), (13, 2)], "lilac")
    c.px(15, 3, "ink")
    c.line([(10, 2), (14, 4)], "stone")
    return c.im


def tea_tray():
    """16 x 16 on the small table (its top is rows 0-6, x1-14). A tray with a lit back lip; three cups as ovals you look
    into, cold tea in each, none touched: no ring on the tray, the spoons still dry."""
    c = C(16, 16, P7)
    c.rect(2, 1, 13, 6, "stone")                            # the tray
    c.line([(2, 0), (13, 0)], "white")                      # its back lip
    c.line([(2, 6), (13, 6)], "grey")                       # its front lip
    c.line([(14, 1), (14, 6)], "grey")
    c.px(1, 1, "white")
    cup = ["lWWl", "WbbW", "WbbL", ".ii."]                 # rim, tea, rim's shaded right; the cup's shadow below
    keys = {"W": "white", "l": "lilac", "b": "brown", "L": "lilac", "i": "grey"}
    for (x, y) in ((3, 0), (8, 0), (5, 3)):
        c.rows(x, y, cup, keys)
        c.px(x + 1, y + 1, "tan")                           # the light on the tea
    c.line([(10, 4), (12, 5)], "grey")                      # a spoon, dry
    c.px(9, 4, "stone")
    return c.im


# ----------------------------------------------------------------------------------------------------- floor things

def cable_drum():
    """16 x 16: a wooden cable drum on its side, axis east-west. Its flanges are discs seen almost edge-on (tall narrow
    ovals, the west one showing a sliver of its outer face and the axle hole), the cable wound between them in turns,
    lit along the top. A loose end on the floor; shadow along the foot and right side in the floor's grey."""
    c = C(16, 16, P8)
    # floor shadow
    c.line([(2, 15), (15, 15)], "shade")
    c.line([(15, 4), (15, 14)], "shade")
    # the cable between the flanges: a cylinder, lit on top
    for x in range(5, 11):
        c.line([(x, 3), (x, 13)], "grey" if x % 2 else "ink")
    c.line([(5, 3), (10, 3)], "shade")
    c.line([(5, 4), (10, 4)], "stone")
    for x in range(6, 11, 2):
        c.px(x, 4, "shade")
    # the far (east) flange: edge-on, only its rim, darker
    c.rows(11, 0, [".mm.", "mccd", "mccd", "mccd", "mccd", "mccd", "mccd", "mccd", "mccd", "mccd", "mccd", "mccd",
                   "mccd", "mccd", "dccd", ".dd."], {"m": "card_mid", "c": "card_mid", "d": "card_dk"})
    c.line([(12, 1), (12, 13)], "card")
    # the near (west) flange: a sliver of its outer face, planks, the axle hole
    c.rows(1, 0, [".ll..", "lyycd", "lyycd", "lyycd", "lyycd", "lyycd", "lyhcd", "lyhcd", "lyycd", "lyycd", "lyycd",
                  "lyycd", "lyycd", "lyycd", "dyycd", ".ddd."],
           {"l": "card_lit", "y": "card", "c": "card_mid", "d": "card_dk", "h": "ink"})
    c.px(2, 4, "card_mid")                                  # plank joints
    c.px(2, 11, "card_mid")
    # the loose end, trailing on the floor
    c.line([(6, 14), (9, 14), (10, 15)], "ink")
    c.px(6, 14, "grey")
    return c.im


def _box(c, x0, y0, w, top, front, tape=True, label=True):
    """A box in 3/4 view at (x0, y0): its top face `top` px deep, then its front `front` px; lit top and left edge,
    darker right edge and foot. Brown parcel tape along the top and down the front."""
    x1 = x0 + w - 1
    c.rect(x0, y0, x1, y0 + top - 1, "card_lit")
    c.rect(x0, y0 + top, x1, y0 + top + front - 1, "card")
    c.line([(x0, y0 + top), (x1, y0 + top)], "card_mid")    # the top's front edge, turning over
    c.line([(x1, y0), (x1, y0 + top + front - 1)], "card_mid")
    c.line([(x0, y0 + top + front - 1), (x1, y0 + top + front - 1)], "card_dk")
    if tape:
        m = x0 + w // 2
        c.line([(m - 1, y0), (m - 1, y0 + top + 2)], "stone")
        c.line([(m, y0), (m, y0 + top + 2)], "stone")
        c.px(m, y0 + top + 2, "shade")
    if label:
        lx, ly = x0 + 2, y0 + top + 2
        c.rect(lx, ly, lx + 3, ly + 2, "white")
        c.line([(lx + 1, ly + 1), (lx + 2, ly + 1)], "grey")


def box_taped():
    c = C(16, 16, P8)
    c.line([(2, 15), (15, 15)], "shade")
    c.line([(15, 5), (15, 14)], "shade")
    _box(c, 1, 3, 14, 5, 7)
    return c.im


def box_open():
    """Flaps standing up at the back and folded out at the sides; inside, files and books on end."""
    c = C(16, 16, P8)
    c.line([(2, 15), (15, 15)], "shade")
    c.line([(15, 6), (15, 14)], "shade")
    x0, y0, w = 1, 4, 14
    # the inside: the box's far wall in shadow, then the spines standing up
    c.rect(x0, y0, x0 + w - 1, y0 + 4, "card_mid")
    c.rect(x0 + 1, y0, x0 + w - 2, y0 + 1, "card_dk")
    spines = ["blue", "blue", "red2", "green", "green", "blue2", "red", "red", "green_lt", "blue2", "blue"]
    for i, k in enumerate(spines):
        x = x0 + 1 + i
        c.line([(x, y0 + 2), (x, y0 + 4)], k)
        c.px(x, y0 + 2, "white" if i % 3 == 0 else k)
    c.line([(x0 + 5, y0 + 1), (x0 + 8, y0 + 1)], "white")      # a file sticking up
    # the flaps: the back one up against the far wall, the side ones folded out
    c.rect(x0 + 1, y0 - 3, x0 + w - 2, y0 - 1, "card")
    c.line([(x0 + 1, y0 - 3), (x0 + w - 2, y0 - 3)], "card_lit")
    c.poly([(x0, y0), (x0 - 1, y0 + 3), (x0, y0 + 5)], "card_lit")
    c.poly([(x0 + w - 1, y0), (x0 + w, y0 + 3), (x0 + w - 1, y0 + 5)], "card_mid")
    # the front
    front_y = y0 + 5
    c.rect(x0, front_y, x0 + w - 1, front_y + 5, "card")
    c.line([(x0, front_y), (x0 + w - 1, front_y)], "card_lit")
    c.line([(x0 + w - 1, front_y), (x0 + w - 1, front_y + 5)], "card_mid")
    c.line([(x0, front_y + 5), (x0 + w - 1, front_y + 5)], "card_dk")
    c.rect(x0 + 2, front_y + 2, x0 + 5, front_y + 3, "white")
    return c.im


def box_stack():
    """16 x 32: two taped boxes, the upper one smaller and pushed back a little."""
    c = C(16, 32, P8)
    c.line([(2, 31), (15, 31)], "shade")
    c.line([(15, 19), (15, 30)], "shade")
    _box(c, 1, 18, 14, 5, 8)
    _box(c, 2, 8, 12, 4, 8, label=False)
    c.line([(3, 20), (14, 20)], "card_mid")                 # the upper box's shadow on the lower one's top
    c.line([(14, 12), (14, 20)], "card_mid")
    return c.im
