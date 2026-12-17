"""Second look for the Torrent hideout (gTileset_ChanguBase), drawn the way vanilla draws the Aqua Hideout and New Mauville:
one navy outline, white tops, lilac fronts, checkered steps on round metal, pale plinths, whole-cell floor shade.
Anything vanilla already has (railings, cartons, cabinets, stools, bin, warp pad, doorway) is lifted, not redrawn.
Installed: install.py packs base_depth_mock.new_set(), which also draws the sheets."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from kit import Art, depth  # noqa: E402
import tsio  # noqa: E402

# ------------------------------------------------------------------ colours: all from vanilla Emerald palettes
W, L1, L2, S1, NV = (255, 255, 255), (213, 222, 246), (164, 172, 222), (98, 98, 123), (65, 74, 106)          # Facility 6
G1, G2, G3, G4 = (222, 222, 222), (172, 180, 189), (139, 148, 164), (106, 123, 123)
P1, P2, P3, P4, OR, YE = (238, 213, 205), (222, 172, 164), (205, 131, 123), (189, 98, 82), (222, 74, 0), (213, 213, 57)
C1, C2, C3 = (115, 189, 246), (82, 139, 197), (74, 115, 172)                                                    # General 0
Y1, Y2, Y3, Y4 = (246, 230, 123), (246, 197, 90), (213, 164, 74), (156, 115, 90)                                # BikeShop 8
O1, O3, D1, D2 = (230, 156, 98), (197, 90, 65), (131, 90, 49), (90, 65, 49)                                     # Facility 7
T1, T2, T3 = (213, 189, 131), (189, 139, 57), (148, 106, 57)                                                    # Facility 11
R0, R1, R2, R3, R4 = (222, 180, 164), (189, 148, 139), (156, 115, 115), (131, 90, 90), (98, 65, 82)                                  # General 3
DK = (49, 49, 74)                                                                                               # Facility 9
IN = (32, 32, 48)                                                                                                  # the dark inside an open doorway
GN = (65, 180, 131)                                                                                              # General 3
OM = (230, 106, 57)                                                                                             # Facility 8
K1, K2, K3, K4, K5 = (189, 148, 139), (156, 123, 123), (131, 106, 106), (90, 74, 82), (65, 41, 65)               # Cave 10, 7
V1, V2, V3 = (248, 144, 120), (216, 88, 80), (152, 56, 64)                                                         # the tower's chairs
VOID = (0, 0, 0)                                                                                                 # as beyond vanilla's rooms
B1, B2, B3, B4 = (238, 230, 164), (222, 205, 131), (213, 180, 106), (139, 106, 65)                               # General 5
FLOORS = {   # light, plate, seam, then the same three in shade
    "grey": ((104, 104, 128), (88, 88, 112), (72, 72, 96), (80, 80, 104), (68, 68, 92), (56, 56, 80)),       # the first set's dark grey
    "steel": ((172, 180, 204), (156, 164, 189), (131, 139, 164), (139, 148, 172), (123, 131, 156), (98, 106, 131)),
    "deep": ((139, 156, 189), (123, 139, 172), (98, 115, 148), (106, 123, 156), (90, 106, 139), (74, 90, 123)),
}
F0, F1, F2, E0, E1, E2 = "F0", "F1", "F2", "E0", "E1", "E2"                  # floor roles, filled in by floor_colours()


def palettes(look="grey"):
    f = list(FLOORS[look])
    return {6: [W, L1, L2, S1, NV, P1, P2, P3, P4, G1, G2, G3, G4, OR, YE],                                     # Facility 6, exact
            7: [NV, W, L1, OM, Y1, Y2, Y3, Y4, O1, O3, D1, D2, T1, T2, T3],
            8: [W, L1, L2, S1, NV, G1, G2, G3, G4, C1, C2, C3, YE, OR, GN],
            9: f + [NV, W, YE, G1, G4, DK, IN],
            10: [W, L1, G1, G2, G3, G4, NV, S1, Y2, O3, K1, K2, K3, K4, K5],
            11: [NV, W, B1, B2, B3, B4, K1, K2, K3, K4, K5, VOID, V1, V2, V3]}


FAC = tsio.Pair("primary/general", "secondary/facility")
BIKE = tsio.Pair("primary/general", "secondary/bike_shop")
CAVE = tsio.Pair("primary/general", "secondary/cave")


def lift(pair, rows, layers=(1,)):
    """metatiles lifted off their floor: only the given layers, so the prop comes away clean"""
    a = Art(16 * len(rows[0]), 16 * len(rows))
    for cy, r in enumerate(rows):
        for cx, m in enumerate(r):
            if m is None:
                continue
            for layer in layers:
                for q in range(4):
                    e = pair.meta(m)[layer * 4 + q]
                    t, pal = pair.tile(e & 1023), pair.pal(e >> 12)
                    for y in range(8):
                        for x in range(8):
                            c = t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x]
                            if c:
                                a.put(cx * 16 + q % 2 * 8 + x, cy * 16 + q // 2 * 8 + y, pal[c])
    return a


def recolour(a, m):
    a.px = [[m.get(c, c) for c in r] for r in a.px]
    return a


def box(a, x0, y0, x1, y1, top, front, d, lip=L1, right=None, foot=None):
    """vanilla's cabinet: navy outline, whole top face d rows deep, a lip where it turns over, flat front, darker foot"""
    a.rect(x0, y0, x1, y1, NV).rect(x0 + 1, y0 + 1, x1 - 1, y0 + d, top)
    a.rect(x0 + 1, y0 + d, x1 - 1, y0 + d, lip).rect(x0 + 1, y0 + d + 1, x1 - 1, y1 - 1, front)
    if right:
        a.rect(x1 - 1, y0 + d + 1, x1 - 1, y1 - 1, right)
    if foot:
        a.rect(x0 + 1, y1 - 1, x1 - 1, y1 - 1, foot)
    return a


def band(v, x, y, steps, soft):
    """vanilla's round metal: flat bands, a checker `soft` px either side of each change. steps = [(up to, colour), ...]"""
    for k, (cut, c) in enumerate(steps[:-1]):
        if v < cut - soft:
            return c
        if v < cut + soft:
            return c if (x + y) % 2 else steps[k + 1][1]
    return steps[-1][1]


def disc(a, rows, cols, x, y):
    for j, r in enumerate(rows.split()):
        for i, ch in enumerate(r):
            if ch != ".":
                a.put(x + i, y + j, cols[ch])
    return a


# ------------------------------------------------------------------ floors
def plates(shaded=False):
    """deck plates: quiet seams, a lit edge and a tread in close tones, like vanilla's own floors"""
    a, b, c = (E0, E1, E2) if shaded else (F0, F1, F2)
    p = Art(16, 16, b)
    p.rect(0, 0, 15, 0, a).rect(0, 0, 0, 15, a).rect(15, 0, 15, 15, c).rect(0, 15, 15, 15, c)
    for y in range(3, 14, 4):
        for x in range(3, 14, 4):
            p.put(x, y, a), p.put(x + 1, y, a) if (x + y) % 8 < 4 else p.put(x, y + 1, a)
    return p


def grating():
    p = plates()
    p.rect(1, 1, 14, 14, F2).rect(2, 2, 13, 13, NV)
    for x in range(2, 14, 3):
        p.rect(x, 2, x, 13, G4)
    for y in (2, 7, 12):
        p.rect(2, y, 13, y, G1 if y == 2 else F0)
    return p


def hazard_edge():
    """a painted line, two bars to a cell as on vanilla's loading floor"""
    p = plates()
    for y in range(10, 14):
        for x in range(16):
            p.put(x, y, YE if (x + y) % 8 < 4 else DK)
    p.rect(0, 9, 15, 9, F2).rect(0, 14, 15, 14, F2)
    return p


def cables():
    a = Art()
    a.rect(0, 5, 15, 10, NV).rect(0, 6, 15, 6, L1).rect(0, 7, 15, 7, G3).rect(0, 8, 15, 8, C1).rect(0, 9, 15, 9, C3)
    a.rect(5, 4, 10, 11, NV).rect(6, 5, 9, 10, G2).rect(6, 5, 9, 5, W).rect(9, 6, 9, 10, G3)
    return a


# ------------------------------------------------------------------ walls: the Aqua Hideout's cap and face, with Torrent's blue line
def wall(kind="plain"):
    if kind.startswith("rock"):
        return rock_wall(kind[5:])
    a = lift(FAC, [[736], [545]], (0,))
    a.rect(0, 25, 15, 25, C1).rect(0, 26, 15, 26, C3)                                       # the blue line, where vanilla's is white
    a.rect(15, 12, 15, 29, G4).rect(0, 12, 0, 29, G2)                                      # one panel to a cell
    a.put(0, 25, C1), a.put(15, 25, C3), a.put(0, 26, C3), a.put(15, 26, C3)
    if kind == "light":                                                                    # vanilla's window frame, lit blue
        a.rect(2, 14, 13, 22, NV).rect(3, 15, 12, 21, C2).rect(3, 15, 12, 17, C1).rect(3, 21, 12, 21, L1)
        a.put(4, 16, W), a.put(5, 16, W), a.put(4, 17, W)
    if kind == "pipes":
        for y in (12, 18):
            a.rect(0, y, 15, y + 5, NV)
            for k, c in enumerate((L1, W, L2, S1) if y == 12 else (L1, C1, C2, C3)):
                a.rect(0, y + 1 + k, 15, y + 1 + k, c)
        a.rect(5, 11, 10, 24, NV)
        for k, c in enumerate((G1, G1, G2, G3)):
            a.rect(6 + k, 12, 6 + k, 23, c)
        for y in (13, 22):
            a.rect(6, y, 9, y, G4)
    if kind == "slats":
        a.rect(2, 13, 13, 23, NV).rect(3, 14, 12, 22, G2).rect(3, 14, 12, 14, G1)
        for y in (16, 18, 20):
            a.rect(4, y, 11, y, NV).rect(4, y + 1, 11, y + 1, G1)
    return a


def rock_wall(end=""):
    """bare rock where the panels stop: a ledge from vanilla's cave above two courses of the Aqua Hideout's own rock, in the
    mauve the base was cut from. Runs on from cell to cell; "l" and "r" are the cells where it meets the steel"""
    tone = {(230, 197, 139): K1, (205, 172, 123): K1, (164, 139, 115): K2, (131, 106, 106): K3, (90, 74, 82): K4, (65, 41, 65): K5,
            (238, 213, 205): K1, (222, 180, 164): K1, (189, 148, 139): K2, (156, 115, 115): K3, (131, 90, 90): K4, (98, 65, 82): K5}
    a = recolour(Art(16, 32, K2).blit(lift(CAVE, [[745]])), tone)
    face, other = lift(FAC, [[629]], (0,)), lift(FAC, [[626]], (0,))                          # 629 is nicked by a tank; 626 fills it
    for y in range(20):
        for x in range(16):
            sx, sy = (x + (8 if y >= 10 else 0)) % 16, (y + 6) % 16
            c = face.px[sy][sx]
            a.put(x, 12 + y, tone.get(c) or tone[other.px[sy][sx]])
    for x, n in enumerate((1, 2, 2, 1, 0, 0, 1, 1, 2, 3, 2, 1, 0, 1, 1, 0)):                    # the ledge breaks off unevenly
        a.rect(x, 11, x, 11 + n, K2).put(x, 11 + n, K1 if n else K3)
    a.rect(0, 31, 15, 31, K5)
    if end:                                                                                     # the last panel's cut edge
        steel = Art(3, 32, NV).rect(0, 1, 1, 7, W).rect(0, 8, 1, 10, G1).rect(0, 12, 0, 30, G2).rect(1, 12, 1, 30, G3)
        a.blit(steel if end == "l" else steel.hflip(), 0 if end == "l" else 13)
    return a


def side_wall(part="v"):
    """the wall seen from above, one cell wide: v runs north-south, the rest are its ends and corners; south is the cap along
    the bottom of a room"""
    if part == "south":
        a = Art(16, 16, NV)
        return a.rect(0, 1, 15, 8, W).rect(0, 9, 15, 10, G1).rect(0, 11, 15, 12, G2).rect(0, 13, 15, 15, G3)
    return lift(FAC, {"v": [[522]], "end": [[528], [544]], "cap": [[521]]}[part], (0, 1) if part == "cap" else (0,))


def steel_edge(part):
    """V2 of the room's edges: the Aqua Hideout's white wall tops all the way round. l, r, b, bl, br are one cell; tl, tr are 1 x 2"""
    if part in "lr":
        return side_wall("v")
    if part == "b":
        return side_wall("south")
    if part in ("tl", "tr"):                                                                # vanilla's own joint at the back wall
        return lift(FAC, [[529], [522]], (0,))
    a, s = side_wall("v"), side_wall("south")                                               # the two runs meet: no line between them
    for y in range(16):
        for x in range(16):
            if x >= 14 and y or y >= 9 and x > 1:
                a.px[y][x] = s.px[y][x]
    return a.hflip() if part == "br" else a


BREAK = (8, 8, 8, 8, 8, 9, 9, 9, 9, 9, 9, 8, 8, 9, 9, 9)                                 # where the cut rock runs out, every 16 px
CRACK = {(2, 3), (3, 3), (4, 3), (5, 4), (6, 4), (7, 4), (8, 5), (5, 5), (5, 6), (4, 12), (5, 12), (6, 11), (7, 11), (8, 11)}
# (away from the room, along the edge): the joints between blocks


def rock_edge(part):
    """V1 of the room's edges: the rock the base was cut from, its top seen from above (the cave ledge of rock_wall), breaking off
    into the dark on the far side. The light is from the top left, so the left side's edge is in shade and the others catch it"""
    tone = {(230, 197, 139): K1, (205, 172, 123): K1, (164, 139, 115): K2, (131, 106, 106): K3, (90, 74, 82): K3, (65, 41, 65): K3}
    top, a = recolour(lift(CAVE, [[745]]), tone), Art(16, 32 if part[0] == "t" else 16, VOID)
    side = part[-1] if part != "b" else ""
    for y in range(a.h):
        for x in range(16):
            across = (15 - x if side == "l" else x) if side else -1
            down = y if part[0] == "b" else -1
            d, along = (across, y) if across >= down else (down, x)
            end = BREAK[along % 16]
            if part in ("bl", "br") and across + down > 13:                                     # the outer corner is cut off
                end = min(end, d + 13 - (across + down) + 3)
            if d == 0:
                c = K5
            elif d == 1:
                c = K3 if part in ("l", "tl") or (part == "bl" and across > down) else K1
            elif d < end - 1:
                ty = y % 16
                c = top.px[ty][x] if ty >= 4 else K2
                c = K3 if (d, along % 16) in CRACK else K1 if (d, along % 16 - 1) in CRACK else K2 if c == K3 else c
            else:
                c = K3 if d < end + 1 else K4 if d < end + 3 else K5 if d < end + 5 else VOID
            a.px[y][x] = c
    return a


def floor_hatch(open_=False):
    """a steel lid set in the floor: the whole top, a lit rim, the front edge below. Open, the lid stands up at the back and
    vanilla's cave ladder goes down the hole"""
    a = Art()
    if not open_:
        a.rect(1, 2, 14, 14, NV).rect(2, 3, 13, 11, G2).rect(2, 3, 13, 3, W).rect(2, 4, 2, 11, G1).rect(13, 4, 13, 11, G3)
        a.rect(2, 12, 13, 13, G3).rect(2, 12, 13, 12, G1)
        for x, y in ((4, 5), (8, 5), (6, 7), (10, 7), (4, 9)):
            a.rect(x, y, x + 1, y, G1).rect(x, y + 1, x + 1, y + 1, G3)
        a.rect(7, 9, 12, 11, NV).rect(8, 10, 11, 10, YE)
        return a
    a.rect(1, 0, 14, 4, NV).rect(2, 1, 13, 3, G3).rect(2, 1, 13, 1, W).rect(5, 2, 10, 2, G4)         # the lid's underside
    a.rect(1, 5, 14, 15, NV).rect(2, 5, 2, 13, G1).rect(13, 5, 13, 13, G3).rect(2, 14, 13, 14, G1)    # the rim round the hole
    a.rect(4, 5, 11, 6, S1)                                                                     # the shaft's back wall
    for x, c in ((5, W), (10, G2)):
        a.rect(x, 4, x, 13, c)
    for y, c in ((6, W), (9, G2), (12, G3)):
        a.rect(6, y, 9, y, c)
    return a


def blast_door(open_=False):
    """the Aqua Hideout's doorway; shut, it holds two steel leaves"""
    a = lift(FAC, [[691, 692, 693], [715, 716, 717]], (0,))
    a.rect(0, 0, 47, 4, W).rect(0, 5, 47, 5, G1).rect(0, 31, 47, 31, NV)                     # the wall's top and base lines run through
    a.rect(1, 6, 2, 11, G1).rect(45, 6, 46, 11, G4)                                        # and its outline stops at the frame
    a.rect(20, 5, 27, 8, NV).rect(21, 6, 26, 7, C1).rect(21, 7, 26, 7, C2).put(21, 6, W)
    if open_:                                                                           # dark at the back, the floor running in: a sill reads as a shutter
        return a.rect(8, 8, 39, 31, NV).rect(9, 9, 38, 23, IN).rect(9, 24, 38, 27, F2).rect(9, 28, 38, 31, F1)
    a.rect(8, 8, 39, 31, NV)
    for x0, x1 in ((9, 23), (24, 38)):
        a.rect(x0, 9, x1, 29, G2).rect(x0, 9, x1, 10, G4).rect(x0, 11, x0, 29, G1).rect(x1, 11, x1, 29, G3)
        a.rect(x0 + 3, 13, x1 - 3, 18, NV).rect(x0 + 4, 14, x1 - 4, 17, G3).rect(x0 + 4, 17, x1 - 4, 17, G1)
        a.rect(x0 + 1, 25, x1 - 1, 28, YE)
        for x in range(x0 + 2, x1 - 2, 5):
            for k in range(4):
                a.rect(x + k, 28 - k, min(x + k + 1, x1 - 1), 28 - k, NV)
    a.rect(23, 11, 24, 29, NV)
    a.rect(20, 19, 27, 23, NV).rect(21, 20, 26, 22, C2).rect(21, 20, 26, 20, C1).put(22, 20, W)
    return a


def ladder():
    """up the wall and through a hatch cut in its cap"""
    a = wall()
    a.rect(2, 0, 13, 9, NV).rect(3, 1, 12, 9, S1).rect(3, 1, 12, 3, NV)
    for y in range(5, 30, 4):
        a.rect(5, y, 10, y + 2, NV).rect(5, y + 1, 10, y + 1, G1)
    for x in (3, 10):
        a.rect(x, 2, x + 2, 31, NV).rect(x + 1, 3, x + 1, 30, G1 if x == 3 else G2)
    return a


# ------------------------------------------------------------------ equipment
ROUND = [(.10, L1), (.36, W), (.56, L1), (.80, L2), (9, S1)]                  # top to bottom of a drum lying on its side
UP = [(.08, G3), (.20, L2), (.52, L1), (.84, L2), (9, G3)]  # left to right of one standing up


def lying(a, x0, x1, cy, r, dome, steps=ROUND):
    """a tank lying east-west with a rounded left end: its bands bend round the end"""
    hit = {}
    for x in range(x0, x1 + 1):
        k = (x0 + dome - x - .5) / dome if x < x0 + dome else 0
        rr = r * max(0, 1 - k * k) ** .5
        for y in range(int(cy - r), int(cy + r) + 1):
            if abs(y + .5 - cy) <= rr:
                hit[x, y] = (y + .5 - cy + rr) / (2 * rr)
    for (x, y), v in hit.items():
        edge = any((x + i, y + j) not in hit for i, j in ((-1, 0), (0, -1), (0, 1)))
        a.put(x, y, NV if edge else band(v, x, y, steps, .05))
    return a


def ring(a, x, cy, r):
    """a steel hoop round the tank, a pixel proud of it, shaded top to bottom like the tank"""
    y0, y1 = int(cy - r), int(cy + r) - 1
    a.rect(x, y0, x + 4, y1, NV)
    for y in range(y0 + 1, y1):
        v = (y - y0) / (y1 - y0)
        for k, c in enumerate((G1, W, G1) if v < .4 else (G2, G1, G2) if v < .62 else (G3, G2, G3) if v < .85 else (G4, G3, G4)):
            a.put(x + 1 + k, y, c)
    return a


BOLT = """
...n.
..nn.
.nn..
.nnn.
..nn.
.nn..
.n..."""


def generator():
    """3 x 2: a tank in two saddles on a pale plinth, with its control cabinet bolted to the end. The plinth's whole top shows
    round them, as under New Mauville's generator and the Aqua Hideout's submarine engine"""
    a = Art(48, 32)
    a.rect(0, 8, 47, 31, NV).rect(1, 9, 46, 26, G1).rect(1, 27, 46, 28, W).rect(1, 29, 46, 30, G2)               # the plinth
    a.rect(1, 9, 46, 9, G2)
    for x, y in ((2, 24), (44, 24), (2, 11)):                                                                  # its bolts
        a.put(x, y, G3), a.put(x + 1, y + 1, G3)
    a.rect(6, 20, 30, 23, G2).rect(8, 24, 31, 24, G2)                                                          # shade under the tank
    for x in (9, 23):                                                                                          # saddles
        a.rect(x, 17, x + 6, 25, NV).rect(x + 1, 18, x + 5, 24, G3).rect(x + 1, 18, x + 1, 24, G2).rect(x + 1, 24, x + 5, 24, G4)
    lying(a, 3, 33, 10.5, 9.5, 7, [(.12, L1), (.40, W), (.58, L1), (.84, L2), (9, S1)])
    ring(a, 10, 10.5, 10.5), ring(a, 24, 10.5, 10.5)
    a.rect(16, 5, 22, 14, NV).rect(17, 6, 21, 13, C2).rect(17, 6, 21, 8, C1).rect(17, 13, 21, 13, C3)          # the sight glass
    a.put(17, 7, W), a.put(18, 6, W), a.put(20, 10, C1), a.put(18, 11, C1)
    box(a, 31, 1, 45, 25, W, L2, 8, lip=L1, right=S1, foot=S1)                                                 # the cabinet
    for x in (33, 39):                                                                                          # vanilla's dials
        a.rect(x, 11, x + 4, 14, NV).rect(x + 1, 11, x + 3, 13, YE).put(x + 2, 12, OR), a.put(x + 2, 13, OR)
    for y in (17, 19, 21, 23):
        a.rect(33, y, 35, y, L1).rect(33, y + 1, 35, y + 1, S1)
    a.rect(37, 16, 43, 24, NV).rect(38, 17, 42, 23, YE)
    return disc(a, BOLT, {"n": NV}, 38, 17)


def standing(a, x0, x1, y0, y1, d, steps, top=None, under=None):
    """an upright drum: flat lit top d deep, side to y1, its foot curved"""
    w = x1 - x0 + 1
    o = depth.oval(w, d)
    body = {(x, y + k) for x, y in o for k in range(y1 - y0 - d + 2)}
    for x, y in body:
        edge = any((x + i, y + j) not in body for i, j in ((-1, 0), (1, 0), (0, -1), (0, 1)))
        rim = (x, y) in o and (x, y + 1) not in o
        c = NV if edge else (top or W) if (x, y) in o and not rim else (under or G1) if rim else band((x + .5) / w, x, y, steps, .035)
        a.put(x0 + x, y0 + y, c)
    return a


def tank():
    """2 x 3: a glass cylinder between two steel collars, something asleep inside"""
    a = Art(32, 48)
    standing(a, 1, 30, 30, 47, 12, UP)                                                         # base
    o = depth.oval(24, 9)
    for x in range(24):                                                                         # glass
        js = [y for i, y in o if i == x]
        for y in range(9 + max(js) - 4, 31 + max(js)):
            c = NV if x in (0, 23) else C3 if x in (1, 22) else C2 if x in (2, 3, 19, 20, 21) else C1
            if y == 30 + max(js):
                c = NV
            elif x in (4, 18) and (x + y) % 2:
                c = C2
            a.put(4 + x, y, c)
    disc(a, """
..b.....b..
..bb...bb..
..bbbbbbb..
.bbbbbbbbb.
.bccbbbccb.
..bbbbbbb..
...bbbbb..b
..bbbbbbb.b
.bbbbbbbbbb
.bbbbbbbbb.
..bbbbbbb..
..bb...bb..""", {"b": C3, "c": C1}, 10, 19)                                                  # the first set's creature
    a.rect(7, 18, 8, 29, W).put(9, 18, W), a.put(7, 31, W), a.put(8, 31, W)
    for x, y in ((22, 20), (21, 23), (23, 27)):
        a.put(x, y, W)
    standing(a, 1, 30, 1, 17, 11, UP)                                                          # lid
    for x, y in depth.oval(16, 5):
        edge = any((x + i, y + j) not in depth.oval(16, 5) for i, j in ((-1, 0), (1, 0), (0, -1), (0, 1)))
        a.put(8 + x, 4 + y, G2 if edge else L1)
    a.rect(9, 41, 22, 44, NV).rect(10, 42, 21, 43, S1)
    for x, c in ((11, YE), (15, YE), (19, OR)):
        a.rect(x, 42, x + 1, 43, c)
    return a


def war_table():
    """3 x 2: vanilla's drawing table made one cell longer, with the region chart on it"""
    v = lift(FAC, [[524, 525], [532, 533]])
    a = Art(48, 32)
    for y in range(32):
        for x in range(48):
            sx = x if x < 16 else x - 16 if x >= 32 else 8 + x % 8
            c = v.px[y][sx]
            a.put(x, y, {P1: W, P2: W, P3: W}.get(c, c))
    disc(a, """
...gggg................
.gggggggg.........ggg..
.ggggggggg.......gggg..
..gggggg........ggggg..
....gg............gg...
.......................
..............gg.......
.gg..........ggggg.....
.ggg..........ggg......""", {"g": GN}, 9, 7)                                                 # the first set's islands and route
    for x, y in ((15, 10), (18, 11), (21, 11), (24, 10), (27, 9)):
        a.rect(x, y, x + 1, y, OR)
    a.rect(13, 8, 14, 9, OR).rect(29, 8, 30, 9, OR)
    a.rect(36, 13, 40, 17, L1).rect(37, 14, 39, 14, S1).rect(37, 16, 38, 16, S1)
    return a


def vault():
    """2 x 2: a safe with its whole top showing, hinged on the left, wheel and lever on the door"""
    a = Art(32, 32)
    box(a, 2, 1, 29, 29, W, L2, 8, lip=L1, right=S1)
    a.rect(4, 30, 8, 30, NV).rect(23, 30, 27, 30, NV)
    a.rect(5, 11, 26, 27, NV).rect(6, 12, 25, 26, G2).rect(6, 12, 25, 12, W).rect(6, 12, 6, 26, G1).rect(25, 13, 25, 26, G3).rect(7, 26, 25, 26, G3)
    for y in (14, 22):
        a.rect(3, y, 7, y + 2, NV).rect(4, y, 6, y + 1, G1)
    disc(a, """
..nnnn..
.nwwggn.
nwwnnggn
nwnggnGn
nwnggnGn
ngwnnGGn
.ngGGGn.
..nnnn..""", {"n": NV, "w": W, "g": G2, "G": G3}, 10, 15)
    a.rect(20, 15, 23, 24, NV).rect(21, 16, 22, 23, W).rect(22, 16, 22, 23, G2)
    return a


def warp_pad():
    """half the first pad, half vanilla's: vanilla's navy ring and white plate, with the first one's blue glow and thickness"""
    a = Art()
    o = depth.oval(16, 13)
    for k in (2, 1, 0):                                                                         # two rows of side under the plate
        for x, y in o:
            edge = any((x + i, y + j) not in o for i, j in ((-1, 0), (1, 0), (0, -1), (0, 1)))
            a.put(x, 1 + y + k, NV if edge and (k == 2 or y < 7 or x in (0, 15)) else L2 if k else L1)
    for w, h, c in ((14, 11, W), (11, 8, C2), (9, 7, C1), (6, 4, W)):
        for x, y in depth.oval(w, h):
            a.put((16 - w) // 2 + x, 1 + (13 - h) // 2 + y, c)
    return a


def lockers():
    """2 x 2: three lockers with hard hats left on top"""
    a = Art(32, 32)
    a.rect(0, 2, 31, 30, NV).rect(1, 3, 30, 10, W).rect(1, 11, 30, 11, L1)
    for x in (0, 10, 20):
        x1 = x + 10 if x < 20 else 31
        a.rect(x, 12, x1, 30, NV).rect(x + 1, 13, x1 - 1, 28, C3).rect(x + 1, 13, x1 - 1, 13, C2).rect(x + 1, 13, x + 1, 28, C2)
        a.rect(x + 1, 29, x1 - 1, 29, S1)
        for y in (16, 18):
            a.rect(x + 3, y, x + 6, y, NV)
        a.rect(x + 7, 21, x + 7, 24, W)
    hat = """
...nnnn...
..nwaabn..
.nwaaabbn.
.naaaabbn.
nnaabbbcnn
naaabbccbn
.nnnnnnnn."""
    disc(a, hat, {"n": NV, "w": W, "a": Y1, "b": Y2, "c": Y3}, 3, 1)
    return disc(a, hat, {"n": NV, "w": W, "a": O1, "b": O1, "c": O3}, 18, 1)


def drum(kind="blue"):
    """half the first drum, half the second: the first one's quiet sides and two hoops under the second one's open lid and
    navy outline"""
    a = Art()
    rim, lit, main, dk = (L1, C1, C2, C3) if kind == "blue" else (Y1, O1, OM, O3)
    o = depth.oval(14, 8)
    low = {x: max(y for i, y in o if i == x) for x in range(14)}
    for x in range(14):
        for k in range(1, 9):
            hoop = k in (3, 6)
            c = NV if x in (0, 13) or k == 8 else dk if x > 9 else (dk if hoop else lit if x < 4 else main)
            a.put(1 + x, low[x] + k, S1 if hoop and 9 < x < 13 and kind == "blue" else D1 if hoop and 9 < x < 13 else c)
    for x, y in o:
        back = any((x + i, y + j) not in o for i, j in ((-1, 0), (1, 0), (0, -1)))
        front = (x, y + 1) not in o
        a.put(1 + x, y, NV if x in (0, 13) or (back and not front) else rim if front and x < 9 else lit)
    for x, y in depth.oval(8, 4):
        a.put(4 + x, 2 + y, main)
    return a.rect(9, 3, 10, 3, NV)


def labelled(a, x=2, y=10):
    """a delivery label on the carton's front"""
    return a.rect(x, y, x + 3, y + 2, W).rect(x + 1, y + 1, x + 2, y + 1, Y4)


def small_carton():
    """the same carton two sizes down, 10 x 10"""
    big, a = lift(BIKE, [[704]]), Art()
    for j, y in enumerate((2, 3, 4, 5, 8, 9, 10, 11, 12, 14)):
        for i, x in enumerate((0, 1, 2, 3, 5, 6, 7, 9, 11, 12)):
            a.put(i, j, big.px[y][x])
    return a.rect(2, 6, 4, 7, W)


PLAIN = lift(BIKE, [[704]])
CARTON = labelled(lift(BIKE, [[704]]))
OPEN = labelled(lift(BIKE, [[705]]), 2, 11)
SMALL = small_carton()


def stack(cells, w, h, under=None):
    a = Art(w, h)
    if under:
        a.blit(under)
    for art, x, y in cells:
        a.blit(art, x, y)
    return a


def slats(a, x0, y0, x1, y1, front):
    """a pallet: boards seen from above, blocks in front"""
    a.rect(x0, y0, x1, y1 + front, NV).rect(x0 + 1, y0 + 1, x1 - 1, y1 - 1, T1)
    for y in range(y0 + 3, y1, 4):
        a.rect(x0 + 1, y, x1 - 1, y, T2).rect(x0 + 1, y + 1, x1 - 1, y + 1, D1)
    n = max(2, (x1 - x0) // 12 + 1)
    for k in range(n):
        x = x0 + 1 + k * (x1 - x0 - 5) // (n - 1)
        a.rect(x, y1 + 2, x + 4, y1 + front - 1, T3)
    a.rect(x0 + 1, y1, x1 - 1, y1 + 1, T2)
    return a


def pallet():
    return slats(Art(), 0, 2, 15, 11, 4)


def loaded_pallet():
    """cartons on a pallet that shows in front of them: two big ones, with a big and a small one on top"""
    a = slats(Art(32, 32), 0, 12, 31, 27, 4)
    a.blit(CARTON, 2, 12), a.blit(PLAIN, 16, 12)
    return a.blit(PLAIN, 2, 1).blit(SMALL, 17, 8)


def carton_pile():
    """1 x 2: a small carton set back on a bigger one"""
    return Art(16, 32).blit(CARTON, 1, 16).blit(SMALL, 3, 12)


def big_crate():
    """2 x 2: vanilla's plank crate with a Poké Ball burned into the lid"""
    a = Art(32, 32)
    a.rect(0, 0, 31, 30, NV).rect(1, 1, 30, 18, T1).rect(1, 20, 30, 29, T3)
    for x in range(1, 30, 5):
        a.rect(x, 1, x, 18, T2).rect(x, 20, x, 29, D1)
        a.rect(x + 4, 1, x + 4, 18, T2)
    for y0, y1, c, s in ((1, 3, T2, T1), (16, 18, T2, T1), (20, 21, T2, T3), (28, 29, D1, T3)):
        a.rect(1, y0, 30, y1, c).rect(1, y0, 30, y0, s)
    for x in (2, 28):
        for y in (2, 17, 21, 28):
            a.rect(x, y, x + 1, y, D2)
    return disc(a, """
...nnnn...
..noooon..
.nooooodn.
.noonnodn.
nnnnwwnnnn
nwwnwwnwwn
.nwwnnwln.
..nwwlln..
...nnnn...""", {"n": NV, "o": O3, "d": O3, "w": W, "l": L1}, 11, 5)


def racking():
    """2 x 3: cartons on two decks and the floor rail, between steel uprights. Each deck's top shows in front of its load"""
    a = Art(32, 48)
    a.rect(0, 10, 31, 46, NV).rect(3, 10, 28, 45, D2)
    for y in (14, 29, 44):                                                                     # deck top, then its orange beam
        a.rect(3, y - 3, 28, y - 1, T2).rect(3, y - 3, 28, y - 3, T1).rect(2, y, 29, y + 1, O3).rect(2, y, 29, y, O1).rect(2, y + 2, 29, y + 2, NV)
    for y, pair in ((-2, (CARTON, PLAIN)), (13, (OPEN, CARTON)), (28, (PLAIN, OPEN))):
        for x, c in zip((2, 15), pair):
            a.blit(c, x, y)
    for x in (0, 29):
        a.rect(x, 8, x + 2, 47, NV).rect(x + 1, 9, x + 1, 46, L1)
    return a


def carrier():
    a = Art()
    box(a, 1, 2, 14, 14, W, C2, 4, lip=L1, right=C3, foot=C3)
    a.rect(5, 0, 10, 3, NV).rect(6, 1, 9, 2, G2).rect(6, 3, 9, 3, W)
    a.rect(3, 8, 11, 12, NV)
    for x in (4, 6, 8, 10):
        a.rect(x, 9, x, 12, G1)
    return a


def sacks():
    """the first set's heap, in General's straw colours with a brown outline"""
    a = Art()
    for x, y in ((6, 0), (0, 5), (7, 7)):
        depth.extrude(a, x, y, depth.oval(9, 6), 3, [B1], [B2, B3], B4, B4, lip=B2)
        a.rect(x + 3, y + 2, x + 5, y + 2, B3).put(x + 4, y + 1, B4)
    return a


def console(kind):
    """1 x 2 pieces that stand in a row: a long desk, its monitors set back on it"""
    a = Art(16, 32)
    a.rect(0, 10, 15, 30, NV).rect(0, 11, 15, 20, L1).rect(0, 11, 15, 12, W).rect(0, 20, 15, 20, W).rect(0, 22, 15, 29, L2).rect(0, 28, 15, 29, S1)
    a.rect(15, 22, 15, 29, NV)
    a.rect(3, 24, 11, 26, NV).rect(4, 25, 10, 25, L1)
    if kind in "lr":
        x = 0 if kind == "l" else 15
        a.rect(x, 10, x, 30, NV)
        a.rect(4, 13, 11, 18, W).rect(4, 18, 11, 18, G2)
        for y in (14, 16):
            a.rect(5, y, 9, y, G3)
        if kind == "r":
            a.rect(4, 13, 11, 18, YE).rect(4, 18, 11, 18, G4).rect(5, 14, 9, 14, W)
        return a
    a.rect(1, 1, 14, 17, NV).rect(2, 2, 13, 4, W).rect(2, 5, 13, 16, G1).rect(13, 5, 13, 16, G3).rect(3, 6, 12, 14, NV)
    if kind == "radar":
        disc(a, "..cccc..\n.c.l..c.\nc..l...c\nc..ll..c\nc....l.c\n.c....c.\n..cccc..", {"c": C2, "l": C1}, 4, 7)
    if kind == "list":
        for y, w, c in ((7, 6, C1), (9, 4, YE), (11, 7, C1), (13, 3, C1)):
            a.rect(4, y, 3 + w, y, c)
    if kind == "map":
        a.rect(4, 7, 11, 13, C3)
        disc(a, ".ww.....\nwwww....\n.ww..ww.\n....wwww\n....www.\n.w......", {"w": C1}, 4, 7)
        a.put(9, 10, OR)
    if kind == "radio":
        a.rect(3, 6, 12, 14, L2)
        for x, c in ((4, YE), (8, YE)):
            a.rect(x, 7, x + 3, 9, NV).rect(x + 1, 7, x + 2, 8, c)
        for x in range(4, 12, 2):
            a.put(x, 11, OR), a.put(x, 13, W)
    a.rect(3, 18, 12, 19, G2)
    for x in range(3, 13, 2):
        a.put(x, 18, S1)
    return a


def mesh(part):
    """the first set's cage, unchanged in shape: h, post, v, gate and the corners, in vanilla's greys with a navy foot"""
    import art_cargo
    c = art_cargo.C
    return recolour(art_cargo.mesh(part), {c.SM: G3, c.SL: G1, c.SH: W, c.SD: G4, c.IN: NV, c.Y: Y2, c.OX: O3})


def rack(kind):
    """the first set's server racks (a: shelves of lamps; b: a screen between two slots) on the vanilla cabinet's box: a full cell
    wide and 24 px tall, so a row of them closes up. Vanilla's own dials are Facility 560/568 and 561/569"""
    a = Art(16, 32)
    a.rect(0, 0, 15, 23, NV).rect(1, 1, 14, 4, W).rect(1, 5, 14, 6, L1).rect(1, 7, 14, 20, L2).rect(1, 21, 14, 22, G3)
    a.put(2, 22, NV), a.put(13, 22, NV)                                                    # vanilla's feet
    if kind == "a":
        for j, y in enumerate((8, 12, 16)):
            a.rect(2, y, 13, y + 2, S1)
            for x, c in ((3, GN), (5, YE if j == 1 else GN), (7, GN)):
                a.put(x, y + 1, c)
            a.rect(9, y + 1, 12, y + 1, L2)
        return a
    for y, c in ((8, YE), (18, OR)):
        a.rect(2, y, 13, y, S1).rect(2, y + 2, 13, y + 2, S1).rect(12, y + 1, 13, y + 1, c)
    return a.rect(2, 12, 13, 16, S1).rect(3, 13, 12, 15, NV).rect(4, 14, 8, 14, GN)


def lab_machine():
    return lift(FAC, [[603, 604], [648, 649], [656, 657]])
