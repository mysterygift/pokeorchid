"""New art for the water plant, SECOND PASS: perspective, then brought into line with vanilla Emerald. Same jobs as wart.py.

The rules are the Desalination Plant's (dev_scripts/desalination_plant/art_gen3.py): a crisp slate outline, three or four flat shades in broad bands, nothing
smaller than two pixels, light from the top left, whole tops showing. Where the game has the thing already, it's used as it is."""
import wart
import depth
import art_gen3 as g3
from art import Art, rect
from art_depth import SHADOW, shade
from wart import INK, NAVY, BL1, BL2, BL3, BL4, G1, G2, G3, WHITE, GD, E1, E2, E3, E4, E5

BOARD, BOARD2, BARK = (246, 230, 172), (222, 180, 115), (131, 90, 82)
RED, RED2 = (238, 57, 32), (172, 57, 49)
# General's pond banks, with earth where the water was: a hole dug in the ground, seen the way the game draws every bank
DUG = {(115, 189, 246): E2, (74, 115, 172): E3, (65, 106, 164): E3}


def peg():
    """a post you can see the top of, and a flag"""
    a = Art(16, 16)
    rect(a, 5, 3, 10, 14, BARK)
    rect(a, 6, 4, 9, 6, BOARD), rect(a, 6, 7, 9, 13, BOARD2), rect(a, 8, 7, 9, 13, (197, 131, 65))
    rect(a, 10, 6, 15, 11, RED2), rect(a, 10, 7, 14, 10, RED)
    shade(a, {(x, y) for x in range(8, 14) for y in (14, 15)})
    return a.image()


def string(w):
    """tape, two pixels deep, red and white like the barriers"""
    a = Art(w, 16)
    for x in range(w):
        s = 1 if 10 < x % 48 < 38 else 0
        c = RED if x // 4 % 2 else WHITE
        rect(a, x, 8 + s, x, 9 + s, c), a.put(x, 10 + s, RED2 if x // 4 % 2 else G1)
    return a.image()


def footing(w=28):
    """a block of concrete standing in the trench: top, front, outline"""
    a = Art(w + 4, 16)
    depth.extrude(a, 1, 1, depth.slab(w, 7, 1), 5, [G3], [G2], INK, INK, lip=WHITE)
    for x in range(5, w - 2, 8):
        rect(a, x, 4, x + 1, 5, INK), rect(a, x, 3, x + 1, 3, GD)
    shade(a, {(x, y) for x in range(3, w + 4) for y in range(13, 15)})
    return a.image()


def heap():
    """a cone of loose earth: the ridge runs down the middle, lit on the left and dark on the right, and the edge between them is broken"""
    a = Art(32, 32)
    half = (2, 3, 4, 5, 5, 6, 7, 7, 8, 9, 9, 10, 11, 12, 12, 13, 14, 14, 15, 15, 15, 14, 12, 8)
    wob = (0, 0, 1, 1, 2, 2, 0, 0, -2, -2, -1, -1, 1, 1, 3, 3, 1, 1, -1, -1, 0, 0, 1, 1)
    for k, h in enumerate(half):
        y = 5 + k
        for x in range(16 - h, 16 + h):
            u = x - 16 - wob[k]
            a.put(x, y, E5 if u < -h * .55 and k < 17 else E1 if u < 0 else E2 if u < h * .6 else E3)
    for x, y, c in ((9, 19, E2), (12, 13, E2), (6, 23, E2), (19, 15, E3), (21, 21, E3), (17, 24, E3), (12, 25, E2), (24, 25, E4)):
        rect(a, x, y, x + 2, y + 1, c)
    for x, y in ((0, 26), (28, 25)):
        rect(a, x, y, x + 3, y + 3, E3), rect(a, x, y, x + 2, y + 1, E1)
    g3.ink(a, E4, E3)
    shade(a, {(x, y) for x in range(6, 32) for y in range(22, 30)})
    return a.image()


def open_top(W, H):
    """the building before its roof: thick walls with lit tops, the inside of the far wall, a concrete floor with its shade, and three steel beams"""
    a = Art(W, H)
    rect(a, 0, 0, W - 1, H - 1, INK)
    rect(a, 8, 8, W - 9, 27, G1)                                            # the inside of the far wall, ribs two wide
    for x in range(8, W - 8, 4):
        rect(a, x, 8, x + 1, 27, GD)
    rect(a, 8, 8, W - 9, 9, GD), rect(a, 8, 27, W - 9, 27, INK)
    rect(a, 8, 28, W - 9, H - 1, G2)                                        # floor
    rect(a, 8, 28, W - 9, 31, G1), rect(a, 8, 28, 13, H - 1, G1)
    for x in range(40, W - 8, 32):
        rect(a, x, 32, x, H - 1, G1)
    rect(a, 1, 1, W - 2, 6, WHITE), rect(a, 1, 5, W - 2, 6, G3)             # tops of the walls: far, left, right
    rect(a, 1, 1, 6, H - 1, WHITE), rect(a, 5, 6, 6, H - 1, G3)
    rect(a, W - 7, 6, W - 2, H - 1, G3), rect(a, W - 7, 6, W - 6, H - 1, WHITE), rect(a, W - 3, 2, W - 2, H - 1, G2)
    for y in (14, 38, 62):
        if y + 14 < H:
            rect(a, 8, y + 10, W - 9, y + 12, GD if y < 20 else G1)         # what it throws on the wall and the floor
        rect(a, 3, y, W - 4, y + 8, INK), rect(a, 4, y + 1, W - 5, y + 2, BL4), rect(a, 4, y + 3, W - 5, y + 5, BL3), rect(a, 4, y + 6, W - 5, y + 7, BL1)
        for x in range(20, W - 8, 32):
            rect(a, x, y + 3, x + 1, y + 4, INK)
    return a.image()


def wall_top(W):
    a = Art(W, 16)
    rect(a, 0, 5, W - 1, 5, INK), rect(a, 1, 6, W - 2, 9, WHITE), rect(a, 1, 10, W - 2, 11, G3), rect(a, 0, 12, W - 1, 12, INK)
    for x in range(W):
        rect(a, x, 13, x, 15, G3 if x % 4 < 2 else G2)
    for x in (0, W - 1):
        rect(a, x, 6, x, 15, INK)
    return a.image()


def doorway():
    a = Art(48, 32)
    rect(a, 13, 4, 34, 31, INK), rect(a, 15, 6, 32, 31, NAVY)
    for y, d in ((11, 1), (21, -1)):
        for x in range(10, 38):
            k = y + d * ((x - 24) // 6)
            for i, c in enumerate((BARK, BOARD, BOARD, BOARD2, BARK)):
                a.put(x, k + i, BARK if x in (10, 37) else c)
    return a.image()


def weir(state):
    """48 x 32: a concrete sill across the step between the two beds. Its whole top shows, then the drop. state: dry, full, or green (the visitor centre's)"""
    a = Art(48, 32)
    side = [G2, G1]
    for x0, w in ((1, 11), (36, 11)):                                        # two blocks, and the sill between
        depth.extrude(a, x0, 1, depth.slab(w, 12, 1), 15, [G3], side, INK, INK, lip=WHITE)
    rect(a, 12, 4, 35, 27, INK)
    if state == "dry":
        rect(a, 12, 5, 35, 11, G2), rect(a, 12, 10, 35, 11, G3), rect(a, 12, 12, 35, 26, G1), rect(a, 12, 12, 35, 13, GD)
        for x in (20, 28):
            rect(a, x, 14, x + 1, 26, GD)
    else:
        S1, S2, S3 = (115, 189, 246), (164, 213, 246), (74, 115, 172)
        rect(a, 12, 4, 35, 10, S1), rect(a, 12, 9, 35, 11, WHITE)
        for x in range(12, 36):
            rect(a, x, 12, x, 25, (S2, S2, S1, S1, WHITE, WHITE, S1, S1)[(x - 12) % 8])
        for x in range(12, 36, 8):
            rect(a, x + 2, 16, x + 3, 22, S3)
        rect(a, 10, 25, 37, 28, WHITE)
        for x in range(10, 38, 6):
            rect(a, x, 24, x + 2, 24, WHITE), rect(a, x + 3, 29, x + 5, 29, WHITE)
    return a.image()


def culvert(state):
    """32 x 20: where the water comes out from under the road, a stone mouth with its top showing"""
    a = Art(32, 20)
    depth.extrude(a, 1, 0, depth.slab(30, 6, 1), 11, [G3], [G2, G1], INK, INK, lip=WHITE)
    rect(a, 8, 8, 23, 17, INK), rect(a, 10, 10, 21, 17, NAVY)
    if state != "dry":
        rect(a, 10, 13, 21, 19, BL1), rect(a, 10, 13, 21, 14, BL3)
        rect(a, 8, 17, 23, 18, WHITE)
    return a.image()


def sluice():
    """32 x 16: the little gate at the foot of the lower bed, with a wheel"""
    a = Art(32, 16)
    depth.extrude(a, 1, 3, depth.slab(30, 5, 1), 6, [G3], [G2, G1], INK, INK, lip=WHITE)
    rect(a, 13, 0, 18, 8, INK), rect(a, 14, 1, 17, 7, RED2), rect(a, 14, 1, 16, 3, RED)
    return a.image()


def headwall():
    """32 x 32: the intake in the pool. A concrete box with a grille, standing in the water, and the pipe going back from it"""
    a = Art(32, 32)
    for x, c in zip(range(9, 23), (INK, BL1, BL3, BL4, BL4, BL3, BL3, BL2, BL2, BL2, BL1, BL1, BL1, INK)):
        rect(a, x, 12, x, 31, c)
    rect(a, 7, 25, 24, 29, INK), rect(a, 8, 26, 23, 28, BL2), rect(a, 8, 26, 14, 27, BL4)
    depth.extrude(a, 2, 1, depth.slab(28, 9, 1), 8, [G3], [G2, G1], INK, INK, lip=WHITE)
    return a.image()


def window(green=False):
    a = Art(16, 16)
    rect(a, 1, 2, 14, 13, INK), rect(a, 2, 3, 13, 11, BL2), rect(a, 2, 3, 13, 4, BL1), rect(a, 2, 12, 13, 12, WHITE)
    for i in range(4):
        rect(a, 4 + i, 9 - i, 5 + i, 9 - i, BL4)
    rect(a, 7, 3, 8, 11, G3)
    return a.image()


# the Reserve's own timber (gTileset_TosaReserveShrines, palette of 0x360 to 0x36C)
T0, T1, T2, T3, T4 = (255, 197, 148), (222, 148, 115), (172, 98, 90), (106, 82, 82), (74, 57, 49)
LEAF, LEAF2, LEAF3 = (148, 230, 98), (74, 156, 57), (41, 98, 49)


def lodge():
    """80 x 32: what stands under the thatch. Log posts, a board wall set back in its shade, windows, and green double doors"""
    a = Art(80, 32)
    rect(a, 2, 0, 77, 31, T4), rect(a, 4, 0, 75, 29, T2)
    rect(a, 4, 0, 75, 4, T4)                                                # the thatch's shade
    for x in range(4, 76, 6):
        rect(a, x, 5, x + 3, 27, T1)
    rect(a, 4, 28, 75, 29, T3)
    for x in (11, 57):                                                      # windows
        rect(a, x, 8, x + 11, 20, T4), rect(a, x + 1, 9, x + 10, 17, BL2), rect(a, x + 1, 9, x + 10, 10, BL1), rect(a, x + 1, 18, x + 10, 19, T0)
        for i in range(4):
            rect(a, x + 3 + i, 15 - i, x + 4 + i, 15 - i, BL4)
    rect(a, 30, 5, 49, 31, T4), rect(a, 31, 6, 48, 31, LEAF3)
    for x in (32, 41):
        rect(a, x, 7, x + 6, 30, LEAF2), rect(a, x, 7, x + 1, 30, LEAF), rect(a, x + 1, 10, x + 5, 18, BL1), rect(a, x + 2, 11, x + 4, 17, BL3)
    rect(a, 38, 21, 41, 22, T0)
    for x in (0, 24, 50, 74):                                               # posts in front of it all
        rect(a, x, 0, x + 5, 31, T4), rect(a, x + 1, 2, x + 2, 30, T0), rect(a, x + 3, 2, x + 4, 30, T1)
        rect(a, x + 1, 0, x + 4, 1, T2)
    return a.image()


def shaft():
    """48 x 48: a well being dug. A brick lip you look down into, and three thick poles with a pulley"""
    a = Art(48, 48)
    out, hole = depth.oval(36, 22), {(x + 5, y + 4) for x, y in depth.oval(26, 14)}
    for k in range(6):                                                      # the lip's side
        for x, y in out:
            a.put(6 + x, 21 + y + k, G1 if (x // 6 + k // 3) % 2 else (160, 168, 188))
    for x, y in out:
        a.put(6 + x, 20 + y, G3 if x < 22 else G2)
    for x, y in hole:
        a.put(6 + x, 20 + y, NAVY if (x, y - 4) in hole else E4 if (x, y - 2) in hole else E3)
    for x, y in depth.ring(hole):
        a.put(6 + x, 20 + y, INK)
    g3.ink(a, INK, INK)
    for (x0, y0), (x1, y1) in (((23, 3), (5, 38)), ((23, 3), (40, 38))):
        n = y1 - y0
        for k in range(n + 1):
            x, y = round(x0 + (x1 - x0) * k / n), y0 + k
            for i, c in enumerate((BARK, BOARD, BOARD2, BARK)):
                a.put(x + i, y, c)
    rect(a, 20, 1, 29, 7, BARK), rect(a, 21, 2, 28, 6, BOARD2), rect(a, 21, 2, 28, 3, BOARD)
    rect(a, 24, 8, 25, 27, INK)
    rect(a, 20, 25, 29, 32, INK), rect(a, 21, 26, 28, 31, G2), rect(a, 21, 26, 28, 27, WHITE), rect(a, 21, 28, 22, 31, G3)
    shade(a, {(x, y) for x in range(12, 46) for y in range(42, 48) if (x - 26) ** 2 / 330 + (y - 38) ** 2 / 80 < 1})
    return a.image()
