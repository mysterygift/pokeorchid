"""Headless check of the Eight Island map preview on a harness ROM (gHarnessKeys), quickstart save.

    TM_RUNNER=<runner on a free port> TM_PORT=<port> .venv/bin/python -B dev_scripts/map_previews/play_eight.py <rom stem> <shots dir>
"""
import sys, os, json, struct
WT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
sys.path.insert(0, WT + "/dev_scripts/townmap_previews")
import emu
from PIL import Image

rom, out = sys.argv[1], sys.argv[2]
(EIGHT, RUINS, SEEN2, MSEC_EIGHT) = emu.constants(["MPS_EIGHT_ISLAND", "MPS_ABYSSAL_RUINS", "offsetof(struct SaveBlock3, mapPreviewsSeen2)", "MAPSEC_EIGHT_ISLAND"])
G = json.load(open(WT + "/data/maps/map_groups.json"))
def where(folder):
    for gname in G["group_order"]:
        if folder in G[gname]:
            return G["group_order"].index(gname), G[gname].index(folder)
g = emu.Game(rom, out)
e = g.e
fails = []
def check(name, ok, detail=""):
    print(("PASS " if ok else "FAIL ") + name + (" (%s)" % detail if detail else ""), flush=True)
    if not ok:
        fails.append(name)

pic = Image.open(WT + "/dev_scripts/map_previews/mockups/eight_island/eight_island.png").convert("RGB").crop((0, 24, 240, 136))
def likeness(path):
    im = Image.open(path).convert("RGB").crop((0, 24, 240, 136))
    a, b = im.load(), pic.load()
    n = sum(1 for y in range(0, 112, 2) for x in range(0, 240, 2) if sum(abs(p - q) for p, q in zip(a[x, y], b[x, y])) < 30)
    return n / (120 * 56)

def area():
    return e.r8(e.sym("sPreviewArea"))

def seen(i):
    return e.r8(e.r32("gSaveBlock3Ptr") + SEEN2 + (i - 64) // 8) >> (i % 8) & 1

def warp(folder, w=0, watch=True):
    """debug warp; watch the screen afterwards for the picture"""
    grp, num = where(folder)
    e.press("R", "START", after=60); e.press("A", after=30); e.press("DOWN"); e.press("A", after=30)
    for _ in range(grp): e.press("UP", after=4)
    e.press("A", after=20)
    for _ in range(num): e.press("UP", after=4)
    e.press("A", after=20)
    for _ in range(w): e.press("UP", after=4)
    e.press("A", after=1)
    best, bestp = 0, None
    for k in range(60):
        e.frames(10)
        p = os.path.join(out, "_tmp.png"); e.shot(p, scale=1)
        l = likeness(p)
        if l > best:
            best = l
            bestp = os.path.join(out, "best_%s.png" % folder); os.replace(p, bestp)
    for _ in range(30):
        if g.overworld() and e.r8("sLockFieldControls") == 0:
            break
        e.press("B", after=30)
    sb1 = e.r32("gSaveBlock1Ptr"); gg, nn = e.read(sb1 + 4, 2)
    check("warp to %s arrived" % folder, (gg, nn) == (grp, num), "%d.%d" % (gg, nn))
    return best, bestp

check("Eight Island not seen on a new game", seen(EIGHT) == 0)
best, p = warp("EightIsland")
check("arriving at Eight Island shows its picture", best > .9, "%.2f of the screen matches" % best)
if p: os.replace(p, os.path.join(out, "01_eight_island_preview.png"))
check("preview area is Eight Island", area() == EIGHT, area())
check("Eight Island's seen bit set", seen(EIGHT) == 1)
g.shot("eight_island_after")

# inside a house: no picture, and none on coming back out
best, _ = warp("EightIsland_PokemonCenter_1F")
check("Pokemon Center: no picture", best < .5, "%.2f" % best)
best, _ = warp("EightIsland", 1)
check("back out of the Center: no picture again", best < .5, "%.2f" % best)
# the ruins keep their own picture; the sea floor shows nothing and keeps the area
best, _ = warp("AbyssalRuins_GateHall")
check("Abyssal Ruins: preview area is the ruins", area() == RUINS, area())
best, _ = warp("Underwater_EightIsland")
check("sea floor from the ruins: no Eight Island picture", best < .5, "%.2f" % best)
check("sea floor keeps the ruins' area", area() == RUINS, area())
best, p = warp("EightIsland")
check("up from the sea floor after the ruins: Eight Island's picture again", best > .9, "%.2f" % best)
best, _ = warp("Underwater_EightIsland")
check("diving from the island: no picture", best < .5, "%.2f" % best)
check("sea floor keeps the island's area", area() == EIGHT, area())
best, _ = warp("EightIsland")
check("surfacing straight back: no picture", best < .5, "%.2f" % best)

# the Town Map's panel, from the island
g.give_key_item(g.town_map)
e.press("START", after=40); e.press("A", after=90)
for _ in range(4):
    e.press("RIGHT", after=30)
e.press("A", after=30); e.press("A", after=150)
check("Town Map opened", g.cb2() == "MCB2_FieldUpdateRegionMap", g.cb2())
e.frames(90)
check("Town Map: no panel when it opens", e.r8(e.sym("sPanel") + 2) == 0)
e.press("LEFT", hold=2, after=20); e.press("RIGHT", hold=2, after=90)   # the panel waits for the cursor to move and rest
panel = e.r8(e.sym("sPanel") + 2) == 1
check("Town Map: Eight Island's panel open", panel)
mapsec = e.r16(e.sym("gRegionMap") + 0) if "gRegionMap" in e.syms else None
g.shot("town_map_eight_island_panel")
g.close()
print("%d failed" % len(fails) if fails else "all passed")
