"""G18 headless proof: the Hidden Grotto, the Faraway Forest's gathering, a wrong pick, Mew's battle, and after the catch.

    G18_RUNNER=<runner on a free port> G18_PORT=<port> <venv python> -B dev_scripts/g18_mew/play.py <dir>/h

Build the ROM with dev_scripts/mgba_headless/harness_build.sh in an APFS clone first (see the mgba-headless notes). Quickstart drops a
new game in Tosa Port; flags and vars are written into the save block. Screenshots go to shots/ beside this file (ignored by git).
"""
import json
import os
import re
import struct
import sys
from collections import deque

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "voyages", "sevii"))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "mgba_headless"))
import render  # noqa: E402,F401
import gba  # noqa: E402
if os.environ.get("G18_RUNNER"):
    gba.RUNNER = os.environ["G18_RUNNER"]
if os.environ.get("G18_PORT"):
    gba.Emu.__init__.__defaults__ = (int(os.environ["G18_PORT"]), None)
import emu_sevii as ES  # noqa: E402

ES.SHOTS = os.path.join(HERE, "shots")
ES.CHARS.update({0xF0: ":", 0x3E: "δ", 0xB0: "\u2026"})                         # the shared decoder lacks these
G = json.load(open(os.path.join(WT, "data/maps/map_groups.json")))
VARS_OFFSET = 0x139C
SPOTS = {(5, 33), (7, 16), (13, 6), (22, 11), (27, 4), (39, 23), (37, 9), (36, 35), (12, 36)}
GATHER = {(22, 30), (19, 27), (26, 27), (20, 30), (25, 30), (18, 29), (27, 29), (23, 25)}
MEW = 8                                                        # LOCALID_FARAWAY_MEW (the eighth object)
MEW_GFX = (1 << 14) + 151                                      # OBJ_EVENT_GFX_SPECIES(MEW)
FF, NE = "HolonFarawayForest", "HolonMirageForest_East"


def defines(rel):
    return dict(re.findall(r"#define\s+(\w+)\s+([^\n/]+)", open(os.path.join(WT, rel)).read()))


FDEF = defines("include/constants/flags.h")
FDEF["SYSTEM_FLAGS"] = "0x860"
VDEF = defines("include/constants/vars.h")


def ev(defs, n):
    v = re.sub(r"\b([A-Z_][A-Z0-9_]+)\b", lambda m: str(ev(defs, m.group(1))), defs[n].strip())
    return eval(v)


log = ES.log
g = ES.Game(sys.argv[1])
e = g.e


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


def use_group(name):
    ES.GROUP = G["group_order"].index(name)
    ES.NUM = {f: i for i, f in enumerate(G[name])}


use_group("gMapGroup_Holon")


def here(folder):
    return g.pos()[2:] == (ES.GROUP, ES.NUM[folder])


def cell(x, y):
    w, h, ptr = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    v = struct.unpack("<H", e.read(ptr + 2 * ((x + 7) + (y + 7) * w), 2))[0]
    return v & 0x3FF, v >> 10 & 3, v >> 12


def objects():
    """(localId, x, y, graphicsId) of the active objects, the player and follower left out"""
    base = e.sym("gObjectEvents")
    out = []
    for i in range(16):
        b = e.read(base + i * 0x24, 0x24)
        if b[0] & 1 and b[8] < 0xF0:
            x, y = struct.unpack("<hh", b[0x10:0x14])
            out.append((b[8], x - 7, y - 7, struct.unpack("<H", b[4:6])[0]))
    return out


def placed():
    """{localId: (x, y)} from the saved object templates (live objects only spawn near the camera); hidden ones left out"""
    raw = e.read(g.sb1() + 0xC70, 0x18 * 8)
    out = {}
    for i in range(8):
        lid = raw[i * 0x18]
        x, y = struct.unpack("<hh", raw[i * 0x18 + 4:i * 0x18 + 8])
        if not flag("FLAG_TEMP_%d" % lid):
            out[lid] = (x, y)
    return out


def near(a, b):
    return abs(a[0] - b[0]) + abs(a[1] - b[1]) <= 1


def find(lid):
    """walk until the object is live (spawned by the camera) and return (x, y)"""
    o = [o for o in objects() if o[0] == lid]
    if o:
        return o[0][1:3]
    t = placed()[lid]
    for dx, dy in ((0, 2), (0, -2), (2, 0), (-2, 0), (0, 3), (3, 0), (-3, 0), (0, -3)):
        if not cell(t[0] + dx, t[1] + dy)[1] and walk((t[0] + dx, t[1] + dy)):
            break
    g.wait(20)
    o = [o for o in objects() if o[0] == lid]
    return o[0][1:3] if o else None


DIRS = {"DOWN": 1, "UP": 2, "LEFT": 3, "RIGHT": 4}


def facing():
    return e.r8(e.sym("gObjectEvents") + 0x24 * e.r8(e.sym("gPlayerAvatar") + 5) + 0x18) & 0xF


def face(d):
    for hold in (2, 4, 6, 8):
        if facing() == DIRS[d]:
            break
        e.press(d, hold=hold, after=40)
    g.wait(40)
    return facing() == DIRS[d]


def settle(n=80):
    ow, calm = e.sym("CB2_Overworld") & ~1, 0
    for _ in range(n):
        free = not g.busy() and (e.r32(e.sym("gMain") + 4) & ~1) == ow
        calm = calm + 1 if free else 0
        if calm >= 4:
            return True
        g.wait(15)
    return False


def walk(goal, avoid=()):
    """walk on the live map round the live objects"""
    objs = {(x, y) for _, x, y, _ in objects()} | set(avoid)
    start = g.pos()[:2]
    prev, q = {start: None}, deque([start])
    D = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}
    w, h, _ = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    while q:
        c = q.popleft()
        if c == goal:
            break
        for (dx, dy), name in D.items():
            n = (c[0] + dx, c[1] + dy)
            if n in prev or not (0 <= n[0] < w - 15 and 0 <= n[1] < h - 14) or cell(*n)[1] or n in objs:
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


def texts(presses=16, key="A"):
    seen = []
    for _ in range(presses):
        seen.append(g.text())
        if not g.busy():
            break
        g.press(key, after=40)
    return " | ".join(dict.fromkeys(s for s in seen if s))


def yesno_open():
    want = e.sym("Task_HandleYesNoInput") & ~1
    for i in range(16):
        func, active = struct.unpack("<IB", e.read(e.sym("gTasks") + i * 40, 5))
        if active and func & ~1 == want:
            return True
    return False


def next_to(target):
    """walk beside an object and face it"""
    tx, ty = target
    for dx, dy, d in ((0, 1, "UP"), (0, -1, "DOWN"), (1, 0, "LEFT"), (-1, 0, "RIGHT")):
        if not cell(tx + dx, ty + dy)[1] and walk((tx + dx, ty + dy)):
            face(d)
            return True
    return False


def in_battle():
    return (e.r32(e.sym("gMain") + 4) & ~1) == (e.sym("BattleMainCB2") & ~1)


# ------------------------------------------------------------------ the run
e.frames(400); e.press("START", after=120); e.press("SELECT", after=400)    # quickstart: a new game in Tosa Port
g.idle()
settle()
e.w8(e.sym("sWildEncountersDisabled"), 1)

# into the forest by the debug menu (it has no warps: you land in its middle), the gathering held off for the first checks
g.warp(FF, 0)
settle()
log(here(FF), "debug warp into the Faraway Forest: %s" % (g.pos(),))
setvar("VAR_TEMP_1", 1)                                         # the gathering held off: walk down beside them, then out
walk((22, 33)); g.wait(30)
objs = objects()
log(sorted(placed().values()) == sorted(GATHER), "eight round the rock at the gathering: %s" % placed())
mew = [o for o in objs if o[0] == MEW]
log(mew and mew[0][3] == MEW_GFX, "Mew looks like Mew: gfx %s" % (mew,))
g.shot("ff_gathering")
ok = walk((22, 38))
g.step("DOWN"); g.wait(140); settle()
log(here(NE) and g.pos()[:2] == (22, 1), "the way out at the bottom -> Mirage Forest East (22,1): %s" % (g.pos(),))
g.shot("ne_after_exit")
g.step("DOWN"); g.step("DOWN"); face("UP"); g.wait(20)
g.shot("grotto_seam")                                            # the two-step shadow between the trees, and the Power Tree

# the grotto: shut until Faba is beaten, then the question, NO, and YES
setflag("FLAG_HOLON_FABA_DEFEATED", False)
face("UP")
g.press("A", after=60)
log(not g.busy(), "grotto before Faba: A at the seam does nothing (busy=%s)" % g.busy())
setflag("FLAG_HOLON_FABA_DEFEATED")
for x in (22, 23):
    walk((x, 1)); face("UP")
    g.press("A", after=40)
    seen = []
    for _ in range(12):
        seen.append(g.text())
        if yesno_open():
            break
        g.press("A", after=40)
    t = " | ".join(dict.fromkeys(s for s in seen if s))
    log("pathway between the two trees\u2026" in t and yesno_open(), "grotto at (%d,0): %r, YES/NO open" % (x, t[:80]))
    if x == 22:
        g.shot("grotto_question")
        g.wait(30)
        for _ in range(4):                                   # B picks NO
            g.press("B", after=40)
            if not yesno_open():
                break
        settle()
        log(here(NE) and not g.busy(), "NO: still in Mirage Forest at %s (yes/no open %s)" % (g.pos(), yesno_open()))
g.wait(20)
g.press("A", after=40)                                          # YES (the cursor starts there)
g.wait(160); settle()
log(here(FF) and g.pos()[:2] == (22, 38) and facing() == DIRS["UP"], "YES: through to the Faraway Forest at (22,38) facing north: %s, facing %d"
    % (g.pos(), facing()))
g.shot("ff_arrival")


def through_grotto():
    walk((22, 1)); face("UP")
    g.press("A", after=40)
    for _ in range(12):
        if yesno_open():
            break
        g.press("A", after=40)
    g.wait(20); g.press("A", after=40); g.wait(160); settle()


# after a catch (the flag set by hand): no Mew, no gathering scene, the seven calm round the rock
setflag("FLAG_CAUGHT_MEW")
walk((22, 38)); g.step("DOWN"); g.wait(140); settle()
through_grotto()
walk((22, 33)); g.wait(30)
objs = objects()
log(here(FF) and len(placed()) == 7 and MEW not in placed() and set(placed().values()) <= GATHER,
    "after the catch: seven round the rock, no Mew: %s" % placed())
log(not g.busy(), "after the catch: no gathering scene at the trigger")
one = sorted(objs, key=lambda o: o[2])[-1]
next_to((one[1], one[2])); g.press("A", after=40); t = texts(10)
log("looks at you calmly" in t, "after the catch, talking to one: %r" % t[:60])
setflag("FLAG_CAUGHT_MEW", False)
walk((22, 38)); g.step("DOWN"); g.wait(140); settle()
through_grotto()
log(here(FF) and getvar("VAR_TEMP_1") == 0, "Mew not caught: the gathering is set up again")

# the gathering: walk up into the clearing
walk((22, 35))
g.step("UP")
for _ in range(60):
    if not g.busy():
        break
    g.wait(30)
settle()
objs = objects()
pl = placed()
copied = getvar("VAR_TEMP_3")
spots = set(pl.values())
log(getvar("VAR_TEMP_1") == 1 and len(pl) == 7 and copied not in pl and MEW in pl and spots <= SPOTS and len(spots) == 7,
    "the change and the scatter: seven in seven glades %s, Mew copied #%d" % (sorted(pl.items()), copied))
gfx = getvar("VAR_OBJ_GFX_ID_0")
log(gfx != MEW_GFX and gfx >> 14 == 1, "Mew wears the shape of #%d (gfx %#x), which is gone from the group" % (copied, gfx))
g.shot("ff_scattered")

# a wrong pick: the nearest one that isn't Mew
before = placed()
wid = sorted((i for i in pl if i != MEW), key=lambda i: abs(pl[i][0] - 22) + abs(pl[i][1] - 34))[0]
at = find(wid)
next_to(at)
wrong = (wid,)
g.press("A", after=40)
t = texts(20)
g.wait(160); settle()
after = placed()
log("stared at you, puzzled" in t and "giggled" in t, "wrong pick (#%d): %r" % (wrong[0], t[:90]))
log(here(FF) and g.pos()[:2] == (22, 38) and facing() == DIRS["UP"], "back at the way in facing north: %s, facing %d" % (g.pos(), facing()))
log(len(after) == 7 and set(after.values()) <= SPOTS and after != before and getvar("VAR_TEMP_1") == 1
    and getvar("VAR_FARAWAY_FOREST_STATE") == 0, "reshuffled into the glades, no gathering again: %s" % sorted(after.items()))
g.shot("ff_after_wrong_pick")

# the real one
at = find(MEW)
log(at is not None and max(abs(at[0] - placed()[MEW][0]), abs(at[1] - placed()[MEW][1])) <= 1, "Mew found at %s, within its wander range of its glade %s" % (at, placed()[MEW]))
for _ in range(4):                                   # it wanders: catch it standing still beside you
    at = find(MEW)
    next_to(at)
    o = [o for o in objects() if o[0] == MEW]
    p = g.pos()[:2]
    if o and near(o[0][1:3], p):
        break
g.press("A", after=40)
seen, battle = [], False
for _ in range(40):
    seen.append(g.text())
    if in_battle():
        battle = True
        break
    g.press("A", after=40)
t = " | ".join(dict.fromkeys(s for s in seen if s))
log("Mew: Myuu!!" in t, "the real one: %r" % t[:60])
g.wait(300)
log(battle, "Mew's battle starts")
g.shot("ff_mew_battle")
ok = sum(1 for r in ES.RESULTS if r[0]); print("%d/%d passed" % (ok, len(ES.RESULTS)))
g.e.close()
