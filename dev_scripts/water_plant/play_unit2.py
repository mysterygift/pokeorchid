"""W7, Unit 2 at the Industrial Park, played in the headless emulator.

At stage 6: the park shows Unit 2's shutter raised, two squares high, and walking into it goes in. The bay's grunt sees the player and
battles. The pallets: the proved solution (w7_proofs.py) pushed for real, every pallet checked where it lands, one push off the bay
refused. The office grunt battles. The clipboard gives the code, the keypad opens the door, and the door then warps. Leaving and
coming back puts the pallets back and keeps the door open. Port 2345, one emulator at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_unit2.py <rom, without .gba> <folder for pictures>"""
import os
import struct
import sys
from collections import deque

ROOT = os.getcwd()
sys.path[:0] = [ROOT + "/dev_scripts/water_plant"]
import w7_proofs  # noqa: E402  (first, and the room drawn now: inka_gym has an art_depth and a kit of its own)
ROOM, ROWS, SOLVED = w7_proofs.unit2()
for k in [k for k in sys.modules if k in ("art_depth", "art", "kit", "paint")]:
    del sys.modules[k]
sys.path[:0] = [ROOT + "/dev_scripts/inka_gym", ROOT + "/dev_scripts/mgba_headless", ROOT + "/dev_scripts/voyages/polish_content/headless"]
os.environ.setdefault("YARD", "/bin/false")
import play  # noqa: E402
import boot  # noqa: E402
from emu_lib import decode  # noqa: E402

M = "MAP_INDUSTRIAL_PARK", "MAP_INDUSTRIAL_PARK_UNIT2"
c = play.constants(list(M) + ["VAR_WATER_PLANT_STATE - VARS_START", "VAR_REPEL_STEP_COUNT - VARS_START", "FLAG_MARLIN_CODE_1",
                              "FLAG_MARLIN_UNIT4_DOOR", "TRAINER_FLAGS_START + TRAINER_GRUNT_MARLIN_1", "TRAINER_FLAGS_START + TRAINER_GRUNT_MARLIN_2"])
PARK, UNIT2 = c[:2]
STATE, REPEL, CODE, DOOR, BEAT1, BEAT2 = c[2:]
G = play.Game(sys.argv[1], sys.argv[2])
e = G.e
W, H = ROOM.w, ROOM.h
BIN = struct.unpack("<%dH" % (W * H), open("data/layouts/IndustrialPark_Unit2/map.bin", "rb").read())


def var(i, x=None):
    a = e.r32("gSaveBlock1Ptr") + G.vars + 2 * i
    if x is not None:
        e.w16(a, x)
    return e.r16(a)


def here():
    g, n = e.read(e.r32("gSaveBlock1Ptr") + 4, 2)
    return n | g << 8


def text():
    return decode(e.read(e.sym("gStringVar4"), 0x180)).strip()


def cell(x, y):
    mw, mh, ptr = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    return e.r16(ptr + 2 * (x + 7 + (y + 7) * mw))


TEMPLATES = play.constants(["offsetof(struct SaveBlock1, objectEventTemplates)"])[0]


def pallets():
    """where the save keeps the six pallets (the map's first six objects): moved by every push, put back by leaving"""
    raw = e.read(e.r32("gSaveBlock1Ptr") + TEMPLATES, 0x18 * 6)
    return sorted(struct.unpack("<hh", raw[i * 0x18 + 4:i * 0x18 + 8]) for i in range(6))


def walk_to(x, y):
    """the shortest way over open floor, round everybody and every pallet"""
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
                if 0 <= n[0] < W and 0 <= n[1] < H - 1 and n not in seen and not cell(*n) & 0xC00 and n not in busy:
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
    G.face(d)
    e.press("A", after=40)
    said = []
    for _ in range(300):
        t = text()
        if t and t not in said:
            said.append(t)
        if G.overworld() and not G.locked() and e.r8("sGlobalScriptContextStatus") == 2:
            break
        e.press("A", after=30)
    return said


def push(x, y, d):
    """the pallet at (x, y) pushed d -> where it went"""
    dx, dy = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}[d]
    walk_to(x - dx, y - dy)
    before = pallets()
    for _ in range(3):
        e.press(d.upper(), hold=20, after=30)
        e.frames(30)
        if pallets() != before:
            break
    return pallets()


def party():
    """the badges, and the debug menu's Club party (play_courtney.py): Lv 50s that obey"""
    for k in range(7):
        G.flag(G.badge - 7 + k, 1)
    e.press("R", "START", after=60)
    for k in (2, 9):
        for _ in range(k):
            e.press("DOWN", after=8)
        e.press("A", after=40)
    while G.locked():
        e.press("B", after=20)


def enter_unit2():
    for _ in range(3):
        boot.warp(e, PARK >> 8, PARK & 255, 0)                     # warp 0 is Unit 2's shutter
        G.wait()
        if here() == PARK:
            break
    assert [cell(x, y) & 0x3FF for x, y in ((8, 16), (9, 16), (8, 17), (9, 17))] == [0x3AD, 0x3AE, 0x2DB, 0x2DB], "the shutter isn't raised"
    assert [cell(x, y) & 0x3FF for x, y in ((6, 8), (7, 8), (6, 9), (7, 9))] == [0x3AB, 0x3AC, 0x3AD, 0x3AE], "Unit 1's shutter isn't shut"
    assert G.where()[1:] == (8, 18), ("out of the shutter to", G.where())
    e.press("RIGHT", hold=16, after=40)                               # the follower comes out behind, into the doorway: go round it
    e.frames(20)
    e.press("UP", hold=16, after=40)
    G.wait()
    assert here() == UNIT2, ("through the shutter", G.where())


try:
    party()
    var(STATE, 6), var(REPEL, 250)
    for f in (CODE, DOOR, BEAT1, BEAT2):
        G.flag(f, 0)
    enter_unit2()
    G.shot("unit2_in")
    print("the park at stage 6: Unit 2's shutter raised two squares high; in, at", G.where()[1:], flush=True)
    start = pallets()
    assert start == sorted((x, y) for g, x, y in ROOM.things if g == "OBJ_EVENT_GFX_PALLET"), start

    walk_to(14, 16)                                                  # the bay grunt looks right along row 13: walk into his eyes
    walk_to(14, 14)
    e.press("UP", hold=8, after=10)
    G.fight("grunt_bay")
    G.talk_on("B")
    assert G.flag(BEAT1), "the bay grunt wasn't beaten"
    print("the bay grunt: battled and beaten", flush=True)

    # one push off the bay: the first pallet the solution moves, pushed the wrong way, out of its bay, is refused
    for x, y, d in SOLVED["path"]:
        at = pallets()
        got = push(x, y, d)
        dx, dy = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}[d]
        want = sorted([q for q in at if q != (x, y)] + [(x + dx, y + dy)])
        assert got == want, ("pushed", (x, y), d, "and got", got)
    G.shot("pushed")
    print("the pallets: all %d pushes of the proof, each pallet where it should be" % len(SOLVED["path"]), flush=True)

    walk_to(23, 4)
    e.press("RIGHT", hold=8, after=10)                               # into the office grunt's eyes
    G.fight("grunt_office")
    G.talk_on("B")
    assert G.flag(BEAT2), "the office grunt wasn't beaten"
    print("the office grunt: battled and beaten", flush=True)

    walk_to(25, 2)
    said = read("UP")
    assert any("four-digit" in t for t in said), said
    assert not G.flag(DOOR)
    walk_to(26, 5)
    said = read("UP")
    assert G.flag(CODE) and any("3519" in t for t in said), said
    walk_to(25, 2)
    said = read("UP")
    assert G.flag(DOOR) and not cell(26, 1) & 0xC00, ("the door", said, hex(cell(26, 1)))
    G.shot("door_open")
    print("the clipboard gives the code, the keypad opens the door:", said[-1], flush=True)
    walk_to(26, 2)
    e.press("UP", hold=16, after=40)
    G.wait()
    print("through the door to", G.where(), flush=True)               # the park until Unit 4 is built

    enter_unit2()
    assert pallets() == start, ("the pallets after leaving", pallets())
    assert not cell(26, 1) & 0xC00, "the door shut again"
    print("in again: pallets back where they were, the door still open", flush=True)
    print("PASS")
finally:
    G.shot("last")
