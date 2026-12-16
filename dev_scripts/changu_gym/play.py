"""Play the Gym's best route in the headless emulator, button by button, and compare the live map with the plan on the way.

usage: .venv/bin/python -B dev_scripts/changu_gym/play.py <harness rom, without .gba> <folder for pictures> [route|full]
route: the Trainers stand down, and every step is the solver's. full: every Trainer who sees you battles, then Larry, then the Badge's effects.
Battles are fought with the enemy's HP set to 1 and yours topped up: it tests the scripts, not the balance.
The ROM comes from dev_scripts/mgba_headless/harness_build.sh. Port 2345: only one emulator at a time."""
import os
import struct
import subprocess
import sys
import tempfile
import time

import plan_a2 as A
import install as I

ROOT = I.ROOT
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "mgba_headless"))
from gba import Emu  # noqa: E402

PASS = {p: i + 1 for i, p in enumerate(I.PASSES)}
DIR = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}


def constants(exprs):
    """numbers the compiler works out (offsets, map ids, flags)"""
    src = '#include "global.h"\n#include "constants/maps.h"\n#include "constants/flags.h"\n#include "constants/vars.h"\n#include "constants/opponents.h"\n#include "constants/trainers.h"\n#include "battle.h"\n#include "pokemon.h"\n'
    src += "".join("char a%d[(%s) + 1];\n" % (i, e) for i, e in enumerate(exprs))
    with tempfile.TemporaryDirectory() as d:
        open(d + "/c.c", "w").write(src)
        cmd = "arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD -std=gnu17 -mthumb -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fcommon -S -o %s/c.s %s/c.c" % (d, d)
        subprocess.run(cmd.split(), cwd=ROOT, check=True, capture_output=True)
        out = {}
        for l in open(d + "/c.s"):
            if ".comm" in l:
                n, size = l.split(".comm")[1].split(",")[:2]
                out[int(n.strip()[1:])] = int(size) - 1
    return [out[i] for i in range(len(exprs))]


class Game:
    def __init__(self, rom, shots):
        self.shots, self.n = shots, 0
        f = [I.ident(k) for k in I.FLOORS]
        c = constants(["MAP_" + k for k in f] + ["offsetof(struct SaveBlock1, flags)", "offsetof(struct SaveBlock1, vars)", "TRAINER_FLAGS_START", "VAR_CHANGU_GYM_PASSES",
                                                "VARS_START", "FLAG_BADGE07_GET", "TRAINER_JIA_WEI", "TRAINER_RAJAN", "TRAINER_ZHEN_YU", "TRAINER_SYAFIQ",
                                                "TRAINER_XIN_YI", "TRAINER_SURESH", "TRAINER_WEE_KIAT", "TRAINER_BOON_HUAT", "TRAINER_LEADER_LARRY",
                                                "sizeof(struct BattlePokemon)", "offsetof(struct BattlePokemon, hp)", "offsetof(struct BattlePokemon, maxHP)",
                                                "offsetof(struct BattlePokemon, status1)", "sizeof(struct ObjectEvent)", "offsetof(struct ObjectEvent, currentCoords)",
                                                "offsetof(struct ObjectEvent, localId)", "OBJECT_EVENTS_COUNT", "offsetof(struct BattlePokemon, pp)"])
        self.pp = c[29]
        self.larry = c[20]
        self.bmon, self.hp, self.maxhp, self.status = c[21:25]
        self.osize, self.ocoords, self.olocal, self.ocount = c[25:29]
        self.maps = {m: k for k, m in zip(I.FLOORS, c[:6])}
        self.ids = {k: m for m, k in self.maps.items()}
        self.flags, self.vars, self.tflags, self.var, v0, self.badge = c[6:12]
        self.var -= v0
        self.trainers = c[12:20]
        for _ in range(240):                           # somebody else's emulator may be on the port: wait for it, never stop it
            if subprocess.run(["lsof", "-nP", "-iTCP:2345"], capture_output=True).returncode:
                break
            time.sleep(5)
        else:
            raise SystemExit("port 2345 is still in use")
        e = self.e = Emu(rom + ".gba", rom + ".elf")
        e.frames(400), e.press("START", after=120), e.press("SELECT", after=400)
        for _ in range(60):
            if self.overworld():
                break
            e.press("A", after=30)
        print("booted at", self.pos())

    def overworld(self):
        return self.e.r32("gMain+4") & ~1 == self.e.sym("CB2_Overworld") & ~1

    def locked(self):
        return self.e.r8("sLockFieldControls")

    def pos(self):
        sb = self.e.r32("gSaveBlock1Ptr")
        x, y, g, n = struct.unpack("<hhBB", self.e.read(sb, 6))
        return self.maps.get(n | g << 8, (g, n)), (x, y)

    def flag(self, f, value=None):
        a = self.e.r32("gSaveBlock1Ptr") + self.flags + f // 8
        b = self.e.r8(a)
        if value is not None:
            self.e.w8(a, b | 1 << f % 8 if value else b & ~(1 << f % 8))
        return b >> f % 8 & 1

    def passes(self):
        return self.e.r16(self.e.r32("gSaveBlock1Ptr") + self.vars + 2 * self.var)

    def warp(self, f, x, y):
        """a debug warp by coordinates: SetWarpDestination's own variables, then the map load"""
        import boot
        m = self.ids[f]
        boot.warp(self.e, m >> 8, m & 255, 0)
        self.wait()

    def shot(self, name):
        self.n += 1
        self.e.shot(os.path.join(self.shots, "%02d_%s.png" % (self.n, name)))

    def wait(self, most=600):
        """until the overworld runs, nothing is fading and the player is free"""
        for _ in range(most // 8):
            if self.overworld() and not self.locked() and not self.e.r8("gPaletteFade+7") & 0x80:
                return
            self.e.frames(8)
        raise SystemExit("still busy at %s" % (self.pos(),))

    def talk(self, before=None):
        """A through a conversation, YES to every question"""
        self.e.press("A", after=20)
        assert self.locked(), "nothing to talk to at %s" % (self.pos(),)
        for i in range(120):
            if not self.locked():
                return
            if before:
                before(i)
            self.e.press("A", after=16)
        raise SystemExit("the script never ended")

    def talk_on(self):
        for _ in range(60):
            if not self.locked():
                return
            self.e.press("A", after=16)
        raise SystemExit("the script never ended")

    def people(self):
        raw = self.e.read(self.e.sym("gObjectEvents"), self.osize * self.ocount)
        out = set()
        for i in range(1, self.ocount):
            o = raw[i * self.osize:][:self.osize]
            if o[0] & 1 and o[self.olocal] < 100:     # the follower walks through
                x, y = struct.unpack("<hh", o[self.ocoords:self.ocoords + 4])
                out.add((x - 7, y - 7))
        return out

    def fight(self, name):
        """from the moment a Trainer stops you (or you talk to them) until you are free again"""
        mons, seen = self.e.sym("gBattleMons"), False
        for i in range(3000):
            if self.overworld():
                if not self.locked():
                    self.e.frames(20)
                    if not self.locked():
                        assert seen, name + ": no battle"
                        return
            elif self.e.r32("gMain+4") & ~1 == self.e.sym("BattleMainCB2") & ~1:
                if not seen:
                    self.e.frames(160)
                    self.shot("battle_" + name)
                seen = True
                if self.e.r16(mons + self.bmon + self.hp) > 1:
                    self.e.w16(mons + self.bmon + self.hp, 1)
                if self.e.r16(mons + self.maxhp):
                    self.e.w16(mons + self.hp, 999), self.e.w16(mons + self.maxhp, 999), self.e.write(mons + self.status, bytes(4)), self.e.write(mons + self.pp, bytes([5] * 4))
            elif i % 7 == 6:
                self.e.press("B", after=20)
            self.e.press("A", after=14)
        raise SystemExit("the battle with %s never ended" % name)

    def face(self, d):
        self.e.press(d, hold=2, after=14)

    def step(self, d):
        f, p = self.pos()
        for _ in range(6):
            self.e.press(d, hold=8, after=12)
            g, q = self.pos()
            if (g, q) != (f, p):
                return
        raise SystemExit("can't walk %s from %dF %s" % (d, f, p))

    def live(self, fl):
        """the collision map as the game has it"""
        w, h, ptr = struct.unpack("<iiI", self.e.read(self.e.sym("gBackupMapLayout"), 12))
        raw = struct.unpack("<%dH" % (w * h), self.e.read(ptr, w * h * 2))
        return {(x, y): not raw[x + 7 + (y + 7) * w] >> 10 & 3 for y in range(fl.h) for x in range(fl.w)}


def code(on):
    return sum(PASS[p] << 3 * k for k, p in enumerate(on))


def check_floor(g, fs, f, worn, on):
    fl = fs[f]
    people = {(t[1], t[2]) for t in fl.trainers}
    clerks = {(p[1], p[2]) for p in fl.people}
    shut = A.shut(fl, worn, on)
    want = {(x, y): ((x, y) in people | clerks or fl.walkable((x, y), shut) or (x, y) in fl.stairs) and (x, y) != fl.lift for y in range(fl.h) for x in range(fl.w)}
    got = g.live(fl)
    bad = [p for p in want if want[p] != got[p]]
    assert not bad, "%dF: the game and the plan differ at %s" % (f, bad[:8])


def ride(g, worn, now, to):
    stops = [f for f in (6, 5, 4, 3, 2, 1) if f != now and (f == 1 or f in A.RIGHTS[worn])]
    g.face("UP")
    g.e.press("A", after=260)                          # the message, then the list
    for _ in range(stops.index(to)):
        g.e.press("DOWN", after=8)
    return stops


def route(g):
    fs = A.floors()
    path, _, _ = A.solve(fs)
    for t in g.trainers:
        g.flag(g.tflags + t, 1)
    g.warp(1, 0, 0)
    print("warped to", g.pos())
    g.shot("lobby")
    walk_to(g, I.lobby(), (3, 7)), g.face("UP")
    g.talk()
    assert g.passes() == code(path[0][3]), "Reception: %#x" % g.passes()
    walk_to(g, I.lobby(), (3, 2))
    steps = swaps = rides = 0
    for a, b in zip(path, path[1:]):
        f, p, worn, on = a
        if b[0] != f:
            lift = f == 1 or p == (fs[f].lift[0], 2) and (b[0] in (1, 6) or b[1] == (fs[b[0]].lift[0], 2))
            if lift:
                ride(g, worn, f, b[0])
                g.shot("lift_from_%dF" % f)
                g.e.press("A", after=30)
                rides += 1
            else:
                g.e.press("UP", hold=16, after=30)
            g.e.frames(60), g.wait()
            want = b[1] if b[0] not in (1, 6) else {1: (3, 2), 6: (11, 3)}[b[0]]
            for _ in range(20):
                if g.pos() == (b[0], want):
                    break
                g.e.frames(10)
            assert g.pos() == (b[0], want), "%s, not %dF %s" % (g.pos(), b[0], want)
            if b[0] in fs:
                check_floor(g, fs, b[0], b[2], b[3])
        elif b[2] != worn:
            g.face("UP")
            g.talk(lambda i: i == 3 and g.shot("swap"))
            swaps += 1
            assert g.passes() == code(b[3]), "swap %d: %#x, not %#x" % (swaps, g.passes(), code(b[3]))
            check_floor(g, fs, f, b[2], b[3])
            g.shot("after_swap_%d" % swaps)
            print("swap %d on %dF: %s -> %s, doors as planned" % (swaps, f, worn, b[2]))
        else:
            g.step(DIR[b[1][0] - p[0], b[1][1] - p[1]])
            assert g.pos() == (f, b[1]), "%s, not %s" % (g.pos(), b[:2])
            steps += 1
    g.shot("larrys_floor")
    print("reached %s: %d steps, %d swaps, %d lift rides" % (g.pos(), steps, swaps, rides))


def walk_to(g, fl, goal, shut=(), fought=None):
    """step by step round whoever stands in the way now; anybody who stops you gets their battle"""
    from plans import route as r, walk
    while g.pos()[1] != goal:
        here = g.pos()[1]
        way = walk(fl, here, shut, g.people())
        assert goal in way, "no way from %s to %s past %s" % (here, goal, g.people())
        n = r(way, goal)[1]
        g.step(DIR[n[0] - here[0], n[1] - here[1]])
        g.e.frames(10)
        if g.locked():
            assert fought is not None, "stopped at %s" % (g.pos(),)
            g.fight("%dF_%d" % (fl.n, len(fought)))
            fought.append(g.pos())
            print("   battle at %s" % (g.pos(),))


def full(g):
    fs = A.floors()
    for fl in fs.values():
        fl.solid -= {(t[1], t[2]) for t in fl.trainers}
    path, _, _ = A.solve(A.floors())
    for k in range(6):
        g.flag(g.badge - 6 + k, 1)                     # so the Pokemon obey
    g.e.press("R", "START", after=60)                  # debug menu: Party, Set Club Party (a quickstart save has no Pokemon)
    for k in (2, 10):
        for _ in range(k):
            g.e.press("DOWN", after=8)
        g.e.press("A", after=40)
    while g.locked():
        g.e.press("B", after=20)
    assert g.e.r8("gPartiesCount"), "no party"
    g.warp(1, 0, 0)
    lobby = I.lobby()
    walk_to(g, lobby, (3, 2)), g.face("UP")
    g.e.press("A", after=200), g.shot("lift_without_a_pass"), g.talk_on()
    walk_to(g, lobby, (3, 7)), g.face("UP"), g.talk()
    walk_to(g, lobby, (3, 2))
    fought, swaps, first = [], 0, True
    for a, b in zip(path, path[1:]):
        f, p, worn, on = a
        if b[0] == f and b[2] == worn:
            continue
        if f in fs:
            walk_to(g, fs[f], p, A.shut(fs[f], worn, on), fought)
        if b[0] != f:
            if f == 1 or p == (fs[f].lift[0], 2) and (b[0] in (1, 6) or b[1] == (fs[b[0]].lift[0], 2)):
                if first and f == 2:                   # the register, and the doors opening, once
                    stops = ride(g, worn, f, 1)
                    g.e.press("DOWN", after=8), g.e.press("A", after=200), g.shot("register")
                    g.e.press("A", after=200), g.shot("register_2"), g.e.press("A", after=200), g.e.press("A", after=200), g.e.press("A", after=260)
                    g.e.press("B", after=40), g.wait()
                ride(g, worn, f, b[0])
                g.e.press("A", after=4)
                if first and f == 2:
                    for k in range(14):
                        g.e.frames(8), g.shot("lift_opens_%02d" % k)
                    first = False
            else:
                g.e.press("UP", hold=16, after=30)
            g.e.frames(60), g.wait()
            assert g.pos()[0] == b[0]
        else:
            g.face("UP"), g.talk()
            swaps += 1
            assert g.passes() == code(b[3])
            if swaps == 1:                             # a locked door, from the 2F opening
                walk_to(g, fs[2], (5, 13), A.shut(fs[2], b[2], b[3]), fought)
                g.face("DOWN"), g.e.press("A", after=260), g.shot("locked_door"), g.talk_on()
    print("on %dF after %d swaps and %d battles" % (g.pos()[0], swaps, len(fought)))
    walk_to(g, I.top(), (7, 4)), g.face("LEFT"), g.e.press("A", after=20)
    g.fight("larry")
    assert g.flag(g.badge) and all(g.flag(g.tflags + t) for t in g.trainers), "the Badge or the Trainers' flags"
    g.shot("after_larry")
    g.e.press("A", after=120), g.shot("larry_again"), g.talk_on()
    walk_to(g, I.top(), (11, 3)), g.face("UP"), g.e.press("A", after=260), g.shot("lift_with_the_badge")
    for _ in range(3):
        g.e.press("DOWN", after=8)
    g.e.press("A", after=90), g.wait()
    live = g.live(fs[2])
    assert g.pos()[0] == 2 and all(live[x + 1, y + j] for x, y, _ in fs[2].doors for j in (0, 1)), "the doors after the Badge"
    walk_to(g, fs[2], (25, 5)), g.shot("2F_with_the_badge"), g.face("UP")
    walk_to(g, fs[2], (4, 2)), g.face("UP"), g.e.press("A", after=260)
    for _ in range(4):
        g.e.press("DOWN", after=8)
    g.e.press("A", after=90), g.wait()
    assert g.pos() == (1, (3, 2))
    walk_to(g, lobby, (8, 13)), g.e.press("DOWN", hold=16, after=120), g.wait()
    g.shot("outside")
    print("Badge, open doors, lift to every floor, and out at", g.pos())


if __name__ == "__main__":
    os.makedirs(sys.argv[2], exist_ok=True)
    g = Game(sys.argv[1], sys.argv[2])
    try:
        (full if sys.argv[3:] == ["full"] else route)(g)
    except BaseException:
        g.shot("stopped_here")
        raise
    finally:
        g.e.close()
