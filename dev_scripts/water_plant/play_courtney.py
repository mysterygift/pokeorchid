"""Courtney in Kantu Cave's Spring (W6), played in the headless emulator.

At stage 5 with the five heaters before her off: the room is lit red (the heater's own palette isn't), and there are no wild Pokémon. Up to her, and
the whole scene: her lines, the battle (the enemy's HP at 1), Meru, the last heater, the light going out, the Rangers and the arrest. Afterwards
her flag is set, the stage is 6, nobody is left, the room is its own blue, the heater is cold, and wild Pokémon appear. Then into the room again,
and up to Kantu Peak, which is frozen again. Port 2345, one emulator at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_courtney.py <rom, without .gba> <folder for pictures>"""
import os
import sys

ROOT = os.getcwd()
sys.path[:0] = [ROOT + "/dev_scripts/inka_gym", ROOT + "/dev_scripts/mgba_headless", ROOT + "/dev_scripts/voyages/polish_content/headless"]
os.environ.setdefault("YARD", "/bin/false")
import play  # noqa: E402
import boot  # noqa: E402
from emu_lib import decode  # noqa: E402

M = "MAP_KANTU_CAVE_SPRING", "MAP_KANTU_PEAK"
V = "VAR_WATER_PLANT_STATE", "VAR_KANTU_CAVE_HEATERS", "VAR_REPEL_STEP_COUNT"
c = play.constants(list(M) + ["%s - VARS_START" % v for v in V] + ["FLAG_KANTU_COURTNEY_DEFEATED", "TRAINER_FLAGS_START + TRAINER_COURTNEY_KANTU",
                                                                  "FLAG_RECEIVED_HM_WATERFALL", "FLAG_KANTU_FALLS_MERU_CALLED"])
MM, VV = dict(zip(M, c[:2])), dict(zip(V, c[2:5]))
FLAG, TFLAG, HM, CALLED = c[5:]
LAYOUTS = {l.split()[1]: int(l.split()[2], 0) for l in open("include/constants/layouts.h") if l.startswith("#define LAYOUT_")}
PEAK, MELTING = LAYOUTS["LAYOUT_KANTU_PEAK"], LAYOUTS["LAYOUT_KANTU_PEAK_MELTING"]
G = play.Game(sys.argv[1], sys.argv[2])
e = G.e


def var(v, x=None):
    a = e.r32("gSaveBlock1Ptr") + G.vars + 2 * VV[v]
    if x is not None:
        e.w16(a, x)
    return e.r16(a)


def here():
    g, n = e.read(e.r32("gSaveBlock1Ptr") + 4, 2)
    return n | g << 8


def warp(m):
    for _ in range(3):
        boot.warp(e, MM[m] >> 8, MM[m] & 255, 0)
        G.wait()
        if here() == MM[m]:
            return
    raise SystemExit("the debug warp missed " + m)


def party():
    for k in range(7):
        G.flag(G.badge - 7 + k, 1)
    e.press("R", "START", after=60)
    for k in (2, 9):
        for _ in range(k):
            e.press("DOWN", after=8)
        e.press("A", after=40)
    while G.locked():
        e.press("B", after=20)


def text():
    return decode(e.read(e.sym("gStringVar4"), 0x180)).strip()


def palettes(n):
    """BG palette n as the screen has it and as it was loaded"""
    f, u = e.sym("gPlttBufferFaded"), e.sym("gPlttBufferUnfaded")
    return e.read(f + 32 * n, 32), e.read(u + 32 * n, 32)


def red():
    lit = [n for n in range(2, 12) if palettes(n)[0] != palettes(n)[1]]
    return lit, palettes(12)[0] == palettes(12)[1]


def people():
    """everybody in the room but the player and a following Pokémon"""
    return [o for o in G.objects() if o[0] < 0xF0]


def in_battle():
    return e.r32("gMain+4") & ~1 == e.sym("BattleMainCB2") & ~1


def walk(a, b, steps):
    """back and forth between two squares: TRUE if a wild Pokémon came"""
    for i in range(steps):
        e.press(a if i % 2 == 0 else b, hold=8, after=12)
        e.frames(10)
        if G.locked() or in_battle():
            return True
    return False


def scene():
    """every page that's said, through to the end, with the battle won"""
    said, shots, fought = [], {"You are late": "red_courtney", "turned off the heater": "blue", "Matt is on a ship": "arrest"}, False
    for i in range(3000):
        if in_battle():
            if not fought:
                e.frames(160), G.shot("battle")
            fought = True
            mons = e.sym("gBattleMons")
            if e.r16(mons + G.bmon + G.hp) > 1:
                e.w16(mons + G.bmon + G.hp, 1)
            if e.r16(mons + G.maxhp):
                e.w16(mons + G.hp, 999), e.w16(mons + G.maxhp, 999), e.write(mons + G.status, bytes(4)), e.write(mons + G.pp, bytes([5] * 4))
            e.press("B" if i % 5 == 4 else "A", after=14)
            continue
        if e.r32("gMain+4") & ~1 == e.sym("CB2_UpdatePartyMenu") & ~1:     # "Will you switch?" said yes: back out
            e.press("B", after=30)
            continue
        if G.overworld() and not G.locked():
            e.frames(30)
            if not G.locked():
                break
        t = text()
        if t and t not in said:
            said.append(t)
            for k, name in list(shots.items()):
                if k in t:
                    e.frames(30), G.shot(name)
                    del shots[k]
        e.press("A", after=30)
    else:
        G.shot("stuck")
        raise SystemExit("the scene never ended")
    assert fought, "no battle"
    assert not shots, ("never said", list(shots))
    return said


try:
    party()
    var("VAR_WATER_PLANT_STATE", 5), var("VAR_KANTU_CAVE_HEATERS", 0b11111)
    G.flag(FLAG, 0), G.flag(TFLAG, 0), G.flag(HM, 1), G.flag(CALLED, 1)     # Meru's call (W4) has its own test, play_up.py
    warp("MAP_KANTU_CAVE_SPRING"), e.frames(60)
    lit, heater = red()
    G.shot("red_room")
    assert lit and heater, ("the red light", lit, heater)
    print("red light: BG palettes", lit, "lit; the heater's own palette as it is", flush=True)
    e.press("UP", hold=8, after=12)
    assert not walk("UP", "DOWN", 60), "a wild Pokémon before Courtney is beaten"
    print("60 steps at stage 5: no wild Pokémon", flush=True)
    for _ in range(12):
        e.press("UP", hold=8, after=12)
        if G.locked():
            break
    assert G.locked(), ("no scene", G.where())
    said = scene()
    for t in said:
        print("   ", repr(t))
    assert G.flag(FLAG) and G.flag(TFLAG), "Courtney's flags"
    assert var("VAR_WATER_PLANT_STATE") == 6, var("VAR_WATER_PLANT_STATE")
    assert var("VAR_KANTU_CAVE_HEATERS") == 0b111111, bin(var("VAR_KANTU_CAVE_HEATERS"))
    assert not people(), ("somebody's still there", people())
    assert G.where()[1:] == (13, 10), G.where()
    assert red() == ([], True), ("still lit", red())
    G.shot("after")
    print("after: flag set, stage 6, all six heaters off, nobody left, the room its own colours", flush=True)
    e.press("UP", hold=2, after=16), e.press("A", after=60)
    t = text()
    while G.locked():
        e.press("A", after=30)
    assert "cold" in t, t
    print("the heater:", repr(t), flush=True)
    assert walk("DOWN", "UP", 400), "no wild Pokémon after Courtney"
    G.shot("wild")
    print("a wild Pokémon came", flush=True)
    G.fight("wild"), G.wait()
    var("VAR_REPEL_STEP_COUNT", 200)                                    # the walk back up is about the scene, not the wild Pokémon
    warp("MAP_KANTU_CAVE_SPRING"), e.frames(60)
    assert not people() and red() == ([], True), ("into the room again", people(), red())
    for _ in range(10):
        e.press("UP", hold=8, after=12)
    assert not G.locked() and G.where()[1:] == (11, 12), ("the scene again", G.where())
    print("into the room again: nobody, blue, no scene", flush=True)
    warp("MAP_KANTU_PEAK"), e.frames(30)
    lay = e.r16(e.sym("gMapHeader") + 0x12)
    assert lay == PEAK, ("Kantu Peak's layout", lay, PEAK, MELTING)
    G.shot("peak")
    print("Kantu Peak: frozen again (LAYOUT_KANTU_PEAK)")
    print("PASSED")
except BaseException:
    G.shot("stopped")
    raise
finally:
    e.close()
