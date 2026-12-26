"""Headless proof for the new Regi battle transitions: walk up to each Regi, talk, and watch the transition task.
For each it checks which transition task runs, that BG palette 15 holds that transition's colours, and that the BG0
tilemap is that transition's own; it saves a shot when the dots have settled and one as the circle closes, then runs.
Regidrago and Regieleki too; Regirock, Regice and Registeel (vanilla) are checked as well. In each chamber it
also checks the giant is drawn with its follower sprite (OBJ_EVENT_GFX_SPECIES), not Emerald's old one, so its transition is shown unchanged.

Uses dev_scripts/g10_tiksi/play.py's set-up and helpers (boot, warp, party, walk, talk_to) by running its top half.
Build a harness ROM in an APFS clone (dev_scripts/mgba_headless/harness_build.sh, or patch src/main.c only), then:

    G10_ROOT=<built clone> G3_RUNNER=<runner with port shim> G3_PORT=<port> <venv python> dev_scripts/regi_transitions/play.py <dir>/h

Shots go to dev_scripts/regi_transitions/shots/ (ignored by git).
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, "..", ".."))
G10 = os.path.join(WT, "dev_scripts", "g10_tiksi", "play.py")
src = open(G10).read()
src = src[:src.index("\nFROM, ONLY")]
ns = {"__file__": G10, "__name__": "g10_prelude"}
exec(compile(src, G10, "exec"), ns)
e, g, log, ES = ns["e"], ns["g"], ns["log"], ns["ES"]
ES.SHOTS = os.path.join(HERE, "shots")
F, C, setflag = ns["F"], ns["C"], ns["setflag"]

# every beat skipped: the story flags they leave, as play.py's FROM does
for b, fl in ns["SKIP"].items():
    for f in fl:
        setflag(F(f))
for b, tl in ns["SKIPT"].items():
    for t in tl:
        setflag(ns["T"](t))

BT = os.path.join(WT, "graphics", "battle_transitions")


def pal_file(name):
    v = open(os.path.join(BT, name + ".pal")).read().split()
    return [tuple(int(x) >> 3 << 3 for x in v[3 + 3 * i:6 + 3 * i]) for i in range(16)]


def bg_pal15():
    raw = e.read(0x05000000 + 15 * 32, 32)
    out = []
    for i in range(16):
        c = struct.unpack_from("<H", raw, 2 * i)[0]
        out.append(((c & 31) << 3, ((c >> 5) & 31) << 3, ((c >> 10) & 31) << 3))
    return out


def bg0_map():
    cnt = struct.unpack_from("<H", e.read(e.sym("sGpuRegBuffer") + 8, 2))[0]
    base = 0x06000000 + ((cnt >> 8) & 0x1F) * 0x800
    return list(struct.unpack("<640H", e.read(base, 1280)))


def file_map(name):
    return list(struct.unpack("<640H", open(os.path.join(BT, name + ".bin"), "rb").read()[:1280]))


TASKS = ["Task_Regigigas", "Task_Regidrago", "Task_Regieleki", "Task_Regirock", "Task_Regice", "Task_Registeel", "Task_GridSquares"]


def transition_task():
    base = e.sym("gTasks")
    funcs = {e.sym(n) & ~1: n for n in TASKS}
    for i in range(16):
        f, active = struct.unpack_from("<IB", e.read(base + 40 * i, 5))
        if active and (f & ~1) in funcs:
            return funcs[f & ~1], base + 40 * i
    return None, None


def watch(tag, want_task, name):
    """after A on the Regi: follow the transition; True if want_task ran with name's palette and tilemap"""
    seen, settled, closing, palok, mapok = None, False, False, False, False
    for n in range(900):
        e.frames(1)
        t, addr = transition_task()
        if t:
            seen = t
            state = struct.unpack_from("<h", e.read(addr + 8, 2))[0]
            if state == 4 and not settled:      # PatternWeave_FinishAppear: dots fully in, nearly still
                settled = True
                g.shot(tag + "_settled")
                p = bg_pal15()
                palok = p[10:13] == pal_file(name)[10:13]
                fm = file_map(name)
                mapok = bg0_map() == fm
                log(palok, "%s: BG palette 15 colours 10-12 are %s's %s" % (tag, name, p[10:13]))
                log(mapok, "%s: BG0 tilemap is %s.bin (%d dot cells)" % (tag, name, sum(1 for v in fm if v & 0x3FF)))
            if state == 5 and settled and not closing:
                e.frames(14)
                closing = True
                g.shot(tag + "_closing")
        elif seen and closing:
            break
    log(seen == want_task, "%s: the transition task is %s (saw %s)" % (tag, want_task, seen))
    return seen == want_task and palok and mapok


def run_away(tag):
    """to the action menu, then Run (again if it fails) until the field is back"""
    up = ns["battle_menu"](300)
    if not up:
        g.shot(tag + "_no_menu")
    for _ in range(300):
        if ns["overworld"]() and not ns["locked"]():
            return up
        if ns["in_battle"]():                    # keep your Pokemon topped up while runs fail (Regieleki is fast)
            b = e.sym("gBattleMons")
            e.w16(b + ns["HP"], e.r16(b + ns["MAXHP"]))
        if ns["in_battle"]() and ns["action_menu"]():
            e.w8("gActionSelectionCursor", 3)
            e.frames(4)
            e.press("A", after=60)
        else:
            e.press("B", after=20)
    g.shot(tag + "_stuck")
    return False


def gfx_at(x, y):
    """graphicsId of the object event standing on (x, y)"""
    base = e.sym("gObjectEvents")
    for i in range(16):
        b = e.read(base + i * 0x24, 0x24)
        if b[0] & 1 and b[8] < 100 and struct.unpack("<hh", b[0x10:0x14]) == (x + 7, y + 7):
            return struct.unpack_from("<H", b, 0x04)[0]
    return None


def follower_sprite(folder, n, x, y):
    """the giant is drawn with its follower sprite (OBJ_EVENT_GFX_SPECIES), not Emerald's old one"""
    want = C["SPECIES_REGI" + n] + (1 << 14)
    got = gfx_at(x, y)
    g.shot(folder + "_sprite")
    log(got == want, "%s: Regi%s uses its follower sprite (graphicsId 0x%X, want 0x%X)" % (folder, n.lower(), got or 0, want))


def regi(folder, n, task, name):
    setflag(F("FLAG_DEFEATED_REGI" + n), False)
    setflag(F("FLAG_CAUGHT_REGI" + n), False)
    ns["warp"](folder, 0)
    x, y = ns["regi_square"](folder)
    ok = ns["walk"](folder, (x, y + 1))
    log(ok and ns["obj_at"](x, y), "%s: in front of Regi%s" % (folder, n.lower()))
    follower_sprite(folder, n, x, y)
    e.press("UP", hold=3, after=10)
    e.press("A", after=4)
    for _ in range(40):                          # the cry and its wait, then the battle starts
        if transition_task()[0]:
            break
        e.frames(5)
    watch(folder, task, name)
    log(run_away(folder), "%s: ran from the battle, back on the field" % folder)


def gigas():
    ns["party"]([C[s] for s in ns["GIANTS"]])
    setflag(F("FLAG_SYS_TIKSI_STORY_CLEAR"))
    setflag(F("FLAG_CAUGHT_REGIGIGAS"), False)
    ns["warp"]("TiksiTemple_Hall", 0)
    ok = ns["walk"]("TiksiTemple_Hall", (12, 5))
    log(ok and ns["obj_at"](*ns["KING"]), "TiksiTemple_Hall: in front of Regigigas")
    e.press("UP", hold=3, after=10)
    for _ in range(60):                          # its message, then the cry, then the battle
        if transition_task()[0]:
            break
        e.press("A", after=10)
    watch("TiksiTemple_Hall", "Task_Regigigas", "regigigas")
    log(run_away("TiksiTemple_Hall"), "TiksiTemple_Hall: ran from Regigigas, back on the field")


ONLY = os.environ.get("ONLY", "gigas,drago,eleki,rock,ice,steel").split(",")
if "gigas" in ONLY:
    gigas()
if "drago" in ONLY:
    regi("MtDrakeSummit", "DRAGO", "Task_Regidrago", "regidrago")
if "eleki" in ONLY:
    regi("GavaniPath", "ELEKI", "Task_Regieleki", "regieleki")
if "rock" in ONLY:
    regi("RegolisShrine", "ROCK", "Task_Regirock", "regirock")
if "ice" in ONLY:
    regi("FrigoCave", "CE", "Task_Regice", "regice")
if "steel" in ONLY:
    regi("FerrumShrine", "STEEL", "Task_Registeel", "registeel")
print("\n%d of %d passed" % (sum(ok for ok, _ in ES.RESULTS), len(ES.RESULTS)))
