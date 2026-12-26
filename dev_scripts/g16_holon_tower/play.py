"""G16 headless proof: Holon's Research Tower. Build a harness ROM (the gHarnessKeys patch, as dev_scripts/mgba_headless/harness_build.sh
does) in an APFS clone, then with the Pillow venv:

    G16_RUNNER=<runner on a private port> G16_PORT=<port> G16_BUILT=<the built clone> <venv python> -B dev_scripts/g16_holon_tower/play.py <dir>/h

Quickstart drops a new game in Tosa Port; the Club party, badges and flags are written straight into the save. Battles are won by setting
the other side's HP to 1, or lost by setting the outcome. One emulator runs the tests in order and the state carries over:

  gate      1F: a model's line; the Researcher keeps you off the stairs, lets you up once the hollow's cable is found, and you go up
  order     2F: A and C won't move while B runs; nothing changes
  machines  B, then A, then C: each one's domes and its cables go dark, the sphere too; Faba walks over and the battle starts
  lose      the battle lost: the machines stay off, Faba waits by the sphere and battles again when talked to
  win       ... and won: both flags, he Teleports away, the head of research gives the Eevee
  fields    Holon Village's and the lake's drained rings take the healthy greens; the tower stays switched off on a reload
  sides     (asked for by name) Faba walks to whichever side of machine C you switch it off from: all eight
Screenshots go to shots/ beside this file (ignored by git).
"""
import atexit
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
from collections import deque

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "voyages", "sevii"))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "mgba_headless"))
import gba  # noqa: E402
import emu_sevii as ES  # noqa: E402

if os.environ.get("G16_RUNNER"):
    gba.RUNNER = os.environ["G16_RUNNER"]
if os.environ.get("G16_PORT"):
    gba.Emu.__init__.__defaults__ = (int(os.environ["G16_PORT"]), None)

ES.SHOTS = os.path.join(HERE, "shots")
G = json.load(open(os.path.join(WT, "data/maps/map_groups.json")))
WHERE = {f: (gi, G[g].index(f)) for gi, g in enumerate(G["group_order"]) for f in G[g]}
KIT = json.load(open(os.path.join(HERE, "kit.json")))["metatiles"]


def constants(exprs):
    src = "".join('#include "%s"\n' % h for h in ("global.h", "constants/flags.h", "constants/vars.h", "constants/opponents.h", "battle.h",
                                                   "pokemon.h", "constants/metatile_labels.h", "constants/event_objects.h"))
    src += "".join("char a%d[(%s) + 1];\n" % (i, x) for i, x in enumerate(exprs))
    with tempfile.TemporaryDirectory() as d:
        open(d + "/c.c", "w").write(src)
        subprocess.run(("arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD -std=gnu17 "
                        "-mthumb -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fcommon -S -o %s/c.s %s/c.c" % (d, d)).split(),
                       cwd=os.environ.get("G16_BUILT", WT), check=True, capture_output=True)
        out = {}
        for line in open(d + "/c.s"):
            if ".comm" in line:
                n, size = line.split(".comm")[1].split(",")[:2]
                out[int(n.strip()[1:])] = int(size) - 1
    return [out[i] for i in range(len(exprs))]


def flagdefs():
    src = open(os.path.join(WT, "include/constants/flags.h")).read()
    defs = dict(re.findall(r"#define\s+(\w+)\s+([^\n/]+)", src))
    defs["SYSTEM_FLAGS"] = "0x860"

    def ev(n):
        return eval(re.sub(r"\b([A-Z_][A-Z0-9_]+)\b", lambda m: str(ev(m.group(1))), defs[n].strip()))
    return ev


FL = flagdefs()
(FLAGS, VARS, BMON, B_HP, B_MAXHP, B_STATUS, B_PP, TFLAGS, TR_FABA, V_TOWER, V_REPEL, V_TOSA, V_RESEARCH, V_TIKSI, TAG_SPHERE) = constants([
    "offsetof(struct SaveBlock1, flags)", "offsetof(struct SaveBlock1, vars)", "sizeof(struct BattlePokemon)",
    "offsetof(struct BattlePokemon, hp)", "offsetof(struct BattlePokemon, maxHP)", "offsetof(struct BattlePokemon, status1)",
    "offsetof(struct BattlePokemon, pp)", "TRAINER_FLAGS_START", "TRAINER_HOLON_FABA", "VAR_HOLON_TOWER - VARS_START",
    "VAR_REPEL_STEP_COUNT - VARS_START", "VAR_TOSA_PORT_STATE - VARS_START", "VAR_ORCHID_RESEARCH - VARS_START",
    "VAR_TIKSI_STORY - VARS_START", "OBJ_EVENT_PAL_TAG_HOLON_SPHERE"])

log = ES.log
g = ES.Game(sys.argv[1])
e = g.e
atexit.register(lambda: e.close())


def setflag(name, on=True):
    fid = FL(name) if isinstance(name, str) else name
    a = g.sb1() + FLAGS + fid // 8
    v = e.r8(a)
    e.w8(a, v | 1 << (fid % 8) if on else v & ~(1 << (fid % 8)))


def flag(name):
    return g.flag(FL(name) if isinstance(name, str) else name)


def var(off, value=None):
    a = g.sb1() + VARS + 2 * off
    if value is not None:
        e.w16(a, value)
    return e.r16(a)


def tower(value=None):
    return var(V_TOWER, value)


def cb2():
    return e.r32(e.sym("gMain") + 4) & ~1


OVERWORLD = e.sym("CB2_Overworld") & ~1
BATTLE = e.sym("BattleMainCB2") & ~1
PARTY_MENU = e.sym("CB2_UpdatePartyMenu") & ~1


TRACE = bool(os.environ.get("G16_TRACE"))


def task_running(name):
    want = e.sym(name) & ~1
    for i in range(16):
        func, active = struct.unpack("<IB", e.read(e.sym("gTasks") + i * 40, 5))
        if active and func & ~1 == want:
            return True
    return False


def starting():
    """a battle's transition is under way (the field still runs under it)"""
    return task_running("Task_BattleStart")


def play(steps=2000, lose=False, no_on=()):
    """press through text, yes/no (YES) and battles (won, or lost with lose). -> (text seen, battles)"""
    seen, battles, in_battle = [], 0, False
    for i in range(steps):
        c = cb2()
        if TRACE:
            print("   play %d cb2 %x busy %s battles %d starting %s %r" % (i, c, g.busy(), battles, starting(), g.text()[:30]), flush=True)
        if c != OVERWORLD:
            if c == BATTLE:
                if not in_battle:
                    battles += 1
                    g.wait(120)
                    g.shot("battle_%d" % battles)
                in_battle = True
                mons = e.sym("gBattleMons")
                if lose:
                    e.w8(e.sym("gBattleOutcome"), 2)                 # B_OUTCOME_LOST
                else:
                    if e.r16(mons + BMON + B_HP) > 1:
                        e.w16(mons + BMON + B_HP, 1)
                    if e.r16(mons + B_MAXHP):
                        e.w16(mons + B_HP, 999), e.w16(mons + B_MAXHP, 999)
                        e.write(mons + B_STATUS, bytes(4)), e.write(mons + B_PP, bytes([5] * 4))
            elif c == PARTY_MENU:
                g.press("B", after=30)
                continue
            if i % 7 == 6:
                g.press("B", after=20)
            g.press("A", after=14)
            continue
        if in_battle:
            in_battle = False
            g.wait(60)
        t = g.text()
        if g.busy():
            seen.append(t)
        if not g.busy():
            g.wait(30)
            if not g.busy() and cb2() == OVERWORLD and not starting():
                g.wait(150)                                      # a battle's transition can start after the text has closed
                if not g.busy() and cb2() == OVERWORLD and not starting():
                    break
            continue
        g.press("B" if any(m in t for m in no_on) else "A", after=30)
    return " | ".join(dict.fromkeys(s for s in seen if s)).replace("\n", " "), battles


def go(folder, warp=0):
    group, n = WHERE[folder]
    e.press("R", "START", after=60)
    e.press("A", after=30)
    e.press("DOWN")
    e.press("A", after=30)
    for _ in range(group):
        e.press("UP", after=4)
    e.press("A", after=20)
    for _ in range(n):
        e.press("UP", after=4)
    e.press("A", after=20)
    for _ in range(warp):
        e.press("UP", after=4)
    e.press("A", after=300)
    var(V_REPEL, 999)
    e.w8(e.sym("sWildEncountersDisabled"), 1)
    play()
    return here(folder)


def here(folder):
    return g.pos()[2:] == WHERE[folder]


def cell(x, y):
    w, h, ptr = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    v = struct.unpack("<H", e.read(ptr + 2 * ((x + 7) + (y + 7) * w), 2))[0]
    return v & 0x3FF, v >> 10 & 3, v >> 12


def objects():
    base = e.sym("gObjectEvents")
    out = []
    for i in range(16):
        b = e.read(base + i * 0x24, 0x24)
        if b[0] & 1:
            x, y = struct.unpack("<hh", b[0x10:0x14])
            out.append((b[8], x - 7, y - 7))
    return out


def obj_at(lid):
    return next(((x, y) for l, x, y in objects() if l == lid), None)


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


def walk(goal, battles=None):
    """live BFS on the map as it stands (collision, objects where they are now); a Trainer who spots you on the way is battled
    and the walk goes on"""
    for _ in range(80):
        start = g.pos()[:2]
        if start == goal:
            return True
        objs = {(x, y) for lid, x, y in objects() if lid not in (0xFF, 0xFE)} - {start}
        prev, q = {start: None}, deque([start])
        D = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}
        while q:
            c = q.popleft()
            if c == goal:
                break
            for (dx, dy), name in D.items():
                n = (c[0] + dx, c[1] + dy)
                if n in prev or not (0 <= n[0] < 20 and 0 <= n[1] < 14) or cell(*n)[1] or n in objs:
                    continue
                prev[n] = (c, name)
                q.append(n)
        if goal not in prev:
            return False
        c, first = goal, None
        while prev[c]:
            c, first = prev[c]
        g.step(first)
        if g.busy() or cb2() != OVERWORLD:
            t, b = play()
            if battles is not None:
                battles.append(t)
    return g.pos()[:2] == goal


def talk(d, lose=False):
    g.wait(60)
    g.idle()
    for _ in range(3):
        if face(d):
            break
    for _ in range(3):                                           # an A straight after a battle can be lost
        g.press("A", after=40)
        t, b = play(lose=lose)
        if t:
            return t, b
    return t, b


def bg(pal, entry):
    return e.r16(e.sym("gPlttBufferUnfaded") + 2 * (16 * pal + entry))


def rgb(c):
    return (c & 31, c >> 5 & 31, c >> 10 & 31)


LIT5 = rgb(40 >> 3 | (104 >> 3) << 5 | (192 >> 3) << 10)
OFF5 = (10, 10, 12)


def runs():
    """each cable run (palettes 10, 11, 12), lit or dark"""
    return ["dark" if rgb(bg(p, 5)) == OFF5 else "lit" if rgb(bg(p, 5)) == LIT5 else "?%s" % (rgb(bg(p, 5)),) for p in (10, 11, 12)]


def sphere_glows():
    """the sphere's OBJ palette compared with the lake's base one (the glow differs)"""
    tags = e.sym("sSpritePaletteTags")
    for slot in range(16):
        if e.r16(tags + 2 * slot) == TAG_SPHERE:
            here_ = e.read(e.sym("gPlttBufferUnfaded") + 0x200 + 32 * slot, 32)
            base = e.read(e.sym("gObjectEventPal_HolonSphere"), 32)
            return here_ != base
    return None


def domes():
    return {m: cell(x, y)[0] for m, (x, y) in (("B", (3, 9)), ("A", (15, 9)), ("C", (9, 5)))}


ON = {"B": KIT["mach_B_0_on"], "A": KIT["mach_A_0_on"], "C": KIT["mach_C_0_on"]}
OFFD = {"B": KIT["mach_B_0_off"], "A": KIT["mach_A_0_off"], "C": KIT["mach_C_0_off"]}


def state(off):
    d = domes()
    return all(d[m] == (OFFD[m] if m in off else ON[m]) for m in "BAC")


# ------------------------------------------------------------------ boot: a quickstart game with the Club party and badges
e.frames(400)
e.press("START", after=120)
e.press("SELECT", after=500)
g.idle()
e.press("R", "START", after=60)
e.press("DOWN", after=6)
e.press("DOWN", after=6)
e.press("A", after=30)
for _ in range(10):
    e.press("DOWN", after=6)
e.press("A", after=120)
g.idle()
var(V_TOSA, 2)
for f in ("FLAG_RECEIVED_TOSA_PASS", "FLAG_HIDE_PASS_AIDE", "FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG", "FLAG_SYS_POKEMON_GET"):
    setflag(f)
for b in range(1, 9):
    setflag("FLAG_BADGE0%d_GET" % b)
var(V_TIKSI, 3)
var(V_RESEARCH, 2)
log(e.r8(e.r32(e.sym("gPlayerPartyCountPtr"))) >= 3, "the Club party")

# ------------------------------------------------------------------ gate
def t_gate():
    log(go("HolonResearchTower_1F", 0), "1F reached from the village door: %s" % (g.pos(),))
    walk((3, 6))
    t, _ = talk("UP")
    log("eerily realistic" in t, "a Delta model: %r" % t[:70])
    g.shot("1f_gate")
    walk((17, 3))
    log(obj_at(1) == (17, 2), "the Researcher stands on the stairs: %s" % (obj_at(1),))
    t, _ = talk("UP")
    log("Not even me" in t and tower() == 0, "no cable seen: turned away (%r), var %d" % (t[:40], tower()))
    setflag("FLAG_HOLON_HOLLOW_CABLE_FOUND")
    t, _ = talk("UP")
    log("Go on up" in t and tower() == 1, "after the hollow's cable: %r, var %d" % (t[-30:], tower()))
    log((17, 2) not in [(x, y) for _, x, y in objects()], "she has stepped off the stairs: %s" % objects())
    g.shot("1f_open")
    walk((17, 2))
    g.step("UP")
    g.wait(200)
    play()
    log(here("HolonResearchTower_2F"), "up the stairs to 2F: %s" % (g.pos(),))


# ------------------------------------------------------------------ order
def t_order():
    global fought
    log(state(""), "2F: all three domes running")
    log(runs() == ["lit", "lit", "lit"], "the cables lit: %s" % runs())
    g.shot("2f_running")
    fought = []
    walk((16, 11), fought)                                  # under A; Kenji sees you on the way
    g.idle()
    t, _ = talk("UP")
    log("won't move" in t and tower() == 1 and state(""), "A first: %r, var %d, at %s" % (t[-50:], tower(), g.pos()[:2]))
    walk((9, 7), fought)                                    # under C; Tobias
    t, _ = talk("UP")
    log("won't move" in t and tower() == 1 and state(""), "C first: %r, var %d" % (t[-50:], tower()))


# ------------------------------------------------------------------ machines
def t_machines():
    global fought
    walk((4, 11), fought)                                   # under B, by Ivo
    t, _ = talk("UP")
    log(tower() == 2 and state("B") and runs() == ["dark", "lit", "lit"], "B off: var %d, %s, %s" % (tower(), domes(), runs()))
    g.shot("2f_b_off")
    walk((16, 11), fought)
    t, _ = talk("UP")
    log(tower() == 3 and state("BA") and runs() == ["dark", "dark", "lit"], "then A: var %d, %s" % (tower(), runs()))
    log(len([b for b in fought if b]) >= 3, "the three staff battled on the way: %d" % len([b for b in fought if b]))
    walk((9, 7), fought)
    log(sphere_glows() is True, "the sphere glows while C runs: %s" % sphere_glows())
    face("UP")
    g.press("A", after=40)
    t, battles = play(lose=True)
    log(tower() == 4, "then C: var %d" % tower())
    log(battles == 1 and "switched off" in t, "Faba walks over and battles: %r" % t[t.find("Faba"):][:120])


# ------------------------------------------------------------------ lose
def t_lose():
    log(not flag("FLAG_HOLON_FABA_DEFEATED") and not flag("FLAG_HOLON_POWER_SPOTS_HEALED"), "lost: neither flag set")
    go("HolonResearchTower_2F", 0)
    walk((5, 7))                                            # near the sphere, so that it's loaded
    log(tower() == 4 and state("BAC") and runs() == ["dark", "dark", "dark"] and sphere_glows() is False,
        "back on 2F: still switched off: %s %s, sphere glows %s" % (domes(), runs(), sphere_glows()))
    log(obj_at(1) == (3, 5) or (3, 5) in [(x, y) for _, x, y in objects()], "Faba waits by the sphere: %s" % objects())
    g.shot("2f_after_loss")



# ------------------------------------------------------------------ win
def t_win():
    walk((3, 6))
    t, battles = talk("UP")
    log(battles == 1 and "Teleport" in t, "the rematch, won: %r" % t[-80:])
    log(flag("FLAG_HOLON_FABA_DEFEATED") and flag("FLAG_HOLON_POWER_SPOTS_HEALED"), "both flags set")
    log((3, 5) not in [(x, y) for _, x, y in objects()], "Faba is gone")
    walk((17, 7))
    t, _ = talk("RIGHT", lose=False)
    log("Teleported" in t and flag("FLAG_HOLON_RECEIVED_EEVEE"), "the head of research: %r" % t[:70])


# ------------------------------------------------------------------ fields
def t_fields():
    go("HolonResearchTower_2F", 0)
    walk((5, 7))
    log(state("BAC") and runs() == ["dark", "dark", "dark"] and sphere_glows() is False, "reloaded: the tower stays switched off")
    g.shot("2f_after")
    healed = e.read(e.sym("gTilesetPalettes_GeneralHolon") + 32 * 2, 32)
    for place in ("HolonVillage", "HolonLake"):
        go(place, 0)
        log(e.read(e.sym("gPlttBufferUnfaded") + 32 * 7, 32) == healed, "%s: the rings take the healthy greens" % place)
        g.shot("fields_" + place)



# ------------------------------------------------------------------ sides (not in the default run)
def t_sides():
    """wherever you stand to switch C off, Faba comes to the cell beside you (each battle lost, so it can be run again)"""
    cases = [((9, 7), "UP", (8, 7)), ((10, 7), "UP", (9, 7)), ((8, 5), "RIGHT", (7, 5)), ((8, 6), "RIGHT", (7, 6)),
             ((9, 4), "DOWN", (8, 4)), ((10, 4), "DOWN", (9, 4)), ((11, 5), "LEFT", (11, 4)), ((11, 6), "LEFT", (12, 6))]
    for pos, d, want in cases:
        tower(3)
        go("HolonResearchTower_2F", 0)
        walk(pos)
        play()                                           # Tobias, the first time
        face(d)
        g.press("A", after=40)
        fpos = None
        for _ in range(300):
            if starting() or cb2() == BATTLE:
                fpos = obj_at(1)
                break
            g.press("A", after=20)
        log(fpos == want, "standing at %s: Faba comes to %s" % (pos, fpos))
        play(lose=True)


TESTS = sys.argv[2:] or ['gate', 'order', 'machines', 'lose', 'win', 'fields']
if "machines" not in TESTS and "lose" in TESTS:     # straight to Faba: the machines already off
    tower(4)
if "gate" not in TESTS:
    tower(max(tower(), 1))
    go("HolonResearchTower_2F", 0)
fought = []
for name in TESTS:
    globals()["t_" + name]()
print("%d/%d passed" % (sum(ok for ok, _ in ES.RESULTS), len(ES.RESULTS)))
