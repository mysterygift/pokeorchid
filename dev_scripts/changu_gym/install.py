"""Install the Changu City Gym (Larry): six floors of an office block, from the same code that drew the approved mockups (plan_a2.py).

  data/tilesets/primary/changu_gym/, secondary/changu_gym/   the Gym's own pair: nothing shared, so the airport tower's set is untouched
  data/layouts/ChanguCity_Gym*/                              map.bin, border.bin for 1F to 6F
  src/data/changu_gym.h                                      doors, desks and lifts, with the metatiles src/changu_gym.c swaps at run time
  data/maps/ChanguCity_Gym*/map.json                         only with --maps: don't use it after editing them in Porymap

Every cell is the mockup's own pixels. Nothing here hangs over the player, so all cells are COVERED; a quadrant that needs more than
15 colours is split over the two layers the way the airport tower's metatile does it.

usage: .venv/bin/python -B dev_scripts/changu_gym/install.py [--maps]   (close Porymap first)
"""
import json
import os
import random
import struct
import sys

from PIL import Image

import kit
import plan_a2 as A
import plans

ROOT = kit.ROOT
COVERED, NONE64 = 0x1000, [None] * 64
FLOORS = (1, 2, 3, 4, 5, 6)
COLOURS = ("B", "Y", "R", "G")                         # the order of enum ChanguPass in src/changu_gym.c, less Visitor and Director
PASSES = ("V", "B", "Y", "R", "G", "D")
START = [d[3] for d in A.DESKS]
suffix = lambda f: "" if f == 1 else "_%dF" % f
name = lambda f: "ChanguCity_Gym" + suffix(f)
ident = lambda f: "CHANGU_CITY_GYM" + suffix(f)


# ------------------------------------------------------------------ the six floors
def lobby():
    """the approved lobby, less its stairs: you can only leave it by the lift"""
    f = plans.lobby()
    for x in (13, 14, 15):
        f.m[0][x], f.m[1][x] = kit.CAP & 0x3FF, kit.BASE & 0x3FF
    f.put("wall screen", 13, 0)
    f.cells.discard((14, 1)), f.solid.add((14, 1))
    f.lift, f.stairs, f.desk, f.ends, f.trays = (3, 1), {}, {}, [], []
    return f


def top():
    f = plans.top()
    f.lift, f.stairs, f.desk, f.ends, f.trays = (11, 2), {}, {}, [], []
    f.solid.add((6, 4)), f.solid.discard((6, 4))
    return f


def building():
    fs = {1: lobby(), **A.floors(), 6: top()}
    for f, fl in fs.items():                           # people block the way themselves: the cell under them is plain floor
        if fl.desk:
            fl.solid -= {(p[1], p[2]) for p in fl.people}
    return fs


def lift_open(fl):
    fl.put("lift, open", fl.lift[0] - 1, 0)
    return fl


# ------------------------------------------------------------------ packing
def flips(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0, 0), (h, 1, 0), (t[::-1], 0, 1), (h[::-1], 1, 1)]


cols = lambda q: frozenset(c for c in q if c)
CANON = {}


def canon(c):
    """colours the GBA can't tell apart are one colour"""
    return CANON.setdefault(tuple(v >> 3 for v in c), c)


def cell(im, fl, x, y):
    """four quadrants, each (pixels, which of them the tower's metatile draws in its top layer)"""
    e8 = kit.TOWER.meta(fl.m[y][x])
    out = []
    for i in range(4):
        qx, qy = x * 16 + i % 2 * 8, y * 16 + i // 2 * 8
        px = [canon(im.getpixel((qx + a, qy + b))) for b in range(8) for a in range(8)]
        e = e8[4 + i]
        t = kit.TOWER.tile(e & 0x3FF)
        up = [bool(t[7 - b if e >> 11 & 1 else b][7 - a if e >> 10 & 1 else a]) for b in range(8) for a in range(8)]
        out.append((px, up))
    return out


def options(px, up):
    """ways to draw a quadrant: flat, or the top layer's pixels over the bottom's"""
    o = [(px, NONE64)]
    if any(up) and not all(up):
        o.append(([None if u else c for c, u in zip(px, up)], [c if u else None for c, u in zip(px, up)]))
    return [p for p in o if all(len(cols(q)) <= 15 for q in p)]


def splits(px, pals):
    """what one palette holds on the bottom layer, the rest on top"""
    cs = cols(px)
    for p in map(set, pals):
        if cs & p and any(cs - p <= set(q) for q in pals):
            yield [c if c in p else None for c in px], [None if c in p else c for c in px]


class Pack:
    def __init__(self):
        self.pals, self.tiles = [], [tuple([(0,) * 8] * 8)]
        self.known = {self.tiles[0]: (0, 0, 0)}

    def fits(self, cs):
        return [i for i, p in enumerate(self.pals) if cs <= set(p)]

    def make_palettes(self, sets):
        """a quadrant may use two palettes, one a layer, so a colour set only has to lie inside two of them together.
        Tries many orders and keeps the fewest palettes, then the fewest split quadrants"""
        sets = [s for s in set(sets) if not any(s < t for t in sets)]
        best, rng = None, random.Random(7)
        for k in range(300):
            groups = []
            for s in sorted(sets, key=lambda s: (-len(s) + (rng.random() * 8 if k else 0), sorted(s))):
                if any(s <= g for g in groups) or any(s <= g | h for g in groups for h in groups):
                    continue
                ways = []
                for i, g in enumerate([set()] + groups):
                    r = s - g
                    for j, h in enumerate(groups):
                        if j != i - 1 and len(h | r) <= 15:
                            ways.append((len(h | r) - len(h) + (2 if i else 0), i, j, r))
                if ways:
                    _, _, j, r = min(ways, key=lambda w: w[:3])
                    groups[j] |= r
                elif len(s) <= 15:
                    groups.append(set(s))
                else:
                    g = max(groups, key=lambda g: len(g & s))
                    groups.append(set(s - g))
            score = len(groups) > 13, sum(not any(s <= g for g in groups) for s in sets), len(groups)
            if best is None or score < best[0]:
                best = score, groups
        self.pals = [sorted(g, key=lambda c: (-sum(c), c)) for g in best[1]]
        assert len(self.pals) <= 13 and max(map(len, self.pals)) <= 15, "%d palettes" % len(self.pals)

    def indexed(self, q, p):
        ix = {c: i + 1 for i, c in enumerate(self.pals[p])}
        v = [ix[c] if c else 0 for c in q]
        return tuple(tuple(v[i:i + 8]) for i in range(0, 64, 8))

    def cost(self, q):
        cs = cols(q)
        if not cs:
            return 0
        f = self.fits(cs)
        return None if not f else 0 if any(self.indexed(q, p) in self.known for p in f) else 1

    def entry(self, q):
        cs = cols(q)
        if not cs:
            return 0
        f = self.fits(cs)
        p = next((p for p in f if self.indexed(q, p) in self.known), f[0])
        t = self.indexed(q, p)
        if t not in self.known:
            for v, h, fl in flips(t):
                self.known.setdefault(v, (len(self.tiles), h, fl))
            self.tiles.append(t)
        n, h, v = self.known[t]
        return n | h << 10 | v << 11 | p << 12


class Set:
    """metatiles in the order they are first asked for; 0 is blank"""

    def __init__(self):
        self.pack, self.metas, self.attrs, self.ids = Pack(), [[0] * 8], [COVERED], {}

    def add(self, quads, behaviour=0):
        ent = [0] * 8
        for i, (px, up) in enumerate(quads):
            best = None
            for o in options(px, up) + (list(splits(px, self.pack.pals)) if not self.pack.fits(cols(px)) else []):
                c = [self.pack.cost(q) for q in o]
                if None not in c and (best is None or sum(c) < best[0]):
                    best = sum(c), o
            assert best, "no palette holds a quadrant: %d colours" % len(cols(px))
            ent[i], ent[i + 4] = self.pack.entry(best[1][0]), self.pack.entry(best[1][1])
        key = tuple(ent), behaviour
        if key not in self.ids:
            self.ids[key] = len(self.metas)
            self.metas.append(ent), self.attrs.append(COVERED | behaviour)
        return self.ids[key]


def collect():
    """every cell of every floor with the doors shut, then the cells that change: doors, the pass on a desk, the lift"""
    fs = building()
    sheet, base, door, tray, lift = [], {}, {}, {}, None
    grab = lambda im, fl, cs: [cell(im, fl, x, y) for x, y in cs]
    for f, fl in fs.items():
        if fl.desk:
            A.dress(fl, START)
        im = kit.render(fl, worn=frozenset())
        base[f] = im, {(x, y): cell(im, fl, x, y) for y in range(fl.h) for x in range(fl.w)}
        if fl.doors:
            for c in COLOURS:
                for op in (0, 1):
                    im = kit.render(fl, worn=frozenset([A.COL[c]] if op else []))
                    for x, y, col in fl.doors:
                        if col == A.COL[c]:
                            got = grab(im, fl, [(x + 1, y), (x + 1, y + 1)])
                            assert door.setdefault((c, op), got) == got, "two %s doors differ" % c
            for p in PASSES:
                A.dress(fl, [p] * 5)
                im = kit.render(fl, worn=frozenset())
                for k, px, py in fl.trays:
                    got = grab(im, fl, [(px // 16, py // 16), (px // 16 + 1, py // 16)])
                    assert tray.setdefault(p, got) == got, "two trays differ"
            A.dress(fl, START)
        if f != 6:
            keep = [r[:] for r in fl.m]
            im = kit.render(lift_open(fl), worn=frozenset())
            got = grab(im, fl, [(fl.lift[0] - 1 + i, j) for j in (0, 1) for i in range(3)])
            lift = lift or got
            assert lift == got, "two lifts differ"
            fl.m = keep
    return fs, base, door, tray, lift


def behaviour(fl, x, y):
    if (x, y) == fl.lift or any((x, y) == (a + 1, b + j) for a, b, _ in fl.doors for j in (0, 1)):
        return 0                                       # worked by scripts, not warps
    v = fl.m[y][x]
    raw = open(os.path.join(ROOT, "data/tilesets/secondary/changu_tower/metatile_attributes.bin"), "rb").read()
    return raw[(v - 512) * 2] if v >= 512 else 0


# ------------------------------------------------------------------ files
def write_pal(path, cs):
    cs = ([(0, 0, 0)] + [tuple(c) for c in cs] + [(0, 0, 0)] * 16)[:16]
    open(path, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cs))


def write_set(d, pals, tiles, ms, at):
    os.makedirs(os.path.join(d, "palettes"), exist_ok=True)
    for i in range(16):
        write_pal(os.path.join(d, "palettes", "%02d.pal" % i), pals[i] if i < len(pals) else [])
    tiles = tiles or [tuple([(0,) * 8] * 8)]
    img = Image.new("P", (128, (len(tiles) + 15) // 16 * 8), 0)
    img.putpalette([v for c in ([(0, 0, 0)] + list(pals[0]) + [(0, 0, 0)] * 240)[:256] for v in c])
    px = img.load()
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[i % 16 * 8 + x, i // 16 * 8 + y] = t[y][x]
    img.save(os.path.join(d, "tiles.png"), bits=4)
    ms, at = ms or [[0] * 8], at or [COVERED]
    open(os.path.join(d, "metatiles.bin"), "wb").write(struct.pack("<%dH" % (8 * len(ms)), *(e for m in ms for e in m)))
    open(os.path.join(d, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(at), *at))


def blocked(fl, x, y):
    if (x, y) == fl.lift or any((x, y) == (a + 1, b + j) for a, b, _ in fl.doors for j in (0, 1)):
        return True
    return not (x, y) in fl.cells or (x, y) in fl.solid


def elevation(fl, x, y):
    if any((x, y) == (a + 1, b + j) for a, b, _ in fl.doors for j in (0, 1)):
        return 3                                       # opening a door keeps the cell's elevation
    return 0 if blocked(fl, x, y) or (x, y) in fl.stairs else 3


def write(fs, base, door, tray, lift):
    s = Set()
    every = [q for _, cells in base.values() for c in cells.values() for q in c]
    every += [q for group in (*door.values(), *tray.values(), lift) for c in group for q in c]
    need = [cols(px) for px, up in every]
    s.pack.make_palettes(need)
    grids = {f: {p: s.add(c, behaviour(fs[f], *p)) for p, c in cells.items()} for f, (_, cells) in base.items()}
    doors = {k: [s.add(c) for c in v] for k, v in door.items()}
    trays = {k: [s.add(c) for c in v] for k, v in tray.items()}
    lifts = [s.add(c) for c in lift]
    n = len(s.metas)
    print("tiles %d of 1024 | metatiles %d of 1024 | palettes %d of 13 %s" % (len(s.pack.tiles), n, len(s.pack.pals), [len(p) for p in s.pack.pals]))
    assert len(s.pack.tiles) <= 1008 and n <= 1024
    for k, t0 in (("primary", 0), ("secondary", 512)):
        write_set(os.path.join(ROOT, "data/tilesets", k, "changu_gym"), s.pack.pals, s.pack.tiles[t0:t0 + 512], s.metas[t0:t0 + 512], s.attrs[t0:t0 + 512])
    dark = kit.ONE["tower edge void"] & 0x3FF
    void = next(grids[6][p] for p in grids[6] if fs[6].m[p[1]][p[0]] == dark)      # the border: the dark between the walls
    for f, fl in fs.items():
        d = os.path.join(ROOT, "data/layouts", name(f))
        os.makedirs(d, exist_ok=True)
        out = [grids[f][x, y] | blocked(fl, x, y) << 10 | elevation(fl, x, y) << 12 for y in range(fl.h) for x in range(fl.w)]
        open(os.path.join(d, "map.bin"), "wb").write(struct.pack("<%dH" % len(out), *out))
        open(os.path.join(d, "border.bin"), "wb").write(struct.pack("<4H", *[void] * 4))
    header(fs, doors, trays, lifts)
    return grids, doors, trays, lifts


def header(fs, doors, trays, lifts):
    P = {"V": "VISITOR", "B": "BLUE", "Y": "YELLOW", "R": "RED", "G": "GREEN", "D": "DIRECTOR"}
    o = ["// Written by dev_scripts/changu_gym/install.py: don't edit by hand.", "",
         "static const struct ChanguFloor sFloors[] =", "{"]
    for f, fl in fs.items():
        rev = {v: k for k, v in A.COL.items()}
        o += ["    {", "        .map = MAP_%s," % ident(f), "        .lift = {%d, %d}," % fl.lift]
        if fl.doors:
            o += ["        .doors =", "        {"] + ["            {%d, %d, PASS_%s}," % (x + 1, y, P[rev[c]]) for x, y, c in sorted(fl.doors)] + ["        },"]
        o += ["    },"]
    o += ["};", "", "// The pass on it at the start, and where its tray is drawn (two metatiles)", "static const struct ChanguDesk sDesks[DESK_COUNT] =", "{"]
    for k, (f, r, dx, c, _) in enumerate(A.DESKS):
        x, y, w, h = A.at(f, r)
        o.append("    {MAP_%s, %d, %d, PASS_%s}," % (ident(f), x + dx, y + 1, P[c]))
    o += ["};", "", "// [colour][open][top, bottom]", "static const u16 sDoorMetatiles[][2][2] =", "{"]
    o += ["    [PASS_%s] = {{0x%03X, 0x%03X}, {0x%03X, 0x%03X}}," % (P[c], *doors[c, 0], *doors[c, 1]) for c in COLOURS]
    o += ["};", "", "static const u16 sTrayMetatiles[][2] =", "{"] + ["    [PASS_%s] = {0x%03X, 0x%03X}," % (P[p], *trays[p]) for p in PASSES]
    o += ["};", "", "static const u16 sLiftOpenMetatiles[2][3] =", "{"] + ["    {%s}," % ", ".join("0x%03X" % v for v in lifts[i:i + 3]) for i in (0, 3)] + ["};", ""]
    open(os.path.join(ROOT, "src/data/changu_gym.h"), "w").write("\n".join(o))


# ------------------------------------------------------------------ check: read it all back
def check(fs, base, door, tray, doors, trays):
    pair = kit.tsio.Pair("primary/changu_gym", "secondary/changu_gym")
    near = lambda a, b: all(p >> 3 == q >> 3 for p, q in zip(a, b))
    bad, pics = 0, {}
    for f, fl in fs.items():
        raw = open(os.path.join(ROOT, "data/layouts", name(f), "map.bin"), "rb").read()
        im = Image.new("RGB", (fl.w * 16, fl.h * 16))
        for i, c in enumerate(struct.unpack("<%dH" % (len(raw) // 2), raw)):
            pair.render_meta(im, c & 0x3FF, i % fl.w * 16, i // fl.w * 16)
        want = base[f][0].convert("RGB")
        bad += sum(not near(im.getpixel((x, y)), want.getpixel((x, y))) for y in range(im.height) for x in range(im.width))
        pics[f] = im
    for group, ids in [(door[k], doors[k]) for k in door] + [(tray[k], trays[k]) for k in tray]:
        for c, i in zip(group, ids):
            im = Image.new("RGB", (16, 16))
            pair.render_meta(im, i, 0, 0)
            for q, (px, _) in enumerate(c):
                bad += sum(not near(im.getpixel((q % 2 * 8 + n % 8, q // 2 * 8 + n // 8)), px[n]) for n in range(64))
    print("installed files match the mockups" if not bad else "installed files DIFFER in %d pixels" % bad)
    return pics


# ------------------------------------------------------------------ map.json
FACE = {"up": "UP", "down": "DOWN", "left": "LEFT", "right": "RIGHT"}
WHO = {(2, "recruit"): "JiaWei", (2, "gentleman"): "Rajan", (3, "maniac"): "ZhenYu", (3, "recruit"): "Syafiq",
       (4, "influencer"): "XinYi", (4, "executive"): "Suresh", (5, "executive"): "WeeKiat", (5, "expert_m"): "BoonHuat"}
BOARDS = {(2, 1): "Board2F_1", (2, 7): "Board2F_2", (3, 2): "Board3F_1", (3, 6): "Board3F_2", (4, 8): "Board4F", (5, 7): "Board5F"}
COLNAME = {"blue": "BlueDoor", "yellow": "YellowDoor", "red": "RedDoor", "green": "GreenDoor"}
DESKNAME = ("Desk5F", "Desk4F", "Desk3F", "Desk2F", "DeskDirector")


def npc(gfx, x, y, script, face="down", sight=0):
    return dict(graphics_id="OBJ_EVENT_GFX_" + gfx.upper(), x=x, y=y, elevation=3, movement_type="MOVEMENT_TYPE_FACE_" + FACE[face],
                movement_range_x=0, movement_range_y=0, trainer_type="TRAINER_TYPE_NORMAL" if sight else "TRAINER_TYPE_NONE",
                trainer_sight_or_berry_tree_id=str(sight), script="ChanguCity_Gym_EventScript_" + script, flag="0")


def sign(x, y, script, facing="NORTH"):
    return dict(type="sign", x=x, y=y, elevation=0, player_facing_dir="BG_EVENT_PLAYER_FACING_" + facing, script="ChanguCity_Gym_EventScript_" + script)


def maps(fs):
    for f, fl in fs.items():
        people, warps, signs = [], [], [sign(*fl.lift, "Lift")]
        if f == 1:
            people = [npc("teala", 3, 4, "Reception"), npc("gym_guy", 6, 11, "Guide", "right"), npc("expert_m", 12, 7, "Visitor", "right")]
            signs += [sign(x, 6, "Reception") for x in (2, 3, 4)] + [sign(x, 1, "BoardLobby") for x in (6, 7)]
            signs += [sign(x, 1, "Badge") for x in (8, 9)]
            warps = [dict(x=x, y=13, elevation=0, dest_map="MAP_CHANGU_CITY", dest_warp_id="4") for x in (8, 9)]
        elif f == 6:
            people = [npc("norman", 6, 4, "Larry", "up")]
            signs += [sign(x, 7, "LarryDesk") for x in (5, 6, 7)]
        else:
            people += [npc(g, x, y, WHO[f, g], d, n) for g, x, y, d, n in fl.trainers]
            for k, (g, r, dx, c, clerk) in enumerate(A.DESKS):
                if g == f:
                    x, y, w, h = A.at(f, r)
                    people.append(npc(clerk, x + dx + 1, y, DESKNAME[k]))
                    signs += [sign(x + dx + i, y + 2, DESKNAME[k]) for i in range(3)]
            for x, y, c in fl.doors:
                signs += [sign(x + 1, y + j, COLNAME[c], "ANY") for j in (0, 1)]
            for (g, r), script in BOARDS.items():
                if g == f:
                    i = int(next(t for t in A.DECOR[g, r].split(";") if "strip board" in t).strip().split(" ")[-1].split(",")[0])
                    x, y, w, h = A.at(f, r)
                    signs += [sign(x + i + j, y - 1, script) for j in (0, 1)]
            order = sorted(fl.stairs)                  # warp ids run left to right along the top wall
            for p in order:
                g, there = fl.stairs[p]
                back = sorted(fs[g].stairs).index((there[0], 1))
                warps.append(dict(x=p[0], y=p[1], elevation=0, dest_map="MAP_" + ident(g), dest_warp_id=str(back)))
        d = dict(id="MAP_" + ident(f), name=name(f), layout="LAYOUT_" + ident(f), music="MUS_GYM", region="REGION_HOENN",
                 region_map_section="MAPSEC_CHANGU_CITY", requires_flash=False, weather="WEATHER_NONE", map_type="MAP_TYPE_INDOOR",
                 allow_cycling=False, allow_escaping=False, allow_running=False, show_map_name=False, battle_scene="MAP_BATTLE_SCENE_GYM",
                 connections=None, object_events=people, warp_events=warps, coord_events=[], bg_events=signs)
        for p in people:
            assert fl.cells and (p["x"], p["y"]) in fl.cells, p
        os.makedirs(os.path.join(ROOT, "data/maps", name(f)), exist_ok=True)
        open(os.path.join(ROOT, "data/maps", name(f), "map.json"), "w").write(json.dumps(d, indent=2, ensure_ascii=False) + "\n")


if __name__ == "__main__":
    fs, base, door, tray, lift = collect()
    grids, doors, trays, lifts = write(fs, base, door, tray, lift)
    pics = check(fs, base, door, tray, doors, trays)
    for f, fl in fs.items():
        print("%dF %dx%d lift %s" % (f, fl.w, fl.h, fl.lift))
    if "--maps" in sys.argv:
        maps(fs)
    w, h = max(p.width for p in pics.values()), max(p.height for p in pics.values())
    out = Image.new("RGB", (w * 3 + 32, h * 2 + 16), (30, 32, 44))
    for i, p in enumerate(pics.values()):
        out.paste(p, (i % 3 * (w + 16), i // 3 * (h + 16)))
    out.resize((out.width * 2, out.height * 2), 0).save(os.path.join(kit.HERE, "mockups", "08_installed.png"))
