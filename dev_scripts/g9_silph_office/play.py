"""G9 headless proof: Silph Co. Ube's top floor and the two Presidents. Build a harness ROM in an APFS clone
(dev_scripts/mgba_headless/harness_build.sh), then with the Pillow venv:

    <venv python> dev_scripts/g9_silph_office/play.py <dir>/h

G3_RUNNER / G3_PORT as in dev_scripts/g3_city_hall/play.py, for a private port; G9_ROOT names the built clone. Battles are fought with the enemy's HP
set to 1 and yours topped up: this tests the scripts, not the balance. Screenshots go to shots/ (ignored by git).
  1  2F: the clerk in front of the new stairs won't move until somebody has told you about the President
  2  3F: the false President meets you below the stairs, battles you and goes out of the window; the orders on the desk
  3  the Snowbound Lodge: two Presidents; the impostor battles you again and runs, the real one is freed
  4  3F again: the real President by the window; 2F: the clerk stays out of the way
"""
import json
import os
import re
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "voyages", "sevii"))
sys.path.insert(0, os.path.join(WT, "dev_scripts", "mgba_headless"))
import gba  # noqa: E402
import emu_sevii as ES  # noqa: E402
import atexit  # noqa: E402

if os.environ.get("G3_RUNNER"):
    gba.RUNNER = os.environ["G3_RUNNER"]
if os.environ.get("G3_PORT"):
    gba.Emu.__init__.__defaults__ = (int(os.environ["G3_PORT"]), None)

ES.SHOTS = os.path.join(HERE, "shots")
G = json.load(open(os.path.join(WT, "data/maps/map_groups.json")))


def constants(exprs):
    """numbers the compiler works out"""
    src = ('#include "global.h"\n#include "constants/flags.h"\n#include "constants/opponents.h"\n'
           '#include "battle.h"\n#include "pokemon.h"\n')
    src += "".join("char a%d[(%s) + 1];\n" % (i, x) for i, x in enumerate(exprs))
    with tempfile.TemporaryDirectory() as d:
        open(d + "/c.c", "w").write(src)
        cmd = ("arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD "
               "-std=gnu17 -mthumb -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fcommon -S -o %s/c.s %s/c.c" % (d, d))
        # in a tree that has been built (map_groups.h is generated): G9_ROOT, or this one
        subprocess.run(cmd.split(), cwd=os.environ.get("G9_ROOT", WT), check=True, capture_output=True)
        out = {}
        for line in open(d + "/c.s"):
            if ".comm" in line:
                n, size = line.split(".comm")[1].split(",")[:2]
                out[int(n.strip()[1:])] = int(size) - 1
    return [out[i] for i in range(len(exprs))]


NAMES = ["FLAG_UBE_SILPH_HEARD_PRESIDENT", "FLAG_UBE_SILPH_3F_OPEN", "FLAG_UBE_SILPH_IMPOSTOR_FLED",
         "FLAG_LODGE_PRESIDENT_FREED", "TRAINER_FLAGS_START + TRAINER_SILPH_IMPOSTOR_UBE",
         "TRAINER_FLAGS_START + TRAINER_SILPH_IMPOSTOR_LODGE", "sizeof(struct BattlePokemon)",
         "offsetof(struct BattlePokemon, hp)", "offsetof(struct BattlePokemon, maxHP)",
         "offsetof(struct BattlePokemon, status1)", "offsetof(struct BattlePokemon, pp)", "TRAINER_FLAGS_START + TRAINER_INGRID"] + [
    "FLAG_BADGE0%d_GET" % i for i in range(1, 9)]
C = dict(zip(NAMES, constants(NAMES)))
BMON, HP, MAXHP, STATUS, PP = (C[n] for n in NAMES[6:11])

log = ES.log
g = ES.Game(sys.argv[1])
e = g.e
atexit.register(lambda: e.close())          # never leave the emulator on the port


def use_group(name):
    ES.GROUP = G["group_order"].index(name)
    ES.NUM = {f: i for i, f in enumerate(G[name])}


def setflag(fid, on=True):
    a = g.sb1() + 0x1270 + fid // 8
    v = e.r8(a)
    e.w8(a, v | 1 << (fid % 8) if on else v & ~(1 << (fid % 8)))


def overworld():
    return e.r32("gMain+4") & ~1 == e.sym("CB2_Overworld") & ~1


def locked():
    return e.r8("sLockFieldControls") or g.busy()


def drive(name, until):
    """press through a scene, its battle (won at once) and its text until until() and the field is free"""
    mons, fought = e.sym("gBattleMons"), False
    for i in range(3000):
        if overworld():
            if not locked() and until():
                return fought
        elif e.r32("gMain+4") & ~1 == e.sym("BattleMainCB2") & ~1:
            if not fought:
                e.frames(160)
                g.shot("battle_" + name)
            fought = True
            if e.r16(mons + BMON + HP) > 1:
                e.w16(mons + BMON + HP, 1)
            if e.r16(mons + MAXHP):
                e.w16(mons + HP, 999), e.w16(mons + MAXHP, 999)
                e.write(mons + STATUS, bytes(4)), e.write(mons + PP, bytes([5] * 4))
        elif i % 7 == 6:
            e.press("B", after=20)
        e.press("A", after=14)
    raise SystemExit("%s never finished" % name)


def talk(d="UP", presses=14):
    e.press(d, hold=8, after=10)
    g.press("A", after=40)
    seen = []
    for _ in range(presses):
        seen.append(g.text())
        if not g.busy():
            break
        g.press("A", after=40)
    g.idle()
    return " | ".join(dict.fromkeys(s for s in seen if s))


def objects():
    """(localId, x, y) of the active object events"""
    base = e.sym("gObjectEvents")
    out = []
    for i in range(16):
        b = e.read(base + i * 0x24, 0x24)
        if b[0] & 1 and b[8] < 100:
            x, y = struct.unpack("<hh", b[0x10:0x14])
            out.append((b[8], x - 7, y - 7))
    return out


def at():
    return g.pos()[:2]


e.frames(400)
e.press("START", after=120)
e.press("SELECT", after=500)
g.idle()
for i in range(1, 9):
    setflag(C["FLAG_BADGE0%d_GET" % i])         # so the Club Party obeys
e.press("R", "START", after=60)                 # debug menu: Party, Set Club Party
for k in (2, 10):
    for _ in range(k):
        e.press("DOWN", after=8)
    e.press("A", after=40)
g.idle()
log(e.r8("gPartiesCount") > 0, "a party to battle with: %d Pokémon" % e.r8("gPartiesCount"))
setflag(C["TRAINER_FLAGS_START + TRAINER_INGRID"])     # 2F's Trainer, already beaten, so she doesn't stop the walk
use_group("gMapGroup_Tiksi")

# 1  2F: the clerk at the stairs
p = g.warp("UbeCity_SilphCo_2F", 0)
g.wait(60)
log(p[2:] == (ES.GROUP, ES.NUM["UbeCity_SilphCo_2F"]), "warped to Silph 2F: %s" % (p,))
g.shot("01_silph_2f")
ok = ES.walk_to(g, "UbeCity_SilphCo_2F", (2, 4))
t = talk("UP")
log(ok and "closed" in t and not g.flag(C["FLAG_UBE_SILPH_3F_OPEN"]), "the stair clerk, before: %r" % (t[:70],))
ok = ES.walk_to(g, "UbeCity_SilphCo_2F", (11, 6))
t = talk("RIGHT")
log(ok and "Porygon" in t and g.flag(C["FLAG_UBE_SILPH_HEARD_PRESIDENT"]), "the employee on the President: %r" % (t[-90:],))
ok = ES.walk_to(g, "UbeCity_SilphCo_2F", (2, 4))
t = talk("UP")
clerk = [o for o in objects() if o[1:] == (3, 3)]
g.shot("02_clerk_steps_aside")
log(ok and "Go on" in t and g.flag(C["FLAG_UBE_SILPH_3F_OPEN"]) and clerk, "the clerk steps aside: %r, now %s" % (
    t[-40:], clerk))
for d in ("UP", "UP", "UP"):
    g.step(d)
g.wait(120)
g.idle()
p = g.pos()
log(p[2:] == (ES.GROUP, ES.NUM["UbeCity_SilphCo_3F"]) and p[:2] in ((13, 1), (13, 2)), "2F's new stairs -> 3F at %s" % (p,))
g.shot("03_silph_3f")

# 2  3F: the false President
g.step("DOWN")
g.step("DOWN")
fought = drive("impostor_ube", lambda: g.flag(C["FLAG_UBE_SILPH_IMPOSTOR_FLED"]))
g.shot("04_window")
left = [o for o in objects() if o[1:] in ((7, 3), (12, 3), (5, 3))]
log(fought and g.flag(C["TRAINER_FLAGS_START + TRAINER_SILPH_IMPOSTOR_UBE"]) and not left and at() == (13, 3),
    "below the stairs: he battles you and goes out of the window (battle %s, left behind %s, you at %s)" % (
        fought, left, at()))
ok = ES.walk_to(g, "UbeCity_SilphCo_3F", (7, 6))
t = talk("UP")
log(ok and "signal set" in t, "the orders on the desk: %r" % (t[:60],))
ok = ES.walk_to(g, "UbeCity_SilphCo_3F", (10, 3))
t = talk("DOWN")
log(ok and "three sugars" in t, "the tea: %r" % (t[:50],))

# 3  the Snowbound Lodge
p = g.warp("SnowboundLodge", 0)
g.wait(60)
here = objects()
log(any(o[1:] == (6, 3) for o in here) and any(o[1:] == (2, 3) for o in here), "the Lodge: two Presidents %s" % (here,))
g.shot("05_two_presidents")
ok = ES.walk_to(g, "SnowboundLodge", (2, 4))
t = talk("UP")
log(ok and "real one" in t and not g.flag(C["FLAG_LODGE_PRESIDENT_FREED"]), "the real one, first: %r" % (t[:60],))
ok = ES.walk_to(g, "SnowboundLodge", (6, 4))
e.press("UP", hold=8, after=10)
g.press("A", after=40)
fought = drive("impostor_lodge", lambda: not any(o[1:] == (6, 3) for o in objects()))
log(ok and fought and g.flag(C["TRAINER_FLAGS_START + TRAINER_SILPH_IMPOSTOR_LODGE"]),
    "the impostor again: battled %s and ran" % fought)
ok = ES.walk_to(g, "SnowboundLodge", (2, 4))
t = talk("UP", presses=40)
drive("president", lambda: g.flag(C["FLAG_LODGE_PRESIDENT_FREED"]))
g.shot("06_president_freed")
log(ok and "signal" in t and g.flag(C["FLAG_LODGE_PRESIDENT_FREED"]) and not any(o[1:] == (2, 3) for o in objects()),
    "the real President freed: %r" % (t[-70:],))
p = g.warp("SnowboundLodge", 0)
g.wait(60)
log(not any(o[1:] in ((6, 3), (2, 3)) for o in objects()), "the Lodge afterwards: both gone %s" % (objects(),))

# 4  home
p = g.warp("UbeCity_SilphCo_3F", 0)
g.wait(60)
ok = ES.walk_to(g, "UbeCity_SilphCo_3F", (5, 4))
t = talk("UP")
g.shot("07_president_home")
log(ok and "properly" in t, "3F: the real President by the window: %r" % (t[:60],))
p = g.warp("UbeCity_SilphCo_2F", 0)
g.wait(60)
ES.walk_to(g, "UbeCity_SilphCo_2F", (4, 5))       # (people further than the camera aren't put on the map)
log(any(o[1:] == (3, 3) for o in objects()) and not any(o[1:] == (2, 3) for o in objects()),
    "2F: the clerk stays beside the stairs %s" % (objects(),))

print("\n%d of %d passed" % (sum(ok for ok, _ in ES.RESULTS), len(ES.RESULTS)))
