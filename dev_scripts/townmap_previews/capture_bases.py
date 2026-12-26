"""Real Town Map screens (opened from the Bag) with the cursor on the mockups' sample places.

TM_RUNNER=... TM_PORT=... TM_SRC=<built tree> python capture_bases.py <harness rom stem> <out dir>
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emu

rom, out = sys.argv[1], sys.argv[2]
g = emu.Game(rom, out)
g.give_key_item(g.town_map)
SYS = 0x860
for f in range(0xF, 0x1F):
    g.flag(SYS + f, f != 0x1B)      # every Tosa town visited except Juran City (Lilycove's flag)
for m in (0, 1, 3, 4, 5):           # Kantu Falls, Mt. Batok, Railway Tunnels, Power Plant, Moongrove Marsh seen
    g.seen(m)
e = g.e
e.press("START", after=40); e.press("A", after=90)
for _ in range(4):
    e.press("RIGHT", after=30)
e.press("A", after=30); e.press("A", after=150)
print("on", g.cb2())
cur = [7, 12]                       # Tosa Port, where quickstart starts


def go(x, y, name):
    while cur[0] != x:
        d = "RIGHT" if x > cur[0] else "LEFT"
        e.press(d, after=10); cur[0] += 1 if d == "RIGHT" else -1
    while cur[1] != y:
        d = "DOWN" if y > cur[1] else "UP"
        e.press(d, after=10); cur[1] += 1 if d == "DOWN" else -1
    e.frames(30)
    g.shot(name)


go(7, 12, "tosa_port")
go(10, 12, "moongrove_marsh")
go(9, 12, "moongrove_city")
go(7, 10, "south_tosa_reserve")
go(7, 8, "telok_town")
go(15, 8, "changu_city")
go(16, 8, "route_308")
go(17, 8, "route_308b")
go(15, 4, "faber_town")
go(13, 4, "mt_batok")
go(15, 2, "kantu_falls")
go(27, 7, "power_plant")
go(23, 12, "juran_city")
g.close()
