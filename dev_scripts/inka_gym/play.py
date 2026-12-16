"""Play the installed Gym in the headless emulator, button by button, checking machines, drawing and height after every action.

usage: YARD=<solver> .venv/bin/python -B dev_scripts/inka_gym/play.py <rom, without .gba> <folder for pictures> route|full|extras|wander|film<hall>
route:  the Trainers stand down; the solver's shortest way through all four halls, door to door, up to Frea.
full:   everybody who sees you battles and walks over; the way is solved again from wherever that leaves things. Then Frea, the Badge, the lift.
extras: doors back, the terminal's reset and lift, saving and loading, leaving.
wander: controls pressed at random in every hall, and the hall can still be finished after each.
film2:  a picture every third frame of the shortest way through hall 2, for gif.sh.
Battles are fought with the enemy's HP set to 1 and yours topped up: it tests the scripts, not the balance.
The ROM needs gHarnessKeys (see harness() at the end). Port 2345: only one emulator at a time; it waits for its turn."""
import json
import os
import struct
import subprocess
import sys
import tempfile
import time

import install as I
import paint

sys.path.insert(0, os.path.join(I.ROOT, "dev_scripts", "mgba_headless"))
from gba import Emu  # noqa: E402
import boot  # noqa: E402

YARD = os.environ["YARD"]
SKY = I.SKY
TRAINERS = ("KOK_LEONG", "ANAND", "TERENCE", "ISKANDAR", "MUTHU", "YONG_SHENG", "FARID")
DIR = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}


def constants(exprs):
    src = "".join('#include "%s"\n' % h for h in ("global.h", "constants/maps.h", "constants/flags.h", "constants/vars.h", "constants/opponents.h", "constants/trainers.h", "battle.h", "pokemon.h"))
    src += "".join("char a%d[(%s) + 1];\n" % (i, e) for i, e in enumerate(exprs))
    with tempfile.TemporaryDirectory() as d:
        open(d + "/c.c", "w").write(src)
        subprocess.run(("arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD -std=gnu17 -mthumb -mabi=apcs-gnu -mtune=arm7tdmi "
                        "-march=armv4t -fcommon -S -o %s/c.s %s/c.c" % (d, d)).split(), cwd=I.ROOT, check=True, capture_output=True)
        out = {}
        for l in open(d + "/c.s"):
            if ".comm" in l:
                n, size = l.split(".comm")[1].split(",")[:2]
                out[int(n.strip()[1:])] = int(size) - 1
    return [out[i] for i in range(len(exprs))]


def dump(w, s, at, npcs, goal=None):
    """a hall file for the solver: this hall, machines as they are now, you and everybody else where you stand"""
    L = [f"size {w.w} {w.d}"] + list(w.t) + ["lad %d %d %d" % q for q in w.lad]
    for c, k in zip(w.cr, s["pose"]):
        L.append(f"cr {c['x']} {c['y']} {c['kind']} {len(c['p'])} " + " ".join("%d %d %d %d" % q for q in c["p"]) + f" {k}")
    L += ["loose %d %d %d %d" % (q[0], *p) for q, p in zip(w.loose, s["loose"])]
    L += ["pl %d %d %d %d %d" % (*q[:2], *p) for q, p in zip(w.pl, s["pl"])]
    L += ["con %d %d %d %d %d" % q for q in w.con]
    L += ["belt %d %d" % (k, (d + 2 * (s["belts"] >> k & 1)) & 3) for k, d in enumerate(w.belt)]
    L += ["start %d %d %d" % tuple(at), "goal %d %d %d" % (goal or w.goal)] + ["npc %d %d %d" % q for q in npcs] + ["term %d %d" % w.term[0]]
    f = tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False)
    f.write("\n".join(L) + "\n")
    f.close()
    r = json.loads(subprocess.run([YARD, "json", f.name], capture_output=True, text=True).stdout)
    os.unlink(f.name)
    return r


class Game:
    def __init__(self, rom, shots):
        self.shots, self.n, self.checks = shots, 0, 0
        self.W = {i: I.world(i) for i in I.HALLS}
        c = constants(["MAP_" + I.ident(i) for i in I.HALLS] + ["offsetof(struct SaveBlock1, flags)", "offsetof(struct SaveBlock1, vars)", "TRAINER_FLAGS_START", "VAR_INKA_GYM_HALL - VARS_START",
                                                              "FLAG_BADGE08_GET", "TRAINER_LEADER_FREA", "sizeof(struct BattlePokemon)", "offsetof(struct BattlePokemon, hp)",
                                                              "offsetof(struct BattlePokemon, maxHP)", "offsetof(struct BattlePokemon, status1)", "offsetof(struct BattlePokemon, pp)",
                                                              "sizeof(struct ObjectEvent)", "offsetof(struct ObjectEvent, currentCoords)", "offsetof(struct ObjectEvent, localId)",
                                                              "OBJECT_EVENTS_COUNT"] + ["TRAINER_" + t for t in TRAINERS])
        self.ids = dict(zip(I.HALLS, c[:4]))
        self.maps = {m: i for i, m in self.ids.items()}
        self.flags, self.vars, self.tflags, self.hallvar, self.badge, self.frea, self.bmon, self.hp, self.maxhp, self.status, self.pp, self.osize, self.ocoords, self.olocal, self.ocount = c[4:19]
        self.trainers = dict(zip(c[19:], TRAINERS))
        while subprocess.run(["lsof", "-nP", "-iTCP:2345"], capture_output=True).returncode == 0 or subprocess.run(["pgrep", "-x", "mgba-rom-test-mac"], capture_output=True).stdout:
            time.sleep(5)                                  # somebody else's emulator: wait for it, never stop it
        e = self.e = Emu(rom + ".gba", rom + ".elf")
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
        return self.maps.get(n | g << 8, (g, n)), x, y

    def objects(self):
        raw = self.e.read(self.e.sym("gObjectEvents"), self.osize * self.ocount)
        out = []
        for i in range(self.ocount):
            o = raw[i * self.osize:][:self.osize]
            if o[0] & 1:
                x, y = struct.unpack("<hh", o[self.ocoords:self.ocoords + 4])
                out.append((o[self.olocal], x - 7, y - 7, o[11] & 15))
        return out

    def at(self):
        """(x, y, height), or height None on a ladder"""
        _, x, y = self.where()
        el = self.e.read(self.e.sym("gObjectEvents"), 12)[11] & 15
        h = {3: 0, 4: 1, 6: 2, 8: 3}.get(el)
        return x, y - SKY + (h or 0), h

    def npcs(self):
        w = self.W[self.where()[0]]
        out = list(w.npc)                                  # too far off to be loaded: at their post
        for lid, x, y, el in self.objects():
            if 1 <= lid <= len(out):
                h = {3: 0, 4: 1, 6: 2, 8: 3}[el]
                out[lid - 1] = (x, y - SKY + h, h)
        return out

    def state(self):
        w, b = self.W[self.where()[0]], self.e.read(self.e.sym("sYardState"), 27)
        return dict(belts=b[26], pose=list(b[:len(w.cr)]), loose=[list(b[8 + 3 * i:11 + 3 * i]) for i in range(len(w.loose))], pl=[list(b[17 + 3 * i:20 + 3 * i]) for i in range(len(w.pl))])

    def drawn(self, s):
        """every cell of the live map against the sheets' own drawing of these positions"""
        w = self.W[self.where()[0]]
        mw, mh, ptr = struct.unpack("<iiI", self.e.read(self.e.sym("gBackupMapLayout"), 12))
        raw = struct.unpack("<%dH" % (mw * mh), self.e.read(ptr, mw * mh * 2))
        want, bad = paint.cells(w, s), []
        for (x, y), lab in want.items():
            got = raw[x + 7 + (y + SKY + 7) * mw] & 0x3FF
            # "_Over" is the same picture on the other layer; the game only uses it where somebody can really walk behind
            if got not in (I.MT[lab], I.MT.get(lab + "_Over"), I.MT.get(lab.removesuffix("_Over"))):
                bad.append((x, y, lab, next((k for k, v in I.MT.items() if v == got), hex(got))))
        self.checks += 1
        assert not bad, "drawing differs at %s" % bad[:6]

    def flag(self, f, value=None):
        a = self.e.r32("gSaveBlock1Ptr") + self.flags + f // 8
        b = self.e.r8(a)
        if value is not None:
            self.e.w8(a, b | 1 << f % 8 if value else b & ~(1 << f % 8))
        return b >> f % 8 & 1

    def hall(self):
        return self.e.r16(self.e.r32("gSaveBlock1Ptr") + self.vars + 2 * self.hallvar)

    def shot(self, name):
        self.n += 1
        self.e.shot(os.path.join(self.shots, "%03d_%s.png" % (self.n, name)))

    # ---- doing
    def wait(self, most=900):
        quiet = 0
        for _ in range(most // 4):
            quiet = quiet + 1 if self.overworld() and not self.locked() and not self.e.r8("gPaletteFade+7") & 0x80 else 0
            if quiet > 2:
                return
            self.e.frames(4)
        self.shot("busy")
        raise SystemExit("still busy at %s" % (self.where(),))

    def talk_on(self, key="A"):
        for _ in range(90):
            if self.overworld() and not self.locked():
                return
            self.e.press(key, after=16)
        self.shot("busy")
        raise SystemExit("the script never ended")

    def warp(self, i):
        m = self.ids[i]
        boot.warp(self.e, m >> 8, m & 255, 0)
        self.wait()
        assert self.where()[0] == i, self.where()

    def face(self, d):
        self.e.press(d, hold=2, after=14)

    def fight(self, name):
        mons, seen = self.e.sym("gBattleMons"), False
        for i in range(4000):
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
                if self.e.r16(mons + self.bmon + self.hp) > 1:
                    self.e.w16(mons + self.bmon + self.hp, 1)
                if self.e.r16(mons + self.maxhp):
                    self.e.w16(mons + self.hp, 999), self.e.w16(mons + self.maxhp, 999), self.e.write(mons + self.status, bytes(4)), self.e.write(mons + self.pp, bytes([5] * 4))
            elif i % 7 == 6:
                self.e.press("B", after=20)
            self.e.press("A", after=14)
        raise SystemExit("the battle with %s never ended" % name)

    def caught(self, fought):
        """a Trainer has seen you: battle, and say so"""
        self.e.frames(6)
        if not self.locked():
            return False
        assert fought is not None, "stopped at %s" % (self.where(),)
        before = {t for t in self.trainers if self.flag(self.tflags + t)}
        self.shot("seen")
        self.fight("%d" % (len(fought) + 1))
        new = {t for t in self.trainers if self.flag(self.tflags + t)} - before
        assert len(new) == 1, "which Trainer? %s" % new
        fought.append(self.trainers[new.pop()])
        print("   battle with", fought[-1], "- you at", self.at(), "everybody at", self.npcs(), flush=True)
        self.shot("after_battle")
        self.drawn(self.state())
        return True

    def step(self, a, b):
        """one cell of the solver's path (or one slide); a and b are (x, y, height)"""
        ra, rb = a[1] - a[2], b[1] - b[2]
        d = "RIGHT" if b[0] > a[0] else "LEFT" if b[0] < a[0] else "DOWN" if rb > ra else "UP"
        for _ in range(4 + abs(b[0] - a[0]) + abs(rb - ra)):
            was = self.at()
            self.e.press(d, hold=8, after=12)
            for _ in range(60):                            # sliding, or a ladder: wait until you stop
                now = self.at()
                self.e.frames(6)
                if self.at() == now:
                    break
            if self.at() == tuple(b):
                return
            if self.locked():
                return
            assert self.at() != was or _ < 3, "stuck"
        self.shot("stuck")
        raise SystemExit("hall %s: wanted %s, got %s, going %s from %s" % (self.where()[0], b, self.at(), d, a))

    def solve_hall(self, fought=None, shots=True, goal=None, most=999):
        """walks and presses the shortest way from here to the far door (or to Frea)"""
        i = self.where()[0]
        w = self.W[i]
        acts = again = 0
        while True:
            r = dump(w, self.state(), self.at(), self.npcs(), goal)
            assert r["end"] and (goal or not r["stuck"]), "no way on from here"
            todo, back = r["steps"][1:] + [dict(how=r["end"], end=1)], False
            for s in todo:
                how, _, c = s["how"].partition("|")
                cells = [tuple(map(int, q.split(","))) for q in c.split()]
                ride = "ride" in how
                for a, b in zip(cells, cells[1:]):
                    was = self.where()
                    if ride and b == cells[-1]:
                        for _ in range(4):                 # onto the platform: it takes you along
                            self.e.press("RIGHT" if b[0] > a[0] else "LEFT" if b[0] < a[0] else "DOWN" if b[1] > a[1] else "UP", hold=8, after=20)
                            if self.where() != was:
                                break
                        self.wait()
                        break
                    self.step(a, b)
                    if self.caught(fought):
                        back = True
                        break
                if back:
                    again += 1
                    break
                if "end" in s:
                    if goal is None:
                        print("hall %d: at the far side after %d actions, %s" % (i, acts, "solved again %d times" % again if again else "as planned"), flush=True)
                    return
                if not ride:
                    self.face("UP"), self.e.press("A", after=8), self.wait()
                acts += 1
                g = self.state()
                want = {k: s[k] for k in g}
                want["belts"] = g["belts"] if not w.loose and not any(q[3] == 1 for q in w.con) else want["belts"]
                # the solver was started from this state: belts count from the direction they had then
                if again or fought is not None:
                    want["belts"] = g["belts"]
                assert g == want, "hall %d, action %d (%s): %s, not %s" % (i, acts, how, g, want)
                if ride:
                    assert self.at() == tuple(s["at"]), "rode to %s, not %s" % (self.at(), s["at"])
                self.drawn(g)
                if shots:
                    self.shot("h%d_%02d" % (i, acts))
                if acts == most:
                    return
            if not back:
                return

    def door(self, i):
        """through the far door of hall i"""
        self.shot("h%d_door" % i)
        self.e.press("UP", hold=16, after=60), self.wait()
        n, x, y = self.where()
        w = self.W[i + 1]
        assert n == i + 1, "the door led to %s" % ((n, x, y),)
        for _ in range(6):
            if self.at()[1] < w.d - 1:
                break
            self.e.press("UP", hold=8, after=20)
        assert self.at() == w.start, "came in at %s" % (self.at(),)
        assert self.hall() >= n and self.state() == w.state(), "hall %d isn't at its start" % n
        self.drawn(w.state())
        self.shot("h%d_in" % n)

    def leave(self):
        """out by the mat, however many presses it takes to turn round and walk"""
        was = self.where()[0]
        for _ in range(8):
            self.e.press("DOWN", hold=12, after=30)
            if self.where()[0] != was:
                break
        self.e.frames(60), self.wait()

    def party(self):
        for k in range(7):
            self.flag(self.badge - 7 + k, 1)               # so the Pokemon obey
        self.e.press("R", "START", after=60)               # debug menu: Party, Set Club Party (a quickstart save has no Pokemon)
        for k in (2, 10):
            for _ in range(k):
                self.e.press("DOWN", after=8)
            self.e.press("A", after=40)
        while self.locked():
            self.e.press("B", after=20)
        assert self.e.r8("gPartiesCount"), "no party"

    def enter(self):
        self.warp(1)
        self.e.press("UP", hold=8, after=24)
        assert self.at() == self.W[1].start, self.at()
        self.drawn(self.W[1].state())


def route(g, fought=None):
    g.enter()
    g.shot("h1_in")
    for i in I.HALLS:
        g.solve_hall(fought)
        if i < 4:
            g.door(i)


def to_frea(g):
    g.face("UP"), g.e.press("A", after=30)
    assert g.locked(), "Frea says nothing"


def full(g):
    g.party()
    fought = []
    route(g, fought)
    print("battled on the way:", fought)
    to_frea(g), g.shot("frea"), g.fight("frea")
    assert g.flag(g.badge) and all(g.flag(g.tflags + t) for t in g.trainers), "the Badge or the Trainers' flags"
    print("the Badge is yours;", "now at", g.where())


def extras(g):
    for t in g.trainers:
        g.flag(g.tflags + t, 1)
    g.enter()
    e = g.e
    # the terminal, first hall only: two choices
    w = g.W[1]

    def terminal(choice, shot=None):
        """walks to the terminal from the way in and picks a line"""
        tx, ty = g.W[g.where()[0]].term[0]
        if g.at() != (tx, ty + 1, 0):
            g.solve_hall(shots=False, goal=(tx, ty + 1, 0))
        g.face("UP"), e.press("A", after=200)
        if shot:
            g.shot(shot)
        for _ in range(choice):
            e.press("DOWN", after=10)
        e.press("A", after=60), g.wait()
    g.solve_hall(shots=False), g.door(1)
    # back through the door: hall 1 starts again, you stand on its high deck, and the door still leads on
    g.leave()
    assert g.where()[0] == 1 and g.at() == w.goal, "back at %s %s" % (g.where(), g.at())
    assert g.state() == w.state()
    g.drawn(w.state()), g.shot("back_in_hall_1")
    g.door(1)
    print("doors both ways; heights right on both sides")
    # press something in hall 2, then reset it
    w2 = g.W[2]
    g.solve_hall(shots=False, most=3)
    assert g.state() != w2.state(), "nothing moved"
    terminal(0, "terminal_hall_2")
    assert g.where()[0] == 2 and g.state() == w2.state(), "reset: %s" % g.state()
    g.drawn(w2.state()), g.shot("after_reset")
    print("the terminal resets the hall")
    # the terminal again: lift to the entrance, then back up
    g.face("UP")
    e.press("A", after=200), e.press("DOWN", after=10), e.press("A", after=60), g.wait()
    assert g.where()[0] == 1 and g.at() == w.start, "the lift went to %s" % (g.where(),)
    terminal(1, "terminal_hall_1")
    assert g.where()[0] == 2 and g.at() == w2.start, "the lift went to %s %s" % (g.where(), g.at())
    print("the lift goes down to the entrance and back up to hall 2")
    # out of the Gym and back: the lift remembers
    terminal(1)
    sx = g.W[1].start[0]
    while g.at()[0] != sx:
        e.press("RIGHT" if g.at()[0] < sx else "LEFT", hold=8, after=20)
    g.leave()
    assert g.where()[0] not in I.HALLS, g.where()
    g.shot("outside")
    e.press("UP", hold=16, after=150), g.wait()
    assert g.where()[0] == 1, "back in: %s" % (g.where(),)
    e.press("UP", hold=8, after=24)
    assert g.hall() == 2
    print("out to the city, in again, hall", g.hall(), "remembered")
    # saving in the middle of hall 2
    terminal(1)
    g.solve_hall(shots=False, most=6)
    before = g.state(), g.at(), len(g.objects())
    assert before[0] != w2.state()
    e.press("START", after=40), g.shot("start_menu")
    for _ in range(8):                                     # the Save line, wherever it is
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
    g.wait(), e.frames(60)
    assert (g.state(), g.at(), len(g.objects())) == before, "after loading: %s, not %s" % ((g.state(), g.at(), len(g.objects())), before)
    g.drawn(before[0]), g.shot("after_loading")
    g.solve_hall(shots=False)
    print("saved in mid-hall, loaded, and finished the hall from there")


def wander(g, presses=14):
    """off the shortest way: controls at random, in all four halls"""
    import random
    rng = random.Random(8)
    for t in g.trainers:
        g.flag(g.tflags + t, 1)
    for i in I.HALLS:
        g.warp(i), g.e.press("UP", hold=8, after=24)
        w, moved, buzz = g.W[i], 0, 0
        while moved + buzz < presses:
            x, y, h, kind, _ = rng.choice(w.con)
            r = dump(w, g.state(), g.at(), g.npcs(), (x, y + 1, h))
            if not r["end"]:
                continue
            g.solve_hall(shots=False, goal=(x, y + 1, h))
            was = g.state()
            g.face("UP"), g.e.press("A", after=8), g.wait()
            now = g.state()
            moved, buzz = moved + (now != was), buzz + (now == was)
            g.drawn(now)
            assert dump(w, now, g.at(), g.npcs())["end"], "no way out from here"
        g.shot("wander_%d" % i)
        print("hall %d: %d presses moved a machine, %d buzzed" % (i, moved, buzz), flush=True)


def film(g, i):
    for t in g.trainers:
        g.flag(g.tflags + t, 1)
    g.warp(i), g.e.press("UP", hold=8, after=24)
    run, shot, n, g.drawn = g.e.frames, g.e.shot, [0], lambda s: None

    def frames(k):
        for _ in range(k):
            run(1)
            n[0] += 1
            if n[0] % 3 == 0:
                shot(os.path.join(g.shots, "%05d.png" % (n[0] // 3)), scale=1)
    g.e.frames = frames
    g.solve_hall(shots=False)


SAVE = 5                                                   # MENU_ACTION_SAVE, src/start_menu.c


def harness(rom):
    """builds the ROM for these tests: the game as it is, plus a way to press keys. src/main.c is put back afterwards"""
    f = I.p("src/main.c")
    was = open(f).read()
    old = "static void ReadKeys(void)\n{\n    u16 keyInput = REG_KEYINPUT ^ KEYS_MASK;"
    assert old in was
    try:
        open(f, "w").write(was.replace(old, "EWRAM_DATA volatile u16 gHarnessKeys = 0;\nstatic void ReadKeys(void)\n{\n    u16 keyInput = (REG_KEYINPUT ^ KEYS_MASK) | gHarnessKeys;"))
        subprocess.run(["make", "-j8"], cwd=I.ROOT, check=True, capture_output=True)
        for x in (".gba", ".elf"):
            open(rom + x, "wb").write(open(I.p("pokeemerald" + x), "rb").read())
    finally:
        open(f, "w").write(was)
    print("built", rom + ".gba")


if __name__ == "__main__":
    if sys.argv[1] == "harness":
        sys.exit(harness(sys.argv[2]))
    os.makedirs(sys.argv[2], exist_ok=True)
    G = Game(sys.argv[1], sys.argv[2])
    try:
        if sys.argv[3] == "route":
            for T in G.trainers:
                G.flag(G.tflags + T, 1)
            route(G)
        elif sys.argv[3].startswith("film"):
            film(G, int(sys.argv[3][4:]))
        else:
            dict(full=full, extras=extras, wander=wander)[sys.argv[3]](G)
        print("PASSED", sys.argv[3], "-", G.checks, "drawings compared cell by cell")
    except BaseException:
        G.shot("stopped_here")
        raise
    finally:
        G.e.close()
