"""Inside Matt's ship, the second pass (W7). Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/ship_in2.py

Sheet 22b: the owner picked B, worn (25 December 2026). The new pieces from sheet 22 get their perspective, colour and shading pass, and
are shown V1 beside V2: the chart with five places ringed, a water tank, an empty cage (now big enough for a Pokemon, its top seen and its
back bars set back), and the top of the passage's cabin block. That top is plain white in the S.S. Tidal (one tile, 0x219, as in vanilla
Emerald), which on a rusty ship reads as a hole, so the copy gets steel plates and pipes. Then the worn rooms with the V2 pieces in them."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401    points kit's sheets at this folder
import kit  # noqa: E402
import depth  # noqa: E402
from depth import Stage, chamfer  # noqa: E402
from ship_out import Art, WHITE, PALE, PALE2, SKY, NAVY, RUST, GREY, RED, RED2, BLUE, SAND  # noqa: E402
import ship_in as v1  # noqa: E402
from PIL import Image  # noqa: E402


# ------------------------------------------------------------------ V2 pieces
def chart():
    """the chart, lying on the table: lit from the top left, its far right corner curling up, its shadow on the table, a pencil and
    dividers on it. Sea, land, the coast in ink, five rings in red with a lighter inner edge"""
    a = Art(30, 22)
    land_line = [6, 5, 5, 6, 7, 7, 6, 8, 9, 9, 8, 8, 10, 11, 11, 10, 10, 12, 13, 13, 12, 12, 13, 14, 15, 15, 14]
    for y in range(1, 19):
        for x in range(1, 28):
            if x > 24 and y < 4 and x - 24 > y:
                continue                                                # the curled corner shows the table
            ly = land_line[x - 1]
            if y < ly:
                c = SAND[0] if (x * 3 + y) % 13 else SAND[1]          # the land, above the coast
            elif y == ly:
                c = NAVY[2]                                             # the coast in ink
            else:
                c = PALE2 if y < ly + 2 else SKY if (y + x) % 9 else PALE2
            a.put(x, y, c)
    for x in range(25, 28):                                             # the curl's underside, a step darker
        a.put(x, 4 - (x - 25), GREY[1])
    for x in range(1, 28):                                              # the edge: lit top and left, dark right and bottom
        if a.px[1][x]:
            a.put(x, 1, WHITE)
    for y in range(1, 19):
        a.put(1, y, WHITE)
        a.put(28, y + 1, GREY[3]) if y > 3 else None
    for x in range(2, 29):
        a.put(x, 19, GREY[3])
    for x in range(3, 30):                                              # the shadow on the table, right and below
        a.put(x, 20, (98, 65, 82))
    for y in range(5, 21):
        a.put(29, y, (98, 65, 82))
    for cx, cy in ((5, 8), (11, 11), (16, 12), (21, 15), (25, 17)):     # five places ringed in red
        for dx, dy in ((-1, -2), (0, -2), (1, -2), (-2, -1), (2, -1), (-2, 0), (2, 0), (-2, 1), (2, 1), (-1, 2), (0, 2), (1, 2)):
            a.put(cx + dx, cy + dy, RED if dy > -2 and dx > -2 else RED2)
    for k in range(9):                                                  # a pencil across the corner, lit along its top
        a.put(18 + k, 4 + k // 3, SAND[1])
        a.put(18 + k, 5 + k // 3, RUST[3])
    a.put(17, 4, PALE)
    for k in range(6):                                                  # the dividers, two legs
        a.put(7 + k // 2, 13 + k, GREY[3])
        a.put(9 + k // 3, 13 + k, GREY[2])
    return a.image()


def tank():
    """V2: the same drum, outlined in its own deep navy, a manhole on top with its bolts, a ladder up the left, a red handwheel at the foot,
    rust under the top seam, the sight glass set into the shell with a lit frame, and its shadow on the floor"""
    a = Art(44, 64)
    st = Stage(a, 54)
    steel = [PALE2, GREY[1], GREY[2], GREY[3], NAVY[1], NAVY[2]]

    def paint(x, y, z, i):
        if 19 <= x <= 21 and 5 <= z <= 32 and y >= 15:
            if x == 19:
                return PALE                                             # the glass's lit edge
            return BLUE[1] if z < 28 else PALE2                        # the water inside, nearly full
        if 18 <= x <= 22 and z in (4, 33) and y >= 14:
            return GREY[0]                                              # the glass's frame
        if z in (8, 9) and i >= 1 or z in (26, 27) and i >= 1:
            return NAVY[2] if i < 4 else NAVY[3]                       # the bands
        if z in (30, 31, 32) and i >= 2 and (x * 7) % 5 == 0:
            return RUST[3]                                              # rust under the top seam
        return None
    depth.turned(st, 22, 10, [16.5] * 34 + [15.5, 13, 8], 0, steel, paint=paint, squash=.62)
    for x in range(18, 27):                                             # the manhole on top: a raised oval with bolts round it
        for y in range(6, 12):
            if ((x + .5 - 22.5) / 4.5) ** 2 + ((y + .5 - 9) / 3) ** 2 <= 1:
                st.dot(x, y, 38, PALE if x < 21 else GREY[2])
                st.dot(x, y, 37, NAVY[2])
    for ang in range(0, 360, 45):
        import math
        st.dot(int(22.5 + 6 * math.cos(math.radians(ang))), int(9 + 4 * math.sin(math.radians(ang))), 38, NAVY[2])
    for z in range(2, 36, 3):                                           # the ladder up the left side, set off the shell
        for x in range(6, 10):
            st.dot(x + 2, 22, z, GREY[0] if x < 8 else GREY[2])
    for z in range(2, 37):
        st.dot(7, 22, z, PALE)
        st.dot(12, 22, z, GREY[3])
    for x in range(28, 35):                                             # the handwheel at the foot, red, on its spindle
        for z in range(3, 10):
            if 2 <= ((x - 31) ** 2 + (z - 6) ** 2) ** .5 <= 3.2:
                st.dot(x, 23, z, RED2 if z > 6 else RED)
    st.dot(31, 23, 6, NAVY[2])
    depth.sel_out(a, {c: NAVY[3] for c in steel + [BLUE[1], PALE2, RUST[3], GREY[0]]}, {c: c for c in steel})
    im = a.image()
    out = Image.new("RGBA", im.size)
    sh = Image.new("RGBA", im.size)                                     # the floor shadow, to the right and below
    for y in range(im.height):
        for x in range(im.width):
            if im.getpixel((x, y))[3] and y > 40:
                for dx, dy in ((3, 2),):
                    if x + dx < im.width and y + dy < im.height:
                        sh.putpixel((x + dx, y + dy), (0, 0, 0, 90))
    out.alpha_composite(sh)
    out.alpha_composite(im)
    return out


def cage():
    """V2: big enough for a Pokemon. A steel tray, bars up the back, sides and front, a frame and grid over the top. The back bars are
    drawn first and a step darker, so they sit behind; the front bars are lit. Its door stands open, and it's empty"""
    a = Art(28, 40)
    st = Stage(a, 36)
    x0, x1, y0, y1, h = 2, 25, 2, 15, 22                                # plan 24 x 14 px, 22 high: two squares tall on the floor
    st.block(chamfer(x0, x1, y0, y1, 0), 0, 3, lambda x, y: GREY[2], lambda x, z, f: NAVY[2] if f == "r" else GREY[3])   # the tray
    for x in range(x0, x1 + 1, 3):                                      # back bars
        for z in range(3, h):
            st.dot(x, y0, z, NAVY[1])
    for y in range(y0, y1 + 1, 3):                                      # side bars
        for z in range(3, h):
            st.dot(x0, y, z, GREY[2])
            st.dot(x1, y, z, NAVY[1])
    for x in range(x0, x1 + 1):                                         # the top frame and its grid, seen from above
        for y in range(y0, y1 + 1):
            if x in (x0, x1) or y in (y0, y1) or (x - x0) % 6 == 0:
                st.dot(x, y, h, GREY[0] if y < y1 else GREY[1])
    for x in range(x0, x1 + 1):
        st.dot(x, y1, h - 1, GREY[3])                                   # the frame's front edge
    door = range(x0 + 9, x0 + 17)
    for x in range(x0, x1 + 1, 3):                                      # front bars, lit, except where the door stands open
        if x in door:
            continue
        for z in range(3, h - 1):
            st.dot(x, y1, z, GREY[0] if x < x1 - 2 else GREY[2])
    for k, x in enumerate(range(x0 + 9, x0 + 17, 3)):                   # the open door, swung out towards the camera on the right
        for z in range(4, h - 2):
            st.dot(x0 + 17 + k, y1 + 2 + k * 2, z, GREY[1])
    for x in range(x0 + 17, x0 + 25):
        st.dot(x, y1 + 2 + (x - x0 - 17) // 2 * 2 // 2, h - 2, GREY[0])
        st.dot(x, y1 + 2 + (x - x0 - 17) // 2 * 2 // 2, 4, GREY[2])
    return a.image()


def cabin_top(w, h, worn_v2=True):
    """the top of the cabin block in the passage: steel plates with seams every 16 px; in V2 also two pipes along it with their shadow,
    brackets, and a pair of vents, lit from the top left"""
    a = Art(w, h)
    for y in range(h):
        for x in range(w):
            c = GREY[1]
            if x % 32 == 0 or y % 16 == 0:
                c = GREY[3]                                             # the seams
            elif x % 32 == 1 or y % 16 == 1:
                c = GREY[0]                                             # their lit side
            elif (x % 32, y % 16) in ((4, 4), (28, 4), (4, 12), (28, 12)):
                c = GREY[3]                                             # rivets
            a.put(x, y, c)
    if worn_v2:
        for py in (20, 27):                                             # two pipes along it, lit on top, shadow below
            for x in range(w):
                a.put(x, py, PALE2)
                a.put(x, py + 1, GREY[2])
                a.put(x, py + 2, GREY[3])
                a.put(x, py + 3, NAVY[2])
                a.put(x, py + 4, (131, 131, 139) if a.px[py + 4][x] != GREY[3] else NAVY[3])
            for x in range(8, w, 32):                                   # brackets
                for k in range(-1, 5):
                    a.put(x, py + k, NAVY[2])
                    a.put(x + 1, py + k, NAVY[3])
        for vx in (40, w - 56):                                         # two vents: a box, its grille seen from above, its shadow
            for y in range(40, 52):
                for x in range(vx, vx + 16):
                    edge = x in (vx, vx + 15) or y in (40, 51)
                    a.put(x, y, NAVY[2] if edge and (x == vx + 15 or y == 51) else PALE2 if edge else GREY[3] if (y - 40) % 3 == 0 else GREY[2])
            for x in range(vx + 1, vx + 18):
                a.put(x, 52, NAVY[3])
            for y in range(41, 53):
                a.put(vx + 16, y, NAVY[3])
        for x in range(0, w, 64):                                       # rust runs from the seams
            for k in range(6):
                a.put(x + 33, 1 + k, RUST[3] if k < 4 else RUST[2])
    return a.image()


# ------------------------------------------------------------------ the rooms, worn, with the V2 pieces
def passage():
    im = v1.render("LAYOUT_SS_TIDAL_CORRIDOR")
    v1.worn(im)
    im.alpha_composite(cabin_top(11 * 16, 4 * 16), (3 * 16 + 8, 4 * 16))         # the cabin block's top, x 3.5 to 14.5, y 4 to 7
    v1.people(im, [("team_aqua/aqua_member_m", 6, 10, "up"), ("team_aqua/aqua_member_f", 12, 11, "left"),
                   ("team_aqua/aqua_member_m", 16, 5, "down"), ("brendan/walking", 16, 3, "down")])
    return im


def cabin():
    im = v1.render("LAYOUT_SS_TIDAL_ROOMS", 9, 9, 9, 9)
    v1.worn(im)
    im.alpha_composite(chart(), (2 * 16 + 1, 3 * 16))
    v1.people(im, [("team_aqua/aqua_member_f", 5, 5, "left"), ("brendan/walking", 5, 7, "up")])
    return im


def hold():
    im = v1.render("LAYOUT_SS_TIDAL_LOWER_DECK")
    v1.worn(im)
    floor = v1.worn(v1.render("LAYOUT_SS_TIDAL_LOWER_DECK", 14, 9, 1, 1))
    for x in range(1, 8):
        for y in range(5, 9):
            im.alpha_composite(floor, (x * 16, y * 16))
    for i in range(3):
        im.alpha_composite(tank(), (12 + 36 * i, 5 * 16 - 10))
    for x in range(10, 14):
        for y in (9, 10):
            im.alpha_composite(floor, (x * 16, y * 16))
    for i in range(2):
        im.alpha_composite(cage(), (10 * 16 + i * 30 - 2, 9 * 16 - 8))
    v1.people(im, [("team_aqua/aqua_member_m", 8, 9, "right"), ("brendan/walking", 14, 3, "down")])
    return im


def main():
    def pair(a, b, gap=10):
        im = Image.new("RGBA", (a.width + b.width + gap, max(a.height, b.height)))
        im.alpha_composite(a, (0, im.height - a.height))
        im.alpha_composite(b, (a.width + gap, im.height - b.height))
        return im
    you = kit.person("brendan/walking", "down")
    scale_cage = Image.new("RGBA", (64, 44))
    scale_cage.alpha_composite(cage(), (0, 4))
    scale_cage.alpha_composite(you, (34, 44 - you.height))
    top_v1 = cabin_top(96, 64, False)
    top_v2 = cabin_top(96, 64, True)
    cells = [("Chart: V1 | V2", pair(v1.chart(), chart())),
             ("Water tank: V1 | V2", pair(v1.tank(), tank())),
             ("Cage: V1 | V2, and V2 beside the player", pair(pair(v1.cage(), cage()), scale_cage)),
             ("Top of the cabin block: Tidal | V1 | V2", pair(pair(v1.worn(v1.render("LAYOUT_SS_TIDAL_CORRIDOR", 5, 4, 6, 4)), top_v1), top_v2)),
             ("B worn, with V2: the passage", passage()),
             ("B worn, with V2: the chart", cabin()),
             ("B worn, with V2: the hold", hold())]
    kit.sheet("22b_ship_inside_v2.png", "W7: inside Matt's ship, worn (B, the owner's pick), the new pieces' second pass", cells, scale=2, cols=4,
              notes=("V2 is the perspective, colour and shading pass: outlines in each piece's own deep tone, lit from the top left, shadows on the floor.",
                     "The cage is now two squares tall, big enough for a Pokemon, its back bars set behind the front ones, its door open and nothing in it.",
                     "The passage's middle is the top of the block of cabins: plain white in the S.S. Tidal (vanilla), so the worn copy gets plates and pipes."))


if __name__ == "__main__":
    main()
