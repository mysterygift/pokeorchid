"""Villa de Pula's four rooms: hall, lounge, bedroom and trophy room, and the furniture dealer's showroom, which is drawn from the same set.
Nothing here touches a tileset or a map: villa_install.py does that, from the same drawings.

Two passes, as the owner asks for new tiles: PASS 1 is the plain drawing, PASS 2 adds perspective, shading and colour.
The colours are the villa's own from outside (houses.py): white plaster, cedar slats, dark metal, plus the sea.
Run:   .venv/bin/python -B dev_scripts/battle_resort/villa_rooms.py   -> mockups/v1_*.png
Secret base limits: 16 x 16 cells at most, 16 pieces of furniture, and the blocks start at 0x344 as the cottage's do.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
from PIL import Image, ImageDraw                                        # noqa: E402

BLACK = (0, 0, 0)
W1, W2, W3, W4 = (246, 246, 238), (230, 230, 222), (205, 205, 213), (164, 164, 189)      # plaster
C1, C2, C3, C4 = (222, 164, 106), (189, 123, 74), (148, 90, 57), (98, 57, 41)            # cedar
F1, F2, F3, F4 = (246, 222, 189), (238, 205, 172), (222, 189, 148), (197, 156, 123)      # the floor: pale boards
D1, D2 = (74, 74, 98), (41, 49, 74)                                                      # metal
S1, S2, S3 = (131, 172, 246), (98, 139, 230), (82, 106, 213)                             # the sea, the colour it is outside
A1, A2, A3 = (238, 246, 255), (205, 230, 255), (172, 213, 246)                           # sky and glare
P1, P2 = (115, 222, 222), (74, 189, 205)                                                 # the pool
L1, L2, L3, L4 = (255, 255, 255), (222, 230, 246), (180, 189, 222), (131, 139, 180)      # linen
B1, B2, B3 = (98, 148, 172), (65, 106, 139), (49, 74, 106)                               # the bed's throw
G1, G2, G3 = (255, 238, 148), (238, 197, 74), (180, 131, 41)                             # gold
R1, R2, R3 = (230, 90, 90), (180, 49, 65), (115, 32, 57)                                 # ribbons
T1, T2, T3 = (213, 213, 205), (189, 189, 189), (156, 156, 164)                           # stone

PALS = {                                                                 # 6 and 11 belong to the secret base furniture
    12: [BLACK, W1, W2, W3, W4, C1, C2, C3, C4, F1, F2, F3, F4, D1, D2],
    7: [BLACK, A1, A2, A3, S1, S2, S3, P1, P2, D1, D2, W2, W3, C3, C4],
    8: [BLACK, L1, L2, L3, L4, B1, B2, B3, C1, C2, C3, C4, D1, D2, W3],
    9: [BLACK, G1, G2, G3, R1, R2, R3, C1, C2, C3, C4, L1, B1, B2, D2],
    10: [BLACK, T1, T2, T3, W4, D1, D2, F1, F2, F3, F4, C3, C4, R2, R3],
}


class Room:
    """two layers: the shell (walls and floor) and what stands in front of it"""

    def __init__(self, w, h, shade):
        self.w, self.h, self.p = w, h, shade
        self.back, self.front = (Image.new("RGBA", (w * 16, h * 16)) for _ in range(2))
        self.b, self.f = self.back.load(), self.front.load()

    def rect(self, x0, y0, x1, y1, c, front=False):
        px = self.f if front else self.b
        for y in range(max(0, y0), min(self.h * 16 - 1, y1) + 1):
            for x in range(max(0, x0), min(self.w * 16 - 1, x1) + 1):
                px[x, y] = c + (255,)

    def floor(self, y0=2, y1=None):
        for y in range(y0 * 16, (y1 or self.h) * 16):
            for x in range(self.w * 16):
                b, n = y % 8, y // 8
                joint = x % 32 == (n % 4 * 12 + 5) % 32
                c = F3 if b == 7 or joint else F1 if b == 0 and self.p else F2
                if self.p and y < y0 * 16 + 4:                          # the wall's shade on the floor
                    c = F4 if y < y0 * 16 + 2 or b == 7 or joint else F3
                self.b[x, y] = c + (255,)

    def stone(self, y0, y1):
        """the step down inside the front door"""
        for y in range(y0 * 16, y1 * 16):
            for x in range(self.w * 16):
                n = (y - y0 * 16) // 8
                seam = (y - y0 * 16) % 8 == 7 or (x + n * 8) % 16 == 15
                self.b[x, y] = (T3 if seam else T1 if self.p and (x + n * 8) % 16 == 0 else T2) + (255,)
        if self.p:
            self.rect(0, y0 * 16 - 1, self.w * 16 - 1, y0 * 16 - 1, F1)   # the boards' lit edge, then their cut face
            self.rect(0, y0 * 16, self.w * 16 - 1, y0 * 16 + 2, C3)
            self.rect(0, y0 * 16 + 3, self.w * 16 - 1, y0 * 16 + 3, C4)
            self.rect(0, y0 * 16 + 4, self.w * 16 - 1, y0 * 16 + 5, T3)
        else:
            self.rect(0, y0 * 16, self.w * 16 - 1, y0 * 16 + 1, C3)

    def plaster(self, c0, c1):
        for y in range(32):
            for x in range(c0 * 16, c1 * 16 + 16):
                c = D1 if y < 2 else W3 if y >= 30 else W1
                if self.p:
                    c = D2 if y < 1 else D1 if y < 3 else W4 if y == 3 else W3 if y < 6 else W1 if y < 20 else W2 if y < 28 else C2 if y == 28 else C3 if y < 31 else C4
                self.b[x, y] = c + (255,)

    def slats(self, c0, c1, dark=False):
        """upright cedar slats: four pixels of wood, the gap between them in shadow"""
        a, b, c, d = (C2, C3, C4, D2) if dark else (C1, C2, C3, C4)
        for y in range(32):
            for x in range(c0 * 16, c1 * 16 + 16):
                k = x % 4
                v = D1 if y < 2 else (d if k == 3 else b)
                if self.p:
                    v = D2 if y < 1 else D1 if y < 3 else d if y < 5 or y == 31 else (a, b, b if y < 22 else c, d)[k]
                self.b[x, y] = v + (255,)

    def glass(self, c0, c1, pool=True):
        """sliding glass from the floor up, with the terrace, the pool and the sea behind it"""
        x0, x1 = c0 * 16, c1 * 16 + 15
        for y in range(32):
            for x in range(x0, x1 + 1):
                k = (x - x0) % 32
                c = A3 if y < 12 else S2 if y < 22 else P1 if pool and y < 28 else W3
                if self.p:
                    c = A2 if y < 6 else A1 if y < 11 else A3 if y == 11 else S1 if y < 14 else S2 if y < 18 else S3 if y < 21 else W2 if y < 23 else (P2 if y == 23 else P1) if pool and y < 28 else W2 if y < 29 else W3
                    if 14 <= y < 20 and (x * 3 + y * 5) % 23 < 3:
                        c = S1
                    if 6 < k < 26 and 4 < y < 28 and (x + y) % 32 in (0, 1, 4) and y > 4:
                        c = A1
                if y < 3 or y > 29 or k in (0, 31):
                    c = D1 if not self.p or y == 1 or k == 0 else D2
                self.b[x, y] = c + (255,)
        if self.p:                                                      # daylight on the boards, leaning right as the light does
            for y in range(34, 62):
                for x in range(x0, min(self.w * 16, x1 + 16)):
                    m = x - x0 - (y - 34) // 2
                    if 0 <= m <= x1 - x0 and 2 <= m % 32 < 30 and self.b[x, y][:3] in (F2, F3, F4):
                        self.b[x, y] = {F2: F1, F3: F2, F4: F3}[self.b[x, y][:3]] + (255,)

    def door(self, c, wide=1):
        """a sliding door: cedar, with a steel pull, set into the wall"""
        x0, x1 = c * 16 - (wide - 1) * 8, c * 16 + 15 + (wide - 1) * 8
        self.rect(x0, 4, x1, 31, D1)
        self.rect(x0 + 2, 6, x1 - 2, 31, C2)
        for x in range(x0 + 2, x1 - 1):
            for y in range(6, 32):
                i = min(x - x0 - 2, x1 - 2 - x) if wide > 1 else x - x0 - 2
                v = C2
                if self.p:
                    v = C4 if y < 8 else C3 if x == x1 - 2 or y == 31 else C1 if x == x0 + 2 else C2 if i % 5 else C3
                self.b[x, y] = v + (255,)
        if wide > 1:
            m = (x0 + x1) // 2
            self.rect(m, 6, m + 1, 31, D2)
            for x in (m - 4, m + 5):
                self.rect(x, 16, x, 23, W3 if not self.p else W1)
        else:
            self.rect(x1 - 5, 16, x1 - 5, 22, W3 if not self.p else W1)
        if self.p:
            self.rect(x0, 4, x1, 4, D2)
            self.rect(x0 + 2, 32, x1 - 2, 33, F4)

    def mat(self, c, wide=2):
        x0, y0, x1, y1 = c * 16 + 1, self.h * 16 - 15, (c + wide) * 16 - 2, self.h * 16 - 2
        self.rect(x0, y0, x1, y1, D1, True)
        self.rect(x0 + 1, y0 + 1, x1 - 1, y1 - 1, T3, True)
        if self.p:
            for y in range(y0 + 3, y1 - 2, 3):
                self.rect(x0 + 3, y, x1 - 3, y, D1, True)

    def shadow(self, x0, y0, x1, y1):
        """what a solid throws on the floor: a strip right and below, corners clipped"""
        if not self.p:
            return
        step = {F1: F3, F2: F3, F3: F4, T1: T3, T2: T3}
        for y in range(y0 + 3, y1 + 4):
            for x in range(x0 + 3, x1 + 4):
                if (x > x1 or y > y1) and 0 <= x < self.w * 16 and 0 <= y < self.h * 16 and self.b[x, y][:3] in step:
                    self.b[x, y] = step[self.b[x, y][:3]] + (255,)

    def shelf(self, x, y, w, h, deep, what):
        """low cedar cabinet or bookcase against the wall: its whole top, then the front set back between its sides"""
        self.shadow(x, y + deep, x + w - 1, y + h - 1)
        t = deep if self.p else 2
        self.rect(x, y, x + w - 1, y + t - 1, C1, True)
        self.rect(x, y + t, x + w - 1, y + h - 1, C3, True)
        if self.p:
            self.rect(x, y, x + w - 1, y, C2, True), self.rect(x + w - 1, y, x + w - 1, y + t - 1, C2, True)
            self.rect(x, y + t, x + w - 1, y + t, C4, True)
            self.rect(x + w - 1, y + t, x + w - 1, y + h - 1, C4, True), self.rect(x, y + t, x, y + h - 1, C2, True)
            self.rect(x, y + h - 1, x + w - 1, y + h - 1, C4, True)
        rows = (h - t) // 10
        for r in range(rows):
            yy = y + t + 2 + r * 10
            self.rect(x + 2, yy, x + w - 3, yy + 7, C4, True)
            what(x + 3, yy, w - 6, 7, r)

    def books(self, x, y, w, h, r):
        cols = (B1, L2, B3, C1, L3, B2)
        for i in range(0, w - 2, 3):
            n = (i // 3 + r * 2) % 6
            top = y + 1 + (i // 3 + r) % 2
            self.rect(x + i, top, x + i + 1, y + h, cols[n], True)
            if self.p:
                self.rect(x + i + 2, top, x + i + 2, y + h, C4, True)

    def prizes(self, x, y, w, h, r):
        for i, k in enumerate(range(x + 1, x + w - 6, 9)):              # cups and Battle Park symbols, turn about
            g = (G1, G2, G3) if (i + r) % 3 else (L1, B1, B2)
            if (i + r) % 2:
                self.rect(k, y + 1, k + 5, y + 4, g[1], True), self.rect(k + 2, y + 5, k + 3, y + 5, g[2], True), self.rect(k + 1, y + 6, k + 4, y + 6, g[2], True)
            else:
                self.rect(k + 1, y + 1, k + 4, y + 6, g[1], True), self.rect(k, y + 2, k + 5, y + 5, g[1], True)
            if self.p:
                self.rect(k + 1, y + 2, k + 1, y + 3, g[0], True), self.rect(k + 4, y + 3, k + 4, y + 4, g[2], True)

    def bed(self, x, y):
        """a low platform bed, its head against the slats"""
        w, h = 48, 48
        self.shadow(x, y + 12, x + w - 1, y + h - 1)
        self.rect(x, y, x + w - 1, y + h - 1, C3, True)
        self.rect(x + 2, y + (8 if self.p else 3), x + w - 3, y + h - (7 if self.p else 4), L2, True)
        if not self.p:
            self.rect(x + 4, y + 5, x + 22, y + 14, L1, True), self.rect(x + 25, y + 5, x + 43, y + 14, L1, True)
            self.rect(x + 2, y + 24, x + w - 3, y + h - 4, B2, True)
            return
        self.rect(x, y, x + w - 1, y + 1, C1, True), self.rect(x, y + 2, x + w - 1, y + 6, C2, True), self.rect(x, y + 7, x + w - 1, y + 7, C4, True)      # headboard: its top, its face
        self.rect(x, y + h - 6, x + w - 1, y + h - 6, C1, True), self.rect(x, y + h - 5, x + w - 1, y + h - 2, C3, True), self.rect(x, y + h - 1, x + w - 1, y + h - 1, C4, True)
        self.rect(x + w - 1, y + 2, x + w - 1, y + h - 1, C4, True)
        for px in (x + 4, x + 25):                                      # pillows, plump: lit above, shaded below
            self.rect(px + 1, y + 8, px + 17, y + 16, L1, True), self.rect(px, y + 9, px + 18, y + 15, L1, True)
            self.rect(px + 1, y + 15, px + 17, y + 16, L3, True), self.rect(px + 18, y + 10, px + 18, y + 15, L3, True), self.rect(px + 2, y + 17, px + 17, y + 17, L4, True)
        self.rect(x + 2, y + 21, x + w - 3, y + 21, L3, True), self.rect(x + 2, y + 22, x + w - 3, y + 24, L1, True), self.rect(x + 2, y + 25, x + w - 3, y + 25, L3, True)        # the sheet turned down
        self.rect(x + 2, y + 26, x + w - 3, y + 36, B1, True), self.rect(x + 2, y + 37, x + w - 3, y + h - 7, B2, True)     # the throw's top, then where it falls over the edge
        self.rect(x + 2, y + 37, x + w - 3, y + 37, B3, True), self.rect(x + w - 5, y + 26, x + w - 3, y + h - 7, B2, True)
        for k in range(x + 8, x + w - 8, 11):
            self.rect(k, y + 38, k, y + h - 7, B3, True)

    def ribbons(self, x, y, w):
        """a glass case of ribbons on the wall"""
        self.rect(x, y, x + w - 1, y + 19, C4, True)
        self.rect(x + 2, y + 2, x + w - 3, y + 17, D2, True)
        if self.p:
            self.rect(x, y, x + w - 1, y, C1, True), self.rect(x, y, x, y + 19, C2, True)
        for i, k in enumerate(range(x + 5, x + w - 8, 10)):
            a, b, c = ((R1, R2, R3), (B1, B2, D2), (G1, G2, G3))[i % 3]
            self.rect(k + 1, y + 4, k + 4, y + 9, b, True), self.rect(k, y + 5, k + 5, y + 8, b, True)
            self.rect(k + 1, y + 10, k + 1, y + 14, b, True), self.rect(k + 4, y + 10, k + 4, y + 14, b, True)
            self.rect(k + 2, y + 6, k + 3, y + 7, G1 if i % 3 != 2 else L1, True)
            if self.p:
                self.rect(k + 1, y + 4, k + 2, y + 4, a, True), self.rect(k, y + 5, k, y + 6, a, True), self.rect(k + 4, y + 13, k + 4, y + 14, c, True), self.rect(k + 5, y + 7, k + 5, y + 8, c, True)

    def console(self, c):
        """a narrow cabinet against the wall with the furniture catalogue lying open on it. One in every room, always the same"""
        x, y = c * 16, 20
        self.shadow(x + 1, y + 8, x + 14, y + 23)
        self.rect(x + 1, y, x + 14, y + 10, C1, True), self.rect(x + 1, y + 11, x + 14, y + 23, C3, True)
        if self.p:
            self.rect(x + 1, y, x + 14, y, C2, True), self.rect(x + 14, y, x + 14, y + 10, C2, True)
            self.rect(x + 1, y + 11, x + 14, y + 11, C4, True), self.rect(x + 1, y + 12, x + 1, y + 23, C2, True)
            self.rect(x + 14, y + 11, x + 14, y + 23, C4, True), self.rect(x + 1, y + 23, x + 14, y + 23, C4, True)
            self.rect(x + 3, y + 17, x + 12, y + 17, C4, True)                  # two drawers
            for yy in (14, 20):
                self.rect(x + 7, y + yy, x + 8, y + yy, D1, True)
        for x0 in (x + 2, x + 8):                                       # the two pages, with a picture and some lines on them
            self.rect(x0, y + 2, x0 + 5, y + 8, L1, True)
        if self.p:
            self.rect(x + 7, y + 2, x + 8, y + 8, L3, True), self.rect(x + 2, y + 9, x + 13, y + 9, C4, True), self.rect(x + 2, y + 1, x + 13, y + 1, C3, True)
            self.rect(x + 3, y + 3, x + 5, y + 5, B1, True), self.rect(x + 3, y + 5, x + 5, y + 5, B2, True), self.rect(x + 3, y + 7, x + 5, y + 7, L3, True)
            for yy in (3, 5, 7):
                self.rect(x + 10, y + yy, x + 12, y + yy, L4 if yy == 3 else L3, True)

    def sheeted(self, x, y, w, h, top):
        """furniture under a dust sheet. top: how much of it is the top"""
        self.shadow(x, y + top // 2, x + w - 1, y + h - 1)
        for j in range(h):
            for i in range(w):
                cut = max(0, 3 - j) if j < 3 else 0
                if i < cut or i >= w - cut or (j == h - 1 and (i // 3) % 3 == 0):
                    continue
                c = L2
                if self.p:
                    if j < top:
                        c = L3 if j == 0 or i >= w - 2 else L1
                    else:
                        c = (L2, L1, L2, L2, L3)[(i + (j - top) // 6) % 5] if i < w - 4 else L3
                        if j == top:
                            c = L3
                    if j >= h - 2 or i == w - 1:
                        c = L4
                elif i in (cut, w - 1 - cut) or j in (0, h - 1):
                    c = L4
                self.rect(x + i, y + j, x + i, y + j, c, True)

    def rug(self, c0, r0, c1, r1):
        x0, y0, x1, y1 = c0 * 16 + 2, r0 * 16 + 2, c1 * 16 + 13, r1 * 16 + 13
        self.rect(x0, y0, x1, y1, R3 if self.p else R2)
        self.rect(x0 + 2, y0 + 2, x1 - 2, y1 - 2, R2)
        if self.p:
            self.rect(x0 + 4, y0 + 4, x1 - 4, y0 + 4, R3), self.rect(x0 + 4, y1 - 4, x1 - 4, y1 - 4, R3), self.rect(x0 + 4, y0 + 4, x0 + 4, y1 - 4, R3), self.rect(x1 - 4, y0 + 4, x1 - 4, y1 - 4, R3)

    def image(self):
        im = self.back.copy()
        im.alpha_composite(self.front)
        return im


CHAIR, SOFA = (28, 28, 12), (60, 28, 12)                              # all at the same place on the grid, so they share blocks


def hall(p, dusty=False):
    r = Room(15, 11, p)
    r.floor(), r.stone(9, 11), r.plaster(0, 14)
    r.slats(4, 4), r.slats(10, 10)
    r.door(2), r.door(7, 3), r.door(12)
    r.console(4)
    r.mat(6, 3)
    if dusty:
        r.sheeted(34, 66, *CHAIR), r.sheeted(194, 66, *CHAIR)
    return r


def lounge(p, dusty=False):
    r = Room(16, 12, p)
    r.floor(), r.plaster(0, 15), r.slats(0, 1), r.glass(3, 12)
    r.console(1)
    r.shelf(14 * 16, 6, 32, 36, 7, r.books)
    r.mat(7)
    if dusty:
        r.sheeted(66, 66, *SOFA), r.sheeted(162, 98, *CHAIR), r.sheeted(34, 130, *CHAIR), r.sheeted(2, 66, *CHAIR)
    return r


def bedroom(p, dusty=False):
    r = Room(12, 10, p)
    r.floor(), r.plaster(0, 11), r.glass(1, 4, False), r.slats(6, 11)
    r.console(6)
    r.bed(8 * 16, 20)
    r.mat(5)
    if dusty:
        r.sheeted(34, 98, *CHAIR)
    return r


def trophy(p, dusty=False):
    r = Room(13, 11, p)
    r.floor(), r.slats(0, 12, True)
    r.rug(4, 4, 8, 6)
    r.shelf(16, 6, 44, 36, 7, r.prizes), r.shelf(13 * 16 - 60, 6, 44, 36, 7, r.prizes)
    r.ribbons(72, 6, 64)
    r.console(12)
    r.mat(6, 1)
    if dusty:
        r.sheeted(2, 98, *CHAIR), r.sheeted(162, 98, *CHAIR)
    return r


def showroom(p):
    """the furniture dealer's, in the white house by the Exchange Corner. The furniture on show is the game's own (villa_install.py)"""
    r = Room(13, 10, p)
    r.floor(), r.plaster(0, 12), r.slats(0, 0), r.slats(12, 12), r.slats(6, 6)
    r.console(6)
    r.mat(6, 1)
    return r


# What the squares are, as (first column, first row, last column, last row). villa_install.py turns these into blocks src/cottage.c can tell apart
PLACES = {
    "hall": {"door": [(6, 10, 8, 10)], "DoorLeft": [(2, 1, 2, 1)], "DoorMiddle": [(7, 1, 7, 1)], "doorside": [(6, 1, 6, 1), (8, 1, 8, 1)], "DoorRight": [(12, 1, 12, 1)],
             "Catalogue": [(4, 1, 4, 2)], "Sheets": [(2, 4, 3, 5), (12, 4, 13, 5)]},
    "lounge": {"door": [(7, 11, 8, 11)], "Catalogue": [(1, 1, 1, 2)], "Window": [(3, 1, 12, 1)], "Books": [(14, 0, 15, 2)],
               "Sheets": [(0, 4, 1, 5), (4, 4, 7, 5), (10, 6, 11, 7), (2, 8, 3, 9)]},
    "bedroom": {"door": [(5, 9, 6, 9)], "Catalogue": [(6, 1, 6, 2)], "Window": [(1, 1, 4, 1)], "Bed": [(8, 1, 10, 4)], "Sheets": [(2, 6, 3, 7)]},
    "trophy": {"door": [(6, 10, 6, 10)], "Catalogue": [(12, 1, 12, 2)], "Ribbons": [(4, 0, 8, 1)], "Prizes": [(1, 0, 3, 2), (9, 0, 11, 2)],
               "Sheets": [(0, 6, 1, 7), (10, 6, 11, 7)]},
    "showroom": {"door": [(6, 9, 6, 9)], "Catalogue": [(6, 1, 6, 2)]},
}

ROOMS = (("Hall", hall), ("Lounge", lounge), ("Bedroom", bedroom), ("Trophy room", trophy))


def budget(rooms):
    """8 x 8 tiles with flips merged, and the squares that don't fit one palette"""
    tiles, clash = set(), []
    for name, r in rooms:
        for im in (r.back, r.front):
            px = im.load()
            for y in range(0, im.height, 8):
                for x in range(0, im.width, 8):
                    t = [[px[x + i, y + j][:3] if px[x + i, y + j][3] else None for i in range(8)] for j in range(8)]
                    cols = {c for q in t for c in q if c}
                    if not cols:
                        continue
                    fit = [n for n, p in PALS.items() if cols <= set(p)]
                    if not fit:
                        clash.append((name, "front" if im is r.front else "back", x // 8, y // 8, sorted(cols)))
                        continue
                    k = [tuple(PALS[fit[0]].index(c) + 1 if c else 0 for q in t for c in q)]
                    g = [k[0][i * 8:i * 8 + 8] for i in range(8)]
                    tiles.add(min(tuple(g), tuple(q[::-1] for q in g), tuple(g[::-1]), tuple(q[::-1] for q in g[::-1])))
    return len(tiles), clash


def blocks(rooms):
    """16 x 16 blocks, both layers together"""
    got = {}
    for name, r in rooms:
        for y in range(r.h):
            for x in range(r.w):
                box = x * 16, y * 16, x * 16 + 16, y * 16 + 16
                got.setdefault(r.back.crop(box).tobytes() + r.front.crop(box).tobytes(), set()).add(name)
    return got


def person(im, x, y):
    s = Image.open(os.path.join(ROOT, "graphics/object_events/pics/people/brendan/walking.png")).crop((0, 0, 16, 32))
    s.info["transparency"] = 0
    im.alpha_composite(s.convert("RGBA"), (x * 16, y * 16 - 16))


def sheet(name, title, cells, cols=2, k=2):
    gap = 14
    ws, hs = max(i.width for _, i in cells) * k, max(i.height for _, i in cells) * k
    rows = -(-len(cells) // cols)
    o = Image.new("RGB", (gap + cols * (ws + gap), 34 + rows * (hs + 30)), (32, 32, 44))
    d = ImageDraw.Draw(o)
    d.text((gap, 10), title, fill=(232, 232, 232))
    for n, (c, im) in enumerate(cells):
        x, y = gap + n % cols * (ws + gap), 34 + n // cols * (hs + 30)
        d.text((x, y), c, fill=(190, 190, 205))
        o.paste(im.resize((im.width * k, im.height * k), 0).convert("RGB"), (x, y + 14))
    o.save(os.path.join(HERE, "mockups", name))


if __name__ == "__main__":
    for p in (0, 1):
        made = [(n, f(p)) for n, f in ROOMS]
        n, clash = budget(made + ([(n, f(p, True)) for n, f in ROOMS]))
        dusty = [(n, f(p, True)) for n, f in ROOMS]
        print("pass", p + 1, "tiles", n, "of 414, clashes", len(clash), "| blocks", len(blocks(made)), "and with dust sheets", len(blocks(made + dusty)), "of 188")
        for c in clash[:12]:
            print("  ", c)
        out = []
        for c, r in made:
            im = r.image()
            person(im, r.w // 2, r.h - 4)
            out.append((c, im))
        sheet("v1_%d_rooms_pass%d.png" % (p + 1, p + 1), "VILLA DE PULA, PASS %d: %s" % (p + 1, ("plain drawing", "perspective, shading and colour")[p]), out)
    out = []
    for c, f in ROOMS:
        im = f(1, True).image()
        person(im, im.width // 32, im.height // 16 - 3)
        out.append((c, im))
    sheet("v1_3_rooms_dust_sheets.png", "VILLA DE PULA ON THE DAY OF THE KEYS: under dust sheets", out)
