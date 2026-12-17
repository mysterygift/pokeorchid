"""The two buildings. Rooms, walls, barriers, buttons and the generators are New Mauville's own metatiles (gTileset_BikeShop), B1F is the
hidden base's (gTileset_ChanguBase). New: the beam, the steel gantry plate, the pit's edge and the core's overheated palette.
usage: .venv/bin/python -B interior.py OUT_DIR"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "senoko_gym"), os.path.join(HERE, "..", "tile_depth")]
import kit as gym
import ppkit as K
import art
from PIL import Image, ImageDraw
gym.PAL.update(K.PEOPLE_PAL)
T = 16
NM = lambda m: K.tile_img("BikeShop", m, "gTileset_Building")
BASE = lambda m: K.tile_img("ChanguBase", m)


_two = {}


def two_layers(sec, m, prim):
    if (sec, m, prim) not in _two:
        pr = K.P("gTileset_" + sec, prim); at = pr.attr(m) >> 12; b, t = Image.new("RGB", (T, T)), Image.new("RGBA", (T, T)); pr.render_meta(b, m, 0, 0, (0,) if at == 0 else (0, 1))
        if at == 0:
            q = [Image.new("RGB", (T, T), c) for c in ((255, 0, 255), (0, 255, 0))]          # two keys, so that no colour is taken for a gap
            for z in q:
                for i in range(4): pr.render_entry(z, pr.meta(m)[4 + i], i % 2 * 8, i // 2 * 8, True)
            for j in range(T):
                for i in range(T):
                    if q[0].getpixel((i, j)) == q[1].getpixel((i, j)): t.putpixel((i, j), q[0].getpixel((i, j)) + (255,))
        _two[sec, m, prim] = b, t, pr.attr(m) & 255
    return _two[sec, m, prim]


class Floor:
    def __init__(self, w, h, void=(0, 0, 0)):
        self.w, self.h = w, h
        self.low = Image.new("RGB", (w * T, h * T), void)      # what people walk on, and in front of
        self.top = Image.new("RGBA", (w * T, h * T))           # what they walk behind
        self.beh = {}                                          # cell -> metatile behaviour, if it has one
        self.walk = set(); self.gatecells = {}; self.tops = []; self.used = set()

    @property
    def im(self):
        q = self.low.copy(); q.paste(self.top, (0, 0), self.top); return q

    def meta(self, x, y, sec, m, prim="gTileset_Building"):
        """a metatile from a tileset of the game, its upper layer over people if that's how the game has it"""
        b, t, beh = two_layers(sec, m, prim); self.low.paste(b, (x * T, y * T)); self.top.paste(t, (x * T, y * T))
        if beh == 0x60: self.beh[x, y] = "MB_NON_ANIMATED_DOOR"
        else: self.beh.pop((x, y), None)

    def put(self, x, y, m, walk=None, base=False):
        self.used.add((base, m)); self.meta(x, y, "ChanguBase" if base else "BikeShop", m, "gTileset_General" if base else "gTileset_Building")
        if walk is True: self.walk.add((x, y))
        if walk is False: self.walk.discard((x, y))

    def room(self, x0, y0, x1, y1):
        """floor x0..x1, y0..y1 inside New Mauville walls: two rows above, two below, one column each side"""
        l, r = x0 - 1, x1 + 1
        for x in range(x0, x1 + 1):
            self.put(x, y0 - 2, 543); self.put(x, y0 - 1, 551); self.put(x, y0, 629 if x == x0 else 559, True)
            for y in range(y0 + 1, y1 + 1): self.put(x, y, 637 if x == x0 else 528, True)
            self.put(x, y1 + 1, 633 if x == x0 else 567); self.put(x, y1 + 2, 551)
        for y in range(y0 - 1, y1 + 1): self.put(l, y, 624); self.put(r, y, 626)
        for x, y, m in ((l, y0 - 2, 616), (r, y0 - 2, 618), (l, y1 + 1, 632), (r, y1 + 1, 634), (l, y1 + 2, 640), (r, y1 + 2, 642)): self.put(x, y, m)

    def hall_h(self, xr, xl, y):
        """a passage one row high from the room whose right wall is xr to the one whose left wall is xl"""
        for dy, a, m, b in ((-2, 652, 543, 651), (-1, 660, 551, 659), (0, 639, 559, 559), (1, 654, 567, 653), (2, 662, 551, 661)):
            self.put(xr, y + dy, a, dy == 0); self.put(xl, y + dy, b, dy == 0)
            for x in range(xr + 1, xl): self.put(x, y + dy, m, dy == 0)
        self.put(xl + 1, y, 638, True); self.put(xl + 1, y + 1, 645, True)

    def hall_v(self, x, ya, yb):
        """a passage two columns wide (x, x + 1) down from the room whose last floor row is ya to the one whose first is yb"""
        for y in range(ya + 1, yb):
            k = {ya + 1: (653, 654), ya + 2: (661, 662), yb - 2: (651, 652), yb - 1: (659, 660)}.get(y, (624, 626))
            self.put(x - 1, y, k[0]); self.put(x + 2, y, k[1]); self.put(x, y, 645 if y == ya + 1 else 637, True); self.put(x + 1, y, 528, True)
        self.put(x - 1, yb, 559, True); self.put(x, yb, 638, True); self.put(x + 1, yb, 528, True); self.put(x + 2, yb, 639, True)

    def door_s(self, x, y1):
        """the way out: an opening in the bottom wall, with a mat"""
        self.put(x - 1, y1 + 1, 653); self.put(x - 1, y1 + 2, 661); self.put(x, y1 + 1, 645, True); self.put(x, y1 + 2, 637, True); self.put(x + 1, y1 + 1, 654); self.put(x + 1, y1 + 2, 662)
        self.beh[x, y1 + 2] = "MB_SOUTH_ARROW_WARP"

    def barrier(self, x, y, blue, shut, name):
        if shut:
            for dy, m in ((-2, 694), (-1, 702), (0, 710), (1, 718)): self.put(x, y + dy, m + blue)
            self.walk.discard((x, y))
        self.gatecells[name] = (x, y)

    def stamp(self, x, y, rows, solid=True):
        for j, r in enumerate(rows):
            for i, m in enumerate(r):
                if m: self.put(x + i, y + j, m, False if solid else None)

    def piece(self, a, x, y, solid=(), dy=0):
        X, Y = int(x * T), int(y * T) + dy; low, top = self.low.load(), self.top.load()
        for i, j in [*a.shadow, *((i, j) for j in range(a.h) for i in range(a.w) if a.px[j][i])]:      # it's drawn on what was seen there
            i += X; j += Y
            if 0 <= i < self.top.width and 0 <= j < self.top.height and top[i, j][3]: low[i, j] = top[i, j][:3]; top[i, j] = (0, 0, 0, 0)
        art.lay(self.low, a, X, Y); self.walk -= set(solid)

    def plate(self, x0, y0, x1, y1, drop=True, tone=None):
        """steel gantry. Second pass: the front shows a girder (flange, posts, dark web, flange), the tread darkens towards the far-from-light
        corner, and the shade falls a storey down, so it lands well clear of the plate. tone="dark" is the low plinth in B1F, which keeps the thin edge"""
        girder = [art.PALE, art.HAZE, art.SLATE, "web", "web", "web", "web", art.GREY, art.NAVY] if tone != "dark" else [art.PALE, art.HAZE, art.GREY, art.SLATE, art.NAVY]
        sx, sy = (12, 22) if tone != "dark" else (6, 14)
        x9, y9 = min(self.low.width, (x1 + 1) * T + sx), min(self.low.height, (y1 + 1) * T + max(sy, len(girder))); box = (x0 * T, y0 * T, x9, y9); up = self.top.crop(box); self.low.paste(up, box[:2], up); self.top.paste((0, 0, 0, 0), box)
        px = self.low.load()
        if drop:
            for y in range(y0 * T + sy, (y1 + 1) * T + sy):
                for x in range(x0 * T + sx, (x1 + 1) * T + sx):
                    if x < self.low.width and y < self.low.height: px[x, y] = tuple(int(v * .72) for v in px[x, y])
        for y in range(y0 * T, (y1 + 1) * T + len(girder)):
            for x in range(x0 * T, (x1 + 1) * T):
                X, Y = x - x0 * T, y - y0 * T; R, B = (x1 + 1 - x0) * T - 1, (y1 + 1 - y0) * T - 1
                if Y > B:
                    c = girder[Y - B - 1]
                    if c == "web": c = art.STEEL if X in (0, R) else art.MIST if X % 8 == 3 else art.GREY if X % 8 == 4 else art.STEEL
                elif X == 0 or Y == 0: c = art.SLATE
                elif X == R: c = art.STEEL
                elif X in (1, 2) or Y in (1, 2): c = art.WHITE
                elif X in (R - 1, R - 2): c = art.HAZE
                elif tone != 'dark' and (X >= R - 5 or Y >= B - 2): c = art.HAZE if (X + Y) % 2 or X >= R - 3 or Y >= B - 1 else art.MIST
                else:
                    u, v = X % 8, Y % 8
                    c = art.HAZE if (u, v) in ((1, 2), (2, 1), (5, 5), (6, 6)) else art.GREY if (X % 16 == 15 or Y % 16 == 15) else art.MIST
                if tone == 'dark': c = {art.WHITE: (160, 168, 184), art.PALE: (128, 136, 152), art.MIST: (96, 104, 128), art.HAZE: (112, 112, 136), art.GREY: (72, 72, 96), art.SLATE: (72, 72, 96), art.STEEL: (32, 32, 48), art.NAVY: (32, 32, 48)}[c]
                px[x, y] = c
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1): self.walk.add((x, y))

    def beam(self, x0, y0, x1, y1):
        for x in range(x0, x1 + 1):
            for y in range(y0, y1 + 1):
                self.piece(art.beam_v2("h" if y0 == y1 else "v"), x, y); self.walk.add((x, y)); self.beh[x, y] = "MB_BEAM_ACROSS" if y0 == y1 else "MB_BEAM_UP_DOWN"

    def pit(self, x0, y0, x1, y1):
        """a hole in the floor: the far side's face is seen (two steps of wall colour), then the dark"""
        px = self.low.load(); self.top.paste((0, 0, 0, 0), (x0 * T, y0 * T, (x1 + 1) * T, (y1 + 1) * T))
        for y in range(y0 * T, (y1 + 1) * T):
            for x in range(x0 * T, (x1 + 1) * T):
                X, Y = x - x0 * T, y - y0 * T
                c = (65, 74, 106) if Y == 0 else (164, 164, 131) if Y < 9 and X % 16 not in (7, 8) else (139, 139, 106) if Y < 9 else (148, 115, 98) if Y < 14 else (65, 49, 65) if Y < 18 else (24, 24, 40)
                if X < 2 or X >= (x1 + 1 - x0) * T - 2: c = (65, 74, 106)
                if y >= (y1 + 1) * T - 2: c = (65, 74, 106)
                px[x, y] = c
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1): self.walk.discard((x, y))

    def person(self, name, facing, x, y):
        im = gym.person(name, facing); q = Image.new("RGBA", self.top.size); q.paste(self.top); self.low.paste(im.convert("RGB"), (x * T, (y + 1) * T - im.height), im.getchannel("A"))


GEN = [[720, 721, 722, 723], [728, 729, 730, 731], [736, 737, 738, 739], [744, 745, 746, 747]]
MACHINE = [[724, 725], [732, 733], [740, 741]]
SHELF = [[681 + 7, 689], [696, 697]]
CAB, TERM = [[726], [734]], [[727], [735]]


def board(f, x, y, on=False, load=None):
    """the same power board as outside: red without power, blue with it"""
    f.piece(art.panel_v2(1 if on else 0, third=True), x, y - 1, solid=[(x, y)]); f.walk.discard((x, y)); f.boards = getattr(f, "boards", []) + [(x, y, load)]


def stairs(f, x, y, up):
    """the museum's stair arch, three wide, in the wall above floor row y"""
    ids = ((605, 518, 599), (606, 526, 607)) if up else ((609, 519, 611), (610, 527, 612))
    for j, r in enumerate(ids):
        for i, m in enumerate(r):
            f.meta(x - 1 + i, y - 2 + j, "OceanicMuseum", m); f.walk.discard((x - 1 + i, y - 2 + j))
    f.walk.add((x, y - 1)); f.beh[x, y - 1] = "MB_NON_ANIMATED_DOOR"


def crates(f, cells):
    for x, y, m in cells: f.put(x, y, m, False)


STATION_LOADS = ("fans", "green", "blue")


def station(on=("fans",), people=True):
    """on: what has power. The fans do when you come in, the two barriers don't"""
    f = Floor(39, 23)
    f.room(3, 4, 12, 8); f.room(3, 14, 9, 18); f.room(14, 12, 25, 18); f.room(30, 14, 36, 18)
    f.hall_v(5, 8, 14); f.hall_h(10, 13, 16); f.hall_h(26, 29, 16)
    f.barrier(12, 16, 0, "green" not in on, "green"); f.barrier(28, 16, 1, "blue" not in on, "blue")
    f.door_s(6, 18); f.door_s(33, 18)
    f.pit(18, 13, 21, 18); f.beam(18, 16, 21, 16)
    for x in (18, 19, 20, 21): f.walk.discard((x, 12))
    f.stamp(19, 11, TERM); f.stamp(18, 11, CAB); f.stamp(20, 11, CAB); f.stamp(21, 11, TERM)
    stairs(f, 15, 12, False)                                                                  # down to the cellar, and back up this side of the pit
    board(f, 8, 14, "green" in on, "green"); board(f, 9, 4, "fans" in on, "fans"); board(f, 23, 12, "green" in on, "green"); board(f, 25, 12, "blue" in on, "blue")
    f.stamp(3, 3, MACHINE); f.stamp(11, 3, MACHINE); f.stamp(6, 3, [[688, 689], [696, 697]])
    f.stamp(31, 13, MACHINE); f.stamp(35, 13, [[688, 689], [696, 697]])
    crates(f, [(3, 18, 704), (4, 18, 705), (14, 18, 704), (15, 18, 704), (14, 17, 705), (36, 18, 704), (3, 8, 705), (25, 18, 704)])
    if people:
        f.person("worker_m", "down", 4, 15); f.person("scientist_1", "left", 10, 6); f.person("worker_m", "left", 24, 15); f.person("man_5", "up", 34, 17)
    return f


def cellar(people=True):
    """under the pit. You land on the mats, and the stairs come up on the near side"""
    f = Floor(20, 14); f.room(4, 5, 15, 9); stairs(f, 5, 5, True)
    f.stamp(8, 4, [[688, 689], [696, 697]]); f.stamp(14, 4, MACHINE)
    crates(f, [(15, 9, 704), (14, 9, 704), (15, 8, 705), (4, 9, 705), (9, 9, 704)])
    return f


HALL_LOADS = ("Store barrier", "Cooling barrier", "Workshop barrier", "Control barrier", "Crane bridge", "North bridge", "Lift")


def main1(on=(), people=True):
    f = Floor(48, 35)
    f.room(16, 3, 31, 6); f.room(14, 12, 33, 21); f.room(3, 12, 9, 21); f.room(38, 12, 44, 21); f.room(19, 27, 28, 31); f.room(3, 27, 13, 31); f.room(34, 27, 44, 31)
    f.hall_h(10, 13, 18); f.hall_h(34, 37, 18); f.hall_h(14, 18, 29); f.hall_h(29, 33, 29); f.hall_v(23, 21, 27)
    for n, x, y, b in (("Workshop barrier", 12, 18, 1), ("Control barrier", 36, 18, 0), ("Store barrier", 16, 29, 0), ("Cooling barrier", 31, 29, 1)): f.barrier(x, y, b, n not in on, n)
    f.door_s(24, 31)
    for x in (16, 22, 28): f.stamp(x, 11, GEN)
    # stairs, one in each wing, up to the gantries, and one down from the north gantry
    for x, y in ((4, 12), (43 - 3, 12), (20, 3)): stairs(f, x, y, True)
    for c in K.prefab("ChanguTower", "Tower: lift, " + ("open" if "Lift" in on else "shut"))[0]: f.meta(23 + c[0], 1 + c[1], "ChanguTower", c[2], "gTileset_General"); f.walk.discard((23 + c[0], 1 + c[1]))
    if "Lift" in on: f.walk.add((24, 2)); f.beh[24, 2] = "MB_NON_ANIMATED_DOOR"
    f.stamp(7, 11, MACHINE)
    f.stamp(5, 26, [[688, 689], [696, 697]]); f.stamp(7, 26, [[688, 689], [696, 697]]); f.stamp(12, 26, MACHINE)
    f.stamp(35, 26, MACHINE); f.stamp(38, 26, MACHINE); f.stamp(41, 26, MACHINE); f.stamp(20, 26, CAB); f.stamp(28, 26, CAB); f.stamp(30, 2, MACHINE); f.stamp(28, 2, [[688, 689], [696, 697]])
    crates(f, [(3, 31, 704), (4, 31, 704), (3, 30, 705), (6, 30, 704), (7, 30, 705), (10, 29, 704), (13, 31, 705), (9, 21, 704), (8, 21, 705), (14, 21, 704), (33, 21, 705), (44, 21, 704), (38, 21, 704)])
    if people:
        for p in (("worker_m", "down", 26, 28), ("scientist_1", "right", 15, 19), ("worker_m", "left", 31, 19), ("maniac", "down", 8, 29), ("worker_m", "right", 5, 17), ("scientist_2", "left", 41, 16), ("man_5", "up", 39, 30), ("team_aqua/aqua_member_m", "down", 23, 5), ("team_aqua/aqua_member_f", "down", 25, 5)): f.person(*p)
    for x, y, n in BOARDS_1F: board(f, x, y, n in on, n)
    return f


BOARDS_1F = ((22, 27, "Workshop barrier"), (21, 12, "Control barrier"), (10, 27, "Cooling barrier"), (11, 27, "North bridge"), (6, 12, "Cooling barrier"), (22, 3, "Lift"))
BOARDS_2F = ((42, 12, "Crane bridge"), (18, 15, "Store barrier"))
STANDBY = {"Standby set 1": (12, 28), "Standby set 2": (38, 28)}             # the bottom left of each machine, in the Store and the Cooling room


def main2(on=(), people=True):
    below = main1(people=False); f = Floor(48, 35)
    f.low.paste(below.im.crop((13 * T, 10 * T, 35 * T, 24 * T)).point(lambda v: int(v * .46)), (13 * T, 10 * T))
    f.room(3, 12, 9, 21); f.room(38, 12, 44, 21); f.room(19, 4, 28, 7)
    # the rooms open onto the hall: gantries of steel plate
    for dy, m in zip(range(-2, 3), (652, 660, 639, 654, 662)): f.put(10, 17 + dy, m, dy == 0)
    for dy, m in zip(range(-2, 3), (651, 659, 559, 653, 661)): f.put(37, 17 + dy, m, dy == 0)
    f.put(38, 17, 638, True); f.put(38, 18, 645, True)
    f.put(23, 8, 645, True); f.put(24, 8, 528, True); f.put(22, 8, 653); f.put(25, 8, 654); f.put(22, 9, 661); f.put(25, 9, 662); f.put(23, 9, 637, True); f.put(24, 9, 528, True)
    # bridges before the islands they join, so an island covers the bridge's girder and never takes its shade
    f.plate(22, 10, 29, 11)
    if "North bridge" in on: f.plate(28, 12, 28, 14)
    else: f.plate(28, 12, 28, 12)
    f.plate(18, 15, 20, 18)
    if "Crane bridge" in on: f.plate(21, 16, 26, 16)
    else: f.plate(21, 16, 21, 16); f.plate(26, 16, 26, 16)
    f.plate(27, 15, 29, 18); f.plate(11, 14, 13, 19); f.plate(34, 14, 36, 19)
    f.beam(14, 17, 17, 17); f.beam(30, 17, 33, 17)
    for x, y in ((4, 12), (40, 12), (20, 4)): stairs(f, x, y, False)
    f.stamp(6, 11, MACHINE); f.stamp(43, 11, [[688, 689], [696, 697]]); f.stamp(27, 3, MACHINE); f.stamp(23, 3, [[688, 689], [696, 697]])
    for x, y, n in BOARDS_2F: board(f, x, y, n in on, n)
    if people:
        for p in (("scientist_1", "right", 12, 15), ("worker_m", "left", 35, 15), ("team_aqua/aqua_member_m", "down", 23, 11)): f.person(*p)
    return f


import base_art as BA
import basement_board as BB


def dim(a):
    """a piece in the steel of the dark room"""
    for row in a.px:
        for x, c in enumerate(row): row[x] = BA.DIM.get(c, c)
    return a


PLINTH = {(172, 172, 139), (222, 222, 197), (255, 255, 230), (180, 180, 164), (205, 205, 180), (123, 123, 106), (148, 123, 106)}
CX = 30                                        # the column everything in B1F is centred on
B1_ROOMS = {"Lobby": (25, 4, 35, 9), "Control room": (7, 4, 20, 9), "Crew room": (40, 4, 53, 9), "Cable gallery": (4, 15, 56, 18), "Transformer hall": (3, 24, 15, 31), "Switchgear room": (45, 24, 57, 31),
            "Battery room": (3, 37, 15, 43), "Pump room": (45, 37, 57, 43), "Stores": (3, 49, 15, 54), "Torrent's stash": (45, 49, 57, 54), "Cable tunnel": (20, 49, 40, 53), "Generator chamber": (19, 24, 41, 43)}
# way -> the passage: "v" (x of its middle column, last floor row above, first below) or "h" (last column left, first right, upper floor row)
B1_WAYS = {("Lobby", "Control room"): ("h", 20, 25, 7), ("Lobby", "Crew room"): ("h", 35, 40, 7), ("Lobby", "Cable gallery"): ("v", 30, 9, 15), ("Cable gallery", "Transformer hall"): ("v", 9, 18, 24), ("Cable gallery", "Switchgear room"): ("v", 51, 18, 24),
           ("Transformer hall", "Battery room"): ("v", 9, 31, 37), ("Switchgear room", "Pump room"): ("v", 51, 31, 37), ("Battery room", "Stores"): ("v", 9, 43, 49), ("Pump room", "Torrent's stash"): ("v", 51, 43, 49),
           ("Stores", "Cable tunnel"): ("h", 15, 20, 51), ("Torrent's stash", "Cable tunnel"): ("h", 40, 45, 51), ("Cable tunnel", "Generator chamber"): ("v", 30, 43, 49)}
BREAKERS = {"Crew room": (51, 5), "Control room": (18, 5), "Battery room": (14, 38), "Stores": (14, 50), "Switchgear room": (56, 25), "Senoko": (27, 39), "Inka": (33, 39)}
LINE_ORDER = ["Timah and Faber", "Tosa Port and Moongrove", "Pinestamp", "Inka", "Telok, Juran and Corral", "Changu and Bura", "Senoko"]      # the seven trunks, left to right


def basement(people=True, on=(), over=False, lock=True, spare=None, flip=None, frame=0):
    """on: the lines already reconnected; over: Shelly beaten and the generator cold. lock=False leaves every gate open.
    For install_basement.py: spare sets the gates whatever is on, flip turns one of them the other way, frame is the arcs' animation"""
    f = Floor(61, 58, (64, 48, 64)); f.gates = {}
    if spare is None: spare = BB.TOTAL - sum(BB.LINES.get(n, 1) for n in on)
    def put(x, y, m, walk=None): f.put(x, y, m, walk, True)
    def pre(n, x, y):
        for dx, dy, m, col, _ in K.prefab("ChanguBase", "Base: " + n)[0]: put(x + dx, y + dy, m, False if col else None)
    P1, LT, SL, RK = (518, 526), (517, 525), (519, 527), (516, 524)
    def wall(x, y, i):
        q = P1 if i % 7 in (1, 2) else LT if i % 7 == 5 else SL if i % 14 == 10 else RK; put(x, y, q[0]); put(x, y + 1, q[1])
    for x0, y0, x1, y1 in B1_ROOMS.values():
        for x in range(x0, x1 + 1):
            wall(x, y0 - 2, x - x0)
            for y in range(y0, y1 + 1): put(x, y, 512, True)
    late = []                                  # drawn last: gates
    for w, (k, *q) in B1_WAYS.items():
        g = BB.GATES.get(w); shut = bool(lock and g and not over and (spare >= g[1] if g[0] == "arc" else spare < g[1])) ^ (flip == w)
        if k == "v":
            x, a, b = q
            for y in range(a + 1, b):
                for i in (-1, 0, 1): put(x + i, y, 512, True)
            if g and g[0] == "blast":
                for j in (0, 1):
                    for i in (0, 1, 2): pass
                pre("blast door, shut" if shut else "blast door, open", x - 1, b - 2)
                for j in (1, 2): f.walk -= {(x - 1, b - j), (x + 1, b - j)}; f.walk = f.walk - {(x, b - j)} if shut else f.walk | {(x, b - j)}
                f.gates[w] = (x, b - 2)
                for j in (1, 2): f.beh.pop((x, b - j), None)                 # it isn't a way to another map here
            elif g:
                for i in (-1, 0, 1): put(x + i, b - 3, 514, True)
                late.append((BA.arc_v2(True, shut, frame, True), x - 1, b - 4, -2)); f.walk -= {(x - 1, b - 3), (x + 1, b - 3)} | ({(x, b - 3)} if shut else set()); f.gates[w] = (x, b - 4)
        else:
            a, b, y = q
            for x in range(a + 1, b):
                wall(x, y - 2, x)
                for j in (0, 1): put(x, y + j, 512, True)
            if g:
                x = (a + b) // 2; late.append((BA.arc_v2(False, shut, frame, True), x, y - 1, -2))
                if shut: f.walk -= {(x, y), (x, y + 1)}
                f.gates[w] = (x, y - 1)
    def state(n): return "live" if n in on or (over and n != "Inka") else "dead" if n == "Inka" else "hot"
    def trunk(n, cells, block=True, start=None, end=None):
        """a line's cable along a list of cells; each piece looks at its neighbours"""
        c = [start] + cells + [end]; d = lambda p, q: {(0, -1): "n", (0, 1): "s", (1, 0): "e", (-1, 0): "w"}[(q[0] - p[0], q[1] - p[1])]
        for i, p in enumerate(cells):
            s = {d(p, q) for q in (c[i], c[i + 2]) if q}
            if len(s) == 1: s |= {{"n": "s", "s": "n", "e": "w", "w": "e"}[next(iter(s))]}
            kind = "ns" if s == {"n", "s"} else "ew" if s == {"e", "w"} else ("s" if "s" in s else "n") + ("e" if "e" in s else "w")
            f.piece(BA.trunk_v2(kind, state(n), clamp=kind in ("ns", "ew") and i % 4 == 2, third=True), p[0], p[1], solid=[p] if block else [])
    line = lambda *pts: [p for a, b in zip(pts, pts[1:]) for p in [(a[0] + (k if b[0] > a[0] else -k if b[0] < a[0] else 0), a[1] + (k if b[1] > a[1] else -k if b[1] < a[1] else 0)) for k in range(max(abs(a[0] - b[0]), abs(a[1] - b[1])))]] + [pts[-1]]
    # ---- the generator chamber. Seven trunks come up the floor and into the housing; the middle one, Inka's, has been cut through
    hx, hy = CX * T + 8 - BA.W // 2, 24 * T + 8; foot = 24 + (8 + BA.H) // T                     # foot: the first floor row under the sockets
    for x in range(19, 42):
        for y in range(24, 44):
            if x in (25, 35) and 34 < y < 44 and False: put(x, y, 514)
    px = f.low.load(); gx, gy = CX * T + 8, 24 * T + 92
    for r, t in ((124, (28, 0, -14)), (96, (28, 4, -10))) if not over else ():       # the glow on the floor, in three flat steps
        for x, y in art.ovalmask(gx, gy, r):
            if 19 * T <= x < 42 * T and 24 * T <= y < 44 * T: c = f.low.getpixel((x, y)); px[x, y] = tuple(max(0, min(255, v + d)) for v, d in zip(c, t))
    out = {0: 21, 1: 23, 2: 25, 4: 35, 5: 37, 6: 39}
    for i, n in enumerate(LINE_ORDER):
        x = CX - 3 + i
        if i == 3: trunk(n, line((x, foot), (x, foot + 1)), start=(x, foot - 1)); continue
        bend = foot + {0: 0, 6: 0, 1: 2, 5: 2, 2: 4, 4: 4}[i]; pts = [(x, foot), (x, bend), (out[i], bend), (out[i], 43)]
        trunk(n, line(*[p for k, p in enumerate(pts) if not k or p != pts[k - 1]]), start=(x, foot - 1), end=(out[i], 44))
        put(out[i], 43, 513, False)
    g = art.Art(16, 16)                                                                          # the cut end, bare and sparking
    for k, (i, j) in enumerate(((4, 0), (6, 2), (8, 1), (10, 3), (5, 3), (9, 4))): g.put(i, j, art.CORAL); g.put(i, j + 1, art.BRICK)
    if not over: BA.bolt(g, [(6, 4), (9, 8), (5, 11), (10, 14)])
    f.piece(g, CX, foot + 2, solid=[(CX, foot + 2)])
    f.piece(BA.housing_v2(not over, tuple(state(n) for n in LINE_ORDER), True), hx / T, hy / T, solid=[(x, y) for x in range(CX - 4, CX + 5) for y in range(26, foot)])
    src = Image.new("RGB", (64, 64))
    for j, r in enumerate(GEN):
        for i, m in enumerate(r): src.paste(NM(m), (i * T, j * T))
    q = src.load(); cx0, cy0 = CX * T + 8 - 32, hy - 8
    for x, y in art.ovalmask(cx0 + 35, cy0 + 47, 27):
        px[x, y] = tuple(int(v * .7) for v in px[x, y])
    for x in range(64):
        for y in range(64):
            if ((x - 31.5) / 25) ** 2 + ((y - 29) / 28.5) ** 2 <= 1 and q[x, y] not in PLINTH: px[cx0 + x, cy0 + y] = q[x, y] if over else HOT(q[x, y])
    for x in (20, 38): f.piece(dim(art.tank_v2((art.CORAL, art.BRICK) if not over else (art.SKY, art.SKY_D), False)), x - (1 if x == 20 else 0), 23, solid=[(i, j) for i in range(x - (1 if x == 20 else 0), x + (3 if x == 20 else 4)) for j in range(25, 28)])
    cols = art.PIPE if over else art.HOT
    for x in list(range(23, 26)) + list(range(35, 38)): f.piece(art.pipe_v2("h", cols, collar=x in (24, 36), third=True, low=True), x, 26, solid=[(x, 26)])
    # ---- the cable gallery: the same six lines go by along its wall, then down into the floor
    for j, (n, x0, x1) in enumerate((("Timah and Faber", 5, 26), ("Tosa Port and Moongrove", 34, 55))): trunk(n, line((x0, 15), (x1, 15)), end=None); put(x0 if j == 0 else x1, 15, 513, False); put(x1 if j == 0 else x0, 15, 513, False)
    for x in (12, 20, 40, 47): pre("rack a", x, 16) if False else None
    # ---- the cable tunnel under the chamber
    for j, (n, a, b) in enumerate((("Pinestamp", 21, 27), ("Changu and Bura", 33, 39))): trunk(n, line((a, 49), (b, 49))); put(a if j == 0 else b, 49, 513, False); put(b if j == 0 else a, 49, 513, False)
    pre("drum", 0, 0) if False else None
    # ---- rooms
    pre("blast door, open", 29, 2); f.walk.add((30, 3)); f.beh[30, 3] = "MB_NON_ANIMATED_DOOR"; pre("rack a", 26, 4); pre("filing cabinet", 34, 4)
    for x, n in ((8, "console l"), (9, "console radar"), (10, "console list"), (11, "console map"), (12, "console radio"), (13, "console r")): pre(n, x, 4)
    pre("planning table", 9, 7); pre("rack a", 15, 4); pre("rack b", 16, 4)
    pre("lockers", 41, 4); pre("lockers", 43, 4); pre("lockers", 45, 4); pre("carton pile", 48, 4); pre("planning table", 43, 7)
    for x in (3, 12): f.piece(art.transformer_v2(third=False), x, 23, solid=[(i, j) for i in range(x, x + 3) for j in (25, 26)])
    f.piece(art.transformer_v2(True), 3, 28, solid=[(i, j) for i in range(3, 6) for j in (30, 31)]); pre("rack a", 13, 28); pre("rack b", 14, 28); pre("carton pile", 7, 30)
    for x in (46, 47, 48, 53, 54): pre("rack a" if x % 2 else "rack b", x, 24)
    for x in (46, 47, 48, 49): pre("rack b" if x % 2 else "rack a", x, 28)
    for y in (37, 39, 41): pre("generator", 3, y)
    for y in (41,): pre("generator", 12, y)
    pre("rack b", 12, 37); pre("filing cabinet", 11, 37)
    f.piece(dim(art.tank_v2(third=False)), 54, 37, solid=[(i, j) for i in range(54, 58) for j in (39, 40, 41)])
    f.piece(art.pipe_v2("es", third=True, low=True), 53, 40, solid=[(53, 40)]); pre("rack a", 46, 37); pre("rack b", 47, 37); pre("console l", 48, 37)
    for y in (41, 42): f.piece(art.pipe_v2("v", valve=y == 41, third=True, low=True), 53, y, solid=[(53, y)])
    put(53, 43, 513, False); pre("generator", 46, 41)
    for x, y in ((3, 49), (6, 49), (11, 49)): pre("racking a", x, y)
    pre("big crate", 3, 53); pre("carton pile", 6, 53)
    for x, y, n in ((46, 49, "loaded pallet"), (54, 49, "vault"), (56, 49, "big crate"), (46, 52, "big crate"), (55, 53, "loaded pallet"), (53, 53, "carton pile")): pre(n, x, y)
    for n, (x, y) in BREAKERS.items():
        ln = next((l for l, r in BB.BREAKERS.items() if r == n), n); f.piece(art.panel_v2(1 if ln in on or over and n != "Inka" else 0, True, True), x, y - 1, solid=[(x, y)])
    for a, x, y, dy in late: f.piece(a, x, y, dy=dy)
    if people:
        M, W_ = "team_aqua/aqua_member_m", "team_aqua/aqua_member_f"; q = [("scientist_1", "down", 47, 6), (M, "down", 33, 7), (W_, "left", 17, 8), (M, "right", 13, 17), (W_, "left", 44, 17), (M, "down", 8, 28), (W_, "down", 52, 28), (M, "right", 10, 40), (M, "left", 51, 41), (W_, "down", 9, 52),
                                                                          (W_, "right", 50, 51), (M, "down", 26, 52), (M, "right", 27, 37), (M, "left", 33, 37)]
        for p in ([p for p in q if p[0] == "scientist_1"] if over else q + [(W_, "down", 30, 36)]): f.person(*p)
    return f


def HOT(c):
    r, g, b = c
    if g > 200 and r < 190: return (255, 255, 200)                     # its green lamps go white
    if r > b + 40: return (min(255, r + 30), max(0, int(g * .72)), int(b * .55))
    return c


if __name__ == "__main__":
    out = sys.argv[1]
    for n, f in (("station", station()), ("cellar", cellar()), ("main1", main1()), ("main2", main2(("North bridge",))), ("basement", basement(on=("Timah and Faber", "Tosa Port and Moongrove")))):
        f.im.save(out + "/%s.png" % n); print(n, f.im.size, (f.w + 15) * (f.h + 14))
