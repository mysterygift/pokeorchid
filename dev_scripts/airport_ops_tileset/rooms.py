"""Mock-ups of the three rooms, drawn only from packed tiles: rooms.py outdir. Nothing is written to data/."""
import os
import re
import struct
import sys

from PIL import Image

import carried
import sets
from kit import ROOT

OW = os.path.join(ROOT, "graphics/object_events/pics")


class Room:
    def __init__(self, pack, w, h, fill):
        self.p, self.w, self.h, self.g, self.people, self.at = pack, w, h, {}, [], {}
        for y in range(h):
            for x in range(w):
                self.put(fill, x, y)

    def put(self, name, x, y, reps=1, down=1):
        k = self.p.pieces[name]
        for d in range(down):
            for r in range(reps):
                for j, row in enumerate(k.ids):
                    for i, m in enumerate(row):
                        X, Y = x + r * k.w + i, y + d * k.h + j
                        if 0 <= X < self.w and 0 <= Y < self.h:
                            self.g[X, Y] = m
                            self.at[X, Y] = name, i, j
        return self

    def who(self, pic, x, y, frame=0, w=16, h=32, flip=False):
        self.people.append((pic, x, y, frame, w, h, flip))
        return self

    def draw(self):
        im = Image.new("RGB", (self.w * 16, self.h * 16))
        for (x, y), m in self.g.items():
            self.p.draw(im, m, x * 16, y * 16)
        for pic, x, y, f, w, h, flip in sorted(self.people, key=lambda q: q[2]):
            s = Image.open(os.path.join(OW, pic + ".png"))
            s = s.crop((f * w, 0, f * w + w, h))
            mask = Image.frombytes("L", s.size, s.tobytes()).point([0] + [255] * 255)
            s = s.convert("RGB")
            if flip:
                s, mask = s.transpose(0), mask.transpose(0)
            im.paste(s, (x * 16 + 8 - w // 2, y * 16 + 16 - h), mask)
        return im


WORKER, AQUA = "people/construction_worker", "people/team_aqua/aqua_member_m"


def cargo_people(r):
    for x, y, f in ((5, 8, 0), (3, 7, 1), (2, 2, 0), (1, 4, 1), (2, 10, 1)):
        r.who(WORKER, x, y, f)
    return r.who(AQUA, 16, 2, 2).who("misc/forklift", 9, 3, 0, 32, 32).who("misc/forklift", 11, 8, 2, 32, 32)


def cargo(extras):
    """your map as saved, on the new tileset; extras: with some of the new pieces in its empty places"""
    p, _ = sets.cargo()
    r = Room(p, 20, 14, "tarmac")
    names = {v: k for k, v in carried.IDS.items()}
    raw = struct.unpack("<280H", open(os.path.join(ROOT, "data/layouts/ChanguAirport_Cargo/map.bin"), "rb").read())
    for i, c in enumerate(raw):
        if c & 1023 in names:
            r.put(names[c & 1023], i % 20, i // 20)
    for x in range(20):
        if raw[x] & 1023 not in names:
            r.put("wall", x, 0)
    for x in range(20):
        if raw[20 + x] & 1023 in names:
            r.put(names[raw[20 + x] & 1023], x, 1)
    r.put("sliding wall panel", 16, 0)
    if extras:
        r.put("column", 0, 0).put("shutter, shut", 2, 0).put("column", 6, 0).put("bay plate 1", 1, 0).put("shutter, open", 9, 0)
        r.put("bay plate 2", 8, 0).put("column", 13, 0).put("extinguisher", 7, 0).put("fuse box", 14, 0)
        r.put("warning lamp", 12, 0).put("vent", 5, 0)
        r.put("x-ray, hatched", 1, 5).put("belt + carton", 4, 3).put("belt + case", 2, 3).put("belt + carton", 3, 9)
        r.put("air container, orange", 9, 10).put("air container, open", 11, 10).put("loaded pallet", 11, 4)
        r.put("pallet jack", 7, 10).put("pallet", 12, 12).put("carton pile", 0, 12).put("bollard", 6, 13).put("bollard", 1, 11)
        r.put("Pokémon carrier", 9, 12).put("Pokémon carrier", 10, 12)
    return cargo_people(r).draw(), p


def warehouse():
    """a second room, to show the pieces yours has no space for"""
    p, _ = sets.cargo()
    r = Room(p, 20, 14, "tarmac")
    r.put("wall", 0, 0, 20).put("edge tl", 0, 0).put("edge tr", 19, 0)
    for y in range(2, 13):
        r.put("edge l", 0, y).put("edge r", 19, y)
    r.put("edge b", 1, 13, 18).put("edge bl", 0, 13).put("edge br", 19, 13)
    r.put("office window", 2, 0).put("doorway", 4, 0).put("notice board", 5, 0).put("column", 7, 0).put("shutter, shut", 9, 0)
    r.put("bay plate 3", 8, 0).put("column", 12, 0).put("bay plate 4", 13, 0).put("shutter, open", 14, 0).put("extinguisher", 17, 0)
    r.put("dispatch desk", 1, 3).put("lockers", 1, 6).put("pallet stack", 1, 9).put("sacks", 2, 9).put("drum, blue", 1, 10)
    r.put("drum, orange", 2, 10).put("drum, blue", 1, 11).put("racking a", 5, 4).put("racking b", 7, 4).put("racking a", 9, 4)
    r.put("rollers l", 5, 9).put("rollers m", 6, 9, 3).put("rollers r", 9, 9).put("big crate", 11, 9)
    r.put("scale", 5, 10).put("pallet jack", 8, 10).put("loaded pallet", 13, 9).put("open carton", 10, 10).put("carton", 10, 11)
    r.put("belt v t", 12, 3).put("belt v m", 12, 4, 1, 3).put("belt v b", 12, 7)
    r.put("mesh tl", 14, 4).put("mesh h", 15, 4).put("mesh post", 16, 4).put("mesh h", 17, 4).put("mesh tr", 18, 4)
    r.put("mesh v", 14, 5, 1, 2).put("mesh v", 18, 5, 1, 2).put("mesh bl", 14, 7).put("mesh h", 15, 7).put("mesh gate", 16, 7)
    r.put("mesh h", 17, 7).put("mesh br", 18, 7).put("air container, blue", 16, 9)
    r.put("Pokémon carrier", 15, 5).put("Pokémon carrier", 17, 5).put("carton", 17, 6).put("floor hatch, open", 15, 6)
    r.put("walkway v", 14, 2, 3).put("arrow down", 10, 3).put("drain", 11, 8).put("charger", 18, 9).put("arrow left", 13, 8).put("floor hatch, shut", 3, 12)
    r.put("bay tl", 5, 12).put("bay tr", 7, 12)
    r.who(WORKER, 2, 3, 0).who(WORKER, 8, 8, 0).who("people/worker_m", 13, 6, 2).who(AQUA, 16, 6, 0)
    return r.draw(), p


def tower(people=True):
    """30 x 34: the hall below, its door at 14-15, 33; the cab above, far enough up that neither shows from the other"""
    p, _ = sets.tower()
    r = Room(p, 30, 34, "tower edge void")
    # cab, x 5..24, y 0..13
    for y in range(3, 14):
        r.put("carpet", 6, y, 18)
    r.put("cab window", 9, 0, 3).put("cab lift, shut", 15, 0).put("cab stairs down", 18, 0)
    for y in range(3, 11):
        r.put("cab side l", 5, y).put("cab side r", 24, y)
    r.put("cab side l t", 5, 3).put("cab side r t", 24, 3).put("cab side l b", 5, 10).put("cab side r b", 24, 10)
    r.put("cab bevel l", 6, 0).put("cab bevel r", 21, 0).put("cab front l", 6, 11).put("cab front r", 21, 11)
    r.put("cab front", 9, 13, 12)
    for i, k in enumerate(("l", "radar", "list", "strips", "map", "radio", "r")):
        r.put("console " + k, 9 + i, 3)
    for x in (10, 11, 13, 14):
        r.put("chair up", x, 5)
    r.put("radar table", 10, 7).put("rack a", 22, 6).put("rack b", 23, 6).put("rack a", 23, 8)
    r.put("binoculars", 6, 6).put("weather post", 6, 9).put("console back l", 12, 11).put("console back m", 13, 11, 4)
    r.put("console back r", 17, 11).put("chair down", 13, 10).put("chair down", 15, 10).put("coffee bar", 21, 9)
    r.put("bin", 20, 10).put("chair right", 9, 8).put("chair left", 13, 8)
    # hall, x 6..23, y 20..33
    for y in range(22, 34):
        r.put("lino", 7, y, 16).put("tower edge l", 6, y).put("tower edge r", 23, y)
    r.put("hall wall", 7, 20, 16).put("lino, shade", 7, 22, 16).put("tower edge tl", 6, 20).put("tower edge tr", 23, 20)
    r.put("hall window", 7, 20).put("hall window", 8, 20).put("lift, shut", 10, 20).put("badge", 13, 20).put("clocks", 14, 20)
    r.put("badge", 16, 20).put("stairs up", 17, 20).put("hall window", 21, 20).put("hall window", 22, 20)
    r.put("lino", 11, 22).put("lino", 18, 22).put("compass", 13, 25).put("front desk", 8, 24).put("plant | wall", 7, 21).put("plant | wall", 22, 21)
    r.put("model plane | wall", 9, 21).put("model plane | wall", 20, 21).put("sofa", 19, 25).put("sofa", 19, 29).put("plant", 22, 26)
    r.put("plant", 7, 31).put("plant", 22, 31).put("mat l", 14, 33).put("mat r", 15, 33)
    if not people:
        return r, p
    r.who("people/cable_club_receptionist", 9, 23, 0).who("people/rs_brendan", 14, 31, 1).who("people/policeman", 17, 23, 0)
    r.who("people/worker_f", 15, 6, 1).who("people/scientist_1", 14, 8, 2).who("people/worker_m", 15, 10, 0)
    r.who("people/worker_m", 8, 8, 1)
    return r.draw(), p


def car(stage=0):
    """the lift's inside, 5 x 6: the door is behind you, at the mat"""
    p, _ = sets.tower()
    r = Room(p, 5, 6, "tower edge void")
    return r.put("car wall %d" % stage, 0, 0).put("car floor", 0, 3).put("car mat", 2, 5), p


# ------------------------------------------------------------------ the floors between
FLOOR_W, FLOOR_H = 20, 11
FLOOR_AT = {8: (0, 0), 7: (27, 0), 6: (0, 17), 5: (27, 17), 4: (0, 34), 3: (27, 34), 2: (0, 51)}      # no floor shows from another


def shell(r, x, y, ground):
    """one floor: stairs up and down at the left, the lift at the right, wall free from 7 to 15"""
    for j in range(2, 10):
        r.put(ground, x + 1, y + j, 18).put("tower edge l", x, y + j).put("tower edge r", x + 19, y + j)
    r.put("hall wall", x + 1, y, 18).put(ground + ", shade", x + 1, y + 2, 18)
    r.put("tower edge tl", x, y).put("tower edge tr", x + 19, y).put("tower edge b", x + 1, y + 10, 18)
    r.put("tower edge bl", x, y + 10).put("tower edge br", x + 19, y + 10)
    r.put("stairs up", x + 1, y).put("stairs down", x + 4, y).put("lift, shut", x + 16, y)


FURNITURE = {
    # the equipment floor of the mock-up, four cells wider for the second stairs
    8: ("carpet", """platform edge 1,5 x18; platform step 9,5 x2; bookshelf | wall 7,1; wall screen 8,0; bookshelf | wall 7,1
        strip board 11,0; clocks 13,0; water cooler | wall 15,1; filing cabinet 1,3; coffee bar 17,3; rack a 1,6; rack b 2,6; rack a 3,6
        rack b 16,6; rack a 17,6; rack b 18,6; console l 7,7; console list 8,7; console map 9,7; console strips 10,7; console r 11,7
        chair up 9,9"""),
    # radar room
    7: ("carpet", """rack a | wall 7,1; rack b | wall 8,1; wall screen 9,0; clocks 12,0; rack a | wall 14,1; rack b | wall 15,1
        radar table 8,4; chair right 7,5; chair left 11,5
        console l 1,6; console radar 2,6; console list 3,6; console radio 4,6; console r 5,6; chair up 2,8; chair up 4,8
        console l 14,6; console strips 15,6; console map 16,6; console radar 17,6; console r 18,6; chair up 16,8; chair up 17,8
        bin 1,9; filing cabinet 18,8"""),
    # weather office
    6: ("carpet", """hall window 7,0; weather post | wall 8,1; wall screen 9,0; weather post | wall 12,1; hall window 13,0; hall window 14,0
        filing cabinet | wall 15,1; weather post 1,4; weather post 1,6; bookshelf 1,8; plant | carpet 18,8
        console l 7,4; console map 8,4; console list 9,4; console map 10,4; console radio 11,4; console r 12,4
        chair up 8,6; chair up 10,6; chair up 11,6; front desk | carpet 14,7; chair down 15,6; rack b 18,4; bin 17,8"""),
    # training room: desks facing the screen
    5: ("carpet", """filing cabinet | wall 7,1; strip board 8,0; wall screen 10,0; strip board 13,0; bookshelf 17,4; plant | carpet 1,8
        plant | carpet 18,8
        console l 3,4; console radar 4,4; console r 5,4; console l 8,4; console list 9,4; console r 10,4
        console l 13,4; console map 14,4; console r 15,4; chair up 4,6; chair up 9,6; chair up 14,6
        console l 3,7; console map 4,7; console r 5,7; console l 8,7; console radar 9,7; console r 10,7
        console l 13,7; console list 14,7; console r 15,7; chair up 4,9; chair up 9,9; chair up 14,9"""),
    # break room
    4: ("lino", """hall window 7,0; coffee bar | lino, wall 8,1; hall window 10,0; hall window 11,0; bookshelf | lino, wall 12,1
        clocks 14,0; bin | lino 10,2; plant 1,8; plant 18,8; plant 1,4; sofa 15,5; sofa 15,8; model plane 18,5
        front desk 3,6; chair down | lino 4,5; chair up | lino 3,8; chair up | lino 5,8
        front desk 9,6; chair down | lino 10,5; chair up | lino 9,8; chair up | lino 11,8"""),
    # offices
    3: ("carpet", """filing cabinet | wall 7,1; filing cabinet | wall 8,1; hall window 9,0; bookshelf | wall 10,1; hall window 12,0
        strip board 13,0; water cooler | wall 15,1; plant | carpet 1,3; bin 12,9; plant | carpet 18,8
        front desk | carpet 2,5; chair down 3,4; front desk | carpet 8,5; chair down 9,4; front desk | carpet 14,5; chair down 15,4
        front desk | carpet 2,8; chair down 3,7; front desk | carpet 8,8; chair down 9,7; front desk | carpet 14,8; chair down 15,7"""),
    # visitors' gallery
    2: ("carpet", """plant | carpet, wall 7,1; hall window 8,0; hall window 9,0; binoculars | wall 8,1; binoculars | wall 9,1; badge 10,0; wall screen 11,0; badge 14,0
        plant | carpet, wall 15,1; model plane | carpet 3,4; model plane | carpet 6,4; model plane | carpet 13,4; model plane | carpet 16,4
        front desk | carpet 8,4; sofa | carpet 3,7; sofa | carpet 14,7
        plant | carpet 1,8; plant | carpet 18,8; bin 18,4"""),
}


def floors():
    """2F to 8F on one 47 x 62 map"""
    p, _ = sets.tower()
    r = Room(p, 47, 62, "tower edge void")
    for n, (x, y) in FLOOR_AT.items():
        ground, things = FURNITURE[n]
        shell(r, x, y, ground)
        for t in things.replace("\n", ";").split(";"):
            if t.strip():
                name, i, j, reps = re.fullmatch(r"\s*(.+?) (\d+),(\d+)(?: x(\d+))?\s*", t).groups()
                r.put(name, x + int(i), y + int(j), int(reps or 1))
    return r, p


def tower_parts():
    """the rest of the tower set: an equipment floor"""
    p, _ = sets.tower()
    r = Room(p, 16, 11, "tower edge void")
    for y in range(2, 10):
        r.put("carpet", 1, y, 14).put("tower edge l", 0, y).put("tower edge r", 15, y)
    r.put("hall wall", 1, 0, 14).put("carpet, shade", 1, 2, 14).put("tower edge tl", 0, 0).put("tower edge tr", 15, 0)
    r.put("tower edge b", 1, 10, 14).put("tower edge bl", 0, 10).put("tower edge br", 15, 10)
    r.put("stairs up", 1, 0).put("wall screen", 5, 0).put("strip board", 8, 0).put("clocks", 10, 0).put("lift, open", 12, 0)
    r.put("bookshelf | wall", 4, 1).put("water cooler | wall", 14, 1).put("filing cabinet", 1, 3).put("coffee bar", 12, 3)
    r.put("platform edge", 1, 5, 14).put("platform step", 7, 5, 2).put("rack a", 1, 6).put("rack b", 2, 6).put("rack a", 3, 6)
    r.put("rack b", 12, 6).put("rack a", 13, 6).put("rack b", 14, 6).put("console l", 5, 7).put("console list", 6, 7)
    r.put("console map", 7, 7).put("console strips", 8, 7).put("console r", 9, 7).put("chair up", 7, 9)
    r.who("people/worker_f", 10, 4, 0).who("people/rs_brendan", 3, 4, 0)
    return r.draw(), p


def base():
    p, _ = sets.base()
    r = Room(p, 24, 18, "plates")
    r.put("base wall, plain", 0, 0, 24).put("base edge tl", 0, 0).put("base edge tr", 23, 0)
    for y in range(2, 17):
        r.put("base edge l", 0, y).put("base edge r", 23, y)
    r.put("base edge b", 1, 17, 22).put("base edge bl", 0, 17).put("base edge br", 23, 17)
    for x, k in ((1, "rock"), (3, "pipes"), (4, "pipes"), (5, "light"), (7, "slats"), (9, "light"), (13, "light"), (15, "pipes"),
                 (16, "pipes"), (17, "pipes"), (18, "light"), (20, "slats"), (22, "rock")):
        r.put("base wall, " + k, x, 0)
    r.put("ladder", 2, 0).put("blast door, shut", 10, 0)
    r.put("hazard edge", 10, 2, 3).put("grating", 11, 3, 1, 14)
    r.put("holding tank | wall", 14, 1).put("holding tank | wall", 17, 1).put("holding tank | wall", 20, 1)
    r.put("base console l", 14, 5).put("base console radar", 15, 5).put("base console list", 16, 5).put("base console map", 17, 5)
    r.put("base console radio", 18, 5).put("base console r", 19, 5).put("base rack a", 21, 5).put("base rack b", 22, 5)
    r.put("base chair up", 16, 7).put("generator", 14, 9).put("cables", 17, 10, 3).put("vault", 20, 9)
    r.put("planning table", 4, 4).put("base chair right", 3, 5).put("base chair left", 7, 5)
    r.put("base lockers", 1, 8).put("base filing cabinet", 3, 8).put("warp pad", 7, 9)
    r.put("base mesh tl", 14, 12).put("base mesh h", 15, 12, 3).put("base mesh tr", 18, 12).put("base mesh v", 14, 13, 1, 2)
    r.put("base mesh v", 18, 13, 1, 2).put("base mesh bl", 14, 15).put("base mesh h", 15, 15).put("base mesh gate", 16, 15)
    r.put("base mesh h", 17, 15).put("base mesh br", 18, 15).put("base Pokémon carrier", 15, 13).put("base Pokémon carrier", 17, 13)
    r.put("base big crate", 1, 12).put("base loaded pallet", 3, 12).put("base crate 590", 5, 13).put("base crate 621", 6, 13)
    r.put("base crate 598", 5, 14).put("base crate 606", 6, 14).put("base carton pile", 1, 14).put("base sacks", 2, 15)
    r.put("base drum, blue", 8, 13).put("base drum, orange", 9, 13).put("base drum, blue", 8, 14).put("base bin", 20, 7)
    r.put("base racking a", 20, 13).put("base open carton", 4, 15)
    r.who(AQUA, 5, 7, 1).who(AQUA, 11, 4, 0).who("people/team_aqua/aqua_member_f", 16, 8, 1).who(AQUA, 12, 11, 2)
    return r.draw(), p


if __name__ == "__main__":
    out = sys.argv[1]
    for n, f in (("cargo_your_layout", lambda: cargo(False)), ("cargo_with_extras", lambda: cargo(True)), ("cargo_other_pieces", warehouse),
                 ("tower", tower), ("tower_equipment", tower_parts), ("tower_floors", lambda: (floors()[0].draw(), floors()[1])), ("hidden_base", base)):
        im, p = f()
        im.resize((im.width * 3, im.height * 3), 0).save(os.path.join(out, n + ".png"))
        print("%-16s %3d of 504 tiles, %3d of 512 metatiles, clashes %s" % (n, len(p.tiles), len(p.metas), p.clash[:3]))
