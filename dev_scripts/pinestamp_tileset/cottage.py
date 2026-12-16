"""The farm cottage's outside. Four shapes were drawn that can't be mistaken for the town's log houses, out of the same tiles, logs, posts,
stone footing, door and windows; the owner picked A, cross(), which install.py puts in gTileset_PinestampAllotments. The rest are only mockups. Every one is built as solids (tile_depth/depth.py, Stage) and textured from the log house's own pixels.
usage: .venv/bin/python -B dev_scripts/pinestamp_tileset/cottage.py   -> mockups/cottage_1_shapes.png. Touches no tileset and no map."""
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import town as T1
import sheet as Z
from core import *                                                          # noqa: F401,F403
import depth

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "mockups")
Stage, chamfer = depth.Stage, depth.chamfer
HOUSE = T1.house(5)
KEY = {(156, 255, 189): "1", (123, 222, 156): "2", (90, 189, 123): "3", (57, 156, 90): "4", (131, 131, 139): "a", (98, 98, 123): "b", (65, 74, 106): "c",
       (205, 156, 115): "L", (172, 115, 82): "M", (131, 82, 65): "D", (90, 57, 57): "K", (222, 230, 238): "x", (189, 205, 230): "y", (156, 180, 222): "z",
       (115, 189, 246): "G", (98, 172, 238): "H", None: "."}
ROW = ["".join(KEY[c] for c in r) for r in HOUSE.px]                        # the town's house, a letter a pixel
COL = {v: k for k, v in KEY.items() if k}
p8, p12 = P[8], P[12]
p10 = P[10]
CLAY = {"1": p10["e"], "2": p10["e"], "3": p10["e"], "4": p10["f"], "a": p10["D"], "b": p10["D"], "c": p10["K"]}   # fired clay tiles, the pumpkins' own orange


def snap(a):
    """one palette to every 8 x 8 tile: the odd pixel that falls outside takes the nearest colour inside"""
    for ty in range(0, a.h, 8):
        for tx in range(0, a.w, 8):
            px = [(x, y) for y in range(ty, ty + 8) for x in range(tx, tx + 8) if a.px[y][x]]
            if not px:
                continue
            best = min(Z.PALS, key=lambda n: sum(a.px[y][x] not in Z.PALS[n] for x, y in px))
            n = sum(a.px[y][x] not in Z.PALS[best] for x, y in px)
            if n > 14:
                print("palette clash", tx, ty, best, n)
            for x, y in px:
                c = a.px[y][x]
                if c not in Z.PALS[best]:
                    a.px[y][x] = min([q for q in Z.PALS[best] if q != P[10]["y"]], key=lambda q: sum((i - j) ** 2 for i, j in zip(q, c)))
    return a


class Build:
    def __init__(self, w, h, ground, clay=False):
        self.a = Art(w * 16, h * 16); self.st = Stage(self.a, ground); self.g = ground; self.roofc = dict(COL, **(CLAY if clay else {}))

    def dot(self, x, y, z, c, roof=False):
        if c != ".":
            self.st.dot(x, y, z, c if isinstance(c, tuple) else (self.roofc if roof else COL)[c])

    # ---- walls
    def wall(self, x0, x1, y, h=23, posts=(), top=0):
        """logs over a stone footing, from the house's rows 40 to 61. top: extra height of logs"""
        for x in range(x0, x1 + 1):
            for z in range(0, h + top + 1):
                r = 61 - z
                if r < 45:                                                  # logs repeat every four rows
                    r = 45 + (r - 45) % 4
                edge = x in (x0, x1)
                c = "c" if edge else ROW[r][17]
                if x == x0 + 1 and r < 56 and c in "LM":
                    c = "L"
                if x == x1 - 1 and not edge:
                    c = {"L": "M", "M": "D", "y": "z"}.get(c, c)
                if z >= h + top - 1 and not edge:
                    c = "K"
                self.dot(x, y, z, c)
        for q in posts:
            self.post(q, y, h + top)

    def post(self, x, y, h, foot=True):
        for z in range(-1 if foot else 0, h + 1):
            for i in range(8):
                r = 62 - (z + 1)
                c = ROW[r][8 + i] if r >= 60 else ROW[40 + (r - 40) % 16][8 + i]
                self.dot(x + i, y + 1, z + 1 if foot else z, c)

    def part(self, x, y, z, x0, y0, x1, y1):
        """a piece of the house's front (a window, the door): its lower left corner at x, height z"""
        for r in range(y0, y1 + 1):
            for q in range(x0, x1 + 1):
                self.dot(x + q - x0, y + 1, z + y1 - r, ROW[r][q])

    def window(self, x, y, z=9):
        self.part(x, y, z, 18, 41, 29, 52)

    def door(self, x, y):
        self.part(x, y, 0, 32, 44, 47, 61)

    # ---- roofs
    def slope(self, x0, x1, yb, yf, zb, zf, end=True, eave=True):
        """a front slope: tile columns run down the screen. Returns nothing is left uncovered, whatever the pitch"""
        n = (yf - yb) + (zb - zf)
        for r in range(n + 1):
            y = yb + round(r * (yf - yb) / n); z = y - yb + zb - r
            for x in range(x0, x1 + 1):
                t = ROW[15 + (r + 3) % 8 if (r + 3) % 8 != 7 else 19][9 + (x - x0) % 8] if False else ROW[15 + r % 20][9 + (x - x0) % 8]
                if r == 0:
                    t = "c"
                if eave and r == n - 1:
                    t = "a" if t != "c" else "b"
                if r == n or x in (x0, x1) and end:
                    t = "c"
                self.dot(x, y, z, t, True)

    def ridge(self, x0, x1, y, z):
        """the back slope's light tiles, then the timber along the top"""
        for k in range(13):
            for x in range(x0, x1 + 1):
                i = 1 if x == x0 else 78 if x == x1 else 2 + (x - x0 - 1) % 8 + 8
                r = 1 + k if k < 6 else k
                if k >= 6 and x in (x0, x1):
                    t = "c"
                elif k >= 6:
                    t = ROW[min(k + 1, 12)][16 + (x - x0) % 32]
                else:
                    t = "c" if x in (x0, x1) else ROW[r][i]
                if k == 0 and x not in (x0, x1):
                    t = "b"
                self.dot(x, y - 13 + k, z, t, True)

    def gable(self, cx, half, yb, yf, ze, pitch, behind=None):
        """a roof whose ridge runs towards you: tile courses run across the screen, light on the left slope, dark on the right. cx is a half pixel"""
        for y in range(yb, yf + 1):
            for x in range(int(cx - half), int(cx + half) + 1):
                u = abs(x - cx); z = int(round(ze + pitch * (half - u)))
                if behind and z < behind(y):
                    continue
                d = int((half - u) * 1.15)
                t = ROW[16 + (int(half * 1.15) - d) % 16][9 + (yf - y) % 8]
                if x > cx:
                    t = {"2": "3", "3": "4"}.get(t, t)
                elif t == "4" and u > 3:
                    t = "4" if (yf - y) % 8 else "3"
                if u < 3:
                    t = "L" if x < cx and u < 1.6 else "M" if u < 1.6 else "K"
                if u > half - 1 or behind and z < behind(y) + 2 and u > 3:
                    t = "c"                                                 # the eave, or the valley where the two roofs meet
                for k in range(0, 3 if u > 1 else 2):
                    self.dot(x, y, z - k, t, True)

    def barge(self, cx, half, yf, ze, pitch):
        """the boards along a gable's edge"""
        for x in range(int(cx - half), int(cx + half) + 1):
            u = abs(x - cx); z = int(round(ze + pitch * (half - u)))
            for k, t in enumerate("cLMDcc" if x < cx else "cLMKcc"):
                self.dot(x, yf + 1, z + 1 - k, t, True)

    def pediment(self, cx, half, y, ze, pitch):
        """logs filling the triangle"""
        for x in range(int(cx - half) + 2, int(cx + half) - 1):
            top = int(ze + pitch * (half - abs(x - cx))) - 3
            for z in range(ze - 1, top + 1):
                self.dot(x, y, z, "K" if z >= top - 1 else "KMML"[(z - ze) % 4] if x > cx else "KMLL"[(z - ze) % 4])

    def done(self, name):
        """shade on the ground and down the right-hand side, as under the town's houses"""
        a, add = self.a, []
        for y in range(a.h):
            for x in range(a.w):
                if a.px[y][x] is None and y > a.h * .42:
                    if (x and a.px[y][x - 1]) or (x > 1 and a.px[y][x - 2]) or (y and a.px[y - 1][x] and y > self.g - 4):
                        add.append((x, y))
        for x, y in add:
            a.put(x, y, COL["a"])
        return Z.check(name, snap(a))


def chimney(b, x, y, z0, z1):
    """field stones, with a pot"""
    for q in range(x, x + 10):
        for y_ in range(y - 5, y + 1):
            edge = q in (x, x + 9) or y_ in (y - 5, y)
            b.dot(q, y_, z1, "x" if edge and q < x + 9 else "c" if not edge else "a")
        for z in range(z0, z1):
            k = (z1 - z) % 4; i = (q - x + ((z1 - z) // 4 % 2) * 3) % 5
            t = "b" if k == 0 or i == 0 else "y" if i == 1 and q < x + 6 else "z" if q < x + 6 else "a"
            b.dot(q, y, z, "c" if q in (x, x + 9) else t)


# =================================================================== the designs
MAIN = [[0x388, 0x389, 0x389, 0x389, 0x38a], [0x390, 0x391, 0x391, 0x391, 0x392], [0x398, 0x38b, 0x38b, 0x399, 0x38c], [0x3a0, 0x393, 0x393, 0x3a1, 0x394]]


def cross():
    """A, PICKED: the town's log house with a wing coming forward, gable first. The main block is the house's own tiles with the door one cell to the
    right, so it matches pixel for pixel, and the wing is textured from them: nothing here is outside the log houses' palettes (6 and 7)"""
    base = T1.lift(T1.MAU, MAIN, dict(zip(TAN, WOODS[WOOD])))
    b = Build(5, 5, 61); pitch = .48
    b.gable(23.5, 22.5, -13, 14, 23, pitch, lambda y: 23 - y); b.barge(23.5, 22.5, 14, 23, pitch)
    b.wall(3, 44, 11, h=23, posts=(4, 36)); b.pediment(23.5, 21.5, 11, 23, pitch)
    b.window(18, 11, 9)
    w, a = b.a, Art(80, 80).blit(base)
    for y in range(80):                                                     # the wing's shade: on the wall beside it, and on the grass
        for x in range(80):
            if w.px[y][x] is None and any(x >= k and w.px[y][x - k] for k in (1, 2)) and (46 > x and y > 47 and x > 40) and y < 75:
                a.put(x, y, COL["a"])
    for x in range(4, 45):
        if a.px[75][x] is None and w.px[74][x]:
            a.put(x, 75, COL["a"])
    a.blit(w)
    lock = set(T1.house(5).get(x, y) for x in range(80) for y in range(64)) | {None}
    assert all(c in lock for r in a.px for c in r), "a colour the log houses don't have"
    for ty in range(0, 80, 8):
        for tx in range(0, 80, 8):
            cols = {a.px[y][x] for y in range(ty, ty + 8) for x in range(tx, tx + 8)} - {None}
            assert any(cols <= set(Z.PALS[n]) for n in (6, 7)), ("palette", tx, ty)
    return Z.check("A wing", a)


def veranda(clay=False):
    """B: long and low, with a deck to sit on: the row in front of the door is boards you walk along"""
    b = Build(7, 5, 63, clay)
    n = 7 * 16
    b.wall(9, n - 10, 0, h=23, top=4); b.door(48, 0); b.window(22, 0, 8); b.window(78, 0, 8)
    b.ridge(5, n - 6, -14, 35); b.slope(6, n - 7, -14, -2, 35, 28, eave=False)
    b.slope(1, n - 2, -2, 12, 29, 27)
    for x in range(2, n - 2):                                               # the deck, boards running out to its edge
        for y in range(1, 14):
            b.dot(x, y, 0, "c" if x in (2, n - 3) else "K" if y < 3 else "D" if x % 6 == 0 else "L" if x % 6 == 1 else "M")
        for k, t in enumerate("LDKc"):
            b.dot(x, 13, -k, "c" if x in (2, n - 3) else t)
    for x in (3, 33, n - 41, n - 11):
        b.post(x, 12, 27, foot=False)
    for x0, x1 in ((11, 32), (n - 33, n - 12)):                              # rails either side of the steps
        for x in range(x0, x1 + 1):
            for z, t in ((8, "L"), (7, "M"), (6, "K")):
                b.dot(x, 13, z, t)
            if (x - x0) % 5 == 2:
                for z in range(1, 6):
                    b.dot(x, 13, z, "M"), b.dot(x + 1, 13, z, "K")
    return b.done("B veranda" + " clay" * clay)


def thatch():
    """C: a round-shouldered thatch, deep over the windows, with a stone chimney"""
    b = Build(5, 5, 77)                                                     # the eave ends on row 55: straw and logs are different palettes
    b.wall(6, 73, 0, h=22, posts=(9, 63)); b.door(32, 0); b.window(18, 0); b.window(50, 0)
    L, M, D, K = (p12[c] for c in "LMDK")

    def height(x, y):
        X, Y = abs(x - 39.5) / 40, (y + 12) / 17
        e = max(0, 1 - (max(0, X - .52) / .48) ** 2.4)
        return 30 + 18 * min(e, max(0, 1 - abs(Y) ** 1.5))

    def colour(x, y, z):
        X, Y = (x - 39.5) / 40, (y + 12) / 17
        if abs(Y) < .13 and abs(X) < .66:
            return D if y % 3 == 2 or (x + y) % 6 == 0 else M                # the ridge, laced with reed
        s = hsh(x, (z + x % 3) // 4, 11)
        base = 0 if X < -.3 and Y > -.2 else 1
        if X > .62:
            base = 2
        if Y < 0:
            base = 0
        k = base + (1 if s in (0, 1, 2) else 0) - (1 if s == 5 and base else 0)
        if (z + (x % 5 == 0)) in (38, 44) and Y > 0:
            k = min(k + 1, 3)                                               # where one coat of straw laps the next
        return (L, M, D, K)[max(0, min(3, k))]
    b.st.surface(chamfer(0, 79, -29, 5, 7), height, colour, lambda x, n: (D if x % 3 else K) if n < 3 else K if n == 3 else None)
    for x in range(30, 50):                                                  # an eyebrow window, the thatch lifting over it
        u = (x - 39.5) / 10
        for z in range(34, 34 + int(10 * (1 - u * u)) + 1):
            top = 34 + int(10 * (1 - u * u))
            pane = abs(u) < .62 and 35 < z < top - 2
            c = (p12["i"] if abs(x - 39.5) < 1 else p12["x"] if z > 38 else p12["y"]) if pane else L if z >= top - 1 and u < .3 else M if z >= top - 1 else K
            b.st.dot(x, 4, z, c)
    for q in range(60, 70):                                                  # the chimney, in the farm palette's greys
        for k in range(17):
            z = 52 - k
            i = (q - 60 + (k // 4 % 2) * 3) % 5
            c = p12["i"] if q in (60, 69) else p12["f"] if k % 4 == 0 or i == 0 else p12["d"] if q < 65 else p12["e"]
            b.st.dot(q, -6, z, c)
        for y in range(-11, -5):
            b.st.dot(q, y, 53, p12["s"] if q in (60, 61) or y in (-11, -6) else p12["i"] if y < -7 and q < 68 else p12["d"])
    return b.done("C thatch")


def tall(clay=False):
    """D: two floors, narrow end first, with a lean-to"""
    b = Build(6, 6, 93, clay)
    b.wall(66, 93, -3, h=19, posts=(85,)); b.window(72, -3, 6); b.slope(62, 95, -22, 0, 34, 20)
    b.gable(39.5, 30.5, -32, 2, 37, .86); b.barge(39.5, 30.5, 2, 37, .86)
    b.wall(12, 67, 0, h=23, top=14, posts=(13, 59)); b.pediment(39.5, 29.5, 0, 37, .86)
    b.door(32, 0)
    for x in range(21, 59):                                                  # the floor beam
        for z, t in ((23, "L"), (22, "M"), (21, "K")):
            b.dot(x, 1, z, t)
    b.window(24, 0, 25); b.window(44, 0, 25)
    b.part(35, 0, 43, 19, 46, 28, 51)
    return b.done("D tall" + " clay" * clay)


DESIGNS = [("A. Wing", cross), ("B. Veranda", veranda), ("C. Thatch", thatch), ("D. Two floors", tall)]


def cell(a, who, door):
    w, h = a.w // 16 + 2, a.h // 16 + 2
    im = Z.ground(w, h); Z.paste(im, a, 16, 16); Z.npc(im, who, 1 + door[0], 1 + door[1])
    return im


DOORS = {"A": (3, 4), "B": (3, 4), "C": (2, 5), "D": (2, 6)}


def cost():
    """new 8 x 8 tiles for each, counted against what gTileset_PinestampAllotments already holds of the log houses"""
    for n, f in DESIGNS:
        for k in ((False, True) if f not in (thatch, cross) else (None,)):
            Z.TILES.clear(); Z.check("base", T1.house(5)); Z.check("base", T1.house(4)); b = len(Z.TILES)
            a = f(k) if k is not None else f()
            print("%-14s%-6s %d x %d cells, %d new tiles (80 free)" % (n, "clay" if k else "", a.w // 16, a.h // 16, len(Z.TILES) - b))


def main():
    cells = [("The town's log house, as it is now", cell(T1.house(5), "expert_m.png", (2, 4)))]
    for n, f in DESIGNS:
        a = f()
        cells.append((n, cell(a, "expert_m.png", DOORS[n[0]])))
    for n, f in DESIGNS:
        if f not in (thatch, cross):
            cells.append((n + ", clay tiles", cell(f(True), "expert_m.png", DOORS[n[0]])))
    Z.board(os.path.join(OUT, "cottage_1_shapes.png"), "The farm cottage: four shapes",
            "Same tiles, logs, posts, stone footing, door and windows as the town's houses. Mockup only", cells, 3, 1500)
    print(Z.BAD); print(Z.BY)


if __name__ == "__main__":
    main(); cost()
