"""The water plant's site at Kantu Falls and the wells in the Reserve, walked through in the headless emulator at every stage.

Into Kantu Falls on foot over the edge from Route 304, so the new tiles are loaded the way a player loads them. At each stage: the layout in memory is the right one,
only that stage's people are there, every way through can be walked, and everybody and every sign that has something to say says it. Then a save at stage 5, loaded.
No Pokémon with the player: a follower gets in the way of the A button. Port 2345, one emulator at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_site.py <rom, without .gba> <folder for pictures> [falls|reserve] [stages, as 2345]"""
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

LOOKS = {"KantuFalls": {2: "Pegs", 3: "Digging", 4: "Building", 5: "WarmRiver", 6: "Stopped", 7: "Centre"},
         "NorthTosaReserve": {2: "Pegs", 3: "Digging", 4: "Wells", 5: "WarmPonds", 6: "Wells", 7: "FilledIn"}}
SIGNS = {"SiteSign": (6,), "MapBoard": (7,), "Door": (4, 6, 7), "Peg": (2,), "Hole": (3, 7), "Shed": (4, 5, 6), "Pump": (4, 5, 6)}
WAYS = {"KantuFalls": ((53, 39), (49, 42), (52, 60), (37, 56), (63, 41)), "NorthTosaReserve": ((28, 12), (27, 55), (20, 92))}
V = "VAR_WATER_PLANT_STATE", "VAR_WATER_PLANT_TOWN"
M = "MAP_KANTU_FALLS", "MAP_ROUTE304", "MAP_NORTH_TOSA_RESERVE"
c = play.constants(["%s - VARS_START" % v for v in V] + list(M) + ["FLAG_KANTU_FALLS_HARU_SEEN", "FLAG_KANTU_COURTNEY_DEFEATED"])
VV, MM, (HARU, COURTNEY) = dict(zip(V, c)), dict(zip(M, c[len(V):-2])), c[-2:]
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


def path(goal):
    """dry land, round the tall grass (wild Pokémon) and everybody who's about"""
    w, h, raw = grid()
    shut = {(x, y) for _, x, y, _ in G.objects()[1:]}
    _, x, y = G.where()
    prev, q = {(x, y): None}, deque([(x, y)])
    while q:
        p = q.popleft()
        if p == goal:
            o = []
            while p:
                o.append(p)
                p = prev[p]
            return o[::-1]
        for d in play.DIR:
            n = p[0] + d[0], p[1] + d[1]
            i = n[0] + 7 + (n[1] + 7) * w
            if n in prev or n in shut or n[0] < 0 or n[1] < 0 or n[0] >= w - 15 or n[1] >= h - 14 or raw[i] & 0xC00 or raw[i] >> 12 == 1 or raw[i] & 1023 == 0x00D:
                continue
            prev[n] = p
            q.append(n)
    return None


def go(goal):
    tries = 0
    while G.where()[1:] != goal:
        p = path(goal)
        if p is None or len(p) < 2:
            tries += 1
            if tries > 25:
                G.shot("no_way")
                raise SystemExit("no way to %s from %s" % (goal, G.where()))
            e.frames(40)
            continue
        e.press(play.DIR[p[1][0] - p[0][0], p[1][1] - p[0][1]], hold=8, after=12)
        assert not G.locked(), ("stopped on the way", goal, G.where())


def say(x, y, what):
    for d in ((0, 1), (-1, 0), (1, 0), (0, -1)):
        if G.where()[1:] == (x + d[0], y + d[1]) or path((x + d[0], y + d[1])):
            go((x + d[0], y + d[1]))
            break
    else:
        return None
    before = G.locked()
    e.press(play.DIR[-d[0], -d[1]], hold=2, after=16), e.press("A", after=60)
    if before or not G.locked():
        return ""
    out = []
    for _ in range(30):
        e.frames(150)
        t = decode(e.read(e.sym("gStringVar4"), 0x180)).strip()
        if t and t not in out:
            out.append(t)
        if not G.locked():
            break
        e.press("A", after=30)
    else:
        G.shot("stuck")
        raise SystemExit("stuck talking to " + what)
    return " | ".join(out)


def look(m, n):
    """the map in memory is this stage's"""
    w, h, raw = grid()
    k = LOOKS[m].get(n)
    v = stored("data/layouts/%s%s/map.bin" % (m, "_" + k if k else ""))
    mw = 65 if m == "KantuFalls" else 40
    bad = [(i % mw, i // mw) for i, b in enumerate(v) if raw[i % mw + 7 + (i // mw + 7) * w] != b]
    assert not bad, ("the wrong layout", n, bad[:5], len(bad))


def stage(m, n):
    var("VAR_WATER_PLANT_STATE", n)
    G.flag(HARU, 1)                                                  # Haru's meeting on the road (W4) has its own test, play_up.py
    G.flag(COURTNEY, int(n >= 6))                                    # stage 6 comes from beating her (W6), which has its own test, play_courtney.py
    if m == "KantuFalls":
        warp("MAP_ROUTE304")
        var("VAR_WATER_PLANT_STATE", n)
        go((0, 14)), G.shot("%d_route304" % n)
        e.press("LEFT", hold=10, after=60), G.wait()
        assert here() == MM["MAP_KANTU_FALLS"], G.where()
    else:
        warp("MAP_ROUTE304"), warp("MAP_NORTH_TOSA_RESERVE")
    look(m, n)
    js = json.load(open("data/maps/%s/map.json" % m))
    want = [(i + 1, o) for i, o in enumerate(js["object_events"]) if o["flag"] == "FLAG_TEMP_WATER_SITE_HIDE_%d" % n]
    others = {i + 1 for i, o in enumerate(js["object_events"]) if o["flag"] != "0"} - {i for i, _ in want}
    bad, shots = [], {"KantuFalls": ((52, 42), (46, 51 if n in (6, 7) else 54)), "NorthTosaReserve": ((27, 18), (27, 33), (27, 49))}[m]
    for q in WAYS[m] + shots:
        if q in shots and (path(q) is None):
            q = min((p for p in ((q[0] + i, q[1] + j) for i in range(-3, 4) for j in range(-3, 4)) if p == G.where()[1:] or path(p)), key=lambda p: abs(p[0] - q[0]) + abs(p[1] - q[1]))
        go(q)
        assert not others & {l for l, *_ in G.objects()}, ("somebody from another stage", n)
        if q not in WAYS[m]:
            G.shot("%d_%s" % (n, m))
    for i, o in want:
        if o["script"] == "NULL":
            continue
        t = say(o["x"], o["y"], o["script"])
        print("   %d %-34s %s" % (n, o["script"][o["script"].index("Script_") + 7:], repr(t)))
        if not t:
            bad.append(o["script"])
    for o in js["bg_events"]:
        s = o["script"].split("_")[-1]
        if n in SIGNS.get(s, ()):
            t = say(o["x"], o["y"], s)
            print("   %d %-34s %s" % (n, s + " (%d, %d)" % (o["x"], o["y"]), repr(t)))
            if not t:
                bad.append(s)
    for l, x, y in [(i + 1, o["x"], o["y"]) for i, o in enumerate(js["object_events"]) if o["flag"] == "0" and m == "KantuFalls" and (o["x"], o["y"]) == (49, 39)]:
        print("   %d the sage by the pool  %s" % (n, repr(say(x, y, "sage"))))
    print(m, "stage", n, "silent:", bad)
    return bad


def warp(m):
    for _ in range(3):
        boot.warp(e, MM[m] >> 8, MM[m] & 255, 0)
        G.wait()
        if here() == MM[m]:
            return
    raise SystemExit("the debug warp missed " + m)


def reload():
    """save where the player stands, reset, and come back to the same map with the same layout"""
    at = G.where()
    e.press("START", after=40)
    for _ in range(9):
        if e.r8("sStartMenuCursorPos") == list(e.read(e.sym("sCurrentStartMenuActions"), 9)).index(play.SAVE):
            break
        e.press("DOWN", after=12)
    for _ in range(7):
        e.press("A", after=90)
    e.frames(200), G.wait()
    e.press("A", "B", "START", "SELECT", hold=10, after=500)
    for i in range(40):
        e.press("START" if i < 3 else "A", after=90)
        if G.overworld():
            break
    G.wait(), e.frames(60)
    assert G.where() == at, (G.where(), at)
    look("KantuFalls", 5), G.shot("loaded")
    print("saved at stage 5 and loaded: the same layout")


try:
    silent, which = [], sys.argv[3] if len(sys.argv) > 3 else "falls reserve"
    ns = [int(k) for k in (sys.argv[4] if len(sys.argv) > 4 else "01234567")]
    for m in (["KantuFalls"] if "falls" in which else []) + (["NorthTosaReserve"] if "reserve" in which else []):
        for n in ns:
            silent += stage(m, n)
            if m == "KantuFalls" and n == 5:
                reload()
            sys.stdout.flush()
    assert not silent, silent
    print("PASSED")
except BaseException:
    G.shot("stopped")
    raise
finally:
    e.close()
