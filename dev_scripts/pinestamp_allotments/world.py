"""Pinestamp allotments mockups: the farm, the market and the ranch, drawn from the INSTALLED tilesets.

Nothing here touches a map. docs/orchid/pinestamp_allotments.md is the plan; mock_screens.py puts the menus on top.
The farm is 48 x 42. Its 8 east columns hold only General's blocks and the log house, because the town draws them in its own tileset.
"""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
for d in ("rail_tileset", "orchid_ui", "pinestamp_tileset"):
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts", d))
from PIL import Image
import tsio
import kit_ext as K

OUT = os.path.join(HERE, "mockups")
KIT = json.load(open(os.path.join(ROOT, "dev_scripts/pinestamp_tileset/kit.json")))
CROPS = {k: {n: int(v, 16) for n, v in d.items()} for k, d in KIT["pinestamp_allotments"]["crops"].items()}
PICS = os.path.join(ROOT, "graphics/object_events/pics")
GRASS, SAND, BERRY_SOIL, SIGN = 0x001, 0x121, 0x10c, 0x003
FACE = {"down": (0, 0), "up": (1, 0), "left": (2, 0), "right": (2, 1)}      # frame, mirrored


def strip(path, frame, w=16, h=32, flip=False, pal=None):
    im = Image.open(path).crop((frame * w, 0, frame * w + w, h))
    im = K.sheet_rgba(im, pal)
    return im.transpose(Image.FLIP_LEFT_RIGHT) if flip else im


class World:
    def __init__(self, w, h, rel="pinestamp_allotments"):
        self.w, self.h, self.rel = w, h, rel
        self.pair = tsio.Pair("primary/general", "secondary/" + rel)
        self.g = {(x, y): GRASS for x in range(w) for y in range(h)}
        self.sprites = []                                                   # (feet y, image, x, y in pixels)

    # ------------------------------------------------------------------ ground
    def road(self, rects):
        on = {(x, y) for x0, y0, x1, y1 in rects for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}
        inside = lambda x, y: (x, y) in on or not (0 <= x < self.w and 0 <= y < self.h)       # noqa: E731
        for x, y in on:
            n, s, e, w = inside(x, y - 1), inside(x, y + 1), inside(x + 1, y), inside(x - 1, y)
            self.g[x, y] = SAND + (0 if n and s else -8 if not n else 8) + (0 if e and w else -1 if not w else 1)

    def trees(self, cells, soft=True):
        """soft: the crowns overlap what is behind, if that is grass"""
        T = set(cells)
        for x, y in sorted(T):
            for i in (0, 1):
                self.set(x + i, y, 0x1d4 + i)
                self.set(x + i, y + 1, (0x1e4 if (x, y + 2) in T else 0x1dc) + i)
                if y and (x, y - 2) not in T and (self.g.get((x + i, y - 1)) == GRASS or self.g.get((x + i, y - 1)) in (0x1dc, 0x1dd)):
                    self.set(x + i, y - 1, (0x1ce if self.g[x + i, y - 1] == GRASS else 0x1e4) + i)

    def set(self, x, y, m):
        if (x, y) in self.g:
            self.g[x, y] = m

    def piece(self, name, x, y, skip_grass=False):
        for j, r in enumerate(KIT[self.rel]["prefabs"][name]):
            for i, c in enumerate(r):
                m = int(c.split("/")[0], 16)
                if not (skip_grass and m == GRASS):
                    self.set(x + i, y + j, m)

    # ------------------------------------------------------------------ farm
    def bed(self, x, y, back=(), front=(), wet=(), fence=True, sprinklers=False):
        """fence's top-left at x, y. back / front: up to six crop names; wet: (column, 'b' or 'f')"""
        if fence:
            self.piece("Fence round a bed, 10 x 8", x, y)
        self.piece("Bed, 12 plots" + (", sprinklers" if sprinklers else ""), x + 1, y + 1, True)
        for row, crops, j in (("b", back, 3), ("f", front, 5)):
            for i in range(6):
                c = (list(crops) + [None] * 6)[i] or "Bare"
                w = wet == "all" or (i, row) in wet
                self.set(x + 2 + i, y + j, CROPS[c]["wet" if w else "dry"])
                if "top" in CROPS[c]:
                    self.set(x + 2 + i, y + j - 1, CROPS[c]["top"])

    def plot_cell(self, bed_xy, i, row):
        return bed_xy[0] + 2 + i, bed_xy[1] + (3 if row == "b" else 5)

    def berry(self, name, x, y, stage="ripe"):
        self.set(x, y, BERRY_SOIL)
        if name is None:
            return
        n = {"oran": 1, "chesto": 1, "leppa": 2, "nomel": 2, "aspear": 2}.get(name, 3)        # gBerryTreePaletteSlotTable_*
        pal = [tuple(map(int, l.split())) for l in open(os.path.join(ROOT, "graphics/object_events/palettes/npc_%d.pal" % n)).read().split("\n")[3:19]]
        d = os.path.join(PICS, "berry_trees")
        if stage == "sprout":
            im = Image.open(os.path.join(d, "sprout.png")).crop((0, 0, 16, 16))
            im = im.point([v % 16 for v in range(256)]); im = K.sheet_rgba(im, pal)
            self.sprites.append((y * 16 + 16, im, x * 16, y * 16))
            return
        f = {"ripe": 5, "flower": 3, "tall": 1}[stage]
        im = Image.open(os.path.join(d, name + ".png")).crop((f * 16, 0, f * 16 + 16, 32))
        im = im.point([v % 16 for v in range(256)])
        self.sprites.append((y * 16 + 16, K.sheet_rgba(im, pal), x * 16, y * 16 - 16))

    # ------------------------------------------------------------------ people and Pokemon
    def who(self, name, x, y, face="down", frame=None):
        f, flip = FACE[face]
        self.sprites.append((y * 16 + 16, strip(os.path.join(PICS, "people", name + ".png"), f if frame is None else frame, flip=flip), x * 16, y * 16 - 16))

    def player(self, x, y, face="up", watering=False):
        if watering:
            f, flip = {"down": (1, 0), "up": (3, 0), "left": (5, 0), "right": (5, 1)}[face]
            self.sprites.append((y * 16 + 16, strip(os.path.join(PICS, "people/brendan/watering.png"), f, 32, flip=flip), x * 16 - 8, y * 16 - 16))
        else:
            self.who("brendan/walking", x, y, face)

    def mon(self, name, x, y, face="down", step=0):
        """followers' sheets: 6 frames of 32 x 32, down down up up left left"""
        d = os.path.join(ROOT, "graphics/pokemon", name)
        f = {"down": 0, "up": 2, "left": 4, "right": 4}[face] + step
        im = strip(os.path.join(d, "overworld.png"), f, 32, 32, face == "right", K.load_jasc(os.path.join(d, "overworld_normal.pal")))
        self.sprites.append((y * 16 + 16, im, x * 16 - 8, y * 16 - 16))

    def misc(self, name, x, y, frame):
        """tractor and wagon: 64 x 64, feet at the bottom of cell y"""
        im = strip(os.path.join(PICS, "misc", name + ".png"), frame, 64, 64)
        self.sprites.append((y * 16 + 16, im, x, y * 16 - 48))

    def emote(self, name, x, y):
        im = Image.open(os.path.join(ROOT, "graphics/field_effects/pics", "emotion_%s.png" % name)).crop((0, 0, 16, 16))
        self.sprites.append((9999, K.sheet_rgba(im), x * 16, y * 16 - 32))

    # ------------------------------------------------------------------ drawing
    def draw(self):
        im = Image.new("RGB", (self.w * 16, self.h * 16)); top = Image.new("RGBA", im.size)
        for (x, y), m in self.g.items():
            self.pair.render_meta(im, m, x * 16, y * 16)
            if self.pair.attr(m) >> 12 == 0:                                # NORMAL layer: the top half covers people
                for i, e in enumerate(self.pair.meta(m)[4:]):
                    t, cols = self.pair.tile(e & 1023), self.pair.pal(e >> 12)
                    for b in range(8):
                        for a in range(8):
                            c = t[7 - b if e >> 11 & 1 else b][7 - a if e >> 10 & 1 else a]
                            if c:
                                top.putpixel((x * 16 + i % 2 * 8 + a, y * 16 + i // 2 * 8 + b), cols[c] + (255,))
        im = im.convert("RGBA")
        if getattr(self, "over", None):                                     # new art that isn't in a tileset yet
            im.alpha_composite(self.over)
        for _, s, x, y in sorted(self.sprites, key=lambda p: p[0]):
            if _ < 9999:
                im.paste(s, (x, y), s)
        im.alpha_composite(top)
        for _, s, x, y in self.sprites:
            if _ == 9999:
                im.paste(s, (x, y), s)
        return im


def screen(im, px, py):
    """the 240 x 160 the player sees, standing on cell px, py"""
    x, y = px * 16 - 112, py * 16 - 72
    assert 0 <= x <= im.width - 240 and 0 <= y <= im.height - 160, (px, py)
    return im.crop((x, y, x + 240, y + 160))


# ====================================================================== the farm, 48 x 42
# The upper yard stands on a low bank, with the buildings at different depths round a sand yard. Lanes run down between the beds.
# It opens from east (the town and cottage) to west (the ranch), one piece of overgrown land at a time.
B1, B2, B3, B4, NEIGHBOUR = (30, 18), (17, 19), (4, 18), (8, 31), (30, 31)
BERRIES = ("oran", "pecha", "leppa", "cheri", "sitrus", "lum", "razz", "nomel", "chesto", "aspear")
PATCH, BOARD, ROAD = (28, 5), (36, 14), 15
LAND = {1: [(14, 14, 27, 29)], 2: [(2, 2, 23, 13)], 3: [(0, 14, 13, 29)], 4: [(2, 30, 28, 39)], 5: [(24, 0, 25, 12)]}
BANK = {"l": 0xd5, "m": 0x87, "r": 0xd6}


def strip_of(w, x0, x1, y):
    """a low bank, one row high"""
    for x in range(x0, x1 + 1):
        w.set(x, y, BANK["l"] if x == x0 else BANK["r"] if x == x1 else BANK["m"])


def pond(w, x0, y0, x1, y1):
    for x in range(x0, x1 + 1):
        for y in range(y0, y1 + 1):
            r = 0xc8 if y == y0 else 0xd8 if y == y1 else 0xd0
            w.set(x, y, r + (0 if x == x0 else 2 if x == x1 else 1))


def berry_patch(w, stages):
    """two rows of five on General's rimmed berry soil: a soil row with its own top edge, then the rim below it, which you walk along"""
    x0, y0 = PATCH
    for k in (0, 1):
        for i in range(7):
            e = 0 if i == 0 else 2 if i == 6 else 1
            w.set(x0 + i, y0 + 2 * k, 0x14b + e); w.set(x0 + i, y0 + 2 * k + 1, 0x113 + e)
        for i in range(5):
            s = stages[5 * k + i]
            if s:
                w.berry(BERRIES[5 * k + i], x0 + 1 + i, y0 + 2 * k, s)


def pen(w, x0, y0, x1, y1, gate, side="s"):
    """a fence with a one-cell gate in its south or north side"""
    K_ = KIT["pinestamp_allotments"]["prefabs"]
    F = {k: int(K_["Fence, " + k][0][0].split("/")[0], 16) for k in ("left", "ew", "right", "ns")}
    R = [[int(c.split("/")[0], 16) for c in r] for r in K_["Fence round a bed, 10 x 8"]]
    for y, row, s in ((y0, 0, "n"), (y1, 7, "s")):
        for x in range(x0, x1 + 1):
            g = s == side
            if g and x == gate:
                w.set(x, y, GRASS); continue
            w.set(x, y, R[row][0] if x == x0 else R[row][9] if x == x1 else F["left"] if g and x == gate + 1 else F["right"] if g and x == gate - 1 else F["ew"])
    for y in range(y0 + 1, y1):
        w.set(x0, y, F["ns"]); w.set(x1, y, F["ns"])


def overgrow(w, part, keep=None):
    """land still to clear, each part thicker than the last. keep(x, y): only these cells, for a half-cleared view"""
    keep = keep or (lambda x, y: True)
    for x0, y0, x1, y1 in LAND[part]:
        big = set()
        if part in (2, 3, 4, 5):                                            # trees first, then the gaps
            for y in range(y0, y1, 2):
                for x in range(x0 + x0 % 2, x1, 2):
                    n = (x * 11 + y * 7 + x * y // 4) % 10
                    if n < {2: 3, 3: 3, 4: 8, 5: 4}[part] and keep(x, y) and keep(x + 1, y + 1):
                        big.add((x, y))
        for x in range(x0, x1 + 1):
            for y in range(y0, y1 + 1):
                if w.g.get((x, y)) in TREE or not keep(x, y):
                    continue
                n = (x * 7 + y * 13 + x * y) % 12
                w.set(x, y, {1: (0x00d,) * 5 + (0x00e,) * 3 + (GRASS,) * 3 + (0x015,), 2: (0x015,) * 6 + (0x00e,) * 4 + (0x00d,) * 2,
                             3: (0x0e0,) * 4 + (0x00e,) * 3 + (0x00d,) * 4 + (GRASS,), 4: (0x00e,) * 6 + (0x015,) * 3 + (0x0e0,) * 3, 5: (0x0e0,) * 7 + (0x00e,) * 5}[part][n])
        w.trees([c for c in big if all(w.g.get((c[0] + i, c[1] + j)) not in TREE for i in (0, 1) for j in (0, 1))], soft=False)


TREE = {0x1d4, 0x1d5, 0x1e4, 0x1e5, 0x1dc, 0x1dd}


def fence(w, x0, x1, y):
    """a straight run of rail, ends tidied"""
    K_ = KIT["pinestamp_allotments"]["prefabs"]
    for x in range(x0, x1 + 1):
        w.piece("Fence, left" if x == x0 else "Fence, right" if x == x1 else "Fence, ew", x, y)


def seam(w):
    """the town draws the farm's 8 east columns in its own tileset: General's blocks and the log house only"""
    ok = {int(c.split("/")[0], 16) for k in ("Log house, 5 wide", "Log house, 4 wide") for r in KIT["pinestamp_allotments"]["prefabs"][k] for c in r}
    bad = {(x, y): hex(m) for (x, y), m in w.g.items() if x >= w.w - 8 and m > 511 and m not in ok}
    assert not bad, bad


def farm(stage, people=True, land=None, keep=None):
    """stage: new, growing, full. land: how many pieces have been cleared, 0 to 5"""
    land = {"new": 0, "growing": 2, "full": 5}[stage] if land is None else land
    w = World(48, 42); P_ = w.piece
    full, new, west = stage == "full", stage == "new", land >= 3
    lanes = [(0 if west else 14 if land else 28, 15, 47, 16), (38, 12, 39, 14), (5 if west else 14 if land else 28, 28, 39, 29)]
    if land >= 1:
        lanes += [(14, 17, 15, 29)]
    if land >= 2:                                                           # a stepped court: the barn stands at its back, the shed further forward
        lanes += [(4, 7, 11, 9), (4, 10, 18, 11), (16, 12, 17, 14)]      # down to the road through piece 1, so piece 2 can be used by itself
    if land >= 5:
        lanes += [(24, 0, 25, 14)]
    if land >= 4:
        lanes += [(19, 30, 20, 36), (19, 35, 26, 36)]
    w.road(lanes)
    edge = [(x, 0) for x in range(0, 48, 2) if x != 24] + [(x, 40) for x in range(0, 48, 2)] + [(0, y) for y in range(2, 40, 2) if not (west and y in (14, 16))]
    edge += [(46, y) for y in range(2, 40, 2) if y not in (14, 16)]
    edge += [(2, 2), (12, 2), (22, 2), (20, 2), (26, 2), (44, 2), (44, 4), (42, 2), (44, 10), (44, 18), (44, 20), (42, 24), (44, 24), (44, 26), (42, 36), (44, 36), (44, 38), (42, 38), (40, 38),
             (2, 38), (4, 38), (44, 30), (2, 30), (26, 38), (28, 38), (2, 12)]
    edge += [(14, 4), (16, 4), (18, 6), (36, 6), (38, 6), (40, 6), (42, 6), (40, 8), (42, 9), (34, 2), (36, 2)]      # close behind the roofs, so the buildings stand in front
    edge += [(28, 18), (2, 20), (42, 22), (40, 32), (42, 30)]                  # between the beds, nearer the camera
    w.trees(edge)
    strip_of(w, 4, 15, 13); strip_of(w, 18, 23, 13); strip_of(w, 26, 32, 13)
    P_("Farm cottage", 35, 8, skip_grass=True); pond(w, 28, 10, 32, 12)
    for x, y in ((40, 11), (41, 11), (40, 10), (42, 19), (41, 20), (43, 34), (33, 10), (27, 11), (40, 13), (37, 13), (27, 12)):
        w.set(x, y, 4)
    w.set(*BOARD, SIGN)
    # the neighbour's plot and the first bed
    w.bed(*NEIGHBOUR, back=["Cabbage"] * 3 + ["Young"] * 3, front=["Carrots"] * 4 + ["Seedling"] * 2, wet={(i, "b") for i in range(6)}); pen(w, 30, 31, 39, 38, 34, "n")
    P_("Rain butt", 28, 35)
    P_("Plot marker", 37, 26)
    if new:
        w.bed(*B1); berry_patch(w, [None] * 10); P_("Sacks of seed", 29, 22); P_("Spade and fork", 29, 20)
        if people:
            w.who("expert_m", 37, 17, "right"); w.player(38, 17, "left")
    else:
        berry_patch(w, ["ripe"] * 10 if full else ["ripe", "flower", "ripe", "tall", "sprout", "sprout", "tall", None, None, None])
        P_("Spade and fork", 29, 20); P_("Rain butt", 28, 22); P_("Crate of cabbages", 29, 22)
        if full:
            w.bed(*B1, back=["Tomatoes"] * 3 + ["EggantBerries"] * 3, front=["PakChoi"] * 6, wet="all", sprinklers=True)
        else:
            w.bed(*B1, back=["Carrots"] * 2 + ["Young"] * 4, front=["Seedling"] * 4, wet={(i, "b") for i in range(6)} | {(0, "f"), (1, "f")})
    if land >= 1:
        if full:
            w.bed(*B2, back=["Sweetcorn"] * 6, front=["Pumpkin"] * 3 + ["Strawberries"] * 3, wet="all", sprinklers=True)
        elif new:
            w.bed(*B2)
        else:
            w.bed(*B2, back=["Wheat"] * 3 + ["Young"] * 3, front=["PakChoi"] * 3 + ["Strawberries"] * 3, wet={(i, "f") for i in range(6)})
        P_("Scarecrow", 27, 24); P_("Plot marker", 24, 27); w.set(16, 18, 4); w.set(19, 18, 4)
    if land >= 2:
        fence(w, 4, 14, 12); fence(w, 19, 22, 12)
        P_("Tool shed", 15, 6); P_("Crate of tomatoes", 14, 9); P_("Crate of squash", 18, 9); w.set(19, 9, 4); w.set(20, 11, 4); w.set(22, 9, 4); P_("Round bale", 12, 8)
        if full:
            P_("Barn", 5, 2); P_("Bale stack", 10, 5); P_("Sacks of seed", 4, 6); P_("Wheelbarrow", 20, 7); P_("Compost bay", 20, 9); P_("Hand pump", 2, 9); P_("Hay bale", 3, 7)
        else:
            P_("Plot marker", 7, 6)
    if land >= 3:
        if full:
            w.bed(*B3, back=["Wheat"] * 6, front=["Cabbage"] * 3 + ["Carrots"] * 3, wet="all", sprinklers=True); P_("Compost bay", 2, 23)
        else:
            w.bed(*B3)
        P_("Plot marker", 11, 26)
    if land >= 4:
        if full:
            w.bed(*B4, back=["Wheat"] * 6, front=["Pumpkin"] * 6, wet="all", sprinklers=True)
        else:
            w.bed(*B4)
        pen(w, B4[0], B4[1], B4[0] + 9, B4[1] + 7, 12, "n"); w.trees([(26, 32)])
        if full:
            P_("Greenhouse", 23, 31); P_("Crate of tomatoes", 26, 34); P_("Rain butt", 22, 33); P_("Scarecrow, pumpkin head", 18, 37); P_("Bale stack", 5, 34); P_("Round bale", 6, 36); P_("Hay bale", 4, 36)
            w.set(21, 38, 4); w.set(24, 38, 4)
        else:
            P_("Plot marker", 24, 34)
    if full:
        w.misc("wagon", 330, 16, 0); w.misc("tractor", 380, 16, 2)
    if people and full:
        w.who("expert_m", 9, 11); w.player(7, 22, "up"); w.mon("lillipup", 8, 22, "left"); w.who("hiker", 43, 16, "left"); w.who("woman_1", 20, 29, "left")
    elif people and stage == "growing":
        w.who("expert_m", 26, 16); w.player(22, 23, "down", True); w.who("hiker", 43, 15, "left")
    if keep:
        overgrow(w, land, keep)
    for k in range(land + 1, 6):
        overgrow(w, k)
    seam(w)
    return w


# ====================================================================== the ranch (existing farm art only; trough, gates and hay rack are not drawn)
def ranch():
    w = World(48, 42); P_ = w.piece
    w.road([(6, 15, 47, 16), (8, 7, 15, 9), (5, 10, 21, 11), (12, 12, 13, 14), (36, 6, 42, 7), (35, 8, 36, 14), (28, 11, 34, 12), (22, 17, 23, 38), (24, 29, 27, 30)])
    edge = [(x, 0) for x in range(0, 48, 2)] + [(x, 40) for x in range(0, 48, 2)] + [(0, y) for y in range(2, 40, 2)] + [(46, y) for y in range(2, 40, 2) if y not in (14, 16)]
    edge += [(2, 2), (4, 2), (2, 4), (2, 6), (4, 6), (2, 14), (2, 16), (24, 2), (26, 2), (24, 4), (24, 6), (44, 2), (44, 4), (2, 36), (2, 38), (4, 38), (44, 38), (42, 38), (44, 18), (44, 36), (44, 12), (20, 2), (22, 2),
             (18, 4), (20, 4), (28, 4), (30, 4), (32, 4), (16, 2), (34, 2), (20, 34), (40, 10), (42, 10)]
    w.trees(edge)
    strip_of(w, 4, 11, 13); strip_of(w, 14, 23, 13); strip_of(w, 26, 34, 13); strip_of(w, 37, 43, 13)
    P_("Barn", 8, 2); P_("Bale stack", 13, 5); P_("Tool shed", 3, 8); P_("Log house, 4 wide", 18, 6); P_("Crate of cabbages", 17, 9); P_("Round bale", 15, 8); P_("Hay bale", 7, 6)
    P_("Barn", 28, 6); P_("Round bale", 33, 9); P_("Log house, 5 wide", 37, 2); P_("Sacks of seed", 36, 5); P_("Hay bale", 34, 7); P_("Rain butt", 42, 4); P_("Hand pump", 39, 9)
    fence(w, 4, 11, 12); fence(w, 14, 21, 12); fence(w, 37, 43, 12)
    pen(w, 3, 18, 20, 30, 16, "n"); pen(w, 25, 18, 42, 27, 29, "n"); pen(w, 28, 31, 41, 38, 33, "n"); pen(w, 6, 33, 18, 38, 12, "n")
    pond(w, 5, 25, 9, 28); P_("Hay bale", 5, 20); P_("Round bale", 39, 20); P_("Rain butt", 18, 19); P_("Rain butt", 27, 19); P_("Hay bale", 38, 24)
    for x, y in ((11, 28), (17, 27), (18, 28), (27, 25), (36, 25), (22, 10), (23, 10), (38, 8), (30, 36), (39, 36), (8, 36), (14, 31), (26, 33), (27, 34)):
        w.set(x, y, 4)
    w.trees([(14, 24), (34, 34)])
    for n, x, y, f in (("wooloo", 10, 21, "left"), ("wooloo", 7, 23, "right"), ("mareep", 16, 22, "down"), ("miltank", 29, 22, "right"), ("ponyta", 34, 21, "left"), ("ponyta", 37, 23, "down")):
        w.mon(n, x, y, f)                                                   # six animals, four species at most
    w.who("expert_m", 13, 22, "left"); w.player(11, 21, "left"); w.who("camper", 33, 24, "left"); w.who("woman_1", 22, 20)
    w.misc("wagon", 540, 16, 2); w.misc("tractor", 130, 11, 2)
    return w


# ====================================================================== the town, as installed, on market day
def market():
    import town_layouts as TL
    t = TL.town_b("market", farm=True)
    w = World(t.w, t.h, "pinestamp")
    w.g = {k: v[0] for k, v in t.g.items()}
    for n, x, y in t.people:
        if n != "expert_m.png":
            w.who(n[:-4], x, y, "down")
    return w


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    for n, w in (("map_1_new", farm("new")), ("map_2_growing", farm("growing")), ("map_3_full", farm("full")), ("map_4_market", market()), ("map_5_ranch", ranch())):
        w.draw().convert("RGB").save(os.path.join(OUT, n + ".png"))
