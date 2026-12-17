"""The way up to Kantu Peak at WATER_PLANT_WARM_RIVER (W4), played in the headless emulator.

In from Route 304: Haru stops the player on the road, the sage gives Waterfall, and the player swims and climbs from the sage's pool, over the edge on to Kantu Peak, to the
cave door, past both grunts. Then the cave, out again, down to the falls, the poolside meeting for somebody from the south, Meru's call (once, only in a town),
and the Peak frozen again at stage 6. The debug menu's party does the swimming, and battles are fought with the enemy's HP at 1. Port 2345, one emulator at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_up.py <rom, without .gba> <folder for pictures>"""
import json
import os
import struct
import sys
from collections import deque

ROOT = os.getcwd()
sys.path[:0] = [ROOT + "/dev_scripts/inka_gym", ROOT + "/dev_scripts/mgba_headless", ROOT + "/dev_scripts/voyages/polish_content/headless", ROOT + "/dev_scripts/water_plant"]
os.environ.setdefault("YARD", "/bin/false")
import play  # noqa: E402
import boot  # noqa: E402
from emu_lib import decode  # noqa: E402

V = "VAR_WATER_PLANT_STATE", "VAR_WATER_PLANT_TOWN", "VAR_REPEL_STEP_COUNT"
M = "MAP_KANTU_FALLS", "MAP_ROUTE304", "MAP_ROUTE303", "MAP_KANTU_PEAK", "MAP_KANTU_CAVE", "MAP_FABER_TOWN"
FL = "FLAG_RECEIVED_HM_WATERFALL", "FLAG_KANTU_FALLS_MERU_CALLED", "FLAG_KANTU_FALLS_HARU_SEEN", "TRAINER_FLAGS_START + TRAINER_GRUNT_KANTU_PEAK_1", "TRAINER_FLAGS_START + TRAINER_GRUNT_KANTU_PEAK_2"
c = play.constants(["%s - VARS_START" % v for v in V] + list(M) + list(FL))
VV, MM, FF = dict(zip(V, c)), dict(zip(M, c[len(V):])), dict(zip(("HM", "MERU", "HARU", "G1", "G2"), c[len(V) + len(M):]))
FALL, STONE = {0x0B3, 0x0B9, 0x0BB, 0x0BC}, 0x203                   # General's waterfall, and the hopping stone nobody swims past
G = play.Game(sys.argv[1], sys.argv[2])
e = G.e
stored = lambda p: list(struct.unpack("<%dH" % (os.path.getsize(p) // 2), open(p, "rb").read()))


def var(v, x):
    e.w16(e.r32("gSaveBlock1Ptr") + G.vars + 2 * VV[v], x)


def here():
    g, n = e.read(e.r32("gSaveBlock1Ptr") + 4, 2)
    return n | g << 8


def grid():
    w, h, p = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    raw = struct.unpack("<%dH" % (w * h), e.read(p, w * h * 2))
    return w, h, raw


def warp(m):
    for _ in range(3):
        boot.warp(e, MM[m] >> 8, MM[m] & 255, 0)
        G.wait()
        if here() == MM[m]:
            return
    raise SystemExit("the debug warp missed " + m)


def route(goal, near=False):
    """[(direction, what)]: on foot, on to the water, along it, up the falls"""
    w, h, raw = grid()
    shut = {(x, y) for l, x, y, _ in G.objects()[1:] if l < 200}       # not the Pokémon behind the player
    cell = lambda p: raw[p[0] + 7 + (p[1] + 7) * w]
    deck = lambda p: cell(p) >> 12 == 15                               # a bridge: over it on foot, under it afloat
    wet = lambda p: cell(p) >> 12 == 1
    s = *G.where()[1:], e.r8("gPlayerAvatar") >> 3 & 1                 # x, y, afloat
    prev, q = {s: None}, deque([s])
    while q:
        p = q.popleft()
        if p[:2] == goal or near and abs(p[0] - goal[0]) + abs(p[1] - goal[1]) == 1:
            o = []
            while prev[p]:
                o.append(prev[p][1:])
                p = prev[p][0]
            return o[::-1]
        for d, k in play.DIR.items():
            n = p[0] + d[0], p[1] + d[1]
            if not (0 <= n[0] < w - 15 and 0 <= n[1] < h - 14) or n in shut or cell(n) & 0xC00 or cell(n) & 1023 == STONE or p[2] and cell(n) >> 12 == 4:
                continue
            what = "go"
            if cell(n) & 1023 in FALL:
                if not p[2] or k != "UP":
                    continue
                while cell(n) & 1023 in FALL:
                    n = n[0], n[1] - 1
                    if n[1] < 0:
                        n = n[0], 0
                        break
                what = "climb"
            elif wet(n) and not p[2]:
                what = "surf"
            n = *n, int(wet(n) or cell(n) & 1023 in FALL or deck(n) and p[2])
            if n not in prev:
                prev[n] = p, k, what
                q.append(n)
    return None


def text():
    return decode(e.read(e.sym("gStringVar4"), 0x180)).strip()


def listen(key="A"):
    """read everything until the player can move"""
    out = []
    for _ in range(60):
        e.frames(150)
        if text() and text() not in out:
            out.append(text())
        if G.overworld() and not G.locked():
            return out
        e.press(key, after=30)
    G.shot("stuck")
    raise SystemExit("stuck: %s" % out)


met = []


def busy():
    """something has stopped the player: a wild Pokémon or a Trainer"""
    for _ in range(10):                                              # the hop ashore locks the controls for a moment, too
        e.frames(8)
        if G.overworld() and not G.locked():
            return False
    G.shot("stopped_by"), G.fight("at_%d_%d" % G.where()[1:]), G.wait()
    met.append(G.where())
    return True


def travel(goal, near=False):
    still = 0
    while G.where()[1:] != goal:
        r = route(goal, near)
        if r == []:
            break
        if r is None or still > 20:
            G.shot("no_way")
            raise SystemExit("no way to %s from %s" % (goal, G.where()))
        at = G.where()
        d, what = r[0]
        if what == "go":
            e.press(d, hold=8, after=12)
        else:
            e.press(d, hold=2, after=20), e.press("A", after=110)
            said = text()
            for _ in range(20):
                if G.overworld() and not G.locked():
                    break
                e.press("A", after=60)
            if G.where() == at and still:
                G.shot("wont"), print("  ", what, "at", at, repr(said))
            G.wait()
            if G.where() != at:
                print("  ", what, at[1:], "->", G.where()[1:], flush=True)
        busy()
        still = still + 1 if G.where() == at else 0
    e.frames(20)


def check(layout, width):
    w, h, raw = grid()
    bad = [(i % width, i // width) for i, b in enumerate(stored("data/layouts/%s/map.bin" % layout)) if raw[i % width + 7 + (i // width + 7) * w] != b]
    assert not bad, (layout, bad[:5], len(bad))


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


def cross(d, to):
    frm = here()
    for _ in range(6):
        e.press(d, hold=10, after=60), G.wait()
        if here() != frm:
            break
    assert here() == MM[to], (to, G.where())
    print("over the edge to", to, G.where()[1:], flush=True)


def people():
    return sorted(l for l, *_ in G.objects() if 0 < l < 200)


def talk(who):
    """go to where this person stands now, and talk"""
    if who not in people():
        travel((37, 20))
    q = next((x, y) for l, x, y, _ in G.objects() if l == who)
    travel(q, near=True)
    _, x, y = G.where()
    e.press(play.DIR[q[0] - x, q[1] - y], hold=2, after=16), e.press("A", after=60)
    assert G.locked(), ("no answer", who, G.where(), q)
    if text().startswith(("Nobody", "She said to")):
        G.fight("talk%d" % who), G.wait()
        return talk(who)
    out = listen()
    print("grunt", who, "afterwards:", out, flush=True)
    return out


try:
    assert not G.flag(G.badge)                                       # Frea's Badge: Waterfall must not need it
    party()
    G.flag(FF["MERU"], 0), G.flag(FF["HARU"], 0), G.flag(FF["HM"], 0)
    warp("MAP_ROUTE304")
    var("VAR_WATER_PLANT_STATE", 5), var("VAR_REPEL_STEP_COUNT", 250)
    travel((0, 14))
    assert not G.flag(FF["MERU"]), "Meru rang outside a town"
    cross("LEFT", "MAP_KANTU_FALLS"), check("KantuFalls_WarmRiver", 65)
    r = G.where()[2]
    for x in range(63, 57, -1):
        e.press("LEFT", hold=8, after=12)
    e.frames(30), G.shot("haru")
    assert G.locked(), ("Haru didn't stop the player", G.where())
    print("Haru:", listen()), G.shot("haru_after")
    assert G.flag(FF["HARU"])
    travel((49, 42))
    e.press("UP", hold=2, after=16), e.press("A", after=60), G.shot("sage")
    print("Sage:", listen())
    assert G.flag(FF["HM"])
    e.press("A", after=60)
    print("Sage again:", listen())
    travel((46, 0)), G.shot("top_of_the_falls")
    cross("UP", "MAP_KANTU_PEAK"), check("KantuPeak_Melting", 58)
    travel((45, 22)), G.shot("top_shelf")
    assert 2 in people(), people()                                    # the other is out of sight from here
    travel((40, 20)), G.shot("meltwater")
    travel((34, 19)), G.shot("by_the_cave")
    print("stopped at", met, "grunts beaten:", G.flag(FF["G1"]), G.flag(FF["G2"]))
    assert G.flag(FF["G1"])
    assert talk(1) and talk(2) and G.flag(FF["G2"])
    G.shot("grunt")
    travel((34, 19))
    e.press("UP", hold=12, after=150), G.wait()
    assert here() == MM["MAP_KANTU_CAVE"], G.where()
    G.shot("cave")
    for _ in range(3):
        e.press("DOWN", hold=12, after=90)
        if here() == MM["MAP_KANTU_PEAK"]:
            break
    G.wait(), check("KantuPeak_Melting", 58), G.shot("out_again")
    print("into the cave and out:", G.where())
    for n, k in ((6, "KantuPeak"), (4, "KantuPeak")):
        var("VAR_WATER_PLANT_STATE", n), warp("MAP_ROUTE304"), warp("MAP_KANTU_PEAK"), check(k, 58), G.shot("peak_%d" % n)
        assert people() == [], (n, people())
    print("frozen at stages 4 and 6, and nobody there")
    G.flag(FF["HARU"], 0), var("VAR_WATER_PLANT_STATE", 5), warp("MAP_ROUTE304")
    travel((0, 14)), cross("LEFT", "MAP_KANTU_FALLS")
    travel((62, 44)), travel((52, 60)), travel((51, 43))        # over the grass, round the two triggers on the road
    e.press("LEFT", hold=8, after=12), e.press("LEFT", hold=8, after=40), G.shot("haru_poolside")
    assert G.locked(), ("no poolside meeting", G.where())
    print("Haru, from the pool:", listen())
    G.flag(FF["MERU"], 0)
    boot.warp(e, MM["MAP_FABER_TOWN"] >> 8, MM["MAP_FABER_TOWN"] & 255, 0)
    e.frames(200), G.shot("meru")
    print("Meru:", listen())
    assert G.flag(FF["MERU"]) and here() == MM["MAP_FABER_TOWN"]
    warp("MAP_ROUTE304"), warp("MAP_FABER_TOWN"), e.frames(120)
    assert not G.locked(), "Meru rang twice"
    print("PASSED")
except BaseException:
    G.shot("stopped")
    raise
finally:
    e.close()
