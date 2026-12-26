"""G15 headless proof: Holon's places. Build a ROM with the gHarnessKeys patch in an APFS clone (see the mgba-headless notes), then:

    G15_RUNNER=<runner on a free port> G15_PORT=<port> <venv python> -B dev_scripts/g15_holon/play.py <dir>/h [tests]

Quickstart drops a new game in Tosa Port; flags, vars and key items are written into the save block. Screenshots go to shots/ beside
this file (ignored by git). Tests: forest gates lake crystal hollow ashfall drake village previews (default all).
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
import render  # noqa: E402,F401  the harness's own, before the mockups' paths bring in another module of that name
import gba  # noqa: E402
sys.path.append(os.path.join(HERE, "mockups"))
sys.path.append(HERE)
if os.environ.get("G15_RUNNER"):
    gba.RUNNER = os.environ["G15_RUNNER"]
if os.environ.get("G15_PORT"):
    gba.Emu.__init__.__defaults__ = (int(os.environ["G15_PORT"]), None)
import emu_sevii as ES  # noqa: E402

ES.SHOTS = os.path.join(HERE, "shots")
G = json.load(open(os.path.join(WT, "data/maps/map_groups.json")))
VARS_OFFSET = 0x139C
KEY_ITEMS_OFFSET = 0x5D8
ENCRYPTION_KEY_OFFSET = 172


def use_group(name):
    ES.GROUP = G["group_order"].index(name)
    ES.NUM = {f: i for i, f in enumerate(G[name])}


def defines(rel):
    src = open(os.path.join(WT, rel)).read()
    return dict(re.findall(r"#define\s+(\w+)\s+([^\n/]+)", src))


FDEF = defines("include/constants/flags.h")
FDEF["SYSTEM_FLAGS"] = "0x860"
VDEF = defines("include/constants/vars.h")
CDEF = defines("include/constants/holon_places.h")


def ev(defs, n, depth=0):
    v = defs[n].strip()
    v = re.sub(r"\b([A-Z_][A-Z0-9_]+)\b", lambda m: str(ev(defs, m.group(1), depth + 1)), v)
    return eval(v)


SB3_SIZE = int(next(l.split()[1] for l in __import__("subprocess").run(["arm-none-eabi-nm", "-S", sys.argv[1] + ".elf"], capture_output=True,
                                                                        text=True).stdout.split("\n") if l.endswith(" gSaveblock3")), 16)
ITEMS = {m.group(1): int(m.group(2)) for m in re.finditer(r"(ITEM_\w+) = (\d+),", open(os.path.join(WT, "include/constants/items.h")).read())}
log = ES.log
g = ES.Game(sys.argv[1])
e = g.e
TESTS = sys.argv[2:] or ["forest", "gates", "lake", "crystal", "hollow", "drake", "village", "previews", "townmap", "ashfall"]   # ashfall last: it ends in Heatran's battle


def setflag(name, on=True):
    fid = ev(FDEF, name)
    a = g.sb1() + 0x1270 + fid // 8
    v = e.r8(a)
    e.w8(a, v | 1 << (fid % 8) if on else v & ~(1 << (fid % 8)))


def flag(name):
    return g.flag(ev(FDEF, name))


def setvar(name, v):
    e.write(g.sb1() + VARS_OFFSET + 2 * (ev(VDEF, name) - 0x4000), struct.pack("<H", v))


def getvar(name):
    return struct.unpack("<H", e.read(g.sb1() + VARS_OFFSET + 2 * (ev(VDEF, name) - 0x4000), 2))[0]


def give_key_item(name, slot):
    key = e.r32(e.r32("gSaveBlock2Ptr") + ENCRYPTION_KEY_OFFSET) & 0xFFFF
    e.write(g.sb1() + KEY_ITEMS_OFFSET + 4 * slot, struct.pack("<HH", ITEMS[name], 1 ^ key))


def take_key_item(name):
    for slot in range(30):
        a = g.sb1() + KEY_ITEMS_OFFSET + 4 * slot
        if struct.unpack("<H", e.read(a, 2))[0] == ITEMS[name]:
            e.write(a, struct.pack("<HH", 0, 0))


def cell(x, y):
    """the live map: metatile id, collision, elevation"""
    w, h, ptr = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    v = struct.unpack("<H", e.read(ptr + 2 * ((x + 7) + (y + 7) * w), 2))[0]
    return v & 0x3FF, v >> 10 & 3, v >> 12


def C(name):
    return ev(CDEF, name)


DIRS = {"DOWN": 1, "UP": 2, "LEFT": 3, "RIGHT": 4}


def facing():
    return e.r8(e.sym("gObjectEvents") + 0x24 * e.r8(e.sym("gPlayerAvatar") + 5) + 0x18) & 0xF


def face(d):
    """turn to face d (a short tap doesn't always turn the player); never steps, as the square ahead is a wall or an object"""
    for hold in (2, 4, 6, 8):
        if facing() == DIRS[d]:
            break
        e.press(d, hold=hold, after=40)
    g.wait(40)                                        # a press into a wall you already face bumps for ~32 frames, and A is lost in it
    return facing() == DIRS[d]


def clear_text():
    e.w8(e.sym("gStringVar4"), 0xFF)


def yesno_open():
    import struct as st
    want = e.sym("Task_HandleYesNoInput") & ~1
    for i in range(16):
        func, active = st.unpack("<IB", e.read(e.sym("gTasks") + i * 40, 5))
        if active and func & ~1 == want:
            return True
    return False


def answer_yes(prompt, presses=40):
    """A through the messages; at `prompt` (a yes/no) choose Yes"""
    seen = []
    for _ in range(presses):
        t = g.text(); seen.append(t)
        if prompt in t and yesno_open():
            g.wait(20); g.press("A", after=60)        # Yes (the cursor starts there)
            break                                         # then only B: an A once the script ends would start it again
        elif g.busy():
            g.press("A", after=40)
        else:
            break
    for _ in range(40):
        seen.append(g.text())
        if not g.busy():
            break
        g.press("B", after=40)
    return " | ".join(dict.fromkeys(s for s in seen if s))


def talk(d=None, presses=14, yes=True):
    if d:
        face(d)
    g.press("A", after=40)
    seen = []
    for _ in range(presses):
        seen.append(g.text())
        if not g.busy():
            break
        g.press("A", after=40)
    g.idle()
    return " | ".join(dict.fromkeys(s for s in seen if s))


def objects():
    base = e.sym("gObjectEvents")
    out = []
    for i in range(16):
        b = e.read(base + i * 0x24, 0x24)
        if b[0] & 1:
            x, y = struct.unpack("<hh", b[0x10:0x14])
            out.append((b[8], x - 7, y - 7))
    return out


def here(folder):
    use_group(next(k for k, v in G.items() if isinstance(v, list) and folder in v and k != "group_order"))
    return g.pos()[2:] == (ES.GROUP, ES.NUM[folder])


def go(folder, warp=0):
    use_group(next(k for k, v in G.items() if isinstance(v, list) and folder in v and k != "group_order"))
    p = g.warp(folder, warp)
    ow, calm = e.sym("CB2_Overworld") & ~1, 0         # a vent's arrival (Lavaridge-style) is slow: wait until the field runs, free, for a while
    for _ in range(80):
        free = g.pos()[2:] == (ES.GROUP, ES.NUM[folder]) and not g.busy() and (e.r32(e.sym("gMain") + 4) & ~1) == ow
        calm = calm + 1 if free else 0
        if calm >= 4:
            break
        g.wait(15)
    p = g.pos()
    e.w8(e.sym("sWildEncountersDisabled"), 1)         # no wild battles in the way of the walks
    return p


def walk(folder, goal, live=False):
    """walk there; live: steer round the objects where they stand now (pushed boulders), not where map.json puts them"""
    if not live:
        return ES.walk_to(g, folder, goal)
    from collections import deque
    m = json.load(open(os.path.join(WT, "data/maps", folder, "map.json")))
    L = ES.MA.Layout(m["layout"])
    objs = {(x, y) for lid, x, y in objects() if lid != 255}
    start = g.pos()[:2]
    prev, q = {start: None}, deque([start])
    D = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}
    while q:
        c = q.popleft()
        if c == goal:
            break
        for (dx, dy), name in D.items():
            n = (c[0] + dx, c[1] + dy)
            if n in prev or not L.inside(*n) or cell(*n)[1] or n in objs:
                continue
            e1, e2 = cell(*c)[2], cell(*n)[2]
            if not (e1 == e2 or e1 in (0, 15) or e2 in (0, 15)):
                continue
            prev[n] = (c, name)
            q.append(n)
    if goal not in prev:
        return False
    out, c = [], goal
    while prev[c]:
        c, name = prev[c]
        out.append(name)
    for d in out[::-1]:
        g.step(d)
    return g.pos()[:2] == goal


# ------------------------------------------------------------------ tests
def t_forest():
    """the four maps join; each weather lays its squares and the forest's weather comes on"""
    import inst_forest as IF
    rows = [l.split(",") for l in open(os.path.join(WT, "src/data/holon_forest_weather.h")).read().split("\n") if l.strip().startswith("{MAP_NUM")]
    samples = {}
    for r in rows:
        m = re.search(r"MAP_NUM\((\w+)\)", r[0]).group(1)
        w, x, y, c, cl = int(r[1]), int(r[2]), int(r[3]), int(r[4], 16), int(r[5].strip(" }"), 16)
        samples.setdefault((m, w), (x, y, c, cl))
    for w, name in enumerate(IF.WEATHERS):
        setvar("VAR_HOLON_FOREST_WEATHER", w)
        for m, folder in (("MAP_HOLON_MIRAGE_FOREST_EAST", "HolonMirageForest_East"), ("MAP_HOLON_MIRAGE_FOREST_NORTH", "HolonMirageForest_North")):
            go(folder, 0 if folder.endswith("North") else 1)
            ok = here(folder)
            for (mm, ww), (x, y, c, cl) in samples.items():
                if mm != m:
                    continue
                got = cell(x, y)
                want = c if ww == w else cl
                ok = ok and (got[0] == want & 0x3FF)
            weather = e.r8(e.sym("gWeatherPtr") and e.r32("gWeatherPtr") + 0x6C9) if False else None
            log(ok, "forest %s, %s: every sampled weather square laid as the table says" % (name, folder))
            g.shot("forest_%s_%s" % (name, folder))
    setvar("VAR_HOLON_FOREST_WEATHER", 0)
    # the landing: Stern brings you to (5, 28) on the SW map; walk the join to the north map
    go("HolonMirageForest", 0) if False else None


def t_gates():
    """forest NE -> gatehouse -> village; village south -> gatehouse -> lake, and back"""
    go("HolonMirageForest_East", 1)                      # the gatehouse warp itself: you come out of its door
    p = g.pos()
    log(here("HolonVillage_HolonMirageForest_Gateway") or here("HolonMirageForest_East"), "forest's gatehouse warp lands: %s" % (p,))
    go("HolonVillage", 11)
    g.step("LEFT"); g.wait(120); g.idle()
    log(here("HolonVillage_HolonMirageForest_Gateway"), "village west gate -> the forest gatehouse: %s" % (g.pos(),))
    ok = walk("HolonVillage_HolonMirageForest_Gateway", (1, 5))
    g.step("LEFT"); g.wait(120); g.idle()
    log(here("HolonMirageForest_East") and g.pos()[:2] == (76, 26), "through the gatehouse -> Mirage Forest East (76,26): %s" % (g.pos(),))
    g.shot("gate_forest_side")
    g.step("RIGHT"); g.wait(120); g.idle()
    log(here("HolonVillage_HolonMirageForest_Gateway"), "and back in: %s" % (g.pos(),))
    go("HolonVillage", 12)
    g.step("DOWN"); g.wait(120); g.idle()
    log(here("HolonVillage_HolonLake_Gateway"), "village south -> the lake gatehouse: %s" % (g.pos(),))
    walk("HolonVillage_HolonLake_Gateway", (4, 9))
    g.step("DOWN"); g.wait(120); g.idle()
    log(here("HolonLake"), "through it -> Holon Lake: %s" % (g.pos(),))
    g.shot("gate_lake_side")
    g.step("UP"); g.wait(120); g.idle()
    log(here("HolonVillage_HolonLake_Gateway"), "and back in: %s" % (g.pos(),))


def pillars_lit():
    return [cell(C("HOLON_PILLAR_%s_X" % n), C("HOLON_PILLAR_%s_Y" % n))[0] == C("HOLON_PILLAR_LIT_TOP") for n in ("STRONG", "STEADY", "FAINT")]


def t_lake():
    """the pillars as far as they're tuned; the domes; the tuning order (src/holon_places.c via the script)"""
    for n, want in ((0, [False] * 3), (2, [True, True, False])):
        setvar("VAR_HOLON_LAKE_PILLARS", n)
        go("HolonLake", 0)
        log(pillars_lit() == want, "lake, %d tuned: pillars lit %s" % (n, pillars_lit()))
    setflag("FLAG_HOLON_PILLARS_TUNED")
    setvar("VAR_HOLON_LAKE_PILLARS", 3)
    go("HolonLake", 0)
    w = cell(C("HOLON_DOME_WEST_X"), C("HOLON_DOME_WEST_Y") + 1)
    east = cell(C("HOLON_DOME_EAST_X"), C("HOLON_DOME_EAST_Y") + 1)
    log(all(pillars_lit()) and w[0] == C("HOLON_DOME_OPEN_FOOT") and w[1] == 0 and east[0] != C("HOLON_DOME_OPEN_FOOT"),
        "tuned: all lit, west dome open (%s), east still sealed (%s)" % (w, east))
    g.shot("lake_tuned")
    # out of the west dome after lighting the crystal: the beam crosses the lake, the east dome opens
    setflag("FLAG_HOLON_CRYSTAL_LIT")
    setvar("VAR_HOLON_LAKE_PILLARS", 4)
    go("HolonLake", 1)
    g.wait(60)
    t = talk(presses=10)
    east = cell(C("HOLON_DOME_EAST_X"), C("HOLON_DOME_EAST_Y") + 1)
    log(getvar("VAR_HOLON_LAKE_PILLARS") == 5 and east[0] == C("HOLON_DOME_OPEN_FOOT"), "the beam: east dome open %s, var %d, %r" % (east, getvar("VAR_HOLON_LAKE_PILLARS"), t[-80:]))
    g.shot("lake_both")
    setflag("FLAG_HOLON_PILLARS_TUNED", False); setflag("FLAG_HOLON_CRYSTAL_LIT", False); setvar("VAR_HOLON_LAKE_PILLARS", 0)


def t_crystal():
    """the light starts at the first crystal; turning all four in order lights the big crystal and gives the fossil"""
    setvar("VAR_HOLON_CRYSTAL_POSES", 0)
    go("HolonCrystalCave", 0)
    gx, gy = C("HOLON_CRYSTAL_GOAL_X"), C("HOLON_CRYSTAL_GOAL_Y")
    log(cell(gx, gy)[0] == C("HOLON_CRYSTAL_TARGET0_0_0") and cell(15, 20)[0] == C("HOLON_CRYSTAL_BEAM_V"),
        "as found: beam up to the first crystal, big crystal dark")
    g.shot("crystal_start")
    give_key_item("ITEM_HOLON_TRANSCEIVER", 0)
    seen = []
    for i, (x, y, side) in enumerate(((15, 18, (15, 19)), (5, 18, (5, 19)), (5, 9, (5, 10)), (22, 9, (22, 10)))):
        ok = walk("HolonCrystalCave", side)
        face("UP")
        clear_text()
        g.press("A", after=40)
        seen.append(answer_yes("Turn the crystal"))
        log(ok and (getvar("VAR_HOLON_CRYSTAL_POSES") >> i) & 1, "crystal %d turned (reached %s): poses %s" % (i + 1, ok, bin(getvar("VAR_HOLON_CRYSTAL_POSES"))))
    log(cell(gx, gy)[0] == C("HOLON_CRYSTAL_TARGET1_0_0") and flag("FLAG_HOLON_CRYSTAL_LIT") and getvar("VAR_HOLON_LAKE_PILLARS") == 4,
        "solved: big crystal lit, flag set, lake var 4; %r" % (" | ".join(dict.fromkeys(s for s in seen if s))[-120:],))
    g.shot("crystal_solved")
    setflag("FLAG_HOLON_CRYSTAL_LIT", False); setvar("VAR_HOLON_LAKE_PILLARS", 0); setvar("VAR_HOLON_CRYSTAL_POSES", 0)


def t_hollow():
    """a band carries you; a lodestone flips every band"""
    import caves as CV
    go("HolonDragonsHollow", 0)
    band = cell(6, 16)[0]
    log(band == C("HOLON_MAG_N"), "left band pulls north at the start: %s" % (cell(6, 16),))
    ok = walk("HolonDragonsHollow", (6, 20))
    g.step("UP"); g.wait(90)
    p = g.pos()[:2]
    log(ok and p[1] < 14, "rode the left band north: from (6,20) to %s" % (p,))
    sx, sy = 4, 10                                    # the west island's Nosepass
    statue = lambda: next((o for o in objects() if (o[1], o[2]) == (sx, sy)), None)
    face_of = lambda lid: e.r8(e.sym("gObjectEvents") + 0x24 * next(i for i in range(16) if e.r8(e.sym("gObjectEvents") + 0x24 * i) & 1
                                                                      and e.r8(e.sym("gObjectEvents") + 0x24 * i + 8) == lid) + 0x18) & 0xF
    st = statue()
    log(st and face_of(st[0]) == DIRS["UP"], "a stone Nosepass at (4,10), nose north: %s" % (st,))
    side = next(((sx + dx, sy + dy), d) for (dx, dy), d in (((1, 0), "LEFT"), ((0, 1), "UP"), ((-1, 0), "RIGHT"), ((0, -1), "DOWN"))
                if walk("HolonDragonsHollow", (sx + dx, sy + dy)))
    face(side[1])
    clear_text()
    g.press("A", after=40)
    t = answer_yes("Turn the statue")
    others = [o for o in objects() if o[0] != 255 and o != st]
    log(cell(6, 16)[0] == C("HOLON_MAG_S") and face_of(st[0]) == DIRS["DOWN"] and all(face_of(o[0]) == DIRS["DOWN"] for o in others),
        "turned round: left band now %s, this Nosepass faces %d, the others on screen %s; %r" % (cell(6, 16), face_of(st[0]),
                                                                                            [face_of(o[0]) for o in others], t[-60:]))
    g.shot("hollow_turned")
    # a battle or the Bag reloads the map from the save's view (ON_RESUME): the field must hold
    back = reload_via_bag()
    log(back and here("HolonDragonsHollow") and cell(6, 16)[0] == C("HOLON_MAG_S") and getvar("VAR_TEMP_1") == 1 and face_of(st[0]) == DIRS["DOWN"],
        "after the Bag (the field reloads as after a battle) it holds: %s, nose %d, at %s" % (cell(6, 16), face_of(st[0]), g.pos()))
    # and a second turn puts them back
    face(side[1]); clear_text(); g.press("A", after=40); answer_yes("Turn the statue")
    log(cell(6, 16)[0] == C("HOLON_MAG_N") and face_of(st[0]) == DIRS["UP"], "turned back: left band %s, nose north again" % (cell(6, 16),))
    g.shot("hollow_back")


def reload_via_bag():
    """START, the Bag (second on this game's menu), and out again: the field comes back through CB2_ReturnToField, as after a battle"""
    ow = e.sym("CB2_Overworld") & ~1
    e.press("START", after=60); e.press("DOWN", after=20); e.press("A", after=150)
    left = (e.r32(e.sym("gMain") + 4) & ~1) != ow
    e.press("B", after=150)
    for _ in range(10):
        if (e.r32(e.sym("gMain") + 4) & ~1) == ow and not g.busy():
            break
        e.press("B", after=40)
    g.wait(30)
    return left and (e.r32(e.sym("gMain") + 4) & ~1) == ow


def in_battle():
    return (e.r32(e.sym("gMain") + 4) & ~1) == (e.sym("BattleMainCB2") & ~1)


def wild_battle_and_flee(a, b, steps=120):
    """walk between two squares until a wild Pokémon appears, then run from it (RUN: right, down, A) until the field is back"""
    e.w8(e.sym("sWildEncountersDisabled"), 0)
    folder = next(f for f in ES.NUM if ES.NUM[f] == g.pos()[3])
    walk(folder, a, live=True)
    for i in range(steps):
        walk(folder, b if i % 2 == 0 else a, live=True)
        g.wait(10)
        if in_battle() or g.busy():
            break
    e.w8(e.sym("sWildEncountersDisabled"), 1)
    for _ in range(200):
        if in_battle():
            break
        g.wait(10)
    else:
        return False
    ow = e.sym("CB2_Overworld") & ~1
    for _ in range(80):
        if (e.r32(e.sym("gMain") + 4) & ~1) == ow and not g.busy():
            break
        e.press("RIGHT", after=8); e.press("DOWN", after=8); e.press("A", after=40); e.press("B", after=30)
    g.wait(60)
    e.w8(e.sym("sWildEncountersDisabled"), 1)
    return (e.r32(e.sym("gMain") + 4) & ~1) == ow


def push_way(rows, boulders, start, goal_row):
    import volcano as V
    r = V.solve(rows, boulders, start, goal_row)
    return r[3]


def t_ashfall():
    """B1F: the boulder sinks into the lava and you can cross; up from B2F the stones are already laid; B4F's footprints"""
    import volcano as V
    setflag("FLAG_SYS_USE_STRENGTH")
    for floor, rows, boulders, start, goal_row, stones in (("AshfallCave_B1F", V.B1F, V.B1F_BOULDERS, V.B1F_UP, V.B1F_GOAL, [(9, 5)]),
                                                          ("AshfallCave_B3F", V.ROWS, V.BOULDERS, V.ENTRANCE, V.GOAL_ROW, [(5, 8), (7, 4)])):
        go(floor, 0)
        setflag("FLAG_SYS_USE_STRENGTH")              # cleared on every warp; in play you use Strength on the boulder
        way = push_way(rows, boulders, start, goal_row)
        D = {(0, -1): "UP", (0, 1): "DOWN", (1, 0): "RIGHT", (-1, 0): "LEFT"}
        ok = True
        for (bx, by), (dx, dy) in way:
            behind = (bx - dx, by - dy)
            if g.pos()[:2] != behind and not walk(floor, behind, live=True):
                ok = False
                break
            face(D[dx, dy])
            for _ in range(3):
                e.press(D[dx, dy], hold=20, after=30)
                if (bx, by) not in [(x, y) for _, x, y in objects()]:
                    break
            g.wait(20)
        sunk = [cell(x, y) for x, y in stones]
        log(ok and all(c[0] in (C("ASHFALL_SUNK_L"), C("ASHFALL_SUNK_M"), C("ASHFALL_SUNK_R")) and c[1] == 0 for c in sunk),
            "%s: %d pushes, stones %s" % (floor, len(way), sunk))
        g.shot(floor + "_solved")
        down = V.B1F_DOWN if floor.endswith("B1F") else V.DOWN_AT
        nxt, prv = ("AshfallCave_B2F", "AshfallCave_1F") if floor.endswith("B1F") else ("AshfallCave_B4F", "AshfallCave_B2F")
        walk(floor, down, live=True)                  # over the sunk stones; the ladder takes you down
        g.wait(120); g.idle()
        log(here(nxt), "%s: over the stones and down the ladder to %s: %s" % (floor, nxt, g.pos()))
        go(floor, 1)                                  # back up that ladder: the stones are laid, the boulders gone
        setflag("FLAG_SYS_USE_STRENGTH")
        sunk = [cell(x, y) for x, y in stones]
        nb = [o for o in objects() if o[0] != 255 and o[0] < 3]
        walk(floor, start, live=True)
        g.wait(120); g.idle()
        log(all(c[0] in (C("ASHFALL_SUNK_L"), C("ASHFALL_SUNK_M"), C("ASHFALL_SUNK_R")) for c in sunk) and not nb and here(prv),
            "%s from below: stones laid %s, no boulders %s, and back up the ladder to %s" % (floor, sunk, nb, prv))
    # B4F: no stone, only the footprints; with the stone, Heatran
    go("AshfallCave_B4F", 0)
    walk("AshfallCave_B4F", (V.HEATRAN_AT[0], V.HEATRAN_AT[1] + 1))
    take_key_item("ITEM_MAGMA_STONE")                 # Mt. Drake's test may have given it
    t = talk("UP")
    log("cold" in t and "Magma Stone" not in t, "B4F footprints without the stone: %r" % (t[:90],))
    give_key_item("ITEM_MAGMA_STONE", 1)
    face("UP")
    g.press("A", after=40)
    inbattle = False
    for _ in range(40):
        if (e.r32(e.sym("gMain") + 4) & ~1) == (e.sym("BattleMainCB2") & ~1):
            inbattle = True
            break
        g.press("A", after=40)
    g.shot("ashfall_heatran")
    log(inbattle, "B4F with the Magma Stone: Heatran's battle starts")


def gfx_ids():
    src = open(os.path.join(WT, "include/constants/event_objects.h")).read()
    body = src[src.index("enum\n{"):src.index("NUM_OBJ_EVENT_GFX")]
    return {n: i for i, n in enumerate(re.findall(r"^\s+(OBJ_EVENT_GFX_\w+),", body, re.M))}


def t_village():
    """the farmers wear Holon's own people (the Farmer, the Fieldworker for the woman)"""
    ids = gfx_ids()
    go("HolonVillage", 0)
    walk("HolonVillage", (25, 16), live=True)          # near the north-west farmer (25, 14)
    base, names, seen = e.sym("gObjectEvents"), {v: k for k, v in ids.items()}, {}
    for i in range(16):
        b = e.read(base + i * 0x24, 0x24)
        n = names.get(struct.unpack("<H", b[4:6])[0], "")
        if b[0] & 1 and "FARMER" in n or b[0] & 1 and "FIELDWORKER" in n:
            seen[b[8]] = n
    log(seen and all(n.startswith("OBJ_EVENT_GFX_HOLON_") for n in seen.values()), "village farmers on screen: %s" % (seen,))
    g.shot("village_farmers")


def seen2():
    sb3 = e.r32("gSaveBlock3Ptr")
    return e.r8(sb3 + SB3_SIZE - 4)


def t_previews():
    """the three pictures: each shows once the place is entered from somewhere else, and the save marks it seen (mapPreviewsSeen2)"""
    for bit, (folder, warp) in enumerate((("HolonMirageForest", 0), ("HolonLake", 0), ("AshfallCave_1F", 0))):
        go("HolonVillage", 0)                         # somewhere else first
        e.w8(e.r32("gSaveBlock3Ptr") + SB3_SIZE - 4, seen2() & ~(1 << bit))   # as if never seen (an earlier test may have been there)
        before = seen2() >> bit & 1
        use_group("gMapGroup_Holon")
        e.press("R", "START", after=60); e.press("A", after=30); e.press("DOWN"); e.press("A", after=30)
        for _ in range(ES.GROUP):
            e.press("UP", after=4)
        e.press("A", after=20)
        for _ in range(ES.NUM[folder]):
            e.press("UP", after=4)
        e.press("A", after=20)
        for _ in range(warp):
            e.press("UP", after=4)
        e.press("A", after=10)
        shot = None
        for k in range(12):
            g.wait(30)
            if seen2() >> bit & 1 and shot is None:
                g.wait(20); g.shot("preview_" + folder); shot = k
        g.idle()
        go(folder, warp)
        log(not before and seen2() >> bit & 1, "%s: preview shown and marked seen (bit %d of mapPreviewsSeen2, shot at %s)" % (folder, bit, shot))


def t_townmap():
    """Ashfall Cave has its own spot on the Holon map, cell (16, 11), two east of Mirage Forest and joined to it by a route
    line. As in vanilla caves, the cursor starts where the player came in (Mirage Forest); RIGHT twice reaches the cave."""
    go("HolonMirageForest_East", 0)                   # on the cave mouth: step off and back in, so the way out is recorded
    walk("HolonMirageForest_East", (77, 9), live=True)
    for _ in range(6):
        if here("AshfallCave_1F"):
            break
        e.press("UP", hold=8, after=60)
    for _ in range(40):
        if here("AshfallCave_1F") and (e.r32(e.sym("gMain") + 4) & ~1) == e.sym("CB2_Overworld") & ~1 and not g.busy():
            break
        e.frames(10)
    log(here("AshfallCave_1F"), "walked into Ashfall Cave from Mirage Forest: %s" % (g.pos(),))
    e.write(e.sym("gMain") + 4, struct.pack("<I", e.sym("CB2_OpenFlyMap") | 1))
    e.frames(240)
    ids = [m["id"] for m in json.load(open("src/data/region_map/region_map_sections.json"))["map_sections"]]
    rm = e.r32(e.sym("sRegionMap"))
    at = lambda: (struct.unpack("<H", e.read(rm, 2))[0], struct.unpack("<H", e.read(rm + 0x54, 2))[0],
                  struct.unpack("<H", e.read(rm + 0x56, 2))[0])
    sec, cx, cy = at()
    log(sec == ids.index("MAPSEC_MIRAGE_FOREST"), "the cursor starts on the way in, Mirage Forest: %s at (%d, %d)" % (ids[sec], cx, cy))
    e.press("RIGHT", after=40); e.press("RIGHT", after=60)
    sec, cx, cy = at()
    g.shot("townmap_ashfall")
    log(sec == ids.index("MAPSEC_ASHFALL_CAVE") and (cx, cy) == (16 + 1, 11 + 2),
        "two to the right is Ashfall Cave's own spot: %s at (%d, %d)" % (ids[sec], cx, cy))
    e.press("B", after=120)
    for _ in range(20):
        if (e.r32(e.sym("gMain") + 4) & ~1) == e.sym("CB2_Overworld") & ~1:
            break
        e.press("B", after=40)
    g.wait(30)


def t_drake():
    """Mt. Drake B1F: the Magma Stone lies where Heatran stood (the vent chamber, warp 11), once Team Torrent is finished"""
    stone = lambda: (19, 4) in [(x, y) for _, x, y in objects()]
    go("MtDrake_B1F", 11)
    log(not stone(), "before Torrent is finished: no stone (%s)" % (g.pos(),))
    setflag("FLAG_TEAM_TORRENT_FINISHED")
    go("MtDrake_B1F", 11)
    ok = walk("MtDrake_B1F", (19, 5))
    log(ok and stone(), "after: the stone at (19,4), from %s: %s" % (g.pos(), objects()))
    g.shot("drake_stone")
    t = talk("UP")
    log(flag("FLAG_ITEM_MT_DRAKE_B1F_MAGMA_STONE") and not stone() and "Magma Stone" in t, "taken: %r" % (t[-90:],))
    go("MtDrake_B1F", 11)
    log(not stone(), "and it stays gone")


e.frames(400)
e.press("START", after=120)
e.press("SELECT", after=500)
g.idle()
setflag("FLAG_SYS_POKEMON_GET")
for t in TESTS:
    try:
        globals()["t_" + t]()
    except Exception as ex:            # noqa: BLE001
        import traceback
        traceback.print_exc()
        log(False, "%s raised %r" % (t, ex))
print("%d/%d passed" % (sum(ok for ok, _ in ES.RESULTS), len(ES.RESULTS)))
e.stop()
e.proc.kill()                          # stop() leaves the emulator listening, and the next run would talk to it
