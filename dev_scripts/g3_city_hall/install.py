"""Install G3: City Hall in Changu City, from the same code that drew the approved mockups (outside B, the three floors).
Close Porymap first.

  gTileset_ChanguCity      gTileset_TosaPort's copy for Changu City alone. Every TosaPort block that Changu uses, and that
                           the airport's top rows use (Changu draws them across the border), keeps its id and its tile
                           slots; the rest are dropped. City Hall's front (Devon's, cut to 9 x 7, outside.DEVON9) goes in
                           the gaps, on Rustboro's palette 11 in slot 8, with the orchid crest. TosaPort isn't touched.
  gTileset_ChanguCityHall  the inside's own secondary (primary gTileset_Building): the Lilycove Museum's six palettes in
                           their own slots, its cells as they are, and every borrowed and new piece in the top layer.
  layouts                  ChanguCity (the office block, two trees and the sign), ChanguCity_CityHall_1F, _2F, _3F

    .venv/bin/python -B dev_scripts/g3_city_hall/install.py           write tilesets and layouts
    .venv/bin/python -B dev_scripts/g3_city_hall/install.py --check   render back from the files and compare
"""
import json
import os
import struct
import subprocess
import sys
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from PIL import Image  # noqa: E402

import tsfiles as T  # noqa: E402

TP = "data/tilesets/secondary/tosa_port"
RB = "data/tilesets/secondary/rustboro"
LM = "data/tilesets/secondary/lilycove_museum"
OUT_EXT = "data/tilesets/secondary/changu_city"
OUT_INT = "data/tilesets/secondary/changu_city_hall"
BLOCK, WALKBITS = 0x0400, 0x3000
MB_NON_ANIMATED_DOOR, MB_COUNTER = 0x60, 0x80
HALL_AT = (2, 7)
REF = os.path.join(HERE, "ref", "ChanguCity_TosaPort.bin")   # Changu before City Hall (TosaPort ids)
DOOR = (6, 13)
SIGN = (4, 13)
CREST_SLOT = 8
RB_PAL = 11


class Pack:
    """512 tile slots and 512 metatile ids of one secondary. Tiles are matched by their pixel indices, flips included."""

    def __init__(self, reserved=()):
        self.tiles = [None] * 512
        self.tiles[0] = (0,) * 64
        self.index = {(0,) * 64: (0, 0)}
        self.reserved = set(reserved) | set(range(496, 512)) | {0}
        self.metas = [None] * 512
        self.attrs = [0] * 512
        self.cache = {}

    def keep_tile(self, i, t):
        self.tiles[i] = t
        for v, fb in zip(T.flips(t), T.FLIPBITS):
            self.index.setdefault(v, (i, fb))

    def tile(self, t):
        """slot | flip bits that draw these pixel indices"""
        if t in self.index:
            i, fb = self.index[t]
            return 512 + i | fb
        i = next((i for i in range(1, 496) if self.tiles[i] is None and i not in self.reserved), None)
        assert i, "no tile slots left"
        self.keep_tile(i, t)
        return 512 + i

    def meta(self, entries, attr, key=None):
        k = key or (tuple(entries), attr)
        if k in self.cache:
            return self.cache[k]
        i = next(i for i in range(512) if self.metas[i] is None)
        self.metas[i], self.attrs[i] = tuple(entries), attr
        self.cache[k] = 0x200 + i
        return 0x200 + i

    def used(self):
        return sum(1 for i, t in enumerate(self.tiles) if t is not None and i)


def remap(e, src_tiles, pack, pal=None):
    """an entry of another secondary, with its tile copied into the pack (primary tiles stay as they are)"""
    t = e & 0x3FF
    if t < 512:
        return e
    fl = e & 0x0C00
    got = pack.tile(src_tiles[t - 512])
    slot = (e >> 12) if pal is None else pal
    return (got & 0x3FF) | ((got & 0x0C00) ^ fl) | slot << 12


def quantise(rgba, pal):
    """an 8 x 8 RGBA tile onto a palette's indices (alpha 0 -> 0), or None if a colour is missing"""
    out = []
    for c in rgba:
        if c[3] == 0:
            out.append(0)
            continue
        try:
            out.append(pal.index(c[:3], 1))
        except ValueError:
            return None
    return tuple(out)


def quads(im16):
    return [tuple(im16.crop(((q & 1) * 8, (q >> 1) * 8, (q & 1) * 8 + 8, (q >> 1) * 8 + 8)).getdata()) for q in range(4)]


# ======================================================================== the outside
def changu_grid():
    """ChanguCity's cells with City Hall's site cleared, as outside.changu_scene does, with each block's usual bits."""
    m, L, w, h, raw, border = T.layout_of("ChanguCity")
    raw = list(struct.unpack("<%dH" % (w * h), open(REF, "rb").read()))    # Changu as it was, on TosaPort's ids
    usual = {}
    for v in raw:
        usual.setdefault(v & 0x3FF, Counter())[v >> 10] += 1
    put = lambda mid: mid | usual[mid].most_common(1)[0][0] << 10
    g = list(raw)
    for y in range(9, 14):
        for x in range(4, 10):
            g[y * w + x] = put(0x001)
    for x in range(8, 12):
        for y in range(5, 8):
            g[y * w + x] = put(0x001)
    g[SIGN[1] * w + SIGN[0]] = 0x003 | (usual[0x003].most_common(1)[0][0] << 10 if 0x003 in usual else BLOCK)
    return m, L, w, h, raw, border, g


def exterior():
    import outside as O
    import art
    m, L, w, h, raw, border, grid = changu_grid()
    tp_tiles, tp_metas, tp_attrs, tp_pals = T.read_tiles(TP), T.read_metas(TP), T.read_attrs(TP), T.read_pals(TP)
    rb_tiles, rb_metas, rb_attrs, rb_pals = T.read_tiles(RB), T.read_metas(RB), T.read_attrs(RB), T.read_pals(RB)
    am, aL, aw, ah, araw, aborder = T.layout_of("ChanguAirport")
    keep = {v & 0x3FF for v in grid + border if v & 0x3FF >= 512}
    keep |= {v & 0x3FF for i, v in enumerate(araw) if i // aw < 12 and v & 0x3FF >= 512}
    kept_tiles = {(e & 0x3FF) - 512 for mt in keep for e in tp_metas[mt - 512] if e & 0x3FF >= 512}
    balloons = kept_tiles & set(range(224, 228))
    pack = Pack(reserved=set(range(224, 228)))
    for i in sorted(kept_tiles):
        pack.keep_tile(i, tp_tiles[i])
    for mt in keep:
        pack.metas[mt - 512], pack.attrs[mt - 512] = tp_metas[mt - 512], tp_attrs[mt - 512]
    pals = [list(c) for c in tp_pals]
    used_slots = {e >> 12 for mt in keep for e in tp_metas[mt - 512] if e & 0x3FF}
    assert CREST_SLOT not in used_slots, used_slots
    pals[CREST_SLOT] = list(rb_pals[RB_PAL])
    # the crest: Devon's roof lip with the orchid, one layer, every quadrant in Rustboro's palette 11
    crest = art.crest(O.crest_base(), 2)
    crest_entries = []
    for q in quads(crest):
        t = quantise(q, rb_pals[RB_PAL])
        assert t is not None, "crest colour outside palette 11"
        crest_entries.append(pack.tile(t) | CREST_SLOT << 12)
    crest_entries += [0] * 4
    cells = {}
    for r, row in enumerate(O.DEVON9):
        for c, mid in enumerate(row):
            if mid is None:
                continue
            x, y = HALL_AT[0] + c, HALL_AT[1] + r
            if mid == O.CREST:
                ents, attr = crest_entries, rb_attrs[0x28F - 512]
                new = pack.meta(ents, attr, key="crest")
            else:
                src = rb_metas[mid - 512]
                for e in src:
                    assert (e & 0x3FF) < 512 or e >> 12 == RB_PAL, (hex(mid), hex(e))
                ents = [remap(e, rb_tiles, pack, CREST_SLOT if e & 0x3FF >= 512 else None) for e in src]
                attr = rb_attrs[mid - 512]
                if (x, y) == DOOR:
                    attr = (attr & ~0xFF) | MB_NON_ANIMATED_DOOR
                new = pack.meta(ents, attr, key=("rb", mid, (x, y) == DOOR))
            grid[y * w + x] = new | (0 if (x, y) == DOOR else BLOCK)
            cells[(x, y)] = new
    door_id = grid[DOOR[1] * w + DOOR[0]] & 0x3FF
    assert sum((v & 0x3FF) == door_id for v in grid) == 1
    pla = [(os.path.join(TP, "palettes", f), f) for f in sorted(os.listdir(T.p(TP, "palettes")))
           if f.endswith(".pla") and int(f[:2]) != CREST_SLOT]
    return dict(pack=pack, pals=pals, grid=grid, w=w, h=h, border=border, keep=keep, kept_tiles=len(kept_tiles),
                balloons=balloons, cells=cells, door=door_id, pla=pla, L=L)


# ======================================================================== the inside
FLOORS = ("1F", "2F", "3F")
REFIT = []
NAMES = {"1F": "ChanguCity_CityHall_1F", "2F": "ChanguCity_CityHall_2F", "3F": "ChanguCity_CityHall_3F"}


def record_rooms():
    """Patch Room so every vanilla cell and every person is recorded, then build the three rooms as inside.py does."""
    import common as C
    orig_place, orig_npc = C.Room._place, C.Room.npc

    def _place(self, cell, x, y, piece, src=None, mid=None):
        if not hasattr(self, "cells_at"):
            self.cells_at, self.people = {}, []
        if not piece:
            self.cells_at[(int(x), int(y))] = (src, mid)
        return orig_place(self, cell, x, y, piece, src, mid)

    def npc(self, name, x, y, d="S"):
        if not hasattr(self, "cells_at"):
            self.cells_at, self.people = {}, []
        self.people.append((name, x, y, d))
        return orig_npc(self, name, x, y, d)
    C.Room._place, C.Room.npc = _place, npc
    import inside as I
    rooms = {"1F": I.hall_1f(), "2F": I.chamber_2f(), "3F": I.function_3f(evening=True)}
    prim = C.tset(I.LMS)
    for r in rooms.values():
        C.set_budget([r], I.LMS, I.KEEP, prim)   # fits each room's piece layer, as the mockup sheets show it
    return I, C, rooms


def vanilla_bits():
    """For each Lilycove Museum block, the collision and elevation it had on the vanilla museum floors."""
    usual = {}
    for name, w, h in (("LilycoveCity_LilycoveMuseum_1F", 21, 14), ("LilycoveCity_LilycoveMuseum_2F", 22, 13)):
        raw = subprocess.run(["git", "show", "1d1d50b3a2^:data/layouts/%s/map.bin" % name], cwd=T.ROOT,
                             capture_output=True, check=True).stdout
        for v in struct.unpack("<%dH" % (w * h), raw[:w * h * 2]):
            usual.setdefault(v & 0x3FF, Counter())[v >> 10] += 1
    return {k: c.most_common(1)[0][0] << 10 for k, c in usual.items()}


def interior():
    I, C, rooms = record_rooms()
    lm = C.tset(I.LMS)
    lm_tiles, lm_metas, lm_attrs = T.read_tiles(LM), T.read_metas(LM), T.read_attrs(LM)
    pals = [list(c) for c in lm.p.pals[:6]] + [list(c) for c in lm.s.pals[6:16]]
    for n in (10, 13, 14, 15):
        pals[n] = [(0, 0, 0)] * 16
    cand = [n for n in (0, 1, 2, 3, 4, 5) + I.KEEP]
    bits = vanilla_bits()
    pack = Pack()
    out, stats = {}, Counter()
    for fl in FLOORS:
        r = rooms[fl]
        layer = r.layer
        cells = []
        for y in range(r.h):
            for x in range(r.w):
                src, mid = r.cells_at[(x, y)]
                assert src == I.LMS, (fl, x, y, src)
                van = lm_metas[mid - 512] if mid >= 512 else lm.p.metas[mid]
                low = [remap(e, lm_tiles, pack) for e in van[:4]]
                high = [remap(e, lm_tiles, pack) for e in van[4:]]
                piece = layer.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))
                pq = quads(piece)
                for q in range(4):
                    if all(c[3] == 0 for c in pq[q]):
                        continue
                    # the vanilla top quadrant (if any) with the piece over it, in one palette
                    top = Image.new("RGBA", (8, 8), (0, 0, 0, 0))
                    e = van[4 + q]
                    if e & 0x3FF:
                        top.paste(_entry_rgba(lm, e), (0, 0))
                    pim = Image.new("RGBA", (8, 8))
                    pim.putdata(list(pq[q]))
                    top.alpha_composite(pim)
                    data = list(top.getdata())
                    placed = False
                    for n in cand:
                        t = quantise(data, pals[n])
                        if t is not None:
                            high[q] = pack.tile(t) | n << 12
                            placed = True
                            stats["top"] += 1
                            break
                    if placed:
                        continue
                    # flatten bottom, top and piece into the bottom layer
                    flat = _entry_rgba(lm, van[q], opaque=True)
                    flat.alpha_composite(top)
                    data = list(flat.getdata())
                    for n in cand:
                        t = quantise(data, pals[n])
                        if t is not None:
                            low[q], high[q] = pack.tile(t) | n << 12, 0
                            placed = True
                            stats["flattened"] += 1
                            break
                    if not placed:
                        # as the mockups' fit_tiles: onto the palette that changes it least
                        n, t = nearest(data, [(n, pals[n]) for n in cand])
                        low[q], high[q] = pack.tile(t) | n << 12, 0
                        stats["refit"] += 1
                        REFIT.append((fl, x, y, q))
                attr = lm_attrs[mid - 512] if mid >= 512 else 0
                has_piece = any(c[3] for qq in pq for c in qq)
                cb = bits.get(mid, BLOCK)
                if has_piece and sum(1 for qq in pq for c in qq if c[3]) > 40:
                    cb = BLOCK
                m = pack.meta(low + high, attr)
                cells.append((m, cb))
        out[fl] = (r.w, r.h, cells)
    return dict(pack=pack, pals=pals, maps=out, rooms=rooms, stats=stats, I=I)


def nearest(data, pals):
    def d(a, b):
        return sum((u - v) ** 2 for u, v in zip(a, b))
    best = None
    for n, pal in pals:
        cost, idx = 0, []
        for c in data:
            if c[3] == 0:
                idx.append(0)
                continue
            k = min(range(1, 16), key=lambda i: d(c[:3], pal[i]))
            cost += d(c[:3], pal[k])
            idx.append(k)
        if best is None or cost < best[0]:
            best = (cost, n, tuple(idx))
    return best[1], best[2]


def _entry_rgba(ts, e, opaque=False):
    t = ts.tile(e & 0x3FF)
    im = Image.new("RGBA", (8, 8), (0, 0, 0, 0))
    if t is None:
        return im
    px = im.load()
    hf, vf, pal = e >> 10 & 1, e >> 11 & 1, e >> 12
    for y in range(8):
        for x in range(8):
            c = t[7 - y if vf else y][7 - x if hf else x]
            if c or opaque:
                px[x, y] = ts.pals[pal][c] + (255,)
    return im


# ======================================================================== collision and behaviour fixes per floor
# Cells that block whatever the museum's own maps did with their blocks: both rows of every counter (the clerks, the
# Permit desk, the Speaker's clerks, the buffet; people talk across them by the signs on their front row), and the
# washroom's low wall
FORCE_BLOCK = {
    "1F": [(x, y) for x in range(8, 15) for y in (3, 4)] + [(x, y) for x in range(16, 20) for y in (8, 9)],
    "2F": [(x, y) for x in range(8, 11) for y in (4, 5)],
    "3F": [(x, y) for x in range(5, 12) for y in (3, 4)] + [(x, 7) for x in range(17, 21)],
}
WARPS = {"1F": [(10, 13), (11, 13), (2, 1)], "2F": [(1, 1), (17, 1)], "3F": [(2, 1)]}


def finish_cells(fl, w, h, cells, pack):
    """the museum's collision, then the counters and low wall blocked, and every warp cell walkable"""
    grid = [m | b for m, b in cells]
    for x, y in FORCE_BLOCK[fl]:
        grid[y * w + x] = grid[y * w + x] & 0x3FF | BLOCK
    for x, y in WARPS[fl]:
        grid[y * w + x] = grid[y * w + x] & 0x3FF          # walkable, elevation 0, as on the museum floors
    return grid


def install():
    ext = exterior()
    ins = interior()
    print("Changu: %d tiles (%d kept from TosaPort), %d blocks kept, %d City Hall blocks, door 0x%X, balloons %s"
          % (ext["pack"].used(), ext["kept_tiles"], len(ext["keep"]), len(set(ext["cells"].values())), ext["door"],
             sorted(ext["balloons"])))
    print("City Hall inside: %d tiles, %d blocks, %s" % (ins["pack"].used(), sum(1 for m in ins["pack"].metas if m),
                                                       dict(ins["stats"])))
    if "--dry" in sys.argv:
        return ext, ins
    grids = {fl: (ins["maps"][fl][0], ins["maps"][fl][1], finish_cells(fl, *ins["maps"][fl], ins["pack"])) for fl in FLOORS}
    T.cover_people(ins["pack"].metas, ins["pack"].attrs, grids.values())    # nothing drawn over the people
    T.write_tileset(OUT_EXT, ext["pack"].tiles, ext["pack"].metas, ext["pack"].attrs, ext["pals"], ext["pla"])
    T.write_tileset(OUT_INT, ins["pack"].tiles, ins["pack"].metas, ins["pack"].attrs, ins["pals"])
    T.write_layout_bin("ChanguCity", ext["w"], ext["h"], ext["grid"], ext["border"])
    for fl in FLOORS:
        T.write_layout_bin(NAMES[fl], *grids[fl], [0x001] * 4)
    print("wrote", OUT_EXT, OUT_INT, "and four layouts")
    return ext, ins




# ======================================================================== maps, people, warps and signs
# Each person the mockups drew, by floor and cell: their script's role. The scripts are in each map's scripts.pory (written
# by hand); 3F's dinner guests are hidden by FLAG_TEMP_1 when there's no dinner, the key card by FLAG_TEMP_2.
ROLES = {
    ("1F", 9, 2): "ClerkBirths", ("1F", 11, 2): "ClerkLicences", ("1F", 13, 2): "ClerkRates",
    ("1F", 9, 5): "Kittens", ("1F", 13, 5): "WaterBill", ("1F", 11, 5): "FishingLicence", ("1F", 11, 6): "Wedding",
    ("1F", 11, 7): "Errand", ("1F", 11, 8): "LostBoot", ("1F", 17, 2): "NoticeReader", ("1F", 18, 7): "PermitClerk",
    ("1F", 3, 8): "Waiting",
    ("2F", 9, 2): "Speaker", ("2F", 8, 3): "ClerkLeft", ("2F", 10, 3): "ClerkRight", ("2F", 3, 5): "BusLane",
    ("2F", 5, 7): "Library", ("2F", 3, 9): "Dozing", ("2F", 13, 5): "Opposition", ("2F", 15, 7): "Trains",
    ("2F", 13, 9): "Wavebreak", ("2F", 8, 10): "SchoolTrip",
    ("3F", 3, 6): "Lee", ("3F", 2, 7): "Pak", ("3F", 11, 6): "Choi", ("3F", 12, 7): "GuestTable",
    ("3F", 8, 9): "GuestSpeech", ("3F", 7, 8): "GuestFood", ("3F", 7, 2): "Cook", ("3F", 9, 5): "Quek",
    ("3F", 16, 5): "Patron",
}
FACE = {"S": "MOVEMENT_TYPE_FACE_DOWN", "N": "MOVEMENT_TYPE_FACE_UP", "W": "MOVEMENT_TYPE_FACE_LEFT",
        "E": "MOVEMENT_TYPE_FACE_RIGHT"}
CARD_AT = (17, 3)
CITY_HALL_WARP = 11                    # ChanguCity's warp to City Hall (it is the twelfth)


def warp(x, y, dest, wid):
    return {"x": x, "y": y, "elevation": 0, "dest_map": dest, "dest_warp_id": str(wid)}


def sign(x, y, script, facing="BG_EVENT_PLAYER_FACING_NORTH"):
    return {"type": "sign", "x": x, "y": y, "elevation": 0, "player_facing_dir": facing, "script": script}


def const(name):
    import re
    return "MAP_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper().replace("CITY_HALL", "CITY_HALL")


def map_objects(fl, r):
    objs = []
    for name, x, y, d in r.people:
        if name == "player":
            continue
        role = ROLES[(fl, x, y)]
        objs.append({"graphics_id": "OBJ_EVENT_GFX_" + name.upper(), "x": x, "y": y, "elevation": 3,
                     "movement_type": FACE[d], "movement_range_x": 0, "movement_range_y": 0,
                     "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0",
                     "script": "%s_EventScript_%s" % (NAMES[fl], role), "flag": "FLAG_TEMP_1" if fl == "3F" else "0"})
    if fl == "3F":
        objs.append({"graphics_id": "OBJ_EVENT_GFX_ITEM_BALL", "x": CARD_AT[0], "y": CARD_AT[1], "elevation": 3,
                     "movement_type": "MOVEMENT_TYPE_LOOK_AROUND", "movement_range_x": 0, "movement_range_y": 0,
                     "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0",
                     "script": "ChanguCity_CityHall_3F_EventScript_KeyCard", "flag": "FLAG_TEMP_2"})
        objs[-1]["movement_type"] = "MOVEMENT_TYPE_NONE"
    return objs


def map_events(fl):
    n = NAMES
    if fl == "1F":
        warps = [warp(10, 13, "MAP_CHANGU_CITY", CITY_HALL_WARP), warp(11, 13, "MAP_CHANGU_CITY", CITY_HALL_WARP),
                 warp(2, 1, const(n["2F"]), 0)]
        s = n["1F"] + "_EventScript_"
        bgs = [sign(x, 4, s + role) for x, role in ((9, "ClerkBirths"), (11, "ClerkLicences"), (13, "ClerkRates"))]
        bgs += [sign(x, 9, s + "PermitClerk") for x in (16, 17, 18, 19)]
        bgs += [sign(x, 1, s + "Petition") for x in (5, 6)]
        bgs += [sign(x, 1, s + "Painting") for x in (10, 11)]
        bgs += [sign(x, 1, s + "Noticeboard") for x in (16, 17, 18)]
        bgs += [sign(20, 1, s + "PortraitMayor")]
    elif fl == "2F":
        warps = [warp(1, 1, const(n["1F"]), 2), warp(17, 1, const(n["3F"]), 0)]
        s = n["2F"] + "_EventScript_"
        bgs = [sign(x, 1, s + "Portraits") for x in (4, 6, 9, 12, 14)]
        bgs += [sign(x, 5, s + "ClerksTable") for x in (8, 9, 10)]
    else:
        warps = [warp(2, 1, const(n["2F"]), 1)]
        s = n["3F"] + "_EventScript_"
        bgs = [sign(x, 1, s + "Painting") for x in (7, 8)] + [sign(10, 1, s + "Portrait")]
        bgs += [sign(x, 5, s + "Buffet") for x in range(5, 12)]
        bgs += [sign(15, 2, s + "Basins"), sign(16, 2, s + "Basins"), sign(19, 2, s + "Cubicle"), sign(20, 2, s + "Cubicle")]
    return warps, bgs


def write_maps(rooms):
    lay_path = T.p("data/layouts/layouts.json")
    layouts = json.load(open(lay_path))
    for fl in FLOORS:
        r, name = rooms[fl], NAMES[fl]
        lid = "LAYOUT_" + const(name)[4:]
        entry = {"id": lid, "name": name + "_Layout", "width": r.w, "height": r.h,
                 "primary_tileset": "gTileset_Building", "secondary_tileset": "gTileset_ChanguCityHall",
                 "border_filepath": "data/layouts/%s/border.bin" % name,
                 "blockdata_filepath": "data/layouts/%s/map.bin" % name, "layout_version": "emerald"}
        layouts["layouts"] = [l for l in layouts["layouts"] if l.get("id") != lid] + [entry]
        warps, bgs = map_events(fl)
        mj = {"id": const(name), "name": name, "layout": lid, "music": "MUS_SLATEPORT" if fl != "3F" else "MUS_SLATEPORT",
              "region": "REGION_HOENN", "region_map_section": "MAPSEC_CHANGU_CITY", "requires_flash": False,
              "weather": "WEATHER_NONE", "map_type": "MAP_TYPE_INDOOR", "allow_cycling": False, "allow_escaping": False,
              "allow_running": True, "show_map_name": False, "battle_scene": "MAP_BATTLE_SCENE_NORMAL",
              "connections": None, "object_events": map_objects(fl, r), "warp_events": warps, "coord_events": [],
              "bg_events": bgs}
        os.makedirs(T.p("data/maps", name), exist_ok=True)
        T.dump_json("data/maps/%s/map.json" % name, mj)
    for l in layouts["layouts"]:
        if l.get("id") == "LAYOUT_CHANGU_CITY":
            l["secondary_tileset"] = "gTileset_ChanguCity"
    open(lay_path, "w").write(json.dumps(layouts, indent=2, ensure_ascii=False) + "\n")
    # Changu City: the door, and the sign moves onto its post
    cm = json.load(open(T.p("data/maps/ChanguCity/map.json")))
    w = cm["warp_events"]
    hall = warp(DOOR[0], DOOR[1], const(NAMES["1F"]), 0)
    if len(w) == CITY_HALL_WARP:
        w.append(hall)
    assert w[CITY_HALL_WARP]["dest_map"] == hall["dest_map"]
    for b in cm["bg_events"]:
        if b.get("script") == "ChanguCity_EventScript_Sign3":
            b["x"], b["y"] = SIGN
    T.dump_json("data/maps/ChanguCity/map.json", cm)
    gp = T.p("data/maps/map_groups.json")
    groups = json.load(open(gp))
    g = groups["gMapGroup_TosaCities"]
    for fl in FLOORS:
        if NAMES[fl] not in g:
            g.append(NAMES[fl])
    assert len(g) <= 128
    open(gp, "w").write(json.dumps(groups, indent=2, ensure_ascii=False) + "\n")
    ep = T.p("data/event_scripts.s")
    es = open(ep).read()
    for fl in FLOORS:
        inc = '\t.include "data/maps/%s/scripts.inc"\n' % NAMES[fl]
        if inc not in es:
            es = es.rstrip("\n") + "\n" + inc
    open(ep, "w").write(es)


# ======================================================================== registering the two tilesets
SETS = (("ChanguCity", "changu_city", "Changu City's copy of gTileset_TosaPort with City Hall"),
        ("ChanguCityHall", "changu_city_hall", "Inside Changu City Hall (primary gTileset_Building)"))


def register():
    hp, gp, mp, tp = (T.p("src/data/tilesets/headers.h"), T.p("src/data/tilesets/graphics.h"),
                      T.p("src/data/tilesets/metatiles.h"), T.p("include/tilesets.h"))
    for name, d, what in SETS:
        hs = open(hp).read()
        if "gTileset_%s =" % name not in hs:
            hs = hs.rstrip("\n") + ("\n\n// Orchid: %s; dev_scripts/g3_city_hall/install.py\nconst struct Tileset gTileset_%s =\n{\n"
                                   "    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n    .tiles = gTilesetTiles_%s,\n"
                                   "    .palettes = gTilesetPalettes_%s,\n    .metatiles = gMetatiles_%s,\n"
                                   "    .metatileAttributes = gMetatileAttributes_%s,\n    .callback = NULL,\n};\n"
                                   % (what, name, name, name, name, name))
            open(hp, "w").write(hs)
        gs = open(gp).read()
        if "gTilesetTiles_%s[]" % name not in gs:
            pals = "".join('    INCGFX_U16("data/tilesets/secondary/%s/palettes/%02d.pal", ".gbapal"),\n' % (d, n)
                           for n in range(16))
            gs = gs.rstrip("\n") + ('\n\n// Orchid: %s; dev_scripts/g3_city_hall/install.py\n'
                                   'const u32 gTilesetTiles_%s[] = INCGFX_U32("data/tilesets/secondary/%s/tiles.png", '
                                   '".4bpp.fastSmol");\n\nconst u16 gTilesetPalettes_%s[][16] =\n{\n%s};\n'
                                   % (what, name, d, name, pals))
            open(gp, "w").write(gs)
        ms = open(mp).read()
        if "gMetatiles_%s[]" % name not in ms:
            ms = ms.rstrip("\n") + ('\n\nconst u16 gMetatiles_%s[] = INCBIN_U16("data/tilesets/secondary/%s/metatiles.bin");\n'
                                   'const u16 gMetatileAttributes_%s[] = INCBIN_U16("data/tilesets/secondary/%s/'
                                   'metatile_attributes.bin");\n' % (name, d, name, d))
            open(mp, "w").write(ms)
        ts = open(tp).read()
        if "gTileset_%s;" % name not in ts:
            ts = ts.replace("extern const struct Tileset gTileset_TVStudio;\n",
                            "extern const struct Tileset gTileset_TVStudio;\nextern const struct Tileset gTileset_%s;\n"
                            % name, 1)
            open(tp, "w").write(ts)


# ======================================================================== render back and compare
def check():
    import common as C
    import importlib
    C._SETS.clear() if hasattr(C, "_SETS") else None
    ok = True
    shots = os.path.join(HERE, "mockups", "installed")
    os.makedirs(shots, exist_ok=True)
    # outside: the mockup's B panel against Changu as the game draws it
    import outside as O
    want, _ = O.changu_scene(O.DEVON9, (2, 7), clear=[(x, y) for x in range(8, 12) for y in range(5, 8)], sign_at=SIGN)
    ts = C.Tilesets("gTileset_General", "gTileset_ChanguCity")
    m, L, w, h, raw, border = T.layout_of("ChanguCity")
    x0, y0, x1, y1 = O.VIEW
    got = Image.new("RGBA", want.size)
    for y in range(y0, y1):
        for x in range(x0, x1):
            got.alpha_composite(ts.metatile(raw[y * w + x] & 0x3FF), ((x - x0) * 16, (y - y0) * 16))
    diff = sum(1 for a, b in zip(got.getdata(), want.getdata()) if a[:3] != b[:3])
    print("ChanguCity (view)          pixels differing from the mockup: %d" % diff)
    ok &= diff == 0
    C.up(got, 3).save(os.path.join(shots, "ChanguCity.png"))
    # the whole town on the new set against the old set, outside City Hall's cells
    old = C.Tilesets("gTileset_General", "gTileset_TosaPort")
    g0 = changu_grid_raw_before()
    bad = []
    for y in range(h):
        for x in range(w):
            if 2 <= x <= 10 and 5 <= y <= 13 or (x, y) in [(xx, yy) for xx in range(8, 12) for yy in range(5, 8)]:
                continue
            a = ts.metatile(raw[y * w + x] & 0x3FF)
            b = old.metatile(g0[y * w + x] & 0x3FF)
            if a.tobytes() != b.tobytes():
                bad.append((x, y))
    print("ChanguCity elsewhere: cells differing from before: %d %s" % (len(bad), bad[:6]))
    ok &= not bad
    # airport's top rows on the new set against TosaPort (as Changu draws them across the border)
    am, aL, aw, ah, araw, ab = T.layout_of("ChanguAirport")
    bad = sum(1 for i, v in enumerate(araw) if i // aw < 12 and v & 0x3FF >= 512 and
              ts.metatile(v & 0x3FF).tobytes() != old.metatile(v & 0x3FF).tobytes())
    print("ChanguAirport top rows through Changu's set: cells differing: %d" % bad)
    ok &= bad == 0
    # inside
    I, C2, rooms = record_rooms()
    ts = C.Tilesets("gTileset_Building", "gTileset_ChanguCityHall")
    for fl in FLOORS:
        r = rooms[fl]
        m, L, w, h, raw, border = T.layout_of(NAMES[fl])
        got = Image.new("RGBA", (w * 16, h * 16))
        for y in range(h):
            for x in range(w):
                got.alpha_composite(ts.metatile(raw[y * w + x] & 0x3FF), (x * 16, y * 16))
        want = r.im
        diff = sum(1 for a, b in zip(got.getdata(), want.getdata()) if a[:3] != b[:3])
        print("%-26s pixels differing from the mockup: %d" % (NAMES[fl], diff))
        C.up(got, 3).save(os.path.join(shots, NAMES[fl] + ".png"))
    print("ALL MATCH" if ok else "MISMATCH (see above)")
    return ok


def changu_grid_raw_before():
    raw = open(REF, "rb").read()
    return list(struct.unpack("<%dH" % (len(raw) // 2), raw))


if __name__ == "__main__":
    if "--check" in sys.argv:
        sys.exit(0 if check() else 1)
    ext, ins = install()
    if "--dry" not in sys.argv:
        register()
        write_maps(ins["rooms"])
