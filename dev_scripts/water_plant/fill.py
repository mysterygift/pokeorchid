"""W7's rooms, filled out (the owner, 25 December 2026: "you need to fill these rooms out much more"). Mockups only.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/fill.py

Each room is the one drawn before (sheets 22b, 25, 26, 27, 28), with its puzzle where it was, and dressing round it: along the walls,
in the corners and in the space no puzzle uses, so no way through is blocked and nobody is boxed in. Borrowed first, lifted off the
game's own rooms (dress.py): the airport tower's consoles, radar, cabinets, cooler and sofas; the punks' den's drums, sofa and
workbench; the casino stores' racking and cages; the hawker centre's stalls; the cold store's ducts, fans and freezers; the Changu
café's coffee counter; the boiler hall's pipes and machines; the switching station's cabinets; Tosa Port station's vending machines;
the S.S. Tidal's lifebuoys; the forklift. On the ship they're worn (grey steel and rust). The few new pieces are in newbits.py, first
and second pass.

Sheet 29: the four warehouse units. Sheet 30: the ship's rooms. Sheet 31: the new pieces, V1 beside V2. Each room's caption gives its
tile and palette count, without the people; 13 palettes is the game's limit for a map, 0 clashes the rule."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401
import kit  # noqa: E402
import dress  # noqa: E402
from dress import lift, tone, at  # noqa: E402
import newbits as nb  # noqa: E402
import warehouses, warehouses2, ship_in, ship_in2, ship_rooms, ship_bridge  # noqa: E402,E401
from ship_rooms import ship_tone  # noqa: E402
from PIL import Image  # noqa: E402

TOWER = "LAYOUT_CHANGU_AIRPORT_TOWER_FLOORS"
DEN = "LAYOUT_FIVE_ISLAND_ROCKET_WAREHOUSE"
STORES = "LAYOUT_JURAN_CASINO_STORES"
HAWKER = "LAYOUT_HAWKER_CENTRE"
COLD = "LAYOUT_INKA_CITY_COLD_STORE"
CAFE = "LAYOUT_CHANGU_CITY_CAFE"
BOILER = "LAYOUT_DESALINATION_PLANT_BOILER_HALL"
SWITCH = "LAYOUT_POWER_PLANT_SWITCHING_STATION"
TF, DF, SF, HF, CF, KF, BF = (4, 5), (3, 14), (12, 9), (9, 13), (10, 10), (5, 5), (10, 8)


def P():
    """the borrowed pieces, lifted off their rooms"""
    return {
        "desk": lift(TOWER, 7, 7, 11, 8, TF), "desk2": lift(TOWER, 28, 6, 32, 7, (31, 3)),
        "radar": lift(TOWER, 34, 3, 38, 6, (31, 3)), "servers": lift(TOWER, 33, 1, 34, 2, (31, 3)),
        "books": lift(TOWER, 7, 1, 8, 2, TF), "cooler": lift(TOWER, 14, 1, 14, 2, TF), "files": lift(TOWER, 1, 6, 3, 7, TF),
        "cabinet": lift(TOWER, 1, 3, 1, 4, TF), "chair": lift(TOWER, 9, 9, 9, 9, TF), "screen": lift(TOWER, 8, 0, 10, 1, keep_wall=True),
        "clocks": lift(TOWER, 13, 0, 14, 1, keep_wall=True), "sofa": lift(TOWER, 15, 39, 17, 40, (8, 37)),
        "plant": lift(TOWER, 1, 38, 1, 39, (8, 37)), "wdesk": lift(TOWER, 3, 40, 5, 41, (8, 37)),
        "drums": lift(DEN, 11, 19, 12, 21, DF), "densofa": lift(DEN, 8, 18, 10, 19, DF), "bench": lift(DEN, 16, 4, 17, 5, DF),
        "wallshelf": lift(DEN, 6, 0, 7, 1, keep_wall=True), "boxes": lift(DEN, 4, 3, 5, 4, DF),
        "rack": lift(STORES, 4, 5, 8, 6, SF), "rackv": lift(STORES, 9, 2, 9, 6, SF), "cage": lift(STORES, 1, 1, 3, 3, keep_wall=True),
        "stall": lift(HAWKER, 9, 0, 12, 3, keep_wall=True), "stall2": lift(HAWKER, 5, 0, 8, 3, keep_wall=True),
        "fridge": lift(HAWKER, 0, 9, 1, 12, keep_wall=True),
        "ducts": lift(COLD, 1, 0, 4, 2, wall=10), "fan": lift(COLD, 5, 0, 7, 2, wall=10),
        "freezer": lift(COLD, 1, 4, 5, 6, CF), "cartons": lift(COLD, 1, 8, 3, 10, CF),
        "coffee": lift(CAFE, 9, 2, 11, 3, KF),
        "pipes": lift(BOILER, 2, 9, 5, 13, BF), "gauges": lift(BOILER, 7, 18, 8, 20, (9, 17)),
        "switches": lift(SWITCH, 17, 11, 21, 12, keep_wall=True),
    }


def vending():
    pr = kit.tsio.Pair("primary/building", "secondary/urban_interior")
    im = Image.new("RGBA", (32, 32))
    for i, m in enumerate((0x240, 0x241, 0x248, 0x249)):
        pr.render_meta(im, m, (i % 2) * 16, (i // 2) * 16)
    return im


def forklift(facing_left=False):
    im = Image.open(os.path.join(kit.PICS, "misc", "forklift.png"))
    cols = kit.tsio.load_pal(os.path.join(kit.PICS, "..", "palettes", "forklift.pal"))
    out = Image.new("RGBA", (64, 32))
    for y in range(32):
        for x in range(64):
            v = im.getpixel((x, y)) & 15
            if v:
                out.putpixel((x, y), tuple(cols[v]) + (255,))
    return out.transpose(Image.FLIP_LEFT_RIGHT) if facing_left else out


def buoy_wall(im, x, y):
    """a lifebuoy on the wall, from the S.S. Tidal (worn)"""
    pr = kit.tsio.Pair("primary/general", "secondary/inside_ship")
    sq = Image.new("RGBA", (16, 32))
    pr.render_meta(sq, 0x276, 0, 0)
    pr.render_meta(sq, 0x27E, 0, 16)
    at(im, ship_in.worn(sq), x, y)


# ------------------------------------------------------------------ people off, for the counts
MODS = (warehouses, warehouses2, ship_rooms, ship_bridge)


class nobody:
    def __enter__(self):
        self.saved = [m.who for m in MODS] + [ship_in.people, ship_in2.people if hasattr(ship_in2, "people") else None]
        for m in MODS:
            m.who = lambda *a, **k: None
        ship_in.people = lambda *a, **k: None
        if hasattr(ship_in2, "people"):
            ship_in2.people = lambda *a, **k: None

    def __exit__(self, *_):
        for m, f in zip(MODS, self.saved):
            m.who = f
        ship_in.people = self.saved[len(MODS)]
        if hasattr(ship_in2, "people"):
            ship_in2.people = self.saved[len(MODS) + 1]


# ------------------------------------------------------------------ the warehouses
def unit_2(p):
    """the pallets' bay (8-21 x 4-13) and the way to the desk (22-25 x 2-9) stay clear. Round them: the Marlin Co. stock in
    racking and wrap along the north wall, a break corner in the south-west, the forklift, a loading area by the shutter"""
    im = warehouses.unit_2()
    for x in (8, 12, 16):
        at(im, p["ducts"], x, 0)
    at(im, p["fan"], 20, 0)
    for x in (7, 12, 17):
        at(im, p["rack"], x, 1, dy=8)                                  # racking against the north wall, above the bay
    for x in range(3, 7):
        at(im, nb.wrapped(), x, 15, dy=-8)
    at(im, p["densofa"], 3, 16, dy=4)                                   # the break corner
    at(im, vending(), 6, 16, dy=-6)
    at(im, p["cooler"], 8, 16, dy=-4)
    at(im, forklift(), 17, 15, dy=-6)
    for x in (20, 21):
        at(im, nb.wrapped(), x, 17, dy=-16)
    at(im, p["cartons"], 26, 17, dy=-8)
    return im


def unit_4(p):
    """the belts' lanes (rows 3-13) stay clear. The south strip gets the sorting: cages of parcels, racking, a workbench, the town
    crates; the north wall its cable runs and a notice board"""
    im = warehouses.unit_4()
    for x in (5, 9, 13, 17):
        at(im, p["ducts"], x, 0)
    at(im, p["clocks"], 20, 0)
    at(im, p["cage"], 8, 14, dy=0)
    at(im, p["cage"], 11, 14, dy=0)
    at(im, p["bench"], 14, 15)
    at(im, p["boxes"], 16, 16)
    at(im, p["cartons"], 0, 14, dy=-8)
    at(im, p["drums"], 26, 2, dy=4)
    return im


def unit_3(p):
    """the generator, panel, lift, mezzanine, whiteboard, ladder and the way from the door to each stay clear. Cables run along the
    floor from the generator to the lift and the shutter (they show the player what it powers); stock in rows in the open floor with
    aisles; the mezzanine gets a desk, filing and boxes; a parked forklift"""
    im = warehouses2.unit_3()
    from PIL import ImageDraw
    d = ImageDraw.Draw(im)
    for pts in (((7 * 16, 8 * 16 + 4), (7 * 16, 5 * 16), (10 * 16 + 8, 5 * 16)), ((4 * 16, 6 * 16), (4 * 16, 3 * 16 + 8), (2 * 16, 3 * 16 + 8))):
        d.line(pts, fill=(41, 49, 90), width=3)                         # cables on the floor, under yellow cable covers
        d.line(pts, fill=(238, 213, 98), width=1)
    for x in (14, 18):
        for y in (10, 13):
            at(im, p["rack"], x, y)
    at(im, p["wdesk"], 14, 3)                                           # on the mezzanine
    at(im, p["files"], 20, 2, dy=4)
    at(im, p["boxes"], 17, 4)
    at(im, p["drums"], 0, 12)
    at(im, p["drums"], 0, 9)
    at(im, forklift(True), 7, 14, dy=-4)
    at(im, p["fan"], 21, 0)
    return im


def unit_1(p):
    """the bays (rows 3-7), the crane's rail, the stairs and the dock edge stay clear, and the floor between (rows 9-15) keeps two
    aisles from the shutter to the crane's controls and to the front door. Wrapped stock in rows, a loading area on the dock,
    the foreman's window looking down, Marlin Co.'s crates at the back"""
    im = warehouses2.unit_1()
    at(im, p["screen"], 16, 0)                                          # the office's window onto the floor (the tower's wall screen)
    at(im, p["ducts"], 3, 0)
    at(im, p["ducts"], 24, 0)
    for x in range(8, 12):
        at(im, nb.wrapped(), x, 10, dy=-8)
    for x in range(16, 20):
        at(im, nb.wrapped(), x, 10, dy=-8)
    for x in range(8, 12):
        at(im, nb.wrapped(), x, 13, dy=-8)
    at(im, p["rack"], 22, 12)
    at(im, forklift(True), 24, 14, dy=-6)
    at(im, p["cage"], 26, 4)
    at(im, p["densofa"], 1, 9)
    at(im, p["cooler"], 1, 11, dy=-6)
    for x in range(16, 20):
        at(im, nb.wrapped(), x, 13, dy=-8)
    at(im, p["drums"], 2, 13)
    at(im, p["cartons"], 4, 14, dy=-8)
    return im


# ------------------------------------------------------------------ the ship
def W(img):
    return tone(img, ship_in.worn)


def T(img):
    return tone(img, ship_tone)


def hold(p):
    im = ship_in2.hold()
    at(im, ship_bridge.ladder(3, True), 14, 0)
    at(im, T(p["pipes"]), 0, 2, dy=-8)
    at(im, nb.toolrack(), 6, 0, dy=8)
    at(im, nb.grating(4), 5, 12)
    at(im, T(p["cartons"]), 1, 9)
    at(im, T(p["drums"]), 15, 9)
    return im


def pump(p):
    im = ship_rooms.pump_room()
    at(im, T(p["gauges"]), 33, 3)
    at(im, T(p["gauges"]), 2, 3)
    at(im, nb.toolrack(), 9, 0, dy=8)
    at(im, nb.toolrack(), 26, 0, dy=8)
    at(im, ship_bridge.ladder(3, True), 35, 0)
    at(im, nb.lockers(3), 30, 18, dy=-14)
    at(im, T(p["drums"]), 0, 18)
    at(im, nb.grating(3), 15, 20)
    for x in (4, 20, 29):
        at(im, T(p["ducts"]), x, 0)                                     # pipe runs along the wall
    for x, y in ((27, 6), (27, 10), (27, 14)):
        at(im, T(p["rack"]), x, y)                                      # spare parts in racking, east of the valves
    for x, y in ((10, 9), (18, 9)):
        at(im, nb.grating(4), x, y)                                     # gratings over the bilge, inside the loops
    at(im, T(p["cartons"]), 3, 9)
    at(im, T(p["drums"]), 3, 13)
    at(im, T(p["bench"]), 10, 17)
    for x, y in ((3, 16), (20, 16)):
        at(im, T(p["rack"]), x, y)
    at(im, T(p["drums"]), 25, 18)
    at(im, T(p["cartons"]), 6, 18)
    return im


def engine(p):
    im = ship_rooms.engine_room()
    at(im, T(p["switches"]), 1, 0)
    at(im, T(p["pipes"]), 18, 1, dy=-8)
    at(im, T(p["gauges"]), 19, 9)
    at(im, nb.toolrack(), 15, 0, dy=8)
    at(im, nb.lockers(3), 1, 12, dy=-14)
    at(im, T(p["bench"]), 16, 12)
    at(im, T(p["drums"]), 20, 12)
    at(im, nb.grating(4), 6, 13)
    for x in (2, 6):
        at(im, nb.grating(2), x, 6)                                     # a walkway of gratings in front of the generators
    for x in (14, 16):
        at(im, nb.grating(2), x, 6)
    at(im, T(p["rack"]), 2, 8)                                          # spare parts
    at(im, T(p["rack"]), 14, 8)
    at(im, T(p["cartons"]), 7, 9)
    at(im, T(p["drums"]), 17, 9)
    return im


def passage(p):
    im = ship_in2.passage()
    buoy_wall(im, 1, 0)
    buoy_wall(im, 16, 0)
    at(im, nb.lockers(2), 2, 9, dy=-14)
    at(im, W(p["cartons"]), 14, 9)
    return im


def cabin(p):
    im = ship_in2.cabin()
    at(im, nb.chartrack(), 5, 0, dy=6)
    at(im, nb.lockers(1), 7, 5, dy=-14)
    return im


def bridge(p):
    """more consoles and screens along the windows and the sides, the captain's chair behind the wheel, lockers and lifebuoys by the
    wing doors, the chart rack over the chart table, a coffee corner by the stairs"""
    im = ship_bridge.bridge(True)
    at(im, nb.captain(), 9, 5, dy=-8)
    at(im, W(p["desk2"]), 1, 8)                                        # a second row of screens, by the west wall
    at(im, W(p["servers"]), 17, 2, dy=6)
    at(im, W(p["files"]), 16, 7, dy=4)
    at(im, nb.lockers(2), 1, 3, dy=-10)
    at(im, nb.chartrack(), 6, 3, dy=-2)
    at(im, W(p["coffee"]), 12, 8)
    at(im, W(p["cooler"]), 15, 3, dy=4)
    return im


def canteen(p):
    """a galley behind the counter (the hawker centre's stalls: stoves and pots, a sink, shelves of tins), a fridge, a drinks
    machine, stacked trays at the counter's end, a notice board"""
    im = ship_bridge.canteen()
    at(im, W(p["stall"]), 2, 0, dy=8)
    at(im, W(p["stall2"]), 6, 0, dy=8)
    at(im, W(p["fridge"]), 10, 0, dy=8)
    at(im, vending(), 12, 1, dy=8)
    at(im, nb.trays(), 9, 4, dy=-6)
    at(im, warehouses.draw([[warehouses.BOARD[0], warehouses.BOARD[1]], [warehouses.BOARD[2], warehouses.BOARD[3]]]), 14, 0, dx=-8)
    at(im, W(p["plant"]), 1, 9)
    return im


WARE = [("Unit 2, 30 x 20: the pallets' bay clear, stock and racking round it, a break corner, the forklift", unit_2),
        ("Unit 4, 28 x 18: the belts clear; parcel cages, a workbench and cartons along the south", unit_4),
        ("Unit 3, 26 x 18: cables from the generator to the lift and the shutter; stock in rows; a desk on the mezzanine", unit_3),
        ("Unit 1, 30 x 20: the foreman's window over the floor; wrapped stock in rows with two aisles; a break corner", unit_1)]
SHIP = [("The hold: pipes, a grating, a tool rack, drums and cartons", hold),
        ("The pump room: gauges, tool racks, lockers, a grating, the ladder", pump),
        ("The engine room: the switchboard, pipes, gauges, lockers, a workbench", engine),
        ("The passage: lifebuoys, lockers, cartons", passage),
        ("A cabin: the chart rack, a locker", cabin),
        ("The bridge: the captain's chair, more screens, lockers, the chart rack, a coffee corner", bridge),
        ("The canteen: a galley behind the counter, fridge, drinks machine, trays, notice board", canteen)]


BARE = {unit_2: warehouses.unit_2, unit_4: warehouses.unit_4, unit_3: warehouses2.unit_3, unit_1: warehouses2.unit_1,
        hold: ship_in2.hold, pump: ship_rooms.pump_room, engine: ship_rooms.engine_room, passage: ship_in2.passage,
        cabin: ship_in2.cabin, bridge: lambda: ship_bridge.bridge(True), canteen: ship_bridge.canteen}
REPORT = []


def rooms(spec, p, setname):
    """each room drawn with its people, and counted without them: tiles, clashes, and palettes bare and dressed"""
    cells, union = [], set()
    for cap, f in spec:
        with nobody():
            im, bare = f(p), BARE[f]()
        b, b0 = dress.budget(im), dress.budget(bare)
        union |= dress.keys(im)
        name = cap.split(":")[0]
        cells.append(("%s: %d tiles, %d clashes" % (name, b["tiles"], b["clashes"]), f(p)))
        REPORT.append("%s: %d tiles (bare %d), %d colours, %d palettes by a greedy count (bare %d), %d clashes" % (
            name, b["tiles"], b0["tiles"], b["colours"], b["palettes"], b0["palettes"], b["clashes"]))
        print(REPORT[-1])
    return cells


def main():
    p = P()
    kit.sheet("29_warehouses_filled.png", "W7: Marlin Co.'s four units, filled out", rooms(WARE, p, "The warehouses' tileset"), scale=2, cols=2,
              notes=("Each unit's puzzle is where it was; the dressing keeps to the walls, the corners and the floor no puzzle uses.",
                     "Borrowed: the casino stores' racking and cages, the cold store's ducts and fans, the punks' den's sofa and drums, the",
                     "tower's cooler, desk and window, the station's drinks machine, the forklift. New: the shrink-wrapped stock (sheet 31)."))
    kit.sheet("30_ship_rooms_filled.png", "W7: Matt's ship, every room filled out", rooms(SHIP, p, "The ship's tileset"), scale=2, cols=2,
              notes=("Borrowed and worn: the boiler hall's pipes and gauges, the switching station's switchboard, the tower's consoles,",
                     "cabinets and cooler, the café's coffee counter, the hawker centre's stalls as the galley, the S.S. Tidal's lifebuoys.",
                     "New (sheet 31): tool racks, gratings, lockers, the captain's chair, the chart rack, trays. Counts are without the people."))
    cells = []
    for name, f in nb.ALL:
        a, b = f(False), f(True)
        cells.append((name + ", V1 | V2", ship_bridge.pair(ship_bridge.on_floor(a), ship_bridge.on_floor(b))))
    kit.sheet("31_new_pieces.png", "W7: the new pieces for the filled rooms, V1 beside V2", cells, scale=3, cols=4,
              notes=("Drawn because nothing in the game had them. V2: the top seen from above, lit from the top left, coloured outlines",
                     "(no black), shadows to the right and below. Shown on the ship's worn floor."))


if __name__ == "__main__":
    main()
