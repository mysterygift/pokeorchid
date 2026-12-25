"""New Night Safari pieces, drawn in two new palettes (slots 11 and 12 of the Night Safari tileset).

Palette 11 (road, lamps, tram) and palette 12 (feeder, canopy bridges). Colour 0 of each is the night-lamp
yellow, as the day/night code expects (`NN.pla` lists the glass colours that blend towards it at night).
Every piece is a 16x16 overlay in ns.NEW, drawn over the ground cell beneath it.

Light from the top left; coloured outlines (no black); flat shading.
"""
from PIL import Image

import ns

P11 = [(248, 200, 40), (40, 48, 56), (48, 72, 64), (80, 112, 96), (128, 160, 136), (240, 240, 208), (216, 208, 160),
       (72, 76, 88), (92, 96, 108), (112, 116, 128), (208, 208, 200), (168, 168, 160), (120, 120, 120),
       (232, 216, 152), (57, 139, 49), (131, 197, 98)]
P11_GLOW = [5, 6]
P12 = [(248, 200, 40), (24, 41, 82), (65, 57, 49), (106, 90, 90), (164, 98, 90), (222, 148, 115), (255, 197, 148),
       (57, 82, 0), (57, 139, 49), (131, 197, 98), (180, 255, 131), (205, 65, 82), (240, 208, 80), (96, 104, 208),
       (176, 96, 200), (248, 248, 248)]


class Canvas:
    """a w x h cell canvas in one palette; index 0 = transparent"""

    def __init__(self, wc, hc, pal):
        self.w, self.h, self.pal = wc * 16, hc * 16, pal
        self.px = [[0] * self.w for _ in range(self.h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)

    def hline(self, x0, x1, y, c):
        self.rect(x0, y, x1, y, c)

    def vline(self, x, y0, y1, c):
        self.rect(x, y0, x, y1, c)

    def cell(self, cx, cy):
        im = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
        p = im.load()
        for y in range(16):
            for x in range(16):
                c = self.px[cy * 16 + y][cx * 16 + x]
                if c:
                    p[x, y] = self.pal[c] + (255,)
        return im

    def store(self, names):
        """names: rows of cell names (None to skip)"""
        for cy, row in enumerate(names):
            for cx, n in enumerate(row):
                if n:
                    ns.NEW[n] = self.cell(cx, cy)
                    TILES[n] = (self, cx, cy)


TILES = {}  # name -> (canvas, cx, cy), for the tile count


# ------------------------------------------------------------------ road
def road():
    """asphalt with a stone kerb; the kerb lies inside the road's own edge cells, so grass cells stay General's"""
    A, AD, AL = 8, 7, 9
    KT, KM, KD = 10, 11, 12

    def base(c):
        c.rect(0, 0, 15, 15, A)
        for (x, y) in ((3, 2), (11, 5), (6, 9), (13, 12), (1, 13), (8, 14), (14, 1)):
            c.put(x, y, AL)
        for (x, y) in ((9, 3), (2, 7), (12, 9), (5, 12)):
            c.put(x, y, AD)

    def edge(c, side):
        if side == "n":      # kerb top then its face, dropping to the road
            c.rect(0, 0, 15, 1, KT); c.rect(0, 2, 15, 3, KM); c.hline(0, 15, 4, AD)
        if side == "s":      # only the kerb's lit top shows
            c.hline(0, 15, 13, AD); c.rect(0, 14, 15, 15, KT); c.hline(0, 15, 15, KM)
        if side == "w":
            c.rect(0, 0, 1, 15, KT); c.vline(2, 0, 15, AD)
        if side == "e":
            c.rect(14, 0, 15, 15, KM); c.vline(13, 0, 15, AD)

    out = {}
    for k in ("m", "n", "s", "w", "e", "nw", "ne", "sw", "se", "inw", "ine", "isw", "ise"):
        c = Canvas(1, 1, P11)
        base(c)
        for side in ("n", "s", "w", "e"):
            if side in k and not k.startswith("i"):
                edge(c, side)
        if k == "nw":
            c.rect(0, 0, 1, 15, KT); c.rect(0, 0, 15, 1, KT)
        if k == "ne":
            c.rect(14, 0, 15, 1, KT)
        if k == "inw":
            c.rect(0, 0, 1, 1, KT); c.rect(0, 2, 1, 3, KM)
        if k == "ine":
            c.rect(14, 0, 15, 1, KT); c.rect(14, 2, 15, 3, KM)
        if k == "isw":
            c.rect(0, 14, 1, 15, KT)
        if k == "ise":
            c.rect(14, 14, 15, 15, KM)
        c.store([["road_" + k]])
        out[k] = c
    # dashed centre line for straight runs (drawn on the row/column boundary of a 2-wide road)
    for k, rects in (("dash_n", [(2, 14, 7, 15)]), ("dash_s", [(2, 0, 7, 1)]), ("dash_w", [(14, 2, 15, 7)]),
                     ("dash_e", [(0, 2, 1, 7)])):
        c = Canvas(1, 1, P11)
        for r in rects:
            c.rect(*r, 13)
        c.store([["road_" + k]])


# ------------------------------------------------------------------ lamp
def lamp():
    """a park lamp: iron post, lantern with a cap; glass glows at night. Two cells: head over post."""
    c = Canvas(1, 2, P11)
    ink, dk, md, lt, g1, g2 = 1, 2, 3, 4, 5, 6
    # lantern: cap, glass, base ring (x 4..11)
    c.hline(6, 9, 1, dk); c.hline(5, 10, 2, md); c.put(6, 2, lt); c.hline(4, 11, 3, dk)
    c.rect(5, 4, 10, 9, g1); c.rect(9, 4, 10, 9, g2); c.vline(5, 4, 9, g1)
    c.vline(4, 4, 9, md); c.vline(11, 4, 9, dk); c.vline(7, 4, 9, md)   # frame and middle bar
    c.hline(4, 11, 10, dk); c.hline(5, 10, 11, md)
    # post
    c.rect(7, 12, 8, 27, md); c.vline(7, 12, 27, lt); c.vline(9, 12, 27, dk)
    c.hline(6, 9, 18, dk)                                      # collar
    # base on the ground, with its shadow right and down
    c.rect(5, 27, 10, 29, md); c.hline(5, 10, 27, lt); c.vline(11, 27, 29, dk); c.hline(5, 11, 30, dk)
    c.rect(11, 29, 13, 30, 14); c.hline(6, 12, 31, 14)
    c.store([["lamp_head"], ["lamp_post"]])


# ------------------------------------------------------------------ feeder
def feeder():
    """a berry feeder: post, tray under a little shingle roof. Empty and stocked tops share the post."""
    for name, berries in (("feeder_top", None), ("feeder_top_full", (11, 12, 13, 14))):
        c = Canvas(1, 2, P12)
        ink, wd, wm, wl, hi = 2, 3, 4, 5, 6
        # roof (seen from above: two slopes)
        c.hline(7, 8, 1, wl)
        c.rect(3, 2, 12, 5, wm); c.rect(3, 2, 7, 4, wl); c.hline(3, 12, 6, wd); c.hline(2, 13, 7, ink)
        c.vline(2, 3, 6, wd); c.vline(13, 3, 6, ink)
        # uprights
        c.vline(4, 8, 10, wd); c.vline(11, 8, 10, ink)
        # tray: top face, then its front
        c.rect(3, 10, 12, 12, wl); c.rect(4, 11, 11, 11, wm)
        c.rect(3, 13, 12, 14, wm); c.hline(3, 12, 15, wd)
        if berries:
            for i, (x, y) in enumerate(((5, 10), (7, 11), (9, 10), (10, 11), (6, 12), (8, 12))):
                b = berries[i % len(berries)]
                c.rect(x, y, x + 1, y + 1, b); c.put(x, y, 15)
        # post and foot
        c.rect(7, 16, 8, 27, wm); c.vline(7, 16, 27, wl); c.vline(9, 16, 27, wd)
        c.rect(5, 27, 10, 28, wm); c.hline(5, 10, 27, wl); c.hline(5, 11, 29, wd)
        c.rect(10, 29, 12, 30, 8); c.hline(6, 11, 30, 8)
        c.store([[name], ["feeder_post" if berries is None else None]])


# ------------------------------------------------------------------ canopy rope bridge (a beam)
def bridges():
    """plank walkway strung over the treetops. Drawn low in its square, hanging 3 px into the square below
    (as the Power Plant's beams). E-W: planks run north-south. N-S: planks run east-west."""
    ink, wd, wm, wl, rope = 2, 3, 4, 5, 6
    # E-W, plus the 3 px that hang into the square below
    c = Canvas(1, 2, P12)
    c.hline(0, 15, 7, rope); c.hline(0, 15, 8, wd)                       # back rope
    for x in range(0, 16, 3):
        c.rect(x, 9, x + 1, 14, wl); c.vline(x + 1, 9, 14, wm); c.put(x + 2, 9, wd)
        c.vline(x + 2, 10, 14, wd)
    c.hline(0, 15, 15, rope)                                             # front rope
    c.hline(0, 15, 16, wd); c.hline(0, 15, 17, ink)
    for x in (2, 8, 14):                                                 # hangers to the front rope
        c.vline(x, 18, 18, wd)
    c.store([["bridge_ew"], ["bridge_ew_below"]])
    # N-S
    c = Canvas(1, 1, P12)
    for y in range(0, 16, 3):
        c.rect(4, y, 11, y + 1, wl); c.hline(4, 11, y + 2, wd); c.put(11, y, wm)
    c.vline(3, 0, 15, rope); c.vline(2, 0, 15, wd); c.vline(12, 0, 15, rope); c.vline(13, 0, 15, ink)
    c.store([["bridge_ns"]])
    # landings: a plank deck sitting on the summit, wider than the span, with two thick posts set in stones at
    # its outer end and the ropes tied off to their tops
    for name, east in (("bridge_land_w", False), ("bridge_land_e", True)):
        c = Canvas(1, 1, P12)
        X = (lambda x: 15 - x) if east else (lambda x: x)
        def r(x0, y0, x1, y1, col):
            a, b_ = sorted((X(x0), X(x1)))
            c.rect(a, y0, b_, y1, col)
        r(4, 5, 15, 15, ink)                                            # outline, so it reads on rock
        r(5, 6, 15, 12, wm)                                             # deck top: boards running N-S
        for x in range(5, 16, 3):
            r(x, 6, x, 12, wl); r(x + 2, 7, x + 2, 12, wd)
        r(5, 6, 15, 6, wl)                                              # back edge, lit
        r(5, 13, 15, 14, wd)                                            # the deck's thickness, on the rock
        for x, y in ((0, 9), (1, 15), (5, 15), (0, 4)):                 # stones round the posts' feet
            r(x, y - 1, x + 2, y, 3); r(x, y - 1, x + 1, y - 1, 4)
        r(1, 0, 3, 8, wm); r(1, 0, 1, 8, wl); r(3, 0, 3, 8, wd); r(1, 8, 3, 8, ink)        # back post
        r(1, 6, 3, 14, wm); r(1, 6, 1, 14, wl); r(3, 6, 3, 14, wd); r(1, 5, 3, 5, wl)       # front post
        r(2, 15, 3, 15, ink)
        r(4, 1, 5, 2, rope); r(6, 2, 9, 3, rope)                        # back rope sags down to the span's
        for x in range(10, 16):
            c.put(X(x), 4 + (x - 10) // 2, rope)
        r(4, 7, 5, 8, rope)                                             # front rope from the front post's top
        for x in range(6, 16):
            c.put(X(x), 8 + (x - 6) * 7 // 9, rope)
        c.store([[name]])
    # anchor posts where a bridge meets a hilltop
    for name, flip in (("bridge_post_w", False), ("bridge_post_e", True)):
        c = Canvas(1, 1, P12)
        x = 12 if not flip else 2
        c.rect(x, 3, x + 2, 15, wm); c.vline(x, 3, 15, wl); c.vline(x + 2, 3, 15, wd); c.hline(x, x + 2, 2, wl)
        c.hline(0 if not flip else x, x if not flip else 15, 7, rope)
        c.store([[name]])


# ------------------------------------------------------------------ parked tram
def tram():
    """an open-sided safari tram: a small engine and one carriage under a cream canopy, facing west"""
    c = Canvas(5, 2, P11)
    ink, dk, md, lt, glass, glass2, cream, kerb = 1, 2, 3, 4, 5, 6, 13, 11
    W = 80
    # canopy roof (top face) over the whole length
    c.rect(2, 2, W - 3, 9, cream); c.hline(2, W - 3, 2, 10); c.hline(2, W - 3, 10, kerb); c.hline(2, W - 3, 11, dk)
    for x in range(18, W - 4, 12):                                     # roof ribs
        c.vline(x, 3, 9, kerb)
    c.vline(1, 3, 10, kerb); c.vline(W - 2, 3, 10, dk)
    # engine cab front (west) and body
    c.rect(2, 12, 15, 24, md); c.rect(2, 12, 15, 13, lt); c.rect(4, 14, 13, 18, glass); c.rect(10, 14, 13, 18, glass2)
    c.vline(2, 12, 24, lt); c.hline(2, 15, 24, dk)
    c.rect(1, 20, 3, 22, glass)                                        # headlamp
    # carriage: open sides with posts and benches seen through
    c.rect(16, 12, W - 3, 13, dk)
    for x in range(16, W - 2, 12):
        c.rect(x, 12, x + 1, 24, md); c.vline(x, 12, 24, lt)
    for x in range(19, W - 4, 12):
        c.rect(x, 17, x + 8, 19, kerb); c.rect(x, 20, x + 8, 21, 12)   # bench back and seat
    c.rect(16, 22, W - 3, 25, md); c.hline(16, W - 3, 22, lt); c.hline(16, W - 3, 25, dk)
    c.rect(2, 25, W - 3, 26, dk)
    # wheels
    for x in (6, 26, 54, 70):
        c.rect(x, 26, x + 4, 29, ink); c.rect(x + 1, 27, x + 2, 28, 12)
    c.hline(4, W - 2, 30, 7)                                           # shadow on the road
    c.store([["tram_%d_%d" % (x, y) for x in range(5)] for y in range(2)])


def build():
    road(); lamp(); feeder(); bridges(); tram()


def palettes_of_new():
    return {11: P11, 12: P12}
