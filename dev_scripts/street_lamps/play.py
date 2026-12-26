#!/usr/bin/env python3
"""Z7 headless proof: the new lamps and cones in the built game, by day and by night.

    Z7_RUNNER=<wrapper> Z7_PORT=<port> <venv python> -I play.py ROM_STEM TREE SHOTDIR

ROM_STEM.gba/.elf is a build with gHarnessKeys (dev_scripts/mgba_headless). TREE is the checkout it was built from.
Quickstart drops a new game in Tosa Port; the debug menu warps; the fake clock (first 7 bytes of gSaveBlock3Ptr) makes
night. For each place: the live map (gBackupMapLayout) must hold the installed blocks, the player walks to the lamp, and
a lamp's foot must stop the player. Screenshots go to SHOTDIR.
"""
import json
import os
import struct
import sys
from collections import deque

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "..", "mgba_headless"))
import gba  # noqa: E402
import ts  # noqa: E402

if os.environ.get("Z7_RUNNER"):
    gba.RUNNER = os.environ["Z7_RUNNER"]
PORT = int(os.environ.get("Z7_PORT", "2345"))
ROM, TREE, SHOTS = sys.argv[1], sys.argv[2], sys.argv[3]
os.makedirs(SHOTS, exist_ok=True)
T = ts.Tree(TREE)
G = json.load(open(os.path.join(TREE, "data/maps/map_groups.json")))
FAILS = []

# map folder, cell to look at, foot cell to bump into from the north (None: no foot test)
PLACES = [
    ("TosaPort", (24, 31), (25, 32)),
    ("TimahCity", (20, 9), (19, 10)),
    ("TimahCity", (34, 15), (34, 16)),
    ("NightSafari_Plaza", (18, 6), None),
    ("UbeCity", (12, 13), None),
    ("JuranCity", (38, 12), None),
    ("TimahCity", (19, 33), None),
    ("HolonVillage", (12, 38), None),
    ("ChanguAirport", (3, 27), None),
]


def log(ok, what):
    print(("PASS " if ok else "FAIL ") + what, flush=True)
    if not ok:
        FAILS.append(what)


def cb2(e):
    return e.r32(e.sym("gMain") + 4) & ~1


def free(e):
    return cb2(e) == e.sym("CB2_Overworld") & ~1 and e.r8("sLockFieldControls") == 0


def settle(e, limit=40):
    for _ in range(limit):
        if free(e):
            return True
        e.press("B", after=16)
    return free(e)


def pos(e):
    sb1 = e.r32("gSaveBlock1Ptr")
    x, y = struct.unpack("<hh", e.read(sb1, 4))
    g, n = e.read(sb1 + 4, 2)
    return x, y, g, n


def set_clock(e, hour):
    sb3 = e.r32("gSaveBlock3Ptr")
    c = bytearray(e.read(sb3, 7))
    c[4], c[5], c[6] = hour, 0, 0
    e.write(sb3, bytes(c))


def where(folder):
    grp = [g for g in G["group_order"] if folder in G[g]][0]
    return G["group_order"].index(grp), G[grp].index(folder)


def warp(e, folder, warp_id):
    group, num = where(folder)
    e.press("R", "START", after=60); e.press("A", after=30); e.press("DOWN"); e.press("A", after=30)
    for _ in range(group):
        e.press("UP", after=6)
    e.press("A", after=20)
    for _ in range(num):
        e.press("UP", after=6)
    e.press("A", after=20)
    for _ in range(warp_id):
        e.press("UP", after=6)
    e.press("A", after=260)
    settle(e)
    return pos(e)


class Map:
    def __init__(self, folder):
        self.m = json.load(open(os.path.join(TREE, "data/maps", folder, "map.json")))
        name = [k for k, v in T.layouts.items() if v["id"] == self.m["layout"]][0]
        self.name = name
        _, self.w, self.h, self.cells = T.layout(name)
        self.objs = {(o["x"], o["y"]) for o in self.m.get("object_events") or []}

    def cell(self, x, y):
        v = self.cells[y * self.w + x]
        return v & 0x3FF, (v >> 10) & 3, v >> 12

    def reach(self, start):
        """BFS over cells a walker can enter: collision 0, no people, not water (elevation 1), heights joined."""
        prev = {start: None}
        q = deque([start])
        D = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}
        while q:
            c = q.popleft()
            for (dx, dy), d in D.items():
                n = (c[0] + dx, c[1] + dy)
                if n in prev or not (0 <= n[0] < self.w and 0 <= n[1] < self.h) or n in self.objs:
                    continue
                _, coll, el = self.cell(*n)
                _, _, e0 = self.cell(*c)
                if coll or el == 1 or not (el == e0 or el in (0, 15) or e0 in (0, 15)):
                    continue
                prev[n] = (c, d)
                q.append(n)
        return prev

    def route(self, start, goal):
        prev = self.reach(start)
        best = min(prev, key=lambda c: (abs(c[0] - goal[0]) + abs(c[1] - goal[1])))
        out, c = [], best
        while prev[c]:
            c, d = prev[c]
            out.append(d)
        return best, out[::-1]


def check_live(e, mp, area):
    """gBackupMapLayout: width, height, map pointer; the map sits 7 cells in from each edge"""
    w, h, p = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    x0, y0, x1, y1 = area
    bad = 0
    for y in range(y0, y1):
        row = struct.unpack(f"<{x1 - x0}H", e.read(p + 2 * ((x0 + 7) + (y + 7) * w), 2 * (x1 - x0)))
        for x, v in zip(range(x0, x1), row):
            if v & 0x3FF != mp.cell(x, y)[0]:
                bad += 1
    return bad


FEET = {"TosaPort": [(25, 32), (22, 34)],
        "TimahCity": [(19, 10), (34, 16), (13, 29), (19, 34), (23, 10), (15, 19), (22, 28), (30, 30)]}


def check_feet(e, folder):
    w, h, p = struct.unpack("<iiI", e.read(e.sym("gBackupMapLayout"), 12))
    for x, y in FEET.get(folder, []):
        v = struct.unpack("<H", e.read(p + 2 * ((x + 7) + (y + 7) * w), 2))[0]
        log((v >> 10) & 3 == 1, f"{folder}: live foot cell {(x, y)} is solid ({v:#06x})")


def step(e, d):
    e.press(d, hold=16, after=8)


def when_day(tag):
    return tag.endswith("_day")


def visit(e, folder, look, foot, tag):
    mp = Map(folder)
    ws = mp.m["warp_events"]
    wid = min(range(len(ws)), key=lambda i: abs(ws[i]["x"] - look[0]) + abs(ws[i]["y"] - look[1]))
    p = warp(e, folder, wid)
    ok = (p[2], p[3]) == where(folder)
    log(ok, f"{folder}: warped in at {p[:2]}")
    if not ok:
        return
    for _ in range(3):                                 # doors walk you out a step: wait until the player is free
        settle(e)
    for _ in range(4):                                 # scenes (the starter bag) and map previews can cut a walk short
        best, steps = mp.route(pos(e)[:2], look)
        for d in steps:
            step(e, d)
        for _ in range(80):
            if free(e):
                break
            e.press("A", after=30)
        e.frames(60)
        if pos(e)[:2] == best:
            break
    p = pos(e)
    log(p[:2] == best, f"{folder}: walked to {best} (now {p[:2]})")
    bad = check_live(e, mp, (max(0, look[0] - 7), max(0, look[1] - 5), min(mp.w, look[0] + 8), min(mp.h, look[1] + 6)))
    if when_day(tag):
        check_feet(e, folder)
    log(bad == 0, f"{folder}: live map matches the installed layout round {look} ({bad} cells differ)")
    e.frames(30)
    e.shot(os.path.join(SHOTS, f"{tag}.png"))
    if foot:
        above = (foot[0], foot[1] - 1)
        _, steps = mp.route(pos(e)[:2], above)
        for d in steps:
            step(e, d)
        settle(e)
        at = pos(e)[:2]
        step(e, "DOWN")
        step(e, "DOWN")
        after = pos(e)[:2]
        if at == above:
            log(after == above, f"{folder}: the foot at {foot} stops the player (at {at}, then {after})")
        else:
            print(f"     ({folder}: someone stood in the way of {above}; the live-map check above covers the foot)")
        e.shot(os.path.join(SHOTS, f"{tag}_on_pole.png"))


def main():
    e = gba.Emu(ROM + ".gba", ROM + ".elf", port=PORT)
    try:
        e.frames(400); e.press("START", after=120); e.press("SELECT", after=400)
        for _ in range(60):
            if cb2(e) == e.sym("CB2_Overworld") & ~1:
                break
            e.press("A", after=30)
        settle(e)
        log(free(e), f"quickstart: overworld at {pos(e)}")
        for d in ("UP", "UP", "RIGHT", "RIGHT"):
            step(e, d)
        for _ in range(80):
            if free(e):
                break
            e.press("A", after=30)
        log(free(e), "the starter scene is over")
        for hour, when in ((12, "day"), (22, "night")):
            set_clock(e, hour)
            e.frames(10)
            for i, (folder, look, foot) in enumerate(PLACES):
                visit(e, folder, look, foot if when == "day" else None, f"{i:02d}_{folder}_{when}")
    finally:
        e.close()
    print(f"{len(FAILS)} failed" if FAILS else "all passed", flush=True)
    sys.exit(1 if FAILS else 0)


if __name__ == "__main__":
    main()
