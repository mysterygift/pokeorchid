"""Placing things on a Board: trees, lamps, feeders, shelters, bridges, boardwalks, logs, markers."""
import ns

R = "+"  # draw over the ground


def tree(b, x, y):
    """a lone tree: a 2x2 block of the forest's own trees (on an even column, as the forest needs), so it
    has the forest's crown and round shadow on the lawn rather than the small round tree's dark backdrop"""
    x -= x % 2
    for j in (0, 1):
        for i in (0, 1):
            b.ground[y + j][x + i] = "forest"
            b.props.pop((x + i, y + j), None)


def lamp(b, x, y):
    """lamp standing on (x, y); its head is in the cell above"""
    b.put(x, y - 1, [R, ("n", "lamp_head")], True)
    b.put(x, y, [R, ("n", "lamp_post")], False, note="lamp")


def feeder(b, x, y, full=False):
    b.put(x, y - 1, [R, ("n", "feeder_top_full" if full else "feeder_top")], True)
    b.put(x, y, [R, ("n", "feeder_post")], False, note="feeder")
    b.feeders = getattr(b, "feeders", []) + [(x, y)]


SHELTER = [[0x350, 0x351, 0x352, 0x353, 0x354], [0x358, 0x359, 0x35A, 0x35B, 0x35C],
           [0x360, 0x361, 0x362, 0x363, 0x364], [0x368, 0x369, 0x36A, 0x36B, 0x36C]]


def shelter(b, x, y):
    """the thatched tram stop, 5x4; the bench row is behind the posts"""
    for j, row in enumerate(SHELTER):
        for i, m in enumerate(row):
            b.put(x + i, y + j, [R, ("tr", m)], j <= 1 and False)


def trailmap(b, x, y):
    for j, row in enumerate([[0x355, 0x356], [0x35D, 0x35E]]):
        for i, m in enumerate(row):
            b.put(x + i, y + j, [R, ("tr", m)], j == 0)


def bench(b, x, y, n=3):
    top = [0x300, 0x301, 0x302] if n == 3 else [0x300, 0x302]
    bot = [0x308, 0x309, 0x30A] if n == 3 else [0x308, 0x30A]
    for i in range(n):
        b.put(x + i, y, [R, ("tr", top[i])], False); b.put(x + i, y + 1, [R, ("tr", bot[i])], False)


def log(b, x, y, n=3, mossy=False):
    ids = ([0x314, 0x315, 0x316] if mossy else [0x310, 0x311, 0x313])
    seq = [ids[0]] + [ids[1]] * (n - 2) + [ids[2]]
    for i, m in enumerate(seq):
        b.put(x + i, y, [R, ("tr", m)], False)


def stump(b, x, y, mossy=False):
    b.put(x, y, [R, ("tr", 0x31E if mossy else 0x317)], False)


def toadstools(b, x, y):
    b.put(x, y, [R, ("tr", 0x31F)], True)


def fire_ring(b, x, y):
    b.put(x, y, [R, ("tr", 0x334)], False)


def reeds(b, x, y, cattail=True):
    b.put(x, y, [("tr", 0x332 if cattail else 0x333)], ns.WATER)


def lily(b, x, y, flower=False):
    b.put(x, y, [("tr", 0x331 if flower else 0x330)], ns.WATER)


def lotus(b, x, y):
    """a water lily in flower (Tosa Reserve's, so the Battle Garden's lotus palette isn't needed)"""
    b.put(x, y, [("tr", 0x331)], ns.WATER)


def willow(b, x, y):
    """the Battle Garden's willow standing in water, 3 wide"""
    for i, m in enumerate([0x242, 0x243, 0x244]):
        b.put(x + i, y, [("bg", m)], False)
    for i, m in enumerate([0x24A, 0x24B, 0x24C]):
        b.put(x + i, y + 1, [("bg", m)], False)


def boulder(b, x, y):
    g = ns.G["boulder_h" if b.hgt[y][x] >= 1 else "boulder_g"]
    for j in range(2):
        for i in range(2):
            b.put(x + i, y + j, [("g", g[j][i])], False)


def rock(b, x, y):
    """General's small rock is drawn on grass: on a hilltop it would show a square of lawn, so it goes on lawn only"""
    if not b.hgt[y][x] and b.ground[y][x] == "grass":
        b.put(x, y, [("g", ns.G["rock"])], False)


def ledge_s(b, x0, x1, y):
    for x in range(x0, x1 + 1):
        b.put(x, y, [("g", ns.G["ledge_s"])], "ledge")


def _landing(b, x, y):
    hp = b._hill_piece(x, y)
    return bool(hp and hp[1]) and (x, y) not in b.props


def bridge_ew(b, x0, x1, y, windy=False):
    """a swaying plank bridge (MB_BEAM_ACROSS, or _WINDY) over whatever is below. It runs between the
    walkable hilltops nearest x0 (going west) and x1 (going east), so its ends land on rock"""
    while x0 > 0 and not _landing(b, x0 - 1, y):
        x0 -= 1
    while x0 < x1 and _landing(b, x0, y):
        x0 += 1
    while x1 < b.w - 1 and not _landing(b, x1 + 1, y):
        x1 += 1
    while x1 > x0 and _landing(b, x1, y):
        x1 -= 1
    b.put(x0 - 1, y, [R, ("n", "bridge_land_w")], None, note="landing")
    b.put(x1 + 1, y, [R, ("n", "bridge_land_e")], None, note="landing")
    for x in range(x0, x1 + 1):
        b.put(x, y, [R, ("n", "bridge_ew")], True, note="beam_windy" if windy else "beam")
        if (x, y + 1) not in b.props:
            b.put(x, y + 1, [R, ("n", "bridge_ew_below")], None)
    b.beams = getattr(b, "beams", []) + [("ew", x0, x1, y, windy)]


def bridge_ns(b, x, y0, y1):
    for y in range(y0, y1 + 1):
        b.put(x, y, [R, ("n", "bridge_ns")], True, note="beam")
    b.beams = getattr(b, "beams", []) + [("ns", x, y0, y1, False)]


def boardwalk_ew(b, x0, x1, y):
    """Tosa Reserve's pond boardwalk, over General pond water"""
    for x in range(x0, x1 + 1):
        m = 0x31B if x == x0 else 0x31D if x == x1 else 0x31C
        b.put(x, y, [("tr", m)], True, note="bridge")


def boardwalk_ns(b, x, y0, y1):
    for y in range(y0, y1 + 1):
        m = 0x326 if y == y0 else 0x336 if y == y1 else 0x32E
        b.put(x, y, [("tr", m)], True, note="bridge")


def fence_ew(b, x0, x1, y):
    """the Battle Garden's rail fence"""
    for x in range(x0, x1 + 1):
        m = 0x21C if x == x0 else 0x21F if x == x1 else 0x21D
        b.put(x, y, [R, ("bg", m)], False)


def house(b, x, y, which):
    """the two buildings that stand on the Plaza now, lifted cell for cell (General + Tosa Port)"""
    if which == "lodge":
        rows = [[0x2C0, 0x2C1, 0x2C1, 0x2C1, 0x2C1, 0x2C2], [0x2C8, 0x2C9, 0x2C9, 0x2C9, 0x2C9, 0x2CA],
                [0x2D0, 0x2CB, 0x2D4, 0x2D1, 0x2CB, 0x2D2], [0x020, 0x014, 0x2DC, 0x24D, 0x014, 0x022]]
        door = (x + 2, y + 3)
    else:
        rows = [[0x008, 0x009, 0x009, 0x00A], [0x010, 0x011, 0x011, 0x012], [0x018, 0x019, 0x24B, 0x01A],
                [0x020, 0x251, 0x24D, 0x022]]
        door = (x + 1, y + 3)
    for j, row in enumerate(rows):
        for i, m in enumerate(row):
            b.put(x + i, y + j, [("g", m)], (x + i, y + j) == door)
    b.notes[door] = "door"
    return door


def mark(b, x, y, kind, label=""):
    """people, items and drop points for the key (drawn by mockups.py, not part of the map)"""
    b.marks = getattr(b, "marks", []) + [(x, y, kind, label)]


def tall_face(b, x0, x1, y):
    """an extra row of cliff face under a hill's south face, so the cliff stands two cells high"""
    for x in range(x0, x1 + 1):
        b.put(x, y, [("g", 0x07C)], False)


def falls(b, x0, y, rows=1):
    """a 4-wide waterfall from a hill's south face (row y) down `rows` extra face rows into water below"""
    for i, m in enumerate([0x0BB, 0x0B3, 0x0B3, 0x0BC]):
        b.put(x0 + i, y, [("g", m)], ns.WATER)
    for r in range(1, rows + 1):
        for i in range(4):
            b.put(x0 + i, y + r, [("g", 0x0B9)], ns.WATER)
    for i in range(4):
        b.put(x0 + i, y + rows + 1, [("g", 0x0C1)], ns.WATER)


def bush(b, x, y):
    """General's bush is the lower half of a taller piece (its top shows a stray line): flowers instead"""
    if b.ground[y][x] == "grass" and not b.hgt[y][x]:
        b.veg[y][x] = "flowers"


def pine(b, x, y):
    """the small pine is chopped too: a lone forest tree on lawn, nothing on rock"""
    if not b.hgt[y][x] and y + 1 < b.h:
        tree(b, x, y)


def flowers(b, pts):
    for x, y in pts:
        if (x, y) not in b.props:
            b.put(x, y, [("g", 0x004)], True)


def sign(b, x, y):
    """General's wooden signpost (the vanilla route sign, 0x003), on lawn"""
    b.put(x, y, [("g", 0x003)], False, note="sign")
    b.signs = getattr(b, "signs", []) + [(x, y)]


def soil(b, x, y):
    """berry soil under a berry tree (the tree is an object, so the cell itself stays open)"""
    b.put(x, y, [("g", 0x10C)], True, note="soil")
