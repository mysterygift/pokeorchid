#!/usr/bin/env python3
"""Headless check of Merapura's encounter at the top of the Tiksi Temple (TiksiTemple_Hall).

Needs a harness ROM (dev_scripts/mgba_headless/harness_build.sh, any save: it boots by quickstart).

  1. Straight after Matt (story flags set while already on the map): the pool is empty, no battle.
  2. Coming back: the nudge on the steps, then Merapura rises, the script plays its cry, a Lv 75
     battle. Run away: it sinks, and it is back on the next visit.
  3. Master Ball (R throws the first Ball in the bag): caught, FLAG_CAUGHT_MERAPURA set, never back.

The ROM makes no sound under mgba-rom-test (cries are switched off when gTestRunnerHeadless), so the
cry check is that the script ran past its playmoncry, plus the data: cryId, gCryTable entry, and,
with MERAPURA_BIN set to the build's merapura.bin, the sample bytes in the ROM.

    MERAPURA_BIN=<build>/sound/direct_sound_samples/cries/merapura.bin \
        python3 dev_scripts/merapura/test_encounter.py H.gba H.elf OUTDIR [PORT]
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "mgba_headless"))
from gba import Emu  # noqa: E402
from boot import warp, pos, walk  # noqa: E402

ROM, ELF, OUT = sys.argv[1:4]
PORT = int(sys.argv[4]) if len(sys.argv) > 4 else 2345
os.makedirs(OUT, exist_ok=True)

# offsets from the compiler (offsetof on this build's headers)
SB1_FLAGS, SB1_VARS, SB1_BALLS, SB2_KEY = 4720, 5020, 1616, 172
TONE_SIZE = 12
BATTLEMON_SIZE, BM_SPEED = 140, 6
SPECIES_INFO_SIZE, CRY_MODE_ENCOUNTER = 264, 2
KEY_A, SCR_OP_PLAYMONCRY = 1, 0xA1
CRY_MERAPURA, SPECIES_MERAPURA, ITEM_MASTER_BALL = 1169, 1673, 4
FLAG_TEMP_13, FLAG_TORRENT, FLAG_STORY, FLAG_CAUGHT = 0x13, 0x289, 0x860 + 0x85, 0x59
VAR_TEMP_1, VAR_TEMP_2 = 1, 2
TIKSI_GROUP, HALL_NUM = 9, 64

e = Emu(ROM, ELF, port=PORT) if PORT != 2345 else Emu(ROM, ELF)
n = 0


def shot(name):
    global n
    n += 1
    e.shot(os.path.join(OUT, "%02d_%s.png" % (n, name)))


def sb1():
    return e.r32("gSaveBlock1Ptr")


def flag(f, v=None):
    a = sb1() + SB1_FLAGS + (f >> 3)
    b = e.r8(a)
    if v is None:
        return bool(b & (1 << (f & 7)))
    e.w8(a, (b | (1 << (f & 7))) if v else (b & ~(1 << (f & 7))))


def var(i, v=None):
    a = sb1() + SB1_VARS + 2 * i
    if v is None:
        return e.r16(a)
    e.w16(a, v)


def cb2():
    return e.r32(e.sym("gMain") + 4) & ~1


def in_battle():
    return cb2() == e.sym("BattleMainCB2") & ~1




SCRIPT_PTRS = set()  # where the overworld script was, sampled every frame


def frames_watching_cries(n):
    """Run n frames, noting the script pointer each frame. The ROM plays no cries under
    mgba-rom-test (GetCryIdBySpecies returns CRY_NONE when gTestRunnerHeadless), and only the
    frame breakpoint works in this GDB stub, so the check is that the pool script ran past its
    playmoncry command; cry_wired() checks that command leads to the right sound."""
    for _ in range(n):
        e.frames(1)
        SCRIPT_PTRS.add(e.r32(e.sym("sGlobalScriptContext") + 8))


def playmoncry_addr():
    """ROM address of `playmoncry SPECIES_MERAPURA, CRY_MODE_ENCOUNTER` in the pool script."""
    start = e.sym("TiksiTemple_Hall_EventScript_Pool")
    code = e.read(start, 0x100)
    k = code.find(bytes([SCR_OP_PLAYMONCRY]) + struct.pack("<HH", SPECIES_MERAPURA, CRY_MODE_ENCOUNTER))
    return start + k if k >= 0 else None


def merapura_cry_playing():
    at = playmoncry_addr()
    return at is not None and any(at < p <= at + 32 for p in SCRIPT_PTRS)


def cry_wired():
    """Merapura's cryId is CRY_MERAPURA, its gCryTable entry plays Cry_Merapura, and that sample
    is the converted recording (the .bin the build made from merapura.wav)."""
    info = e.sym("gSpeciesInfo") + SPECIES_MERAPURA * SPECIES_INFO_SIZE
    prev = info - SPECIES_INFO_SIZE                    # Gyrewt, the species before, cry CRY_MERAPURA - 1
    a, b = e.read(info, SPECIES_INFO_SIZE), e.read(prev, SPECIES_INFO_SIZE)
    ia, ib = int.from_bytes(a, "little"), int.from_bytes(b, "little")   # cryId is a 16-bit bitfield
    cry_field = any((ia >> k) & 0xFFFF == CRY_MERAPURA and (ib >> k) & 0xFFFF == CRY_MERAPURA - 1
                    for k in range(SPECIES_INFO_SIZE * 8 - 16))
    tone = e.sym("gCryTable") + (CRY_MERAPURA - 1) * TONE_SIZE  # PlayCry indexes cryId - 1
    wav_ptr = e.r32(tone + 4) == e.sym("Cry_Merapura")
    binf = os.environ.get("MERAPURA_BIN")                       # the build's merapura.bin, if given
    same = None
    if binf and os.path.exists(binf):
        want = open(binf, "rb").read()
        same = e.read(e.sym("Cry_Merapura"), len(want)) == want
    return cry_field, wav_ptr, same


def give_master_balls(k=5):
    key = e.r32(e.r32("gSaveBlock2Ptr") + SB2_KEY)
    a = sb1() + SB1_BALLS
    e.write(a, struct.pack("<HH", ITEM_MASTER_BALL, (k ^ key) & 0xFFFF))


def mash_b(k=8):
    for _ in range(k):
        e.press("B", after=20)


def walk_to(x, y, shots=None):
    """Step towards (x, y), vertical first; press B when a message holds the player up."""
    stuck = 0
    for _ in range(200):
        px, py = pos(e)[:2]
        if (px, py) == (x, y):
            return True
        d = ("UP" if py > y else "DOWN") if py != y else ("LEFT" if px > x else "RIGHT")
        e.press(d, hold=16, after=4)
        if pos(e)[:2] == (px, py):
            stuck += 1
            if shots and stuck == 1:
                shot(shots)
            e.press("B", after=20)
        else:
            stuck = 0
    return False


def wait_menu():
    """Press B until the action menu (FIGHT / BAG / POKEMON / RUN) is waiting."""
    for _ in range(60):
        e.press("B", after=10)
    e.frames(30)


def cursor_to(target):
    """Move the action-menu cursor (0 FIGHT, 1 BAG, 2 POKEMON, 3 RUN) to target."""
    a = e.sym("gActionSelectionCursor")
    for _ in range(12):
        c = e.r8(a)
        if c == target:
            return True
        for d in ("DOWN", "RIGHT", "UP", "LEFT"):
            e.press(d, after=10)
            if e.r8(a) != c:
                break
    return e.r8(a) == target


def check(cond, what):
    print(("PASS " if cond else "FAIL ") + what)
    if not cond:
        shot("fail")
    return cond


ok = True
# ---- boot by quickstart into Tosa Port
e.frames(400)
for _ in range(8):                       # intro -> title -> SELECT (quickstart), until the map is up
    if cb2() == e.sym("CB2_Overworld") & ~1:
        break
    e.press("START", after=120)
    e.press("SELECT", after=400)
ok &= check(cb2() == e.sym("CB2_Overworld") & ~1, "booted to the overworld")
# a party to battle with: debug menu > Party > Set Club Party
e.press("R", "START", after=60)
for _ in range(2):
    e.press("DOWN", after=6)
e.press("A", after=30)
for _ in range(10):
    e.press("DOWN", after=6)
e.press("A", after=60)
mash_b(4)
e.frames(30)
shot("party_set")

# ---- 1. the visit when Matt is beaten: nothing in the pool afterwards
warp(e, TIKSI_GROUP, HALL_NUM, 0)
e.frames(60)
p = pos(e)
ok &= check(p[2:] == (TIKSI_GROUP, HALL_NUM), "warped to the Tiksi Temple's hall %r" % (p,))
ok &= check(not flag(FLAG_TEMP_13), "before Matt: Merapura not armed")
# as if Matt had just been beaten on this visit
flag(FLAG_TORRENT, True)
flag(FLAG_STORY, True)
var(VAR_TEMP_1, 1)
walk_to(12, 13)
walk_to(11, 13)
walk_to(11, 12)
e.press("UP", hold=4, after=10)
print("at", pos(e))
e.press("A", after=60)
shot("same_visit_pool")
ok &= check(not in_battle(), "same visit: no battle at the pool")
mash_b(4)
e.frames(60)
ok &= check(not in_battle(), "same visit: still no battle")

mash_b(6)
# ---- 2. come back: armed, nudge, rises, cry, Lv 75 battle; run away
warp(e, TIKSI_GROUP, HALL_NUM, 0)
e.frames(60)
ok &= check(flag(FLAG_TEMP_13), "next visit: Merapura armed")
ok &= check(var(VAR_TEMP_1) == 1, "next visit: Matt's scene is off")
walk_to(12, 12, shots="nudge")  # Matt's old spot, now empty; the nudge on the way, at (12,14)
ok &= check(var(VAR_TEMP_2) == 1, "nudge ran")
e.press("UP", hold=4, after=10)
print("at", pos(e))
e.press("A", after=60)
shot("rising")
for _ in range(60):
    e.keys(KEY_A)
    frames_watching_cries(4)
    e.keys(0)
    frames_watching_cries(20)
    if in_battle():
        break
heard = merapura_cry_playing()
at = playmoncry_addr()
print("playmoncry at", hex(at) if at else None, "script ptrs after it:",
      sorted(hex(p) for p in SCRIPT_PTRS if at and at < p <= at + 32))
ok &= check(heard, "the pool script ran its playmoncry for Merapura (encounter mode) before the battle")
cf, wp, same = cry_wired()
ok &= check(cf and wp, "Merapura's cryId and gCryTable entry lead to Cry_Merapura")
if same is not None:
    ok &= check(same, "Cry_Merapura in the ROM is the converted recording")
ok &= check(in_battle(), "battle started")
e.frames(200)
wait_menu()
shot("battle")
e.w16(e.sym("gBattleMons") + BATTLEMON_SIZE + BM_SPEED, 1)   # wild one at Speed 1: the escape always works
cursor_to(3)                    # RUN
shot("run_cursor")
e.press("A", after=120)
for _ in range(40):
    if not in_battle():
        break
    e.press("A", after=20)
e.frames(120)
shot("after_run")
mash_b(6)
e.frames(60)
ok &= check(not in_battle() and cb2() == e.sym("CB2_Overworld") & ~1, "ran away, back on the map")
ok &= check(not flag(FLAG_TEMP_13) and not flag(FLAG_CAUGHT), "gone for this visit, not caught")
e.press("A", after=60)
shot("pool_after_run")
ok &= check(not in_battle(), "pool empty for the rest of the visit")
mash_b(4)

mash_b(6)
e.frames(60)
# ---- 3. come back again: still there; catch it with a Master Ball
warp(e, TIKSI_GROUP, HALL_NUM, 0)
e.frames(60)
ok &= check(flag(FLAG_TEMP_13), "after running: back on the next visit")
give_master_balls()
walk_to(12, 12)
e.press("UP", hold=4, after=10)
e.press("A", after=60)
for _ in range(60):
    e.press("A", after=8)
    if in_battle():
        break
ok &= check(in_battle(), "second battle started")
e.frames(240)
wait_menu()
shot("battle2")
e.press("R", hold=6, after=30)          # throws the first Ball in the bag: the Master Ball
caught = False
for _ in range(120):
    e.press("B", after=20)
    if flag(FLAG_CAUGHT) or e.r8("gBattleOutcome") == 7:
        caught = True
    if not in_battle() and cb2() == e.sym("CB2_Overworld") & ~1:
        break
    if _ == 20:
        shot("throw")
e.frames(120)
shot("after_catch")
ok &= check(caught and flag(FLAG_CAUGHT), "caught: FLAG_CAUGHT_MERAPURA set")
ok &= check(not flag(FLAG_TEMP_13), "gone from the pool")
warp(e, TIKSI_GROUP, HALL_NUM, 0)
e.frames(60)
ok &= check(flag(FLAG_CAUGHT) and not flag(FLAG_TEMP_13), "after the catch: never back")
print("pos", pos(e))
e.close()
print("ALL PASS" if ok else "SOME FAILED")
