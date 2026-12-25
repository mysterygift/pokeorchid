"""Inside Matt's ship (W7, docs/orchid/water_plant.md "On board"). Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/ship_in.py

Sheet 22: the passage and cabins, and the hold, from the S.S. Tidal's own rooms (gTileset_InsideShip), which stay as they are,
because they are Tycoon Choi's ship: the new maps are copies. Two ways: as the S.S. Tidal, and worn, where only the palettes change
(rust for the carpet, grey steel for the lilac), so it costs no tiles. The new pieces are a first pass: the chart with five places
ringed in red, the hold's water tanks, and its empty cages. The bridge and the foredeck wait for the ship's look (sheet 20)."""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401    points kit's sheets at this folder
import kit  # noqa: E402
import depth  # noqa: E402
from depth import Stage, chamfer  # noqa: E402
from ship_out import Art, PALE, PALE2, SKY, NAVY, RUST, GREY, RED, BLUE, WHITE  # noqa: E402
from PIL import Image  # noqa: E402

LAYOUTS = {l["id"]: l for l in json.load(open(kit.ROOT + "/data/layouts/layouts.json"))["layouts"] if "id" in l}


def cells(lid):
    l = LAYOUTS[lid]
    d = open(kit.ROOT + "/" + l["blockdata_filepath"], "rb").read()
    v = struct.unpack("<%dH" % (len(d) // 2), d)
    return l["width"], l["height"], [x & 1023 for x in v]


def render(lid, x0=0, y0=0, w=None, h=None):
    W, H, v = cells(lid)
    w, h = w or W - x0, h or H - y0
    pr = kit.tsio.Pair("primary/general", "secondary/inside_ship")
    im = Image.new("RGBA", (w * 16, h * 16), (0, 0, 0, 255))
    for y in range(h):
        for x in range(w):
            pr.render_meta(im, v[(y0 + y) * W + x0 + x], x * 16, y * 16)
    return im


def lum(c):
    return .3 * c[0] + .59 * c[1] + .11 * c[2]


def worn(im):
    """the same tiles in new colours: lilac walls and floors to grey steel, orange carpet to rust. Palettes only"""
    steel = [PALE, GREY[0], GREY[1], GREY[2], GREY[3], NAVY[1], NAVY[2], NAVY[3]]
    rust = [RUST[0], RUST[1], RUST[2], RUST[3], RUST[4]]
    memo = {}

    def to(c):
        if c in memo:
            return memo[c]
        r, g, b = c
        if b > g + 12 and r > g - 8 and b >= r:                      # lilac and violet
            ramp = steel
        elif r > g + 30 and g > b - 10 and r - b > 50:               # orange, red, peach
            ramp = rust
        else:
            memo[c] = c
            return c
        memo[c] = min(ramp, key=lambda k: abs(lum(k) - lum(c)))
        return memo[c]
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            r, g, b, a = px[x, y]
            if a:
                px[x, y] = to((r, g, b)) + (a,)
    return im


# ------------------------------------------------------------------ the new pieces, first pass
def chart():
    """a sea chart laid on the cabin's table: a coast that isn't Tosa's, five places ringed in red"""
    a = Art(28, 20)
    for y in range(1, 19):
        for x in range(1, 27):
            a.put(x, y, PALE if (x + y) % 11 else PALE2)
    for x in range(1, 27):
        a.put(x, 19, GREY[2])
    for y in range(1, 20):
        a.put(27, y, GREY[2])
    coast = [(2, 6), (5, 5), (8, 7), (11, 6), (13, 9), (16, 8), (19, 10), (22, 9), (25, 11)]
    for (x0, y0), (x1, y1) in zip(coast, coast[1:]):
        for k in range(x1 - x0 + 1):
            y = y0 + (y1 - y0) * k // max(1, x1 - x0)
            a.put(x0 + k, y, NAVY[2])
            for j in range(y + 1, 19):
                if a.px[j][x0 + k] in (PALE, PALE2):
                    a.put(x0 + k, j, SKY if j < y + 3 else PALE2 if (j + x0 + k) % 3 else SKY)
    for cx, cy in ((4, 3), (10, 4), (15, 6), (20, 7), (24, 15)):     # the five rings
        for dx, dy in ((-1, -1), (0, -1), (1, -1), (-1, 0), (1, 0), (-1, 1), (0, 1), (1, 1)):
            a.put(cx + dx, cy + dy, RED)
    return a.image()


def tank():
    """a water tank in the hold, 2 x 2 squares: a steel drum seen from above and in front, its sight glass showing the water"""
    a = Art(40, 60)
    st = Stage(a, 50)
    steel = [PALE2, GREY[1], GREY[2], GREY[3], NAVY[1], NAVY[2]]

    def paint(x, y, z, i):
        if 17 <= x <= 19 and 5 <= z <= 32 and y >= 14:
            return BLUE[1] if z < 27 else PALE                       # the sight glass: full nearly to the top
        if z in (8, 9, 26, 27) and i >= 1:
            return NAVY[2] if i < 4 else NAVY[3]                       # its bands
        return None
    depth.turned(st, 20, 10, [16.5] * 34 + [15.5, 13, 8], 0, steel, paint=paint, squash=.62)
    return a.image()


def cage():
    """an empty cage, one square: bars round it and over the top, the floor showing through"""
    a = Art(16, 32)
    st = Stage(a, 28)

    def side(x, z, face):
        if z in (0, 1, 13) or x % 3 == 0:
            return NAVY[2] if face == "r" or z in (0, 1) else GREY[3]
        return None

    def top(x, y):
        return GREY[1] if x % 3 == 0 or y in (1, 9) or x in (1, 14) else None
    st.block(chamfer(1, 14, 1, 9, 0), 0, 14, top, side)
    return a.image()


def put(im, piece, x, y):
    im.alpha_composite(piece, (x, y))


def people(im, ps):
    for n, x, y, f in sorted(ps, key=lambda p: p[2]):
        p = kit.person(n, f)
        im.alpha_composite(p, (x * 16, y * 16 - (p.height - 16)))


def passage(look):
    im = render("LAYOUT_SS_TIDAL_CORRIDOR")
    if look == "worn":
        worn(im)
    people(im, [("team_aqua/aqua_member_m", 6, 10, "up"), ("team_aqua/aqua_member_f", 12, 11, "left"),
                ("team_aqua/aqua_member_m", 16, 5, "down"), ("brendan/walking", 16, 3, "down")])
    return im


def cabin(look):
    im = render("LAYOUT_SS_TIDAL_ROOMS", 9, 9, 9, 9)
    if look == "worn":
        worn(im)
    put(im, chart(), 2 * 16 + 2, 3 * 16 + 2)                         # on the table, (11, 12) of the Tidal's rooms
    people(im, [("team_aqua/aqua_member_f", 5, 5, "left"), ("brendan/walking", 5, 7, "up")])
    return im


def hold(look):
    im = render("LAYOUT_SS_TIDAL_LOWER_DECK")
    if look == "worn":
        worn(im)
    floor = render("LAYOUT_SS_TIDAL_LOWER_DECK", 14, 9, 1, 1)         # a plain square of the hold's floor
    if look == "worn":
        worn(floor)
    for x in range(1, 7):                                             # two crate stacks lifted out, for the tanks
        for y in range(5, 9):
            im.alpha_composite(floor, (x * 16, y * 16))
    for i in range(3):
        put(im, tank(), 16 + 34 * i - 2, 5 * 16 - 4)
    for x in (11, 12, 13):                                            # empty cages along the far crates
        im.alpha_composite(floor, (x * 16, 10 * 16))
        put(im, cage(), x * 16, 10 * 16 - 16)
    people(im, [("team_aqua/aqua_member_m", 9, 9, "left"), ("brendan/walking", 14, 3, "down")])
    return im


def main():
    cells_ = []
    for look in ("as", "worn"):
        tag = "A  as the S.S. Tidal" if look == "as" else "B  worn"
        cells_ += [(tag + ": the passage", passage(look)), (tag + ": the chart", cabin(look)), (tag + ": the hold", hold(look))]
    pieces = Image.new("RGBA", (104, 64), (0, 0, 0, 0))
    pieces.alpha_composite(chart(), (0, 30))
    pieces.alpha_composite(tank(), (34, 0))
    pieces.alpha_composite(cage(), (82, 28))
    cells_.append(("New pieces, first pass: the chart, a water tank, a cage", pieces))
    kit.sheet("22_ship_inside.png", "W7: inside Matt's ship, the passage, cabins and hold", cells_, scale=2, cols=3,
              notes=("The S.S. Tidal's rooms, copied (they are Tycoon Choi's ship, so the originals stay as they are). B (worn) changes only the palettes: rust and grey steel.",
                     "New: the chart with five places ringed, water tanks with their sight glass full, empty cages. First pass, then a perspective pass.",
                     "The bridge and the foredeck in the rain come next, once the ship's look on sheet 20 is picked."))


if __name__ == "__main__":
    main()
