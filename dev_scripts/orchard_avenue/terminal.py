"""The Orchard Avenue building in Changu Airport: the art, and the mockups it was chosen from.

terminal() in "Avenue teal" is the one in the game; install_terminal.py puts it there. Run on its own, this writes
docs/orchid/orchard_terminal_*.png, with the Cold Storage warehouse that stood there before. Buildings are drawn in roles (roof, wall,
glass, trim) and a colourway gives each role a colour. Every colour comes from a palette the airport map already loads,
and each 8x8 tile is checked to fit a single one. Replacing the warehouse frees 45 tiles, the budget: gTileset_ChanguAirport
is otherwise full.

usage: .venv/bin/python dev_scripts/orchard_avenue/terminal.py
"""
import os, struct, subprocess, sys
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path[:0] = [os.path.join(ROOT, "dev_scripts/rail_tileset"), os.path.join(ROOT, "dev_scripts/hawker_tileset")]
import tsio             # noqa: E402
import kit as K         # noqa: E402

TILES_FREED, METATILES_FREED = 45, 24 + 20       # 20 more metatile ids in the tileset are blank
AIR = tsio.Pair("primary/general", "secondary/changu_airport")
PORT = tsio.Pair("primary/general", "secondary/tosa_port")      # still has the warehouse, at the same ids
PALS = {n: set(AIR.pal(n)[1:]) for n in range(13)}

# ------------------------------------------------------------------ colourways
# K line, D deep shade, 3-6 roof dark to light, 7 8 9 A wall dark to light, b second line, e/y accents, g G glass light/dark
STEEL = {"K": (65, 74, 106), "D": (41, 49, 90), "7": (131, 131, 139), "8": (189, 205, 230), "9": (222, 230, 238),
         "A": (255, 255, 255), "b": (98, 98, 123), "g": (115, 189, 246), "G": (98, 172, 238)}
WAYS = {
    "Cold Storage blue (now)": {
        "K": (64, 72, 104), "D": (40, 48, 88), "3": (64, 112, 160), "4": (104, 160, 208), "5": (152, 200, 232),
        "6": (208, 232, 248), "7": (136, 144, 168), "8": (184, 192, 208), "9": (216, 224, 232), "A": (248, 248, 248),
        "b": (96, 104, 136), "e": (56, 168, 192), "y": (248, 208, 88), "g": (152, 200, 232), "G": (104, 160, 208)},
    "Terracotta": dict(STEEL, **{"3": (205, 65, 82), "4": (222, 106, 98), "5": (238, 148, 115), "6": (255, 189, 131),
                                 "e": (205, 65, 82), "y": (255, 189, 131)}),
    "Orchid": {"K": (65, 74, 106), "D": (41, 49, 90), "3": (98, 98, 123), "4": (131, 106, 172), "5": (197, 180, 222),
               "6": (222, 213, 238), "7": (123, 131, 156), "8": (205, 205, 222), "9": (230, 230, 238),
               "A": (255, 255, 255), "b": (98, 98, 123), "e": (131, 106, 172), "y": (205, 205, 148),
               "g": (222, 213, 238), "G": (197, 180, 222)},
    "Royal blue": {"K": (41, 65, 139), "D": (40, 40, 48), "3": (57, 82, 156), "4": (82, 106, 213), "5": (139, 164, 222),
                   "6": (172, 197, 230), "7": (156, 164, 189), "8": (172, 197, 230), "9": (222, 230, 238),
                   "A": (255, 255, 255), "b": (57, 82, 156), "e": (200, 144, 24), "y": (248, 208, 48),
                   "g": (172, 197, 230), "G": (139, 164, 222)},
    "Sand": dict(STEEL, **{"3": (205, 156, 82), "4": (213, 180, 106), "5": (222, 205, 131), "6": (238, 230, 164),
                           "e": (205, 156, 82), "y": (238, 230, 164)}),
    "Avenue teal": {"K": (72, 72, 72), "D": (72, 72, 72), "3": (88, 120, 128), "4": (104, 144, 152), "5": (120, 192, 184),
                    "6": (152, 216, 208), "7": (168, 168, 160), "8": (192, 192, 184), "9": (216, 216, 216),
                    "A": (248, 248, 248), "b": (120, 120, 120), "e": (248, 128, 112), "y": (248, 128, 112),
                    "g": (152, 216, 208), "G": (120, 192, 184)},
}
# a converted brick warehouse: brick from General's palette 2, the metal and glass from the colourway
BRICK = {"p": (222, 148, 115), "q": (164, 98, 90), "P": (255, 197, 148), "Q": (106, 90, 90), "k": (65, 57, 49)}


class Pic(K.Art):
    def text(self, x, y, s, c):
        for ch in s:
            for j, row in enumerate(FONT[ch]):
                for i, v in enumerate(row):
                    if v == "#":
                        self.put(x + i, y + j, c)
            x += len(FONT[ch][0]) + 1
        return self

    def rows(self, x, y, text):
        """paint rows of role letters; '.' leaves what is there"""
        for j, row in enumerate([r.strip() for r in text.split("\n") if r.strip()]):
            for i, c in enumerate(row):
                if c != ".":
                    self.put(x + i, y + j, c)
        return self


FONT = {"O": ["###", "#.#", "#.#", "#.#", "###"], "R": ["##.", "#.#", "##.", "#.#", "#.#"],
        "C": ["###", "#..", "#..", "#..", "###"], "H": ["#.#", "#.#", "###", "#.#", "#.#"],
        "A": ["###", "#.#", "###", "#.#", "#.#"], "D": ["##.", "#.#", "#.#", "#.#", "##."]}


def warehouse():
    """the Cold Storage warehouse in roles"""
    grid = [[0x396] + [0x397] * 6 + [0x398], [0x399, 0x39A, 0x3A5, 0x39A, 0x39A, 0x3A6, 0x39A, 0x39B],
            [0x39C] + [0x39D] * 6 + [0x39E], [0x39F, 0x3AB, 0x3AC, 0x3A0, 0x3A7, 0x3A0, 0x3A9, 0x3A1],
            [0x3A2, 0x3AD, 0x3AE, 0x3A3, 0x3A3, 0x3A3, 0x3AA, 0x3A4]]
    roles = {v: k for k, v in reversed(WAYS["Cold Storage blue (now)"].items())}
    roles.update({(152, 200, 232): "5", (104, 160, 208): "4", (115, 115, 123): "b", (176, 160, 88): "y"})
    im = Image.new("RGB", (128, 80))
    for r, row in enumerate(grid):
        for c, m in enumerate(row):
            PORT.render_meta(im, m, c * 16, r * 16)
    a = Pic(128, 80)
    for y in range(80):
        for x in range(128):
            c = roles[im.getpixel((x, y))]
            if 83 <= x <= 92 and 20 <= y <= 27:                         # the skylight is glass, whatever the roof's colour
                c = {"5": "g", "6": "g", "4": "G"}.get(c, c)
            a.put(x, y, c)
    return a


def bag(a, x, y, body="e"):
    """a shopping bag, 9 x 8"""
    return a.rows(x, y, """
...###...
..#...#..
#########
###...###
####.####
#########
#########
#########""".replace("#", body))


def doors(a, x, y0=54, y1=75, glint=3, shift=0):
    """16 px glass double doors, where the warp is; the frame is the warehouse's own. shift: how far each leaf has slid"""
    a.rect(x, y0, x + 15, y1, "K")
    for x0, d in ((x + 1, -shift), (x + 8, shift)):
        leaf = Pic(7, y1 - y0)
        leaf.rect(0, 1, 6, y1 - y0 - 1, "A")
        leaf.rect(1, 2, 5, y1 - y0 - 3, "g"), leaf.rect(1, y1 - y0 - 7, 5, y1 - y0 - 3, "G")
        for k in range(4) if glint else ():
            leaf.put(4 - k, glint + k, "A")
        inner = 6 if d <= 0 and x0 == x + 1 else 0                      # the edge where the leaves meet
        leaf.rect(inner, 1, inner, y1 - y0 - 1, "K")
        leaf.rect(abs(inner - 2), 10, abs(inner - 1), 12, "b") if inner else leaf.rect(1, 10, 2, 12, "b")
        for j in range(1, y1 - y0):
            for i in range(7):
                if x + 1 <= x0 + i + d <= x + 14:
                    a.put(x0 + i + d, y0 + j, leaf.px[j][i])
    a.rect(x, y1 + 1, x + 15, y1 + 1, "A"), a.rect(x, y1 + 2, x + 15, y1 + 2, "9")
    return a


def window(a, x, w, y0, y1):
    """shop window with something in it"""
    a.rect(x, y0, x + w - 1, y1, "K"), a.rect(x + 1, y0 + 1, x + w - 2, y1 - 1, "g")
    a.rect(x + 1, y0 + 1, x + w - 2, y0 + 1, "G")
    for k in range(x, x + w - 8, 16):                                  # one glint per pane, every 16 px so tiles repeat
        for d in range(5):
            a.put(k + 4 + 5 - d, y0 + 3 + d, "A"), a.put(k + 5 + 5 - d, y0 + 3 + d, "A")
    a.rect(x + 1, y1 - 3, x + w - 2, y1 - 1, "G")
    for k in range(x + 15, x + w - 2, 16):
        a.rect(k, y0, k + 1, y1, "K")
    a.rect(x, y1 + 1, x + w - 1, y1 + 1, "A")
    return a


def awning(a, x0, x1, y):
    """striped cloth, seen from above: 6 rows of slope, a scalloped hem, its shadow on the wall"""
    a.rect(x0, y, x1, y, "K")
    for x in range(x0, x1 + 1):
        red = (x - x0) // 4 % 2 == 0
        for j in range(1, 7):
            a.put(x, y + j, "4" if red else "A")
        a.put(x, y + 1, "5" if red else "A")
        a.put(x, y + 7, "3" if red else "8")
        a.put(x, y + 8, ("3" if red else "8") if (x - x0) % 4 in (1, 2) else "K")
        a.put(x, y + 9, "K" if (x - x0) % 4 in (1, 2) else "b")
    for j in range(8):
        a.put(x0, y + j, "K"), a.put(x1, y + j, "K")
    return a


def canopy(a, x0, x1, y, depth=9, name="ORCHARD"):
    """flat porch roof: whole top, then the fascia with the name, then its shadow"""
    a.rect(x0, y, x1, y + depth + 10, "K")
    a.rect(x0 + 1, y + 1, x1 - 1, y + depth - 1, "A"), a.rect(x0 + 2, y + 2, x1 - 2, y + depth - 2, "8")
    a.rect(x0 + 2, y + 2, x1 - 2, y + 2, "7")
    a.rect(x0 + 1, y + depth, x1 - 1, y + depth, "6"), a.rect(x0 + 1, y + depth + 1, x1 - 1, y + depth + 8, "4")
    a.rect(x0 + 1, y + depth + 9, x1 - 1, y + depth + 9, "3")
    w = len(name) * 4 - 1
    a.text((x0 + x1 + 1 - w) // 2, y + depth + 2, name, "A")
    a.rect(x0, y, x1, y, "b")                                           # lighter line along the back
    return a


# ------------------------------------------------------------------ designs
def refit():
    """the warehouse with its cold-storage signs gone: new doors, and a shopping bag on the board"""
    a = warehouse()
    a.rect(66, 55, 77, 62, "A")
    bag(a, 67, 55)
    return doors(a, 96)


def arcade():
    """same shell and door: the loading bay becomes a shop window under a striped awning"""
    a = warehouse()
    for y in range(54, 73):                                             # plain cladding again
        for x in range(8, 120):
            a.put(x, y, "8" if y == 54 or x % 2 else "9")
    a.rect(8, 73, 119, 73, "A"), a.rect(8, 74, 119, 74, "8"), a.rect(8, 76, 119, 76, "7"), a.rect(8, 77, 119, 77, "b")
    window(a, 8, 64, 56, 73), awning(a, 8, 71, 48)
    a.rect(76, 56, 90, 68, "K"), a.rect(77, 57, 89, 67, "A"), a.rect(77, 67, 89, 67, "9"), bag(a, 79, 58)
    return doors(a, 96)


def corrugated(w, h=48):
    """the warehouse roof at any width"""
    src, a = warehouse(), Pic(w, 80)
    for y in range(80):
        for x in range(w):
            sx = x if x < 8 else 120 + x - (w - 8) if x >= w - 8 else 8 + (x - 8) % 16
            a.put(x, y, src.px[y if y < 48 or x < 4 or x >= w - 4 or y in (48, 52, 53, 78, 79) else 48][sx])
    for y in range(49, 78):
        for x in range(4, w - 4):
            a.put(x, y, "7" if y < 53 else "A" if y in (53, 73) else "8" if x % 2 or y in (54, 74) else "9")
    a.rect(4, 75, w - 5, 75, "K"), a.rect(4, 76, w - 5, 76, "7"), a.rect(4, 77, w - 5, 77, "b")
    return a


def hall():
    """9 wide, door in the middle: a glazed lantern raised along the roof, a canopy with the name, windows both sides"""
    a = corrugated(144)
    x0, x1, top = 24, 119, 8                                            # the lantern: its own small roof, then its glass
    a.rect(x0, top, x1, top + 21, "K")
    a.rect(x0 + 1, top + 1, x1 - 1, top + 9, "9"), a.rect(x0 + 1, top + 1, x1 - 1, top + 1, "A")
    a.rect(x0 + 1, top + 9, x1 - 1, top + 9, "A"), a.rect(x0 + 1, top + 10, x1 - 1, top + 10, "7")
    a.rect(x0 + 1, top + 12, x1 - 1, top + 18, "g"), a.rect(x0 + 1, top + 12, x1 - 1, top + 13, "G")
    for k in range(x0, x1, 16):
        a.rect(k, top + 11, k, top + 19, "K")
        for d in range(4):
            a.put(k + 9 - d, top + 14 + d, "A"), a.put(k + 10 - d, top + 14 + d, "A")
    a.rect(x0 + 1, top + 20, x1 - 1, top + 20, "A")
    for y in (top + 22, top + 23):                                      # its shadow on the sheeting
        for x in range(x0 + 1, x1 + 1):
            a.put(x, y, {"6": "5", "5": "4", "4": "3"}.get(a.px[y][x], a.px[y][x]))
    window(a, 8, 32, 56, 73), window(a, 104, 32, 56, 73)
    doors(a, 64, glint=8)
    canopy(a, 48, 95, 40, 6)
    return a


def terminal(shift=0):
    """9 wide, door in the middle: flat roof with bevelled corners and a glazed front, like the control tower's base"""
    w, c = 144, 8
    a = Pic(w, 80)
    for x in range(w):                                                  # walls first: the front, with the bevels climbing
        d = min(x, w - 1 - x)
        k = max(0, c - 1 - d)
        bev = d < c
        for j, r in enumerate(["K", "6", "4", "4", "3", "K"] + ["G"] * 4 + ["g"] * 13 + ["A", "8", "7", "K"]):
            if bev and r in "Gg":
                r = "G"
            a.put(x, 79 - 26 + j - k, r)
    for x in range(8, w - 8, 16):                                       # mullions and glints
        a.rect(x, 59, x, 75, "K")
        for d in range(6) if x not in (56, 72) else ():                 # the doors cut these two panes short
            a.put(x + 11 - d, 62 + d, "A"), a.put(x + 12 - d, 62 + d, "A")
    a.rect(w - 9, 59, w - 9, 75, "K")
    for x in range(w):                                                  # the roof in full
        d = min(x, w - 1 - x)
        k = max(0, c - 1 - d)
        for y in range(k, 53 - k):
            e = min(y - k, 52 - k - y, d)
            a.put(x, y, "b" if y == k and d else "K" if e == 0 else "A" if e < 3 else "7" if e == 3 else "8")
    for x in (0, w - 1):
        a.rect(x, 7, x, 72, "K")
    for x0 in (16, 96):                                                 # two roof lights, standing up from the roof
        a.rect(x0, 12, x0 + 29, 29, "K"), a.rect(x0, 12, x0 + 29, 12, "b"), a.rect(x0 + 1, 13, x0 + 28, 24, "A")
        a.rect(x0 + 2, 14, x0 + 27, 23, "g"), a.rect(x0 + 2, 14, x0 + 27, 15, "G"), a.rect(x0 + 1, 25, x0 + 28, 28, "7")
        a.rect(x0 + 14, 13, x0 + 15, 24, "A")
        for d in range(5):
            a.put(x0 + 10 - d, 17 + d, "A"), a.put(x0 + 23 - d, 17 + d, "A")
        a.rect(x0 + 2, 30, x0 + 31, 31, "7"), a.rect(x0 + 30, 15, x0 + 31, 31, "7")
    doors(a, 64, glint=None, shift=shift)       # no glint: it would cost a tile too many
    canopy(a, 48, 95, 40)
    return a


def brickworks():
    """same footprint and door: brick walls, and a saw-tooth factory roof with glass facing the light"""
    a = Pic(128, 80)
    for y in range(48):
        for x in range(128):
            j = y % 16
            r = "K" if j == 0 else "6" if j == 1 else "5" if j < 8 else "4" if j == 8 else "K" if j == 9 else \
                "G" if j == 10 else "g" if j < 14 else "A" if j == 14 else "3"
            if 2 <= j < 8 and x % 8 == 7:
                r = "4"
            if 10 <= j < 14 and x % 16 == 0:
                r = "K"
            if 10 < j < 14 and x % 16 in (9 - j + 10, 10 - j + 10):
                r = "A"
            a.put(x, y, r)
    for x in (0, 127):
        a.rect(x, 0, x, 47, "K")
    for y in range(48, 80):                                             # brick
        for x in range(128):
            j = (y - 48) % 4
            course = (y - 48) // 4 % 2
            r = "q" if j == 3 or (x + course * 4) % 8 == 7 else "p"
            if j == 0 and (x + course * 4) % 8 < 6 and r == "p":
                r = "P" if (x // 8 + (y - 48) // 4 * 3) % 4 == 0 else "p"
            a.put(x, y, r)
    a.rect(0, 48, 127, 49, "q"), a.rect(0, 78, 127, 78, "Q"), a.rect(0, 79, 127, 79, "k")
    a.rect(0, 48, 0, 79, "k"), a.rect(127, 48, 127, 79, "k"), a.rect(1, 48, 1, 77, "P"), a.rect(126, 48, 126, 77, "q")
    for x in (8, 32):                                                   # tall windows on the tile grid
        a.rect(x, 56, x + 15, 71, "K"), a.rect(x + 1, 57, x + 14, 70, "A"), a.rect(x + 2, 58, x + 13, 69, "g")
        a.rect(x + 2, 58, x + 13, 59, "G"), a.rect(x + 7, 57, x + 8, 70, "A"), a.rect(x + 1, 63, x + 14, 64, "A")
    a.rect(64, 56, 79, 71, "K"), a.rect(65, 57, 78, 70, "A"), bag(a, 67, 60), a.rect(65, 70, 78, 70, "9")
    doors(a, 96, 56, 77)
    a.rect(96, 78, 111, 78, "A"), a.rect(96, 79, 111, 79, "K")
    return a


# ------------------------------------------------------------------ cost, and drawing on the real map
def coloured(a, way, brick=False):
    cols = dict(WAYS[way], **(BRICK if brick else {}))
    return [[cols.get(c) for c in row] for row in a.px]      # None: the ground shows through


def cost(px):
    """(unique 8x8 tiles with flips merged, metatiles, palettes used, tiles no single palette holds)"""
    h, w = len(px), len(px[0])
    seen, metas, used, clash = set(), set(), set(), []
    tile = {}
    for ty in range(0, h, 8):
        for tx in range(0, w, 8):
            t = tuple(tuple(px[ty + y][tx:tx + 8]) for y in range(8))
            cols = {c for r in t for c in r if c}
            if not cols:
                continue
            fits = [n for n, p in PALS.items() if cols <= p]
            if not fits:
                clash.append((tx, ty, sorted(cols)))
            used.add(tuple(fits))
            tile[tx, ty] = t
            forms = [t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1])]
            seen.add(min(forms, key=repr))
    for y in range(0, h, 16):
        for x in range(0, w, 16):
            metas.add(tuple(tile.get((x + i, y + j)) for j in (0, 8) for i in (0, 8)))
    pals = set()                                                        # fewest palettes that cover every tile
    for fits in sorted(used, key=len):
        if fits and not pals & set(fits):
            pals.add(fits[0])
    return len(seen), len(metas), sorted(pals), clash


WIDTH, WAS = 38, "219ecd3906:data/layouts/ChanguAirport/map.bin"       # the mockups show the map as it was then


def old_map():
    raw = subprocess.run(["git", "show", WAS], cwd=ROOT, capture_output=True, check=True).stdout
    return struct.unpack("<%dH" % (len(raw) // 2), raw)


def scene(px=None, x0=7, y0=5, w=13, h=9, player=None):
    """the airport map with a building (px) on the warehouse's corner, and the player beside the door"""
    cells = old_map()
    im = Image.new("RGB", (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            m = cells[(y0 + y) * WIDTH + x0 + x] & 0x3FF
            PORT.render_meta(im, 1 if px and 9 <= x0 + x <= 17 and 7 <= y0 + y <= 11 else m, x * 16, y * 16)
    if px:
        for y, row in enumerate(px):
            for x, c in enumerate(row):
                if c:
                    im.putpixel(((9 - x0) * 16 + x, (7 - y0) * 16 + y), c)
    if player:
        s = K.sprite(*[os.path.join(ROOT, "graphics/object_events/", p) for p in
                       ("pics/people/brendan/walking.png", "palettes/brendan.pal")], 1)
        im.paste(s, ((player - 2 - x0) * 16, (12 - y0) * 16 - 16), s)
    return im


def board(path, title, sub, cells, cols, scale=2):
    """cells: (name, note, image)"""
    font = lambda n: ImageFont.load_default(size=n)                                          # noqa: E731
    w, h = cells[0][2].width * scale, cells[0][2].height * scale
    gap, cap = 16, 46
    rows = (len(cells) + cols - 1) // cols
    im = Image.new("RGB", (cols * (w + gap) + gap, 74 + rows * (h + cap + gap)), (32, 32, 44))
    d = ImageDraw.Draw(im)
    d.text((gap, 10), title, fill=(232, 232, 232), font=font(24)), d.text((gap, 42), sub, fill=(160, 160, 176), font=font(14))
    for i, (name, note, one) in enumerate(cells):
        x, y = gap + i % cols * (w + gap), 74 + i // cols * (h + cap + gap)
        d.text((x, y), name, fill=(248, 216, 120), font=font(18)), d.text((x, y + 22), note, fill=(160, 160, 176), font=font(13))
        im.paste(one.resize((w, h), Image.NEAREST), (x, y + cap))
    im.save(path)
    print(path, im.size)


DESIGNS = [  # letter, name, function, colourway, door column, brick, what moves
    ("A", "Shop arcade", arcade, "Terracotta", 15, False, "same door"),
    ("B", "Market hall", hall, "Avenue teal", 13, False, "one block wider, door moves to the middle"),
    ("C", "Flat-roof terminal", terminal, "Orchid", 13, False, "one block wider, door moves to the middle"),
    ("D", "Brick warehouse", brickworks, "Sand", 15, True, "same door"),
]


def note(px, extra=""):
    t, m, pals, clash = cost(px)
    assert not clash, clash[:3]
    over = "" if t <= TILES_FREED and m <= METATILES_FREED else "  OVER BUDGET"
    return "%d tiles, %d metatiles, palettes %s%s%s" % (t, m, "/".join(map(str, pals)), over, extra)


def main():
    out = os.path.join(ROOT, "docs/orchid/orchard_terminal_%s.png")
    cells = [("Now", "Cold Storage: snowflake signs", scene(player=15))]
    for way in list(WAYS)[1:]:
        px = coloured(refit(), way)
        cells.append((way, note(px), scene(px, player=15)))
    board(out % "colours", "Colourways on the same building", "new doors and a shopping bag replace the snowflakes; "
          "the old warehouse frees %d tiles" % TILES_FREED, cells, 3)
    cells = []
    for letter, name, f, way, door, brick, moves in DESIGNS:
        px = coloured(f(), way, brick)
        cells.append(("%s. %s, %s" % (letter, name, way.lower()), note(px, "; " + moves), scene(px, player=door)))
    board(out % "designs", "New designs", "on the real map, player for scale", cells, 2, 3)
    cells = []
    for letter, name, f, _, door, brick, _ in DESIGNS:
        for way in list(WAYS)[1:]:
            px = coloured(f(), way, brick)
            cells.append(("%s, %s" % (letter, way.lower()), note(px), scene(px, 8, 6, 11, 7, door)))
    board(out % "matrix", "Every design in every colourway", "", cells, 5, 2)


if __name__ == "__main__":
    main()
