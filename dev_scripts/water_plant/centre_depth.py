"""The visitor centre's look C, its perspective pass (the owner, picking C: "run a perspective check on the new tiles for it and make sure it's aligned
with gen 3"). centre_out.py keeps the first pass, which this is drawn beside.

What the first pass got wrong, and what this one does instead:
- The hall and both wings were front elevations: flat walls with a roof pasted on top. Here they are solids (depth.Stage): each plan is pulled up, the
  wings' outer corners are cut so their side faces show, and every line on a cut face climbs at 45 degrees.
- The roof is the Day Care's own (Route 117), lifted as it is from General: its ridge band, its red diamond tiles, its verges and eave, in General's
  palette 1. The owner turned down the thatch and then tan tiles that still read as straw. The gable over the doors is a roof of its own in the same reds.
- The wings are roofed in the Day Care's tiles too, as its roof lies on its own building, with its eave under them: no gardens (the owner).
- The doors are one square, as the game's are: a 16 pixel frame round a 12 pixel pair of doors. The windows are 12 by 10, low on the wall.
- The posts stand in front of the hall under the eaves, with lit tops. The eaves shade the wall below them.
- The decks' posts have tops you can see, and the boardwalk and bridge drop a shadow on the water and ground under their front edges.

The banks, plants, benches and trees are still the Reserve's own, and the notice boards are the Reserve's, already in the game: neither is redrawn.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/centre_depth.py   (writes mockups/18_visitor_centre_c_depth.png)"""
import sys

import centre_out as C
import falls as F
import falls_site as S
import depth
from art import Art, rect
from falls import kit
from PIL import Image

T0, T1, T2, T3, T4 = C.T0, C.T1, C.T2, C.T3, C.T4
H0, H1, H2, H3, SLATE, SLATE2 = C.H0, C.H1, C.H2, C.H3, C.SLATE, C.SLATE2

G = 39                                                                  # screen row = G + y - z
FRONT = 88                                                              # every front wall stands on plan row 88, screen row 127
WALL, WING = 36, 32                                                     # the hall's walls and the wings', in pixels
PITCH = 1.25                                                            # the roof: the owner, "too high still make it shallower" (it was 2). Above 1, so its back slope stays out of sight
HALL = (24, 87, 44, FRONT)                                              # wider than deep, so the ridge runs across, as on the game's own roofs
EAVE = 4
GABLE = (32, 79)                                                        # the gable's eaves, either side of the doors
CX = 55.5


def boards(x, face, lit=False):
    """timber, boards upright: the front mid-tone, the left bevel a step lighter, the right one a step darker"""
    if face == "l":
        return T0 if x % 8 == 0 else T1
    if face == "r":
        return T3 if x % 8 == 7 else T2 if not lit else T3
    return T1 if x % 8 == 0 else T3 if x % 8 == 7 else T2


def wall_side(top, fascia=0):
    def side(x, z, face):
        if z < 2:
            return T3 if face != "r" else T4                        # where it meets the ground
        if fascia and z >= top - fascia:
            k = top - 1 - z
            return T0 if k == 0 else T4 if k == fascia - 1 else T1 if face != "r" else T2
        if not fascia and top - 12 <= z < top - 8:
            return T4                                                 # under the eaves: in their shade
        return boards(x, face)
    return side


def meadow_top(x0, x1, y0, y1, c):
    """the wings' garden: a timber kerb all round, gravel, then long grass, as the first pass drew it, but on the plan"""
    tone = sorted(C.MEADOW, key=sum)
    dark, mid, lit = tone[1], tone[len(tone) // 2], tone[-1]
    tuft = {(2, 3), (3, 2), (4, 3), (11, 6), (12, 5), (13, 6), (6, 11), (7, 10), (8, 11), (14, 14), (15, 13), (0, 14)}

    def top(x, y):
        dx, dy = min(x - x0, x1 - x), min(y - y0, y1 - y)
        d = min(dx, dy, dx + dy - c)
        far = y - y0 <= x1 - x and (y - y0 < y1 - y)                   # the back and the left are lit
        if d == 0:
            return T0 if far or x - x0 == dx else T2
        if d == 1:
            return T1
        if d == 2:
            return T3 if far else T1
        if d < 5:
            return H1
        u, w = x % 16, (G + y - WING) % 16
        return lit if (u, w) in tuft else dark if (u, w - 1) in tuft else mid
    return top


def hip_height(x, y):
    """the hall's roof: a plain ridge roof running across, its ends square, as the game's own houses have. Only its front slope shows"""
    y0, y1 = HALL[2] - EAVE, HALL[3] + EAVE
    return WALL + PITCH * min(y - y0, y1 - y)


def gable_height(x, y):
    return WALL + PITCH * (GABLE[1] - GABLE[0] + 1) / 2 - PITCH * abs(x - CX)


# the owner on the thatch, "Visitors centre roof looks scuffed just give me a base gen 3 style roof", then on tan tiles, "what about a version
# without any thatch at all". So the Day Care's own roof (Route 117), lifted as it is: General's metatile 0x009 is its ridge band and 0x011 its
# diamond tiles, both in General's palette 1, which every map has loaded, so it costs no colour. Its verges and eave are the Day Care's too
def _vanilla_tile(n):
    P = kit.pair("tosa_reserve_shrines")
    im = Image.new("RGBA", (16, 16))
    for k, entry in enumerate(P.meta(n)):
        P.render_entry(im, entry, k % 4 % 2 * 8, k % 4 // 2 * 8, k >= 4)
    return im.load()


RIDGE, DIAMONDS = _vanilla_tile(0x009), _vanilla_tile(0x011)
LIT, RED, SHADE, OUT = (238, 148, 115), (222, 106, 98), (98, 98, 123), (65, 74, 106)   # palette 1's verge orange, lit red, slate and outline


def roof_top():
    """the screen row where the ridge band starts"""
    y0, y1 = HALL[2] - EAVE, HALL[3] + EAVE
    return round(G + (y0 + y1) / 2 - hip_height(CX, (y0 + y1) / 2))


def roof_hip(x, y, z):
    """the Day Care's roof: its ridge band along the top, then its diamonds, lit verge on the left, slate verge on the right"""
    x0, x1 = HALL[0] - EAVE, HALL[1] + EAVE
    sy = G + y - z
    r = int(sy) - roof_top()
    if x - x0 < 1 or x1 - x < 1:
        return OUT
    if x - x0 < 3:
        return LIT
    if x1 - x < 3:
        return SHADE
    return MARK                                                       # the tiles go on afterwards, by the screen row each pixel lands on


MARK = (1, 2, 3)                                                        # where the hall's slope is: Stage paints one plan point over two or three rows


def tile_roof(im):
    """the Day Care's ridge band and diamonds on the hall's slope, laid by screen row, as its own flat tiles are"""
    p, top = im.load(), roof_top()
    for y in range(im.height):
        for x in range(im.width):
            if p[x, y][:3] == MARK:
                p[x, y] = (RIDGE[x % 16, y - top] if 0 <= y - top < 16 else DIAMONDS[x % 16, y % 16])[:3] + (255,)
    return im


def roof_gable(x, y, z):
    """the gable over the doors in the Day Care's reds, with its verges down the sides and a ridge lit on the left"""
    sy = G + y - z
    if abs(x - CX) < 1:
        return LIT if x < CX else SHADE
    if HALL[3] + EAVE - y < 3:
        return LIT if x < CX else SHADE
    if x < CX:                                                         # plain courses, so it stands clear of the diamonds behind it
        return (205, 65, 82) if sy % 4 == 3 else RED
    return SHADE if sy % 4 == 3 else (205, 65, 82)


def cut_edge(x, n):
    """the eave's edge, facing you, as the Day Care's: a lit red line, slate, then the outline"""
    return (None, RED, SHADE, SHADE, OUT)[n] if n <= 4 else None


PLANTS = []                                                            # the owner: "get rid of the grass on the roof". The wings are roofed like the hall


def wing_roof(x0, x1, y0, y1, c):
    """the wings' tops in the Day Care's roof, as it lies on its own building: its ridge band along the back, its diamonds below, the verge lit on the
    left and back and in slate on the right, an outline all round"""
    top = G + y0 - WING                                                # the screen row of the wing's back edge

    def at(x, y):
        dx, dy = min(x - x0, x1 - x), min(y - y0, y1 - y)
        d = min(dx, dy, dx + dy - c)
        sy = G + y - WING
        if d == 0:
            return OUT
        if d < 3:
            if y1 - y == dy and dy < 3 and dx >= 3:
                return RED                                            # the front edge: the eave's lit line
            return SHADE if x1 - x < x - x0 and x1 - x <= y - y0 else LIT
        if sy - top < 16:
            return RIDGE[x % 16, sy - top][:3]
        return DIAMONDS[x % 16, sy % 16][:3]
    return at


def wing_side(x, z, face):
    """the wings' walls: the Day Care's eave under the roof, a lit red line then slate, and the timber below"""
    if z < 2:
        return T3 if face != "r" else T4
    k = WING - 1 - z
    if k < 4:
        return (RED, SHADE, SHADE, OUT)[k]
    return boards(x, face)


def building():
    """112 x 128, on the first pass's footprint: rows 43 to 50 of the map, the door's square at x 48 to 63 of the bottom row"""
    a = Art(112, 128)
    st = depth.Stage(a, G)
    for x0, x1 in ((0, 47), (64, 111)):                                # the wings: their outer corners cut, so you see their ends
        st.block(depth.chamfer(x0, x1, 24, FRONT, 8), 0, WING, wing_roof(x0, x1, 24, FRONT, 8), wing_side)
    for x, y, n in PLANTS:                                             # the gardens' plants, before the hall, so its eaves come over them
        C.stamp(a, n, x, y)
    st.block({(x, y) for x in range(HALL[0], HALL[1] + 1) for y in range(HALL[2], HALL[3] + 1)}, 0, WALL, None, wall_side(WALL))
    # the gable's face, upright under its roof
    for x in range(GABLE[0] + 1, GABLE[1]):
        for z in range(WALL, int(gable_height(x, 0))):
            st.dot(x, FRONT, z, T4 if z > gable_height(x, 0) - 4 else T1 if x % 6 == 0 else T3 if x % 6 == 5 else T2)
    plan = {(x, y) for x in range(HALL[0] - EAVE, HALL[1] + EAVE + 1) for y in range(HALL[2] - EAVE, HALL[3] + EAVE + 1)}
    under = {(x, y) for x, y in plan if GABLE[0] <= x <= GABLE[1] and y > (HALL[2] + HALL[3]) / 2 and gable_height(x, y) >= hip_height(x, y)}   # where the gable is the higher: they meet in valleys
    st.surface(plan - under, hip_height, roof_hip, cut_edge)
    st.surface(under, gable_height, roof_gable, cut_edge)
    # posts at the hall's front corners, under the eaves, their tops lit
    for px in (HALL[0] + 1, HALL[1] - 4):
        st.block({(x, y) for x in range(px, px + 4) for y in range(FRONT + 1, FRONT + 3)}, 0, WALL,
                 lambda x, y: T0, lambda x, z, f: T4 if z < 2 else (T0, T1, T2, T3)[(x - px) % 4] if f == "f" else T1)
    # the beam across the gable's foot, then what's on the front faces
    rect(a, GABLE[0] + 1, 127 - WALL - 3, GABLE[1] - 1, 127 - WALL, T1), rect(a, GABLE[0] + 1, 127 - WALL - 3, GABLE[1] - 1, 127 - WALL - 3, T0)
    rect(a, GABLE[0] + 1, 127 - WALL, GABLE[1] - 1, 127 - WALL, T4)
    apex = gable_height(CX, 0)
    C.emblem(a, 56, 127 - round(WALL + .42 * (apex - WALL)))           # in the gable's widest part, clear of its roof

    for x in (34, 66, 10, 90):                                         # windows: 12 by 10, low on the wall
        window(a, x, 108)
    door(a, 48)
    return tile_roof(a.image())


def window(a, x, y):
    """12 x 10 with a timber frame and a lit sill, as the game's own houses have them"""
    rect(a, x, y, x + 11, y + 9, T4), rect(a, x + 1, y + 1, x + 10, y + 7, C.BL2), rect(a, x + 1, y + 1, x + 10, y + 2, C.BL1)
    rect(a, x + 5, y + 1, x + 6, y + 7, T2), rect(a, x, y + 8, x + 11, y + 9, T0), rect(a, x, y + 9, x + 11, y + 9, T2)
    for i in range(3):
        a.put(x + 2 + i, y + 6 - i, C.BL4), a.put(x + 7 + i, y + 6 - i, C.BL4)


def door(a, x):
    """one square: a 16 pixel frame round a pair of green doors 12 wide"""
    rect(a, x, 102, x + 15, 127, T4), rect(a, x + 1, 102, x + 14, 102, T0)
    rect(a, x + 2, 104, x + 13, 127, C.W.LEAF3)
    for d in (x + 2, x + 8):
        rect(a, d, 104, d + 5, 127, C.W.LEAF2), rect(a, d, 104, d, 127, C.W.LEAF)
        rect(a, d + 1, 107, d + 4, 114, C.BL1), rect(a, d + 2, 108, d + 3, 113, C.BL3), rect(a, d + 2, 108, d + 3, 109, C.BL4)
    rect(a, x + 6, 117, x + 9, 117, T0)


# ---- timber underfoot: the first pass's decks, with posts you see the tops of and a shadow under their front edge
FIRST_PLANKS = C.planks


def planks(a, x0, x1, y0, y1, front=4, posts=()):
    FIRST_PLANKS(a, x0, x1, y0, y1, front, ())
    for x in posts:
        rect(a, x, y1 - 4, x + 3, y1 + front + 1, T4), rect(a, x + 1, y1 - 3, x + 2, y1 + front, T2)
        rect(a, x, y1 - 5, x + 3, y1 - 4, T0), rect(a, x + 3, y1 - 4, x + 3, y1 + front, T3)


def ground(m):
    """the first pass's grounds, with the decks redrawn and their shadows"""
    C.planks = planks
    try:
        C.ground(m)
    finally:
        C.planks = FIRST_PLANKS
    shade(m)


def shade(m):
    """a contact shadow two pixels deep under the front edge of the boardwalk and the bridge. Each pixel steps down to a darker colour already in its
    own square, so the shadow costs no colour: the nearest to the pixel at 72 per cent, among the darker ones"""
    p = m.im.load()
    ox, oy = F.X0 * 16, F.Y0 * 16
    lum = lambda c: c[0] * 3 + c[1] * 6 + c[2]                        # noqa: E731
    new = {}
    for (x0, x1, y) in ((48 * 16, 48 * 16 + 95, 47 * 16 + 20), (49 * 16 - 8 + 4, 49 * 16 - 8 + 47, 52 * 16 - 2 + 38)):
        for x in range(x0, x1 + 1):
            for k in (1, 2):
                X, Y = x - ox, y + k - oy
                if not (0 <= X < m.im.width and 0 <= Y < m.im.height):
                    continue
                c = p[X, Y][:3]
                sq = {p[i, j][:3] for i in range(X - X % 16, X - X % 16 + 16) for j in range(Y - Y % 16, Y - Y % 16 + 16)}
                down = [d for d in sq if lum(d) < lum(c)]
                if down:
                    want = tuple(v * .72 for v in c)
                    new[X, Y] = min(down, key=lambda d: sum((a - b) ** 2 for a, b in zip(d, want)))
    for (X, Y), c in new.items():
        p[X, Y] = c + (255,)


def centre(folk=True):
    m = F.Falls()
    ground(m), C.planting(m)
    S.b(m, 50, 41, 0x001, False)                                       # grass for the map's bush by the pool: with the bench below it, it shut the way round to the pool
    F.put(m, building(), C.X0, C.TOP, ("centre", "C2"), solid=["......."] + ["#######"] * 6 + ["###.###"])     # the roof now starts a square lower: grass behind it
    if folk:
        C.people(m)
    return m


if __name__ == "__main__":
    up = lambda im, n: im.resize((im.width * n, im.height * n), Image.NEAREST)  # noqa: E731
    before, after = C.centre("C"), centre()
    print("first pass: reused, new, palettes, blocks:", before.budget())
    print("this pass:  reused, new, palettes, blocks:", after.budget())
    kit.sheet("18_visitor_centre_c_depth.png", "The visitor centre, look C: its perspective pass",
              [("Before: the first pass", up(S.crop(before, 40, 42, 52, 53), 3)), ("After: the perspective pass", up(S.crop(after, 40, 42, 52, 53), 3)),
               ("Before, the whole grounds", up(S.crop(before), 2)), ("After, the whole grounds", up(S.crop(after), 2))] +
              [(c, up(C.vanilla(*q), 3)) for c, q in (("Emerald's own: the Weather Institute", ("Route119", 0, 23, 12, 33)), ("Emerald's own: the Day Care on Route 117", ("Route117", 44, 0, 57, 8)))], 1, 2, (
                  "The hall and its wings are now solids seen from above: their plans pulled up, the wings' outer corners cut so their ends show, every line on a cut face climbing at 45 degrees.",
                  "The roof is the Day Care's own, lifted from General as it is: its ridge band, its red diamond tiles, its lit and slate verges and its eave, in General's palette 1, so it costs no colour. No straw anywhere.",
                  "The doors are one square with a 16 pixel frame, the windows 12 by 10 and low, as on the game's own houses. The posts and the decks' posts show their tops; the decks shade what's under their front edge.",
                  "The gable over the doors is a roof of its own in the Day Care's reds, plain courses lit on the left, so it stands clear of the diamonds. The roof stays as low as on the last sheet.",
                  "The banks, plants, trees, benches and notice boards are the Reserve's own and aren't redrawn. The wings are roofed in the same tiles, with the Day Care's eave, and have no grass or plants, as the owner asked. 433 of 496 tiles."))
