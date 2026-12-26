"""Headless helpers for checking the redrawn Night Safari (dev_scripts/mgba_headless), on a harness ROM with a blank save.

    NS_ROM=<dir>/h NS_RUNNER=<wrapper script> NS_PORT=2517 .venv/bin/python -B -i dev_scripts/night_safari/play.py start
    ... then, from later shells, `play.py` without `start` attaches to the same emulator: e = attach()

start boots a new game by quickstart and sets the clock to 22:00. NS_RUNNER is a wrapper that runs the emulator on
NS_PORT (see mgba-headless-testing: a bind() shim), so other sessions' emulators are left alone.
"""
import os
import socket
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "mgba_headless"))
import gba  # noqa: E402

ROM = os.environ.get("NS_ROM", "")
gba.RUNNER = os.environ.get("NS_RUNNER", gba.RUNNER)
PORT = int(os.environ.get("NS_PORT", "2345"))
GROUP = 15
GATE, PLAZA, REST_HOUSE, RIVERBANK, RAINFOREST, GRASSLAND, RIDGE, GROVE = range(8)


class Attached(gba.Emu):
    """an Emu for an emulator that is already running"""

    def __init__(self, mapfile, port):
        self.syms = gba.load_syms(mapfile)
        self.proc = None
        self.s = socket.create_connection(("127.0.0.1", port))
        self.s.settimeout(10)
        self.buf = b""
        self.cmd("?")
        self.running = False

    def detach(self):
        self.s.close()


def attach():
    return Attached(ROM + ".elf", PORT)


def cb2(e):
    return e.r32(e.sym("gMain") + 4) & ~1


def at(e, name):
    return cb2(e) == e.sym(name) & ~1


def pos(e):
    sb1 = e.r32("gSaveBlock1Ptr")
    x, y = struct.unpack("<hh", e.read(sb1, 4))
    g, n = e.read(sb1 + 4, 2)
    return x, y, g, n


def free(e):
    return at(e, "CB2_Overworld") and e.r8("sLockFieldControls") == 0


def settle(e, key="B", limit=40):
    for _ in range(limit):
        if free(e):
            return True
        e.press(key, after=16)
    return free(e)


def set_clock(e, hour):
    sb3 = e.r32("gSaveBlock3Ptr")
    clock = bytearray(e.read(sb3, 7))
    clock[4], clock[5], clock[6] = hour, 0, 0
    e.write(sb3, bytes(clock))


def warp(e, num, warp_id=0, group=GROUP):
    e.press("R", "START", after=60); e.press("A", after=30); e.press("DOWN"); e.press("A", after=30)
    for _ in range(group):
        e.press("UP", after=6)
    e.press("A", after=20)
    for _ in range(num):
        e.press("UP", after=6)
    e.press("A", after=20)
    for _ in range(warp_id):
        e.press("UP", after=6)
    e.press("A", after=240)


def step(e, d, n=1):
    for _ in range(n):
        e.press(d, hold=16, after=8)




def start():
    e = gba.Emu(ROM + ".gba", ROM + ".elf", port=PORT)
    e.frames(400); e.press("START", after=120); e.press("SELECT", after=400)
    for _ in range(60):
        if at(e, "CB2_Overworld"):
            break
        e.press("A", after=30)
    set_clock(e, 22)
    e.frames(30)
    print("overworld:", at(e, "CB2_Overworld"), pos(e), "emulator pid", e.proc.pid, flush=True)
    e.s.close()   # the emulator keeps running; attach() from later shells
    return e


if __name__ == "__main__" and sys.argv[1:] == ["start"]:
    start()


# ---- walking by the maps' own reach map (maps.py), and the bag
_BOARDS = {}


def board(num):
    import art_v2
    import maps
    names = {RIVERBANK: "Riverbank", RAINFOREST: "Rainforest", GRASSLAND: "Grassland", RIDGE: "Ridge", PLAZA: "Plaza"}
    if num not in _BOARDS:
        art_v2.chosen()
        _BOARDS[num] = maps.MAPS[names[num]]().cells()
    return _BOARDS[num]


def route(num, start, goal):
    import collections
    import ns
    c = board(num)
    h, w = len(c), len(c[0])
    prev, todo = {start: None}, collections.deque([start])
    while todo:
        p = todo.popleft()
        if p == goal:
            break
        for d, (dx, dy) in (("UP", (0, -1)), ("DOWN", (0, 1)), ("LEFT", (-1, 0)), ("RIGHT", (1, 0))):
            q = (p[0] + dx, p[1] + dy)
            if 0 <= q[0] < w and 0 <= q[1] < h and q not in prev and c[q[1]][q[0]][1] == ns.WALK:
                prev[q] = (p, d)
                todo.append(q)
    out, p = [], goal
    while prev.get(p):
        p, d = prev[p]
        out.append(d)
    return out[::-1]


def walk_to(e, goal, face=None, battle_ok=False):
    """walk there one step at a time, re-routing after each (people move); returns the final position"""
    for _ in range(200):
        x, y, g, n = pos(e)
        if (x, y) == goal:
            break
        r = route(n, (x, y), goal)
        if not r:
            break
        e.press(r[0], hold=16, after=10)
        if not free(e):
            if battle_ok:
                return "battle"
            settle(e)
    if face:
        e.press(face, hold=2, after=10)
    return pos(e)


POCKET_BERRIES_OFFSET = 1936    # offsetof(struct SaveBlock1, bag.berries)
ENCRYPTION_KEY_OFFSET = 172     # offsetof(struct SaveBlock2, encryptionKey)


def give_berry(e, item, n=1):
    sb1, sb2 = e.r32("gSaveBlock1Ptr"), e.r32("gSaveBlock2Ptr")
    key = e.r32(sb2 + ENCRYPTION_KEY_OFFSET) & 0xFFFF
    e.write(sb1 + POCKET_BERRIES_OFFSET, struct.pack("<HH", item, n ^ key))


VARS_OFFSET = 5020              # offsetof(struct SaveBlock1, vars)


def getvar(e, v):
    return e.r16(e.r32("gSaveBlock1Ptr") + VARS_OFFSET + 2 * (v - 0x4000))


def setvar(e, v, value):
    e.w16(e.r32("gSaveBlock1Ptr") + VARS_OFFSET + 2 * (v - 0x4000), value)


BATTLE_MON_SIZE = 140           # sizeof(struct BattlePokemon)


def in_battle(e):
    return at(e, "BattleMainCB2")


def wild_species(e):
    return e.r16(e.sym("gBattleMons") + BATTLE_MON_SIZE)


def run_away(e):
    """the Safari menu's Run, bottom right, then back to the field"""
    for _ in range(30):
        e.press("B", after=20)
        if free(e):
            return True
        if in_battle(e):
            e.press("RIGHT", after=8); e.press("DOWN", after=8); e.press("A", after=40)
    return free(e)


def pace_for_battle(e, a, b, steps=400):
    """walk between two cells until a wild battle starts; the species, or None"""
    for i in range(steps):
        target = b if i % 2 else a
        for _ in range(12):
            if (pos(e)[0], pos(e)[1]) == target:
                break
            x, y, g, n = pos(e)
            r = route(n, (x, y), target)
            if not r:
                break
            e.press(r[0], hold=16, after=10)
            e.frames(20)
            if in_battle(e) or not at(e, "CB2_Overworld"):
                for _ in range(60):
                    if in_battle(e):
                        e.frames(300)
                        return wild_species(e)
                    e.frames(10)
                return None
    return None




def metatile_at(e, x, y):
    lay = e.sym("gBackupMapLayout")
    w = e.r32(lay)
    ptr = e.r32(lay + 8)
    v = e.r16(ptr + 2 * ((x + 7) + (y + 7) * w))
    return v & 0x3FF, v >> 10 & 3, v >> 12


# ---- reach as the game has it: the live map's collision and elevations, and beams (src/beams.c)
import struct as _struct
ROOT = os.path.join(HERE, "..", "..")

_ATTRS = {}
MB_BEAMS = (0xD7, 0xD8)          # MB_BEAM_ACROSS, _WINDY: block the way across them
MB_BEAM_UP_DOWN = 0xD9
DECK = 4                         # BEAM_DECK_ELEVATION


def _attrs(path):
    if path not in _ATTRS:
        _ATTRS[path] = open(os.path.join(ROOT, path), "rb").read()
    return _ATTRS[path]


ATTRS = ["data/tilesets/primary/general/metatile_attributes.bin",
         "data/tilesets/secondary/night_safari/metatile_attributes.bin"]     # set both for another map


def behaviour(mid):
    a, k = (_attrs(ATTRS[0]), mid) if mid < 512 else (_attrs(ATTRS[1]), mid - 512)
    return _struct.unpack_from("<H", a, 2 * k)[0] & 0xFF


def live_map(e):
    lay = e.sym("gBackupMapLayout")
    w, h, ptr = e.r32(lay), e.r32(lay + 4), e.r32(lay + 8)
    raw = e.read(ptr, 2 * w * h)
    cells = {}
    for y in range(h - 14):
        for x in range(w - 14):
            v = _struct.unpack_from("<H", raw, 2 * ((x + 7) + (y + 7) * w))[0]
            cells[(x, y)] = (v & 0x3FF, v >> 10 & 3, v >> 12)
    return cells


def live_route(e, goal, start=None, elev=None, cells=None, reached=None):
    """the moves the game allows from start (default: the player) to goal, as a list of directions, or None.
    With reached (a set), it fills it with every cell you can get to"""
    import collections
    cells = cells or live_map(e)
    if start is None or elev is None:
        x, y, g, n = pos(e)
        start = start or (x, y)
        elev = elev if elev is not None else e.r8(e.sym("gObjectEvents") + 0xB) & 0xF

    def beam(c, oe):
        m, coll, ce = cells[c]
        b = behaviour(m) in MB_BEAMS
        return b and not (ce == 15 and oe != DECK)

    s0 = (start, elev)
    prev, todo = {s0: None}, collections.deque([s0])
    end = None
    while todo:
        s = todo.popleft()
        (p, oe) = s
        if p == goal:
            end = s
            break
        for d, (dx, dy) in (("UP", (0, -1)), ("DOWN", (0, 1)), ("LEFT", (-1, 0)), ("RIGHT", (1, 0))):
            q = (p[0] + dx, p[1] + dy)
            if q not in cells or cells[q][1]:
                continue
            if dy and (beam(p, oe) or beam(q, oe)):
                continue
            if dx and (behaviour(cells[p][0]) == MB_BEAM_UP_DOWN or behaviour(cells[q][0]) == MB_BEAM_UP_DOWN):
                continue
            qe = cells[q][2]
            if oe and qe not in (0, 15) and qe != oe:
                continue
            ne = oe if (qe == 15 or cells[p][2] == 15) else qe
            t = (q, ne)
            if t not in prev:
                prev[t] = (s, d)
                todo.append(t)
    if reached is not None:
        reached |= {p for p, _ in prev}
    if end is None:
        return None
    out, s = [], end
    while prev.get(s):
        s, d = prev[s]
        out.append(d)
    return out[::-1]


def live_walk(e, goal):
    r = live_route(e, goal)
    if r is None:
        return None
    for d in r:
        e.press(d, hold=16, after=30)       # a step on a beam is slow
        if not free(e):
            settle(e)
    return pos(e)
