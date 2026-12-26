"""Headless proof of the Town Map previews (layout B), on a harness ROM built from this branch.

TM_RUNNER=... TM_PORT=... TM_SRC=<built tree> python prove.py <harness rom stem> <out dir>

Checks, each printed PASS or FAIL, with a frame captured for each screen:
  1. a new game records where it starts (Tosa Port's bit, and the mark that says the bytes are cleared);
  2. bytes left over from an old save (no mark) count for nothing, and the next change of map clears them;
  3. the Town Map from the Bag: no panel on opening; a picture and text for a visited landmark; text alone for a visited
     route (its bit) and for visited towns, at the top or the bottom away from the cursor; nothing for a place not
     visited; any move closes the panel;
  4. the Fly map (the field move's screen) still opens and flies, and the landing records a visit.
"""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu

rom, out = sys.argv[1], sys.argv[2]
g = emu.Game(rom, out)
e = g.e
(VISITED, VBYTES, TOSA_PORT, ROUTE_308) = emu.constants([
    "offsetof(struct SaveBlock3, townMapVisited)", "TOWN_MAP_VISITED_BYTES", "MAPSEC_TOSA_PORT", "MAPSEC_ROUTE_308"])
fails = []


def check(name, ok, detail=""):
    print(("PASS " if ok else "FAIL ") + name + (" (%s)" % detail if detail else ""))
    if not ok:
        fails.append(name)


def visited_bytes():
    return e.read(e.r32("gSaveBlock3Ptr") + VISITED, VBYTES)


def bit(b, mapsec):
    return b[mapsec // 8] >> (mapsec % 8) & 1


def panel_open():
    return g.cb2() == "MCB2_FieldUpdateRegionMap" and e.r8(e.sym("sPanel") + 2) == 1   # sPanel.open


# 1. a new game
b = visited_bytes()
check("new game: mark written", bytes(b[-4:]) == b"TMV1", bytes(b[-4:]).hex())
check("new game: Tosa Port recorded", bit(b, TOSA_PORT) == 1)

g.give_key_item(g.town_map)
SYS = 0x860
for f in range(0xF, 0x1F):
    g.flag(SYS + f, f != 0x1B)      # every Tosa town visited except Juran City (Lilycove's flag)
for m in (0, 1, 3, 4, 5):           # Kantu Falls, Mt. Batok, Railway Tunnels, Power Plant, Moongrove Marsh seen
    g.seen(m)

cur = [7, 12]


bag_opened = [False]


def open_map():
    e.press("START", after=40); e.press("A", after=90)
    if not bag_opened[0]:           # the Bag opens on the pocket it was left on
        for _ in range(4):
            e.press("RIGHT", after=30)
        bag_opened[0] = True
    e.press("A", after=30); e.press("A", after=150)
    check("Town Map opened from the Bag", g.cb2() == "MCB2_FieldUpdateRegionMap", g.cb2())


def close_map():
    e.press("B", after=90)
    for _ in range(3):
        e.press("B", after=60)
    for _ in range(20):
        if g.overworld():
            break
        e.press("B", after=40)
    check("back in the field", g.overworld(), g.cb2())


def go(x, y, wait=50):
    while cur[0] != x:
        d = "RIGHT" if x > cur[0] else "LEFT"
        e.press(d, after=10); cur[0] += 1 if d == "RIGHT" else -1
    while cur[1] != y:
        d = "DOWN" if y > cur[1] else "UP"
        e.press(d, after=10); cur[1] += 1 if d == "DOWN" else -1
    e.frames(wait)


# 2. bytes from an old save, with no mark: nothing counts, and they're cleared on the next map change
addr = e.r32("gSaveBlock3Ptr") + VISITED
e.write(addr, b"\xff" * VBYTES)
open_map()
go(16, 8)                           # Route 308: its bit is set (all are), but without the mark it isn't a visit
check("old-save bytes: Route 308 shows no panel", not panel_open())
g.shot("old_save_bytes_route_308_name_only")

# 4. the Fly map, as the field move opens it (R = Fly from the Town Map is off in Orchid: OW_FLAG_POKE_RIDER is 0).
# Flying is the next change of map, so the old save's bytes are cleared here.
close_map()
e.write(e.sym("gMain") + 4, struct.pack("<I", e.sym("CB2_OpenFlyMap") | 1))
e.frames(150)
check("Fly map open", g.cb2() == "CB2_FlyMap", g.cb2())
g.shot("fly_map")
e.press("A", after=60)
for _ in range(60):
    if g.overworld():
        break
    e.frames(30)
for _ in range(40):                 # the flight out and in takes a few seconds; the landing is the change of map
    e.frames(60)
    if bytes(visited_bytes()[-4:]) == b"TMV1":
        break
e.frames(120)
g.shot("after_fly_map")
check("Fly map: A flies and returns to the field", g.overworld(), g.cb2())
b = visited_bytes()
check("old-save bytes cleared on the next map change", bytes(b[-4:]) == b"TMV1" and bit(b, ROUTE_308) == 0
      and bit(b, TOSA_PORT) == 1 and sum(bin(x).count("1") for x in b[:-4]) <= 2, b.hex())

# 3. the panel, from Tosa Port
b = bytearray(visited_bytes())
b[ROUTE_308 // 8] |= 1 << (ROUTE_308 % 8)
e.write(addr, bytes(b))
open_map()
cur[:] = [7, 12]
e.frames(60)
check("no panel when the map opens", not panel_open())
g.shot("opened_no_panel")
go(15, 8)
check("Changu City (visited city, no picture): panel open", panel_open())
g.shot("changu_city_text_top")
go(15, 2)
check("Kantu Falls (landmark, picture): panel open", panel_open())
g.shot("kantu_falls_picture")
e.press("LEFT", hold=2, after=1)
check("a move closes the panel", not panel_open())
cur[0] -= 1
e.frames(20)
go(13, 4)
check("Mt. Batok (picture): panel open", panel_open())
g.shot("mt_batok_picture")
go(15, 4)
check("Faber Town (visited town, cursor high): panel open", panel_open())
g.shot("faber_town_text_bottom")
go(16, 8)
check("Route 308 (visited by its bit): panel open", panel_open())
g.shot("route_308_text_top")
go(27, 7)
check("Power Plant (picture): panel open", panel_open())
g.shot("power_plant_picture")
go(23, 12)
check("Juran City (not visited): no panel", not panel_open())
g.shot("juran_city_not_visited")
go(10, 12)
check("Moongrove Marsh (picture): panel open", panel_open())
g.shot("moongrove_marsh_picture")
go(7, 12)
check("Tosa Port (visited city, cursor low): panel open", panel_open())
g.shot("tosa_port_text_top")
go(7, 10)
check("South Tosa Reserve (route, not visited): no panel", not panel_open())
g.shot("south_tosa_reserve_not_visited")
close_map()

g.close()
print("%d failed" % len(fails) if fails else "all passed")
sys.exit(1 if fails else 0)
