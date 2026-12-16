"""Play the installed Gym in the headless emulator, button by button. After every switch the whole live map, lights and walls, is compared
with the sheets' own drawing of that board.

usage: GRID=<solver> .venv/bin/python -B dev_scripts/senoko_gym/play.py <copy of the repo, built> <folder for pictures> harness|route|full|extras|wander|film
harness: adds gHarnessKeys to the copy's src/main.c and builds it. Never run that on the project itself.
route:   the Trainers stand down; the solver's shortest way from the door to Mo.
full:    the same with every Trainer battled, then Mo, the Badge, every light on, and the walk back to the door.
extras:  no power to spare, saving and loading, the guide's reset, leaving, another go after the Badge, losing a battle.
wander:  switches picked at random; no switch may cut where you stand, and the guide can be reached again at the end.
film:    the first two switches, as mockups/14_mini_tosa_in_game.gif (4 MB, not in git). Pictures named as in sheets_c.py come from route and extras.
Battles are fought with the enemy's HP set to 1 and yours topped up: it tests the scripts, not the balance.
Port 2345, one emulator at a time: it waits for its turn and only ever closes its own."""
import os
import random
import struct
import subprocess
import sys
import tempfile
import time

import kit
import tosa

from PIL import Image

ROOT, OUT, MODE = os.path.abspath(sys.argv[1]), sys.argv[2], sys.argv[3]
sys.path[:0] = [os.path.join(kit.ROOT, "dev_scripts", d) for d in ("mgba_headless", "rail_tileset")]
from gba import Emu  # noqa: E402
import boot  # noqa: E402
import tsio  # noqa: E402

TRAINERS = ("NIZAM", "HUI_MIN", "VELU", "DANIAL", "KOK_WAI")
D = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}
SAVE = 5                                                   # MENU_ACTION_SAVE, src/start_menu.c
ALL = set(range(12))
t = tosa.Tosa()


def harness():
    if ROOT == kit.ROOT:
        raise SystemExit("not in the project: give it a copy")
    f = os.path.join(ROOT, "src/main.c")
    s = open(f).read()
    if "gHarnessKeys" not in s:
        old = "static void ReadKeys(void)\n{\n    u16 keyInput = REG_KEYINPUT ^ KEYS_MASK;"
        assert old in s
        open(f, "w").write(s.replace(old, "EWRAM_DATA volatile u16 gHarnessKeys = 0;\nstatic void ReadKeys(void)\n{\n    u16 keyInput = (REG_KEYINPUT ^ KEYS_MASK) | gHarnessKeys;"))
    subprocess.run(["make", "-j8"], cwd=ROOT, check=True, capture_output=True)


def constants(exprs):
    src = "".join('#include "%s"\n' % h for h in ("global.h", "constants/maps.h", "constants/flags.h", "constants/vars.h", "constants/opponents.h", "constants/trainers.h", "battle.h", "pokemon.h"))
    src += "".join("char a%d[(%s) + 1];\n" % (i, e) for i, e in enumerate(exprs))
    with tempfile.TemporaryDirectory() as d:
        open(d + "/c.c", "w").write(src)
        subprocess.run(("arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD -std=gnu17 -mthumb -mabi=apcs-gnu -mtune=arm7tdmi "
                        "-march=armv4t -fcommon -S -o %s/c.s %s/c.c" % (d, d)).split(), cwd=ROOT, check=True, capture_output=True)
        out = {}
        for l in open(d + "/c.s"):
            if ".comm" in l:
                n, size = l.split(".comm")[1].split(",")[:2]
                out[int(n.strip()[1:])] = int(size) - 1
    return [out[i] for i in range(len(exprs))]


class Game:
    def __init__(self):
        c = constants(["offsetof(struct SaveBlock1, flags)", "offsetof(struct SaveBlock1, vars)", "TRAINER_FLAGS_START", "FLAG_BADGE05_GET", "VAR_TEMP_0 - VARS_START", "MAP_SENOKO_CITY_GYM", "MAP_SENOKO_CITY",
                       "sizeof(struct BattlePokemon)", "offsetof(struct BattlePokemon, hp)", "offsetof(struct BattlePokemon, maxHP)", "offsetof(struct BattlePokemon, status1)", "offsetof(struct BattlePokemon, pp)",
                       "sizeof(struct ObjectEvent)", "offsetof(struct ObjectEvent, currentCoords)", "offsetof(struct ObjectEvent, localId)", "OBJECT_EVENTS_COUNT",
                       "sizeof(struct Pokemon)", "offsetof(struct Pokemon, hp)"] + ["TRAINER_" + n for n in TRAINERS])
        self.flags, self.vars, self.tflags, self.badge, self.temp, self.gym, self.city, self.bmon, self.hp, self.maxhp, self.status, self.pp, self.osize, self.ocoords, self.olocal, self.ocount, self.psize, self.php = c[:18]
        self.trainers = dict(zip(c[18:], TRAINERS))
        self.pair = tsio.Pair("primary/general", "secondary/senoko_gym")
        self.lit, self.on, self.checks, self.walked, self.fought, self.losing = {8}, set(), 0, 0, [], False
        while subprocess.run(["lsof", "-nP", "-iTCP:2345"], capture_output=True).returncode == 0 or subprocess.run(["pgrep", "-x", "mgba-rom-test-mac"], capture_output=True).stdout:
            time.sleep(5)                                  # somebody else's emulator: wait for it, never stop it
        e = self.e = Emu(ROOT + "/pokeemerald.gba", ROOT + "/pokeemerald.elf")
        e.frames(400), e.press("START", after=120), e.press("SELECT", after=400)
        for _ in range(60):
            if self.overworld():
                break
            e.press("A", after=30)

    # ---- looking
    def overworld(self):
        return self.e.r32("gMain+4") & ~1 == self.e.sym("CB2_Overworld") & ~1

    def locked(self):
        return self.e.r8("sLockFieldControls")

    def where(self):
        x, y, g, n = struct.unpack("<hhBB", self.e.read(self.e.r32("gSaveBlock1Ptr"), 6))
        return n | g << 8, x, y

    def at(self):
        m, x, y = self.where()
        assert m == self.gym, "not in the Gym but at %s" % ((m >> 8, m & 255, x, y),)
        return x, y

    def people(self):
        raw = self.e.read(self.e.sym("gObjectEvents"), self.osize * self.ocount)
        return sorted(raw[i * self.osize + self.olocal] for i in range(self.ocount) if raw[i * self.osize] & 1)

    def flag(self, f, value=None):
        a = self.e.r32("gSaveBlock1Ptr") + self.flags + f // 8
        b = self.e.r8(a)
        if value is not None:
            self.e.w8(a, b | 1 << f % 8 if value else b & ~(1 << f % 8))
        return b >> f % 8 & 1

    def shot(self, name, k=3):
        self.e.shot(os.path.join(OUT, name + ".png"), k)

    def board(self):
        """the live map against the drawing, the two variables, and who is about"""
        a = self.e.r32("gSaveBlock1Ptr") + self.vars + 2 * self.temp
        wheel = sorted(t.wheel)
        got = {i for i in ALL if self.e.r16(a) >> i & 1}, {n for k, n in enumerate(wheel) if self.e.r16(a + 2) >> k & 1}
        assert got == (self.lit, self.on), "the game says %s, not %s" % (got, (self.lit, self.on))
        w, h, p = struct.unpack("<iiI", self.e.read(self.e.sym("gBackupMapLayout"), 12))
        raw = struct.unpack("<%dH" % (w * h), self.e.read(p, 2 * w * h))
        im = Image.new("RGB", (tosa.W * 16, tosa.H * 16))
        g, u, o = t.layers(self.lit, self.on)
        g.alpha_composite(u), g.alpha_composite(o)
        shut, bad = {c for c, (p, q, _) in t.gates.items() if not (p in self.lit and q in self.lit)}, set()
        for y in range(tosa.H):
            for x in range(tosa.W):
                m = raw[(y + 7) * w + x + 7]
                self.pair.render_meta(im, m & 0x3FF, x * 16, y * 16)
                if bool(m >> 10 & 3) != ((x, y) not in t.walk or (x, y) in shut):
                    bad.add((x, y, "wall"))
        a, b = im.tobytes(), g.convert("RGB").tobytes()
        bad |= {(i // 3 % im.width // 16, i // 3 // im.width // 16) for i, (p, q) in enumerate(zip(a, b)) if p >> 3 != q >> 3}
        assert not bad, "the board differs at %s" % sorted(bad, key=str)[:8]
        home = [n for n, *_ in tosa.TRAINERS] + [3]
        for k in self.people():
            assert not 1 <= k <= 6 or home[k - 1] in self.lit, "object %d is about in the dark" % k
        self.checks += 1

    # ---- doing
    def wait(self, most=1500):
        quiet = 0
        for _ in range(most // 4):
            quiet = quiet + 1 if self.overworld() and not self.locked() and not self.e.r8("gPaletteFade+7") & 0x80 else 0
            if quiet > 2:
                return
            self.e.frames(4)
        self.shot("busy")
        raise SystemExit("still busy at %s" % (self.where(),))

    def fight(self, name):
        mons, seen = self.e.sym("gBattleMons"), False
        for i in range(5000):
            if self.overworld():
                if not self.locked():
                    self.e.frames(20)
                    if not self.locked():
                        assert seen, name + ": no battle"
                        return
            elif self.e.r32("gMain+4") & ~1 == self.e.sym("BattleMainCB2") & ~1:
                if not seen:
                    self.e.frames(160), self.shot("battle_" + name)
                seen = True
                me, foe = mons, mons + self.bmon
                if self.losing:
                    me, foe = foe, me
                if self.e.r16(foe + self.hp) > 1:
                    self.e.w16(foe + self.hp, 1)
                if self.e.r16(me + self.maxhp):
                    self.e.w16(me + self.hp, 999), self.e.w16(me + self.maxhp, 999), self.e.write(me + self.status, bytes(4)), self.e.write(me + self.pp, bytes([5] * 4))
            elif i % 7 == 6:
                self.e.press("B", after=20)
            self.e.press("A", after=14)
        raise SystemExit("the battle with %s never ended" % name)

    def step(self, b):
        a = self.at()
        d = D[b[0] - a[0], b[1] - a[1]]
        for _ in range(5):
            self.e.press(d, hold=14, after=4)
            if self.at() == b:
                break
            assert not self.locked(), "stopped at %s" % (a,)
        else:
            self.shot("stuck")
            raise SystemExit("stuck at %s going to %s" % (self.at(), b))
        self.walked += 1
        self.e.frames(6)
        if self.locked():                                  # a Trainer has seen you
            before = {n for n in self.trainers if self.flag(self.tflags + n)}
            self.fight("trainer_%d" % (len(self.fought) + 1))
            new = [self.trainers[n] for n in self.trainers if self.flag(self.tflags + n) and n not in before]
            assert len(new) == 1 and self.at() == b, (new, self.at())
            self.fought += new
            print("    battled", new[0], "at", b, flush=True)
            self.board()

    def go(self, goal):
        d = t.reach(goal, self.lit, t.npc | {t.mo, GUIDE})
        assert self.at() in d, "no way from %s to %s" % (self.at(), goal)
        while self.at() != goal:
            x, y = self.at()
            self.step(min(((x + i, y + j) for i, j in D if (x + i, y + j) in d), key=lambda c: d[c]))

    def face(self, d="UP"):
        self.e.frames(16), self.e.press(d, hold=4, after=16)

    def switch(self, n, m, pictures=()):
        """to the switch in n that feeds m, and press it"""
        c = next(c for c, v in t.cab.items() if v == (n, m))
        self.go((c[0], c[1] + 1)), self.face()
        room = t.sup + len(self.on) - sum(t.rooms[i]["mw"] for i in self.lit)
        self.e.press("A", after=320)
        if m not in self.lit and t.rooms[m]["mw"] > room:
            self.shot("refused")
            self.e.press("A", after=60), self.wait()
            self.board()
            return False
        if "question" in pictures:
            self.shot("question")
        self.e.press("A", after=20)
        if "pan" in pictures:
            self.e.frames(66), self.shot("pan")
        self.wait()
        self.lit ^= {m}
        self.e.frames(4), self.board()
        return True

    def turbine(self, n):
        x, y = t.wheel[n]
        self.go((x, y + 1)), self.face()
        self.e.press("A", after=320), self.e.press("A", after=60), self.wait()
        self.on |= {n}
        self.board()

    def enter(self):
        boot.warp(self.e, self.gym >> 8, self.gym & 255, 0)
        self.wait(), self.e.frames(30)
        self.lit, self.on = (set(ALL), {0, 4}) if self.flag(self.badge) else ({8}, set())
        self.board()

    def stand_down(self):
        for n in self.trainers:
            self.flag(self.tflags + n, 1)

    def party(self):
        for k in range(4):
            self.flag(self.badge - 4 + k, 1)               # so the Pokemon obey
        self.e.press("R", "START", after=60)               # debug menu: Party, Set Club Party (a quickstart save has no Pokemon)
        for k in (2, 10):
            for _ in range(k):
                self.e.press("DOWN", after=8)
            self.e.press("A", after=40)
        while self.locked():
            self.e.press("B", after=20)
        assert self.e.r8("gPartiesCount"), "no party"

    def way(self, most=99, pictures=True):
        """the solver's shortest way; stops beside Mo, or after that many switches"""
        n = 0
        for what, mw, lit, path in t.steps()[0]:
            if what == "walk to Mo":
                self.go((t.mo[0], t.mo[1] + 1))
                break
            a, _, b = what.partition(" from ") if " from " in what else what.partition(" at ")
            i = tosa.NAME.index(b)
            if a == "turbine":
                self.turbine(i)
            else:
                assert self.switch(i, tosa.NAME.index(a.split(" ", 1)[1]), ("question", "pan") if not n else ())
            assert self.lit == set(lit)
            n += 1
            print("%2d %-28s board right, at %s, people %s" % (n, what, self.at(), self.people()), flush=True)
            if pictures:
                self.shot("s%02d" % n)
            if n == most:
                break
        return n

    def out(self):
        self.go((5, tosa.DESK[3]))
        for _ in range(6):
            self.e.press("DOWN", hold=14, after=40)
            if self.where()[0] != self.gym:
                break
        self.wait()
        assert self.where()[0] == self.city, self.where()


GUIDE = (tosa.DESK[0] + 4, tosa.DESK[1] + 1)


def route(g):
    g.stand_down(), g.enter(), g.shot("start")
    n = g.way()
    g.e.frames(20), g.shot("end")
    print("%d switches, %d steps, beside Mo" % (n, g.walked))


def full(g):
    g.party(), g.enter(), g.way(pictures=False)
    print("battled on the way:", g.fought)
    g.face(), g.e.press("A", after=30)
    assert g.locked(), "Mo says nothing"
    g.fight("Mo")
    assert g.flag(g.badge) and all(g.flag(g.tflags + n) for n in g.trainers), "the Badge or the Trainers' flags"
    g.lit, g.on = set(ALL), {0, 4}
    g.board(), g.shot("after_mo")
    print("the Badge is yours and every light is on; at", g.at())
    was = g.walked
    g.out(), g.shot("outside")
    print("walked straight out, %d steps" % (g.walked - was))


def guide(g, yes=True, name=None):
    g.go((GUIDE[0] - 1, GUIDE[1])), g.face("RIGHT")
    g.e.press("A", after=60)
    for _ in range(30):
        if not g.locked():
            break
        g.e.frames(90)
        if name:
            g.shot(name)
            name = None
        g.e.press("A" if yes else "B", after=30)
    g.wait()


def extras(g):
    g.party(), g.stand_down(), g.enter()
    guide(g, name="guide"), g.board()
    g.way(3, pictures=False)
    assert not g.switch(4, 7), "Juran should be refused"
    print("no power to spare: refused, nothing changed")
    g.e.frames(60), g.shot("before_saving")
    before = g.at(), [k for k in g.people() if k <= 7]
    e = g.e
    e.press("START", after=40)
    for _ in range(9):
        if e.r8("sStartMenuCursorPos") == list(e.read(e.sym("sCurrentStartMenuActions"), 9)).index(SAVE):
            break
        e.press("DOWN", after=12)
    e.press("A", after=90)
    for _ in range(6):
        e.press("A", after=90)
    e.frames(200), g.wait()
    e.press("A", "B", "START", "SELECT", hold=10, after=500)
    for i in range(40):
        e.press("START" if i < 3 else "A", after=90)
        if g.overworld():
            break
    g.wait(), e.frames(60), g.shot("after_loading")
    assert (g.at(), [k for k in g.people() if k <= 7]) == before, "after loading: %s %s, not %s" % (g.at(), g.people(), before)
    g.board()
    g.turbine(4)
    print("saved in the middle, loaded, the same board, and it still works")
    guide(g, yes=False), g.board()
    guide(g, name="guide_reset")
    g.lit, g.on = {8}, set()
    g.board(), g.shot("after_reset")
    print("the guide: No changes nothing, Yes resets the board")
    g.way(2, pictures=False), g.out()
    e.press("UP", hold=20, after=200), g.wait()
    g.lit, g.on = {8}, set()
    g.board()
    print("out and in again: reset")
    # losing
    for n in g.trainers:
        g.flag(g.tflags + n, 0)
    g.losing, seen = True, False
    for k in range(1, 6):                                  # only the first Pokemon can fight
        e.w16(e.sym("gParties") + k * g.psize + g.php, 0)
    g.switch(8, 9)
    try:
        g.go((16, 26))
    except AssertionError:
        seen = True
    g.losing = False
    g.e.frames(200)
    for _ in range(40):
        if g.overworld() and not g.locked():
            break
        g.e.press("A", after=40)
    assert seen and g.where()[0] != g.gym and not any(g.flag(g.tflags + n) for n in g.trainers), "lost, but at %s" % (g.where(),)
    g.shot("after_losing")
    print("losing takes you out of the Gym, to", g.where())
    g.stand_down(), g.enter()
    print("and the board is back at its start")
    # another go
    g.flag(g.badge, 1), g.enter(), g.shot("after_badge")
    c = next(c for c, v in t.cab.items() if v == (8, 9))
    g.go((c[0], c[1] + 1)), g.face(), e.press("A", after=320), g.shot("switch_after_badge"), e.press("A", after=60), g.wait(), g.board()
    guide(g, name="guide_after_badge")
    g.lit, g.on = {8}, set()
    g.board(), g.way(1, pictures=False)
    g.out(), e.press("UP", hold=20, after=200), g.wait()
    g.lit, g.on = set(ALL), {0, 4}
    g.board()
    print("after the Badge: all lit, another go if you ask for it, all lit again next time")


def wander(g, presses=30):
    rng = random.Random(5)
    g.stand_down(), g.enter()
    done = no = 0
    while done + no < presses:
        here = t.reach(g.at(), g.lit, t.npc | {t.mo, GUIDE})
        n, m = rng.choice([v for c, v in t.cab.items() if (c[0], c[1] + 1) in here])
        if rng.random() < .3:
            for k in t.wheel:
                if k not in g.on and (t.wheel[k][0], t.wheel[k][1] + 1) in here:
                    g.turbine(k)
        ok = g.switch(n, m)
        done, no = done + ok, no + (not ok)
        assert n in g.lit, "it cut the ground from under you"
    print("%d switches thrown, %d refused, towns lit: %s" % (done, no, ", ".join(tosa.NAME[i] for i in sorted(g.lit))))
    g.shot("wander")


def film(g):
    g.stand_down(), g.enter()
    run, shot, n = g.e.frames, g.e.shot, [0]
    g.board = lambda: None

    def frames(k):
        for _ in range(k):
            run(1)
            n[0] += 1
            if n[0] % 4 == 0:
                shot(os.path.join(OUT, "f%05d.png" % (n[0] // 4)), 1)
    g.e.frames = frames
    g.way(2, pictures=False)
    seen, times = [], []
    for i in range(1, n[0] // 4 + 1):
        im = Image.open(os.path.join(OUT, "f%05d.png" % i)).convert("RGB")
        if seen and im.tobytes() == seen[-1].tobytes():
            times[-1] = min(700, times[-1] + 60)
        else:
            seen.append(im), times.append(60)
    q = [im.resize((480, 320), Image.NEAREST).quantize(128, dither=0) for im in seen]
    q[0].save(os.path.join(os.path.dirname(os.path.abspath(__file__)), "mockups", "14_mini_tosa_in_game.gif"), save_all=True, append_images=q[1:], duration=times, loop=0)


if __name__ == "__main__":
    if MODE == "harness":
        sys.exit(harness())
    os.makedirs(OUT, exist_ok=True)
    G = Game()
    try:
        dict(route=route, full=full, extras=extras, wander=wander, film=film)[MODE](G)
        print("PASSED", MODE, "-", G.checks, "boards compared cell by cell")
    except BaseException:
        G.shot("stopped_here")
        raise
    finally:
        G.e.close()
