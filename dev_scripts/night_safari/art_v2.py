"""V2 of the new Night Safari pieces: the perspective, shading and colour pass over art.py's V1.

Same names, cells, palettes (P11, P12) and slot order as V1, so a map draws with either: art.build() for V1,
then build() here to swap in V2. What changes, piece by piece (the gen3-building-tiles "Depth pass"):
- road: kerb stones with joints; the north kerb shows its face dropping to the road and shades the asphalt
  under it, the west kerb shades the asphalt to its right; quieter asphalt.
- lamp: lantern cap and plinth are ovals seen from above, post a lit-left cylinder, no grass baked in.
- feeder: a bird table: both roof slopes seen from above, tray top with its berries in front of the roof posts,
  tray front, post and a cross foot seen from above.
- bridges: the deck seen from above with its front edge; the rails stand 6 px above the deck, so the back rail
  shows above it and the front rail crosses it, with hangers down to the deck; landings match the deck and their
  posts are cylinders with lit caps, set in stones.
- tram: the whole canopy roof seen from above (chamfered ends, ribs), the far benches through the open side,
  wheels half under the skirt, and a shadow on the asphalt.
"""
import art
from art import Canvas, P11, P12

# P12 (wood): ink 2, dark 3, mid 4, lit 5, rope 6; P11 (iron, glass, road): see art.py


# ------------------------------------------------------------------ road
def road():
    A, AD, AL = 8, 7, 9
    KT, KM, KD = 10, 11, 12

    def base(c):
        c.rect(0, 0, 15, 15, A)
        for (x, y) in ((4, 3), (12, 6), (7, 10), (2, 13)):
            c.put(x, y, AL)
        for (x, y) in ((10, 2), (3, 8), (13, 11)):
            c.put(x, y, AD)

    def north(c, x0=0, x1=15):            # kerb top, joints, its face down to the road, shadow on the asphalt
        c.rect(x0, 0, x1, 1, KT); c.rect(x0, 2, x1, 2, KM); c.rect(x0, 3, x1, 3, KD); c.rect(x0, 4, x1, 4, AD)
        for x in (7, 15):
            if x0 <= x <= x1:
                c.put(x, 0, KM); c.put(x, 1, KM)

    def south(c, x0=0, x1=15):            # only the top shows; a dark line where the road meets it
        c.rect(x0, 13, x1, 13, KD); c.rect(x0, 14, x1, 15, KT)
        for x in (7, 15):
            if x0 <= x <= x1:
                c.put(x, 14, KM); c.put(x, 15, KM)

    def west(c, y0=0, y1=15):             # top, joints, and a shadow on the asphalt to its right
        c.rect(0, y0, 1, y1, KT); c.rect(2, y0, 2, y1, AD)
        for y in (7, 15):
            if y0 <= y <= y1:
                c.put(0, y, KM); c.put(1, y, KM)

    def east(c, y0=0, y1=15):             # top, its lit edge seen from the road side
        c.rect(14, y0, 15, y1, KT); c.rect(13, y0, 13, y1, KD)
        for y in (7, 15):
            if y0 <= y <= y1:
                c.put(14, y, KM); c.put(15, y, KM)

    for k in ("m", "n", "s", "w", "e", "nw", "ne", "sw", "se", "inw", "ine", "isw", "ise"):
        c = Canvas(1, 1, P11)
        base(c)
        if k.startswith("i"):
            if k == "inw":
                c.rect(0, 0, 1, 1, KT); c.rect(0, 2, 1, 2, KM); c.rect(0, 3, 1, 3, KD); c.rect(0, 4, 2, 4, AD)
                c.rect(2, 0, 2, 3, AD)
            if k == "ine":
                c.rect(14, 0, 15, 1, KT); c.rect(14, 2, 15, 2, KM); c.rect(14, 3, 15, 3, KD); c.rect(13, 4, 15, 4, AD)
                c.rect(13, 0, 13, 3, KD)
            if k == "isw":
                c.rect(0, 14, 1, 15, KT); c.rect(0, 13, 2, 13, KD); c.rect(2, 14, 2, 15, AD)
            if k == "ise":
                c.rect(14, 14, 15, 15, KT); c.rect(13, 13, 15, 13, KD); c.rect(13, 14, 13, 15, KD)
        else:
            if "w" in k:
                west(c, 0, 15)
            if "e" in k:
                east(c, 0, 15)
            if "n" in k:
                north(c)
                if "w" in k:
                    c.rect(0, 0, 1, 1, KT); c.rect(2, 2, 2, 4, AD)
            if "s" in k:
                south(c)
                if "w" in k:
                    c.rect(0, 13, 1, 15, KT)
                if "e" in k:
                    c.rect(14, 13, 15, 15, KT)
        c.store([["road_" + k]])


# ------------------------------------------------------------------ lamp
def lamp():
    ink, dk, md, lt, g1, g2 = 1, 2, 3, 4, 5, 6
    c = Canvas(1, 2, P11)
    c.rect(7, 0, 8, 0, lt)                                              # finial
    # cap: an oval seen from above, lit on the left, then its rim
    c.rect(5, 1, 10, 1, dk); c.put(5, 1, md); c.put(6, 1, lt)
    c.rect(4, 2, 11, 3, dk); c.rect(4, 2, 6, 2, md); c.put(5, 2, lt); c.put(4, 3, md); c.rect(10, 2, 11, 3, ink)
    c.rect(3, 4, 12, 4, ink); c.put(3, 4, dk)
    # glass box: front face, corner posts, a bar
    c.rect(5, 5, 10, 10, g1); c.rect(9, 5, 10, 10, g2)
    c.rect(4, 5, 4, 10, md); c.rect(11, 5, 11, 10, dk); c.rect(7, 5, 7, 10, md)
    # base ring (oval) and the post, a lit-left cylinder with a collar
    c.rect(5, 11, 10, 11, md); c.put(5, 11, lt); c.rect(6, 12, 9, 12, dk)
    c.rect(7, 13, 8, 26, md); c.rect(7, 13, 7, 26, lt); c.rect(9, 13, 9, 26, dk)
    c.rect(6, 18, 9, 18, lt); c.rect(6, 19, 10, 19, dk)
    # plinth: oval top, then its side
    c.rect(5, 26, 10, 26, lt); c.rect(4, 27, 11, 27, md); c.rect(4, 27, 6, 27, lt)
    c.rect(4, 28, 11, 29, md); c.rect(4, 28, 4, 29, lt); c.rect(10, 28, 11, 29, dk)
    c.rect(5, 30, 11, 30, ink)
    c.store([["lamp_head"], ["lamp_post"]])


# ------------------------------------------------------------------ feeder
def feeder():
    ink, wd, wm, wl = 2, 3, 4, 5
    for name, berries in (("feeder_top", None), ("feeder_top_full", (11, 12, 13, 14))):
        c = Canvas(1, 2, P12)
        # pitched roof seen from above: the back slope in shade, the ridge, the front slope lit with shingle rows
        c.rect(2, 1, 13, 1, wd); c.rect(1, 2, 14, 3, wm); c.rect(1, 2, 1, 3, wl)
        c.rect(0, 4, 15, 4, wl)                                         # ridge
        c.rect(0, 5, 15, 9, wl)
        c.rect(0, 6, 15, 6, wm); c.rect(0, 8, 15, 8, wm)                # shingle rows
        for x in (3, 7, 11):
            c.put(x, 5, wm); c.put(x + 2, 7, wm); c.put(x, 9, wm)
        c.rect(14, 5, 15, 9, wm)
        c.rect(0, 10, 15, 10, wd); c.rect(1, 11, 14, 11, ink)          # eave edge, its shadow under
        c.rect(2, 12, 2, 12, wd); c.rect(13, 12, 13, 12, wd)            # roof posts behind the tray
        # the tray: lit rim, the inside, then its front
        c.rect(1, 13, 14, 13, wl); c.rect(1, 13, 1, 17, wl); c.rect(14, 13, 14, 17, wm)
        c.rect(2, 14, 13, 16, wd); c.rect(2, 17, 13, 17, wl)
        if berries:
            for i, (x, y) in enumerate(((2, 14), (5, 15), (8, 14), (11, 15), (6, 14),
                                        (10, 14), (3, 16), (9, 16))):
                b = berries[i % len(berries)]
                c.rect(x, y, x + 1, y + 1, b); c.put(x, y, 15)
            c.rect(2, 17, 13, 17, wl)
        c.rect(1, 18, 14, 19, wm); c.rect(1, 18, 1, 19, wl); c.rect(14, 18, 14, 19, wd)
        c.rect(1, 20, 14, 20, ink)
        # post: lit-left cylinder; a cross foot seen from above
        c.rect(7, 21, 8, 27, wm); c.rect(7, 21, 7, 27, wl); c.rect(9, 21, 9, 27, wd)
        c.rect(3, 27, 12, 27, wl); c.rect(5, 26, 6, 26, wl); c.rect(9, 26, 10, 26, wm)
        c.rect(3, 28, 12, 28, wm); c.rect(11, 27, 12, 28, wd); c.rect(4, 29, 12, 29, ink)
        c.store([[name], ["feeder_post" if berries is None else None]])


# ------------------------------------------------------------------ bridges
def bridges():
    ink, wd, wm, wl, rope = 2, 3, 4, 5, 6

    def deck_ew(c):
        for x in range(16):                                             # boards running N-S, seen from above
            k = x % 3
            c.rect(x, 9, x, 13, (wl, wm, wd)[k])
        c.rect(0, 9, 15, 9, wm)                                         # the back edge, in the rail's shade
        c.rect(0, 14, 15, 14, wm); c.rect(0, 15, 15, 15, wd)            # the deck's front edge

    # E-W span: back rail above the deck, hangers down to it, front rail crossing it, hangers to the front edge
    c = Canvas(1, 2, P12)
    deck_ew(c)
    c.rect(0, 3, 15, 3, rope); c.rect(0, 4, 15, 4, wd)
    for x in (1, 5, 9, 13):
        c.rect(x, 5, x, 8, wd)
    c.rect(0, 8, 15, 8, rope)
    for x in (3, 7, 11, 15):
        c.rect(x, 9, x, 13, ink)
    c.rect(0, 16, 15, 16, wd); c.rect(0, 17, 15, 17, ink)                # underside, hanging below
    for x in (3, 7, 11, 15):
        c.put(x, 18, wd)
    c.store([["bridge_ew"], ["bridge_ew_below"]])

    # N-S span: boards running E-W, a rail each side with ties to the deck
    c = Canvas(1, 1, P12)
    for y in range(16):
        c.rect(4, y, 11, y, (wl, wm, wd)[y % 3])
    c.rect(4, 0, 4, 15, wl); c.rect(11, 0, 11, 15, wd)
    c.rect(2, 0, 2, 15, rope); c.rect(1, 0, 1, 15, wd)
    c.rect(13, 0, 13, 15, rope); c.rect(14, 0, 14, 15, ink)
    for y in (1, 5, 9, 13):
        c.put(3, y, wd); c.put(12, y, wd)
    c.store([["bridge_ns"]])

    # landings on the summit: the same deck, with two cylinder posts set in stones at the outer end
    for name, east in (("bridge_land_w", False), ("bridge_land_e", True)):
        c = Canvas(1, 1, P12)
        X = (lambda x: 15 - x) if east else (lambda x: x)

        def r(x0, y0, x1, y1, col):
            a, b_ = sorted((X(x0), X(x1)))
            c.rect(a, y0, b_, y1, col)
        for x in range(5, 16):
            r(x, 9, x, 13, (wl, wm, wd)[x % 3])
        r(5, 8, 15, 8, wl); r(5, 14, 15, 14, wm); r(5, 15, 15, 15, wd); r(4, 8, 4, 15, ink)
        for (sx, sy) in ((0, 8), (4, 7), (0, 15), (4, 14)):              # stones round each post's foot
            r(sx, sy, sx + 1, sy, wd); r(sx, sy, sx, sy, wl)
        for top in (0, 6):                                              # back post, front post
            r(1, top, 3, top, rope); r(1, top + 1, 3, top + 1, wl)       # cap seen from above
            r(1, top + 2, 1, top + 8, wl); r(2, top + 2, 2, top + 8, wm); r(3, top + 2, 3, top + 8, wd)
            r(1, top + 3, 3, top + 3, rope)                             # the rope lashed round it
        # rails from the post tops out to the span's rails (back y 3, front y 8)
        for x in range(4, 16):
            c.put(X(x), 2 + (x - 4) // 8, rope)
            c.put(X(x), 7 + (x - 4) // 12, rope)
        for x in (9, 13):
            r(x, 4, x, 7, wd)
        c.store([[name]])


# ------------------------------------------------------------------ parked tram
def tram():
    ink, dk, md, lt, glass, glass2, cream, KT, KM, KD, AD = 1, 2, 3, 4, 5, 6, 13, 10, 11, 12, 7
    W = 80
    c = Canvas(5, 2, P11)
    # wheels first: the skirt covers their tops
    for x in (6, 24, 54, 70):
        c.rect(x, 25, x + 5, 29, ink); c.rect(x + 2, 26, x + 3, 27, KD)
    c.rect(4, 30, W - 3, 30, AD); c.rect(3, 29, 5, 29, AD)              # shadow on the asphalt
    # the canopy roof seen from above: chamfered ends, lit left and back, ribs across
    for y in range(1, 10):
        cut = max(0, 3 - y) if y < 3 else 0
        c.rect(2 + cut, y, W - 3 - cut, y, cream)
    c.rect(4, 1, W - 5, 1, KT); c.rect(2, 2, 2, 9, KT); c.rect(3, 2, 3, 2, KT)
    for x in range(14, W - 6, 12):
        c.rect(x, 2, x, 9, KM)
    c.rect(W - 3, 3, W - 3, 9, KM)
    c.rect(2, 10, W - 3, 10, KM); c.rect(2, 11, W - 3, 11, KD)          # the roof's front edge, its shadow
    # under the roof: the far side's dark, its bench backs and seats, the posts nearest us
    c.rect(16, 12, W - 3, 21, dk)
    for x in range(18, W - 5, 12):
        c.rect(x, 14, x + 8, 15, KM); c.rect(x, 16, x + 8, 16, KD)      # bench back
        c.rect(x, 18, x + 8, 19, KT); c.rect(x, 20, x + 8, 20, KM)      # seat top, lit
    for x in range(16, W - 2, 12):
        c.rect(x, 12, x + 1, 22, md); c.rect(x, 12, x, 22, lt)
    # the cab at the west end: windscreen, door line, headlamp
    c.rect(2, 12, 15, 22, md); c.rect(2, 12, 15, 12, lt); c.rect(2, 12, 2, 22, lt); c.rect(15, 12, 15, 22, dk)
    c.rect(4, 14, 13, 18, glass); c.rect(10, 14, 13, 18, glass2); c.rect(4, 19, 13, 19, dk)
    c.rect(1, 20, 2, 21, glass)
    # skirt: lit top, body, dark foot
    c.rect(2, 22, W - 3, 22, lt); c.rect(2, 23, W - 3, 25, md); c.rect(2, 26, W - 3, 26, dk)
    c.rect(W - 3, 12, W - 3, 26, dk)
    c.store([["tram_%d_%d" % (x, y) for x in range(5)] for y in range(2)])


def build():
    """V1 first (for anything V2 doesn't redraw), then V2 over it"""
    art.build()
    road(); lamp(); feeder(); bridges(); tram()


def chosen():
    """the owner's picks (2026-12-25): V2 road, lamp, feeder and tram; V1 swaying bridges and their landings"""
    art.build()
    road(); lamp(); feeder(); tram()
