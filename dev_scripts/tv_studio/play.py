"""usage: TV_EMU=<dir with h.gba/h.elf> [TV_RUNNER=<runner> TV_PORT=<port>] .venv/bin/python dev_scripts/tv_studio/play.py

Headless run through the Bura TV studio: in from Bura, the lift to every floor and back, a talk on each, out again."""
import os
import struct
import subprocess
import sys
from collections import deque

WT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
HERE = os.environ.get("TV_EMU", os.getcwd())   # holds h.gba / h.elf from harness_build.sh
sys.path.insert(0, os.path.join(WT, "dev_scripts/mgba_headless"))
import gba  # noqa: E402

gba.RUNNER = os.environ.get("TV_RUNNER", gba.RUNNER)   # a runner patched to listen on TV_PORT
from boot import warp, pos  # noqa: E402

SHOTS = os.path.join(HERE, "shots")
os.makedirs(SHOTS, exist_ok=True)
DIRS = {"UP": (0, -1), "DOWN": (0, 1), "LEFT": (-1, 0), "RIGHT": (1, 0)}
log = []


def say(*a):
    s = " ".join(str(x) for x in a)
    print(s, flush=True)
    log.append(s)


nm = subprocess.run(["arm-none-eabi-nm", "-S", os.path.join(HERE, "h.elf")], capture_output=True, text=True).stdout
OBJ_SIZE = next(int(l.split()[1], 16) for l in nm.splitlines() if l.endswith(" gObjectEvents")) // 16

e = gba.Emu(os.path.join(HERE, "h.gba"), os.path.join(HERE, "h.elf"), port=int(os.environ.get("TV_PORT", 2345)))
e.frames(400)
e.press("START", after=120)
e.press("SELECT", after=400)


def grid():
    w, h, p = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    raw = struct.unpack("<%dH" % (w * h), e.read(p, w * h * 2))
    return w, h, raw


def objects():
    base = e.sym("gObjectEvents")
    out = {}
    for i in range(16):
        d = e.read(base + i * OBJ_SIZE, 0x14)
        if not d[0] & 1 or d[2] & 1:          # inactive, or the player
            continue
        if d[8] == 0xFE:                        # the follower: you swap places with it
            continue
        x, y = struct.unpack("<hh", d[0x10:0x14])
        out[(x - 7, y - 7)] = d[8]
    return out


def passable(w, raw, x, y):
    if not (0 <= x < w - 14 and 0 <= y < len(raw) // w - 14):
        return False
    return raw[(x + 7) + (y + 7) * w] & 0x0C00 == 0


def path(goal, avoid=()):
    w, h, raw = grid()
    obs = objects()
    x0, y0, _, _ = pos(e)
    prev = {(x0, y0): None}
    q = deque([(x0, y0)])
    while q:
        c = q.popleft()
        if c == goal:
            break
        for d, (dx, dy) in DIRS.items():
            n = (c[0] + dx, c[1] + dy)
            if n in prev or n in obs or n in avoid or not passable(w, raw, *n):
                continue
            prev[n] = (c, d)
            q.append(n)
    if goal not in prev:
        return None
    steps, c = [], goal
    while prev[c]:
        c, d = prev[c]
        steps.append(d)
    return steps[::-1]


def reachable():
    w, h, raw = grid()
    obs = objects()
    x0, y0, _, _ = pos(e)
    seen, q = {(x0, y0)}, deque([(x0, y0)])
    while q:
        c = q.popleft()
        for dx, dy in DIRS.values():
            n = (c[0] + dx, c[1] + dy)
            if n not in seen and n not in obs and passable(w, raw, *n):
                seen.add(n)
                q.append(n)
    walk = {(x, y) for y in range(h - 14) for x in range(w - 14) if passable(w, raw, x, y)}
    return seen, walk - set(obs) - seen


def step(d):
    before = pos(e)
    e.press(d, hold=16, after=4)
    if pos(e)[:2] == before[:2]:
        e.press(d, hold=16, after=4)         # the first press may only have turned
    return pos(e)


def goto(x, y, avoid=()):
    for _ in range(6):
        p = pos(e)
        if p[:2] == (x, y):
            return True
        s = path((x, y), avoid)
        if s is None:
            say("  NO PATH to", (x, y), "from", p)
            return False
        for d in s:
            step(d)
            if pos(e)[2:] != p[2:]:
                say("  map changed on the way to", (x, y), pos(e))
                return False
    return pos(e)[:2] == (x, y)


def face(d):
    e.press(d, hold=2, after=10)


def locked():
    return e.r8("sLockFieldControls")


def talk(d, name):
    face(d)
    e.press("A", after=40)
    e.frames(60)
    e.shot(os.path.join(SHOTS, name), scale=1)
    opened = locked()
    for _ in range(40):
        if not locked():
            break
        e.press("B", after=20)
    say("  talked:", name, "message opened" if opened else "NO MESSAGE", "closed" if not locked() else "STILL LOCKED")
    return opened and not locked()


def where():
    x, y, g, n = pos(e)
    return "(%d, %d) map %d.%d" % (x, y, g, n)


def ride(down_presses, up_presses, label):
    """at the buttons, pick a floor, then walk out by the mat"""
    assert goto(2, 3), "can't reach the buttons"
    face("UP")
    e.press("A", after=60)
    e.frames(30)
    e.shot(os.path.join(SHOTS, "lift_menu_%s.png" % label), scale=1)
    for _ in range(up_presses):
        e.press("UP", after=10)
    for _ in range(down_presses):
        e.press("DOWN", after=10)
    e.press("A", after=30)
    for _ in range(60):
        e.frames(10)
        if not locked():
            break
    e.frames(30)
    goto(2, 6)
    e.press("DOWN", hold=16, after=150)
    e.frames(60)
    say("  out of the lift at", where())


ok = []
STUDIO = (27,)
# -------------------------------------------------- Bura City, from the Pokemon Centre door to the studio
warp(e, 7, 18, 2)
e.frames(120)
say("Bura:", where())
goto(6, 29)
e.frames(30)
face("UP")
e.frames(20)
e.shot(os.path.join(SHOTS, "01_bura_outside.png"), scale=1)
goto(6, 28)
e.press("UP", hold=16, after=40)
e.frames(10)
e.shot(os.path.join(SHOTS, "01b_bura_door_opening.png"), scale=1)
e.frames(200)
say("in the door:", where())
ok.append(("walked in from Bura", pos(e)[2:] == (27, 0)))

# -------------------------------------------------- 1F
e.frames(30)
e.shot(os.path.join(SHOTS, "02_1F.png"), scale=1)
seen, cut = reachable()
say("1F reachable", len(seen), "cut off", sorted(cut))
ok.append(("1F nothing cut off", not cut))
goto(8, 6)
ok.append(("1F talk receptionist", talk("LEFT", "02b_1F_receptionist.png")))
goto(10, 11)
ok.append(("1F talk guard", talk("DOWN", "02c_1F_guard.png")))
goto(2, 4)
e.press("UP", hold=16, after=150)
e.frames(40)
say("lift from 1F:", where())
ok.append(("1F into the lift", pos(e)[2:] == (27, 3)))
e.shot(os.path.join(SHOTS, "03_lift.png"), scale=1)
seen, cut = reachable()
ok.append(("lift nothing cut off", not cut))

# -------------------------------------------------- to 2F (from 1F: cursor on 1F, row 2 -> row 1)
ride(0, 1, "from1F")
ok.append(("lift 1F -> 2F", pos(e)[2:] == (27, 1)))
e.frames(30)
e.shot(os.path.join(SHOTS, "04_2F.png"), scale=1)
seen, cut = reachable()
say("2F reachable", len(seen), "cut off", sorted(cut))
ok.append(("2F nothing cut off", not cut))
goto(17, 7)
ok.append(("2F talk news presenter across the desk", talk("UP", "04b_2F_news_presenter.png")))
goto(10, 8)
ok.append(("2F talk sound engineer", talk("UP", "04c_2F_sound_engineer.png")))
goto(2, 4)
e.press("UP", hold=16, after=150)
e.frames(40)
ok.append(("2F into the lift", pos(e)[2:] == (27, 3)))

# -------------------------------------------------- to 3F (cursor on 2F, row 1 -> row 0)
ride(0, 1, "from2F")
ok.append(("lift 2F -> 3F", pos(e)[2:] == (27, 2)))
e.frames(30)
e.shot(os.path.join(SHOTS, "05_3F.png"), scale=1)
seen, cut = reachable()
say("3F reachable", len(seen), "cut off", sorted(cut))
ok.append(("3F nothing cut off", not cut))
goto(9, 9)
ok.append(("3F talk director", talk("UP", "05b_3F_director.png")))
goto(16, 4)
ok.append(("3F talk news editor", talk("RIGHT", "05c_3F_news_editor.png")))
goto(2, 4)
e.press("UP", hold=16, after=150)
e.frames(40)
ok.append(("3F into the lift", pos(e)[2:] == (27, 3)))

# -------------------------------------------------- back down: 3F -> 2F -> 1F (cursor on 3F, row 0)
ride(1, 0, "from3F_to2F")
ok.append(("lift 3F -> 2F", pos(e)[2:] == (27, 1)))
goto(2, 4)
e.press("UP", hold=16, after=150)
e.frames(40)
ride(1, 0, "from2F_to1F")
ok.append(("lift 2F -> 1F", pos(e)[2:] == (27, 0)))
# the lift's Exit does nothing and leaves you in the car
goto(2, 4)
e.press("UP", hold=16, after=150)
e.frames(40)
assert goto(2, 3)
face("UP")
e.press("A", after=60)
for _ in range(3):
    e.press("DOWN", after=10)
e.press("A", after=40)
e.frames(30)
ok.append(("lift Exit stays in the car, controls free", pos(e)[2:] == (27, 3) and not locked()))
goto(2, 6)
e.press("DOWN", hold=16, after=150)
e.frames(40)
ok.append(("Exit then mat goes back to 1F", pos(e)[2:] == (27, 0)))

# -------------------------------------------------- out to Bura, then House1 at its new door
goto(7, 13)
e.press("DOWN", hold=16, after=200)
e.frames(60)
say("out:", where())
ok.append(("walked out to Bura", pos(e)[2:] == (7, 18) and pos(e)[:2] in ((6, 27), (6, 28))))
e.frames(30)
e.shot(os.path.join(SHOTS, "06_bura_after.png"), scale=1)
goto(13, 28)
e.press("UP", hold=16, after=220)
say("House1:", where())
ok.append(("House1 by its new door", pos(e)[2:] != (7, 18)))
e.press("DOWN", hold=16, after=220)
e.frames(40)
say("out of House1:", where())
ok.append(("House1 back out at (13, 28)", pos(e)[2:] == (7, 18) and pos(e)[:2] == (13, 28)))

# -------------------------------------------------- Route 309, looking back at the studio across the border
goto(0, 19) or goto(0, 16)
e.press("LEFT", hold=16, after=40)
e.press("LEFT", hold=16, after=40)
e.frames(60)
say("Route 309:", where())
e.shot(os.path.join(SHOTS, "07_route309_border.png"), scale=1)

say()
for k, v in ok:
    say("%-48s %s" % (k, "OK" if v else "FAIL"))
open(os.path.join(HERE, "result.txt"), "w").write("\n".join(log) + "\n")
e.close()
