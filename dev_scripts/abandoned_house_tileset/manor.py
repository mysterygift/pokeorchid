"""The manor: sixteen rooms behind the Abandoned House's front door, and the tileset they're drawn with.

    gTileset_AbandonedManor     every wooden room. The house sheet keeps the ids it has in gTileset_AbandonedHouseInside (0x200-0x2B7);
                                after it, one metatile for each different cell the rooms below use (furniture on its floor or wall)
    gTileset_AbandonedHouseInside   the two cellar rooms, as it was

Each room is described once: floor, furniture, doors, people, things to read. From that come the block data, the map.json files,
the layouts, the map group and the metatile labels. The words are in data/maps/*/scripts.pory and are never written by this.

    .venv/bin/python dev_scripts/abandoned_house_tileset/manor.py --preview <folder>     pictures only
    .venv/bin/python dev_scripts/abandoned_house_tileset/manor.py --write                installs. NOT after Porymap edits

Coordinates are map cells. Column 0 and the last column are the side beams, rows 0-1 the back wall, the floor starts at row 2.
"""
import json
import os
import re
import struct
import sys

import build as B
import manor_pieces as P
from PIL import Image

ROOT = os.path.abspath(B.ROOT)
SHEET = B.sheet_rows("house", range(23), B.house_ground)              # 0x200-0x2B7
B.haunted_rows()                                                       # fills in the floorboards the shadows are cut from
MAP = "AbandonedManor_"
HALL = "AbandonedHouse_House1"                                         # the front door's room keeps its name and id
SOLID, OPEN = 1, 0
# side beams without the joints of 0x208 / 0x20F, for the length of a room
BEAM_L, BEAM_R = 0x200 + len(SHEET), 0x201 + len(SHEET)
SHEET += [(B.VOID, B.cell("house", 2, 5), 0, B.COVERED), (B.VOID, B.cell("house", 2, 4), 0, B.COVERED)]
STAIN = {(205, 131, 123), (164, 98, 90), (131, 74, 65), (106, 57, 41)}


def flat(m):
    """a metatile's two layers as one set of opaque tiles"""
    low, top = m[0], m[1]
    return tuple(tuple(b if b else a for a, b in zip(low[q], top[q])) if top else tuple(low[q]) for q in range(4))


class Room:
    def __init__(self, name, w, h, music="MUS_ABANDONED_SHIP", cellar=False):
        self.name, self.w, self.h, self.music, self.cellar = name, w + 2, h + 2, music, cellar
        self.ground, self.over, self.solid = {}, {}, {}
        self.way, self.front = {}, set()
        self.warps, self.people, self.signs, self.steps, self.states = [], [], [], [], []
        for y in range(self.h):
            for x in range(self.w):
                if cellar:
                    edge = x in (0, self.w - 1)
                    g = 0x200 if edge else (0x30B, 0x313)[y] if y < 2 else 0x2D0
                else:
                    edge = x in (0, self.w - 1)
                    g = ((0x208, 0x20F) if y < 2 else (BEAM_L, BEAM_R))[x > 0] if edge else (0x212, 0x21A)[y] if y < 2 else 0x203
                self.ground[x, y], self.solid[x, y] = g, SOLID if edge or y < 2 else OPEN

    # ---- floor and walls
    def lay(self, ids, x, y, solid=None):
        for j, r in enumerate(ids):
            for i, n in enumerate(r):
                if n is not None:
                    self.ground[x + i, y + j] = n
                    if solid is not None:
                        self.solid[x + i, y + j] = solid
        return self

    def rug(self, x, y, w, h, kind):
        t = {"red": ((0x23A, 0x23B, 0x23C), (0x242, 0x243, 0x244), (0x24A, 0x24B, 0x24C)),
             "green": ((0x250, 0x251, 0x252), (0x258, 0x259, 0x25A), (0x260, 0x261, 0x262)),
             "torn": ((0x24D, 0x24E, 0x24F), (0x255, 0x256, 0x257), (0x25D, 0x25E, 0x25F))}[kind]
        for j in range(h):
            for i in range(w):
                r, c = (0 if j == 0 else 2 if j == h - 1 else 1), (0 if i == 0 else 2 if i == w - 1 else 1)
                self.ground[x + i, y + j] = t[r][c]
        return self

    def hole(self, x, y, w, h):
        for j in range(h):
            self.lay([[0x206] + [0x200] * (w - 2) + [0x207]], x, y + j, SOLID)
        return self

    def window(self, x):
        return self.lay([[0x225, 0x226, 0x227], [0x22D, 0x22E, 0x22F]], x, 0)

    # ---- furniture: x is the left cell, y the row it stands on
    def put(self, name, x, y, solid=SOLID, state=None):
        a = P.piece(name)
        for j in range(a.h // 16):
            for i in range(a.w // 16):
                c = (x + i, y - a.h // 16 + 1 + j)
                px = [tuple(a.px[j * 16 + q // 2 * 8 + r][i * 16 + q % 2 * 8 + k] for r in range(8) for k in range(8)) for q in range(4)]
                if not any(any(t) for t in px):
                    continue
                if state:
                    self.states.append((state + (("_%d" % (j * (a.w // 16) + i)) if a.w * a.h > 512 or j == 0 else ""), c, px))
                    continue
                old = self.over.get(c)
                self.over[c] = [tuple(n or o for n, o in zip(px[q], old[q])) for q in range(4)] if old else px
                if j == a.h // 16 - 1:
                    self.solid[c] = SOLID if self.solid[c] or solid else OPEN
                elif c[1] >= 2:
                    self.front.add(c)                                  # taller than the cell behind it: hides who stands there
        return self

    def stain(self, ids, x, y, state):
        """another look for cells already laid: only the red of the house sheet's stained cloth, over what's there"""
        for j, row in enumerate(ids):
            for i, n in enumerate(row):
                px = [tuple(c if c in STAIN else None for c in t) for t in flat(SHEET[n - 0x200])]
                self.states.append(("%s_%d" % (state, j * len(row) + i), (x + i, y + j), px))
        return self

    def hang(self, name, x, state=None):
        return self.put(name, x, 1, state=state)

    # ---- ways out. Rooms are joined by name in JOINS
    def door(self, name, x):
        """a doorway in the back wall, three cells wide, its opening at x"""
        self.lay([[0x215, 0x216, 0x217], [0x21D, 0x21E, 0x21F]] if not self.cellar else [[0x2DB, 0x2DC, 0x2DD], [0x2E3, 0x2E4, 0x2E5]], x - 1, 0)
        self.solid[x, 1] = OPEN
        self.warps.append((name, x, 1))
        return self

    def stairs(self, name, x):
        self.lay([[0x29B, 0x29C, 0x29D], [0x2A3, 0x2A4, 0x2A5]], x - 1, 0, OPEN)
        for i in (0, -1, 1):
            self.way[x + i, 0] = B.DOOR
            self.warps.append((name if i == 0 else name + "+", x + i, 0))
        return self

    def ladder(self, name, x):
        self.lay([[0x2BF], [0x2C7]], x, 0)
        self.solid[x, 1] = OPEN
        self.warps.append((name, x, 1))
        return self

    def out(self, name, x):
        """the way out at the foot of the room"""
        if self.cellar:
            self.ground[x, self.h - 1] = 0x343
        else:
            self.put("mat", x, self.h - 1, OPEN)
            self.way[x, self.h - 1] = B.SOUTH_ARROW
        self.warps.append((name, x, self.h - 1))
        return self

    def side(self, name, y, east):
        x = self.w - 1 if east else 0
        self.ground[x, y], self.solid[x, y] = 0x203, OPEN
        self.way[x, y] = B.EAST_ARROW if east else B.WEST_ARROW
        self.warps.append((name, x, y))
        return self

    # ---- who and what
    def person(self, gfx, x, y, script="0x0", flag="0", move="MOVEMENT_TYPE_DRIFT", rx=0, ry=0, local=None):
        self.people.append(dict(({"local_id": local} if local else {}), graphics_id=gfx, x=x, y=y, elevation=3, movement_type=move,
                                movement_range_x=rx, movement_range_y=ry, trainer_type="TRAINER_TYPE_NONE",
                                trainer_sight_or_berry_tree_id="0", script=script, flag=flag))
        return self

    def read(self, script, *cells):
        for x, y in cells:
            self.signs.append(dict(type="sign", x=x, y=y, elevation=0, player_facing_dir="BG_EVENT_PLAYER_FACING_ANY",
                                   script=(HALL if self.name == HALL else MAP + self.name) + "_EventScript_" + script))
        return self

    def step(self, script, var, value, *cells):
        for x, y in cells:
            self.steps.append(dict(type="trigger", x=x, y=y, elevation=3, var=var, var_value=str(value),
                                   script=(HALL if self.name == HALL else MAP + self.name) + "_EventScript_" + script))
        return self


GONE = "FLAG_HIDE_MANOR_"
rooms = []


def room(*a, **k):
    rooms.append(Room(*a, **k))
    return rooms[-1]


# ================================================================== ground floor
r = room(HALL, 15, 9)
r.out("outside", 8).stairs("up", 8).door("drawing", 3).door("library", 13).side("dining", 6, False).side("ballroom", 6, True)
r.rug(7, 2, 3, 8, "red").lay([[0x29F], [0x2A7], [0x2AF]], 5, 0, SOLID).lay([[0x230], [0x238]], 1, 0)
r.hole(2, 8, 4, 2).lay([[0x23F]], 13, 9, SOLID).lay([[0x26F]], 12, 4)
r.put("candelabra", 6, 2).put("candelabra", 10, 2).hang("portrait", 11).put("book", 1, 2).put("phone", 15, 2)
r.read("Clock", (5, 2)).read("VisitorsBook", (1, 2)).read("Telephone", (15, 2)).read("Portrait", (11, 1)).read("Hole", (3, 8), (4, 8), (2, 8), (5, 8))
r.person("OBJ_EVENT_GFX_HEX_MANIAC", 5, 5, HALL + "_EventScript_Npc1", GONE + "HALL_GUEST", "MOVEMENT_TYPE_FACE_RIGHT", local="LOCALID_MANOR_HALL_GUEST")
r.person("OBJ_EVENT_GFX_DUSCLOPS", 11, 5, HALL + "_EventScript_Npc2", "0", "MOVEMENT_TYPE_FACE_LEFT")

r = room("DrawingRoom", 11, 7)
r.out("hall", 6).rug(5, 4, 3, 3, "torn").hang("boarded window", 3).hang("boarded window", 9).hang("portrait", 6)
r.put("bookcase", 1, 2).put("drawers", 10, 2).put("armchair", 4, 5).put("armchair watching", 8, 5).put("candelabra", 5, 2)
r.read("Chair", (4, 5)).read("ChairSat", (8, 5)).read("Portrait", (6, 1)).read("Window", (3, 1), (9, 1)).read("Drawers", (10, 2), (11, 2))
r.person("OBJ_EVENT_GFX_GENTLEMAN", 9, 2, flag=GONE + "DRAWING_ROOM_MAN")

r = room("Library", 13, 8)
r.out("hall", 7).window(6).put("book", 7, 2)
for x in (1, 2, 3, 4, 5, 9, 10, 11, 12, 13):
    r.put("bookcase", x, 2)
for x in (3, 4, 5, 9, 10, 11):
    r.put("bookcase", x, 6)
r.put("bookcase watching", 5, 6, state="Library_BookcaseWatching")
r.read("Shelves", *[(x, 2) for x in (1, 2, 3, 4, 5, 9, 10, 11, 12, 13)]).read("Stack", *[(x, 6) for x in (3, 4, 5, 9, 10, 11)]).read("Diary", (7, 2))
r.person("OBJ_EVENT_GFX_OLD_WOMAN", 3, 4, rx=2, ry=1)

r = room("DiningRoom", 11, 10)
r.side("hall", 6, True).door("kitchen", 3).lay([[0x230, 0x231], [0x238, 0x239]], 10, 0).hang("portrait", 6)
r.lay([[0x280, 0x281, 0x282], [0x288, 0x289, 0x28A], [0x288, 0x289, 0x28A], [0x288, 0x289, 0x28A], [0x290, 0x291, 0x292]], 5, 4, SOLID)
r.lay([[0x283]], 4, 5).lay([[0x283]], 4, 7).lay([[0x283]], 8, 5).lay([[0x283]], 8, 7).lay([[0x283]], 6, 9)
r.put("candelabra", 5, 2).put("candelabra", 7, 2)
r.stain([[0x2A0, 0x2A1, 0x2A2], [0x2A8, 0x2A9, 0x2AA]], 5, 5, "DiningRoom_Stain")   # its foot is 0x2B0-0x2B2
r.read("Table", *[(x, y) for x in (5, 6, 7) for y in (4, 5, 6, 7)]).read("Card", (6, 8)).read("Portrait", (6, 1))
DIN = dict(flag=GONE + "DINERS", script=MAP + "DiningRoom_EventScript_Diner")
r.person("OBJ_EVENT_GFX_GENTLEMAN", 4, 5, move="MOVEMENT_TYPE_FACE_RIGHT", local="LOCALID_MANOR_DINER_1", **DIN)
r.person("OBJ_EVENT_GFX_WOMAN_2", 8, 5, move="MOVEMENT_TYPE_FACE_LEFT", local="LOCALID_MANOR_DINER_2", **DIN)
r.person("OBJ_EVENT_GFX_LITTLE_GIRL", 4, 7, move="MOVEMENT_TYPE_FACE_RIGHT", local="LOCALID_MANOR_DINER_3", **DIN)
r.person("OBJ_EVENT_GFX_OLD_MAN", 8, 7, move="MOVEMENT_TYPE_FACE_LEFT", local="LOCALID_MANOR_DINER_4", **DIN)
r.step("Sit", "VAR_TEMP_1", 1, (9, 5), (9, 6), (9, 7), (9, 4), (9, 8), (9, 3), (9, 9))

r = room("Kitchen", 9, 6)
r.out("dining", 5).door("cellar", 8).side("scullery", 5, False).side("bootroom", 5, True)
r.put("fridge", 1, 2).put("sink", 2, 2).put("oven", 4, 2).put("wardrobe", 5, 2)
r.read("Fridge", (1, 2)).read("Sink", (2, 2), (3, 2)).read("Oven", (4, 2)).read("Larder", (5, 2))

r = room("Scullery", 6, 5)
r.side("kitchen", 4, True).put("basin", 1, 2).put("washer", 3, 2).hang("boarded window", 2).put("drawers", 5, 2)
r.read("Washer", (3, 2)).read("Basin", (1, 2)).read("Linen", (5, 2), (6, 2))

r = room("BootRoom", 6, 5)
r.side("kitchen", 4, False).put("shoes", 1, 2).put("shoes", 2, 2).put("shoes wet", 3, 2).put("mower", 5, 2).hang("boarded window", 6)
r.lay([[0x230], [0x238]], 1, 0)
r.read("Shoes", (1, 2), (2, 2)).read("ShoesWet", (3, 2)).read("Mower", (5, 2))

r = room("Ballroom", 17, 11)
r.side("hall", 7, False).window(8).hang("boarded window", 4).hang("boarded window", 14).rug(6, 5, 7, 6, "green").hole(14, 9, 3, 2)
for x in (2, 6, 12, 16):
    r.put("candelabra", x, 2)
r.put("armchair", 1, 11).put("armchair", 3, 11).put("armchair watching", 5, 11)
r.read("Chairs", (1, 11), (3, 11), (5, 11)).read("Window", (8, 1), (9, 1), (10, 1))
r.person("OBJ_EVENT_GFX_BEAUTY", 8, 6, rx=5, ry=3).person("OBJ_EVENT_GFX_GENTLEMAN", 11, 8, rx=5, ry=3)
r.person("OBJ_EVENT_GFX_WOMAN_5", 13, 5, rx=4, ry=2).person("OBJ_EVENT_GFX_OLD_MAN", 7, 9, rx=4, ry=2)

# ================================================================== upstairs
r = room("Gallery", 19, 4)
r.out("down", 10).door("master", 2).door("nursery", 6).door("bathroom", 10).door("guest", 14).door("study", 18).side("attic", 4, False)
for i, x in enumerate((4, 8, 12, 16)):
    r.hang("portrait", x).hang("portrait watching", x, state="Gallery_PortraitWatching")
r.read("Portraits", (4, 1), (8, 1), (12, 1), (16, 1))
r.rug(3, 3, 15, 2, "red")
r.person("OBJ_EVENT_GFX_WOMAN_2", 13, 4, flag=GONE + "GALLERY_WOMAN", move="MOVEMENT_TYPE_FACE_UP", local="LOCALID_MANOR_GALLERY_WOMAN")

r = room("MasterBedroom", 9, 8)
r.out("gallery", 5).put("bed", 3, 3).put("bed", 5, 3).put("wardrobe", 1, 2).put("drawers", 8, 2).hang("mirror turned", 7).hang("boarded window", 2)
r.rug(3, 5, 5, 3, "red")
r.read("Bed", (3, 3), (4, 3), (5, 3), (6, 3)).read("Mirror", (7, 1)).read("Wardrobe", (1, 2)).read("Drawers", (8, 2), (9, 2))
r.person("OBJ_EVENT_GFX_GENTLEMAN", 4, 5, flag=GONE + "BEDROOM_PAIR", move="MOVEMENT_TYPE_DRIFT_FACE_UP")
r.person("OBJ_EVENT_GFX_WOMAN_2", 5, 5, flag=GONE + "BEDROOM_PAIR", move="MOVEMENT_TYPE_DRIFT_FACE_UP")

r = room("Nursery", 8, 6, music="MUS_NONE")
r.out("gallery", 4).put("bed", 1, 3).put("dollshouse", 4, 2).put("marks", 6, 1).hang("boarded window", 3).rug(5, 4, 3, 3, "green")
r.read("Bed", (1, 3), (2, 3)).read("DollsHouse", (4, 2)).read("Marks", (6, 1))
r.person("OBJ_EVENT_GFX_LITTLE_GIRL", 8, 2, MAP + "Nursery_EventScript_Girl", GONE + "NURSERY_GIRL", "MOVEMENT_TYPE_FACE_UP", local="LOCALID_MANOR_GIRL")

r = room("Bathroom", 6, 5, music="MUS_NONE")
r.out("gallery", 3).put("basin", 2, 2).hang("mirror", 1).put("bath", 4, 2)
r.read("Bath", (4, 2), (5, 2)).read("Basin", (2, 2)).read("Mirror", (1, 1))

r = room("GuestRoom", 7, 6)
r.out("gallery", 4).put("bed turned down", 3, 3).put("suitcase", 6, 3).put("book", 2, 2).hang("boarded window", 6).put("wardrobe", 7, 2)
r.read("Bed", (3, 3), (4, 3)).read("Suitcase", (6, 3)).read("Card", (2, 2)).read("Wardrobe", (7, 2))

r = room("Study", 9, 7, music="MUS_NONE")
r.out("gallery", 5).put("tv off", 5, 2).put("tv on", 5, 2, state="Study_TV_On").put("bookcase", 1, 2).put("bookcase", 9, 2).put("book", 7, 2)
r.put("armchair", 3, 5).put("armchair", 7, 5).hang("boarded window", 3).rug(4, 4, 3, 3, "green")
r.read("TV", (5, 2)).read("Log", (7, 2)).read("Chair", (3, 5), (7, 5)).read("Shelves", (1, 2), (9, 2))

r = room("Attic", 13, 6)
r.side("gallery", 4, True).put("fan", 7, 2).put("suitcase", 2, 3).put("suitcase", 3, 3).put("suitcase", 6, 7).put("armchair", 10, 6)
r.put("wardrobe", 11, 2).hole(2, 5, 4, 2).lay([[0x230, 0x231], [0x238, 0x239]], 1, 0).lay([[0x231], [0x239]], 13, 0).put("drawers", 8, 2).lay([[0x247]], 13, 7, SOLID)
r.read("Fan", (7, 2)).read("Suitcases", (2, 3), (3, 3), (6, 7)).read("Wardrobe", (11, 2)).read("Chair", (10, 6))
r.person("OBJ_EVENT_GFX_OLD_MAN", 5, 4, rx=4, ry=2)

# ================================================================== under it
r = room("Cellar", 11, 7, music="MUS_NONE", cellar=True)
r.ladder("kitchen", 2).door("cell", 9).lay([[0x2CB], [0x2D3]], 5, 4).lay([[0x2CE], [0x2DE]], 5, 0).lay([[0x2DF], [0x2E7]], 7, 1).lay([[0x31E]], 1, 8, SOLID)
r.lay([[0x2D6]], 11, 2, SOLID).lay([[0x2D7]], 3, 7)
r.read("Toolbox", (11, 2)).read("Bars", (5, 1)).read("Drain", (7, 1))
r.person("OBJ_EVENT_GFX_MAN_3", 8, 6, rx=2, ry=1)

r = room("LockedRoom", 7, 6, music="MUS_NONE", cellar=True)
r.out("cellar", 4).lay([[0x2D8, 0x2D9, 0x2DA], [0x2E0, 0x2E1, 0x2E2]], 4, 0).lay([[0x2D7]], 6, 5)
r.read("Tally", (1, 1), (2, 1), (3, 1)).read("Wall", (4, 1), (5, 1), (6, 1)).read("Bolt", (7, 1))
r.person("OBJ_EVENT_GFX_VAR_0", 3, 2, flag=GONE + "LOCKED_ROOM_FIGURE", move="MOVEMENT_TYPE_DRIFT_FACE_UP")

BY = {r.name: r for r in rooms}
JOINS = [(HALL, "drawing", "DrawingRoom", "hall"), (HALL, "library", "Library", "hall"), (HALL, "dining", "DiningRoom", "hall"),
         (HALL, "ballroom", "Ballroom", "hall"), (HALL, "up", "Gallery", "down"), ("DiningRoom", "kitchen", "Kitchen", "dining"),
         ("Kitchen", "cellar", "Cellar", "kitchen"), ("Kitchen", "scullery", "Scullery", "kitchen"), ("Kitchen", "bootroom", "BootRoom", "kitchen"),
         ("Gallery", "master", "MasterBedroom", "gallery"), ("Gallery", "nursery", "Nursery", "gallery"), ("Gallery", "bathroom", "Bathroom", "gallery"),
         ("Gallery", "guest", "GuestRoom", "gallery"), ("Gallery", "study", "Study", "gallery"), ("Gallery", "attic", "Attic", "gallery"),
         ("Cellar", "cell", "LockedRoom", "cellar")]



# ================================================================== tileset
def compose():
    metas, ids, labels = list(SHEET), {}, {}

    def add(low, top, way, layer):
        key = (low, None if top is None else tuple(top), way, layer)
        if key not in ids:
            ids[key] = 0x200 + len(metas)
            metas.append((low, top, way, layer))
        return ids[key]

    grids = {}
    for r in rooms:
        g = {}
        for c, n in r.ground.items():
            top, way = r.over.get(c), r.way.get(c, 0)
            if top or way:
                assert not r.cellar, (r.name, c)
                g[c] = add(flat(SHEET[n - 0x200]), top, way, B.NORMAL if c in r.front else B.COVERED)
            else:
                g[c] = n
        grids[r.name] = g
        for name, c, px in r.states:
            low, base = flat(SHEET[r.ground[c] - 0x200]), r.over.get(c)
            labels[name] = add(low, px, 0, B.NORMAL if c in r.front else B.COVERED)
            if name == "Study_TV_On":
                labels["Study_TV_Off"] = g[c]
    return metas, grids, labels


METAS, GRIDS, LABELS = compose()
FOLDER = "abandoned_manor"


def blockdata(r):
    out = []
    for y in range(r.h):
        for x in range(r.w):
            s = r.solid[x, y]
            door = any((x, y) == w[1:] for w in r.warps)
            out.append(GRIDS[r.name][x, y] | s << 10 | (0 if s or door else 3) << 12)
    return struct.pack("<%dH" % len(out), *out)


# ================================================================== maps
def full(name):
    return name if name == HALL else MAP + name


def const(name, kind="MAP_"):
    s = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", full(name)).upper()
    return kind + s


def warps(r):
    out = []
    for name, x, y in r.warps:
        if name == "outside":
            out.append((x, y, "MAP_ABANDONED_HOUSE", 0))
            continue
        end = name.rstrip("+")
        (other, there), = [(b, n) for a, m, b, n in JOINS if (a, m) == (r.name, end)] + [(a, m) for a, m, b, n in JOINS if (b, n) == (r.name, end)]
        idx = [w[0] for w in BY[other].warps].index(there)
        out.append((x, y, const(other), idx))
    return [dict(x=x, y=y, elevation=0, dest_map=m, dest_warp_id=str(i)) for x, y, m, i in out]


def map_json(r):
    return dict(id=const(r.name), name=full(r.name), layout=const(r.name, "LAYOUT_"), music=r.music, region="REGION_HOENN",
                region_map_section="MAPSEC_ABANDONED_HOUSE", requires_flash=False, weather="WEATHER_SHADE", map_type="MAP_TYPE_INDOOR",
                allow_cycling=False, allow_escaping=False, allow_running=False, show_map_name=False, battle_scene="MAP_BATTLE_SCENE_NORMAL",
                connections=None, object_events=r.people, warp_events=warps(r), coord_events=r.steps, bg_events=r.signs)


def put_text(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, "w").write(text)


def install():
    B.write(FOLDER, METAS, True)
    B.verify(FOLDER, METAS)
    p = os.path.join(ROOT, "data/layouts/layouts.json")
    L = json.load(open(p))
    for r in rooms:
        d = "data/layouts/%s" % full(r.name)
        os.makedirs(os.path.join(ROOT, d), exist_ok=True)
        open(os.path.join(ROOT, d, "map.bin"), "wb").write(blockdata(r))
        open(os.path.join(ROOT, d, "border.bin"), "wb").write(struct.pack("<4H", *[0x200 | 1 << 10] * 4))
        e = dict(id=const(r.name, "LAYOUT_"), name=full(r.name) + "_Layout", width=r.w, height=r.h, primary_tileset="gTileset_Building",
                 secondary_tileset="gTileset_AbandonedHouseInside" if r.cellar else "gTileset_AbandonedManor",
                 border_filepath=d + "/border.bin", blockdata_filepath=d + "/map.bin", layout_version="emerald")
        old = [i for i, l in enumerate(L["layouts"]) if l.get("id") == e["id"]]
        if old:
            L["layouts"][old[0]] = e
        else:
            L["layouts"].append(e)
        put_text(os.path.join(ROOT, "data/maps", full(r.name), "map.json"), json.dumps(map_json(r), indent=2, ensure_ascii=False) + "\n")
    put_text(p, json.dumps(L, indent=2, ensure_ascii=False) + "\n")
    p = os.path.join(ROOT, "data/maps/map_groups.json")
    M = json.load(open(p))
    if "gMapGroup_AbandonedManor" not in M["group_order"]:
        M["group_order"].append("gMapGroup_AbandonedManor")
    M["gMapGroup_AbandonedManor"] = [full(r.name) for r in rooms if r.name != HALL]
    put_text(p, json.dumps(M, indent=2, ensure_ascii=False) + "\n")
    p = os.path.join(ROOT, "include/constants/metatile_labels.h")
    s = re.sub(r"// gTileset_AbandonedManor\n(#define .*\n)*\n", "", open(p).read())
    block = "// gTileset_AbandonedManor\n" + "".join("#define METATILE_AbandonedManor_%-28s 0x%03X\n" % kv for kv in sorted(LABELS.items()))
    put_text(p, s.replace("// gTileset_BattleArena\n", block + "\n// gTileset_BattleArena\n", 1))


def preview(folder):
    cellar = B.inside() + B.haunted_rows() + B.ways()
    W = max(r.w for r in rooms) * 16
    for r in rooms:
        src = cellar if r.cellar else METAS
        im = Image.new("RGB", (r.w * 16, r.h * 16))
        for (x, y), n in GRIDS[r.name].items():
            for q, t in enumerate(flat(src[n - 0x200])):
                for i, c in enumerate(t):
                    im.putpixel((x * 16 + q % 2 * 8 + i % 8, y * 16 + q // 2 * 8 + i // 8), c)
        for p in r.people:
            for i in range(4, 12):
                for j in range(-12, 14):
                    im.putpixel((p["x"] * 16 + i, max(0, p["y"] * 16 + j)), (90, 60, 160))
        r.image = im
    x = y = tall = 0
    out = Image.new("RGB", (640, 1200), (70, 20, 70))
    for r in rooms:
        if x + r.image.width > out.width:
            x, y, tall = 0, y + tall + 8, 0
        out.paste(r.image, (x, y))
        x, tall = x + r.image.width + 8, max(tall, r.image.height)
    out.crop((0, 0, out.width, y + tall)).resize((out.width * 2, (y + tall) * 2), 0).save(os.path.join(folder, "manor_rooms.png"))
    print(len(METAS), "metatiles;", LABELS)


if __name__ == "__main__":
    if "--write" in sys.argv:
        install()
    if "--preview" in sys.argv:
        preview(sys.argv[sys.argv.index("--preview") + 1])
