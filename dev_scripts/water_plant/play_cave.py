"""Kantu Cave's new rooms (W5), played in the headless emulator from the puzzle's own proof.

The Galleries, then the Melt Hall, by the shortest way melt_hall.py finds: every walk and slide must end where the proof says, every heater must leave the
map as install_cave.py drew that setting, and Trainers who see the player are fought with the enemy's HP at 1. Then the Spring, and the heaters as the save
keeps them when the player comes back. Port 2345, one emulator at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_cave.py <rom, without .gba> <folder for pictures>"""
import os
import struct
import sys

ROOT = os.getcwd()
sys.path[:0] = [ROOT + "/dev_scripts/water_plant"]
import install_cave as IC  # noqa: E402    first, and then its modules out of the way: the Inka Gym's play.py has a kit.py of its own
for n in [n for n, m in sys.modules.items() if getattr(m, "__file__", None) and "/dev_scripts/" in m.__file__ and n != "install_cave"]:
    del sys.modules[n]
sys.path[:0] = [ROOT + "/dev_scripts/inka_gym", ROOT + "/dev_scripts/mgba_headless", ROOT + "/dev_scripts/voyages/polish_content/headless"]
os.environ.setdefault("YARD", "/bin/false")
import play  # noqa: E402
import boot  # noqa: E402
from emu_lib import decode  # noqa: E402

M = "MAP_KANTU_CAVE_GALLERIES", "MAP_KANTU_CAVE_MELT_HALL", "MAP_KANTU_CAVE_SPRING"
T = ["TRAINER_FLAGS_START + TRAINER_GRUNT_KANTU_CAVE_%d" % i for i in (1, 2, 3, 4)]
c = play.constants(list(M) + ["VAR_KANTU_CAVE_HEATERS - VARS_START"] + T + ["FLAG_ITEM_KANTU_CAVE_FULL_RESTORE"])
MM, HEAT, TF = dict(zip(M, c)), c[3], c[4:8]
H = IC.halls()
G = play.Game(sys.argv[1], sys.argv[2])
e = G.e
LAYOUT = {"G": "KantuCave_Galleries", "H": "KantuCave_MeltHall", "S": "KantuCave_Spring"}
stored = lambda p: list(struct.unpack("<%dH" % (os.path.getsize(p) // 2), open(p, "rb").read()))


def here():
    g, n = e.read(e.r32("gSaveBlock1Ptr") + 4, 2)
    return n | g << 8


def heaters(x=None):
    a = e.r32("gSaveBlock1Ptr") + G.vars + 2 * HEAT
    if x is not None:
        e.w16(a, x)
    return e.r16(a)


def grid():
    w, h, p = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    return w, struct.unpack("<%dH" % (w * h), e.read(p, w * h * 2))


def want(k):
    """the room's squares for the heaters as the save has them, from the map's own file and the header's table"""
    h, v = H[k], stored("data/layouts/%s/map.bin" % LAYOUT[k])
    bits, now = IC.HEATER_BIT[k], heaters()
    rows = [l for l in open("src/data/kantu_cave.h").read().split("static const struct KantuCaveSquare sKantuCave%s[] =" % LAYOUT[k].split("_")[1])[1].split("};")[0].splitlines() if l.strip().startswith("{") and "," in l]
    for r in rows:
        x, y, bit, on, off = [s.strip() for s in r.strip(" {},").split(",")]
        shut = now & 0xF == 0xF if bit == "KANTU_CAVE_ALL_OFF" else now >> int(bit) & 1
        v[int(y) * h.w + int(x)] = int(off if shut else on, 16)
    return v


def check(k):
    w, raw = grid()
    h, v = H[k], want(k)
    bad = [(i % h.w, i // h.w) for i, b in enumerate(v) if raw[i % h.w + 7 + (i // h.w + 7) * w] != b]
    assert not bad, (k, bin(heaters()), bad[:6], len(bad))


def warp(m):
    for _ in range(3):
        boot.warp(e, MM[m] >> 8, MM[m] & 255, 0)
        G.wait()
        if here() == MM[m]:
            return
    raise SystemExit("the debug warp missed " + m)


def party():
    """the debug menu's party, as play_up.py gives it"""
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


fought = []


def caught():
    e.frames(6)
    if not G.locked():
        return False
    before = [G.flag(t) for t in TF]
    G.shot("seen"), G.fight("at_%d_%d" % G.where()[1:]), G.wait()
    new = [i + 1 for i, t in enumerate(TF) if G.flag(t) and not before[i]]
    assert len(new) == 1, ("which grunt?", new)
    fought.append(new[0])
    print("   grunt", new[0], "saw the player at", G.where()[1:], flush=True)
    return True


def go(to):
    """one walk or slide of the proof"""
    _, x, y = G.where()
    d = play.DIR[(to[0] > x) - (to[0] < x), (to[1] > y) - (to[1] < y)]
    for _ in range(4):
        e.press(d, hold=8, after=12)
        for _ in range(60):                                          # a slide: wait until the player stops
            now = G.where()
            e.frames(6)
            if G.where() == now:
                break
        if caught():
            return go(to) if G.where()[1:] != to else None
        if G.where()[1:] == to:
            return
    G.shot("stuck")
    raise SystemExit("from %s %s should end at %s, ended at %s" % ((x, y), d, to, G.where()[1:]))


def switch(bit):
    before = heaters()
    e.press("UP", hold=2, after=16), e.press("A", after=40)
    said = []
    for _ in range(30):
        e.frames(60)
        if text() not in said:
            said.append(text())
        if heaters() != before:
            break
        e.press("A", after=10)
    G.wait()
    assert heaters() == before ^ 1 << bit, ("the heater didn't change", bit, bin(before), bin(heaters()), said)
    return said[0]


def solve(k):
    h = H[k]
    r = h.prove()
    assert r, k
    assert G.where()[1:] == h.start, (k, G.where(), h.start)
    for (at, off), sw in r["path"]:
        if sw is not None:
            said = switch(IC.HEATER_BIT[k][sw])
            check(k)
            print("  heater", sw, "->", "off" if off >> sw & 1 else "on", repr(said), flush=True)
        else:
            go(at)
    print(k, "solved in", r["moves"], "moves, heaters used", r["order"], flush=True)


try:
    party()
    heaters(0)
    for t in TF:
        G.flag(t, 0)
    warp("MAP_KANTU_CAVE_GALLERIES"), G.shot("galleries")
    check("G")
    solve("G"), G.shot("galleries_solved")
    e.press("UP", hold=12, after=150), G.wait()
    assert here() == MM["MAP_KANTU_CAVE_MELT_HALL"], G.where()
    assert G.where()[1:] == H["H"].start, G.where()
    check("H"), G.shot("melt_hall")
    solve("H"), G.shot("melt_hall_solved")
    assert heaters() & 0xF == 0xF
    e.press("UP", hold=12, after=150), G.wait()
    assert here() == MM["MAP_KANTU_CAVE_SPRING"], G.where()
    check("S"), G.shot("spring")
    print("grunts fought:", fought)
    # back the way you came: the rooms stay as you left them
    for _ in range(3):
        e.press("DOWN", hold=12, after=150)
        if here() != MM["MAP_KANTU_CAVE_SPRING"]:
            break
    G.wait()
    assert here() == MM["MAP_KANTU_CAVE_MELT_HALL"], G.where()
    check("H"), G.shot("back_in_the_hall")
    heaters(0b10101), warp("MAP_KANTU_CAVE_MELT_HALL"), check("H"), warp("MAP_KANTU_CAVE_GALLERIES"), check("G")
    print("as the save has them: checked")
    print("PASSED")
except BaseException:
    G.shot("stopped")
    raise
finally:
    e.close()
