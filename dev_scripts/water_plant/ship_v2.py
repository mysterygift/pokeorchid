"""Matt's ship at the S.S. Anne's scale, V2 (W7). Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/ship_v2.py

The owner's reference, 25 December 2026 (reference/ss_anne_bow_reference.png): FireRed's S.S. Anne deck map, where the bow alone fills a
screen, "for the scale of the ship map ... and the tile perspectives/shading etc for the ship tiles". Its cells were removed from this
repo with FireRed's maps (commit 8ee39561d7); reference/ss_anne_deck_frlg.bin is that map.bin, recovered from the commit before.

Every hull, rail, deck and deckhouse piece here is the S.S. Anne's own block (gTileset_SSAnne, data/tilesets/secondary/ss_anne_frlg).
They use only that set's own tiles and its palette 7, so an Emerald copy takes those tiles and a worn palette 7: no FireRed-only data.
The worn colours are the ones the owner picked for inside (grey steel and rust). New pieces: the containers, the cranes, the stack
ladders, the hatch, the boot-top and rust at the waterline, the accommodation ladder.

Sheet 23b: Route 312 with the ship at this scale, V1 (sheet 23) beside V2.
Sheet 24b: the deck map at the same scale, V1 (sheet 24) beside V2: the container stacks as a maze to get into and on top of, two
gantry cranes, the forward hatch to the hold, the bridge tower aft. Dry, and in the rain."""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401    points kit's sheets at this folder
import kit  # noqa: E402
import depth  # noqa: E402
from depth import Stage, chamfer  # noqa: E402
import layout_view as lv  # noqa: E402
from ship_out import Art, WHITE, PALE, PALE2, NAVY, RUST, GREY, RED, RED2, BLUE, SAND  # noqa: E402
from ship_rooms import ship_tone  # noqa: E402
from ship_big import rain, tiles_and_colours  # noqa: E402
from PIL import Image, ImageDraw  # noqa: E402

SEA_FRLG = 0x12B
REF = os.path.join(HERE, "reference", "ss_anne_deck_frlg.bin")
_d = open(REF, "rb").read()
ANNE = [v & 1023 for v in struct.unpack("<%dH" % (len(_d) // 2), _d)]
AW = 24


def anne(x, y):
    return ANNE[y * AW + x]


# ------------------------------------------------------------------ the ship from the S.S. Anne's own blocks
# rows of the reference used: 4 (the far rail) to 18 (the hull, which runs off its map); the deck is rows 5 to 12, 8 squares
STRAIGHT = [0x35C, 0x364] + [0x350] * 7 + [0x36C, 0x374] + [0x37C] * 4          # one column of the straight side, rows 4 to 18
FURNITURE = {0x377, 0x38C, 0x384}                                                  # the cruise ship's deck chairs and tables
BOW = [[0x350 if anne(x, y) in FURNITURE else anne(x, y) for y in range(4, 19)] for x in range(0, 11)]   # the bow, columns 0 to 10
TOP = 4                                                                            # rows of sea and tower above the far rail
ROWS = 15                                                                          # rail to the hull's last row
LEN = 46                                                                           # squares, bow to stern


def ship_cells():
    """columns of metatile ids, bow to stern: the bow, the straight side, and the bow's last six columns mirrored for a blunt stern"""
    cols = [(c, False) for c in BOW]
    stern = [(c, True) for c in reversed(BOW[5:])]
    cols += [(STRAIGHT, False)] * (LEN - len(cols) - len(stern))
    return cols + stern


def render_ship():
    """the ship alone, on a clear background, in the S.S. Anne's own colours (V0) and worn"""
    pr = lv.FrlgPair("primary/general_frlg", "secondary/ss_anne_frlg")
    cols = ship_cells()
    im = Image.new("RGBA", (LEN * 16, (TOP + ROWS + 1) * 16))
    for x, (col, flip) in enumerate(cols):
        for y, m in enumerate(col):
            if m == SEA_FRLG:
                continue
            sq = Image.new("RGBA", (16, 16))
            pr.render_meta(sq, m, 0, 0)
            px = sq.load()
            for j in range(16):                                         # the S.S. Anne's own sea, inside its rail and bow blocks, made clear
                for i in range(16):
                    r, g, b, a = px[i, j]
                    if b > 150 and r < 120 and g > 90 and b - r > 90:
                        px[i, j] = (0, 0, 0, 0)
            if flip:
                sq = sq.transpose(Image.FLIP_LEFT_RIGHT)
            im.alpha_composite(sq, (x * 16, (TOP + y) * 16))
    return im


def waterline(im):
    """V2: the hull's last row meets the sea with a red boot-top, just showing because she's full, and rust running down from the rail"""
    px = im.load()
    bottom = (TOP + ROWS) * 16 - 1
    for x in range(im.width):
        col = [y for y in range(im.height) if px[x, y][3]]
        if not col:
            continue
        low = max(col)
        for k in range(3):                                              # the boot-top
            if low - k >= 0 and px[x, low - k][3]:
                px[x, low - k] = (RED if k < 2 else (156, 65, 82)) + (255,)
        s = {5: 18, 6: 10, 27: 26, 28: 14, 44: 12, 51: 22, 52: 8}.get(x % 64, 0)    # rust streaks, the same every 64 px so tiles repeat
        top = (TOP + 11) * 16 + 4                                       # just under the hull's top edge
        for y in range(top, min(top + s, low - 3)):
            if px[x, y][3]:
                px[x, y] = (RUST[3] if y < top + s - 3 else RUST[2]) + (255,)
    return im


# ------------------------------------------------------------------ new pieces on the deck, drawn as solids (depth.Stage)
DECK_Y0 = (TOP + 1) * 16          # picture row of the deck's far edge (plan y 0), at deck height (z 0)


def container_stack(st, x0, y0, lx, ly, tiers, kind):
    """one bay of containers: lx squares long, ly squares across, tiers high, 16 px a tier. Corners cut 3 px so the lit left and dark
    right show; the tops seen from above with their ridges; ribs down the fronts; a dark seam between tiers"""
    cols = {"blue": ((156, 205, 246), BLUE[0], BLUE[1], NAVY[1], NAVY[2]),
            "rust": (RUST[0], RUST[1], RUST[2], RUST[3], RUST[4]),
            "grey": (PALE, GREY[0], GREY[1], GREY[3], NAVY[2])}[kind]
    top_c, lit, front, dark, edge = cols
    X0, X1, Y0, Y1 = x0 * 16 + 1, (x0 + lx) * 16 - 2, y0 * 16, (y0 + ly) * 16 - 2
    h = tiers * 16

    def top(x, y):
        if (y - Y0) % 16 in (0, 15):
            return edge                                                 # between the rows of boxes
        if x in (X0, X0 + 1) or y == Y0 + 1:
            return PALE if kind != "rust" else RUST[0]                 # the lit edge
        if (x - X0) % 4 == 0:
            return lit                                                  # the roof's ridges, lengthways
        return top_c

    def side(x, z, f):
        if z % 16 == 0:
            return edge                                                 # the seam at each tier's foot
        if f == "l":
            return lit
        if f == "r":
            return dark
        if (x - X0) % 4 == 0:
            return dark                                                 # ribs
        if x >= X1 - 5 and z % 16 in range(3, 13) and (x - X0) % 2 == 0:
            return GREY[2]                                              # the door bars at the end
        return front
    st.block(chamfer(X0, X1, Y0, Y1, 3), 0, h, top, side)


def crane(st, x0, y0, y1, h):
    """a gantry crane on rails along the deck, across the ship: a leg at each rail, a truss beam over the stacks, the cab and its hook
    under the beam. Yellow, lit left; the truss's diagonals show which way it spans"""
    yel, yel2, yel3 = SAND[0], SAND[1], RUST[3]
    w = 20
    for y in (y0, y1 - 4):                                              # the legs, each a pair of posts with a brace
        for x in (x0, x0 + w - 4):
            st.block(chamfer(x, x + 3, y, y + 3, 0), 0, h, yel, lambda X, z, f: yel if f == "l" else yel2 if f == "f" else yel3)
        for k in range(w):
            st.dot(x0 + k, y + 3, h - 10 - abs(k - w // 2), yel2)
    for y in range(y0, y1):                                             # the beam: top chords and diagonals, seen from above
        for x in range(x0, x0 + w):
            edge = x in (x0, x0 + 1, x0 + w - 2, x0 + w - 1)
            diag = (y - y0 + (x - x0)) % 12 in (0, 1) or (y - y0 - (x - x0)) % 12 in (0, 1)
            if edge or diag:
                st.dot(x, y, h + 6, yel if x < x0 + w // 2 else yel2)
                st.dot(x, y, h + 5, yel3)
    cy = (y0 + y1) // 2                                                 # the cab, under the beam, and its hook
    st.block(chamfer(x0 + 3, x0 + w - 4, cy - 6, cy + 6, 1), h - 10, h + 4, lambda X, Y: PALE,
             lambda X, z, f: NAVY[2] if h - 6 < z < h and f == "f" else PALE2 if f != "r" else GREY[2])
    for z in range(h - 34, h - 10):
        st.dot(x0 + w // 2, cy + 6, z, NAVY[3])
    st.block(chamfer(x0 + w // 2 - 3, x0 + w // 2 + 3, cy + 5, cy + 8, 0), h - 38, h - 34, RED, lambda X, z, f: RED2 if f == "l" else RED)


def stack_ladder(st, x, y, h):
    """a ladder up the front of a stack, so the player can climb onto the boxes: two rails, a rung every 3 px"""
    for z in range(0, h + 1):
        st.dot(x, y, z, GREY[0])
        st.dot(x + 5, y, z, GREY[2])
        if z % 3 == 0:
            for i in range(1, 5):
                st.dot(x + i, y, z, PALE if i < 3 else GREY[1])


def hatch(st, x0, y0):
    """the forward hatch down to the hold: a raised steel coaming, its lid open, the dark of the hold below"""
    st.block(chamfer(x0, x0 + 31, y0, y0 + 23, 1), 0, 4, lambda x, y: NAVY[3] if 3 < x - x0 < 28 and 3 < y - y0 < 20 else GREY[1],
             lambda x, z, f: GREY[2] if f != "r" else GREY[3])
    for x in range(x0 + 6, x0 + 26, 4):                                 # the ladder's top rungs, going down
        st.dot(x, y0 + 8, 2, GREY[2])
    st.block(chamfer(x0, x0 + 31, y0 - 6, y0 - 3, 0), 0, 18, lambda x, y: GREY[0], lambda x, z, f: GREY[1] if f != "r" else GREY[3])  # the lid, up


def tower(st, x0, x1, y0, y1, decks):
    """the bridge tower aft, drawn as one solid in the S.S. Anne's way: a white box, its flat roof seen from above, round portholes low
    on each deck's wall, the wheelhouse's band of windows on the top deck, its wings out over both sides, the funnel behind it.
    Corners cut 4 px so the lit left and the shaded right show"""
    fh = 18
    h = decks * fh

    def side(x, z, f):
        k = z % fh
        if z >= h - fh:                                                 # the wheelhouse: a band of glass
            if 5 <= k < 13:
                return NAVY[2] if (x - x0) % 10 not in (0, 1) else NAVY[3] if k < 12 else PALE
        elif 4 <= k < 9:                                                # portholes, low on the wall, one in every 12 px
            j = (x - x0 - 4) % 12
            if j in (1, 2, 3, 4) and k in (5, 6, 7) or j in (2, 3) and k in (4, 8):
                return NAVY[2] if k > 5 else NAVY[3]
            if j in (1, 2, 3, 4, 5) and k in (4, 8):
                return GREY[1]
        if k == 0:
            return GREY[1]                                              # each deck's line
        return {"l": WHITE, "f": PALE, "r": PALE2}[f]

    def roof(x, y):
        if x <= x0 + 5 or y <= y0 + 4:
            return PALE                                                 # its lit edge
        if x >= x1 - 5 or y >= y1 - 4:
            return GREY[2]
        return GREY[0]                                                  # flat, as the S.S. Anne's roof
    st.block(chamfer(x0, x1, y0, y1, 4), 0, h, roof, side)
    wz = h - fh + 3                                                     # the bridge wings, out to both rails
    st.block(chamfer(x0 + 4, x0 + 30, y0 - 14, y1 + 14, 0), wz, wz + 4, lambda x, y: PALE, lambda x, z, f: GREY[1] if f != "r" else GREY[2])
    for k in range(-14, (y1 - y0) + 15, 6):                             # the wings' rails
        for z in range(wz + 4, wz + 9):
            st.dot(x0 + 4, y0 + k, z, GREY[3])
    fx = x1 + 8                                                         # the funnel: Marlin Co.'s blue, a white band, soot on top

    def fside(x, z, f):
        if z >= h + 34:
            return NAVY[3]
        if h + 14 <= z < h + 20:
            return WHITE if f != "r" else PALE2
        return BLUE[0] if f == "l" else BLUE[1] if f == "f" else NAVY[1]
    st.block(chamfer(fx, fx + 27, y0 + 30, y0 + 58, 6), 0, h + 40, lambda x, y: NAVY[3], fside)
    for z in range(h, h + 40):                                          # the radar mast on the roof
        st.dot(x0 + 40, y0 + 40, z, GREY[1])
        st.dot(x0 + 41, y0 + 40, z, GREY[3])
    for i in range(-12, 14):
        st.dot(x0 + 40 + i, y0 + 40, h + 34, GREY[2])


def deck_pieces(im, maze=True):
    """the containers, cranes, ladders and hatch over the deck. maze: the deck map's stacks, with ways in and over them"""
    a = Art(im.width, im.height)
    st = Stage(a, DECK_Y0 + 12)                                        # plan y 0 is the far rail's inner edge
    # bays: (x, y, length, across, tiers, colour). The deck runs plan y 0 to 112 (7 squares); y 0 to 16 and 96 to 112 are walkways
    if maze:
        bays = [(14, 1, 4, 5, 3, "blue"), (18, 1, 4, 2, 2, "rust"), (18, 4, 4, 2, 3, "blue"), (23, 1, 4, 5, 2, "blue"),
                (27, 1, 3, 2, 3, "grey"), (27, 4, 3, 2, 1, "blue"), (31, 1, 4, 5, 3, "rust")]
    else:
        bays = [(14 + 5 * i, 1, 4, 5, 3 if i % 2 else 2, "blue" if i % 3 else "rust") for i in range(5)]
    for x0, y0, lx, ly, t, k in sorted(bays, key=lambda b: b[1]):
        container_stack(st, x0, y0, lx, ly, t, k)
    if maze:
        stack_ladder(st, 18 * 16 + 26, 6 * 16 - 1, 32)                  # up onto the three-high stack from the walkway
        stack_ladder(st, 27 * 16 + 8, 6 * 16 - 1, 16)                   # the one-high box, a step onto the stacks beyond
        stack_ladder(st, 31 * 16 + 40, 6 * 16 - 1, 48)
        crane(st, 21 * 16 + 4, 8, 104, 72)                              # two gantry cranes over the stacks
        crane(st, 29 * 16 + 4, 8, 104, 72)
    hatch(st, 7 * 16, 3 * 16)
    tower(st, 35 * 16, 41 * 16 - 1, 8, 100, 4)
    im.alpha_composite(a.image())
    return im


def ship(v2=True, maze=True):
    im = render_ship()
    im = ship_tone(im)
    if v2:
        waterline(im)
    deck_pieces(im, maze)
    return im


def accommodation_ladder(im, x0):
    """the ship's ladder down the hull from the deck's rail to a landing at the water: where the player climbs aboard from Route 312"""
    d = ImageDraw.Draw(im)
    top_y, bot_y = (TOP + 11) * 16 + 4, (TOP + ROWS) * 16 + 6
    n = (bot_y - top_y) // 2
    for k in range(n):
        x, y = x0 + k * 2, top_y + k * 2
        d.point((x, y - 6), fill=WHITE)
        d.point((x, y), fill=PALE)
        d.point((x + 1, y + 1), fill=GREY[3])
        if k % 3 == 0:
            d.line((x, y - 5, x, y - 1), fill=GREY[1])
    x = x0 + n * 2
    d.rectangle((x, bot_y - 1, x + 30, bot_y + 4), fill=PALE)
    d.rectangle((x, bot_y + 5, x + 30, bot_y + 6), fill=GREY[3])
    return x, bot_y


# ------------------------------------------------------------------ sheets
def sea(w, h):
    pr = kit.tsio.Pair("primary/general", "secondary/tosa_port")
    im = Image.new("RGBA", (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            pr.render_meta(im, 0x170, x * 16, y * 16)
    return im


def route_v2():
    s = sea(50, TOP + ROWS + 6)
    sh = ship(True, True)
    ox = 2 * 16
    s.alpha_composite(sh, (ox, 0))
    land = accommodation_ladder(s, ox + 26 * 16)
    you = kit.person("brendan/walking", "up")
    s.alpha_composite(you, (land[0] + 8, land[1] - you.height + 8))
    g = kit.person("team_aqua/aqua_member_m", "down")
    s.alpha_composite(g, (ox + 25 * 16, DECK_Y0 + 6 * 16 - g.height + 10))
    view = s.crop((land[0] - 104, land[1] - 120, land[0] + 136, land[1] + 40))
    whole = s.copy()
    d = ImageDraw.Draw(whole)
    d.rectangle((land[0] - 104, land[1] - 120, land[0] + 135, land[1] + 39), outline=(248, 216, 120), width=2)
    return whole, view, sh


def deck_v2():
    s = sea(52, TOP + ROWS + 3)
    sh = ship(True, True)
    s.alpha_composite(sh, (3 * 16, 0))
    for n, x, y, f in (("brendan/walking", 26 * 16 + 48, DECK_Y0 + 6 * 16 + 12, "up"),
                       ("team_aqua/aqua_member_m", 19 * 16 + 48, DECK_Y0 + 6 * 16 + 12, "left"),
                       ("team_aqua/aqua_member_f", 25 * 16 + 48, DECK_Y0 + 1 * 16 - 20, "down"),
                       ("team_aqua/aqua_member_m", 9 * 16 + 48, DECK_Y0 + 2 * 16 + 12, "right")):
        p = kit.person(n, f)
        s.alpha_composite(p, (x, y - p.height + 16))
    return s


def old(name, box):
    """V1, from its own sheet, at 1x"""
    im = Image.open(os.path.join(kit.OUT, name)).convert("RGBA").crop(box)
    return im.resize((im.width // 2, im.height // 2), Image.NEAREST)


def main():
    whole, view, sh = route_v2()
    n, c = tiles_and_colours(sh)
    kit.sheet("23b_ship_outside_v2.png", "W7: Matt's ship on Route 312 at the S.S. Anne's scale, V1 and V2", [
        ("V1 (sheet 23): 36 x 15 squares, hull 2 squares high", old("23_ship_outside_big.png", (14, 136, 1358, 1032))),
        ("V2: 46 squares long; the S.S. Anne's hull, rail and deck, worn. The yellow frame is one screen", whole),
        ("V2: what the player sees at the ladder", view)], scale=2, cols=1,
        notes=("The owner's reference: the S.S. Anne's bow fills a screen. V2 uses its own blocks for hull, rail, deck and deckhouse, in the worn grey and rust.",
               "46 squares long: Route 312 goes from 40 to 50 wide to hold it, (50 + 15) x (140 + 14) = 10,010 squares, under the 10,240 limit.",
               "Surf to the landing and step on: the deck map. New here: containers, cranes, stack ladders, hatch, boot-top and rust (%d tiles, %d colours, first count)." % (n, c)))
    dry = deck_v2()
    wet = rain(dry.copy())
    n2, c2 = tiles_and_colours(dry)
    kit.sheet("24b_ship_deck_v2.png", "W7: the deck map at the S.S. Anne's scale, V1 and V2", [
        ("V1 (sheet 24)", old("24_ship_deck.png", (14, 154, 1422, 730))),
        ("V2: the stacks as a maze, ways in and ladders up onto them, two gantry cranes, the hatch forward, the tower aft", dry),
        ("V2 in the rain", wet)], scale=2, cols=1,
        notes=("The deck is the S.S. Anne's, 8 squares deep with boards lengthways, here in rust. The stacks stand 1 to 3 boxes high with their tops",
               "showing, lit left and darker right. Ladders climb onto them, and the gaps between bays are the maze; the cranes move one box",
               "each (the puzzle, as in the plan). The hatch forward leads down to the hold. Matt is on the bridge, in the tower aft (%d tiles, %d colours)." % (n2, c2)))


if __name__ == "__main__":
    main()
