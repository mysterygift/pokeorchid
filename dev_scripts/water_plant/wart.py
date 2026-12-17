"""New art for the new water plant: first pass of the few pieces the game hasn't got. Colours all come out of palettes that exist
(Tosa Port's warehouse steel, General's earth)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(1, os.path.join(HERE, "..", "desalination_plant"))
from PIL import Image  # noqa: E402

# the warehouse's palette (gTileset_TosaPort 12)
INK, NAVY, BL1, BL2, BL3, BL4 = (64, 72, 104), (40, 48, 88), (64, 112, 160), (104, 160, 208), (152, 200, 232), (208, 232, 248)
G1, G2, G3, WHITE, GD = (136, 144, 168), (184, 192, 208), (216, 224, 232), (248, 248, 248), (96, 104, 136)
YEL, LAMP = (248, 200, 40), (248, 208, 88)
# General's earth
E1, E2, E3, E4, E5 = (189, 148, 139), (156, 115, 115), (131, 90, 90), (98, 65, 82), (222, 180, 164)
SHADOW = __import__("art_depth").SHADOW
DARKER = {G2: G1, G3: G2, G1: GD, WHITE: G3, GD: INK, BL3: BL2, BL4: BL3, BL2: BL1, BL1: INK, NAVY: NAVY, INK: NAVY}


def new(w, h):
    return Image.new("RGBA", (w, h), (0, 0, 0, 0))


def box(im, x0, y0, x1, y1, c):
    """corners included"""
    im.paste(tuple(c) + (255,), (x0, y0, x1 + 1, y1 + 1))


def dot(im, x, y, c):
    if 0 <= x < im.width and 0 <= y < im.height:
        im.putpixel((x, y), tuple(c) + (255,))


def window(lit):
    """12 x 10, low on the ribbed wall"""
    im = new(16, 16)
    box(im, 2, 3, 13, 13, INK)
    box(im, 3, 4, 12, 11, LAMP if lit else BL2)
    box(im, 3, 4, 12, 4, (YEL if lit else BL1))
    if lit:
        box(im, 4, 6, 6, 7, WHITE)
    else:
        for i in range(4):
            dot(im, 4 + i, 9 - i, BL4), dot(im, 5 + i, 9 - i, BL4)
    box(im, 7, 4, 8, 11, G3)
    box(im, 2, 12, 13, 12, WHITE), box(im, 2, 13, 13, 13, G1)
    return im


def roof_back(w):
    """the far edge of the roof: a lit cap where the sheets stop"""
    im = new(w, 16)
    box(im, 1, 12, w - 2, 12, BL4), box(im, 0, 13, w - 1, 14, BL3), box(im, 0, 15, w - 1, 15, BL1)
    return im


def entrance(state):
    """64 x 64 (four squares, drawn half a square in, so it's three wide and centred): a white porch standing out from the wall.
    You see its whole flat top, then its front: the waves, then glass doors"""
    im = new(64, 64)
    x0, x1 = 8, 55
    top, lip, foot = 6, 24, 63
    # the flat top, corners cut
    for y in range(top, lip + 1):
        c = max(0, 4 - (y - top))
        box(im, x0 + c, y, x1 - c, y, G2)
    for y in range(top, top + 5):
        c = max(0, 4 - (y - top))
        dot(im, x0 + c, y, WHITE), dot(im, x1 - c, y, G1)
    box(im, x0 + 4, top, x1 - 4, top, WHITE)
    box(im, x0, top + 4, x0, lip, WHITE), box(im, x1, top + 4, x1, lip, G1)
    box(im, x0 + 3, top + 5, x1 - 3, lip - 3, G1), box(im, x0 + 4, top + 6, x1 - 4, lip - 3, G2)       # the roof sits a little below its rim
    # the front
    box(im, x0, lip, x1, lip + 1, WHITE)
    box(im, x0, lip + 2, x1, lip + 13, BL1), box(im, x0, lip + 14, x1, lip + 14, INK)
    for x in range(x0 + 2, x1 - 1):                                                                     # two lines of waves on the band
        dot(im, x, lip + 5 + (0, 0, 1, 2, 2, 2, 1, 0)[x % 8], BL4)
        dot(im, x, lip + 9 + (2, 2, 1, 0, 0, 0, 1, 2)[x % 8], BL3)
    box(im, 28, lip + 3, 35, lip + 12, BL1)                                                             # a drop in the middle
    for j, (a, z) in enumerate(((31, 32), (31, 32), (30, 33), (30, 33), (29, 34), (29, 34), (29, 34), (30, 33))):
        box(im, a, lip + 4 + j, z, lip + 4 + j, WHITE if j < 6 else BL4)
    y = lip + 15
    box(im, x0, y, x1, foot, G3)
    box(im, x0, y, x1, y + 1, G1)                                                                       # under the canopy
    box(im, x0, y, x0, foot, WHITE), box(im, x1 - 1, y, x1, foot, G1)
    box(im, x0, foot, x1, foot, INK)
    for a in (x0 + 4, x1 - 13):                                                                         # a pane each side
        box(im, a, y + 6, a + 9, foot - 5, INK), box(im, a + 1, y + 7, a + 8, foot - 6, LAMP if state == "open" else BL2)
        if state != "open":
            for i in range(4):
                dot(im, a + 2 + i, foot - 8 - i, BL4), dot(im, a + 3 + i, foot - 8 - i, BL4)
    box(im, 24, y + 3, 39, foot, INK)
    if state == "open":
        box(im, 25, y + 4, 38, foot, NAVY), box(im, 25, y + 4, 27, foot, BL3), box(im, 36, y + 4, 38, foot, BL2)
        box(im, 28, foot - 5, 35, foot, LAMP)
    else:
        box(im, 25, y + 4, 38, foot - 1, BL2), box(im, 31, y + 4, 32, foot, INK)
        for a in (26, 34):
            for i in range(4):
                dot(im, a + i, foot - 5 - i, BL4), dot(im, a + i, foot - 4 - i, BL3)
    return im


def peg():
    im = new(16, 16)
    box(im, 7, 5, 8, 13, (222, 180, 115)), box(im, 8, 6, 8, 13, (197, 131, 65)), box(im, 7, 4, 8, 4, (246, 230, 172))
    box(im, 7, 14, 10, 14, SHADOW)
    box(im, 9, 5, 12, 7, (238, 57, 32)), dot(im, 12, 6, (115, 197, 164)), box(im, 9, 7, 11, 7, (197, 82, 16))
    return im


def string(w):
    im = new(w, 16)
    for x in range(1, w - 1):
        sag = 1 if 8 < x % 64 < 56 else 0
        dot(im, x, 7 + sag, WHITE if x % 4 < 3 else G2)
    return im


def trench(w, h):
    """a hole with straight sides, for the footings: the far side shows, and a shuttered floor"""
    W, H = w * 16, h * 16
    im = new(W, H)
    box(im, 2, 1, W - 3, H - 3, E4)
    box(im, 4, 3, W - 5, 16, E3)                                            # the far side, in shade
    for x in range(4, W - 4):
        if x % 16 in (3, 4):
            box(im, x, 5, x, 15, E4)
        if x % 8 < 5:
            dot(im, x, 3, E2)
    box(im, 4, 17, W - 5, H - 5, E2)                                        # the floor
    box(im, 4, 17, 7, H - 5, E3)                                            # shade off the left side
    box(im, 4, 17, W - 5, 18, E3)
    for x in range(29, W - 12):                                             # rows of footings already poured
        for y in (28, 52):
            if (x - 29) % 32 < 22:
                box(im, x, y, x, y + 4, G2), box(im, x, y + 5, x, y + 7, G1), dot(im, x, y, G3), dot(im, x, y + 8, E3)
    box(im, 2, H - 4, W - 3, H - 3, E5), box(im, W - 4, 1, W - 3, H - 3, E1), box(im, 2, 0, W - 3, 0, E5)
    return im


def heap():
    """dug earth, 2 x 2 squares"""
    im = new(32, 32)
    for y in range(6, 29):
        half = int((1 - ((28 - y) / 23) ** 1.6) * 15) + 1
        for x in range(16 - half, 16 + half):
            u = (x - 16) / half
            c = E5 if u < -.45 and y < 20 else E1 if u < .05 else E2 if u < .6 else E3
            if (x * 7 + y * 5) % 23 == 0:
                c = {E5: E1, E1: E2, E2: E3, E3: E4}[c]
            dot(im, x, y, c)
    for x in range(3, 30):
        dot(im, x, 29, SHADOW)
    for y in range(14, 29):
        half = int((1 - ((28 - y) / 23) ** 1.6) * 15) + 1
        for k in range(2):
            dot(im, 16 + half + k, y, SHADOW)
    return im


def open_top(W, H):
    """looking down into the building before its roof goes on: the far wall's inside, the floor, and the roof beams across"""
    im = new(W, H)
    box(im, 0, 0, W - 1, H - 1, INK)
    box(im, 0, 0, W - 1, 2, WHITE), box(im, 0, 3, W - 1, 3, G1)             # the top of the far wall
    box(im, 4, 4, W - 5, 33, GD)                                            # its inside, ribbed, in shade
    for x in range(4, W - 4):
        if x % 4 == 1:
            box(im, x, 4, x, 33, G1)
    box(im, 4, 34, W - 5, 34, INK)
    box(im, 4, 35, W - 5, H - 5, G1)                                        # floor
    box(im, 4, 35, W - 5, 38, GD), box(im, 4, 35, 9, H - 5, GD)
    for x in range(40, W - 8, 48):
        box(im, x, 39, x, H - 5, GD)
    for a in (0, W - 4):                                                    # the side walls' tops
        box(im, a, 0, a + 3, H - 1, G3), box(im, a, 0, a, H - 1, WHITE), box(im, a + 3, 3, a + 3, H - 1, G1)
    for y in (12, 38, 64):                                                  # beams from side to side, each with the shade it throws
        box(im, 4, y + 9, W - 5, y + 10, INK if y < 30 else GD)
        box(im, 2, y, W - 3, y + 1, BL4), box(im, 2, y + 2, W - 3, y + 4, BL2), box(im, 2, y + 5, W - 3, y + 5, BL1), box(im, 2, y + 6, W - 3, y + 6, INK)
        for x in range(16, W - 8, 32):
            dot(im, x, y + 3, WHITE), dot(im, x + 1, y + 3, NAVY)
    for x in range(36, W - 20, 64):                                         # and two joists the other way
        box(im, x, 18, x + 3, 37, BL2), box(im, x, 18, x, 37, BL4), box(im, x + 3, 18, x + 3, 37, BL1)
        box(im, x, 44, x + 3, 63, BL2), box(im, x, 44, x, 63, BL4), box(im, x + 3, 44, x + 3, 63, BL1)
    return im


def wall_top(W):
    """the near wall's top edge, over its first row"""
    im = new(W, 16)
    box(im, 0, 8, W - 1, 9, WHITE), box(im, 0, 10, W - 1, 11, G3), box(im, 0, 12, W - 1, 12, G1)
    for x in range(W):                                                      # ribs on down to the next row
        box(im, x, 13, x, 15, G3 if x % 4 < 2 else G2)
    box(im, 0, 8, 0, 15, WHITE), box(im, W - 1, 10, W - 1, 15, GD)
    return im


def doorway():
    """48 x 32: the hole for the doors, boards across it"""
    im = new(48, 32)
    box(im, 14, 6, 33, 31, INK), box(im, 16, 8, 31, 31, NAVY)
    for y, d in ((13, 1), (22, -1)):
        for x in range(12, 36):
            k = y + d * (x - 24) // 8
            box(im, x, k, x, k, (246, 230, 172)), box(im, x, k + 1, x, k + 2, (222, 180, 115)), dot(im, x, k + 3, (197, 131, 65))
    return im


def scaffold(w):
    """poles and planks against the wall, w squares long and 3 high"""
    W = w * 16
    im = new(W, 52)
    for y in (14, 32):                                                     # planks, seen from above, on two levels
        box(im, 0, y, W - 1, y + 3, (222, 180, 115)), box(im, 0, y, W - 1, y, (246, 230, 172)), box(im, 0, y + 4, W - 1, y + 4, (197, 131, 65)), box(im, 0, y + 5, W - 1, y + 5, INK)
        for x in range(12, W, 24):
            box(im, x, y + 1, x, y + 4, (197, 131, 65))
    for x in [1] + list(range(16, W - 4, 16)) + [W - 3]:
        box(im, x, 4, x, 50, WHITE), box(im, x + 1, 4, x + 1, 50, GD)
    box(im, 1, 8, W - 2, 8, G3), box(im, 1, 9, W - 2, 9, GD)
    for x in [1] + list(range(16, W - 4, 16)) + [W - 3]:
        box(im, x, 51, x + 3, 51, SHADOW)
    return im


def shaft():
    """48 x 48: a well being dug. A round hole with a brick lip, and a tripod with a pulley over it"""
    im = new(48, 48)
    cx, cy = 24, 32
    for y in range(48):
        for x in range(48):
            u = ((x + .5 - cx) / 17) ** 2 + ((y + .5 - cy) / 10) ** 2
            v = ((x + .5 - cx) / 13) ** 2 + ((y + .5 - cy - .5) / 7) ** 2
            if v <= 1:
                dot(im, x, y, NAVY if y > cy - 2 else INK if y > cy - 4 else E4)
            elif u <= 1:
                a = int((x + (4 if y > cy else 0)) % 6)
                dot(im, x, y, (G3 if x < cx - 6 else G2) if a else G1)
            elif ((x + .5 - cx) / 17) ** 2 + ((y + .5 - cy - 4) / 10) ** 2 <= 1:
                dot(im, x, y, GD if (x % 6) else INK)
    for (x0, y0), (x1, y1) in (((24, 4), (5, 38)), ((24, 4), (43, 38)), ((24, 4), (24, 22))):     # three poles
        n = max(abs(x1 - x0), abs(y1 - y0))
        for k in range(n + 1):
            x, y = round(x0 + (x1 - x0) * k / n), round(y0 + (y1 - y0) * k / n)
            dot(im, x, y, (246, 230, 172)), dot(im, x + 1, y, (222, 180, 115)), dot(im, x + 2, y, (197, 131, 65))
    box(im, 22, 3, 28, 5, (123, 98, 65))
    box(im, 23, 6, 27, 10, G1), box(im, 24, 7, 26, 9, INK), dot(im, 24, 7, WHITE)
    box(im, 25, 11, 25, 31, G3)
    box(im, 22, 28, 28, 33, GD), box(im, 22, 28, 28, 29, G3), box(im, 22, 30, 23, 33, G1)
    return im
