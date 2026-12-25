"""W7: Matt's ship's rooms as they go into the game (docs/orchid/water_plant_w7.md, part 2; sheet 30 as approved).

Each room is a ShipRoom: the picture is sheet 30's own (fill.py, drawn without its people), the blocks and collision are the room it
was made from (the S.S. Tidal's, the valve hall's, the Power Plant hall's), and the changes sheet 30 made to them (tanks where crates
were, gratings, the ladder) are set here square by square. w7_install.py packs each into its own tileset, as it does the warehouses;
w7_proofs.py proves its puzzle on the same squares.

The owner, 25 December 2026: "also reuse the lockers from the base beneath changu cargo terminal". Where sheet 30 has lockers, the
hidden base's are laid instead (dev_scripts/airport_ops_tileset/kit.json, "base lockers")."""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401
import kit  # noqa: E402
import w7_units as U  # noqa: E402

LAYOUTS = {l["id"]: l for l in json.load(open(kit.ROOT + "/data/layouts/layouts.json"))["layouts"] if l}
SECS = {"gTileset_InsideShip": "inside_ship", "gTileset_DesalinationInside": "desalination_inside",
        "gTileset_PowerPlantInside": "power_plant_inside"}


class ShipRoom(U.Room):
    """a room made from another layout: its blocks, collision and elevation as they are, cut to (x0, y0, w, h); the picture given"""
    def __init__(self, name, lid, picture, x0=0, y0=0, w=None, h=None):
        l = LAYOUTS[lid]
        W, H = l["width"], l["height"]
        w, h = w or W - x0, h or H - y0
        U.Room.__init__(self, name, w, h)
        v = struct.unpack("<%dH" % (W * H), open(kit.ROOT + "/" + l["blockdata_filepath"], "rb").read())
        self.sec = SECS[l["secondary_tileset"]]
        self.g = [[v[(y0 + y) * W + x0 + x] & 0x3FF for x in range(w)] for y in range(h)]
        self.solid = {(x, y) for y in range(h) for x in range(w) if v[(y0 + y) * W + x0 + x] & 0xC00}
        self.height = {(x, y): v[(y0 + y) * W + x0 + x] >> 12 for y in range(h) for x in range(w)}
        self.picture = picture
        self.tone = None
        self.walk = set()                                      # sheet 30's floor pieces (gratings): drawn over, still walked on

    def image(self):
        return self.picture.copy()

    def plain(self):
        """the room's own blocks in the room's colours, without anything sheet 30 laid over them"""
        from PIL import Image
        im = Image.new("RGBA", (self.w * 16, self.h * 16), (0, 0, 0, 255))
        for y, row in enumerate(self.g):
            for x, n in enumerate(row):
                im.alpha_composite(kit.meta(self.sec, n), (x * 16, y * 16))
        return self.tone(im) if self.tone else im

    def dressed(self, least=24):
        """the squares sheet 30 drew something over: more than `least` of their 256 pixels differ from the plain room"""
        a, b = self.image().convert("RGB"), self.plain().convert("RGB")
        out = set()
        for y in range(self.h):
            for x in range(self.w):
                pa = a.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).getdata()
                pb = b.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).getdata()
                if sum(p != q for p, q in zip(pa, pb)) > least:
                    out.add((x, y))
        return out - self.walk

    def grid(self, marks=None):
        marks = marks or {}
        rows = []
        for y in range(self.h):
            rows.append("".join(marks.get((x, y)) or ("#" if (x, y) in self.solid else ".") for x in range(self.w)))
        return rows


def drawn(f):
    """a sheet 30 room, exactly as approved, without its people"""
    import fill
    with fill.nobody():
        return f(fill.P())


def floor_at(m, x, y, n):
    """a square sheet 30 turned to floor: its block, walkable"""
    m.g[y][x] = n
    m.solid.discard((x, y))


# ------------------------------------------------------------------ the hold
def hold_room():
    import fill
    import ship_in
    m = ShipRoom("The hold", "LAYOUT_SS_TIDAL_LOWER_DECK", drawn(fill.hold))
    m.tone = ship_in.worn
    FLOOR = 0x20D
    for x in range(1, 8):                                       # the tanks where the crates were (ship_in2.hold)
        for y in range(5, 9):
            floor_at(m, x, y, FLOOR)
    for x in range(10, 14):
        for y in (9, 10):
            floor_at(m, x, y, FLOOR)
    return m


def cargo_lockers(n):
    """the owner, 25 December: the lockers are the cargo set's (Changu cargo terminal), n of them, two squares each... laid in pairs"""
    from PIL import Image
    im = Image.new("RGBA", (16 * 2 * ((n + 1) // 2), 32), (0, 0, 0, 0))
    for i in range((n + 1) // 2):
        for j, row in enumerate(U.LOCKERS):
            for k, b in enumerate(row):
                im.alpha_composite(kit.meta("changu_cargo", b), (i * 32 + k * 16, j * 16))
    return im


def pump_picture(b, rack_fix=True):
    """sheet 30's pump room at valve setting b: the hall's own blocks for that setting, in the ship's colours, the dressing over it. Two
    racks sit a square off where sheet 30 drew them, so they're not on the steps' landings at (28, 6) and (28, 14); the lockers are the
    cargo set's"""
    import fill
    import ship_rooms
    import newbits as nb
    import ship_bridge
    from PIL import Image
    from dress import at, tone
    l = LAYOUTS["LAYOUT_DESALINATION_PLANT_VALVE_HALL"]
    W, H = l["width"], l["height"]
    v = list(struct.unpack("<%dH" % (W * H), open(kit.ROOT + "/" + l["blockdata_filepath"], "rb").read()))
    for (x, y), e in door_swapped().items():
        v[y * W + x] = e[b]
    im = Image.new("RGBA", (W * 16, H * 16), (0, 0, 0, 255))
    for y in range(H):
        for x in range(W):
            im.alpha_composite(kit.meta("desalination_inside", v[y * W + x] & 0x3FF), (x * 16, y * 16))
    im = ship_rooms.ship_tone(im)
    p = fill.P()
    T = lambda q: tone(q, ship_rooms.ship_tone)
    at(im, T(p["gauges"]), 33, 3)
    at(im, T(p["gauges"]), 2, 3)
    at(im, nb.toolrack(), 9, 0, dy=8)
    at(im, nb.toolrack(), 26, 0, dy=8)
    at(im, ship_bridge.ladder(3, True), 35, 0)
    at(im, cargo_lockers(2), 30, 18, dy=-14)
    at(im, T(p["drums"]), 0, 18)
    at(im, nb.grating(3), 15, 20)
    for x in (4, 20, 29):
        at(im, T(p["ducts"]), x, 0)
    for x, y in (((27, 4), (27, 10), (27, 15)) if rack_fix else ((27, 6), (27, 10), (27, 14))):
        at(im, T(p["rack"]), x, y)
    for x, y in ((10, 9), (18, 9)):
        at(im, nb.grating(4), x, y)
    at(im, T(p["cartons"]), 3, 9)
    at(im, T(p["drums"]), 3, 13)
    at(im, T(p["bench"]), 10, 17)
    for x, y in ((3, 16), (20, 16)):
        at(im, T(p["rack"]), x, y)
    at(im, T(p["drums"]), 25, 18)
    at(im, T(p["cartons"]), 6, 18)
    return im


_DS = None


def door_swapped():
    """the valve squares, with the door's swapped round: open where the inlet has tank water, shut where the hall would have opened it"""
    global _DS
    if _DS is None:
        V = valves()
        vs = valve_squares()
        won = [b for b in range(64) if V.flow(b)[2] == HALL_WON]
        mine = [b for b in range(64) if V.flow(b)[2] == INLET]
        out = {}
        for q, e in vs.items():
            if all(e[b] == e[won[0]] for b in won) and all(e[b] == e[0] for b in range(64) if b not in won) and e[won[0]] != e[0]:
                out[q] = [e[won[0]] if b in mine else e[mine[0]] if b in won else e[b] for b in range(64)]
            else:
                out[q] = list(e)
        _DS = out
    return _DS


def pump_room(b=None):
    V = valves()
    b = PUMP_START if b is None else b
    m = ShipRoom("The pump room", "LAYOUT_DESALINATION_PLANT_VALVE_HALL", pump_picture(b))
    import ship_rooms
    m.tone = ship_rooms.ship_tone
    for q, e in door_swapped().items():
        m.g[q[1]][q[0]] = e[b] & 0x3FF
        (m.solid.add if e[b] & 0xC00 else m.solid.discard)(q)
    m.walk = {(x, 9) for x in (10, 11, 12, 13, 18, 19, 20, 21)}       # the gratings over the bilge
    return m


def engine_room():
    import fill
    import ship_rooms
    kit._pairs["power_plant_inside"] = kit.tsio.Pair("primary/building", "secondary/power_plant_inside")
    m = ShipRoom("The engine room", "LAYOUT_POWER_PLANT_HALL_1F", drawn(fill.engine), 13, 9, 22, 15)
    m.tone = ship_rooms.ship_tone
    return m


def show(m, path):
    from PIL import ImageDraw, Image
    im = m.image()
    d = ImageDraw.Draw(im)
    dr = m.dressed()
    for (x, y) in m.solid:
        d.rectangle((x * 16 + 6, y * 16 + 6, x * 16 + 9, y * 16 + 9), fill=(255, 0, 0, 255))
    for (x, y) in dr - m.solid:
        d.rectangle((x * 16 + 6, y * 16 + 6, x * 16 + 9, y * 16 + 9), fill=(0, 255, 255, 255))
    for x in range(m.w):
        d.text((x * 16 + 4, 0), str(x % 10), fill=(255, 255, 0, 255))
    for y in range(m.h):
        d.text((1, y * 16 + 3), str(y % 10), fill=(255, 255, 0, 255))
    im.resize((im.width * 2, im.height * 2), Image.NEAREST).save(path)
    marks = {q: "+" for q in dr - m.solid}
    for y, r in enumerate(m.grid(marks)):
        print("%2d %s" % (y, r))


if __name__ == "__main__":
    S = "/private/tmp/claude-501/s/528757756315/scratchpad/w7/"
    for f in sys.argv[1:]:
        show(globals()[f](), S + f + ".png")


# ------------------------------------------------------------------ the pump room's water: the valve hall's own 64 settings
VALVE_SQUARES = None


def valve_squares():
    """{(x, y): [the map entry for each of the 64 valve settings]}, as src/data/desalination_plant.h has them"""
    global VALVE_SQUARES
    if VALVE_SQUARES is None:
        import re
        t = open(kit.ROOT + "/src/data/desalination_plant.h").read()
        t = t[t.index("sValveHallSquares[]"):]
        t = t[:t.index("};")]
        VALVE_SQUARES = {(int(x), int(y)): [int(v, 16) for v in vs.split(",")]
                         for x, y, vs in re.findall(r"\{(\d+), (\d+), \{([^}]*)\}\}", t)}
        assert all(len(v) == 64 for v in VALVE_SQUARES.values())
    return VALVE_SQUARES


def valves():
    sys.path.insert(0, os.path.join(HERE, "..", "desalination_plant"))
    import valves as V
    return V


INLET = "Boiler 1's salt trap"          # the valve hall's name for tank water at the top grille, never through the filters: here it's
                                        # the engine's cooling inlet, and the filters are the ballast tanks
HALL_WON = "Boiler 1"                   # the valve hall's win, through the filters: ballast water, which the engine mustn't have
DOOR = (12, 1)                          # the watertight door to the engine room, beside the inlet's grille


WHEELS = {(10, 8): 0, (18, 8): 1, (22, 8): 2, (6, 14): 3, (18, 12): 4, (22, 14): 5}     # the hall's handwheels, and the valve each turns
PUMP_IN = (29, 18)                     # in front of the mat from the hold
PUMP_START = 1                         # the valves as the player finds them: Torrent has the tanks pumping into the bilge


def pump_solid(m=None):
    """[the solid squares for each of the 64 settings]: the hall's own, sheet 30's props, and the door shut unless the inlet has water"""
    m = m or pump_room()
    V = valves()
    vs = door_swapped()
    props = m.dressed() - set(vs)
    base = (m.solid | props) - set(vs)
    return [set(base) | {q for q, e in vs.items() if e[b] & 0xC00} for b in range(64)]
