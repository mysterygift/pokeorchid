"""Matt's ship: the bridge, the canteen and the hold's ladder (W7, docs/orchid/water_plant_w7.md, part 2, parts 3, 7 and 8). Mockups only.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/ship_bridge.py

Sheet 28. The rooms are the S.S. Tidal's own cells, worn (B, picked). New pieces, each V1 beside V2: the bridge's windows onto the rain,
its consoles, the wheel on its pedestal, the radar, and the ladder (the hold's way up, also used in Unit 3). The canteen is all borrowed:
the S.S. Tidal's tables, chairs and long table (the serving counter), and the game's cook."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401
import kit  # noqa: E402
import depth  # noqa: E402
from depth import Stage, chamfer  # noqa: E402
from ship_out import Art, WHITE, PALE, PALE2, NAVY, RUST, GREY, RED, RED2, BLUE, SAND  # noqa: E402
import ship_in  # noqa: E402
from PIL import Image, ImageDraw  # noqa: E402

SHADE = (0, 0, 0, 70)                     # a shadow, in a mockup; in the game, each surface's own darker colour


# ------------------------------------------------------------------ the ladder
def ladder(n, v2=True):
    """a steel ladder n squares tall, against a wall: two rails, a rung every 4 px. V2: the rails lit left and dark right, the rungs seen
    a little from above (a lit top, a dark underside), brackets to the wall every square, and its shadow on the wall"""
    w, h = 16, n * 16
    im = Image.new("RGBA", (w + 2, h + 2))
    px = im.load()
    rails = (2, 12)
    if not v2:
        for y in range(h):
            for x in rails:
                px[x, y] = GREY[1] + (255,)
        for y in range(2, h, 4):
            for x in range(3, 12):
                px[x, y] = GREY[1] + (255,)
        return im
    for y in range(h):                                                 # shadows first, right and down of everything
        for x in rails:
            px[x + 2, y + 1] = SHADE
    for y in range(2, h, 4):
        for x in range(4, 12):
            px[x + 1, y + 2] = SHADE
    for y in range(2, h, 4):                                           # rungs
        for x in range(4, 12):
            px[x, y] = PALE + (255,)
            px[x, y + 1] = GREY[2] + (255,)
    for y in range(h):                                                 # rails: outline left, lit, dark
        for x in rails:
            px[x - 1, y] = NAVY[1] + (255,)
            px[x, y] = (WHITE if y < 2 else GREY[0]) + (255,)
            px[x + 1, y] = GREY[2] + (255,)
    for y in range(8, h, 16):                                          # brackets
        for x in rails:
            px[x - 1, y], px[x + 2, y] = GREY[3] + (255,), GREY[3] + (255,)
            px[x - 1, y + 1], px[x + 2, y + 1] = NAVY[2] + (255,), NAVY[2] + (255,)
    return im


# ------------------------------------------------------------------ the bridge's windows
def windows(n, v2=True):
    """n squares of the bridge's front windows, 2 squares tall: outside, the sea and the rain. V2: a lit frame and mullions, the sill's
    top seen from above, grey sky over a darker sea with a few whitecaps, rain running down, a glint on each pane, and one clear-view
    screen (the round spinning window ships have) where the rain doesn't settle"""
    W, H = n * 16, 32
    im = Image.new("RGBA", (W, H))
    d = ImageDraw.Draw(im)
    if not v2:
        d.rectangle((0, 0, W - 1, H - 1), fill=PALE)
        d.rectangle((2, 2, W - 3, 24), fill=NAVY[2])
        for x in range(0, W, 32):
            d.rectangle((x, 0, x + 1, 24), fill=PALE)
        return im
    d.rectangle((0, 0, W - 1, 2), fill=WHITE)                          # the frame's lit top
    d.rectangle((0, 3, W - 1, 24), fill=GREY[2])                       # sky
    d.rectangle((0, 14, W - 1, 24), fill=NAVY[1])                      # the sea
    d.line((0, 14, W - 1, 14), fill=GREY[3])                           # horizon
    px = im.load()
    for x in range(W):
        for y in range(3, 25):
            k = (x * 7 + y * 3) % 16
            if y >= 15 and (x * 5 + y * 11) % 23 == 0:
                px[x, y] = PALE2 + (255,)                              # whitecaps
    for x in range(0, W, 7):                                           # rain, running down the glass in short streaks
        y0 = 4 + (x * 13) % 15
        for k in range(4):
            if y0 + k < 25 and x - k // 2 >= 0:
                px[x - k // 2, y0 + k] = (PALE2 if k < 3 else GREY[0]) + (255,)
    cx, cy = W // 2 + 16, 13                                           # the clear-view screen
    for x in range(W):
        for y in range(3, 25):
            r2 = (x - cx) ** 2 + (y - cy) ** 2
            if r2 <= 64:
                px[x, y] = (GREY[1] if y < 14 else NAVY[0]) + (255,) if y != 14 else GREY[3] + (255,)
            elif r2 <= 90:
                px[x, y] = GREY[3] + (255,)
    for x0 in range(0, W, 32):                                         # glints, then mullions
        for k in range(5):
            if 0 <= x0 + 6 + k < W:
                px[x0 + 6 + k, 4 + k] = WHITE + (255,)
                px[x0 + 8 + k, 4 + k] = PALE + (255,)
        for x in (x0, x0 + 1, x0 + 2):
            if x < W:
                for y in range(0, 25):
                    px[x, y] = (WHITE if x == x0 else PALE if x == x0 + 1 else GREY[1]) + (255,)
    d.rectangle((0, 25, W - 1, 28), fill=PALE)                         # the sill's top, from above
    d.line((0, 25, W - 1, 25), fill=WHITE)
    d.rectangle((0, 29, W - 1, 30), fill=GREY[1])                      # its front
    d.line((0, 31, W - 1, 31), fill=NAVY[2])
    return im


# ------------------------------------------------------------------ solids on the bridge's floor
def solid(w, h, draw_fn, ground):
    a = Art(w, h)
    st = Stage(a, ground)
    draw_fn(st)
    return a


def console(n, v2=True):
    """a console n squares long, under the windows: a sloping panel of screens and buttons. V1: a box seen front on"""
    W = n * 16
    if not v2:
        im = Image.new("RGBA", (W, 24))
        d = ImageDraw.Draw(im)
        d.rectangle((0, 4, W - 1, 23), fill=GREY[1])
        for x in range(4, W - 12, 20):
            d.rectangle((x, 8, x + 11, 14), fill=BLUE[1])
        return im

    def go(st):
        def top(x, y):
            j = (x - 3) % 20
            if 2 <= y <= 7 and 1 <= j <= 12:
                if y in (2, 7) or j in (1, 12):
                    return NAVY[3]                                     # the screen's frame
                return BLUE[0] if (y + j) % 9 else WHITE               # a screen, with its lines
            if y == 9 and j in (3, 6, 9):
                return RED if j == 3 else SAND[0] if j == 6 else (115, 205, 115)
            if y == 0 or x < 2:
                return PALE
            return GREY[0]

        def side(x, z, f):
            if f == "l":
                return PALE
            if f == "r":
                return GREY[2]
            return GREY[2] if z in (3, 4) else GREY[1]                 # a kick strip near the floor
        st.block(chamfer(0, W - 1, 0, 11, 2), 0, 12, top, side)
    a = solid(W + 2, 30, go, 16)
    depth.sel_out(a, {c: NAVY[2] for c in (PALE, GREY[0], GREY[1], GREY[2])}, {PALE: GREY[0], GREY[0]: GREY[0]})
    im = Image.new("RGBA", (W + 4, 32))
    ImageDraw.Draw(im).rectangle((3, 26, W + 2, 29), fill=SHADE)
    im.alpha_composite(a.image())
    return im


def wheel(v2=True):
    """the wheel on its pedestal, at the middle of the bridge. V2: the pedestal a solid lit from the left; the wheel's rim in two tones
    round, eight spokes, handles, the hub"""
    import math
    im = Image.new("RGBA", (32, 40))
    if not v2:
        d = ImageDraw.Draw(im)
        d.rectangle((12, 22, 19, 37), fill=GREY[1])
        d.ellipse((7, 6, 24, 23), outline=RUST[2], width=2)
        return im
    ImageDraw.Draw(im).ellipse((8, 33, 27, 39), fill=SHADE)

    def go(st):
        st.block(chamfer(11, 20, 26, 32, 2), 0, 16, lambda x, y: PALE if x < 14 else GREY[0],
                 lambda x, z, f: PALE if f == "l" else GREY[2] if f == "r" else GREY[1])
        cx, cz, y = 16, 25, 32
        for k in range(360):
            t = math.radians(k)
            for r in (7.5, 8.2):
                x, z = cx + r * math.cos(t), cz + r * math.sin(t)
                lit = math.cos(t) < 0.2 and math.sin(t) > -0.3
                st.dot(int(round(x)), y + 1, int(round(z)), SAND[0] if lit and r < 8 else SAND[1] if lit else RUST[2])
        for s in range(8):                                             # spokes and handles
            t = math.radians(s * 45 + 22.5)
            for q in range(2, 11):
                x, z = cx + q * math.cos(t), cz + q * math.sin(t)
                c = RUST[2] if q <= 8 else (SAND[0] if math.cos(t) < 0 else RUST[1])
                st.dot(int(round(x)), y + 2, int(round(z)), c)
        for i in (-1, 0, 1):
            for j in (-1, 0, 1):
                st.dot(cx + i, y + 3, cz + j, SAND[0] if i + j < 0 else RUST[2])
    a = solid(32, 40, go, 6)
    im.alpha_composite(a.image())
    return im


def radar(v2=True):
    """the radar: a stand with a round screen on top, the sweep and a few echoes. Two squares wide"""
    im = Image.new("RGBA", (34, 36))
    if not v2:
        d = ImageDraw.Draw(im)
        d.rectangle((2, 10, 29, 33), fill=GREY[1])
        d.ellipse((6, 2, 25, 14), fill=(65, 140, 98))
        return im
    ImageDraw.Draw(im).rectangle((4, 30, 32, 34), fill=SHADE)

    def go(st):
        def top(x, y):
            X, Y = (x - 15.5) / 11, (y - 8) / 6.5
            r = X * X + Y * Y
            if r <= 1:
                if r > .8:
                    return NAVY[3]
                if abs(Y * 11 - X * 6.5 * .6) < 1 and X > 0:
                    return (156, 238, 156)                             # the sweep
                if (x, y) in ((11, 6), (19, 10), (14, 11)):
                    return (213, 246, 189)
                return (41, 98, 74) if r > .3 else (65, 140, 98)
            return PALE if y < 2 or x < 3 else GREY[0]
        st.block(chamfer(0, 31, 0, 15, 3), 0, 14, top,
                 lambda x, z, f: PALE if f == "l" else GREY[2] if f == "r" else (GREY[2] if z < 3 else GREY[1]))
    a = solid(34, 36, go, 20)
    depth.sel_out(a, {c: NAVY[2] for c in (PALE, GREY[0], GREY[1], GREY[2])}, {PALE: GREY[0]})
    im.alpha_composite(a.image())
    return im


# ------------------------------------------------------------------ rooms
ROOMS = "LAYOUT_SS_TIDAL_ROOMS"
WALL_T, WALL_B, BUOY_T, BUOY_B = 0x26C, 0x274, 0x276, 0x27E
SIDE_L, SIDE_R, CORNER_L, CORNER_R = 0x23E, 0x23F, 0x236, 0x237
FLOOR, FLOOR_L, SHADOW, SHADOW_L, MAT, BLACK = 0x238, 0x23D, 0x23B, 0x23A, (0x264, 0x265), 0x201
TABLE = ((0x256, 0x257), (0x25E, 0x25F))
CHAIR_L, CHAIR_R = 0x260, 0x261
LONG = ((0x256, 0x270, 0x270, 0x257), (0x25E, 0x278, 0x278, 0x25F))


def room_grid(W, H, buoys=()):
    g = [[FLOOR] * W for _ in range(H)]
    for x in range(W):
        g[0][x], g[1][x], g[2][x] = (BUOY_T, BUOY_B, SHADOW) if x in buoys else (WALL_T, WALL_B, SHADOW)
        g[H - 1][x] = BLACK
    for y in range(H - 1):
        g[y][0], g[y][W - 1] = SIDE_L, SIDE_R
    g[0][0], g[0][W - 1] = CORNER_L, CORNER_R
    g[2][1] = SHADOW_L
    for y in range(3, H - 1):
        g[y][1] = FLOOR_L
    return g


def draw_room(g):
    pr = kit.tsio.Pair("primary/general", "secondary/inside_ship")
    im = Image.new("RGBA", (len(g[0]) * 16, len(g) * 16), (0, 0, 0, 255))
    for y, row in enumerate(g):
        for x, m in enumerate(row):
            pr.render_meta(im, m, x * 16, y * 16)
    return ship_in.worn(im)


def who(im, name, x, y, f="down"):
    p = kit.person(name, f)
    im.alpha_composite(p, (x * 16, y * 16 - (p.height - 16)))


def wing_door(im, x):
    """an open door onto a bridge wing: a dark doorway with the rain beyond, in the side wall"""
    d = ImageDraw.Draw(im)
    d.rectangle((x * 16 + 3, 3 * 16 - 8, x * 16 + 12, 5 * 16 - 1), fill=NAVY[2])
    for k in range(0, 40, 5):
        d.point((x * 16 + 4 + k % 8, 3 * 16 - 6 + k), fill=PALE2)
    d.rectangle((x * 16 + 2, 3 * 16 - 10, x * 16 + 13, 3 * 16 - 9), fill=PALE)


def bridge(v2=True):
    """20 x 11: the windows the whole width, consoles under them, the wheel in the middle, the radar and the chart table, doors out to
    both wings (Matt leaves by the east one), the stairs down at the foot"""
    W, H = 20, 11
    g = room_grid(W, H)
    g[H - 2][9], g[H - 2][10] = MAT
    for j, row in enumerate(LONG):                                     # the chart table
        for i, m in enumerate(row):
            g[5 + j][2 + i] = m
    im = draw_room(g)
    im.alpha_composite(windows(W - 2, v2), (16, 0))
    im.alpha_composite(console(6, v2), (2 * 16, 2 * 16 - 6))
    im.alpha_composite(console(6, v2), (12 * 16, 2 * 16 - 6))
    im.alpha_composite(wheel(v2), (9 * 16, 3 * 16))
    im.alpha_composite(radar(v2), (15 * 16, 5 * 16))
    import ship_in2
    ch = ship_in2.chart() if v2 else ship_in.chart()
    im.alpha_composite(ch, (2 * 16 + 12, 5 * 16 - 2))
    wing_door(im, 0)
    wing_door(im, W - 1)
    matt = kit.person("matt", "up", pal="matt")                        # Matt's own sprite, OBJ_EVENT_GFX_MATT
    im.alpha_composite(matt, (13 * 16, 4 * 16 - (matt.height - 16)))
    for n, x, y, f in (("team_aqua/aqua_member_m", 6, 7, "down"),
                       ("brendan/walking", 9, 8, "up")):
        who(im, n, x, y, f)
    return im


def canteen():
    """16 x 12: the serving counter (the S.S. Tidal's long table) with the cook behind it, tables and chairs in rows"""
    W, H = 16, 12
    g = room_grid(W, H, buoys=(4, 11))
    for j, row in enumerate(LONG):
        for i, m in enumerate(row):
            g[4 + j][2 + i] = m
            g[4 + j][6 + i] = m
    for (x, y) in ((4, 7), (9, 7), (12, 4), (12, 8)):
        for j, row in enumerate(TABLE):
            for i, m in enumerate(row):
                g[y + j][x + i] = m
        g[y][x - 1], g[y][x + 2] = CHAIR_L, CHAIR_R
    g[H - 2][7], g[H - 2][8] = MAT
    im = draw_room(g)
    for n, x, y, f in (("cook", 5, 3, "down"), ("team_aqua/aqua_member_m", 3, 7, "right"), ("team_aqua/aqua_member_f", 14, 8, "left"),
                       ("brendan/walking", 7, 9, "up")):
        who(im, n, x, y, f)
    return im


def hold_with_ladder():
    import ship_in2
    im = ship_in2.hold()
    im.alpha_composite(ladder(3, True), (14 * 16, 0))
    return im


def pair(a, b, gap=6):
    im = Image.new("RGBA", (a.width + b.width + gap, max(a.height, b.height)))
    im.alpha_composite(a, (0, im.height - a.height))
    im.alpha_composite(b, (a.width + gap, im.height - b.height))
    return im


def on_floor(piece):
    """a piece on a few squares of the worn floor, so its colours read as they will in the room"""
    w, h = (piece.width + 15) // 16 + 1, (piece.height + 15) // 16 + 1
    g = [[FLOOR] * w for _ in range(h)]
    im = draw_room(g)
    im.alpha_composite(piece, (8, 8))
    return im


def main():
    pieces = [pair(on_floor(f(False)), on_floor(f(True))) for f in (lambda v: ladder(3, v), lambda v: console(4, v), wheel, radar)]
    row = pieces[0]
    for p in pieces[1:]:
        row = pair(row, p, 20)
    kit.sheet("28_ship_bridge_canteen.png", "W7: Matt's bridge, the canteen and the hold's ladder", [
        ("New pieces, V1 | V2: the ladder, a console, the wheel, the radar", row),
        ("The windows, V1 | V2 (the round one is the clear-view screen)", pair(windows(8, False), windows(8, True), 10)),
        ("The bridge, 20 x 11, V1", bridge(False)),
        ("The bridge, V2: Matt at the windows, the first mate, the wings out both sides", bridge(True)),
        ("The canteen, 16 x 12: the cook heals; two grunts on their break", canteen()),
        ("The hold with its ladder (V2) up to the deck: the short cut", hold_with_ladder())], scale=2, cols=2,
        notes=("The rooms are the S.S. Tidal's own cells in the worn colours. The bridge's windows, consoles, wheel and radar are new, drawn as",
               "solids lit from the top left with coloured outlines. The canteen is all borrowed: the long table is the serving counter.",
               "The ladder is one new piece used three times: the hold's short cut, the pump room, and Unit 3's mezzanine."))


if __name__ == "__main__":
    main()
