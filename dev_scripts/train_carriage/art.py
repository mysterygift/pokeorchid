"""The inside of a Tosa Rail carriage, drawn as a 15x11 room (240x176) that's black all round, like the inside of the moving van.

It keeps to the size of the train's own sprite (graphics/train/train.png): 11 blocks long and 5 tall (CELLS below), with doors one block wide and
a little taller than a person. (The first version filled the screen, and the owner found its doors and the room far too tall.)
The far side is what you see: windows over the sea, and a bench between the doors. The near side is cut away. The colours are the
train's outside: white, steel blue, navy and the red line.

Glass is drawn from view(): 32px wide and repeating, so every pane shares the same tiles.
"""
BLACK = (0, 0, 0)
INK, NAVY, DEEP, MID, STEEL, PALE, LIGHT, WHITE = ((40, 40, 56), (56, 64, 88), (80, 88, 112), (112, 120, 144), (152, 160, 184),
                                                  (184, 192, 208), (216, 224, 232), (248, 248, 248))
RED, RED_D = (216, 72, 56), (160, 48, 48)
YEL, YEL_D = (248, 216, 80), (208, 160, 48)
# the seats: the blue of the train's logo, with its own darks
S_HI, S_LIT, S_MAIN, S_DARK, S_DEEP = (168, 216, 248), (112, 176, 232), (80, 136, 208), (56, 96, 168), (40, 64, 120)
# the floor: pale vinyl
F_LIT, F_MAIN, F_SHADE, F_DARK = (216, 216, 208), (200, 200, 192), (168, 168, 168), (136, 136, 144)

SHELL = [BLACK, INK, NAVY, DEEP, MID, STEEL, PALE, LIGHT, WHITE, RED, RED_D, YEL, YEL_D, F_SHADE, F_DARK]
SEATS = [BLACK, INK, NAVY, DEEP, MID, STEEL, PALE, LIGHT, WHITE, S_HI, S_LIT, S_MAIN, S_DARK, S_DEEP, F_DARK]
FLOOR = [BLACK, INK, NAVY, DEEP, MID, STEEL, PALE, LIGHT, F_LIT, F_MAIN, F_SHADE, F_DARK, YEL, YEL_D, WHITE]

# the view, by the time of day: sky top, sky low, cloud, far sea, sea, near sea, foam, rail lit, rail dark
SKIES = {
    "day": [(112, 184, 240), (160, 216, 248), (240, 248, 248), (88, 144, 224), (72, 112, 208), (56, 88, 184), (152, 200, 248),
            (200, 208, 216), (104, 112, 136)],
    "evening": [(232, 136, 96), (248, 192, 120), (248, 224, 176), (168, 112, 144), (120, 88, 144), (88, 64, 120), (248, 200, 144),
                (200, 168, 160), (88, 72, 96)],
    "night": [(24, 32, 72), (40, 56, 104), (64, 80, 128), (40, 64, 120), (32, 48, 96), (24, 32, 72), (104, 128, 176),
              (112, 120, 152), (48, 56, 80)],
}

W, H = 240, 176
CELLS = (2, 3, 11, 5)  # the room's blocks in that: x, y, width, height
PATTERN = 32            # the view repeats this often
FRAMES = 16
GLASS_Y, GLASS_H = 56, 16
PANES = ((72, 112), (128, 168))
LEFT, RIGHT = 32, 208   # the carriage's two ends
TOP, WALL, FOOT = 48, 88, 120       # the roof's edge, where the far wall meets the floor, and the near side's edge
DOORS = (48, 176)
SEAT_X, SEATS_N = 80, 5


def view(x, y, t, sky):
    """a pixel of the world outside, y 0..15 down the glass. The sea goes by at 2px a frame and the bridge's rail at 6px"""
    top, low, cloud, far, sea, near, foam, lit, dark = sky
    u = x % PATTERN
    if y < 6:
        if y == 2 and 10 <= u <= 12 or y == 3 and 8 <= u <= 15 or y == 4 and 6 <= u <= 17:
            return cloud
        return top if y < 3 else low
    if y in (12, 13):
        return lit if y == 12 else dark
    r = (x + 6 * t) % 16
    if y > 13 and r < 3:
        return lit if r == 0 else dark
    u = (x + 2 * t) % PATTERN
    if (y, u) in {(6, 3), (6, 4), (6, 5), (6, 19), (6, 20), (6, 21), (8, 2), (8, 3), (8, 4), (8, 5), (8, 22), (8, 23), (8, 24),
                  (10, 11), (10, 12), (10, 13), (10, 14), (10, 15), (10, 28), (10, 29), (14, 6), (14, 7), (14, 8), (14, 9),
                  (14, 24), (14, 25), (14, 26), (14, 27)}:
        return foam
    return far if y < 8 else sea if y < 11 else near


class Room:
    def __init__(self):
        self.px = [[BLACK] * W for _ in range(H)]
        self.glass = set()          # 8x8 cells that are nothing but view()
        self.poles = {}             # drawn over the rest, in the tiles' top layer, so the glass behind them can move

    def put(self, x, y, c):
        if 0 <= x < W and 0 <= y < H:
            self.px[y][x] = c

    def box(self, x0, y0, x1, y1, c):
        for y in range(y0, y1):
            for x in range(x0, x1):
                self.put(x, y, c)


def pane(r, x0, x1, t, sky):
    """glass, set back in the wall: dark above and left where the wall's thickness shades it, and lit along the sill"""
    y0, y1 = GLASS_Y, GLASS_Y + GLASS_H
    r.box(x0 - 1, y0 - 2, x1 + 1, y0 - 1, MID)
    r.box(x0 - 1, y0 - 1, x1 + 1, y0, NAVY)
    r.box(x0 - 2, y0 - 1, x0 - 1, y1, MID)
    r.box(x0 - 1, y0 - 1, x0, y1, NAVY)
    r.box(x1, y0, x1 + 1, y1, STEEL)
    for y in range(GLASS_H):
        for x in range(x0, x1):
            r.put(x, y0 + y, view(x, y, t, sky))
    r.glass |= {(cx, cy) for cx in range(x0 // 8, x1 // 8) for cy in range(y0 // 8, y1 // 8)}
    r.box(x0 - 1, y1, x1 + 1, y1 + 1, WHITE)
    r.box(x0 - 1, y1 + 1, x1 + 1, y1 + 2, STEEL)


def door(r, x0):
    """two leaves in one block, 25px tall, with a strip of lights over them"""
    y0 = WALL - 25
    r.box(x0 - 1, y0 - 2, x0 + 17, y0 - 1, STEEL)
    r.box(x0 - 1, y0 - 1, x0 + 17, WALL, MID)
    for k in (0, 8):
        r.box(x0 + k, y0, x0 + k + 8, WALL - 1, PALE)
        r.box(x0 + k, y0, x0 + k + 8, y0 + 1, WHITE)
        r.box(x0 + k, y0, x0 + k + 1, WALL - 2, WHITE)
        r.box(x0 + k + 7, y0 + 1, x0 + k + 8, WALL - 1, STEEL)
        r.box(x0 + k + 2, y0 + 3, x0 + k + 6, y0 + 13, NAVY)        # the glass is tinted, so nothing has to move behind it
        for i in range(4):
            r.put(x0 + k + 5 - i, y0 + 5 + i, STEEL)
            r.put(x0 + k + 5 - i, y0 + 6 + i, DEEP)
    r.box(x0 + 7, y0, x0 + 8, WALL - 1, DEEP)
    r.box(x0 + 6, y0 + 14, x0 + 7, WALL - 2, YEL)
    r.box(x0 + 8, y0 + 14, x0 + 9, WALL - 2, YEL)
    r.box(x0, WALL - 1, x0 + 16, WALL, NAVY)
    r.box(x0 + 1, TOP + 6, x0 + 15, TOP + 12, NAVY)
    r.box(x0 + 2, TOP + 7, x0 + 14, TOP + 11, INK)
    for x, y in ((3, 8), (4, 8), (6, 8), (7, 8), (8, 8), (10, 8), (12, 8), (3, 9), (5, 9), (6, 9), (8, 9), (10, 9), (11, 9)):
        r.put(x0 + x, TOP + y, YEL)


def pole(r, x, y0, y1):
    for y in range(y0, y1):
        for i, c in enumerate((WHITE, STEEL)):
            r.poles[x + i, y] = c
    for i, c in enumerate((MID, LIGHT, STEEL, NAVY)):
        r.poles[x - 1 + i, y1 - 1] = c
        r.poles[x - 1 + i, y1] = NAVY


def bench(r):
    """Each seat is a solid: the top of its back, the back, the whole of its cushion from above, then its front and the gap below"""
    for k in range(SEATS_N):
        x0 = SEAT_X + k * 16
        for y in range(72, 90):
            for x in range(16):
                edge = min(x, 15 - x)
                if y == 72 and edge < 2:
                    continue
                if y < 74:                      # the back's top
                    c = S_HI
                elif y < 81:                    # the back
                    c = S_DEEP if x == 15 else S_LIT if x == 0 else S_MAIN if y < 80 else S_DARK
                elif y == 81:
                    c = S_DEEP
                else:                           # the cushion
                    c = S_HI if y == 89 or x == 0 else S_MAIN if x == 15 or y < 84 else S_LIT
                    if y == 89 and edge == 0:
                        c = S_MAIN
                r.put(x0 + x, y, c)
        r.box(x0, 90, x0 + 16, 93, S_DARK)
        r.box(x0 + 15, 90, x0 + 16, 93, S_DEEP)
        r.box(x0, 93, x0 + 16, 95, INK)
        if k % 2 == 0:
            r.box(x0 + 7, 93, x0 + 9, 95, MID)


def room(t=0, sky="day"):
    r, sky = Room(), SKIES[sky]
    a, b = LEFT, RIGHT
    # ---- the far wall
    r.box(a, TOP, b, TOP + 2, NAVY)
    r.box(a, TOP + 2, b, TOP + 4, WHITE)
    r.box(a, TOP + 4, b, 76, LIGHT)
    r.box(a, 76, b, 78, RED)
    r.box(a, 78, b, 79, RED_D)
    r.box(a, 79, b, WALL - 2, PALE)
    r.box(a, WALL - 2, b, WALL, DEEP)
    for x0, x1 in PANES:
        pane(r, x0, x1, t, sky)
    for x0 in DOORS:
        door(r, x0)
    # ---- the floor
    for y in range(WALL, FOOT - 6):
        for x in range(a, b):
            c = F_MAIN
            if (x % 16, y % 16) in {(3, 2), (11, 6), (6, 11), (14, 13)}:
                c = F_LIT
            elif (x % 16, y % 16) in {(8, 4), (1, 8), (12, 10)}:
                c = F_SHADE
            r.put(x, y, c)
    r.box(a, WALL, b, WALL + 1, F_DARK)
    r.box(a, WALL + 1, b, WALL + 2, F_SHADE)
    r.box(SEAT_X, 95, SEAT_X + 16 * SEATS_N + 1, 96, F_DARK)            # the bench's shadow
    r.box(SEAT_X + 1, 96, SEAT_X + 16 * SEATS_N + 2, 97, F_SHADE)
    for x0 in DOORS:                                                    # yellow pads at all four doors
        for y0 in (WALL + 2, FOOT - 12):
            r.box(x0, y0, x0 + 16, y0 + 5, YEL)
            r.box(x0, y0 + 4, x0 + 16, y0 + 5, YEL_D)
            for x in range(x0 + 1, x0 + 16, 4):
                r.box(x, y0 + 1, x + 2, y0 + 2, YEL_D)
                r.box(x + 1, y0 + 3, x + 3, y0 + 4, YEL_D)
    bench(r)
    # ---- the near side, cut away: the top of its wall, from above, and a sliver of its outside with the red line
    r.box(a, FOOT - 7, b, FOOT - 6, F_DARK)
    r.box(a, FOOT - 6, b, FOOT - 5, WHITE)
    r.box(a, FOOT - 5, b, FOOT - 3, LIGHT)
    r.box(a, FOOT - 3, b, FOOT - 2, STEEL)
    r.box(a, FOOT - 2, b, FOOT, NAVY)
    # ---- both ends, seen from above too
    for x0, s in ((a, 1), (b - 1, -1)):
        for i, c in enumerate((NAVY, STEEL, LIGHT, WHITE, MID)):
            r.box(x0 + s * i, TOP + (2 if i else 3), x0 + s * i + 1, FOOT - (2 if i else 1), c)
    pole(r, 76, TOP + 4, 97)
    pole(r, 162, TOP + 4, 97)
    # ---- a rail along the wall, with a strap between the windows
    for x in (117, 121):
        r.box(x, TOP + 4, x + 1, TOP + 9, NAVY)
        for i, row in enumerate((" # ", "# #", " # ")):
            for j, ch in enumerate(row):
                if ch == "#":
                    r.put(x - 1 + j, TOP + 9 + i, STEEL if i < 2 else MID)
    return r


def flat(r):
    """the room with its poles, as rows of colours"""
    out = [row[:] for row in r.px]
    for (x, y), c in r.poles.items():
        out[y][x] = c
    return out
