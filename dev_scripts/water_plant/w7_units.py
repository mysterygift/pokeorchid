"""W7: Marlin Co.'s four warehouse units as they go into the game (docs/orchid/water_plant_w7.md, part 1; sheet 29 as approved).

Each unit is a Room: its blocks from the cargo room's set (gTileset_ChanguCargo), the borrowed pieces laid over them, which squares are
solid, and what stands where (people, pallets, the forklift). w7_install.py packs each into its own tileset; w7_proofs.py proves its
puzzle on the same squares.

The owner, 25 December 2026: "reuse locker tiles/tiles from other maps where possible". So the shrink-wrapped stock of sheet 31 is the
cargo room's own boxes on a pallet (0x250 0x251 / 0x258 0x259), and the lockers are the cargo room's (0x2A9 0x2AA / 0x2B1 0x2B2)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401
import kit  # noqa: E402
import dress  # noqa: E402
import warehouses  # noqa: E402
from PIL import Image  # noqa: E402

SEC = "changu_cargo"
WALL, BASE, FLOOR, STRIPE = 0x200, 0x208, 0x241, 0x29F
DRUM, MAT, DOOR = 0x285, (0x3CE, 0x3CF), 0x260
BAY = (0x244, 0x245, 0x246, 0x247)
SHELF = (0x24E, 0x24F, 0x256, 0x25E)
DESK = ((0x2A3, 0x2A4, 0x2A5), (0x2AB, 0x2AC, 0x2AD))
BOARD = (0x232, 0x233, 0x23A, 0x23B)
STOCK = ((0x250, 0x251), (0x258, 0x259))                     # boxes on a pallet, 2 x 2 (was sheet 31's shrink-wrapped stock)
LOCKERS = ((0x2A9, 0x2AA), (0x2B1, 0x2B2))                    # three lockers, hard hats on top, 2 x 2


class Room:
    def __init__(self, name, w, h):
        self.name, self.w, self.h = name, w, h
        self.g = [[FLOOR] * w for _ in range(h)]
        self.g[0] = [WALL] * w
        self.g[1] = [BASE] * w
        self.solid = {(x, y) for x in range(w) for y in (0, 1)}
        self.over = []                                         # (image, x, y, dx, dy)
        self.people = []                                       # (name, graphics, x, y, facing, what)
        self.things = []                                       # (graphics, x, y): pallets, the forklift
        self.special = {}                                      # (x, y): behaviour

    def put(self, x, y, n, solid=True):
        self.g[y][x] = n
        (self.solid.add if solid else self.solid.discard)((x, y))

    def block(self, x, y, rows, solid=True):
        for j, r in enumerate(rows):
            for i, n in enumerate(r):
                self.put(x + i, y + j, n, solid)

    def lay(self, piece, x, y, dx=0, dy=0, cells=None):
        """a borrowed piece, drawn over the blocks; cells: the squares it makes solid, (x0, y0, x1, y1) inclusive"""
        self.over.append((piece, x, y, dx, dy))
        if cells:
            x0, y0, x1, y1 = cells
            for yy in range(y0, y1 + 1):
                for xx in range(x0, x1 + 1):
                    self.solid.add((xx, yy))

    def image(self):
        pr = kit.tsio.Pair("primary/general", "secondary/" + SEC)
        im = Image.new("RGBA", (self.w * 16, self.h * 16), (0, 0, 0, 255))
        for y, row in enumerate(self.g):
            for x, n in enumerate(row):
                pr.render_meta(im, n, x * 16, y * 16)
        for piece, x, y, dx, dy in self.over:
            dress.at(im, piece, x, y, dx, dy)
        return im


_P = {}


def P():
    if not _P:
        import fill
        _P.update(fill.P())
    return _P


def keypad():
    return warehouses.keypad()


# ------------------------------------------------------------------ Unit 2: the pallets
# The pallets' bay, as w7_proofs.py solves it: x 11 to 23, y 3 to 11. '#' drums, 'P' a pallet, 'G' the way into the dispatch office,
# 'E' the bay's mouth, which pallets can't be pushed onto (the game stops them at the bay's edge: MarlinCo_StopsPallet)
UNIT2_BAY = (11, 3, [
    "#############",
    "#####.#.#..G#",
    "#.P...P....##",
    "#..##P###..##",
    "#..##....####",
    "#...P..###.##",
    "##P#.###.#.##",
    "#.P.....#.###",
    "#####EE######"])


def bay_cells(bay):
    x0, y0, rows = bay
    for j, r in enumerate(rows):
        for i, c in enumerate(r):
            yield x0 + i, y0 + j, c


def unit_2():
    m = Room("Unit 2", 30, 20)
    p = P()
    m.block(4, 0, ((BOARD[0], BOARD[1]), (BOARD[2], BOARD[3])))
    m.put(26, 1, DOOR)                                         # to Unit 4: solid until code 1 is keyed in (the map's scripts open it)
    m.doors = [(26, 1)]
    m.lay(keypad(), 25, 1, 2, 1)
    for x in (8, 13, 18):
        m.lay(p["ducts"], x, 0)
    m.lay(p["fan"], 1, 0)
    m.put(14, 19, MAT[0], False), m.put(15, 19, MAT[1], False)  # out under the shutter, to the park
    m.special[(14, 19)] = m.special[(15, 19)] = 0x65
    for x in range(12, 18):
        m.put(x, 18, STRIPE, False)
    for y in range(2, 17):                                     # drums to the roof along the west wall
        for x in (0, 1, 2):
            m.put(x, y, DRUM)
    for y in range(3, 15):                                     # stock on shelves, two aisles through
        for x in (5, 6):
            if y not in (6, 11):
                m.put(x, y, SHELF[(x * 3 + y) % 4])
    for x in (7, 12, 17):                                      # racking along the north wall
        m.lay(p["rack"], x, 2, cells=(x, 2, x + 4, 3))
    for (x, y) in ((7, 4), (7, 8)):                            # boxes on pallets in the west aisle
        m.block(x, y, STOCK)
    for x, y, c in bay_cells(UNIT2_BAY):
        if c == "#" and (x, y) not in m.solid:
            m.put(x, y, DRUM)
        elif c == "P":
            m.things.append(("OBJ_EVENT_GFX_PALLET", x, y))
    m.put(23, 4, FLOOR, False)                                 # the gap into the dispatch office
    for y in (2, 3):
        m.put(23, y, DRUM)
    # the dispatch office, x 24 to 29, y 2 to 8
    m.block(26, 3, DESK)
    m.lay(p["files"], 27, 6, dy=0, cells=(27, 7, 29, 7))
    m.lay(p["cooler"], 24, 2, cells=(24, 3, 24, 3))
    m.lay(p["chair"], 27, 5)
    for x in range(22, 30):                                    # its south wall: drums, and stock behind
        m.put(x, 9, DRUM)
    for y in range(10, 17):
        for x in range(24, 30):
            if y < 12 or x >= 26:
                m.put(x, y, DRUM if (x + y) % 3 else SHELF[(x + y) % 4])
    # the south floor: the break corner, a parked forklift, stock waiting to go out
    m.lay(p["densofa"], 3, 16, dy=4, cells=(3, 17, 5, 17))
    m.lay(warehouses_vending(), 6, 16, dy=-6, cells=(6, 16, 7, 16))
    m.lay(p["cooler"], 8, 16, dy=-4, cells=(8, 16, 8, 16))
    m.block(20, 15, STOCK)
    m.block(22, 15, STOCK)
    m.lay(p["cartons"], 26, 17, dy=-8, cells=(26, 17, 28, 17))
    m.things.append(("OBJ_EVENT_GFX_FORKLIFT", 18, 13))
    m.solid |= {(17, 13), (18, 13), (19, 13)}                # its footprint: the object is one square, the truck three
    m.people += [
        ("grunt_bay", "OBJ_EVENT_GFX_AQUA_MEMBER_M", 13, 13, "right", "trainer"),
        ("grunt_office", "OBJ_EVENT_GFX_AQUA_MEMBER_F", 24, 6, "up", "trainer"),
    ]
    m.goal, m.door_in = (26, 5), (14, 19)       # the goal: in front of the clipboard
    m.pallet_area = (12, 4, 22, 10)                            # pallets stay on the bay's floor: MarlinCo_StopsPallet
    return m


def warehouses_vending():
    import fill
    return fill.vending()


# ------------------------------------------------------------------ Unit 4: the belts
# As w7_belts.py solves it, on sheet 29's belts (rows 4, 8 and 12), the north lane split by a rack, and racks across two more lanes.
# '>' '<' belts as they run before the lever is pulled, '^' the floor up the east side, 'S' in from Unit 2, 'D' the keypad door to
# Unit 3, 'L' where the player pulls the lever, 'C' beside the crate with code 2. Found by a search (2 pulls, 12 rides, 90 steps).
UNIT4 = [
    "############################",
    "############################",
    "#.S.......#.............D..#",
    "#.........#................#",
    "##>>>>>>>>>>>>>>>>>>>>>#####",
    "##...........C......#.....##",
    "##..........C#C.....#.....##",
    "###..........C......#.....##",
    "##.<<<<<<<<<<<<<<<<<<<<<.###",
    "##.................#.....^##",
    "##.................#.....^##",
    "##.................#.....^##",
    "####>>>>>>>>>>>>>>>>>>>#####",
    "#..........................#",
    "#...###.#####.....##########",
    "#...###L#####.....##########",
    "#.................##########",
    "############################"]
MB_WALK = {">": 0x40, "<": 0x41, "^": 0x42, "v": 0x43}
TURN = {">": "<", "<": ">", "^": "v", "v": "^"}
NAME = {">": "right", "<": "left", "^": "up", "v": "down"}


class State:
    """one of a puzzle's states: its picture, its squares' behaviours, its solid squares"""
    def __init__(self, name, im, special, solid):
        self.name, self.im, self.special, self.solid = name, im, special, solid


def belts(m, rows, turned):
    """lay the belts: belt ends and middles with an arrow every fourth square, and the side floor's arrows"""
    for y, r in enumerate(rows):
        runs = []
        for x, c in enumerate(r):
            if c in "<>" and (not runs or runs[-1][1] != x - 1 or runs[-1][2] != c):
                runs.append([x, x, c])
            elif c in "<>":
                runs[-1][1] = x
        for x0, x1, c in runs:
            d = TURN[c] if turned else c
            for x in range(x0, x1 + 1):
                n = warehouses.BELT[0] if x == x0 else warehouses.BELT[2] if x == x1 else warehouses.BELT[1]
                if x0 < x < x1 and (x - x0) % 4 == 2:
                    n = warehouses.ARROW[NAME[d]]
                m.put(x, y, n, False)
                m.special[(x, y)] = MB_WALK[d]
        for x, c in enumerate(r):
            if c in "^v":
                d = TURN[c] if turned else c
                m.put(x, y, warehouses.ARROW[NAME[d]] if y % 2 else FLOOR, False)
                m.special[(x, y)] = MB_WALK[d]


def unit_4(turned=False):
    m = Room("Unit 4", 28, 18)
    p = P()
    rows = UNIT4
    m.rows = rows
    m.put(2, 1, DOOR)                                          # from Unit 2: always open from this side
    m.put(24, 1, DOOR)                                         # to Unit 3: solid until code 2 is keyed in
    m.doors = [(2, 1), (24, 1)]
    m.solid.discard((2, 1))
    m.lay(keypad(), 23, 1, 2, 1)
    for x in (5, 13, 17):
        m.lay(p["ducts"], x, 0)
    m.lay(p["clocks"], 20, 0)
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c != "#" or y < 2 or y == 17 or x in (0, 27) and not 4 <= y <= 12:
                continue                                       # the room's edges are floor, but between the belts drums close the lanes
            if 14 <= y <= 16 and 18 <= x:
                m.put(x, y, SHELF[(x + y) % 4])                # racking along the south-east
            elif y in (4, 8, 12) or x in (0, 1, 2, 26, 27):
                m.put(x, y, DRUM)                              # drums where the belts end, and along the walls
            elif (x, y) == (13, 6):
                m.put(x, y, 0x250)                             # the crate with code 2
            elif not (14 <= y <= 15 and 4 <= x <= 12):
                m.put(x, y, 0x250)                             # crates stacked across the lanes
    for y in (5, 7):
        for x in (12, 13, 14):
            m.put(x, y, STRIPE, False)
    m.put(12, 6, STRIPE, False), m.put(14, 6, STRIPE, False)
    belts(m, rows, turned)
    m.block(4, 14, DESK)                                       # the booth, and its lever
    m.lay(p["cage"], 8, 14, dy=0, cells=(8, 14, 10, 15))
    m.lay(p["cage"], 11, 14, dy=0, cells=(11, 14, 12, 15))
    m.lay(p["bench"], 14, 16, dy=-16, cells=(14, 15, 15, 15))
    m.people += [
        ("grunt_north", "OBJ_EVENT_GFX_AQUA_MEMBER_M", 20, 2, "down", "trainer"),
        ("grunt_south", "OBJ_EVENT_GFX_AQUA_MEMBER_F", 15, 14, "left", "trainer"),
        ("worker", "OBJ_EVENT_GFX_WORKER_M", 3, 16, "up", "npc"),
    ]
    m.lever = [(7, 15)]
    m.crate = (13, 6)
    return m


def unit_4_states():
    """Unit 4 with its two states: the belts as they start, and turned round"""
    m = unit_4()
    t = unit_4(True)
    m.variants = {"Turned": State("Turned", t.image(), dict(t.special), set(t.solid))}
    return m


UNITS = {"Unit2": unit_2, "Unit4": unit_4_states}

if __name__ == "__main__":
    for k, f in UNITS.items():
        m = f()
        im = m.image()
        from PIL import ImageDraw
        d = ImageDraw.Draw(im)
        for (x, y) in m.solid:
            d.rectangle((x * 16 + 6, y * 16 + 6, x * 16 + 9, y * 16 + 9), fill=(255, 0, 0, 255))
        for g, x, y in m.things:
            d.rectangle((x * 16 + 2, y * 16 + 2, x * 16 + 13, y * 16 + 13), outline=(0, 255, 0, 255))
        for n, g, x, y, f_, w in m.people:
            d.rectangle((x * 16 + 2, y * 16 + 2, x * 16 + 13, y * 16 + 13), outline=(255, 255, 0, 255))
        im.resize((im.width * 2, im.height * 2), Image.NEAREST).save("/private/tmp/claude-501/s/528757756315/scratchpad/w7/%s.png" % k)
