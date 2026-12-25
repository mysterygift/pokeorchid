"""What the W7 emulator tests share (play_unit4.py and after): the game, reading the map and the save, walking, reading signs, battles.

import w7_play as W first in a test (it puts this folder ahead of inka_gym's, which has modules of the same names), then W.start(argv)."""
import os
import struct
import sys
from collections import deque

ROOT = os.getcwd()
sys.path[:0] = [ROOT + "/dev_scripts/water_plant"]
import w7_proofs  # noqa: E402,F401   drawn before inka_gym's art and kit are on the path
import w7_belts, warehouses2, fill, w7_ship  # noqa: E402,F401,E401   the rooms' lazy imports, loaded now with our own kit
w7_ship.valves()                                                     # the valve hall's model too
for _k in [k for k in sys.modules if k in ("art_depth", "art", "kit", "paint")]:
    del sys.modules[_k]
sys.path[:0] = [ROOT + "/dev_scripts/inka_gym", ROOT + "/dev_scripts/mgba_headless", ROOT + "/dev_scripts/voyages/polish_content/headless"]
os.environ.setdefault("YARD", "/bin/false")
import play  # noqa: E402
if os.environ.get("W7_PORT"):
    # a private emulator, when somebody else's holds 2345: W7_RUNNER is a copy of the runner patched to listen on W7_PORT
    # (the mgba-headless-testing memory: lipo -thin arm64, the mov before _bind at 0xcedfc, codesign -f -s -)
    import gba  # noqa: E402
    import types
    _port, _runner = int(os.environ["W7_PORT"]), os.environ["W7_RUNNER"]
    gba.RUNNER = _runner
    play.Emu = lambda rom, mapfile, **k: gba.Emu(rom, mapfile, port=_port, **k)

    def _run(args, **k):                                              # play.Game waits for these two to come back empty
        import subprocess
        if args[:2] == ["lsof", "-nP"]:
            args = ["lsof", "-nP", "-iTCP:%d" % _port]
        elif args[:2] == ["pgrep", "-x"]:
            args = ["pgrep", "-f", _runner]
        return subprocess.run(args, **k)
    play.subprocess = types.SimpleNamespace(run=_run, Popen=__import__("subprocess").Popen, PIPE=-1, DEVNULL=-3,
                                            check_output=__import__("subprocess").check_output)
import boot  # noqa: E402
from emu_lib import decode  # noqa: E402

G = e = None
D = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}


def start(rom, shots):
    global G, e, FLASH
    FLASH = play.constants(["offsetof(struct SaveBlock1, flashLevel)"])[0]
    G = play.Game(rom, shots)
    e = G.e
    return G


def var(i, x=None):
    a = e.r32("gSaveBlock1Ptr") + G.vars + 2 * i
    if x is not None:
        e.w16(a, x)
    return e.r16(a)


def here():
    g, n = e.read(e.r32("gSaveBlock1Ptr") + 4, 2)
    return n | g << 8


def text():
    """the message box's text, its line breaks as spaces"""
    return " ".join(decode(e.read(e.sym("gStringVar4"), 0x180)).split())


def cell(x, y):
    mw, mh, ptr = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    return e.r16(ptr + 2 * (x + 7 + (y + 7) * mw))


def size():
    mw, mh, _ = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    return mw - 15, mh - 14


def still():
    """the player has stopped: not walking, not carried, controls free"""
    for _ in range(200):
        a = G.where()
        e.frames(8)
        if G.where() == a and G.overworld() and not G.locked():
            e.frames(8)
            if G.where() == a:
                return a
    raise SystemExit("never stopped, at %s" % (G.where(),))


def walk_to(x, y, avoid=()):
    """the shortest way over open floor, round everybody (belt squares count as walls: walk_to never rides)"""
    w, h = size()
    for _ in range(4):
        _, px, py = G.where()
        if (px, py) == (x, y):
            return
        busy = {(o[1], o[2]) for o in G.objects() if o[0] < 0xF0} | set(avoid)
        h0 = cell(px, py) >> 12                                       # keep to the player's own height (a mezzanine's edge stops them)
        level = lambda n: (cell(*n) >> 12) in (h0, 0, 15) or h0 in (0, 15)
        seen, q = {(px, py): None}, deque([(px, py)])
        while q:
            p = q.popleft()
            if p == (x, y):
                break
            for d, (i, j) in (("UP", (0, -1)), ("DOWN", (0, 1)), ("LEFT", (-1, 0)), ("RIGHT", (1, 0))):
                n = p[0] + i, p[1] + j
                if 0 <= n[0] < w and 0 <= n[1] < h and n not in seen and not cell(*n) & 0xC00 and n not in busy and level(n):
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
                e.press(d, hold=12, after=12)
                e.frames(6)
                if G.where() != before:
                    break
    assert G.where()[1:] == (x, y), ("walked to", G.where(), "not", (x, y))


def read(d, answer="A"):
    """face d, press A and page through: every page; a yes/no box is answered with answer"""
    G.face(d)
    e.press("A", after=40)
    said = []
    for _ in range(300):
        t = text()
        if t and t not in said:
            said.append(t)
        if G.overworld() and not G.locked() and e.r8("sGlobalScriptContextStatus") == 2:
            break
        e.press(answer if said and said[-1].endswith("?") else "A", after=30)
    return said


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


def menu_up(task="Task_HandleScrollingMultichoiceInput"):
    """is a scripted menu on screen: its input task is in gTasks (16 of 0x28 bytes, the function first, isActive at +4)"""
    f, t = e.sym(task) | 1, e.sym("gTasks")
    return any(e.r32(t + i * 0x28) == f and e.r8(t + i * 0x28 + 4) for i in range(16))


def menu(d, item):
    """face d, press A, page through to the menu, pick its item (counted from 0), then page through the rest: every page"""
    G.face(d)
    e.press("A", after=40)
    said, picked = [], False
    for _ in range(300):
        t = text()
        if t and t not in said:
            said.append(t)
        if picked and G.overworld() and not G.locked() and e.r8("sGlobalScriptContextStatus") == 2:
            break
        if not picked and menu_up():
            e.frames(20)
            for _ in range(item):
                e.press("DOWN", after=16)
            e.press("A", after=30)
            picked = True
            continue
        e.press("A" if not picked or not menu_up() else "B", after=30)
    assert picked, ("no menu", said)
    return said


def flash():
    return e.r8(e.r32("gSaveBlock1Ptr") + FLASH)


FLASH = None


def warp(m, i=0):
    for _ in range(3):
        boot.warp(e, m >> 8, m & 255, i)
        G.wait()
        if here() == m:
            return
    raise SystemExit("the debug warp missed %#x" % m)


def enter(d):
    """walk in through a door or warp in direction d, held long enough to take"""
    e.press(d.upper(), hold=16, after=40)
    G.wait()
