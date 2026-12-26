"""The visitor centre at Kantu Falls (W6c), played in the headless emulator.

At stage 7, from Kantu Falls' green door: the door opens, the room is the one installed, with its crowd and Courtney. The names board for each way
the player signed, the clerk, a Ranger. Courtney's goodbye from beside her: every line, the gauge left on the rail, she walks out, her flag is set.
The rail then shows the gauge. Out through the mat to the door, in again: no Courtney, the gauge still there. First, that nobody in
the room has a sprite Emerald hasn't (check_frlg_sprites.py), and by the clerk, that the Trainer beside him is loaded. Port 2345, one emulator at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_centre.py <rom, without .gba> <folder for pictures>"""
import os
import struct
import sys
from collections import deque

ROOT = os.getcwd()
sys.path[:0] = [ROOT + "/dev_scripts/inka_gym", ROOT + "/dev_scripts/mgba_headless", ROOT + "/dev_scripts/voyages/polish_content/headless"]
os.environ.setdefault("YARD", "/bin/false")
import play  # noqa: E402
import boot  # noqa: E402
from emu_lib import decode  # noqa: E402

M = "MAP_KANTU_FALLS", "MAP_KANTU_FALLS_VISITOR_CENTRE"
V = "VAR_WATER_PLANT_STATE", "VAR_WATER_PETITION", "VAR_REPEL_STEP_COUNT"
c = play.constants(list(M) + ["%s - VARS_START" % v for v in V] + ["FLAG_KANTU_COURTNEY_GOODBYE", "FLAG_KANTU_FALLS_MERU_CALLED", "FLAG_RECEIVED_HM_WATERFALL"])
MM, VV = dict(zip(M, c[:2])), dict(zip(V, c[2:5]))
GOODBYE, CALLED, HM = c[5:]
LAYOUTS = {l.split()[1]: int(l.split()[2], 0) for l in open("include/constants/layouts.h") if l.startswith("#define LAYOUT_")}
GAUGE = int(open("data/maps/KantuFalls_VisitorCentre/scripts.pory").read().split("const CENTRE_GAUGE = ")[1].split()[0], 16)
ROOM = struct.unpack("<336H", open("data/layouts/KantuFalls_VisitorCentre/map.bin", "rb").read())
G = play.Game(sys.argv[1], sys.argv[2])
e = G.e


def var(v, x=None):
    a = e.r32("gSaveBlock1Ptr") + G.vars + 2 * VV[v]
    if x is not None:
        e.w16(a, x)
    return e.r16(a)


def here():
    g, n = e.read(e.r32("gSaveBlock1Ptr") + 4, 2)
    return n | g << 8


def text():
    return decode(e.read(e.sym("gStringVar4"), 0x180)).strip()


def people():
    return sorted(o[:3] for o in G.objects() if o[0] < 0xF0)


def cell(x, y):
    mw, mh, ptr = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    return e.r16(ptr + 2 * (x + 7 + (y + 7) * mw)) & 0x3FF


def walk_to(x, y):
    """the shortest way over open floor round everybody, a step at a time"""
    for _ in range(4):
        _, px, py = G.where()
        if (px, py) == (x, y):
            return
        busy = {(o[1], o[2]) for o in G.objects() if o[0] < 0xF0}
        seen, q = {(px, py): None}, deque([(px, py)])
        while q:
            p = q.popleft()
            if p == (x, y):
                break
            for d, (i, j) in (("UP", (0, -1)), ("DOWN", (0, 1)), ("LEFT", (-1, 0)), ("RIGHT", (1, 0))):
                n = p[0] + i, p[1] + j
                if 0 <= n[0] < 21 and 0 <= n[1] < 16 and n not in seen and not ROOM[n[1] * 21 + n[0]] & 0xC00 and n not in busy and not (n[1] == 15 and 9 <= n[0] <= 11 and n != (x, y)):
                    seen[n] = p, d
                    q.append(n)
        assert (x, y) in seen, ("no way to", (x, y), "from", (px, py))
        path, p = [], (x, y)
        while seen[p]:
            path.append(seen[p][1])
            p = seen[p][0]
        for d in reversed(path):
            before = G.where()
            for _ in range(3):
                e.press(d, hold=8, after=12)
                e.frames(6)
                if G.where() != before:
                    break
    assert G.where()[1:] == (x, y), ("walked to", G.where(), "not", (x, y))


def read(d):
    """face d and press A: every page"""
    G.face(d)
    e.press("A", after=40)
    said = []
    for _ in range(300):                                             # a new save's text is slow: about six presses a page
        t = text()
        if t and t not in said:
            said.append(t)
        if G.overworld() and not G.locked() and e.r8("sGlobalScriptContextStatus") == 2:      # CONTEXT_SHUTDOWN: `lock` alone doesn't lock the controls
            break
        e.press("A", after=30)
    return said


try:
    sys.path.insert(0, ROOT + "/dev_scripts/water_plant")
    import check_frlg_sprites  # noqa: E402
    bad = check_frlg_sprites.check(["KantuFalls_VisitorCentre"])[0]
    assert not bad, ("sprites Emerald doesn't have (NULL pointers)", bad)
    var("VAR_WATER_PLANT_STATE", 7), var("VAR_WATER_PETITION", 1), var("VAR_REPEL_STEP_COUNT", 250)
    G.flag(GOODBYE, 0), G.flag(CALLED, 1), G.flag(HM, 1)
    for _ in range(3):
        boot.warp(e, MM["MAP_KANTU_FALLS"] >> 8, MM["MAP_KANTU_FALLS"] & 255, 0)     # warp 0 is the centre's door
        G.wait()
        if here() == MM["MAP_KANTU_FALLS"]:
            break
    assert cell(44, 50) == 0x26F, ("stage 7's layout: the centre's door", hex(cell(44, 50)))
    assert G.where()[1:] == (44, 51), ("out of the door to", G.where())
    G.shot("falls_door")
    print("Kantu Falls at stage 7: out of the centre's door to (44, 51)", flush=True)
    e.press("UP", hold=8, after=20)
    e.frames(20), G.shot("door_opening")
    G.wait()
    assert here() == MM["MAP_KANTU_FALLS_VISITOR_CENTRE"], ("through the door", G.where())
    assert G.where()[1:] == (10, 15), G.where()
    e.frames(30), G.shot("room")
    import json
    posts = {(o["x"], o["y"]) for o in json.load(open("data/maps/KantuFalls_VisitorCentre/map.json"))["object_events"]}
    who = people()
    assert len(posts) == 14 and {(x, y) for _, x, y in who} <= posts and (10, 10) in {(x, y) for _, x, y in who}, ("the crowd and Courtney", who)
    assert all(cell(x, y) == ROOM[y * 21 + x] & 0x3FF for y in range(16) for x in range(21)), "the room's squares"
    print("in through the door: the room as installed,", len(who), "of the 14 people loaded near the door, Courtney among them", flush=True)

    walk_to(4, 12)
    t = read("LEFT")
    assert any("nothing to sign" in s for s in t), t
    print("the clerk:", t, flush=True)
    e.frames(20)
    who = people()
    assert (2, 11) in {(x, y) for _, x, y in who}, ("the Trainer by the clerk, (2, 11)", who)
    G.shot("by_the_clerk")
    print("by the clerk:", len(who), "people loaded, the Trainer at (2, 11) among them", flush=True)
    walk_to(9, 3)
    for n, want in ((1, "blot"), (2, "drawn a Lotad"), (0, "empty line")):      # the decoder has no curly quotes, so by what follows them
        var("VAR_WATER_PETITION", n)
        t = read("UP")
        assert any(want in s for s in t), (n, t)
        print("the names, signed", n, ":", t[-1], flush=True)
    G.shot("names")
    walk_to(6, 5)
    t = read("LEFT")
    assert any("Moongrove" in s for s in t), t
    print("the marsh's Ranger:", t, flush=True)

    walk_to(11, 10)
    t = read("LEFT")
    for k in ("You are early", "spoke up for me", "model Lotad", "Shelly", "Matt has gone", "Thank you for being in the way"):
        assert any(k in " ".join(s.split()) for s in t), ("never said", k, t)
    for s in t:
        print("   ", repr(s))
    G.wait()
    assert G.flag(GOODBYE), "the goodbye flag"
    assert not any(o[1:] == (10, 10) for o in people()), people()
    assert cell(12, 9) == GAUGE, hex(cell(12, 9))
    G.shot("gauge")
    walk_to(12, 10)
    t = read("UP")
    assert any("gauge" in s for s in t), t
    print("after: she's gone, the gauge on the rail:", t, flush=True)

    walk_to(10, 14)
    for _ in range(4):                                               # onto the mat, then down again from it
        e.press("DOWN", hold=8, after=20)
        G.wait()
        if here() != MM["MAP_KANTU_FALLS_VISITOR_CENTRE"]:
            break
    assert here() == MM["MAP_KANTU_FALLS"] and G.where()[1:] == (44, 51), ("out", G.where())
    e.press("UP", hold=8, after=20)
    G.wait()
    e.frames(30)
    assert here() == MM["MAP_KANTU_FALLS_VISITOR_CENTRE"], G.where()
    assert not any(o[1:] == (10, 10) for o in people()) and cell(12, 9) == GAUGE, ("in again", people(), hex(cell(12, 9)))
    G.shot("again")
    print("out to the falls and in again: no Courtney, the gauge still on the rail")
    print("PASSED")
except BaseException:
    G.shot("stopped")
    raise
finally:
    e.close()
