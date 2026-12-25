"""G4 headless proof: the Bura City library, inside and out. Build a
harness ROM in an APFS clone (dev_scripts/mgba_headless/harness_build.sh), then with the Pillow venv:

    <venv python> dev_scripts/g4_bura_library/play.py <dir>/h

G3_RUNNER / G3_PORT as in dev_scripts/g3_city_hall/play.py, for a private port. Screenshots go to shots/.
  1  the room: the warp in, the librarian across her counter
  2  a bookcase (from the aisle above it), the Unown book behind its rope, the blackboard
  3  today's paper: the hawkers at first, then the newest story news as its flags are set
  4  the reader's trade: she asks for a Psyduck, and "No" leaves her be
  5  the room's collision against the layout: shelves and desks block, the rugs don't
  6  outside: Bura's warp 10 at the library door, in and out again; then up Bura's road into the gatehouse's front door,
     through, and out of its back door into East Tosa Reserve; from the Reserve's south edge the library's cells are the forest
  7  across the join on the strip east of the gatehouse, both ways; back through the gatehouse into Bura; Route 309 and East
     Tosa Reserve 2. At every stop the map buffer against the files (and their stand-ins) and every block on screen against
     the current map's tileset, down to the tile numbers in the three BG tilemaps
"""
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "voyages", "sevii"))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "mgba_headless"))
import gba  # noqa: E402
import emu_sevii as ES  # noqa: E402
import atexit  # noqa: E402

if os.environ.get("G3_RUNNER"):
    gba.RUNNER = os.environ["G3_RUNNER"]
if os.environ.get("G3_PORT"):
    gba.Emu.__init__.__defaults__ = (int(os.environ["G3_PORT"]), None)

ES.SHOTS = os.path.join(HERE, "shots")
G = json.load(open(os.path.join(WT, "data/maps/map_groups.json")))
ES.GROUP = G["group_order"].index("gMapGroup_TosaCities")
ES.NUM = {f: i for i, f in enumerate(G["gMapGroup_TosaCities"])}
SRC = open(os.path.join(WT, "include/constants/flags.h")).read()
DEFS = dict(re.findall(r"#define\s+(\w+)\s+([^\n/]+)", SRC))


def fl(n):
    v = DEFS[n].strip()
    return eval(re.sub(r"\b([A-Z_][A-Z0-9_]+)\b", lambda m: str(fl(m.group(1))) if m.group(1) != "SYSTEM_FLAGS" else "0x860", v))


# ------------------------------------------------------------------ the live map buffer against the files
LAYOUTS = {l["id"]: l for l in json.load(open(os.path.join(WT, "data/layouts/layouts.json")))["layouts"] if "id" in l}
STAND_INS = {"LAYOUT_BURA_CITY": (2, 1, 14, 6)}         # src/fieldmap.c, sConnectionStandIns


def layout(folder):
    m = json.load(open(os.path.join(WT, "data/maps", folder, "map.json")))
    L = LAYOUTS[m["layout"]]
    w, h = L["width"], L["height"]
    cells = struct.unpack("<%dH" % (w * h), open(os.path.join(WT, L["blockdata_filepath"]), "rb").read()[:w * h * 2])
    return m, L, w, h, cells


FOLDER = {}
for _f in os.listdir(os.path.join(WT, "data/maps")):
    try:
        FOLDER[json.load(open(os.path.join(WT, "data/maps", _f, "map.json")))["id"]] = _f
    except (OSError, ValueError, KeyError):
        pass


def buffer_vs_files(folder):
    """every cell of the live buffer that the current map or a neighbour fills, against the layout files (with the
    stand-ins where the secondaries differ). Returns (cells compared, cells off, stand-in cells, neighbours)"""
    m, L, w, h, own = layout(folder)
    bw, bh, ptr = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    live = struct.unpack("<%dH" % (bw * bh), e.read(ptr, bw * bh * 2))
    want = {}
    for y in range(h):
        for x in range(w):
            want[(x + 7, y + 7)] = own[y * w + x]
    stood, names = 0, []
    for c in m.get("connections") or []:
        cf = FOLDER[c["map"]]
        _, cL, cw, ch, cc = layout(cf)
        names.append(cf)
        o, d = c["offset"], c["direction"]
        si = STAND_INS.get(cL["id"]) if cL["secondary_tileset"] != L["secondary_tileset"] else None
        for X in range(bw):
            for Y in range(bh):
                if d == "down" and h + 7 <= Y < h + 14:
                    cx, cy = X - 7 - o, Y - h - 7
                elif d == "up" and Y < 7:
                    cx, cy = X - 7 - o, ch - 7 + Y
                elif d == "left" and X < 7:
                    cx, cy = cw - 7 + X, Y - 7 - o
                elif d == "right" and w + 7 <= X < w + 15:
                    cx, cy = X - w - 7, Y - 7 - o
                else:
                    continue
                if not (0 <= cx < cw and 0 <= cy < ch):
                    continue
                v = cc[cy * cw + cx]
                if si and si[0] <= cx <= si[2] and si[1] <= cy <= si[3]:
                    v = (v & 0xF000) | 0x0C00 | ((0x1E4 if cy & 1 else 0x1D4) + (cx & 1))
                    stood += 1
                want[(X, Y)] = v
    off = [(k, hex(v), hex(live[k[1] * bw + k[0]])) for k, v in want.items() if live[k[1] * bw + k[0]] & 0xFFF != v & 0xFFF]
    return len(want), off, stood, names


MAPS = {}
for _gi, _gname in enumerate(G["group_order"]):
    for _ni, _folder in enumerate(G[_gname]):
        MAPS[(_gi, _ni)] = _folder
TSDIR = {"gTileset_General": "data/tilesets/primary/general", "gTileset_BuraCity": "data/tilesets/secondary/bura_city",
         "gTileset_TosaReserve": "data/tilesets/secondary/tosa_reserve"}


def _set(name):
    d = os.path.join(WT, TSDIR[name])
    raw = open(os.path.join(d, "metatiles.bin"), "rb").read()
    att = open(os.path.join(d, "metatile_attributes.bin"), "rb").read()
    return ([struct.unpack("<8H", raw[i:i + 16]) for i in range(0, len(raw), 16)],
            struct.unpack("<%dH" % (len(att) // 2), att))


TILESETS = {}
for _folder in ("BuraCity", "EastTosaReserve", "Route309", "EastTosaReserve2"):
    _L = LAYOUTS[json.load(open(os.path.join(WT, "data/maps", _folder, "map.json")))["layout"]]
    TILESETS[_folder] = (_L["primary_tileset"], _L["secondary_tileset"])


def tilemap_vs_tileset(folder):
    """every metatile on screen (15 x 11) in the three BG tilemap buffers against what the current map's tilesets say for
    its cell in the live buffer: a block left over from the other side of a seam has the other tileset's tile numbers"""
    prim, sec = TILESETS[folder]
    if prim not in TSDIR or sec not in TSDIR:
        return 0, ["no files for %s / %s" % (prim, sec)]
    (pm, pa), (sm, sa) = _set(prim), _set(sec)
    bw, bh, ptr = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    live = struct.unpack("<%dH" % (bw * bh), e.read(ptr, bw * bh * 2))
    xt, yt = e.read(e.sym("sFieldCameraOffset") + 2, 2)
    bg = {n: struct.unpack("<1024H", e.read(e.r32("gOverworldTilemapBuffer_Bg%d" % n), 2048)) for n in (1, 2, 3)}
    px, py = g.pos()[:2]
    bad, n = [], 0
    for i in range(11):
        for j in range(15):
            x, y = px + j, py + i
            mid = live[y * bw + x] & 0x3FF
            ents, attr = (pm[mid], pa[mid]) if mid < 512 else (sm[mid - 512], sa[mid - 512])
            layer = attr >> 12 & 0xF
            if layer == 0:
                want = {3: (0x3014,) * 4, 2: ents[:4], 1: ents[4:]}
            elif layer == 1:
                want = {3: ents[:4], 2: ents[4:], 1: (0,) * 4}
            else:
                want = {3: ents[:4], 2: (0,) * 4, 1: ents[4:]}
            o = ((yt + 2 * i) % 32) * 32 + (xt + 2 * j) % 32
            spots = (o, o + 1, o + 32, o + 33)
            n += 1
            if any(tuple(bg[b][k] for k in spots) != tuple(want[b]) for b in (1, 2, 3)):
                bad.append((x - 7, y - 7, hex(mid)))
    return n, bad


log = ES.log
g = ES.Game(sys.argv[1])
e = g.e
atexit.register(lambda: e.close())


def setflag(name):
    fid = fl(name)
    a = g.sb1() + 0x1270 + fid // 8
    e.w8(a, e.r8(a) | 1 << (fid % 8))


def yes_no():
    base, fn = e.sym("gTasks"), e.sym("Task_HandleYesNoInput") & ~1
    return any(struct.unpack("<IB", e.read(base + i * 40, 5)) == (fn | 1, 1) or struct.unpack("<IB", e.read(base + i * 40, 5)) == (fn, 1)
               for i in range(16))


def read(d, presses=12, answer=None):
    e.press(d, hold=8, after=10)
    g.press("A", after=40)
    seen = []
    for _ in range(presses):
        seen.append(g.text())
        if not g.busy():
            break
        if answer and "trade me" in g.text():
            for _ in range(40):          # until the Yes/No box is up: "No" is the second
                if yes_no():
                    break
                g.press("A", after=20)
            g.shot("03a_yes_no")
            g.press("DOWN", after=20)
            g.press("A", after=60)
            answer = None
            continue
        g.press("A", after=40)
    g.idle()
    return " | ".join(dict.fromkeys(s.replace("\n", " ") for s in seen if s))


e.frames(400)
e.press("START", after=120)
e.press("SELECT", after=500)
g.idle()

# 1
p = g.warp("BuraCity_Library", 0)
g.wait(60)
log(p[2:] == (ES.GROUP, ES.NUM["BuraCity_Library"]), "warped into the library: %s" % (p,))
g.shot("01_library")
ok = ES.walk_to(g, "BuraCity_Library", (21, 16))
t = read("UP")
log(ok and "Membership" in t, "the librarian, across her counter: %r" % (t[:60],))

# 2
ok = ES.walk_to(g, "BuraCity_Library", (1, 8))
t = read("DOWN")
log(ok and "Volume One" in t, "the first bookcase: %r" % (t[:60],))
ok = ES.walk_to(g, "BuraCity_Library", (13, 10))
t = read("UP")
log(ok and "nobody has ever read" in t, "the Unown book behind the rope: %r" % (t[-60:],))
ok = ES.walk_to(g, "BuraCity_Library", (8, 3))
t = read("UP")
log(ok and "blackboard" in t, "the blackboard: %r" % (t[:50],))

# 3
ok = ES.walk_to(g, "BuraCity_Library", (22, 6))
t0 = read("UP")
setflag("FLAG_POWER_PLANT_SAVED")
t1 = read("UP")
setflag("FLAG_DESALINATION_PLANT_DESTROYED")
t2 = read("UP")
setflag("FLAG_TEAM_TORRENT_FINISHED")
t3 = read("UP")
g.shot("02_front_page")
log(ok and "HAWKERS" in t0 and "POWER BACK" in t1 and "PLANT BLAST" in t2 and "MOUNTAIN STILL" in t3,
    "today's paper follows the story: %r / %r / %r / %r" % (t0[16:40], t1[16:30], t2[16:30], t3[16:32]))

# 4
ok = ES.walk_to(g, "BuraCity_Library", (16, 18))
t = read("UP", presses=16, answer="NO")
g.shot("03_trader")
log(ok and "Psyduck".upper() in t.upper() and "Folio hasn't noticed" in t and not g.flag(fl("FLAG_BURA_LIBRARY_TRADE_DONE")),
    "the reader's trade: %r" % (t[-120:],))

# 5  live collision against the layout file
w, h, ptr = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
live = struct.unpack("<%dH" % (w * h), e.read(ptr, w * h * 2))
raw = struct.unpack("<532H", open(os.path.join(WT, "data/layouts/BuraCity_Library/map.bin"), "rb").read())
bad = [(x, y) for y in range(19) for x in range(28) if (live[x + 7 + (y + 7) * w] >> 10 & 3) != (raw[y * 28 + x] >> 10 & 3)]
log(not bad and raw[9 * 28 + 0] >> 10 & 3 and not raw[6 * 28 + 7] >> 10 & 3,
    "collision as installed: bookcase blocks, story rug walkable, %d cells differ live" % len(bad))

# 6  outside
p = g.warp("BuraCity", 10)
g.wait(60)
g.shot("04_outside")
log(p[2:] == (ES.GROUP, ES.NUM["BuraCity"]) and p[:2] in ((8, 6), (8, 7)), "Bura's warp 10, the library door: %s" % (p,))
if g.pos()[:2] == (8, 6):
    g.step("DOWN")
g.step("UP")
g.wait(120)
p = g.pos()
log(p[2:] == (ES.GROUP, ES.NUM["BuraCity_Library"]) and p[:2] in ((13, 18), (14, 18), (13, 17), (14, 17)),
    "walked in at the door: %s" % (p,))
g.step("DOWN")
g.wait(120)
p = g.pos()
log(p[2:] == (ES.GROUP, ES.NUM["BuraCity"]) and p[:2] in ((8, 6), (8, 7)), "and out again: %s" % (p,))
# no wild battles in the Reserve's long grass: the lead at level 100 and Repel steps (as emu_sevii's t_surf)
e.w8(e.r32("gPlayerPartyPtr") + 0x54, 100)
e.write(g.sb1() + 0x139C + (0x4021 - 0x4000) * 2, struct.pack("<H", 999))


def where():
    p = g.pos()
    return p[:2], MAPS.get(p[2:])


def through(d, n=1, frames=150):
    for _ in range(n):
        g.step(d)
    g.wait(frames)
    return where()


def report(label, folder, stood_want):
    """the map buffer against the files, and the screen's tilemap against the current tileset"""
    n, off, stood, names = buffer_vs_files(folder)
    cells, bad = tilemap_vs_tileset(folder)
    log(not off and stood == stood_want and not bad,
        "%s: buffer %d cells against the files (%s), %d off, %d stand-ins; screen %d cells against %s, %d stale %s" % (
            label, n, ", ".join(names), len(off), stood, cells, TILESETS[folder][1], len(bad), bad[:3]))


# 6b  Bura -> the gatehouse's front door -> inside -> its back door -> East Tosa Reserve
ok = ES.walk_to(g, "BuraCity", (20, 3))
g.wait(30)
g.shot("08_bura_gatehouse")
report("Bura at the gatehouse's front (20, 3)", "BuraCity", 0)
at = through("UP")
log(at[1] == "BuraCity_EastTosaReserve_Gateway" and at[0] in ((4, 9), (4, 8)), "in at the front door: %s" % (at,))
g.shot("09_gatehouse_inside")
ok = ES.walk_to(g, "BuraCity_EastTosaReserve_Gateway", (4, 2))
at = through("UP", frames=240)
if at[1] == "BuraCity_EastTosaReserve_Gateway":
    at = through("UP", frames=240)
log(at == ((36, 76), "EastTosaReserve"), "out at the back door, on the Reserve's side: %s" % (at,))
at = through("UP", frames=30)
g.shot("10_reserve_back_door")
report("East Tosa Reserve at the back door %s" % (at[0],), "EastTosaReserve", 13 * 6)
# 6c  the treeline still covers the library from the Reserve's south edge
edge = ES.walk_to(g, "EastTosaReserve", (24, 77))
g.wait(30)
g.shot("05b_reserve_edge")
w, h, ptr = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
live = struct.unpack("<%dH" % (w * h), e.read(ptr, w * h * 2))
# Bura's (bx, by) is the Reserve's (bx + 16, 80 + by); the buffer has 7 cells of margin
cells = {(bx, by): live[(80 + by + 7) * w + bx + 16 + 7] & 0x3FF for bx in range(2, 15) for by in range(1, 7)}
trees = all(v == (0x1E4 if by & 1 else 0x1D4) + (bx & 1) for (bx, by), v in cells.items())
log(edge and trees, "from East Tosa Reserve the library's cells are the treeline: %s (shot 05b, at %s)" % (trees, g.pos()[:2]))
report("East Tosa Reserve at its south edge (24, 77)", "EastTosaReserve", 13 * 6)
# 7a  across the join itself, on the strip east of the gatehouse: the screen is drawn again in the new tileset
ok = ES.walk_to(g, "EastTosaReserve", (41, 79))
at = through("DOWN", frames=30)
g.shot("11_strip_into_bura")
log(ok and at == ((25, 0), "BuraCity"), "down the strip into Bura: %s" % (at,))
report("Bura on the strip (25, 0), the gatehouse beside it", "BuraCity", 0)
at = through("UP", frames=30)
g.shot("12_strip_into_reserve")
log(at == ((41, 79), "EastTosaReserve"), "and up again into the Reserve: %s" % (at,))
report("East Tosa Reserve on the strip (41, 79)", "EastTosaReserve", 13 * 6)
# 7b  back through the gatehouse into Bura
ok = ES.walk_to(g, "EastTosaReserve", (36, 75))
at = through("DOWN", frames=30)
if at[1] == "EastTosaReserve":
    at = through("DOWN", frames=150)
log(at[1] == "BuraCity_EastTosaReserve_Gateway" and at[0] in ((4, 1), (4, 2)), "in at the back door: %s" % (at,))
ok = ES.walk_to(g, "BuraCity_EastTosaReserve_Gateway", (4, 8))
at = through("DOWN", frames=150)
if at[1] == "BuraCity_EastTosaReserve_Gateway":
    at = through("DOWN", frames=150)
g.wait(60)
at = where()
g.shot("06_into_bura")
log(at == ((20, 3), "BuraCity"), "out of the front door onto Bura's road: %s" % (at,))
report("Bura out of the front door", "BuraCity", 0)
# 7c  Bura's other neighbours as before
for folder, goal, d in (("Route309", (0, 16), "LEFT"), ("EastTosaReserve2", (39, 16), "RIGHT")):
    ok = ES.walk_to(g, "BuraCity", goal)
    g.step(d), g.step(d)
    g.wait(60)
    p = g.pos()
    g.shot("07_%s" % folder)
    log(ok and p[3] != ES.NUM["BuraCity"], "into %s at %s" % (folder, p))
    report(folder, folder, 0)
    for _ in range(3):
        g.step("RIGHT" if d == "LEFT" else "LEFT")
    g.wait(60)
report("back in Bura", "BuraCity", 0)

print("\n%d of %d passed" % (sum(ok for ok, _ in ES.RESULTS), len(ES.RESULTS)))
